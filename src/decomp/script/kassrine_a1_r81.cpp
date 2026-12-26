// script / KASSRINE mission section, agent 1 round 81: kassrine level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_Ev02BloomfieldCover_WaitTill_537EC0 (00537EC0): the texts targetname, i_hate_bloomfield_node, i_hate_bloomfield_node_too, i_hate_bloomfield_node_three, ev02_phase1_bloomfield_cover_node; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221CC, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_Ev02BloomfieldCover_WaitTill_537EC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00537EC0 push 0xFFFFFFFF
    Push(c, 0x349CE0u);  // 00537EC2 push 0x349CE0
    c.eax = R32(c.fs_base);  // 00537EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00537ECD push eax
    W32(c.fs_base, c.esp);  // 00537ECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00537ED5 sub esp, 0x10
    Push(c, c.ebx);  // 00537ED8 push ebx
    Push(c, c.ebp);  // 00537ED9 push ebp
    Push(c, c.esi);  // 00537EDA push esi
    Push(c, c.edi);  // 00537EDB push edi
    Push(c, 0x82DDA8u);  // 00537EDC push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00537EE1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00537EEA);  // 00537EE5 call 0x0011EB50
    Push(c, 0x802AF0u);  // 00537EEA push 0x802AF0
    c.ecx = c.esp + 0x14u;  // 00537EEF lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x0u);  // 00537EF3 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x00537F00);  // 00537EFB call 0x0011EB50
    Push(c, 0x0u);  // 00537F00 push 0x00
    Push(c, 0x0u);  // 00537F02 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00537F04 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00537F08 push eax
    c.ecx = c.esp + 0x1Cu;  // 00537F09 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00537F0D push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00537F0E mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x00537F19);  // 00537F13 call [0x009221CC]
    c.edi = c.eax;  // 00537F19 mov edi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00537F1B or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00537F1E add esp, 0x10
    if (c.edi == c.ebp) {  // 00537F23 jnz 0x00537F27
        c.edi = 0u;  // 00537F25 xor edi, edi
    }
    c.edx = R32(0x921E04u);  // 00537F27 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x860u);  // 00537F2D mov esi, [edx+0x860]
    Push(c, 0x14u);  // 00537F33 push 0x14
    CallAt(c, R32(0x922928u), 0x00537F3B);  // 00537F35 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00537F3B add esp, 0x04
    if (c.eax != 0) {  // 00537F40 jz 0x00537F5E
        W32(c.eax, 0x8023BCu);  // 00537F42 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 00537F48 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.esi);  // 00537F4F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00537F52 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x1000u);  // 00537F55 mov dword ptr [eax+0x10], 0x1000
        goto loc_00537F60;  // 00537F5C jmp 0x00537F60
    }
    c.eax = 0u;  // 00537F5E xor eax, eax
loc_00537F60:
    Push(c, 0x0u);  // 00537F60 push 0x00
    Push(c, c.eax);  // 00537F62 push eax
    Push(c, c.esi);  // 00537F63 push esi
    Push(c, 0x0u);  // 00537F64 push 0x00
    Push(c, 0x0u);  // 00537F66 push 0x00
    Push(c, 0x0u);  // 00537F68 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00537F70);  // 00537F6A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00537F70 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00537F73 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00537F77 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00537F81);  // 00537F7C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00537F81 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebp);  // 00537F85 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00537F8E);  // 00537F89 call 0x0011D640
    c.eax = 0x5DCE489Bu;  // 00537F8E mov eax, 0x5DCE489B
    Push(c, c.eax);  // 00537F93 push eax
    Push(c, c.ecx);  // 00537F94 push ecx
    c.ecx = R32(0x921E04u);  // 00537F95 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 00537F9B mov edx, [ecx+0x860]
    c.eax = c.esp;  // 00537FA1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00537FA3 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00537FA7 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00537FAE);  // 00537FA9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00537FAE add esp, 0x08
    Push(c, 0x82DDA8u);  // 00537FB1 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00537FB6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00537FBF);  // 00537FBA call 0x0011EB50
    c.ebx = 0x2u;  // 00537FBF mov ebx, 0x02
    Push(c, 0x802AD4u);  // 00537FC4 push 0x802AD4
    c.ecx = c.esp + 0x18u;  // 00537FC9 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00537FCD mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00537FD6);  // 00537FD1 call 0x0011EB50
    Push(c, 0x0u);  // 00537FD6 push 0x00
    Push(c, 0x0u);  // 00537FD8 push 0x00
    c.eax = c.esp + 0x18u;  // 00537FDA lea eax, [esp+0x18]
    Push(c, c.eax);  // 00537FDE push eax
    c.ecx = c.esp + 0x20u;  // 00537FDF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00537FE3 push ecx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00537FE4 mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221CCu), 0x00537FEF);  // 00537FE9 call [0x009221CC]
    c.esi = c.eax;  // 00537FEF mov esi, eax
    c.esp = c.esp + 0x10u;  // 00537FF1 add esp, 0x10
    if (c.esi == c.ebp) {  // 00537FF6 jnz 0x00537FFA
        c.esi = 0u;  // 00537FF8 xor esi, esi
    }
    c.edx = R32(0x921E04u);  // 00537FFA mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x860u);  // 00538000 mov edi, [edx+0x860]
    Push(c, 0x14u);  // 00538006 push 0x14
    CallAt(c, R32(0x922928u), 0x0053800E);  // 00538008 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053800E add esp, 0x04
    if (c.eax != 0) {  // 00538013 jz 0x00538031
        W32(c.eax, 0x8023BCu);  // 00538015 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0053801B mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 00538022 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00538025 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0x1000u);  // 00538028 mov dword ptr [eax+0x10], 0x1000
        goto loc_00538033;  // 0053802F jmp 0x00538033
    }
    c.eax = 0u;  // 00538031 xor eax, eax
loc_00538033:
    Push(c, 0x0u);  // 00538033 push 0x00
    Push(c, c.eax);  // 00538035 push eax
    Push(c, c.edi);  // 00538036 push edi
    Push(c, 0x0u);  // 00538037 push 0x00
    Push(c, 0x0u);  // 00538039 push 0x00
    Push(c, 0x0u);  // 0053803B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00538043);  // 0053803D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00538043 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00538046 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0053804A mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00538053);  // 0053804E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00538053 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 00538057 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00538060);  // 0053805B call 0x0011D640
    c.eax = 0x5DCE489Bu;  // 00538060 mov eax, 0x5DCE489B
    Push(c, c.eax);  // 00538065 push eax
    Push(c, c.ecx);  // 00538066 push ecx
    c.ecx = R32(0x921E04u);  // 00538067 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 0053806D mov edx, [ecx+0x860]
    c.eax = c.esp;  // 00538073 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00538075 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00538079 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00538080);  // 0053807B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00538080 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00538083 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00538088 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00538091);  // 0053808C call 0x0011EB50
    c.ebx = 0x4u;  // 00538091 mov ebx, 0x04
    Push(c, 0x802AB4u);  // 00538096 push 0x802AB4
    c.ecx = c.esp + 0x18u;  // 0053809B lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0053809F mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005380A8);  // 005380A3 call 0x0011EB50
    Push(c, 0x0u);  // 005380A8 push 0x00
    Push(c, 0x0u);  // 005380AA push 0x00
    c.eax = c.esp + 0x18u;  // 005380AC lea eax, [esp+0x18]
    Push(c, c.eax);  // 005380B0 push eax
    c.ecx = c.esp + 0x20u;  // 005380B1 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005380B5 push ecx
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 005380B6 mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221CCu), 0x005380C1);  // 005380BB call [0x009221CC]
    c.esi = c.eax;  // 005380C1 mov esi, eax
    c.esp = c.esp + 0x10u;  // 005380C3 add esp, 0x10
    if (c.esi == c.ebp) {  // 005380C8 jnz 0x005380CC
        c.esi = 0u;  // 005380CA xor esi, esi
    }
    c.edx = R32(0x921E04u);  // 005380CC mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x860u);  // 005380D2 mov edi, [edx+0x860]
    Push(c, 0x14u);  // 005380D8 push 0x14
    CallAt(c, R32(0x922928u), 0x005380E0);  // 005380DA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005380E0 add esp, 0x04
    if (c.eax != 0) {  // 005380E5 jz 0x00538103
        W32(c.eax, 0x8023BCu);  // 005380E7 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 005380ED mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 005380F4 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005380F7 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0x1000u);  // 005380FA mov dword ptr [eax+0x10], 0x1000
        goto loc_00538105;  // 00538101 jmp 0x00538105
    }
    c.eax = 0u;  // 00538103 xor eax, eax
loc_00538105:
    Push(c, 0x0u);  // 00538105 push 0x00
    Push(c, c.eax);  // 00538107 push eax
    Push(c, c.edi);  // 00538108 push edi
    Push(c, 0x0u);  // 00538109 push 0x00
    Push(c, 0x0u);  // 0053810B push 0x00
    Push(c, 0x0u);  // 0053810D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00538115);  // 0053810F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00538115 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00538118 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0053811C mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00538125);  // 00538120 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00538125 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 00538129 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00538132);  // 0053812D call 0x0011D640
    c.eax = 0x5DCE489Bu;  // 00538132 mov eax, 0x5DCE489B
    Push(c, c.eax);  // 00538137 push eax
    Push(c, c.ecx);  // 00538138 push ecx
    c.ecx = R32(0x921E04u);  // 00538139 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 0053813F mov edx, [ecx+0x860]
    c.eax = c.esp;  // 00538145 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00538147 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0053814B mov [eax], edx
    CallAt(c, 0x0011E570, 0x00538152);  // 0053814D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00538152 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00538155 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0053815A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00538163);  // 0053815E call 0x0011EB50
    c.ebx = 0x6u;  // 00538163 mov ebx, 0x06
    Push(c, 0x802A90u);  // 00538168 push 0x802A90
    c.ecx = c.esp + 0x1Cu;  // 0053816D lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebx);  // 00538171 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0053817A);  // 00538175 call 0x0011EB50
    Push(c, 0x0u);  // 0053817A push 0x00
    Push(c, 0x0u);  // 0053817C push 0x00
    c.eax = c.esp + 0x24u;  // 0053817E lea eax, [esp+0x24]
    Push(c, c.eax);  // 00538182 push eax
    c.ecx = c.esp + 0x24u;  // 00538183 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00538187 push ecx
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 00538188 mov byte ptr [esp+0x38], 0x07
    CallAt(c, R32(0x9221CCu), 0x00538193);  // 0053818D call [0x009221CC]
    c.esi = c.eax;  // 00538193 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00538195 add esp, 0x10
    if (c.esi == c.ebp) {  // 0053819A jnz 0x0053819E
        c.esi = 0u;  // 0053819C xor esi, esi
    }
    c.edx = R32(0x921E04u);  // 0053819E mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x860u);  // 005381A4 mov edi, [edx+0x860]
    Push(c, 0x14u);  // 005381AA push 0x14
    CallAt(c, R32(0x922928u), 0x005381B2);  // 005381AC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005381B2 add esp, 0x04
    if (c.eax != 0) {  // 005381B7 jz 0x005381D5
        W32(c.eax, 0x8023BCu);  // 005381B9 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 005381BF mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 005381C6 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005381C9 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0x1000u);  // 005381CC mov dword ptr [eax+0x10], 0x1000
        goto loc_005381D7;  // 005381D3 jmp 0x005381D7
    }
    c.eax = 0u;  // 005381D5 xor eax, eax
loc_005381D7:
    Push(c, 0x0u);  // 005381D7 push 0x00
    Push(c, c.eax);  // 005381D9 push eax
    Push(c, c.edi);  // 005381DA push edi
    Push(c, 0x0u);  // 005381DB push 0x00
    Push(c, 0x0u);  // 005381DD push 0x00
    Push(c, 0x0u);  // 005381DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005381E7);  // 005381E1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005381E7 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005381EA lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005381EE mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005381F7);  // 005381F2 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005381F7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.ebp);  // 005381FB mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00538204);  // 005381FF call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00538204 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00538208 pop edi
    c.esi = Pop(c);  // 00538209 pop esi
    c.ebp = Pop(c);  // 0053820A pop ebp
    W32(c.fs_base, c.ecx);  // 0053820B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00538212 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00538213 add esp, 0x1C
    return Ret(c);  // 00538216 ret
}

// BroLvl_kasserine_HanomagDeath_WaitTillLoop_538620 (00538620): a piece of BroLvl_kasserine_HanomagDeath (+0x2F0); the texts sniper_fire, sniper_hit, forceShoot; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, ScrField_hec299128, ScrField_h0feddbea, Scr_StartThread_ent_arrent_str_i_f_f_b_KASSRINE, Scr_WaitFrames; the script interface's 0x922188, 0x9221E4, 0x922B20, 0x9221A4, 0x9221EC, 0x922238; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_HanomagDeath_WaitTillLoop_538620(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00538620 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00538626 push 0xFFFFFFFF
    Push(c, 0x349D56u);  // 00538628 push 0x349D56
    Push(c, c.eax);  // 0053862D push eax
    c.eax = R32(0x921E04u);  // 0053862E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00538633 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0053863A sub esp, 0x40
    Push(c, c.ebx);  // 0053863D push ebx
    Push(c, c.ebp);  // 0053863E push ebp
    c.ebx = 0u;  // 0053863F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00538643 push esi
    Push(c, c.edi);  // 00538644 push edi
    if (ua != ub) {  // 00538645 jz 0x0053864C
        c.eax = c.eax + 0x4u;  // 00538647 add eax, 0x04
        goto loc_0053864E;  // 0053864A jmp 0x0053864E
    }
    c.eax = 0u;  // 0053864C xor eax, eax
loc_0053864E:
    c.eax = R32(c.eax);  // 0053864E mov eax, [eax]
    Push(c, 0xE1C947CCu);  // 00538650 push 0xE1C947CC
    Push(c, c.eax);  // 00538655 push eax
    CallAt(c, R32(0x922188u), 0x0053865C);  // 00538656 call [0x00922188]
    c.esi = R32(c.esp + 0x68u);  // 0053865C mov esi, [esp+0x68]
    Push(c, 0x6730AE8u);  // 00538660 push 0x6730AE8
    Push(c, c.esi);  // 00538665 push esi
    CallAt(c, R32(0x922188u), 0x0053866C);  // 00538666 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0053866C add esp, 0x10
    Push(c, 0x80272Cu);  // 0053866F push 0x80272C
    c.ecx = c.esp + 0x64u;  // 00538674 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x0053867D);  // 00538678 call 0x0011EB50
    Push(c, c.ebx);  // 0053867D push ebx
    Push(c, 0x1u);  // 0053867E push 0x01
    Push(c, 0x25635B90u);  // 00538680 push 0x25635B90
    c.eax = c.esp + 0x6Cu;  // 00538685 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 00538689 push eax
    Push(c, c.esi);  // 0053868A push esi
    W32(c.esp + 0x6Cu, c.ebx);  // 0053868B mov [esp+0x6C], ebx
    CallAt(c, R32(0x9221E4u), 0x00538695);  // 0053868F call [0x009221E4]
    c.ecx = R32(0x921E04u);  // 00538695 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8F8u, c.eax);  // 0053869B mov [ecx+0x8F8], eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005386A1 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005386A4 add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 005386A7 lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, c.ebp);  // 005386AB mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x005386B4);  // 005386AF call 0x0011D640
    c.eax = 0x25635B90u;  // 005386B4 mov eax, 0x25635B90
    Push(c, c.eax);  // 005386B9 push eax
    Push(c, c.ecx);  // 005386BA push ecx
    c.eax = c.esp;  // 005386BB mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 005386BD mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 005386C1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005386C8);  // 005386C3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005386C8 add esp, 0x08
    Push(c, 0x80048Cu);  // 005386CB push 0x80048C
    c.ecx = c.esp + 0x64u;  // 005386D0 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x005386D9);  // 005386D4 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 005386D9 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 005386DF mov eax, [edx+0x7F8]
    Push(c, c.ebx);  // 005386E5 push ebx
    Push(c, 0x1u);  // 005386E6 push 0x01
    Push(c, 0x25635B90u);  // 005386E8 push 0x25635B90
    c.ecx = c.esp + 0x6Cu;  // 005386ED lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005386F1 push ecx
    Push(c, c.eax);  // 005386F2 push eax
    W32(c.esp + 0x6Cu, 0x1u);  // 005386F3 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221E4u), 0x00538701);  // 005386FB call [0x009221E4]
    c.edx = R32(0x921E04u);  // 00538701 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00538707 add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 0053870A lea ecx, [esp+0x60]
    W32(c.edx + 0x964u, c.eax);  // 0053870E mov [edx+0x964], eax
    W32(c.esp + 0x58u, c.ebp);  // 00538714 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0053871D);  // 00538718 call 0x0011D640
    c.eax = 0x25635B90u;  // 0053871D mov eax, 0x25635B90
    Push(c, c.eax);  // 00538722 push eax
    Push(c, c.ecx);  // 00538723 push ecx
    c.ecx = R32(0x921E04u);  // 00538724 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0053872A mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 00538730 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 00538732 mov [esp+0x68], esp
    W32(c.eax, c.edx);  // 00538736 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0053873D);  // 00538738 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0053873D add esp, 0x08
loc_00538740:
    Push(c, c.esi);  // 00538740 push esi
    CallAt(c, 0x0011DB20, 0x00538746);  // 00538741 call 0x0011DB20
    c.edi = c.eax;  // 00538746 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00538748 add esp, 0x04
    if (c.edi == c.ebx) {  // 0053874D jnz 0x00538754
        c.edi = 0x922E94u;  // 0053874F mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 00538754 push 0xCCEE5C1
    c.ecx = c.edi;  // 00538759 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00538760);  // 0053875B call 0x0011DB70
    if (c.eax == c.ebx) {  // 00538762 jnz 0x00538776
        c.eax = R32(0x922EB4u);  // 00538764 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00538769 push eax
        Push(c, 0xCCEE5C1u);  // 0053876A push 0xCCEE5C1
        c.ecx = c.edi;  // 0053876F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00538776);  // 00538771 call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) {  // 0053877C jz 0x0053878D
        Push(c, 0x3E4CCCCDu);  // 0053877E push 0x3E4CCCCD
        CallAt(c, 0x0011E4F0, 0x00538788);  // 00538783 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00538788 add esp, 0x04
        goto loc_00538740;  // 0053878B jmp 0x00538740
    }
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0053878D movss xmm0, dword ptr [0x0083EB3C]
    c.eax = 0x1u;  // 00538795 mov eax, 0x01
    W32(c.esp + 0x14u, c.eax);  // 0053879A mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ebx);  // 0053879E mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.eax);  // 005387A2 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005387A6 movss [esp+0x20], xmm0
    c.esp = c.esp;  // 005387AC lea esp, [esp]
loc_005387B0:
    Push(c, c.ecx);  // 005387B0 push ecx
    c.eax = c.esp;  // 005387B1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005387B3 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005387B7 mov [eax], esi
    CallAt(c, 0x00191290, 0x005387BE);  // 005387B9 call 0x00191290
    W8(c.eax, uint8_t(0x0u));  // 005387BE mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 005387C1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005387C3 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005387C7 mov [eax], esi
    CallAt(c, 0x001905D0, 0x005387CE);  // 005387C9 call 0x001905D0
    c.ebx = R32(c.eax);  // 005387CE mov ebx, [eax]
    c.esp = c.esp + 0x4u;  // 005387D0 add esp, 0x04
    Push(c, 0x7F63F0u);  // 005387D3 push 0x7F63F0
    c.ecx = c.esp + 0x28u;  // 005387D8 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005387E1);  // 005387DC call 0x0011EB50
    c.edi = c.eax;  // 005387E1 mov edi, eax
    c.eax = R32(0x921E04u);  // 005387E3 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 005387E8 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005387EE push ecx
    c.edx = c.esp + 0x48u;  // 005387EF lea edx, [esp+0x48]
    Push(c, c.edx);  // 005387F3 push edx
    W32(c.esp + 0x60u, 0x2u);  // 005387F4 mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x922B20u), 0x00538802);  // 005387FC call [0x00922B20]
    c.ecx = R32(c.eax);  // 00538802 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00538804 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00538807 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0053880A add esp, 0x08
    W32(c.esp + 0x2Cu, c.ecx);  // 0053880D mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00538811 movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 00538817 mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0053881B movss xmm1, dword ptr [esp+0x30]
    c.ecx = c.esp + 0x14u;  // 00538821 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00538825 push ecx
    W32(c.esp + 0x38u, c.eax);  // 00538826 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0053882A movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBC4u));  // 00538830 addss xmm0, [0x0083EBC4]
    c.edx = c.esp + 0x1Cu;  // 00538838 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0053883C push edx
    c.eax = c.esp + 0x24u;  // 0053883D lea eax, [esp+0x24]
    Push(c, c.eax);  // 00538841 push eax
    Push(c, c.edi);  // 00538842 push edi
    c.ecx = c.esp + 0x30u;  // 00538843 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00538847 push ecx
    c.edx = c.esp + 0x4Cu;  // 00538848 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0053884C push edx
    Push(c, c.ecx);  // 0053884D push ecx
    c.eax = c.esp;  // 0053884E mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00538850 mov [esp+0x44], esp
    Push(c, 0x534450u);  // 00538854 push 0x534450
    Push(c, 0x0u);  // 00538859 push 0x00
    Push(c, 0x0u);  // 0053885B push 0x00
    Push(c, 0x0u);  // 0053885D push 0x00
    Push(c, 0x0u);  // 0053885F push 0x00
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 00538861 movss [esp+0x68], xmm2
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 00538867 movss [esp+0x6C], xmm1
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0053886D movss [esp+0x70], xmm0
    W32(c.eax, c.esi);  // 00538873 mov [eax], esi
    CallAt(c, 0x00565530, 0x0053887A);  // 00538875 call 0x00565530
    c.esp = c.esp + 0x30u;  // 0053887A add esp, 0x30
    c.ecx = c.esp + 0x24u;  // 0053887D lea ecx, [esp+0x24]
    W32(c.esp + 0x58u, c.ebp);  // 00538881 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0053888A);  // 00538885 call 0x0011D640
    c.ebx = c.ebx;  // 0053888A lea ebx, [ebx]
loc_00538890:
    Push(c, c.ecx);  // 00538890 push ecx
    c.eax = c.esp;  // 00538891 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00538893 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00538897 mov [eax], esi
    CallAt(c, 0x001905D0, 0x0053889E);  // 00538899 call 0x001905D0
    c.ecx = R32(c.eax);  // 0053889E mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 005388A0 add esp, 0x04
    if (c.ebx == c.ecx) {  // 005388A5 jnz 0x005388B3
        Push(c, 0x0u);  // 005388A7 push 0x00
        CallAt(c, 0x0011E540, 0x005388AE);  // 005388A9 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005388AE add esp, 0x04
        goto loc_00538890;  // 005388B1 jmp 0x00538890
    }
    Push(c, 0xCD9E558Bu);  // 005388B3 push 0xCD9E558B
    Push(c, c.esi);  // 005388B8 push esi
    CallAt(c, R32(0x9221A4u), 0x005388BF);  // 005388B9 call [0x009221A4]
    Push(c, 0x2CF20DE4u);  // 005388BF push 0x2CF20DE4
    Push(c, c.esi);  // 005388C4 push esi
    CallAt(c, R32(0x9221A4u), 0x005388CB);  // 005388C5 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 005388CB mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8F8u);  // 005388D0 mov eax, [eax+0x8F8]
    Push(c, c.eax);  // 005388D6 push eax
    CallAt(c, R32(0x9221ECu), 0x005388DD);  // 005388D7 call [0x009221EC]
    Push(c, 0x3DCCCCCDu);  // 005388DD push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005388E7);  // 005388E2 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005388E7 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x964u);  // 005388ED mov eax, [ecx+0x964]
    Push(c, c.eax);  // 005388F3 push eax
    CallAt(c, R32(0x9221ECu), 0x005388FA);  // 005388F4 call [0x009221EC]
    c.esp = c.esp + 0x1Cu;  // 005388FA add esp, 0x1C
    Push(c, 0x80272Cu);  // 005388FD push 0x80272C
    c.ecx = c.esp + 0x64u;  // 00538902 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x0053890B);  // 00538906 call 0x0011EB50
    Push(c, 0x0u);  // 0053890B push 0x00
    Push(c, 0x1u);  // 0053890D push 0x01
    Push(c, 0x25635B90u);  // 0053890F push 0x25635B90
    c.edx = c.esp + 0x6Cu;  // 00538914 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00538918 push edx
    Push(c, c.esi);  // 00538919 push esi
    W32(c.esp + 0x6Cu, 0x3u);  // 0053891A mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221E4u), 0x00538928);  // 00538922 call [0x009221E4]
    c.ecx = R32(0x921E04u);  // 00538928 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8F8u, c.eax);  // 0053892E mov [ecx+0x8F8], eax
    c.esp = c.esp + 0x14u;  // 00538934 add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 00538937 lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, c.ebp);  // 0053893B mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x00538944);  // 0053893F call 0x0011D640
    c.eax = 0x25635B90u;  // 00538944 mov eax, 0x25635B90
    Push(c, c.eax);  // 00538949 push eax
    Push(c, c.ecx);  // 0053894A push ecx
    c.eax = c.esp;  // 0053894B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0053894D mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00538951 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00538958);  // 00538953 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00538958 add esp, 0x08
    Push(c, 0x80048Cu);  // 0053895B push 0x80048C
    c.ecx = c.esp + 0x14u;  // 00538960 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00538969);  // 00538964 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 00538969 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 0053896F mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 00538975 push 0x00
    Push(c, 0x1u);  // 00538977 push 0x01
    Push(c, 0x25635B90u);  // 00538979 push 0x25635B90
    c.ecx = c.esp + 0x1Cu;  // 0053897E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00538982 push ecx
    Push(c, c.eax);  // 00538983 push eax
    W32(c.esp + 0x6Cu, 0x4u);  // 00538984 mov dword ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221E4u), 0x00538992);  // 0053898C call [0x009221E4]
    c.edx = R32(0x921E04u);  // 00538992 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00538998 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0053899B lea ecx, [esp+0x10]
    W32(c.edx + 0x964u, c.eax);  // 0053899F mov [edx+0x964], eax
    W32(c.esp + 0x58u, c.ebp);  // 005389A5 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x005389AE);  // 005389A9 call 0x0011D640
    c.eax = 0x25635B90u;  // 005389AE mov eax, 0x25635B90
    Push(c, c.eax);  // 005389B3 push eax
    Push(c, c.ecx);  // 005389B4 push ecx
    c.ecx = R32(0x921E04u);  // 005389B5 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 005389BB mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 005389C1 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005389C3 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 005389C7 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005389CE);  // 005389C9 call 0x0011E570
    Push(c, 0x40400000u);  // 005389CE push 0x40400000
    Push(c, 0x0u);  // 005389D3 push 0x00
    CallAt(c, R32(0x922238u), 0x005389DB);  // 005389D5 call [0x00922238]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005389DB fadd [0x0083EBA8]
    c.esp = c.esp + 0xCu;  // 005389E1 add esp, 0x0C
    FstpF(c, c.esp);  // 005389E4 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005389EC);  // 005389E7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005389EC add esp, 0x04
    goto loc_005387B0;  // 005389EF jmp 0x005387B0
}

// BroLvl_kasserine_Ev06TanksShootMgBuddies_Wait_538A00 (00538A00): the texts script_origin, ev06_tanks_shoot_mg_buddies, Nebel_fire; calls ScriptString_FromText, ScriptString_Release, ScriptString_FromRep, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x922230, 0x9221C4, 0x9221DC, 0x922BA0, 0x922290, 0x922280, 0x92222C, 0x922414, 0x922794, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_Ev06TanksShootMgBuddies_Wait_538A00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00538A00 push 0xFFFFFFFF
    Push(c, 0x349D80u);  // 00538A02 push 0x349D80
    c.eax = R32(c.fs_base);  // 00538A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00538A0D push eax
    W32(c.fs_base, c.esp);  // 00538A0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00538A15 sub esp, 0x58
    Push(c, c.esi);  // 00538A18 push esi
    Push(c, c.edi);  // 00538A19 push edi
    Push(c, 0x83AB88u);  // 00538A1A push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 00538A1F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00538A28);  // 00538A23 call 0x0011EB50
    c.eax = R32(c.esp + 0x70u);  // 00538A28 mov eax, [esp+0x70]
    Push(c, c.eax);  // 00538A2C push eax
    c.ecx = c.esp + 0x1Cu;  // 00538A2D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00538A31 push ecx
    W32(c.esp + 0x70u, 0x0u);  // 00538A32 mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x922B20u), 0x00538A40);  // 00538A3A call [0x00922B20]
    c.edx = R32(c.eax);  // 00538A40 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00538A42 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00538A46 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00538A49 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 00538A4D mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00538A50 push 0x00
    c.eax = c.esp + 0x30u;  // 00538A52 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00538A56 push eax
    c.ecx = c.esp + 0x18u;  // 00538A57 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00538A5B push ecx
    W32(c.esp + 0x40u, c.edx);  // 00538A5C mov [esp+0x40], edx
    CallAt(c, R32(0x9222F0u), 0x00538A66);  // 00538A60 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00538A66 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00538A69 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 00538A6D mov edi, eax
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00538A6F mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00538A7C);  // 00538A77 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 00538A7C movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x0u);  // 00538A84 push 0x00
    c.ecx = c.esp + 0x60u;  // 00538A86 lea ecx, [esp+0x60]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00538A8A movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00538A90 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00538A96 movss [esp+0x18], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00538A9C movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00538AA2 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00538AA8 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, 0x0u);  // 00538AAE mov dword ptr [esp+0x50], 0x00
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00538AB6 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00538ABC movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00538AC2 movss [esp+0x5C], xmm0
    CallAt(c, 0x0011D5D0, 0x00538ACD);  // 00538AC8 call 0x0011D5D0
    Push(c, 0x3E99999Au);  // 00538ACD push 0x3E99999A
    W32(c.esp + 0x6Cu, 0x1u);  // 00538AD2 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x922230u), 0x00538AE0);  // 00538ADA call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00538AE0 fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 00538AE6 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00538AEE);  // 00538AE9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00538AEE add esp, 0x04
    Push(c, 0x802BA0u);  // 00538AF1 push 0x802BA0
    c.ecx = c.esp + 0xCu;  // 00538AF6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00538AFF);  // 00538AFA call 0x0011EB50
    Push(c, 0x0u);  // 00538AFF push 0x00
    Push(c, 0x0u);  // 00538B01 push 0x00
    Push(c, 0x0u);  // 00538B03 push 0x00
    c.edx = c.esp + 0x14u;  // 00538B05 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00538B09 push 0xD786B4C
    Push(c, c.edx);  // 00538B0E push edx
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 00538B0F mov byte ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00538B1A);  // 00538B14 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00538B1A add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00538B1D lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00538B21 mov esi, eax
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 00538B23 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x00538B2D);  // 00538B28 call 0x0011D640
    Push(c, 0x802B94u);  // 00538B2D push 0x802B94
    c.ecx = c.esp + 0xCu;  // 00538B32 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00538B3B);  // 00538B36 call 0x0011EB50
    Push(c, 0x0u);  // 00538B3B push 0x00
    Push(c, 0x0u);  // 00538B3D push 0x00
    Push(c, 0x0u);  // 00538B3F push 0x00
    c.eax = c.esp + 0x14u;  // 00538B41 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00538B45 push eax
    Push(c, c.esi);  // 00538B46 push esi
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00538B47 mov byte ptr [esp+0x7C], 0x03
    CallAt(c, R32(0x9221DCu), 0x00538B52);  // 00538B4C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00538B52 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00538B55 lea ecx, [esp+0x08]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 00538B59 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x00538B63);  // 00538B5E call 0x0011D640
    Push(c, 0x3FC00000u);  // 00538B63 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00538B6D);  // 00538B68 call 0x0011E4F0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x80u)));  // 00538B6D mov al, byte ptr [esp+0x80]
    c.esp = c.esp + 0x4u;  // 00538B74 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 00538B79 jz 0x00538D8A
        c.eax = R32(0x921E04u);  // 00538B7F mov eax, [0x00921E04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8FCu)));  // 00538B84 mov cl, byte ptr [eax+0x8FC]
        ua = (c.ecx & 0xFF);
        c.ecx = R32(c.eax + 0x7F8u);  // 00538B8C mov ecx, [eax+0x7F8]
        c.edx = c.esp + 0x30u;  // 00538B92 lea edx, [esp+0x30]
        Push(c, c.ecx);  // 00538B96 push ecx
        Push(c, c.edx);  // 00538B97 push edx
        if (ua == 0) {  // 00538B98 jnz 0x00538CA4
            CallAt(c, R32(0x922BA0u), 0x00538BA4);  // 00538B9E call [0x00922BA0]
            c.ecx = R32(c.eax);  // 00538BA4 mov ecx, [eax]
            LoadSS(c, 0, R32(0x922EB8u));  // 00538BA6 movss xmm0, dword ptr [0x00922EB8]
            W32(c.esp + 0x20u, c.ecx);  // 00538BAE mov [esp+0x20], ecx
            c.edx = R32(c.eax + 0x4u);  // 00538BB2 mov edx, [eax+0x04]
            W32(c.esp + 0x24u, c.edx);  // 00538BB5 mov [esp+0x24], edx
            c.eax = R32(c.eax + 0x8u);  // 00538BB9 mov eax, [eax+0x08]
            c.ecx = c.esp + 0x20u;  // 00538BBC lea ecx, [esp+0x20]
            Push(c, c.ecx);  // 00538BC0 push ecx
            c.edx = c.esp + 0x30u;  // 00538BC1 lea edx, [esp+0x30]
            Push(c, c.edx);  // 00538BC5 push edx
            W32(c.esp + 0x30u, c.eax);  // 00538BC6 mov [esp+0x30], eax
            W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00538BCA movss [esp+0x34], xmm0
            W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00538BD0 movss [esp+0x38], xmm0
            W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00538BD6 movss [esp+0x3C], xmm0
            CallAt(c, R32(0x922290u), 0x00538BE2);  // 00538BDC call [0x00922290]
            c.eax = R32(c.esp + 0x34u);  // 00538BE2 mov eax, [esp+0x34]
            c.ecx = R32(c.esp + 0x38u);  // 00538BE6 mov ecx, [esp+0x38]
            c.edx = R32(c.esp + 0x3Cu);  // 00538BEA mov edx, [esp+0x3C]
            W32(c.esp + 0x28u, c.eax);  // 00538BEE mov [esp+0x28], eax
            c.eax = R32(c.esp + 0x84u);  // 00538BF2 mov eax, [esp+0x84]
            W32(c.esp + 0x2Cu, c.ecx);  // 00538BF9 mov [esp+0x2C], ecx
            LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00538BFD movss xmm0, dword ptr [esp+0x2C]
            W32(c.esp + 0x8Cu, c.eax);  // 00538C03 mov [esp+0x8C], eax
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8Cu));  // 00538C0A mulss xmm0, [esp+0x8C]
            W32(c.esp + 0x8Cu, c.eax);  // 00538C13 mov [esp+0x8C], eax
            c.eax = R32(0x921E04u);  // 00538C1A mov eax, [0x00921E04]
            c.ecx = R32(c.eax + 0x7F8u);  // 00538C1F mov ecx, [eax+0x7F8]
            W32(c.esp + 0x30u, c.edx);  // 00538C25 mov [esp+0x30], edx
            W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00538C29 movss [esp+0x18], xmm0
            LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 00538C2F movss xmm0, dword ptr [esp+0x8C]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 00538C38 mulss xmm0, [esp+0x28]
            Push(c, c.ecx);  // 00538C3E push ecx
            c.edx = c.esp + 0x44u;  // 00538C3F lea edx, [esp+0x44]
            Push(c, c.edx);  // 00538C43 push edx
            W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00538C44 movss [esp+0x94], xmm0
            CallAt(c, R32(0x922B20u), 0x00538C53);  // 00538C4D call [0x00922B20]
            c.ecx = R32(c.eax);  // 00538C53 mov ecx, [eax]
            c.edx = R32(c.eax + 0x4u);  // 00538C55 mov edx, [eax+0x04]
            c.eax = R32(c.eax + 0x8u);  // 00538C58 mov eax, [eax+0x08]
            W32(c.esp + 0x3Cu, c.ecx);  // 00538C5B mov [esp+0x3C], ecx
            LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00538C5F movss xmm2, dword ptr [esp+0x3C]
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x94u));  // 00538C65 addss xmm2, [esp+0x94]
            W32(c.esp + 0x40u, c.edx);  // 00538C6E mov [esp+0x40], edx
            LoadSS(c, 1, R32(c.esp + 0x40u));  // 00538C72 movss xmm1, dword ptr [esp+0x40]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 00538C78 addss xmm1, [esp+0x20]
            W32(c.esp + 0x44u, c.eax);  // 00538C7E mov [esp+0x44], eax
            LoadSS(c, 0, R32(c.esp + 0x44u));  // 00538C82 movss xmm0, dword ptr [esp+0x44]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F8A14u));  // 00538C88 addss xmm0, [0x007F8A14]
            c.esp = c.esp + 0x18u;  // 00538C90 add esp, 0x18
            W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 00538C93 movss [esp+0x24], xmm2
            W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00538C99 movss [esp+0x28], xmm1
            goto loc_00538DAE;  // 00538C9F jmp 0x00538DAE
        }
        CallAt(c, R32(0x922B20u), 0x00538CAA);  // 00538CA4 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00538CAA mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00538CAC mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00538CAF mov eax, [eax+0x08]
        LoadSS(c, 0, R32(0x802B90u));  // 00538CB2 movss xmm0, dword ptr [0x00802B90]
        LoadSS(c, 1, R32(0x802B8Cu));  // 00538CBA movss xmm1, dword ptr [0x00802B8C]
        LoadSS(c, 2, R32(0x802B88u));  // 00538CC2 movss xmm2, dword ptr [0x00802B88]
        W32(c.esp + 0x2Cu, c.ecx);  // 00538CCA mov [esp+0x2C], ecx
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x2Cu);  // 00538CCE subss xmm2, [esp+0x2C]
        W32(c.esp + 0x30u, c.edx);  // 00538CD4 mov [esp+0x30], edx
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x30u);  // 00538CD8 subss xmm1, [esp+0x30]
        W32(c.esp + 0x34u, c.eax);  // 00538CDE mov [esp+0x34], eax
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 00538CE2 subss xmm0, [esp+0x34]
        c.ecx = c.esp + 0x20u;  // 00538CE8 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00538CEC push ecx
        c.edx = c.esp + 0x30u;  // 00538CED lea edx, [esp+0x30]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00538CF1 movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 00538CF7 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edx);  // 00538CFF push edx
        W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00538D00 movss [esp+0x28], xmm2
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00538D06 movss [esp+0x2C], xmm1
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00538D0C movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00538D12 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00538D18 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x922280u), 0x00538D24);  // 00538D1E call [0x00922280]
        c.eax = R32(c.esp + 0x34u);  // 00538D24 mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 00538D28 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 00538D2C mov edx, [esp+0x3C]
        W32(c.esp + 0x28u, c.eax);  // 00538D30 mov [esp+0x28], eax
        c.eax = R32(c.esp + 0x84u);  // 00538D34 mov eax, [esp+0x84]
        W32(c.esp + 0x2Cu, c.ecx);  // 00538D3B mov [esp+0x2C], ecx
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00538D3F movss xmm0, dword ptr [esp+0x2C]
        W32(c.esp + 0x8Cu, c.eax);  // 00538D45 mov [esp+0x8C], eax
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8Cu));  // 00538D4C mulss xmm0, [esp+0x8C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x802B84u);  // 00538D55 subss xmm0, [0x00802B84]
        W32(c.esp + 0x8Cu, c.eax);  // 00538D5D mov [esp+0x8C], eax
        LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 00538D64 movss xmm1, dword ptr [esp+0x8C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 00538D6D mulss xmm1, [esp+0x28]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x802B80u);  // 00538D73 subss xmm1, [0x00802B80]
        c.esp = c.esp + 0x10u;  // 00538D7B add esp, 0x10
        W32(c.esp + 0x20u, c.edx);  // 00538D7E mov [esp+0x20], edx
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00538D82 movss [esp+0x24], xmm1
        goto loc_00538DA0;  // 00538D88 jmp 0x00538DA0
    }
    LoadSS(c, 0, R32(0x802B88u));  // 00538D8A movss xmm0, dword ptr [0x00802B88]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00538D92 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x802B8Cu));  // 00538D98 movss xmm0, dword ptr [0x00802B8C]
loc_00538DA0:
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00538DA0 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x802B7Cu));  // 00538DA6 movss xmm0, dword ptr [0x00802B7C]
loc_00538DAE:
    c.esi = R32(c.esp + 0x78u);  // 00538DAE mov esi, [esp+0x78]
    ua = c.esi; ub = 0x4u;
    c.eax = R32(c.esp + 0x24u);  // 00538DB5 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00538DB9 mov ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00538DBD movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 00538DC3 mov edx, [esp+0x2C]
    W32(c.esp + 0x18u, c.eax);  // 00538DC7 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 00538DCB mov [esp+0x1C], ecx
    W32(c.esp + 0x20u, c.edx);  // 00538DCF mov [esp+0x20], edx
    if (ua > ub) goto loc_00538EB3;  // 00538DD3 jnbe 0x00538EB3
    switch (R32(c.esi * 4 + 0x538F70u)) {  // 00538DD9 jmp [esi*4+0x538F70]
    case 0x538EA7u: goto loc_00538EA7;
    case 0x538DE0u: goto loc_00538DE0;
    case 0x538E0Au: goto loc_00538E0A;
    case 0x538E36u: goto loc_00538E36;
    case 0x538E45u: goto loc_00538E45;
    default: return Jump(c, R32(c.esi * 4 + 0x538F70u));
    }
loc_00538DE0:
    Push(c, 0xC8u);  // 00538DE0 push 0xC8
    CallAt(c, R32(0x92222Cu), 0x00538DEB);  // 00538DE5 call [0x0092222C]
    Push(c, 0xC8u);  // 00538DEB push 0xC8
    c.esi = c.eax + 0xC8u;  // 00538DF0 lea esi, [eax+0xC8]
    CallAt(c, R32(0x92222Cu), 0x00538DFC);  // 00538DF6 call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 00538DFC add esp, 0x08
    c.eax = c.eax + 0xC8u;  // 00538DFF add eax, 0xC8
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00538E04 cvtsi2ss xmm0, eax
    goto loc_00538E6F;  // 00538E08 jmp 0x00538E6F
loc_00538E0A:
    Push(c, 0xC8u);  // 00538E0A push 0xC8
    CallAt(c, R32(0x92222Cu), 0x00538E15);  // 00538E0F call [0x0092222C]
    c.eax = 0u - c.eax;  // 00538E15 neg eax
    Push(c, 0xC8u);  // 00538E17 push 0xC8
    c.esi = c.eax + 0xC8u;  // 00538E1C lea esi, [eax+0xC8]
    CallAt(c, R32(0x92222Cu), 0x00538E28);  // 00538E22 call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 00538E28 add esp, 0x08
    c.eax = c.eax + 0xC8u;  // 00538E2B add eax, 0xC8
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00538E30 cvtsi2ss xmm0, eax
    goto loc_00538E6F;  // 00538E34 jmp 0x00538E6F
loc_00538E36:
    Push(c, 0xC8u);  // 00538E36 push 0xC8
    CallAt(c, R32(0x92222Cu), 0x00538E41);  // 00538E3B call [0x0092222C]
    c.eax = 0u - c.eax;  // 00538E41 neg eax
    goto loc_00538E50;  // 00538E43 jmp 0x00538E50
loc_00538E45:
    Push(c, 0xC8u);  // 00538E45 push 0xC8
    CallAt(c, R32(0x92222Cu), 0x00538E50);  // 00538E4A call [0x0092222C]
loc_00538E50:
    Push(c, 0xC8u);  // 00538E50 push 0xC8
    c.esi = c.eax + 0xC8u;  // 00538E55 lea esi, [eax+0xC8]
    CallAt(c, R32(0x92222Cu), 0x00538E61);  // 00538E5B call [0x0092222C]
    c.ecx = 0xC8u;  // 00538E61 mov ecx, 0xC8
    c.esp = c.esp + 0x8u;  // 00538E66 add esp, 0x08
    c.ecx = c.ecx - c.eax;  // 00538E69 sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00538E6B cvtsi2ss xmm0, ecx
loc_00538E6F:
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00538E6F movss xmm1, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 00538E75 addss xmm0, [esp+0x18]
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 00538E7B movss xmm3, dword ptr [esp+0x20]
    c.xmm[2].f[0] = float(int32_t(c.esi));  // 00538E81 cvtsi2ss xmm2, esi
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00538E85 addss xmm1, xmm2
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00538E89 movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 00538E8F mov eax, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00538E93 movss [esp+0x28], xmm1
    c.ecx = R32(c.esp + 0x28u);  // 00538E99 mov ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 00538E9D movss [esp+0x2C], xmm3
    c.edx = R32(c.esp + 0x2Cu);  // 00538EA3 mov edx, [esp+0x2C]
loc_00538EA7:
    W32(c.esp + 0xCu, c.eax);  // 00538EA7 mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.ecx);  // 00538EAB mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 00538EAF mov [esp+0x14], edx
loc_00538EB3:
    c.eax = R32(0x922E84u);  // 00538EB3 mov eax, [0x00922E84]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00538EB8 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x802728u);  // 00538EBE subss xmm0, [0x00802728]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00538EC6 movss xmm1, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 00538ECC movss xmm2, dword ptr [esp+0x0C]
    Push(c, c.eax);  // 00538ED2 push eax
    Push(c, 0x0u);  // 00538ED3 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00538ED5 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00538ED9 push ecx
    c.edx = c.esp + 0x18u;  // 00538EDA lea edx, [esp+0x18]
    Push(c, c.edx);  // 00538EDE push edx
    c.eax = c.esp + 0x4Cu;  // 00538EDF lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00538EE3 push eax
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 00538EE4 movss [esp+0x38], xmm2
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 00538EEA movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00538EF0 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922414u), 0x00538EFC);  // 00538EF6 call [0x00922414]
    Push(c, 0x0u);  // 00538EFC push 0x00
    Push(c, 0x0u);  // 00538EFE push 0x00
    Push(c, 0x3DCCCCCDu);  // 00538F00 push 0x3DCCCCCD
    c.ecx = c.esp + 0x60u;  // 00538F05 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00538F09 push ecx
    Push(c, c.edi);  // 00538F0A push edi
    CallAt(c, R32(0x922794u), 0x00538F11);  // 00538F0B call [0x00922794]
    Push(c, 0x10u);  // 00538F11 push 0x10
    CallAt(c, R32(0x922928u), 0x00538F19);  // 00538F13 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 00538F19 add esp, 0x2C
    if (c.eax != 0) {  // 00538F1E jz 0x00538F39
        W32(c.eax, 0x7F4A1Cu);  // 00538F20 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x535120u);  // 00538F26 mov dword ptr [eax+0x04], 0x535120
        W32(c.eax + 0x8u, c.edi);  // 00538F2D mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x100u);  // 00538F30 mov dword ptr [eax+0x0C], 0x100
        goto loc_00538F3B;  // 00538F37 jmp 0x00538F3B
    }
    c.eax = 0u;  // 00538F39 xor eax, eax
loc_00538F3B:
    Push(c, 0x0u);  // 00538F3B push 0x00
    Push(c, c.eax);  // 00538F3D push eax
    Push(c, c.edi);  // 00538F3E push edi
    Push(c, 0x0u);  // 00538F3F push 0x00
    Push(c, 0x0u);  // 00538F41 push 0x00
    Push(c, 0x0u);  // 00538F43 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00538F4B);  // 00538F45 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00538F4B add esp, 0x18
    c.ecx = c.esp + 0x5Cu;  // 00538F4E lea ecx, [esp+0x5C]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00538F52 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00538F5F);  // 00538F5A call 0x0011D640
    c.ecx = R32(c.esp + 0x60u);  // 00538F5F mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 00538F63 pop edi
    W32(c.fs_base, c.ecx);  // 00538F64 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00538F6B pop esi
    c.esp = c.esp + 0x64u;  // 00538F6C add esp, 0x64
    return Ret(c);  // 00538F6F ret
}

// BroLvl_kasserine_HanomagMg42_Wait_53BEE0 (0053BEE0): the texts mg42_bipod_stand, misc_mg42, axis, w_ge_mg42_nobipod, tag_barrel, hanomag_gunner, tag_gunner; calls ScriptString_FromText, ScrNative_GetField2F68C7A5, ScriptString_Release, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, Scr_Wait; the script interface's 0x922300, 0x9225A4, 0x922598, 0x922590, 0x9225A0, 0x922548, 0x9224F4, 0x922BA0, 0x922BA4, 0x922584, 0x9221C4, 0x922520, 0x922B94, 0x922E0C, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_HanomagMg42_Wait_53BEE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0053BEE0 push 0xFFFFFFFF
    Push(c, 0x349FFEu);  // 0053BEE2 push 0x349FFE
    c.eax = R32(c.fs_base);  // 0053BEE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053BEED push eax
    W32(c.fs_base, c.esp);  // 0053BEEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0053BEF5 sub esp, 0x24
    Push(c, c.ebx);  // 0053BEF8 push ebx
    Push(c, c.ebp);  // 0053BEF9 push ebp
    Push(c, c.esi);  // 0053BEFA push esi
    Push(c, c.edi);  // 0053BEFB push edi
    Push(c, 0x802DC8u);  // 0053BEFC push 0x802DC8
    c.ecx = c.esp + 0x18u;  // 0053BF01 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0053BF0A);  // 0053BF05 call 0x0011EB50
    Push(c, 0x839E80u);  // 0053BF0A push 0x839E80
    c.ecx = c.esp + 0x14u;  // 0053BF0F lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x0u);  // 0053BF13 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x0053BF20);  // 0053BF1B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0053BF20 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0053BF23 push 0x00
    c.eax = c.esp + 0x18u;  // 0053BF25 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0053BF29 push eax
    c.ecx = c.esp + 0x24u;  // 0053BF2A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0053BF2E push ecx
    c.edx = c.esp + 0x1Cu;  // 0053BF2F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0053BF33 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0053BF34 mov byte ptr [esp+0x4C], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0053BF39 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0053BF3F movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0053BF45 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922300u), 0x0053BF51);  // 0053BF4B call [0x00922300]
    c.esi = R32(c.esp + 0x54u);  // 0053BF51 mov esi, [esp+0x54]
    c.esp = c.esp + 0xCu;  // 0053BF55 add esp, 0x0C
    c.edi = c.eax;  // 0053BF58 mov edi, eax
    c.eax = c.esp;  // 0053BF5A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0053BF5C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0053BF60 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053BF67);  // 0053BF62 call 0x0012D8B0
    c.esp = c.esp + 0x4u;  // 0053BF67 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0053BF6A lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 0053BF6E mov [eax], edi
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0053BF70 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0053BF7A);  // 0053BF75 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0053BF7A or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0053BF7D lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 0053BF81 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053BF8A);  // 0053BF85 call 0x0011D640
    Push(c, c.ecx);  // 0053BF8A push ecx
    c.eax = c.esp;  // 0053BF8B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0053BF8D mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0053BF91 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053BF98);  // 0053BF93 call 0x0012D8B0
    c.eax = R32(c.eax);  // 0053BF98 mov eax, [eax]
    c.ecx = c.esp;  // 0053BF9A mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0053BF9C mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 0053BFA0 mov [ecx], eax
    CallAt(c, 0x001904F0, 0x0053BFA7);  // 0053BFA2 call 0x001904F0
    LoadSS(c, 0, R32(0x83EB20u));  // 0053BFA7 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 0053BFAF movss [eax], xmm0
    c.eax = c.esp;  // 0053BFB3 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0053BFB5 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0053BFB9 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053BFC0);  // 0053BFBB call 0x0012D8B0
    c.edx = R32(c.eax);  // 0053BFC0 mov edx, [eax]
    c.ecx = c.esp;  // 0053BFC2 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0053BFC4 mov [esp+0x48], esp
    W32(c.ecx, c.edx);  // 0053BFC8 mov [ecx], edx
    CallAt(c, 0x0018FB10, 0x0053BFCF);  // 0053BFCA call 0x0018FB10
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0053BFCF movss xmm0, dword ptr [0x007BD0C8]
    W32(c.eax, c.xmm[0].u[0]);  // 0053BFD7 movss [eax], xmm0
    c.eax = c.esp;  // 0053BFDB mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0053BFDD mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0053BFE1 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053BFE8);  // 0053BFE3 call 0x0012D8B0
    c.eax = R32(c.eax);  // 0053BFE8 mov eax, [eax]
    c.ecx = c.esp;  // 0053BFEA mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0053BFEC mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 0053BFF0 mov [ecx], eax
    CallAt(c, 0x00194630, 0x0053BFF7);  // 0053BFF2 call 0x00194630
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0053BFF7 movss xmm0, dword ptr [0x007BD0C8]
    W32(c.eax, c.xmm[0].u[0]);  // 0053BFFF movss [eax], xmm0
    c.eax = c.esp;  // 0053C003 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0053C005 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0053C009 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053C010);  // 0053C00B call 0x0012D8B0
    W32(c.esp + 0x48u, c.esp);  // 0053C010 mov [esp+0x48], esp
    c.edx = R32(c.eax);  // 0053C014 mov edx, [eax]
    c.ecx = c.esp;  // 0053C016 mov ecx, esp
    W32(c.ecx, c.edx);  // 0053C018 mov [ecx], edx
    CallAt(c, 0x00193310, 0x0053C01F);  // 0053C01A call 0x00193310
    LoadSS(c, 0, R32(0x83ECE8u));  // 0053C01F movss xmm0, dword ptr [0x0083ECE8]
    W32(c.eax, c.xmm[0].u[0]);  // 0053C027 movss [eax], xmm0
    c.eax = c.esp;  // 0053C02B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0053C02D mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0053C031 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053C038);  // 0053C033 call 0x0012D8B0
    c.eax = R32(c.eax);  // 0053C038 mov eax, [eax]
    Push(c, 0x3DCCCCCDu);  // 0053C03A push 0x3DCCCCCD
    Push(c, c.eax);  // 0053C03F push eax
    CallAt(c, R32(0x9225A4u), 0x0053C046);  // 0053C040 call [0x009225A4]
    c.esp = c.esp + 0xCu;  // 0053C046 add esp, 0x0C
    Push(c, 0x83208Cu);  // 0053C049 push 0x83208C
    c.ecx = c.esp + 0x48u;  // 0053C04E lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0053C057);  // 0053C052 call 0x0011EB50
    Push(c, c.ecx);  // 0053C057 push ecx
    c.eax = c.esp;  // 0053C058 mov eax, esp
    W32(c.esp + 0x40u, 0x2u);  // 0053C05A mov dword ptr [esp+0x40], 0x02
    W32(c.esp + 0x1Cu, c.esp);  // 0053C062 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0053C066 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053C06D);  // 0053C068 call 0x0012D8B0
    c.eax = R32(c.eax);  // 0053C06D mov eax, [eax]
    c.ecx = c.esp + 0x48u;  // 0053C06F lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0053C073 push ecx
    Push(c, c.eax);  // 0053C074 push eax
    CallAt(c, R32(0x922598u), 0x0053C07B);  // 0053C075 call [0x00922598]
    c.esp = c.esp + 0xCu;  // 0053C07B add esp, 0x0C
    c.ecx = c.esp + 0x44u;  // 0053C07E lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 0053C082 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053C08B);  // 0053C086 call 0x0011D640
    Push(c, c.ecx);  // 0053C08B push ecx
    c.eax = c.esp;  // 0053C08C mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0053C08E mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0053C092 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053C099);  // 0053C094 call 0x0012D8B0
    c.edx = R32(0x921E04u);  // 0053C099 mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x7F8u);  // 0053C09F mov ecx, [edx+0x7F8]
    c.eax = R32(c.eax);  // 0053C0A5 mov eax, [eax]
    Push(c, c.ecx);  // 0053C0A7 push ecx
    Push(c, c.eax);  // 0053C0A8 push eax
    CallAt(c, R32(0x922590u), 0x0053C0AF);  // 0053C0A9 call [0x00922590]
    c.esp = c.esp + 0x8u;  // 0053C0AF add esp, 0x08
    c.eax = c.esp;  // 0053C0B2 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0053C0B4 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0053C0B8 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053C0BF);  // 0053C0BA call 0x0012D8B0
    c.eax = R32(c.eax);  // 0053C0BF mov eax, [eax]
    Push(c, c.eax);  // 0053C0C1 push eax
    CallAt(c, R32(0x9225A0u), 0x0053C0C8);  // 0053C0C2 call [0x009225A0]
    c.esp = c.esp + 0x8u;  // 0053C0C8 add esp, 0x08
    Push(c, 0x802DB4u);  // 0053C0CB push 0x802DB4
    c.ecx = c.esp + 0x48u;  // 0053C0D0 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0053C0D9);  // 0053C0D4 call 0x0011EB50
    Push(c, c.ecx);  // 0053C0D9 push ecx
    c.eax = c.esp;  // 0053C0DA mov eax, esp
    W32(c.esp + 0x40u, 0x3u);  // 0053C0DC mov dword ptr [esp+0x40], 0x03
    W32(c.esp + 0x1Cu, c.esp);  // 0053C0E4 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0053C0E8 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053C0EF);  // 0053C0EA call 0x0012D8B0
    c.eax = R32(c.eax);  // 0053C0EF mov eax, [eax]
    Push(c, 0x0u);  // 0053C0F1 push 0x00
    c.ecx = c.esp + 0x4Cu;  // 0053C0F3 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0053C0F7 push ecx
    Push(c, c.eax);  // 0053C0F8 push eax
    CallAt(c, R32(0x922548u), 0x0053C0FF);  // 0053C0F9 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 0053C0FF add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 0053C102 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 0053C106 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053C10F);  // 0053C10A call 0x0011D640
    Push(c, 0x838A28u);  // 0053C10F push 0x838A28
    c.ecx = c.esp + 0x48u;  // 0053C114 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0053C11D);  // 0053C118 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0053C11D xorps xmm0, xmm0
    W32(c.esp + 0x3Cu, 0x4u);  // 0053C120 mov dword ptr [esp+0x3C], 0x04
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0053C128 movss [esp+0x1C], xmm0
    Push(c, c.ecx);  // 0053C12E push ecx
    c.eax = c.esp;  // 0053C12F mov eax, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0053C131 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0053C137 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0053C13D movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0053C143 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0053C149 movss [esp+0x34], xmm0
    W32(c.esp + 0x1Cu, c.esp);  // 0053C14F mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0053C153 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053C15A);  // 0053C155 call 0x0012D8B0
    c.eax = R32(c.eax);  // 0053C15A mov eax, [eax]
    Push(c, 0x0u);  // 0053C15C push 0x00
    c.edx = c.esp + 0x24u;  // 0053C15E lea edx, [esp+0x24]
    Push(c, c.edx);  // 0053C162 push edx
    c.ecx = c.esp + 0x34u;  // 0053C163 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0053C167 push ecx
    c.edx = c.esp + 0x54u;  // 0053C168 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0053C16C push edx
    Push(c, c.esi);  // 0053C16D push esi
    Push(c, c.eax);  // 0053C16E push eax
    CallAt(c, R32(0x9224F4u), 0x0053C175);  // 0053C16F call [0x009224F4]
    c.esp = c.esp + 0x1Cu;  // 0053C175 add esp, 0x1C
    c.ecx = c.esp + 0x44u;  // 0053C178 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 0053C17C mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053C185);  // 0053C180 call 0x0011D640
    c.eax = c.esp + 0x1Cu;  // 0053C185 lea eax, [esp+0x1C]
    Push(c, c.esi);  // 0053C189 push esi
    Push(c, c.eax);  // 0053C18A push eax
    CallAt(c, R32(0x922BA0u), 0x0053C191);  // 0053C18B call [0x00922BA0]
    c.ecx = R32(c.eax + 0x8u);  // 0053C191 mov ecx, [eax+0x08]
    c.ebp = R32(c.eax);  // 0053C194 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0053C196 mov ebx, [eax+0x04]
    c.esp = c.esp + 0x4u;  // 0053C199 add esp, 0x04
    c.eax = c.esp;  // 0053C19C mov eax, esp
    W32(c.esp + 0x34u, c.ecx);  // 0053C19E mov [esp+0x34], ecx
    W32(c.esp + 0x48u, c.esp);  // 0053C1A2 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0053C1A6 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053C1AD);  // 0053C1A8 call 0x0012D8B0
    c.ecx = R32(c.esp + 0x34u);  // 0053C1AD mov ecx, [esp+0x34]
    c.esp = c.esp - 0x8u;  // 0053C1B1 sub esp, 0x08
    c.edx = c.esp;  // 0053C1B4 mov edx, esp
    W32(c.edx, c.ebp);  // 0053C1B6 mov [edx], ebp
    W32(c.edx + 0x4u, c.ebx);  // 0053C1B8 mov [edx+0x04], ebx
    W32(c.edx + 0x8u, c.ecx);  // 0053C1BB mov [edx+0x08], ecx
    c.edx = R32(c.eax);  // 0053C1BE mov edx, [eax]
    Push(c, c.edx);  // 0053C1C0 push edx
    CallAt(c, R32(0x922BA4u), 0x0053C1C7);  // 0053C1C1 call [0x00922BA4]
    c.esp = c.esp + 0xCu;  // 0053C1C7 add esp, 0x0C
    c.eax = c.esp;  // 0053C1CA mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0053C1CC mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0053C1D0 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0053C1D7);  // 0053C1D2 call 0x0012D8B0
    c.eax = R32(c.eax);  // 0053C1D7 mov eax, [eax]
    Push(c, 0xAD76F051u);  // 0053C1D9 push 0xAD76F051
    Push(c, c.eax);  // 0053C1DE push eax
    CallAt(c, R32(0x922584u), 0x0053C1E5);  // 0053C1DF call [0x00922584]
    c.esp = c.esp + 0xCu;  // 0053C1E5 add esp, 0x0C
    Push(c, 0x802DA4u);  // 0053C1E8 push 0x802DA4
    c.ecx = c.esp + 0x48u;  // 0053C1ED lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0053C1F6);  // 0053C1F1 call 0x0011EB50
    Push(c, 0x0u);  // 0053C1F6 push 0x00
    Push(c, 0x0u);  // 0053C1F8 push 0x00
    Push(c, 0x0u);  // 0053C1FA push 0x00
    c.eax = c.esp + 0x50u;  // 0053C1FC lea eax, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 0053C200 push 0xD786B4C
    Push(c, c.eax);  // 0053C205 push eax
    W32(c.esp + 0x50u, 0x5u);  // 0053C206 mov dword ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221C4u), 0x0053C214);  // 0053C20E call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0053C214 mov ecx, [0x00921E04]
    W32(c.ecx + 0x880u, c.eax);  // 0053C21A mov [ecx+0x880], eax
    c.esp = c.esp + 0x14u;  // 0053C220 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0053C223 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 0053C227 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053C230);  // 0053C22B call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053C230 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x880u);  // 0053C236 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0053C23C push 0x00
    Push(c, c.eax);  // 0053C23E push eax
    CallAt(c, R32(0x922520u), 0x0053C245);  // 0053C23F call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0053C245 mov ecx, [0x00921E04]
    W32(c.ecx + 0x880u, c.eax);  // 0053C24B mov [ecx+0x880], eax
    c.edx = R32(0x921E04u);  // 0053C251 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x880u);  // 0053C257 mov eax, [edx+0x880]
    Push(c, 0x1C2u);  // 0053C25D push 0x1C2
    Push(c, c.eax);  // 0053C262 push eax
    CallAt(c, R32(0x922B94u), 0x0053C269);  // 0053C263 call [0x00922B94]
    c.ecx = R32(0x921E04u);  // 0053C269 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x880u);  // 0053C26F mov edx, [ecx+0x880]
    Push(c, 0x1u);  // 0053C275 push 0x01
    Push(c, c.edx);  // 0053C277 push edx
    CallAt(c, R32(0x922E0Cu), 0x0053C27E);  // 0053C278 call [0x00922E0C]
    c.esp = c.esp + 0x18u;  // 0053C27E add esp, 0x18
    Push(c, 0x7FA47Cu);  // 0053C281 push 0x7FA47C
    c.ecx = c.esp + 0x48u;  // 0053C286 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0053C28F);  // 0053C28A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0053C28F xorps xmm0, xmm0
    c.eax = R32(0x921E04u);  // 0053C292 mov eax, [0x00921E04]
    Push(c, 0x0u);  // 0053C297 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 0053C299 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0053C29D push ecx
    c.edx = c.esp + 0x24u;  // 0053C29E lea edx, [esp+0x24]
    Push(c, c.edx);  // 0053C2A2 push edx
    c.ecx = c.esp + 0x50u;  // 0053C2A3 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0053C2A7 push ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0053C2A8 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0053C2AE movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0053C2B4 movss [esp+0x40], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0053C2BA movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0053C2C0 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0053C2C6 movss [esp+0x34], xmm0
    c.eax = R32(c.eax + 0x880u);  // 0053C2CC mov eax, [eax+0x880]
    Push(c, c.esi);  // 0053C2D2 push esi
    Push(c, c.eax);  // 0053C2D3 push eax
    W32(c.esp + 0x54u, 0x6u);  // 0053C2D4 mov dword ptr [esp+0x54], 0x06
    CallAt(c, R32(0x9224F4u), 0x0053C2E2);  // 0053C2DC call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0053C2E2 add esp, 0x18
    c.ecx = c.esp + 0x44u;  // 0053C2E5 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 0053C2E9 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053C2F2);  // 0053C2ED call 0x0011D640
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x48u)));  // 0053C2F2 cvtsi2ss xmm0, [esp+0x48]
    Push(c, c.ecx);  // 0053C2F8 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0053C2F9 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0053C303);  // 0053C2FE call 0x0011E4F0
    Push(c, 0xCu);  // 0053C303 push 0x0C
    CallAt(c, R32(0x922928u), 0x0053C30B);  // 0053C305 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0053C30B add esp, 0x08
    if (c.eax != 0) {  // 0053C310 jz 0x0053C324
        W32(c.eax, 0x7F5BA0u);  // 0053C312 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532D70u);  // 0053C318 mov dword ptr [eax+0x04], 0x532D70
        W32(c.eax + 0x8u, c.esi);  // 0053C31F mov [eax+0x08], esi
        goto loc_0053C326;  // 0053C322 jmp 0x0053C326
    }
    c.eax = 0u;  // 0053C324 xor eax, eax
loc_0053C326:
    Push(c, 0x0u);  // 0053C326 push 0x00
    Push(c, c.eax);  // 0053C328 push eax
    Push(c, c.esi);  // 0053C329 push esi
    Push(c, 0x0u);  // 0053C32A push 0x00
    Push(c, 0x0u);  // 0053C32C push 0x00
    Push(c, 0x0u);  // 0053C32E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053C336);  // 0053C330 call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 0053C336 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 0053C33A add esp, 0x18
    c.edi = Pop(c);  // 0053C33D pop edi
    c.esi = Pop(c);  // 0053C33E pop esi
    c.ebp = Pop(c);  // 0053C33F pop ebp
    W32(c.fs_base, c.ecx);  // 0053C340 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053C347 pop ebx
    c.esp = c.esp + 0x30u;  // 0053C348 add esp, 0x30
    return Ret(c);  // 0053C34B ret
}

// BroLvl_kasserine_ev05_ev05_respawn_buddies_WaitNotify_541D40 (00541D40): the texts kasserine_ev05::ev05_respawn_buddies, ev05_buddy0, _replacer, finished spawning; calls Scr_HashName, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrString_AppendInt, ScriptString_ConcatText, ScrString_CopyAppendInt, ScriptString_Release, DynArray_Resize, ScrWait_NotifyName; the script interface's 0x9221C0, 0x922B20, 0x9221C4, 0x922520, 0x92268C, 0x922CAC, 0x922CA4, 0x9221BC; an SEH frame
void BroLvl_kasserine_ev05_ev05_respawn_buddies_WaitNotify_541D40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 00541D40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00541D46 push 0xFFFFFFFF
    Push(c, 0x34A6DEu);  // 00541D48 push 0x34A6DE
    Push(c, c.eax);  // 00541D4D push eax
    c.eax = R32(0x921E04u);  // 00541D4E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00541D53 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x8C0u);  // 00541D5A mov ecx, [eax+0x8C0]
    c.esp = c.esp - 0x30u;  // 00541D60 sub esp, 0x30
    ua = c.ecx; ub = 0x5u;
    Push(c, c.ebx);  // 00541D66 push ebx
    Push(c, c.ebp);  // 00541D67 push ebp
    Push(c, c.esi);  // 00541D68 push esi
    Push(c, c.edi);  // 00541D69 push edi
    if (ua != ub) goto loc_00542116;  // 00541D6A jnz 0x00542116
    c.ecx = c.esp + 0x20u;  // 00541D70 lea ecx, [esp+0x20]
    Push(c, 0x803A14u);  // 00541D74 push 0x803A14
    Push(c, c.ecx);  // 00541D79 push ecx
    CallAt(c, 0x0011D890, 0x00541D7F);  // 00541D7A call 0x0011D890
    c.eax = R32(c.eax);  // 00541D7F mov eax, [eax]
    c.esi = R32(c.esp + 0x58u);  // 00541D81 mov esi, [esp+0x58]
    Push(c, c.eax);  // 00541D85 push eax
    Push(c, 0x6730AE8u);  // 00541D86 push 0x6730AE8
    Push(c, c.esi);  // 00541D8B push esi
    CallAt(c, R32(0x9221C0u), 0x00541D92);  // 00541D8C call [0x009221C0]
    Push(c, c.esi);  // 00541D92 push esi
    CallAt(c, 0x0011DB20, 0x00541D98);  // 00541D93 call 0x0011DB20
    c.esi = c.eax;  // 00541D98 mov esi, eax
    c.esp = c.esp + 0x18u;  // 00541D9A add esp, 0x18
    if (c.esi == 0) {  // 00541D9F jnz 0x00541DA6
        c.esi = 0x922E94u;  // 00541DA1 mov esi, 0x922E94
    }
    Push(c, 0xB9CA76FBu);  // 00541DA6 push 0xB9CA76FB
    c.ecx = c.esi;  // 00541DAB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00541DB2);  // 00541DAD call 0x0011DB70
    if (c.eax == 0) {  // 00541DB4 jnz 0x00541DC8
        c.eax = R32(0x922EC0u);  // 00541DB6 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00541DBB push eax
        Push(c, 0xB9CA76FBu);  // 00541DBC push 0xB9CA76FB
        c.ecx = c.esi;  // 00541DC1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00541DC8);  // 00541DC3 call 0x0011EA10
    }
    c.edx = R32(0x921E04u);  // 00541DC8 mov edx, [0x00921E04]
    c.esi = R32(c.eax);  // 00541DCE mov esi, [eax]
    c.eax = R32(c.edx + 0x7F8u);  // 00541DD0 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00541DD6 push eax
    c.ecx = c.esp + 0x38u;  // 00541DD7 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00541DDB push ecx
    CallAt(c, R32(0x922B20u), 0x00541DE2);  // 00541DDC call [0x00922B20]
    c.edx = R32(c.eax);  // 00541DE2 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00541DE4 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00541DE7 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 00541DEB mov edx, [eax+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 00541DEE mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00541DF2 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00541DF8 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x803A10u);
    W32(c.esp + 0x30u, c.edx);  // 00541E02 mov [esp+0x30], edx
    if (fa > fb) {  // 00541E06 jbe 0x00541E0C
        c.edi = 0u;  // 00541E08 xor edi, edi
        goto loc_00541E11;  // 00541E0A jmp 0x00541E11
    }
    c.edi = 0x1u;  // 00541E0C mov edi, 0x01
loc_00541E11:
    Push(c, c.esi);  // 00541E11 push esi
    c.eax = c.esp + 0x18u;  // 00541E12 lea eax, [esp+0x18]
    Push(c, 0x803A04u);  // 00541E16 push 0x803A04
    Push(c, c.eax);  // 00541E1B push eax
    CallAt(c, 0x0011A7D0, 0x00541E21);  // 00541E1C call 0x0011A7D0
    Push(c, 0x8039F8u);  // 00541E21 push 0x8039F8
    Push(c, c.eax);  // 00541E26 push eax
    c.ecx = c.esp + 0x24u;  // 00541E27 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00541E2B push ecx
    W32(c.esp + 0x60u, 0x0u);  // 00541E2C mov dword ptr [esp+0x60], 0x00
    CallAt(c, 0x0011EEC0, 0x00541E39);  // 00541E34 call 0x0011EEC0
    Push(c, c.edi);  // 00541E39 push edi
    Push(c, c.eax);  // 00541E3A push eax
    c.edx = c.esp + 0x44u;  // 00541E3B lea edx, [esp+0x44]
    Push(c, c.edx);  // 00541E3F push edx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 00541E40 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011B1C0, 0x00541E4A);  // 00541E45 call 0x0011B1C0
    c.esp = c.esp + 0x24u;  // 00541E4A add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00541E4D lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 00541E51 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D640, 0x00541E5B);  // 00541E56 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00541E5B lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00541E5F mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D640, 0x00541E69);  // 00541E64 call 0x0011D640
    Push(c, c.esi);  // 00541E69 push esi
    c.eax = c.esp + 0x24u;  // 00541E6A lea eax, [esp+0x24]
    Push(c, 0x803A04u);  // 00541E6E push 0x803A04
    Push(c, c.eax);  // 00541E73 push eax
    CallAt(c, 0x0011A7D0, 0x00541E79);  // 00541E74 call 0x0011A7D0
    Push(c, 0x8039F8u);  // 00541E79 push 0x8039F8
    Push(c, c.eax);  // 00541E7E push eax
    c.ecx = c.esp + 0x30u;  // 00541E7F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00541E83 push ecx
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 00541E84 mov byte ptr [esp+0x60], 0x06
    CallAt(c, 0x0011EEC0, 0x00541E8E);  // 00541E89 call 0x0011EEC0
    Push(c, c.edi);  // 00541E8E push edi
    Push(c, c.eax);  // 00541E8F push eax
    c.edx = c.esp + 0x38u;  // 00541E90 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00541E94 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 00541E95 mov byte ptr [esp+0x6C], 0x07
    CallAt(c, 0x0011B1C0, 0x00541E9F);  // 00541E9A call 0x0011B1C0
    Push(c, 0x0u);  // 00541E9F push 0x00
    Push(c, 0x0u);  // 00541EA1 push 0x00
    Push(c, 0x0u);  // 00541EA3 push 0x00
    Push(c, 0xD786B4Cu);  // 00541EA5 push 0xD786B4C
    Push(c, c.eax);  // 00541EAA push eax
    W8(c.esp + 0x80u, uint8_t(0x8u));  // 00541EAB mov byte ptr [esp+0x80], 0x08
    CallAt(c, R32(0x9221C4u), 0x00541EB9);  // 00541EB3 call [0x009221C4]
    c.ebp = R32(0x921E04u);  // 00541EB9 mov ebp, [0x00921E04]
    c.ebp = c.ebp + 0x884u;  // 00541EBF add ebp, 0x884
    c.ebx = c.eax;  // 00541EC5 mov ebx, eax
    c.eax = R32(c.ebp + 0x8u);  // 00541EC7 mov eax, [ebp+0x08]
    c.esp = c.esp + 0x38u;  // 00541ECA add esp, 0x38
    if (c.esi >= c.eax) {  // 00541ECF jb 0x00541EE0
        c.eax = c.esi + 0x4u;  // 00541ED1 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00541ED4 push eax
        c.ecx = c.esi + 0x1u;  // 00541ED5 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00541ED8 push ecx
        c.ecx = c.ebp;  // 00541ED9 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00541EE0);  // 00541EDB call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 00541EE0 mov ebp, [ebp]
    c.edi = c.esi * 4;  // 00541EE3 lea edi, [esi*4]
    c.ebp = c.ebp + c.edi;  // 00541EEA add ebp, edi
    c.ecx = c.esp + 0x18u;  // 00541EEC lea ecx, [esp+0x18]
    W32(c.ebp, c.ebx);  // 00541EF0 mov [ebp], ebx
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 00541EF3 mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011D640, 0x00541EFD);  // 00541EF8 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00541EFD lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 00541F01 mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x00541F0B);  // 00541F06 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00541F0B lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00541F0F mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D640, 0x00541F19);  // 00541F14 call 0x0011D640
    c.ebx = R32(0x921E04u);  // 00541F19 mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00541F1F mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 00541F25 add ebx, 0x884
    if (c.esi >= c.eax) {  // 00541F2D jb 0x00541F3E
        c.edx = c.esi + 0x4u;  // 00541F2F lea edx, [esi+0x04]
        Push(c, c.edx);  // 00541F32 push edx
        c.eax = c.esi + 0x1u;  // 00541F33 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00541F36 push eax
        c.ecx = c.ebx;  // 00541F37 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00541F3E);  // 00541F39 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00541F3E mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00541F40 add eax, edi
    c.eax = R32(c.eax);  // 00541F42 mov eax, [eax]
    Push(c, 0x0u);  // 00541F44 push 0x00
    Push(c, c.eax);  // 00541F46 push eax
    CallAt(c, R32(0x922520u), 0x00541F4D);  // 00541F47 call [0x00922520]
    c.ebx = R32(0x921E04u);  // 00541F4D mov ebx, [0x00921E04]
    c.ebx = c.ebx + 0x884u;  // 00541F53 add ebx, 0x884
    c.ebp = c.eax;  // 00541F59 mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 00541F5B mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 00541F5E add esp, 0x08
    if (c.esi >= c.eax) {  // 00541F63 jb 0x00541F74
        c.ecx = c.esi + 0x4u;  // 00541F65 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00541F68 push ecx
        c.edx = c.esi + 0x1u;  // 00541F69 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00541F6C push edx
        c.ecx = c.ebx;  // 00541F6D mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00541F74);  // 00541F6F call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00541F74 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00541F76 add eax, edi
    W32(c.eax, c.ebp);  // 00541F78 mov [eax], ebp
    c.ebx = R32(0x921E04u);  // 00541F7A mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00541F80 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 00541F86 add ebx, 0x884
    if (c.esi >= c.eax) {  // 00541F8E jb 0x00541F9F
        c.eax = c.esi + 0x4u;  // 00541F90 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00541F93 push eax
        c.ecx = c.esi + 0x1u;  // 00541F94 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00541F97 push ecx
        c.ecx = c.ebx;  // 00541F98 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00541F9F);  // 00541F9A call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00541F9F mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 00541FA1 mov edx, [eax+edi*1]
    Push(c, 0x7F6000u);  // 00541FA4 push 0x7F6000
    Push(c, c.ecx);  // 00541FA9 push ecx
    c.eax = c.eax + c.edi;  // 00541FAA add eax, edi
    c.ecx = c.esp;  // 00541FAC mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00541FAE mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 00541FB2 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x00541FB9);  // 00541FB4 call 0x0011E750
    c.ebx = R32(0x921E04u);  // 00541FB9 mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00541FBF mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 00541FC5 add ebx, 0x884
    c.esp = c.esp + 0x8u;  // 00541FCB add esp, 0x08
    if (c.esi >= c.eax) {  // 00541FD0 jb 0x00541FE1
        c.eax = c.esi + 0x4u;  // 00541FD2 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00541FD5 push eax
        c.ecx = c.esi + 0x1u;  // 00541FD6 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00541FD9 push ecx
        c.ecx = c.ebx;  // 00541FDA mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00541FE1);  // 00541FDC call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00541FE1 mov eax, [ebx]
    c.edx = R32(0x921E04u);  // 00541FE3 mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x7F8u);  // 00541FE9 mov ecx, [edx+0x7F8]
    c.eax = c.eax + c.edi;  // 00541FEF add eax, edi
    c.eax = R32(c.eax);  // 00541FF1 mov eax, [eax]
    Push(c, c.ecx);  // 00541FF3 push ecx
    Push(c, c.eax);  // 00541FF4 push eax
    CallAt(c, R32(0x92268Cu), 0x00541FFB);  // 00541FF5 call [0x0092268C]
    c.ebx = R32(0x921E04u);  // 00541FFB mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00542001 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 00542007 add ebx, 0x884
    c.esp = c.esp + 0x8u;  // 0054200D add esp, 0x08
    if (c.esi >= c.eax) {  // 00542012 jb 0x00542023
        c.eax = c.esi + 0x4u;  // 00542014 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00542017 push eax
        c.ecx = c.esi + 0x1u;  // 00542018 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0054201B push ecx
        c.ecx = c.ebx;  // 0054201C mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00542023);  // 0054201E call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00542023 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 00542025 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00542028 add eax, edi
    Push(c, 0x0u);  // 0054202A push 0x00
    Push(c, c.edx);  // 0054202C push edx
    CallAt(c, R32(0x922CACu), 0x00542033);  // 0054202D call [0x00922CAC]
    c.ebx = R32(0x921E04u);  // 00542033 mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00542039 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 0054203F add ebx, 0x884
    c.esp = c.esp + 0x8u;  // 00542045 add esp, 0x08
    ua = c.esi; ub = c.eax;
    c.ebp = c.esi - 0x2u;  // 0054204A lea ebp, [esi-0x02]
    if (ua >= ub) {  // 0054204D jb 0x0054205E
        c.eax = c.esi + 0x4u;  // 0054204F lea eax, [esi+0x04]
        Push(c, c.eax);  // 00542052 push eax
        c.ecx = c.esi + 0x1u;  // 00542053 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00542056 push ecx
        c.ecx = c.ebx;  // 00542057 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0054205E);  // 00542059 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0054205E mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 00542060 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00542063 add eax, edi
    Push(c, c.ebp);  // 00542065 push ebp
    Push(c, c.edx);  // 00542066 push edx
    CallAt(c, R32(0x922CA4u), 0x0054206D);  // 00542067 call [0x00922CA4]
    c.ebx = R32(0x921E04u);  // 0054206D mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00542073 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 00542079 add ebx, 0x884
    c.esp = c.esp + 0x8u;  // 0054207F add esp, 0x08
    if (c.esi >= c.eax) {  // 00542084 jb 0x00542095
        c.eax = c.esi + 0x4u;  // 00542086 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00542089 push eax
        c.ecx = c.esi + 0x1u;  // 0054208A lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0054208D push ecx
        c.ecx = c.ebx;  // 0054208E mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00542095);  // 00542090 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00542095 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 00542097 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0054209A add eax, edi
    Push(c, c.edx);  // 0054209C push edx
    CallAt(c, 0x0011DB20, 0x005420A2);  // 0054209D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005420A2 add esp, 0x04
    if (c.eax == 0) {  // 005420A7 jnz 0x005420AE
        c.eax = 0x922E94u;  // 005420A9 mov eax, 0x922E94
    }
    Push(c, c.esi);  // 005420AE push esi
    Push(c, 0xB9CA76FBu);  // 005420AF push 0xB9CA76FB
    c.ecx = c.eax;  // 005420B4 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x005420BB);  // 005420B6 call 0x0011EA10
    c.ebx = R32(0x921E04u);  // 005420BB mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 005420C1 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 005420C7 add ebx, 0x884
    if (c.esi >= c.eax) {  // 005420CF jb 0x005420DE
        c.eax = c.esi + 0x4u;  // 005420D1 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005420D4 push eax
        c.esi = c.esi + 1u;  // 005420D5 inc esi
        Push(c, c.esi);  // 005420D6 push esi
        c.ecx = c.ebx;  // 005420D7 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x005420DE);  // 005420D9 call 0x00015A90
    }
    c.esi = R32(c.ebx);  // 005420DE mov esi, [ebx]
    c.ecx = c.esp + 0x1Cu;  // 005420E0 lea ecx, [esp+0x1C]
    Push(c, 0x803A14u);  // 005420E4 push 0x803A14
    Push(c, c.ecx);  // 005420E9 push ecx
    c.esi = c.esi + c.edi;  // 005420EA add esi, edi
    CallAt(c, 0x0011D890, 0x005420F1);  // 005420EC call 0x0011D890
    c.eax = R32(c.eax);  // 005420F1 mov eax, [eax]
    c.esi = R32(c.esi);  // 005420F3 mov esi, [esi]
    Push(c, c.eax);  // 005420F5 push eax
    Push(c, 0x6730AE8u);  // 005420F6 push 0x6730AE8
    Push(c, c.esi);  // 005420FB push esi
    CallAt(c, R32(0x9221BCu), 0x00542102);  // 005420FC call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 00542102 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00542105 lea ecx, [esp+0x24]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00542109 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00542116);  // 00542111 call 0x0011D640
loc_00542116:
    c.ecx = R32(c.esp + 0x40u);  // 00542116 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 0054211A pop edi
    c.esi = Pop(c);  // 0054211B pop esi
    c.ebp = Pop(c);  // 0054211C pop ebp
    W32(c.fs_base, c.ecx);  // 0054211D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00542124 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00542125 add esp, 0x3C
    return Ret(c);  // 00542128 ret
}

// BroLvl_kasserine_Ev05FirstLedgeRoofy_WaitNotifyLoop_542F2D (00542F2D): a piece of BroLvl_kasserine_Ev05FirstLedgeRoofy (+0x6DD); the texts ev05_buddy0, finished spawning, hawkins, kelly, denley, bloomfield; calls ScrString_AppendInt, DynArray_Resize, ScriptString_Release, ScrWait_NotifyName, ScriptString_FromText, ScriptString_Copy; the script interface's 0x9221C4, 0x922520, 0x922B90, 0x922928, 0x92216C, 0x922D24, 0x922C44, 0x9221A4; a loop
void BroLvl_kasserine_Ev05FirstLedgeRoofy_WaitNotifyLoop_542F2D(X86Context& c) {
    c.ecx = c.ecx;  // 00542F2D lea ecx, [ecx]
loc_00542F30:
    Push(c, c.esi);  // 00542F30 push esi
    c.eax = c.esp + 0x14u;  // 00542F31 lea eax, [esp+0x14]
    Push(c, 0x803A04u);  // 00542F35 push 0x803A04
    Push(c, c.eax);  // 00542F3A push eax
    CallAt(c, 0x0011A7D0, 0x00542F40);  // 00542F3B call 0x0011A7D0
    Push(c, 0x0u);  // 00542F40 push 0x00
    Push(c, 0x0u);  // 00542F42 push 0x00
    Push(c, 0x0u);  // 00542F44 push 0x00
    Push(c, 0xD786B4Cu);  // 00542F46 push 0xD786B4C
    Push(c, c.eax);  // 00542F4B push eax
    W32(c.esp + 0x44u, 0x4u);  // 00542F4C mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221C4u), 0x00542F5A);  // 00542F54 call [0x009221C4]
    c.ebx = R32(0x921E04u);  // 00542F5A mov ebx, [0x00921E04]
    c.ebx = c.ebx + 0x884u;  // 00542F60 add ebx, 0x884
    c.ebp = c.eax;  // 00542F66 mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 00542F68 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x20u;  // 00542F6B add esp, 0x20
    if (c.esi >= c.eax) {  // 00542F70 jb 0x00542F81
        c.ecx = c.esi + 0x4u;  // 00542F72 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00542F75 push ecx
        c.edx = c.esi + 0x1u;  // 00542F76 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00542F79 push edx
        c.ecx = c.ebx;  // 00542F7A mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00542F81);  // 00542F7C call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00542F81 mov eax, [ebx]
    c.edi = c.esi * 4;  // 00542F83 lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 00542F8A add eax, edi
    c.ecx = c.esp + 0x10u;  // 00542F8C lea ecx, [esp+0x10]
    W32(c.eax, c.ebp);  // 00542F90 mov [eax], ebp
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00542F92 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00542F9F);  // 00542F9A call 0x0011D640
    c.ebx = R32(0x921E04u);  // 00542F9F mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00542FA5 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 00542FAB add ebx, 0x884
    if (c.esi >= c.eax) {  // 00542FB3 jb 0x00542FC4
        c.eax = c.esi + 0x4u;  // 00542FB5 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00542FB8 push eax
        c.ecx = c.esi + 0x1u;  // 00542FB9 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00542FBC push ecx
        c.ecx = c.ebx;  // 00542FBD mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00542FC4);  // 00542FBF call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00542FC4 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00542FC6 add eax, edi
    c.eax = R32(c.eax);  // 00542FC8 mov eax, [eax]
    Push(c, 0x0u);  // 00542FCA push 0x00
    Push(c, c.eax);  // 00542FCC push eax
    CallAt(c, R32(0x922520u), 0x00542FD3);  // 00542FCD call [0x00922520]
    c.ebx = R32(0x921E04u);  // 00542FD3 mov ebx, [0x00921E04]
    c.ebx = c.ebx + 0x884u;  // 00542FD9 add ebx, 0x884
    c.ebp = c.eax;  // 00542FDF mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 00542FE1 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 00542FE4 add esp, 0x08
    if (c.esi >= c.eax) {  // 00542FE9 jb 0x00542FFA
        c.edx = c.esi + 0x4u;  // 00542FEB lea edx, [esi+0x04]
        Push(c, c.edx);  // 00542FEE push edx
        c.eax = c.esi + 0x1u;  // 00542FEF lea eax, [esi+0x01]
        Push(c, c.eax);  // 00542FF2 push eax
        c.ecx = c.ebx;  // 00542FF3 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00542FFA);  // 00542FF5 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00542FFA mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00542FFC add eax, edi
    W32(c.eax, c.ebp);  // 00542FFE mov [eax], ebp
    c.ebx = R32(0x921E04u);  // 00543000 mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00543006 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 0054300C add ebx, 0x884
    if (c.esi >= c.eax) {  // 00543014 jb 0x00543025
        c.ecx = c.esi + 0x4u;  // 00543016 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00543019 push ecx
        c.edx = c.esi + 0x1u;  // 0054301A lea edx, [esi+0x01]
        Push(c, c.edx);  // 0054301D push edx
        c.ecx = c.ebx;  // 0054301E mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00543025);  // 00543020 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00543025 mov eax, [ebx]
    Push(c, 0x7F6000u);  // 00543027 push 0x7F6000
    Push(c, c.ecx);  // 0054302C push ecx
    c.eax = c.eax + c.edi;  // 0054302D add eax, edi
    c.eax = R32(c.eax);  // 0054302F mov eax, [eax]
    c.ecx = c.esp;  // 00543031 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00543033 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 00543037 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x0054303E);  // 00543039 call 0x0011E750
    c.ebx = R32(0x921E04u);  // 0054303E mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00543044 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 0054304A add ebx, 0x884
    c.esp = c.esp + 0x8u;  // 00543050 add esp, 0x08
    if (c.esi >= c.eax) {  // 00543055 jb 0x00543066
        c.ecx = c.esi + 0x4u;  // 00543057 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0054305A push ecx
        c.edx = c.esi + 0x1u;  // 0054305B lea edx, [esi+0x01]
        Push(c, c.edx);  // 0054305E push edx
        c.ecx = c.ebx;  // 0054305F mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00543066);  // 00543061 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00543066 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00543068 add eax, edi
    c.eax = R32(c.eax);  // 0054306A mov eax, [eax]
    Push(c, c.eax);  // 0054306C push eax
    CallAt(c, R32(0x922B90u), 0x00543073);  // 0054306D call [0x00922B90]
    c.ebx = R32(0x921E04u);  // 00543073 mov ebx, [0x00921E04]
    c.ebx = c.ebx + 0x884u;  // 00543079 add ebx, 0x884
    c.ebp = c.eax;  // 0054307F mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 00543081 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x4u;  // 00543084 add esp, 0x04
    if (c.esi >= c.eax) {  // 00543089 jb 0x0054309A
        c.ecx = c.esi + 0x4u;  // 0054308B lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0054308E push ecx
        c.edx = c.esi + 0x1u;  // 0054308F lea edx, [esi+0x01]
        Push(c, c.edx);  // 00543092 push edx
        c.ecx = c.ebx;  // 00543093 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0054309A);  // 00543095 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0054309A mov eax, [ebx]
    c.ebx = R32(c.eax + c.edi * 1);  // 0054309C mov ebx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0054309F add eax, edi
    Push(c, 0x1Cu);  // 005430A1 push 0x1C
    CallAt(c, R32(0x922928u), 0x005430A9);  // 005430A3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005430A9 add esp, 0x04
    if (c.eax != 0) {  // 005430AE jz 0x005430DA
        c.ecx = R32(c.esp + 0x14u);  // 005430B0 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F49F8u);  // 005430B4 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 005430BA mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.ebx);  // 005430C1 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, 0x2710u);  // 005430C4 mov dword ptr [eax+0x0C], 0x2710
        W32(c.eax + 0x10u, c.ecx);  // 005430CB mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebp);  // 005430CE mov [eax+0x14], ebp
        W32(c.eax + 0x18u, 0x1u);  // 005430D1 mov dword ptr [eax+0x18], 0x01
        goto loc_005430DC;  // 005430D8 jmp 0x005430DC
    }
    c.eax = 0u;  // 005430DA xor eax, eax
loc_005430DC:
    Push(c, 0x0u);  // 005430DC push 0x00
    Push(c, c.eax);  // 005430DE push eax
    Push(c, c.ebx);  // 005430DF push ebx
    Push(c, 0x0u);  // 005430E0 push 0x00
    Push(c, 0x0u);  // 005430E2 push 0x00
    Push(c, 0x0u);  // 005430E4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005430EC);  // 005430E6 call [0x0092216C]
    c.ebx = R32(0x921E04u);  // 005430EC mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 005430F2 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 005430F8 add ebx, 0x884
    c.esp = c.esp + 0x18u;  // 005430FE add esp, 0x18
    if (c.esi >= c.eax) {  // 00543103 jb 0x00543114
        c.edx = c.esi + 0x4u;  // 00543105 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00543108 push edx
        c.eax = c.esi + 0x1u;  // 00543109 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0054310C push eax
        c.ecx = c.ebx;  // 0054310D mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00543114);  // 0054310F call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00543114 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00543116 add eax, edi
    c.edi = R32(c.eax);  // 00543118 mov edi, [eax]
    Push(c, 0x10u);  // 0054311A push 0x10
    CallAt(c, R32(0x922928u), 0x00543122);  // 0054311C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543122 add esp, 0x04
    if (c.eax != 0) {  // 00543127 jz 0x0054313E
        W32(c.eax, 0x7F4A1Cu);  // 00543129 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x535AE0u);  // 0054312F mov dword ptr [eax+0x04], 0x535AE0
        W32(c.eax + 0x8u, c.edi);  // 00543136 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00543139 mov [eax+0x0C], esi
        goto loc_00543140;  // 0054313C jmp 0x00543140
    }
    c.eax = 0u;  // 0054313E xor eax, eax
loc_00543140:
    Push(c, 0x0u);  // 00543140 push 0x00
    Push(c, c.eax);  // 00543142 push eax
    Push(c, c.edi);  // 00543143 push edi
    Push(c, 0x0u);  // 00543144 push 0x00
    Push(c, 0x0u);  // 00543146 push 0x00
    Push(c, 0x0u);  // 00543148 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00543150);  // 0054314A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00543150 add esp, 0x18
    c.esi = c.esi + 1u;  // 00543153 inc esi
    c.eax = 0u;  // 00543154 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x2u)) ? 1u : 0u);  // 00543159 setl al
    if (c.eax != 0) goto loc_00542F30;  // 0054315E jnz 0x00542F30
    c.eax = R32(0x921E04u);  // 00543164 mov eax, [0x00921E04]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00543169 or edi, 0xFFFFFFFF
    c.ecx = R32(c.eax + 0x860u);  // 0054316C mov ecx, [eax+0x860]
    Push(c, 0x0u);  // 00543172 push 0x00
    Push(c, c.ecx);  // 00543174 push ecx
    CallAt(c, R32(0x922D24u), 0x0054317B);  // 00543175 call [0x00922D24]
    c.edx = R32(0x921E04u);  // 0054317B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00543181 mov eax, [edx+0x934]
    Push(c, 0x0u);  // 00543187 push 0x00
    Push(c, c.eax);  // 00543189 push eax
    CallAt(c, R32(0x922D24u), 0x00543190);  // 0054318A call [0x00922D24]
    c.ecx = R32(0x921E04u);  // 00543190 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 00543196 mov edx, [ecx+0x890]
    Push(c, 0x0u);  // 0054319C push 0x00
    Push(c, c.edx);  // 0054319E push edx
    CallAt(c, R32(0x922D24u), 0x005431A5);  // 0054319F call [0x00922D24]
    c.eax = R32(0x921E04u);  // 005431A5 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 005431AA mov ecx, [eax+0x848]
    Push(c, 0x0u);  // 005431B0 push 0x00
    Push(c, c.ecx);  // 005431B2 push ecx
    CallAt(c, R32(0x922D24u), 0x005431B9);  // 005431B3 call [0x00922D24]
    c.esp = c.esp + 0x20u;  // 005431B9 add esp, 0x20
    Push(c, 0x7F96D8u);  // 005431BC push 0x7F96D8
    c.ecx = c.esp + 0x14u;  // 005431C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005431CA);  // 005431C5 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 005431CA mov esi, [0x00921E04]
    Push(c, c.ecx);  // 005431D0 push ecx
    c.edx = c.esp + 0x14u;  // 005431D1 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005431D5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005431D7 mov [esp+0x1C], esp
    Push(c, c.edx);  // 005431DB push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 005431DC mov dword ptr [esp+0x2C], 0x05
    c.esi = c.esi + 0x890u;  // 005431E4 add esi, 0x890
    CallAt(c, 0x0011D5E0, 0x005431EF);  // 005431EA call 0x0011D5E0
    c.eax = R32(c.esi);  // 005431EF mov eax, [esi]
    Push(c, c.eax);  // 005431F1 push eax
    CallAt(c, R32(0x922C44u), 0x005431F8);  // 005431F2 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005431F8 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005431FB lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 005431FF mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00543208);  // 00543203 call 0x0011D640
    Push(c, 0x7F6024u);  // 00543208 push 0x7F6024
    c.ecx = c.esp + 0x14u;  // 0054320D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00543216);  // 00543211 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00543216 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 0054321C push ecx
    c.edx = c.esp + 0x14u;  // 0054321D lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00543221 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00543223 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00543227 push edx
    W32(c.esp + 0x2Cu, 0x6u);  // 00543228 mov dword ptr [esp+0x2C], 0x06
    c.esi = c.esi + 0x848u;  // 00543230 add esi, 0x848
    CallAt(c, 0x0011D5E0, 0x0054323B);  // 00543236 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0054323B mov eax, [esi]
    Push(c, c.eax);  // 0054323D push eax
    CallAt(c, R32(0x922C44u), 0x00543244);  // 0054323E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00543244 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00543247 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 0054324B mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00543254);  // 0054324F call 0x0011D640
    Push(c, 0x7F96C0u);  // 00543254 push 0x7F96C0
    c.ecx = c.esp + 0x14u;  // 00543259 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00543262);  // 0054325D call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00543262 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 00543268 push ecx
    c.edx = c.esp + 0x14u;  // 00543269 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0054326D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054326F mov [esp+0x1C], esp
    Push(c, c.edx);  // 00543273 push edx
    W32(c.esp + 0x2Cu, 0x7u);  // 00543274 mov dword ptr [esp+0x2C], 0x07
    c.esi = c.esi + 0x934u;  // 0054327C add esi, 0x934
    CallAt(c, 0x0011D5E0, 0x00543287);  // 00543282 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00543287 mov eax, [esi]
    Push(c, c.eax);  // 00543289 push eax
    CallAt(c, R32(0x922C44u), 0x00543290);  // 0054328A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00543290 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00543293 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 00543297 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005432A0);  // 0054329B call 0x0011D640
    Push(c, 0x7F602Cu);  // 005432A0 push 0x7F602C
    c.ecx = c.esp + 0x18u;  // 005432A5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005432AE);  // 005432A9 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 005432AE mov esi, [0x00921E04]
    Push(c, c.ecx);  // 005432B4 push ecx
    c.edx = c.esp + 0x18u;  // 005432B5 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 005432B9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005432BB mov [esp+0x1C], esp
    Push(c, c.edx);  // 005432BF push edx
    W32(c.esp + 0x2Cu, 0x8u);  // 005432C0 mov dword ptr [esp+0x2C], 0x08
    c.esi = c.esi + 0x860u;  // 005432C8 add esi, 0x860
    CallAt(c, 0x0011D5E0, 0x005432D3);  // 005432CE call 0x0011D5E0
    c.eax = R32(c.esi);  // 005432D3 mov eax, [esi]
    Push(c, c.eax);  // 005432D5 push eax
    CallAt(c, R32(0x922C44u), 0x005432DC);  // 005432D6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005432DC add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005432DF lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 005432E3 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005432EC);  // 005432E7 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005432EC mov eax, [0x00921E04]
    if (c.eax != 0) {  // 005432F3 jz 0x005432FA
        c.eax = c.eax + 0x4u;  // 005432F5 add eax, 0x04
        goto loc_005432FC;  // 005432F8 jmp 0x005432FC
    }
    c.eax = 0u;  // 005432FA xor eax, eax
loc_005432FC:
    c.ecx = R32(c.eax);  // 005432FC mov ecx, [eax]
    Push(c, 0x5BD86D7Cu);  // 005432FE push 0x5BD86D7C
    Push(c, c.ecx);  // 00543303 push ecx
    CallAt(c, R32(0x9221A4u), 0x0054330A);  // 00543304 call [0x009221A4]
    c.ecx = R32(c.esp + 0x24u);  // 0054330A mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0054330E add esp, 0x08
    c.edi = Pop(c);  // 00543311 pop edi
    c.esi = Pop(c);  // 00543312 pop esi
    c.ebp = Pop(c);  // 00543313 pop ebp
    W32(c.fs_base, c.ecx);  // 00543314 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054331B pop ebx
    c.esp = c.esp + 0x18u;  // 0054331C add esp, 0x18
    return Ret(c);  // 0054331F ret
}

// BroLvl_kasserine_TankMg34Turret_Wait_547EF0 (00547EF0): the texts mg34_german_tank, misc_turret, axis, v_gunturret, tag_gunhull; calls ScriptString_FromText, ScrNative_GetField2F68C7A5, ScriptString_Release, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, ScrField_h629afc27_IsDefined, ScrField_h629afc27, Scr_Wait, Scr_WaitTill; the script interface's 0x922300, 0x9225A4, 0x922598, 0x922590, 0x9225A0, 0x922584, 0x922548, 0x9224F4, 0x922BA0, 0x922BA4, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_kasserine_TankMg34Turret_Wait_547EF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00547EF0 push 0xFFFFFFFF
    Push(c, 0x34AB61u);  // 00547EF2 push 0x34AB61
    c.eax = R32(c.fs_base);  // 00547EF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00547EFD push eax
    W32(c.fs_base, c.esp);  // 00547EFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00547F05 sub esp, 0x24
    Push(c, c.ebx);  // 00547F08 push ebx
    Push(c, c.ebp);  // 00547F09 push ebp
    Push(c, c.esi);  // 00547F0A push esi
    Push(c, c.edi);  // 00547F0B push edi
    Push(c, 0x801670u);  // 00547F0C push 0x801670
    c.ecx = c.esp + 0x18u;  // 00547F11 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00547F1A);  // 00547F15 call 0x0011EB50
    Push(c, 0x839E8Cu);  // 00547F1A push 0x839E8C
    c.ecx = c.esp + 0x14u;  // 00547F1F lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x0u);  // 00547F23 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x00547F30);  // 00547F2B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00547F30 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00547F33 push 0x00
    c.eax = c.esp + 0x18u;  // 00547F35 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00547F39 push eax
    c.ecx = c.esp + 0x24u;  // 00547F3A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00547F3E push ecx
    c.edx = c.esp + 0x1Cu;  // 00547F3F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00547F43 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00547F44 mov byte ptr [esp+0x4C], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00547F49 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00547F4F movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00547F55 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922300u), 0x00547F61);  // 00547F5B call [0x00922300]
    c.esi = R32(c.esp + 0x54u);  // 00547F61 mov esi, [esp+0x54]
    c.esp = c.esp + 0xCu;  // 00547F65 add esp, 0x0C
    c.edi = c.eax;  // 00547F68 mov edi, eax
    c.eax = c.esp;  // 00547F6A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00547F6C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00547F70 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00547F77);  // 00547F72 call 0x0012D8B0
    c.esp = c.esp + 0x4u;  // 00547F77 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00547F7A lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 00547F7E mov [eax], edi
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 00547F80 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x00547F8A);  // 00547F85 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00547F8A or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 00547F8D lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 00547F91 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00547F9A);  // 00547F95 call 0x0011D640
    Push(c, c.ecx);  // 00547F9A push ecx
    c.eax = c.esp;  // 00547F9B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00547F9D mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00547FA1 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00547FA8);  // 00547FA3 call 0x0012D8B0
    c.eax = R32(c.eax);  // 00547FA8 mov eax, [eax]
    c.ecx = c.esp;  // 00547FAA mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00547FAC mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 00547FB0 mov [ecx], eax
    CallAt(c, 0x001904F0, 0x00547FB7);  // 00547FB2 call 0x001904F0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00547FB7 movss xmm0, dword ptr [0x0083ECE8]
    W32(c.eax, c.xmm[0].u[0]);  // 00547FBF movss [eax], xmm0
    c.eax = c.esp;  // 00547FC3 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00547FC5 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00547FC9 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00547FD0);  // 00547FCB call 0x0012D8B0
    c.edx = R32(c.eax);  // 00547FD0 mov edx, [eax]
    c.ecx = c.esp;  // 00547FD2 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00547FD4 mov [esp+0x48], esp
    W32(c.ecx, c.edx);  // 00547FD8 mov [ecx], edx
    CallAt(c, 0x0018FB10, 0x00547FDF);  // 00547FDA call 0x0018FB10
    LoadSS(c, 0, R32(0x83EB98u));  // 00547FDF movss xmm0, dword ptr [0x0083EB98]
    W32(c.eax, c.xmm[0].u[0]);  // 00547FE7 movss [eax], xmm0
    c.eax = c.esp;  // 00547FEB mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00547FED mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00547FF1 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00547FF8);  // 00547FF3 call 0x0012D8B0
    c.eax = R32(c.eax);  // 00547FF8 mov eax, [eax]
    c.ecx = c.esp;  // 00547FFA mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00547FFC mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 00548000 mov [ecx], eax
    CallAt(c, 0x00194630, 0x00548007);  // 00548002 call 0x00194630
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00548007 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 0054800F movss [eax], xmm0
    c.eax = c.esp;  // 00548013 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00548015 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00548019 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00548020);  // 0054801B call 0x0012D8B0
    W32(c.esp + 0x48u, c.esp);  // 00548020 mov [esp+0x48], esp
    c.edx = R32(c.eax);  // 00548024 mov edx, [eax]
    c.ecx = c.esp;  // 00548026 mov ecx, esp
    W32(c.ecx, c.edx);  // 00548028 mov [ecx], edx
    CallAt(c, 0x00193310, 0x0054802F);  // 0054802A call 0x00193310
    LoadSS(c, 0, R32(0x83ECE8u));  // 0054802F movss xmm0, dword ptr [0x0083ECE8]
    W32(c.eax, c.xmm[0].u[0]);  // 00548037 movss [eax], xmm0
    c.eax = c.esp;  // 0054803B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0054803D mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00548041 mov [eax], esi
    c.eax = c.esp + 0x48u;  // 00548043 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00548047 push eax
    CallAt(c, 0x00194530, 0x0054804D);  // 00548048 call 0x00194530
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0054804D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0054804F add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00548054 jz 0x00548088
        Push(c, c.ecx);  // 00548056 push ecx
        c.eax = c.esp;  // 00548057 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 00548059 mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 0054805D mov [eax], esi
        CallAt(c, 0x001944F0, 0x00548064);  // 0054805F call 0x001944F0
        c.ebx = R32(c.eax);  // 00548064 mov ebx, [eax]
        c.eax = c.esp;  // 00548066 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 00548068 mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 0054806C mov [eax], esi
        CallAt(c, 0x0012D8B0, 0x00548073);  // 0054806E call 0x0012D8B0
        c.eax = R32(c.eax);  // 00548073 mov eax, [eax]
        c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00548075 cvtsi2ss xmm0, ebx
        W32(c.esp, c.xmm[0].u[0]);  // 00548079 movss [esp], xmm0
        Push(c, c.eax);  // 0054807E push eax
        CallAt(c, R32(0x9225A4u), 0x00548085);  // 0054807F call [0x009225A4]
        c.esp = c.esp + 0x8u;  // 00548085 add esp, 0x08
    }
    Push(c, 0x83208Cu);  // 00548088 push 0x83208C
    c.ecx = c.esp + 0x48u;  // 0054808D lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x00548096);  // 00548091 call 0x0011EB50
    Push(c, c.ecx);  // 00548096 push ecx
    c.eax = c.esp;  // 00548097 mov eax, esp
    W32(c.esp + 0x40u, 0x2u);  // 00548099 mov dword ptr [esp+0x40], 0x02
    W32(c.esp + 0x1Cu, c.esp);  // 005480A1 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005480A5 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005480AC);  // 005480A7 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005480AC mov eax, [eax]
    c.ecx = c.esp + 0x48u;  // 005480AE lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005480B2 push ecx
    Push(c, c.eax);  // 005480B3 push eax
    CallAt(c, R32(0x922598u), 0x005480BA);  // 005480B4 call [0x00922598]
    c.esp = c.esp + 0xCu;  // 005480BA add esp, 0x0C
    c.ecx = c.esp + 0x44u;  // 005480BD lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 005480C1 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x005480CA);  // 005480C5 call 0x0011D640
    Push(c, c.ecx);  // 005480CA push ecx
    c.eax = c.esp;  // 005480CB mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005480CD mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005480D1 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005480D8);  // 005480D3 call 0x0012D8B0
    c.edx = R32(0x921E04u);  // 005480D8 mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x7F8u);  // 005480DE mov ecx, [edx+0x7F8]
    c.eax = R32(c.eax);  // 005480E4 mov eax, [eax]
    Push(c, c.ecx);  // 005480E6 push ecx
    Push(c, c.eax);  // 005480E7 push eax
    CallAt(c, R32(0x922590u), 0x005480EE);  // 005480E8 call [0x00922590]
    c.esp = c.esp + 0x8u;  // 005480EE add esp, 0x08
    c.eax = c.esp;  // 005480F1 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005480F3 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005480F7 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005480FE);  // 005480F9 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005480FE mov eax, [eax]
    Push(c, c.eax);  // 00548100 push eax
    CallAt(c, R32(0x9225A0u), 0x00548107);  // 00548101 call [0x009225A0]
    c.esp = c.esp + 0x4u;  // 00548107 add esp, 0x04
    c.eax = c.esp;  // 0054810A mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0054810C mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00548110 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00548117);  // 00548112 call 0x0012D8B0
    c.eax = R32(c.eax);  // 00548117 mov eax, [eax]
    Push(c, 0x78DA62F2u);  // 00548119 push 0x78DA62F2
    Push(c, c.eax);  // 0054811E push eax
    CallAt(c, R32(0x922584u), 0x00548125);  // 0054811F call [0x00922584]
    c.esp = c.esp + 0xCu;  // 00548125 add esp, 0x0C
    Push(c, 0x7F77E8u);  // 00548128 push 0x7F77E8
    c.ecx = c.esp + 0x48u;  // 0054812D lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x00548136);  // 00548131 call 0x0011EB50
    Push(c, c.ecx);  // 00548136 push ecx
    c.eax = c.esp;  // 00548137 mov eax, esp
    W32(c.esp + 0x40u, 0x3u);  // 00548139 mov dword ptr [esp+0x40], 0x03
    W32(c.esp + 0x1Cu, c.esp);  // 00548141 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00548145 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0054814C);  // 00548147 call 0x0012D8B0
    c.ecx = R32(0x921E04u);  // 0054814C mov ecx, [0x00921E04]
    c.ecx = R32(c.ecx + 0x854u);  // 00548152 mov ecx, [ecx+0x854]
    c.eax = R32(c.eax);  // 00548158 mov eax, [eax]
    Push(c, c.ecx);  // 0054815A push ecx
    c.edx = c.esp + 0x4Cu;  // 0054815B lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0054815F push edx
    Push(c, c.eax);  // 00548160 push eax
    CallAt(c, R32(0x922548u), 0x00548167);  // 00548161 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 00548167 add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 0054816A lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 0054816E mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00548177);  // 00548172 call 0x0011D640
    Push(c, 0x7F77F4u);  // 00548177 push 0x7F77F4
    c.ecx = c.esp + 0x48u;  // 0054817C lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x00548185);  // 00548180 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00548185 xorps xmm0, xmm0
    W32(c.esp + 0x3Cu, 0x4u);  // 00548188 mov dword ptr [esp+0x3C], 0x04
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00548190 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00548196 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0054819C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005481A2 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005481A8 movss [esp+0x2C], xmm0
    Push(c, c.ecx);  // 005481AE push ecx
    c.eax = c.esp;  // 005481AF mov eax, esp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005481B1 movss [esp+0x34], xmm0
    W32(c.esp + 0x1Cu, c.esp);  // 005481B7 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005481BB mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005481C2);  // 005481BD call 0x0012D8B0
    c.eax = R32(c.eax);  // 005481C2 mov eax, [eax]
    Push(c, 0x0u);  // 005481C4 push 0x00
    c.ecx = c.esp + 0x24u;  // 005481C6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005481CA push ecx
    c.edx = c.esp + 0x34u;  // 005481CB lea edx, [esp+0x34]
    Push(c, c.edx);  // 005481CF push edx
    c.ecx = c.esp + 0x54u;  // 005481D0 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005481D4 push ecx
    Push(c, c.esi);  // 005481D5 push esi
    Push(c, c.eax);  // 005481D6 push eax
    CallAt(c, R32(0x9224F4u), 0x005481DD);  // 005481D7 call [0x009224F4]
    c.esp = c.esp + 0x1Cu;  // 005481DD add esp, 0x1C
    c.ecx = c.esp + 0x44u;  // 005481E0 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 005481E4 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x005481ED);  // 005481E8 call 0x0011D640
    c.edx = c.esp + 0x28u;  // 005481ED lea edx, [esp+0x28]
    Push(c, c.esi);  // 005481F1 push esi
    Push(c, c.edx);  // 005481F2 push edx
    CallAt(c, R32(0x922BA0u), 0x005481F9);  // 005481F3 call [0x00922BA0]
    c.edi = R32(c.eax);  // 005481F9 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 005481FB mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005481FE mov ebx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 00548201 add esp, 0x04
    c.eax = c.esp;  // 00548204 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00548206 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0054820A mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00548211);  // 0054820C call 0x0012D8B0
    c.edx = R32(c.eax);  // 00548211 mov edx, [eax]
    c.esp = c.esp - 0x8u;  // 00548213 sub esp, 0x08
    c.ecx = c.esp;  // 00548216 mov ecx, esp
    W32(c.ecx, c.edi);  // 00548218 mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebp);  // 0054821A mov [ecx+0x04], ebp
    Push(c, c.edx);  // 0054821D push edx
    W32(c.ecx + 0x8u, c.ebx);  // 0054821E mov [ecx+0x08], ebx
    CallAt(c, R32(0x922BA4u), 0x00548227);  // 00548221 call [0x00922BA4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x58u)));  // 00548227 mov al, byte ptr [esp+0x58]
    c.esp = c.esp + 0x10u;  // 0054822B add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_0054827D;  // 00548230 jz 0x0054827D
    Push(c, c.ecx);  // 00548232 push ecx
    c.eax = c.esp;  // 00548233 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00548235 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00548239 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00548240);  // 0054823B call 0x0012D8B0
    Push(c, 0x10u);  // 00548240 push 0x10
    c.edi = c.eax;  // 00548242 mov edi, eax
    CallAt(c, R32(0x922928u), 0x0054824A);  // 00548244 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0054824A add esp, 0x08
    if (c.eax != 0) {  // 0054824F jz 0x00548268
        W32(c.eax, 0x7F4A28u);  // 00548251 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x546F10u);  // 00548257 mov dword ptr [eax+0x04], 0x546F10
        W32(c.eax + 0x8u, c.esi);  // 0054825E mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00548261 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00548263 mov [eax+0x0C], ecx
        goto loc_0054826A;  // 00548266 jmp 0x0054826A
    }
    c.eax = 0u;  // 00548268 xor eax, eax
loc_0054826A:
    Push(c, 0x0u);  // 0054826A push 0x00
    Push(c, c.eax);  // 0054826C push eax
    Push(c, c.esi);  // 0054826D push esi
    Push(c, 0x0u);  // 0054826E push 0x00
    Push(c, 0x0u);  // 00548270 push 0x00
    Push(c, 0x0u);  // 00548272 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054827A);  // 00548274 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054827A add esp, 0x18
loc_0054827D:
    c.edx = R32(c.esp + 0x4Cu);  // 0054827D mov edx, [esp+0x4C]
    Push(c, c.edx);  // 00548281 push edx
    CallAt(c, 0x0011E4F0, 0x00548287);  // 00548282 call 0x0011E4F0
    c.eax = c.esp;  // 00548287 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00548289 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0054828D mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00548294);  // 0054828F call 0x0012D8B0
    c.edi = R32(c.eax);  // 00548294 mov edi, [eax]
    Push(c, 0x10u);  // 00548296 push 0x10
    CallAt(c, R32(0x922928u), 0x0054829E);  // 00548298 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0054829E add esp, 0x08
    if (c.eax != 0) {  // 005482A3 jz 0x005482BA
        W32(c.eax, 0x7F4A28u);  // 005482A5 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x53BAC0u);  // 005482AB mov dword ptr [eax+0x04], 0x53BAC0
        W32(c.eax + 0x8u, c.edi);  // 005482B2 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005482B5 mov [eax+0x0C], esi
        goto loc_005482BC;  // 005482B8 jmp 0x005482BC
    }
    c.eax = 0u;  // 005482BA xor eax, eax
loc_005482BC:
    Push(c, 0x0u);  // 005482BC push 0x00
    Push(c, c.eax);  // 005482BE push eax
    Push(c, c.edi);  // 005482BF push edi
    Push(c, 0x0u);  // 005482C0 push 0x00
    Push(c, 0x0u);  // 005482C2 push 0x00
    Push(c, 0x0u);  // 005482C4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005482CC);  // 005482C6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005482CC add esp, 0x18
    c.eax = 0x6730AE8u;  // 005482CF mov eax, 0x6730AE8
    Push(c, c.eax);  // 005482D4 push eax
    Push(c, c.ecx);  // 005482D5 push ecx
    c.eax = c.esp;  // 005482D6 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 005482D8 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 005482DC mov [eax], esi
    CallAt(c, 0x0011E570, 0x005482E3);  // 005482DE call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005482E3 add esp, 0x04
    c.eax = c.esp;  // 005482E6 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005482E8 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005482EC mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005482F3);  // 005482EE call 0x0012D8B0
    c.eax = R32(c.eax);  // 005482F3 mov eax, [eax]
    Push(c, c.eax);  // 005482F5 push eax
    CallAt(c, R32(0x922540u), 0x005482FC);  // 005482F6 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 005482FC mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 00548300 add esp, 0x08
    c.edi = Pop(c);  // 00548303 pop edi
    c.esi = Pop(c);  // 00548304 pop esi
    c.ebp = Pop(c);  // 00548305 pop ebp
    W32(c.fs_base, c.ecx);  // 00548306 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054830D pop ebx
    c.esp = c.esp + 0x30u;  // 0054830E add esp, 0x30
    return Ret(c);  // 00548311 ret
}

// BroLvl_kasserine_Event6DestroySecondExit_WaitOnObject_54B660 (0054B660): a piece of BroLvl_kasserine_Event6DestroySecondExit (+0xF70); the texts kasserine_panzer, kasserine_hanomag, panzeriv, ev06_panzer00, v_panzeriv, targetname, ev06_panzer_path0_01_middle, ev06_panzer02; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_kasserine_TankInitField629AFC27, BroLvl_kasserine_Event6Hanomag; the script interface's 0x922494, 0x9224A4, 0x922214, 0x9222FC, 0x9221D0, 0x92287C, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_Event6DestroySecondExit_WaitOnObject_54B660(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0054B660 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0054B666 push 0xFFFFFFFF
    Push(c, 0x34AE11u);  // 0054B668 push 0x34AE11
    Push(c, c.eax);  // 0054B66D push eax
    c.eax = R32(0x921E04u);  // 0054B66E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 0054B673 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x89Cu);  // 0054B67A mov ecx, [eax+0x89C]
    c.esp = c.esp - 0x4Cu;  // 0054B680 sub esp, 0x4C
    Push(c, c.ebx);  // 0054B683 push ebx
    Push(c, c.esi);  // 0054B684 push esi
    c.esi = c.esi | 0xFFFFFFFFu;  // 0054B685 or esi, 0xFFFFFFFF
    ua = c.ecx; ub = 0x7u;
    Push(c, c.edi);  // 0054B68B push edi
    if (ua == ub) {  // 0054B68C jnz 0x0054B746
        Push(c, 0x8028E8u);  // 0054B692 push 0x8028E8
        c.ecx = c.esp + 0x10u;  // 0054B697 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0054B6A0);  // 0054B69B call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0054B6A0 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0054B6A4 push ecx
        W32(c.esp + 0x64u, 0x0u);  // 0054B6A5 mov dword ptr [esp+0x64], 0x00
        CallAt(c, R32(0x922494u), 0x0054B6B3);  // 0054B6AD call [0x00922494]
        c.edx = R32(0x921E04u);  // 0054B6B3 mov edx, [0x00921E04]
        c.esp = c.esp + 0x4u;  // 0054B6B9 add esp, 0x04
        c.ecx = c.esp + 0xCu;  // 0054B6BC lea ecx, [esp+0x0C]
        W32(c.edx + 0x854u, c.eax);  // 0054B6C0 mov [edx+0x854], eax
        W32(c.esp + 0x60u, c.esi);  // 0054B6C6 mov [esp+0x60], esi
        CallAt(c, 0x0011D640, 0x0054B6CF);  // 0054B6CA call 0x0011D640
        c.eax = R32(0x921E04u);  // 0054B6CF mov eax, [0x00921E04]
        c.edi = R32(c.eax + 0x854u);  // 0054B6D4 mov edi, [eax+0x854]
        Push(c, 0x0u);  // 0054B6DA push 0x00
        Push(c, c.edi);  // 0054B6DC push edi
        CallAt(c, R32(0x9224A4u), 0x0054B6E3);  // 0054B6DD call [0x009224A4]
        Push(c, c.edi);  // 0054B6E3 push edi
        CallAt(c, 0x0011E780, 0x0054B6E9);  // 0054B6E4 call 0x0011E780
        c.esp = c.esp + 0xCu;  // 0054B6E9 add esp, 0x0C
        Push(c, 0x8028D4u);  // 0054B6EC push 0x8028D4
        c.ecx = c.esp + 0x10u;  // 0054B6F1 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0054B6FA);  // 0054B6F5 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0054B6FA lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0054B6FE push ecx
        W32(c.esp + 0x64u, 0x1u);  // 0054B6FF mov dword ptr [esp+0x64], 0x01
        CallAt(c, R32(0x922494u), 0x0054B70D);  // 0054B707 call [0x00922494]
        c.edx = R32(0x921E04u);  // 0054B70D mov edx, [0x00921E04]
        c.esp = c.esp + 0x4u;  // 0054B713 add esp, 0x04
        c.ecx = c.esp + 0xCu;  // 0054B716 lea ecx, [esp+0x0C]
        W32(c.edx + 0x900u, c.eax);  // 0054B71A mov [edx+0x900], eax
        W32(c.esp + 0x60u, c.esi);  // 0054B720 mov [esp+0x60], esi
        CallAt(c, 0x0011D640, 0x0054B729);  // 0054B724 call 0x0011D640
        c.eax = R32(0x921E04u);  // 0054B729 mov eax, [0x00921E04]
        c.edi = R32(c.eax + 0x900u);  // 0054B72E mov edi, [eax+0x900]
        Push(c, 0x0u);  // 0054B734 push 0x00
        Push(c, c.edi);  // 0054B736 push edi
        CallAt(c, R32(0x9224A4u), 0x0054B73D);  // 0054B737 call [0x009224A4]
        Push(c, c.edi);  // 0054B73D push edi
        CallAt(c, 0x0011E780, 0x0054B743);  // 0054B73E call 0x0011E780
        c.esp = c.esp + 0xCu;  // 0054B743 add esp, 0x0C
    }
    c.ecx = R32(0x921E04u);  // 0054B746 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x924u);  // 0054B74C mov edx, [ecx+0x924]
    Push(c, c.edx);  // 0054B752 push edx
    CallAt(c, R32(0x922214u), 0x0054B759);  // 0054B753 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054B759 add esp, 0x04
    if (c.eax != 0) goto loc_0054B92F;  // 0054B75E jnz 0x0054B92F
    Push(c, 0x7F755Cu);  // 0054B764 push 0x7F755C
    c.ecx = c.esp + 0x18u;  // 0054B769 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054B772);  // 0054B76D call 0x0011EB50
    Push(c, 0x803FECu);  // 0054B772 push 0x803FEC
    c.ecx = c.esp + 0x14u;  // 0054B777 lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, 0x2u);  // 0054B77B mov dword ptr [esp+0x64], 0x02
    CallAt(c, 0x0011EB50, 0x0054B788);  // 0054B783 call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 0054B788 mov bl, 0x03
    Push(c, 0x7F782Cu);  // 0054B78A push 0x7F782C
    c.ecx = c.esp + 0x10u;  // 0054B78F lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 0054B793 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0011EB50, 0x0054B79C);  // 0054B797 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0054B79C xorps xmm0, xmm0
    c.eax = R32(0x921E04u);  // 0054B79F mov eax, [0x00921E04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0054B7A4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0054B7AA movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0054B7B0 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8040ACu));  // 0054B7B6 movss xmm0, dword ptr [0x008040AC]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0054B7BE movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x8040A8u));  // 0054B7C4 movss xmm0, dword ptr [0x008040A8]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0054B7CC movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F14Cu));  // 0054B7D2 movss xmm0, dword ptr [0x0083F14C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0054B7DA movss [esp+0x3C], xmm0
    c.eax = R32(c.eax + 0x854u);  // 0054B7E0 mov eax, [eax+0x854]
    Push(c, c.eax);  // 0054B7E6 push eax
    c.ecx = c.esp + 0x2Cu;  // 0054B7E7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0054B7EB push ecx
    c.edx = c.esp + 0x3Cu;  // 0054B7EC lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0054B7F0 push edx
    c.eax = c.esp + 0x20u;  // 0054B7F1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0054B7F5 push eax
    c.ecx = c.esp + 0x20u;  // 0054B7F6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0054B7FA push ecx
    c.edx = c.esp + 0x20u;  // 0054B7FB lea edx, [esp+0x20]
    Push(c, c.edx);  // 0054B7FF push edx
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 0054B800 mov byte ptr [esp+0x78], 0x04
    CallAt(c, R32(0x9222FCu), 0x0054B80B);  // 0054B805 call [0x009222FC]
    c.ecx = R32(0x921E04u);  // 0054B80B mov ecx, [0x00921E04]
    W32(c.ecx + 0x924u, c.eax);  // 0054B811 mov [ecx+0x924], eax
    c.esp = c.esp + 0x18u;  // 0054B817 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0054B81A lea ecx, [esp+0x0C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0054B81E mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0054B827);  // 0054B822 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0054B827 lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0054B82B mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x0054B835);  // 0054B830 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0054B835 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.esi);  // 0054B839 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0054B842);  // 0054B83D call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0054B842 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0054B845 push ecx
    c.eax = c.esp;  // 0054B846 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0054B848 movss [eax], xmm0
    W32(c.esp + 0x18u, c.esp);  // 0054B84C mov [esp+0x18], esp
    Push(c, c.ecx);  // 0054B850 push ecx
    c.eax = c.esp;  // 0054B851 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0054B853 mov byte ptr [eax], 0x01
    c.edx = R32(0x921E04u);  // 0054B856 mov edx, [0x00921E04]
    W32(c.esp + 0x1Cu, c.esp);  // 0054B85C mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054B860 push ecx
    c.ecx = R32(c.edx + 0x924u);  // 0054B861 mov ecx, [edx+0x924]
    c.eax = c.esp;  // 0054B867 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0054B869 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0054B86D mov [eax], ecx
    CallAt(c, 0x00549E00, 0x0054B874);  // 0054B86F call 0x00549E00
    c.esp = c.esp + 0xCu;  // 0054B874 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0054B877 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0054B87C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054B885);  // 0054B880 call 0x0011EB50
    c.ebx = 0x5u;  // 0054B885 mov ebx, 0x05
    Push(c, 0x80408Cu);  // 0054B88A push 0x80408C
    c.ecx = c.esp + 0x18u;  // 0054B88F lea ecx, [esp+0x18]
    W32(c.esp + 0x64u, c.ebx);  // 0054B893 mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x0054B89C);  // 0054B897 call 0x0011EB50
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 0054B89C mov byte ptr [esp+0x60], 0x06
    Push(c, 0x0u);  // 0054B8A1 push 0x00
    Push(c, 0x0u);  // 0054B8A3 push 0x00
    c.edx = c.esp + 0x18u;  // 0054B8A5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0054B8A9 push edx
    c.eax = c.esp + 0x20u;  // 0054B8AA lea eax, [esp+0x20]
    Push(c, c.eax);  // 0054B8AE push eax
    CallAt(c, R32(0x9221D0u), 0x0054B8B5);  // 0054B8AF call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0054B8B5 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0054B8B8 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.eax);  // 0054B8BC mov [esp+0x24], eax
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0054B8C0 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0054B8C9);  // 0054B8C4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0054B8C9 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0054B8CD mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0054B8D6);  // 0054B8D1 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 0054B8D6 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x924u);  // 0054B8DC mov eax, [ecx+0x924]
    c.edx = c.esp + 0x24u;  // 0054B8E2 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0054B8E6 push edx
    Push(c, c.eax);  // 0054B8E7 push eax
    CallAt(c, R32(0x92287Cu), 0x0054B8EE);  // 0054B8E8 call [0x0092287C]
    c.eax = R32(0x921E04u);  // 0054B8EE mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x924u);  // 0054B8F3 mov edi, [eax+0x924]
    Push(c, 0xCu);  // 0054B8F9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054B901);  // 0054B8FB call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0054B901 add esp, 0x0C
    if (c.eax != 0) {  // 0054B906 jz 0x0054B91A
        W32(c.eax, 0x7F5BA0u);  // 0054B908 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53A0C0u);  // 0054B90E mov dword ptr [eax+0x04], 0x53A0C0
        W32(c.eax + 0x8u, c.edi);  // 0054B915 mov [eax+0x08], edi
        goto loc_0054B91C;  // 0054B918 jmp 0x0054B91C
    }
    c.eax = 0u;  // 0054B91A xor eax, eax
loc_0054B91C:
    Push(c, 0x0u);  // 0054B91C push 0x00
    Push(c, c.eax);  // 0054B91E push eax
    Push(c, c.edi);  // 0054B91F push edi
    Push(c, 0x0u);  // 0054B920 push 0x00
    Push(c, 0x0u);  // 0054B922 push 0x00
    Push(c, 0x0u);  // 0054B924 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054B92C);  // 0054B926 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054B92C add esp, 0x18
loc_0054B92F:
    c.ecx = R32(0x921E04u);  // 0054B92F mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x97Cu);  // 0054B935 mov edx, [ecx+0x97C]
    Push(c, c.edx);  // 0054B93B push edx
    CallAt(c, R32(0x922214u), 0x0054B942);  // 0054B93C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054B942 add esp, 0x04
    if (c.eax == 0) {  // 0054B947 jnz 0x0054BA68
        Push(c, 0x7F755Cu);  // 0054B94D push 0x7F755C
        c.ecx = c.esp + 0x24u;  // 0054B952 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x0054B95B);  // 0054B956 call 0x0011EB50
        Push(c, 0x803FB8u);  // 0054B95B push 0x803FB8
        c.ecx = c.esp + 0x20u;  // 0054B960 lea ecx, [esp+0x20]
        W32(c.esp + 0x64u, 0x7u);  // 0054B964 mov dword ptr [esp+0x64], 0x07
        CallAt(c, 0x0011EB50, 0x0054B971);  // 0054B96C call 0x0011EB50
        SetLow8(c.ebx, 0x8u);  // 0054B971 mov bl, 0x08
        Push(c, 0x7F782Cu);  // 0054B973 push 0x7F782C
        c.ecx = c.esp + 0x1Cu;  // 0054B978 lea ecx, [esp+0x1C]
        W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 0054B97C mov byte ptr [esp+0x64], bl
        CallAt(c, 0x0011EB50, 0x0054B985);  // 0054B980 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0054B985 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EF28u));  // 0054B988 movss xmm1, dword ptr [0x0083EF28]
        c.eax = R32(0x921E04u);  // 0054B990 mov eax, [0x00921E04]
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0054B995 movss [esp+0x40], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0054B99B movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(0x804088u));  // 0054B9A1 movss xmm0, dword ptr [0x00804088]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0054B9A9 movss [esp+0x4C], xmm0
        LoadSS(c, 0, R32(0x804084u));  // 0054B9AF movss xmm0, dword ptr [0x00804084]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0054B9B7 movss [esp+0x50], xmm0
        LoadSS(c, 0, R32(0x7F66CCu));  // 0054B9BD movss xmm0, dword ptr [0x007F66CC]
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0054B9C5 movss [esp+0x44], xmm1
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0054B9CB movss [esp+0x54], xmm0
        c.eax = R32(c.eax + 0x854u);  // 0054B9D1 mov eax, [eax+0x854]
        Push(c, c.eax);  // 0054B9D7 push eax
        c.ecx = c.esp + 0x44u;  // 0054B9D8 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0054B9DC push ecx
        c.edx = c.esp + 0x54u;  // 0054B9DD lea edx, [esp+0x54]
        Push(c, c.edx);  // 0054B9E1 push edx
        c.eax = c.esp + 0x2Cu;  // 0054B9E2 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0054B9E6 push eax
        c.ecx = c.esp + 0x2Cu;  // 0054B9E7 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0054B9EB push ecx
        c.edx = c.esp + 0x2Cu;  // 0054B9EC lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0054B9F0 push edx
        W8(c.esp + 0x78u, uint8_t(0x9u));  // 0054B9F1 mov byte ptr [esp+0x78], 0x09
        CallAt(c, R32(0x9222FCu), 0x0054B9FC);  // 0054B9F6 call [0x009222FC]
        c.ecx = R32(0x921E04u);  // 0054B9FC mov ecx, [0x00921E04]
        W32(c.ecx + 0x97Cu, c.eax);  // 0054BA02 mov [ecx+0x97C], eax
        c.esp = c.esp + 0x18u;  // 0054BA08 add esp, 0x18
        c.ecx = c.esp + 0x18u;  // 0054BA0B lea ecx, [esp+0x18]
        W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0054BA0F mov byte ptr [esp+0x60], bl
        CallAt(c, 0x0011D640, 0x0054BA18);  // 0054BA13 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0054BA18 lea ecx, [esp+0x1C]
        W8(c.esp + 0x60u, uint8_t(0x7u));  // 0054BA1C mov byte ptr [esp+0x60], 0x07
        CallAt(c, 0x0011D640, 0x0054BA26);  // 0054BA21 call 0x0011D640
        c.ecx = c.esp + 0x20u;  // 0054BA26 lea ecx, [esp+0x20]
        W32(c.esp + 0x60u, c.esi);  // 0054BA2A mov [esp+0x60], esi
        CallAt(c, 0x0011D640, 0x0054BA33);  // 0054BA2E call 0x0011D640
        c.xmm[0] = X86Xmm{};  // 0054BA33 xorps xmm0, xmm0
        Push(c, c.ecx);  // 0054BA36 push ecx
        c.eax = c.esp;  // 0054BA37 mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 0054BA39 movss [eax], xmm0
        W32(c.esp + 0x28u, c.esp);  // 0054BA3D mov [esp+0x28], esp
        Push(c, c.ecx);  // 0054BA41 push ecx
        c.eax = c.esp;  // 0054BA42 mov eax, esp
        W8(c.eax, uint8_t(0x0u));  // 0054BA44 mov byte ptr [eax], 0x00
        c.edx = R32(0x921E04u);  // 0054BA47 mov edx, [0x00921E04]
        W32(c.esp + 0x2Cu, c.esp);  // 0054BA4D mov [esp+0x2C], esp
        Push(c, c.ecx);  // 0054BA51 push ecx
        c.ecx = R32(c.edx + 0x97Cu);  // 0054BA52 mov ecx, [edx+0x97C]
        c.eax = c.esp;  // 0054BA58 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 0054BA5A mov [esp+0x30], esp
        W32(c.eax, c.ecx);  // 0054BA5E mov [eax], ecx
        CallAt(c, 0x00549E00, 0x0054BA65);  // 0054BA60 call 0x00549E00
        c.esp = c.esp + 0xCu;  // 0054BA65 add esp, 0x0C
    }
    c.edx = R32(0x921E04u);  // 0054BA68 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8ECu);  // 0054BA6E mov eax, [edx+0x8EC]
    Push(c, c.eax);  // 0054BA74 push eax
    CallAt(c, R32(0x922214u), 0x0054BA7B);  // 0054BA75 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054BA7B add esp, 0x04
    if (c.eax != 0) goto loc_0054BAA5;  // 0054BA80 jnz 0x0054BAA5
    c.eax = R32(0x921E04u);  // 0054BA82 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0054BA89 jz 0x0054BA90
        c.eax = c.eax + 0x4u;  // 0054BA8B add eax, 0x04
        goto loc_0054BA92;  // 0054BA8E jmp 0x0054BA92
    }
    c.eax = 0u;  // 0054BA90 xor eax, eax
loc_0054BA92:
    c.edx = R32(c.eax);  // 0054BA92 mov edx, [eax]
    Push(c, c.ecx);  // 0054BA94 push ecx
    c.ecx = c.esp;  // 0054BA95 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0054BA97 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 0054BA9B mov [ecx], edx
    CallAt(c, 0x00544B50, 0x0054BAA2);  // 0054BA9D call 0x00544B50
    c.esp = c.esp + 0x4u;  // 0054BAA2 add esp, 0x04
loc_0054BAA5:
    c.ecx = R32(c.esp + 0x58u);  // 0054BAA5 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 0054BAA9 pop edi
    c.esi = Pop(c);  // 0054BAAA pop esi
    W32(c.fs_base, c.ecx);  // 0054BAAB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054BAB2 pop ebx
    c.esp = c.esp + 0x58u;  // 0054BAB3 add esp, 0x58
    return Ret(c);  // 0054BAB6 ret
}

// BroLvl_kasserine_Event3LastHouse_WaitTillLoop_54FAF0 (0054FAF0): the texts ev03_last_house_killspawner, ev03_last_house_floodspawner_restarter, ev03_last_house_floodspawner, ev03_stop_shooting_gallery, ev03_end_shooting_gallery; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_StartThread_ent_str_str_u_u_KASSRINE, Scr_WaitFrames; the script interface's 0x9221C4, 0x922188, 0x922928, 0x92216C, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_Event3LastHouse_WaitTillLoop_54FAF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0054FAF0 push 0xFFFFFFFF
    Push(c, 0x34B046u);  // 0054FAF2 push 0x34B046
    c.eax = R32(c.fs_base);  // 0054FAF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054FAFD push eax
    W32(c.fs_base, c.esp);  // 0054FAFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0054FB05 sub esp, 0x34
    Push(c, c.ebx);  // 0054FB08 push ebx
    Push(c, c.ebp);  // 0054FB09 push ebp
    Push(c, c.esi);  // 0054FB0A push esi
    Push(c, c.edi);  // 0054FB0B push edi
    Push(c, 0x8042BCu);  // 0054FB0C push 0x8042BC
    c.ecx = c.esp + 0x1Cu;  // 0054FB11 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0054FB1A);  // 0054FB15 call 0x0011EB50
    c.ebx = 0u;  // 0054FB1A xor ebx, ebx
    Push(c, c.ebx);  // 0054FB1C push ebx
    Push(c, c.ebx);  // 0054FB1D push ebx
    Push(c, c.ebx);  // 0054FB1E push ebx
    c.eax = c.esp + 0x24u;  // 0054FB1F lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0054FB23 push 0xD786B4C
    Push(c, c.eax);  // 0054FB28 push eax
    W32(c.esp + 0x60u, c.ebx);  // 0054FB29 mov [esp+0x60], ebx
    CallAt(c, R32(0x9221C4u), 0x0054FB33);  // 0054FB2D call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0054FB33 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0054FB36 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0054FB39 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 0054FB3D mov [esp+0x14], eax
    W32(c.esp + 0x4Cu, c.edi);  // 0054FB41 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0054FB4A);  // 0054FB45 call 0x0011D640
    Push(c, 0x804294u);  // 0054FB4A push 0x804294
    c.ecx = c.esp + 0x1Cu;  // 0054FB4F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0054FB58);  // 0054FB53 call 0x0011EB50
    Push(c, c.ebx);  // 0054FB58 push ebx
    Push(c, c.ebx);  // 0054FB59 push ebx
    Push(c, c.ebx);  // 0054FB5A push ebx
    c.ecx = c.esp + 0x24u;  // 0054FB5B lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0054FB5F push 0xD786B4C
    Push(c, c.ecx);  // 0054FB64 push ecx
    W32(c.esp + 0x60u, 0x1u);  // 0054FB65 mov dword ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9221C4u), 0x0054FB73);  // 0054FB6D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054FB73 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0054FB76 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.eax);  // 0054FB7A mov [esp+0x2C], eax
    W32(c.esp + 0x4Cu, c.edi);  // 0054FB7E mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0054FB87);  // 0054FB82 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054FB87 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0054FB8E jz 0x0054FB95
        c.eax = c.eax + 0x4u;  // 0054FB90 add eax, 0x04
        goto loc_0054FB97;  // 0054FB93 jmp 0x0054FB97
    }
    c.eax = 0u;  // 0054FB95 xor eax, eax
loc_0054FB97:
    c.eax = R32(c.eax);  // 0054FB97 mov eax, [eax]
    Push(c, 0x623195FEu);  // 0054FB99 push 0x623195FE
    Push(c, c.eax);  // 0054FB9E push eax
    CallAt(c, R32(0x922188u), 0x0054FBA5);  // 0054FB9F call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0054FBA5 add esp, 0x08
    W32(c.esp + 0x28u, 0xE2A210CFu);  // 0054FBA8 mov dword ptr [esp+0x28], 0xE2A210CF
    W8(c.esp + 0x12u, uint8_t((c.ebx & 0xFF)));  // 0054FBB0 mov byte ptr [esp+0x12], bl
    W32(c.esp + 0x30u, 0x1C2u);  // 0054FBB4 mov dword ptr [esp+0x30], 0x1C2
    c.ebp = 0x2u;  // 0054FBBC mov ebp, 0x02
loc_0054FBC1:
    c.edx = R32(c.esp + 0x14u);  // 0054FBC1 mov edx, [esp+0x14]
    c.eax = 0xE2A210CFu;  // 0054FBC5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0054FBCA push eax
    Push(c, c.ecx);  // 0054FBCB push ecx
    c.eax = c.esp;  // 0054FBCC mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0054FBCE mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0054FBD2 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0054FBD9);  // 0054FBD4 call 0x0011E570
    c.eax = R32(c.esp + 0x30u);  // 0054FBD9 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0054FBDD add esp, 0x08
    Push(c, c.eax);  // 0054FBE0 push eax
    Push(c, c.ecx);  // 0054FBE1 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0054FBE2 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 0054FBE6 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0054FBE8 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 0054FBEC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0054FBF3);  // 0054FBEE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0054FBF3 add esp, 0x08
    Push(c, 0x804274u);  // 0054FBF6 push 0x804274
    c.ecx = c.esp + 0x1Cu;  // 0054FBFB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0054FC04);  // 0054FBFF call 0x0011EB50
    Push(c, c.ebx);  // 0054FC04 push ebx
    Push(c, c.ebx);  // 0054FC05 push ebx
    Push(c, c.ebx);  // 0054FC06 push ebx
    c.edx = c.esp + 0x24u;  // 0054FC07 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0054FC0B push 0xD786B4C
    Push(c, c.edx);  // 0054FC10 push edx
    W32(c.esp + 0x60u, c.ebp);  // 0054FC11 mov [esp+0x60], ebp
    CallAt(c, R32(0x9221C4u), 0x0054FC1B);  // 0054FC15 call [0x009221C4]
    Push(c, 0x14u);  // 0054FC1B push 0x14
    c.esi = c.eax;  // 0054FC1D mov esi, eax
    CallAt(c, R32(0x922928u), 0x0054FC25);  // 0054FC1F call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0054FC25 add esp, 0x18
    if (c.eax != c.ebx) {  // 0054FC2A jz 0x0054FC44
        W32(c.eax, 0x8023C8u);  // 0054FC2C mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0054FC32 mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.esi);  // 0054FC39 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0054FC3C mov [eax+0x0C], ebp
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0054FC3F mov byte ptr [eax+0x10], bl
        goto loc_0054FC46;  // 0054FC42 jmp 0x0054FC46
    }
    c.eax = 0u;  // 0054FC44 xor eax, eax
loc_0054FC46:
    Push(c, c.ebx);  // 0054FC46 push ebx
    Push(c, c.eax);  // 0054FC47 push eax
    Push(c, c.esi);  // 0054FC48 push esi
    Push(c, c.ebx);  // 0054FC49 push ebx
    Push(c, c.ebx);  // 0054FC4A push ebx
    Push(c, c.ebx);  // 0054FC4B push ebx
    CallAt(c, R32(0x92216Cu), 0x0054FC52);  // 0054FC4C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054FC52 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0054FC55 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.edi);  // 0054FC59 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0054FC62);  // 0054FC5D call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054FC62 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0054FC69 jz 0x0054FC70
        c.esi = c.eax + 0x4u;  // 0054FC6B lea esi, [eax+0x04]
        goto loc_0054FC72;  // 0054FC6E jmp 0x0054FC72
    }
    c.esi = 0u;  // 0054FC70 xor esi, esi
loc_0054FC72:
    Push(c, 0x804258u);  // 0054FC72 push 0x804258
    c.ecx = c.esp + 0x38u;  // 0054FC77 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0054FC80);  // 0054FC7B call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0054FC80 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0054FC84 push ecx
    c.edx = c.esp + 0x16u;  // 0054FC85 lea edx, [esp+0x16]
    Push(c, c.edx);  // 0054FC89 push edx
    Push(c, c.eax);  // 0054FC8A push eax
    c.eax = c.esp + 0x3Cu;  // 0054FC8B lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0054FC8F push eax
    Push(c, c.ecx);  // 0054FC90 push ecx
    c.ecx = R32(c.esi);  // 0054FC91 mov ecx, [esi]
    c.eax = c.esp;  // 0054FC93 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0054FC95 mov [esp+0x4C], esp
    Push(c, 0x53B780u);  // 0054FC99 push 0x53B780
    Push(c, c.ebx);  // 0054FC9E push ebx
    Push(c, c.ebx);  // 0054FC9F push ebx
    Push(c, c.ebx);  // 0054FCA0 push ebx
    Push(c, c.ebx);  // 0054FCA1 push ebx
    W32(c.esp + 0x74u, 0x3u);  // 0054FCA2 mov dword ptr [esp+0x74], 0x03
    W32(c.eax, c.ecx);  // 0054FCAA mov [eax], ecx
    CallAt(c, 0x005655D0, 0x0054FCB1);  // 0054FCAC call 0x005655D0
    c.esp = c.esp + 0x28u;  // 0054FCB1 add esp, 0x28
    c.ecx = c.esp + 0x34u;  // 0054FCB4 lea ecx, [esp+0x34]
    W32(c.esp + 0x4Cu, c.edi);  // 0054FCB8 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0054FCC1);  // 0054FCBC call 0x0011D640
    Push(c, 0x804274u);  // 0054FCC1 push 0x804274
    c.ecx = c.esp + 0x20u;  // 0054FCC6 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0054FCCF);  // 0054FCCA call 0x0011EB50
    Push(c, c.ebx);  // 0054FCCF push ebx
    Push(c, c.ebx);  // 0054FCD0 push ebx
    Push(c, c.ebx);  // 0054FCD1 push ebx
    c.edx = c.esp + 0x28u;  // 0054FCD2 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0054FCD6 push 0xD786B4C
    Push(c, c.edx);  // 0054FCDB push edx
    W32(c.esp + 0x60u, 0x4u);  // 0054FCDC mov dword ptr [esp+0x60], 0x04
    CallAt(c, R32(0x9221C4u), 0x0054FCEA);  // 0054FCE4 call [0x009221C4]
    Push(c, 0x639E6AD3u);  // 0054FCEA push 0x639E6AD3
    Push(c, c.eax);  // 0054FCEF push eax
    CallAt(c, R32(0x9221A4u), 0x0054FCF6);  // 0054FCF0 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 0054FCF6 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 0054FCF9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.edi);  // 0054FCFD mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0054FD06);  // 0054FD01 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054FD06 mov eax, [0x00921E04]
    if (uint32_t(R8(c.eax + 0x980u)) == (c.ebx & 0xFF)) goto loc_0054FE37;  // 0054FD11 jz 0x0054FE37
    Push(c, 0x80423Cu);  // 0054FD17 push 0x80423C
    c.ecx = c.esp + 0x24u;  // 0054FD1C lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0054FD25);  // 0054FD20 call 0x0011EB50
    Push(c, c.ebx);  // 0054FD25 push ebx
    Push(c, c.ebx);  // 0054FD26 push ebx
    Push(c, c.ebx);  // 0054FD27 push ebx
    c.ecx = c.esp + 0x2Cu;  // 0054FD28 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0054FD2C push 0xD786B4C
    Push(c, c.ecx);  // 0054FD31 push ecx
    W32(c.esp + 0x60u, 0x5u);  // 0054FD32 mov dword ptr [esp+0x60], 0x05
    CallAt(c, R32(0x9221C4u), 0x0054FD40);  // 0054FD3A call [0x009221C4]
    Push(c, 0x14u);  // 0054FD40 push 0x14
    c.esi = c.eax;  // 0054FD42 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0054FD4A);  // 0054FD44 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0054FD4A add esp, 0x18
    if (c.eax != c.ebx) {  // 0054FD4F jz 0x0054FD69
        W32(c.eax, 0x8023C8u);  // 0054FD51 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0054FD57 mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.esi);  // 0054FD5E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0054FD61 mov [eax+0x0C], ebp
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0054FD64 mov byte ptr [eax+0x10], bl
        goto loc_0054FD6B;  // 0054FD67 jmp 0x0054FD6B
    }
    c.eax = 0u;  // 0054FD69 xor eax, eax
loc_0054FD6B:
    Push(c, c.ebx);  // 0054FD6B push ebx
    Push(c, c.eax);  // 0054FD6C push eax
    Push(c, c.esi);  // 0054FD6D push esi
    Push(c, c.ebx);  // 0054FD6E push ebx
    Push(c, c.ebx);  // 0054FD6F push ebx
    Push(c, c.ebx);  // 0054FD70 push ebx
    CallAt(c, R32(0x92216Cu), 0x0054FD77);  // 0054FD71 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054FD77 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 0054FD7A lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.edi);  // 0054FD7E mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0054FD87);  // 0054FD82 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054FD87 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0054FD8E jz 0x0054FD95
        c.esi = c.eax + 0x4u;  // 0054FD90 lea esi, [eax+0x04]
        goto loc_0054FD97;  // 0054FD93 jmp 0x0054FD97
    }
    c.esi = 0u;  // 0054FD95 xor esi, esi
loc_0054FD97:
    Push(c, 0x804258u);  // 0054FD97 push 0x804258
    c.ecx = c.esp + 0x40u;  // 0054FD9C lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0054FDA5);  // 0054FDA0 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0054FDA5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0054FDA9 push edx
    c.ecx = c.esp + 0x17u;  // 0054FDAA lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 0054FDAE push ecx
    Push(c, c.eax);  // 0054FDAF push eax
    c.edx = c.esp + 0x44u;  // 0054FDB0 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0054FDB4 push edx
    Push(c, c.ecx);  // 0054FDB5 push ecx
    c.ecx = R32(c.esi);  // 0054FDB6 mov ecx, [esi]
    c.eax = c.esp;  // 0054FDB8 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0054FDBA mov [esp+0x54], esp
    Push(c, 0x53B780u);  // 0054FDBE push 0x53B780
    Push(c, c.ebx);  // 0054FDC3 push ebx
    Push(c, c.ebx);  // 0054FDC4 push ebx
    Push(c, c.ebx);  // 0054FDC5 push ebx
    Push(c, c.ebx);  // 0054FDC6 push ebx
    W32(c.esp + 0x74u, 0x6u);  // 0054FDC7 mov dword ptr [esp+0x74], 0x06
    W8(c.esp + 0x3Bu, uint8_t((c.ebx & 0xFF)));  // 0054FDCF mov byte ptr [esp+0x3B], bl
    W32(c.esp + 0x60u, 0x1DBu);  // 0054FDD3 mov dword ptr [esp+0x60], 0x1DB
    W32(c.eax, c.ecx);  // 0054FDDB mov [eax], ecx
    CallAt(c, 0x005655D0, 0x0054FDE2);  // 0054FDDD call 0x005655D0
    c.esp = c.esp + 0x28u;  // 0054FDE2 add esp, 0x28
    c.ecx = c.esp + 0x3Cu;  // 0054FDE5 lea ecx, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.edi);  // 0054FDE9 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0054FDF2);  // 0054FDED call 0x0011D640
    Push(c, 0x80423Cu);  // 0054FDF2 push 0x80423C
    c.ecx = c.esp + 0x28u;  // 0054FDF7 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0054FE00);  // 0054FDFB call 0x0011EB50
    Push(c, c.ebx);  // 0054FE00 push ebx
    Push(c, c.ebx);  // 0054FE01 push ebx
    Push(c, c.ebx);  // 0054FE02 push ebx
    c.edx = c.esp + 0x30u;  // 0054FE03 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 0054FE07 push 0xD786B4C
    Push(c, c.edx);  // 0054FE0C push edx
    W32(c.esp + 0x60u, 0x7u);  // 0054FE0D mov dword ptr [esp+0x60], 0x07
    CallAt(c, R32(0x9221C4u), 0x0054FE1B);  // 0054FE15 call [0x009221C4]
    Push(c, 0x639E6AD3u);  // 0054FE1B push 0x639E6AD3
    Push(c, c.eax);  // 0054FE20 push eax
    CallAt(c, R32(0x9221A4u), 0x0054FE27);  // 0054FE21 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 0054FE27 add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 0054FE2A lea ecx, [esp+0x24]
    W32(c.esp + 0x4Cu, c.edi);  // 0054FE2E mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0054FE37);  // 0054FE32 call 0x0011D640
loc_0054FE37:
    Push(c, c.ebx);  // 0054FE37 push ebx
    CallAt(c, 0x0011E540, 0x0054FE3D);  // 0054FE38 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0054FE3D add esp, 0x04
    goto loc_0054FBC1;  // 0054FE40 jmp 0x0054FBC1
}

// BroLvl_kasserine_BazookerFire_WaitLoop_552020 (00552020): the texts bazooker, forceShoot, dummy_reload; calls DynArray_Resize, ScriptString_FromText, ScriptString_Copy, ScriptString_Release, ScrField_anim_movement, Scr_Wait, ScrField_hec299128, ScrField_h0feddbea, Scr_StartThread_ent_arrent_str_i_f_f_b_KASSRINE, Scr_WaitFrames, ScrHandle_GetString2C40, Scr_HashName, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, BroScr_PutGunInHand, Scr_Free; the script interface's 0x922C44, 0x922B20, 0x9221A4, 0x922928, 0x92216C, 0x922BA0, 0x9224C0, 0x922D34; a loop; an SEH frame
void BroLvl_kasserine_BazookerFire_WaitLoop_552020(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00552020 push 0xFFFFFFFF
    Push(c, 0x34B12Cu);  // 00552022 push 0x34B12C
    c.eax = R32(c.fs_base);  // 00552027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0055202D push eax
    W32(c.fs_base, c.esp);  // 0055202E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00552035 sub esp, 0x58
    Push(c, c.ebx);  // 00552038 push ebx
    c.ebx = 0u;  // 00552039 xor ebx, ebx
    Push(c, c.esi);  // 0055203B push esi
    Push(c, c.edi);  // 0055203C push edi
    W32(c.esp + 0x28u, c.ebx);  // 0055203D mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00552041 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00552045 mov [esp+0x30], ebx
    Push(c, 0x4u);  // 00552049 push 0x04
    Push(c, 0x1u);  // 0055204B push 0x01
    c.ecx = c.esp + 0x30u;  // 0055204D lea ecx, [esp+0x30]
    W32(c.esp + 0x74u, c.ebx);  // 00552051 mov [esp+0x74], ebx
    CallAt(c, 0x00015A90, 0x0055205A);  // 00552055 call 0x00015A90
    c.eax = R32(0x921E04u);  // 0055205A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x894u);  // 0055205F mov ecx, [eax+0x894]
    c.edx = R32(c.esp + 0x28u);  // 00552065 mov edx, [esp+0x28]
    W32(c.edx, c.ecx);  // 00552069 mov [edx], ecx
    Push(c, 0x8043C0u);  // 0055206B push 0x8043C0
    c.ecx = c.esp + 0x10u;  // 00552070 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00552079);  // 00552074 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00552079 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 0055207F push ecx
    c.eax = c.esp + 0x10u;  // 00552080 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 00552084 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00552086 mov [esp+0x20], esp
    Push(c, c.eax);  // 0055208A push eax
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 0055208B mov byte ptr [esp+0x74], 0x01
    c.esi = c.esi + 0x894u;  // 00552090 add esi, 0x894
    CallAt(c, 0x0011D5E0, 0x0055209B);  // 00552096 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 0055209B mov ecx, [esi]
    Push(c, c.ecx);  // 0055209D push ecx
    CallAt(c, R32(0x922C44u), 0x005520A4);  // 0055209E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005520A4 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005520A7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 005520AB mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x005520B4);  // 005520AF call 0x0011D640
    goto loc_005520C0;  // 005520B4 jmp 0x005520C0
loc_005520C0:
    c.edx = R32(0x921E04u);  // 005520C0 mov edx, [0x00921E04]
    Push(c, c.ecx);  // 005520C6 push ecx
    c.ecx = R32(c.edx + 0x894u);  // 005520C7 mov ecx, [edx+0x894]
    c.eax = c.esp;  // 005520CD mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005520CF mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005520D3 mov [eax], ecx
    CallAt(c, 0x00190DD0, 0x005520DA);  // 005520D5 call 0x00190DD0
    c.ecx = R32(c.eax);  // 005520DA mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 005520DC add esp, 0x04
    if (c.ecx != 0x385D90u) {  // 005520E5 jz 0x005520F6
        Push(c, 0x3E4CCCCDu);  // 005520E7 push 0x3E4CCCCD
        CallAt(c, 0x0011E4F0, 0x005520F1);  // 005520EC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005520F1 add esp, 0x04
        goto loc_005520C0;  // 005520F4 jmp 0x005520C0
    }
    c.edx = R32(0x921E04u);  // 005520F6 mov edx, [0x00921E04]
    Push(c, c.ecx);  // 005520FC push ecx
    c.ecx = R32(c.edx + 0x894u);  // 005520FD mov ecx, [edx+0x894]
    c.eax = c.esp;  // 00552103 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00552105 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00552109 mov [eax], ecx
    CallAt(c, 0x00191290, 0x00552110);  // 0055210B call 0x00191290
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00552110 mov byte ptr [eax], bl
    c.edx = R32(0x921E04u);  // 00552112 mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x894u);  // 00552118 mov ecx, [edx+0x894]
    c.eax = c.esp;  // 0055211E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00552120 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00552124 mov [eax], ecx
    CallAt(c, 0x001905D0, 0x0055212B);  // 00552126 call 0x001905D0
    c.edi = R32(c.eax);  // 0055212B mov edi, [eax]
    c.esp = c.esp + 0x4u;  // 0055212D add esp, 0x04
    Push(c, 0x7F63F0u);  // 00552130 push 0x7F63F0
    c.ecx = c.esp + 0x20u;  // 00552135 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055213E);  // 00552139 call 0x0011EB50
    c.esi = c.eax;  // 0055213E mov esi, eax
    c.edx = R32(0x921E04u);  // 00552140 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8E0u);  // 00552146 mov eax, [edx+0x8E0]
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0055214C movss xmm0, dword ptr [0x0083EB3C]
    Push(c, c.eax);  // 00552154 push eax
    c.ecx = c.esp + 0x44u;  // 00552155 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00552159 push ecx
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 0055215A mov byte ptr [esp+0x74], 0x02
    W32(c.esp + 0x14u, 0x1u);  // 0055215F mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x1Cu, 0x1u);  // 00552167 mov dword ptr [esp+0x1C], 0x01
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0055216F movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B20u), 0x0055217B);  // 00552175 call [0x00922B20]
    c.edx = R32(c.eax);  // 0055217B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0055217D mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00552180 add esp, 0x08
    W32(c.esp + 0x34u, c.edx);  // 00552183 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 00552187 mov edx, [eax+0x08]
    c.eax = c.esp + 0xCu;  // 0055218A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0055218E push eax
    c.eax = R32(0x921E04u);  // 0055218F mov eax, [0x00921E04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00552194 mov [esp+0x3C], ecx
    c.ecx = c.eax + 0x8E0u;  // 00552198 lea ecx, [eax+0x8E0]
    c.eax = R32(c.eax + 0x894u);  // 0055219E mov eax, [eax+0x894]
    Push(c, c.ecx);  // 005521A4 push ecx
    W32(c.esp + 0x44u, c.edx);  // 005521A5 mov [esp+0x44], edx
    c.edx = c.esp + 0x1Cu;  // 005521A9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005521AD push edx
    Push(c, c.esi);  // 005521AE push esi
    c.ecx = c.esp + 0x28u;  // 005521AF lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005521B3 push ecx
    c.edx = c.esp + 0x48u;  // 005521B4 lea edx, [esp+0x48]
    Push(c, c.edx);  // 005521B8 push edx
    Push(c, c.ecx);  // 005521B9 push ecx
    c.ecx = c.esp;  // 005521BA mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 005521BC mov [esp+0x40], esp
    Push(c, 0x534450u);  // 005521C0 push 0x534450
    Push(c, c.ebx);  // 005521C5 push ebx
    Push(c, c.ebx);  // 005521C6 push ebx
    Push(c, c.ebx);  // 005521C7 push ebx
    Push(c, c.ebx);  // 005521C8 push ebx
    W32(c.ecx, c.eax);  // 005521C9 mov [ecx], eax
    CallAt(c, 0x00565530, 0x005521D0);  // 005521CB call 0x00565530
    c.esp = c.esp + 0x30u;  // 005521D0 add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 005521D3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 005521D7 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x005521E0);  // 005521DB call 0x0011D640
loc_005521E0:
    Push(c, c.ecx);  // 005521E0 push ecx
    c.ecx = R32(0x921E04u);  // 005521E1 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x894u);  // 005521E7 mov edx, [ecx+0x894]
    c.eax = c.esp;  // 005521ED mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005521EF mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005521F3 mov [eax], edx
    CallAt(c, 0x001905D0, 0x005521FA);  // 005521F5 call 0x001905D0
    c.ecx = R32(c.eax);  // 005521FA mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 005521FC add esp, 0x04
    if (c.edi == c.ecx) {  // 00552201 jnz 0x0055220E
        Push(c, c.ebx);  // 00552203 push ebx
        CallAt(c, 0x0011E540, 0x00552209);  // 00552204 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 00552209 add esp, 0x04
        goto loc_005521E0;  // 0055220C jmp 0x005521E0
    }
    c.eax = R32(0x921E04u);  // 0055220E mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x894u);  // 00552213 mov eax, [eax+0x894]
    Push(c, 0xCD9E558Bu);  // 00552219 push 0xCD9E558B
    Push(c, c.eax);  // 0055221E push eax
    CallAt(c, R32(0x9221A4u), 0x00552225);  // 0055221F call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 00552225 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x894u);  // 0055222B mov eax, [ecx+0x894]
    Push(c, 0x2CF20DE4u);  // 00552231 push 0x2CF20DE4
    Push(c, c.eax);  // 00552236 push eax
    CallAt(c, R32(0x9221A4u), 0x0055223D);  // 00552237 call [0x009221A4]
    Push(c, 0x3E800000u);  // 0055223D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00552247);  // 00552242 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 00552247 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x8E0u);  // 0055224D mov esi, [edx+0x8E0]
    Push(c, 0xCu);  // 00552253 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055225B);  // 00552255 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0055225B add esp, 0x18
    if (c.eax != c.ebx) {  // 00552260 jz 0x00552274
        W32(c.eax, 0x7F5BA0u);  // 00552262 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x538330u);  // 00552268 mov dword ptr [eax+0x04], 0x538330
        W32(c.eax + 0x8u, c.esi);  // 0055226F mov [eax+0x08], esi
        goto loc_00552276;  // 00552272 jmp 0x00552276
    }
    c.eax = 0u;  // 00552274 xor eax, eax
loc_00552276:
    Push(c, c.ebx);  // 00552276 push ebx
    Push(c, c.eax);  // 00552277 push eax
    Push(c, c.esi);  // 00552278 push esi
    Push(c, c.ebx);  // 00552279 push ebx
    Push(c, c.ebx);  // 0055227A push ebx
    Push(c, c.ebx);  // 0055227B push ebx
    CallAt(c, R32(0x92216Cu), 0x00552282);  // 0055227C call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00552282 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00552287 add esp, 0x18
    if (c.eax != c.ebx) {  // 0055228C jz 0x00552293
        c.ecx = c.eax + 0x4u;  // 0055228E lea ecx, [eax+0x04]
        goto loc_00552295;  // 00552291 jmp 0x00552295
    }
    c.ecx = 0u;  // 00552293 xor ecx, ecx
loc_00552295:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00552295 movss xmm0, dword ptr [0x0083EBA8]
    c.esi = R32(c.ecx);  // 0055229D mov esi, [ecx]
    Push(c, 0x18u);  // 0055229F push 0x18
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005522A1 movss [esp+0x20], xmm0
    c.edi = c.eax + 0x8C0u;  // 005522A7 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x005522B3);  // 005522AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005522B3 add esp, 0x04
    if (c.eax != c.ebx) {  // 005522B8 jz 0x005522DF
        c.edx = R32(c.esp + 0x1Cu);  // 005522BA mov edx, [esp+0x1C]
        W32(c.eax, 0x8023D4u);  // 005522BE mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 005522C4 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 005522CB mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 005522CE mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 005522D0 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x5u);  // 005522D3 mov dword ptr [eax+0x10], 0x05
        W32(c.eax + 0x14u, c.edx);  // 005522DA mov [eax+0x14], edx
        goto loc_005522E1;  // 005522DD jmp 0x005522E1
    }
    c.eax = 0u;  // 005522DF xor eax, eax
loc_005522E1:
    Push(c, c.ebx);  // 005522E1 push ebx
    Push(c, c.eax);  // 005522E2 push eax
    Push(c, c.esi);  // 005522E3 push esi
    Push(c, c.ebx);  // 005522E4 push ebx
    Push(c, c.ebx);  // 005522E5 push ebx
    Push(c, c.ebx);  // 005522E6 push ebx
    CallAt(c, R32(0x92216Cu), 0x005522ED);  // 005522E7 call [0x0092216C]
    Push(c, 0x3F800000u);  // 005522ED push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005522F7);  // 005522F2 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005522F7 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 005522FD add esp, 0x1C
    c.eax = c.esp + 0x18u;  // 00552300 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00552304 push eax
    c.ecx = c.ecx + 0x894u;  // 00552305 add ecx, 0x894
    CallAt(c, 0x0011A170, 0x00552310);  // 0055230B call 0x0011A170
    c.esi = c.eax;  // 00552310 mov esi, eax
    c.ecx = c.esp + 0x24u;  // 00552312 lea ecx, [esp+0x24]
    Push(c, 0x8043B0u);  // 00552316 push 0x8043B0
    Push(c, c.ecx);  // 0055231B push ecx
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 0055231C mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011D890, 0x00552326);  // 00552321 call 0x0011D890
    c.edx = c.esp + 0x1Cu;  // 00552326 lea edx, [esp+0x1C]
    Push(c, c.esi);  // 0055232A push esi
    Push(c, c.edx);  // 0055232B push edx
    c.edi = c.eax;  // 0055232C mov edi, eax
    CallAt(c, 0x0011D8B0, 0x00552333);  // 0055232E call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 00552333 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00552339 add esp, 0x10
    Push(c, c.eax);  // 0055233C push eax
    c.ecx = c.ecx + 0x19Cu;  // 0055233D add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00552348);  // 00552343 call 0x004641E0
    c.esi = c.eax;  // 00552348 mov esi, eax
    Push(c, c.edi);  // 0055234A push edi
    c.eax = c.esp + 0x20u;  // 0055234B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0055234F push eax
    c.ecx = c.esi;  // 00552350 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00552357);  // 00552352 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00552357 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0055235A mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 00552360 jnz 0x0055237F
        c.ecx = R32(c.edi);  // 00552362 mov ecx, [edi]
        c.edx = c.esp + 0x1Cu;  // 00552364 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00552368 push edx
        c.eax = c.esp + 0x10u;  // 00552369 lea eax, [esp+0x10]
        W32(c.esp + 0x20u, c.ecx);  // 0055236D mov [esp+0x20], ecx
        Push(c, c.eax);  // 00552371 push eax
        c.ecx = c.esi;  // 00552372 mov ecx, esi
        W32(c.esp + 0x28u, c.ebx);  // 00552374 mov [esp+0x28], ebx
        CallAt(c, 0x004608A0, 0x0055237D);  // 00552378 call 0x004608A0
        c.eax = R32(c.eax);  // 0055237D mov eax, [eax]
    }
    c.ecx = R32(0x921E04u);  // 0055237F mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x894u);  // 00552385 mov edx, [ecx+0x894]
    c.esi = R32(c.eax + 0xCu);  // 0055238B mov esi, [eax+0x0C]
    Push(c, c.edx);  // 0055238E push edx
    c.eax = c.esp + 0x50u;  // 0055238F lea eax, [esp+0x50]
    Push(c, c.eax);  // 00552393 push eax
    CallAt(c, R32(0x922BA0u), 0x0055239A);  // 00552394 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0055239A mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0055239C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005523A0 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 005523A3 mov ecx, [0x00921E04]
    W32(c.esp + 0x40u, c.edx);  // 005523A9 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005523AD mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 005523B0 mov [esp+0x44], eax
    c.edx = R32(c.ecx + 0x894u);  // 005523B4 mov edx, [ecx+0x894]
    Push(c, c.edx);  // 005523BA push edx
    c.eax = c.esp + 0x64u;  // 005523BB lea eax, [esp+0x64]
    Push(c, c.eax);  // 005523BF push eax
    CallAt(c, R32(0x922B20u), 0x005523C6);  // 005523C0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005523C6 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 005523C8 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 005523CC mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 005523CF mov ecx, [0x00921E04]
    W32(c.esp + 0x54u, c.edx);  // 005523D5 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 005523D9 mov eax, [eax+0x08]
    Push(c, c.esi);  // 005523DC push esi
    W32(c.esp + 0x5Cu, c.eax);  // 005523DD mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x894u);  // 005523E1 mov eax, [ecx+0x894]
    c.edx = c.esp + 0x48u;  // 005523E7 lea edx, [esp+0x48]
    Push(c, c.edx);  // 005523EB push edx
    c.ecx = c.esp + 0x58u;  // 005523EC lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005523F0 push ecx
    Push(c, 0xCE00786Eu);  // 005523F1 push 0xCE00786E
    Push(c, c.eax);  // 005523F6 push eax
    CallAt(c, R32(0x9224C0u), 0x005523FD);  // 005523F7 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005523FD add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00552400 lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00552404 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x0055240D);  // 00552408 call 0x0011D640
    Push(c, 0x3F000000u);  // 0055240D push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00552417);  // 00552412 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 00552417 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x894u);  // 0055241D mov eax, [edx+0x894]
    Push(c, 0x88288AC0u);  // 00552423 push 0x88288AC0
    Push(c, c.eax);  // 00552428 push eax
    CallAt(c, R32(0x922D34u), 0x0055242F);  // 00552429 call [0x00922D34]
    c.esp = c.esp + 0xCu;  // 0055242F add esp, 0x0C
    c.eax = 0x7151174u;  // 00552432 mov eax, 0x7151174
    Push(c, c.eax);  // 00552437 push eax
    Push(c, c.ecx);  // 00552438 push ecx
    c.ecx = R32(0x921E04u);  // 00552439 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x894u);  // 0055243F mov edx, [ecx+0x894]
    c.eax = c.esp;  // 00552445 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00552447 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0055244B mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x00552452);  // 0055244D call 0x001AD3F0
    c.eax = R32(c.esp + 0x30u);  // 00552452 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00552456 push eax
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 00552457 mov dword ptr [esp+0x78], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00552464);  // 0055245F call 0x002F5E10
    c.ecx = R32(c.esp + 0x70u);  // 00552464 mov ecx, [esp+0x70]
    c.esp = c.esp + 0xCu;  // 00552468 add esp, 0x0C
    c.edi = Pop(c);  // 0055246B pop edi
    c.esi = Pop(c);  // 0055246C pop esi
    W32(c.fs_base, c.ecx);  // 0055246D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00552474 pop ebx
    c.esp = c.esp + 0x64u;  // 00552475 add esp, 0x64
    return Ret(c);  // 00552478 ret
}

// BroLvl_kasserine_BazookerFire_WaitLoop_5520B6 (005520B6): a piece of BroLvl_kasserine_BazookerFire (+0x96); the texts forceShoot, dummy_reload; calls ScrField_anim_movement, Scr_Wait, ScrField_hec299128, ScrField_h0feddbea, ScriptString_FromText, Scr_StartThread_ent_arrent_str_i_f_f_b_KASSRINE, ScriptString_Release, Scr_WaitFrames, ScrHandle_GetString2C40, Scr_HashName, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, BroScr_PutGunInHand, Scr_Free; the script interface's 0x922B20, 0x9221A4, 0x922928, 0x92216C, 0x922BA0, 0x9224C0, 0x922D34; a loop
void BroLvl_kasserine_BazookerFire_WaitLoop_5520B6(X86Context& c) {
    c.esp = c.esp;  // 005520B6 lea esp, [esp]
    c.ecx = c.ecx;  // 005520BD lea ecx, [ecx]
loc_005520C0:
    c.edx = R32(0x921E04u);  // 005520C0 mov edx, [0x00921E04]
    Push(c, c.ecx);  // 005520C6 push ecx
    c.ecx = R32(c.edx + 0x894u);  // 005520C7 mov ecx, [edx+0x894]
    c.eax = c.esp;  // 005520CD mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005520CF mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005520D3 mov [eax], ecx
    CallAt(c, 0x00190DD0, 0x005520DA);  // 005520D5 call 0x00190DD0
    c.ecx = R32(c.eax);  // 005520DA mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 005520DC add esp, 0x04
    if (c.ecx != 0x385D90u) {  // 005520E5 jz 0x005520F6
        Push(c, 0x3E4CCCCDu);  // 005520E7 push 0x3E4CCCCD
        CallAt(c, 0x0011E4F0, 0x005520F1);  // 005520EC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005520F1 add esp, 0x04
        goto loc_005520C0;  // 005520F4 jmp 0x005520C0
    }
    c.edx = R32(0x921E04u);  // 005520F6 mov edx, [0x00921E04]
    Push(c, c.ecx);  // 005520FC push ecx
    c.ecx = R32(c.edx + 0x894u);  // 005520FD mov ecx, [edx+0x894]
    c.eax = c.esp;  // 00552103 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00552105 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00552109 mov [eax], ecx
    CallAt(c, 0x00191290, 0x00552110);  // 0055210B call 0x00191290
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00552110 mov byte ptr [eax], bl
    c.edx = R32(0x921E04u);  // 00552112 mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x894u);  // 00552118 mov ecx, [edx+0x894]
    c.eax = c.esp;  // 0055211E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00552120 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00552124 mov [eax], ecx
    CallAt(c, 0x001905D0, 0x0055212B);  // 00552126 call 0x001905D0
    c.edi = R32(c.eax);  // 0055212B mov edi, [eax]
    c.esp = c.esp + 0x4u;  // 0055212D add esp, 0x04
    Push(c, 0x7F63F0u);  // 00552130 push 0x7F63F0
    c.ecx = c.esp + 0x20u;  // 00552135 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055213E);  // 00552139 call 0x0011EB50
    c.esi = c.eax;  // 0055213E mov esi, eax
    c.edx = R32(0x921E04u);  // 00552140 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8E0u);  // 00552146 mov eax, [edx+0x8E0]
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0055214C movss xmm0, dword ptr [0x0083EB3C]
    Push(c, c.eax);  // 00552154 push eax
    c.ecx = c.esp + 0x44u;  // 00552155 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00552159 push ecx
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 0055215A mov byte ptr [esp+0x74], 0x02
    W32(c.esp + 0x14u, 0x1u);  // 0055215F mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x1Cu, 0x1u);  // 00552167 mov dword ptr [esp+0x1C], 0x01
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0055216F movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B20u), 0x0055217B);  // 00552175 call [0x00922B20]
    c.edx = R32(c.eax);  // 0055217B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0055217D mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00552180 add esp, 0x08
    W32(c.esp + 0x34u, c.edx);  // 00552183 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 00552187 mov edx, [eax+0x08]
    c.eax = c.esp + 0xCu;  // 0055218A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0055218E push eax
    c.eax = R32(0x921E04u);  // 0055218F mov eax, [0x00921E04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00552194 mov [esp+0x3C], ecx
    c.ecx = c.eax + 0x8E0u;  // 00552198 lea ecx, [eax+0x8E0]
    c.eax = R32(c.eax + 0x894u);  // 0055219E mov eax, [eax+0x894]
    Push(c, c.ecx);  // 005521A4 push ecx
    W32(c.esp + 0x44u, c.edx);  // 005521A5 mov [esp+0x44], edx
    c.edx = c.esp + 0x1Cu;  // 005521A9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005521AD push edx
    Push(c, c.esi);  // 005521AE push esi
    c.ecx = c.esp + 0x28u;  // 005521AF lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005521B3 push ecx
    c.edx = c.esp + 0x48u;  // 005521B4 lea edx, [esp+0x48]
    Push(c, c.edx);  // 005521B8 push edx
    Push(c, c.ecx);  // 005521B9 push ecx
    c.ecx = c.esp;  // 005521BA mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 005521BC mov [esp+0x40], esp
    Push(c, 0x534450u);  // 005521C0 push 0x534450
    Push(c, c.ebx);  // 005521C5 push ebx
    Push(c, c.ebx);  // 005521C6 push ebx
    Push(c, c.ebx);  // 005521C7 push ebx
    Push(c, c.ebx);  // 005521C8 push ebx
    W32(c.ecx, c.eax);  // 005521C9 mov [ecx], eax
    CallAt(c, 0x00565530, 0x005521D0);  // 005521CB call 0x00565530
    c.esp = c.esp + 0x30u;  // 005521D0 add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 005521D3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 005521D7 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x005521E0);  // 005521DB call 0x0011D640
loc_005521E0:
    Push(c, c.ecx);  // 005521E0 push ecx
    c.ecx = R32(0x921E04u);  // 005521E1 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x894u);  // 005521E7 mov edx, [ecx+0x894]
    c.eax = c.esp;  // 005521ED mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005521EF mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005521F3 mov [eax], edx
    CallAt(c, 0x001905D0, 0x005521FA);  // 005521F5 call 0x001905D0
    c.ecx = R32(c.eax);  // 005521FA mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 005521FC add esp, 0x04
    if (c.edi == c.ecx) {  // 00552201 jnz 0x0055220E
        Push(c, c.ebx);  // 00552203 push ebx
        CallAt(c, 0x0011E540, 0x00552209);  // 00552204 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 00552209 add esp, 0x04
        goto loc_005521E0;  // 0055220C jmp 0x005521E0
    }
    c.eax = R32(0x921E04u);  // 0055220E mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x894u);  // 00552213 mov eax, [eax+0x894]
    Push(c, 0xCD9E558Bu);  // 00552219 push 0xCD9E558B
    Push(c, c.eax);  // 0055221E push eax
    CallAt(c, R32(0x9221A4u), 0x00552225);  // 0055221F call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 00552225 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x894u);  // 0055222B mov eax, [ecx+0x894]
    Push(c, 0x2CF20DE4u);  // 00552231 push 0x2CF20DE4
    Push(c, c.eax);  // 00552236 push eax
    CallAt(c, R32(0x9221A4u), 0x0055223D);  // 00552237 call [0x009221A4]
    Push(c, 0x3E800000u);  // 0055223D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00552247);  // 00552242 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 00552247 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x8E0u);  // 0055224D mov esi, [edx+0x8E0]
    Push(c, 0xCu);  // 00552253 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055225B);  // 00552255 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0055225B add esp, 0x18
    if (c.eax != c.ebx) {  // 00552260 jz 0x00552274
        W32(c.eax, 0x7F5BA0u);  // 00552262 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x538330u);  // 00552268 mov dword ptr [eax+0x04], 0x538330
        W32(c.eax + 0x8u, c.esi);  // 0055226F mov [eax+0x08], esi
        goto loc_00552276;  // 00552272 jmp 0x00552276
    }
    c.eax = 0u;  // 00552274 xor eax, eax
loc_00552276:
    Push(c, c.ebx);  // 00552276 push ebx
    Push(c, c.eax);  // 00552277 push eax
    Push(c, c.esi);  // 00552278 push esi
    Push(c, c.ebx);  // 00552279 push ebx
    Push(c, c.ebx);  // 0055227A push ebx
    Push(c, c.ebx);  // 0055227B push ebx
    CallAt(c, R32(0x92216Cu), 0x00552282);  // 0055227C call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00552282 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00552287 add esp, 0x18
    if (c.eax != c.ebx) {  // 0055228C jz 0x00552293
        c.ecx = c.eax + 0x4u;  // 0055228E lea ecx, [eax+0x04]
        goto loc_00552295;  // 00552291 jmp 0x00552295
    }
    c.ecx = 0u;  // 00552293 xor ecx, ecx
loc_00552295:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00552295 movss xmm0, dword ptr [0x0083EBA8]
    c.esi = R32(c.ecx);  // 0055229D mov esi, [ecx]
    Push(c, 0x18u);  // 0055229F push 0x18
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005522A1 movss [esp+0x20], xmm0
    c.edi = c.eax + 0x8C0u;  // 005522A7 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x005522B3);  // 005522AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005522B3 add esp, 0x04
    if (c.eax != c.ebx) {  // 005522B8 jz 0x005522DF
        c.edx = R32(c.esp + 0x1Cu);  // 005522BA mov edx, [esp+0x1C]
        W32(c.eax, 0x8023D4u);  // 005522BE mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 005522C4 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 005522CB mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 005522CE mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 005522D0 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x5u);  // 005522D3 mov dword ptr [eax+0x10], 0x05
        W32(c.eax + 0x14u, c.edx);  // 005522DA mov [eax+0x14], edx
        goto loc_005522E1;  // 005522DD jmp 0x005522E1
    }
    c.eax = 0u;  // 005522DF xor eax, eax
loc_005522E1:
    Push(c, c.ebx);  // 005522E1 push ebx
    Push(c, c.eax);  // 005522E2 push eax
    Push(c, c.esi);  // 005522E3 push esi
    Push(c, c.ebx);  // 005522E4 push ebx
    Push(c, c.ebx);  // 005522E5 push ebx
    Push(c, c.ebx);  // 005522E6 push ebx
    CallAt(c, R32(0x92216Cu), 0x005522ED);  // 005522E7 call [0x0092216C]
    Push(c, 0x3F800000u);  // 005522ED push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005522F7);  // 005522F2 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005522F7 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 005522FD add esp, 0x1C
    c.eax = c.esp + 0x18u;  // 00552300 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00552304 push eax
    c.ecx = c.ecx + 0x894u;  // 00552305 add ecx, 0x894
    CallAt(c, 0x0011A170, 0x00552310);  // 0055230B call 0x0011A170
    c.esi = c.eax;  // 00552310 mov esi, eax
    c.ecx = c.esp + 0x24u;  // 00552312 lea ecx, [esp+0x24]
    Push(c, 0x8043B0u);  // 00552316 push 0x8043B0
    Push(c, c.ecx);  // 0055231B push ecx
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 0055231C mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011D890, 0x00552326);  // 00552321 call 0x0011D890
    c.edx = c.esp + 0x1Cu;  // 00552326 lea edx, [esp+0x1C]
    Push(c, c.esi);  // 0055232A push esi
    Push(c, c.edx);  // 0055232B push edx
    c.edi = c.eax;  // 0055232C mov edi, eax
    CallAt(c, 0x0011D8B0, 0x00552333);  // 0055232E call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 00552333 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00552339 add esp, 0x10
    Push(c, c.eax);  // 0055233C push eax
    c.ecx = c.ecx + 0x19Cu;  // 0055233D add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00552348);  // 00552343 call 0x004641E0
    c.esi = c.eax;  // 00552348 mov esi, eax
    Push(c, c.edi);  // 0055234A push edi
    c.eax = c.esp + 0x20u;  // 0055234B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0055234F push eax
    c.ecx = c.esi;  // 00552350 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00552357);  // 00552352 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00552357 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0055235A mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 00552360 jnz 0x0055237F
        c.ecx = R32(c.edi);  // 00552362 mov ecx, [edi]
        c.edx = c.esp + 0x1Cu;  // 00552364 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00552368 push edx
        c.eax = c.esp + 0x10u;  // 00552369 lea eax, [esp+0x10]
        W32(c.esp + 0x20u, c.ecx);  // 0055236D mov [esp+0x20], ecx
        Push(c, c.eax);  // 00552371 push eax
        c.ecx = c.esi;  // 00552372 mov ecx, esi
        W32(c.esp + 0x28u, c.ebx);  // 00552374 mov [esp+0x28], ebx
        CallAt(c, 0x004608A0, 0x0055237D);  // 00552378 call 0x004608A0
        c.eax = R32(c.eax);  // 0055237D mov eax, [eax]
    }
    c.ecx = R32(0x921E04u);  // 0055237F mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x894u);  // 00552385 mov edx, [ecx+0x894]
    c.esi = R32(c.eax + 0xCu);  // 0055238B mov esi, [eax+0x0C]
    Push(c, c.edx);  // 0055238E push edx
    c.eax = c.esp + 0x50u;  // 0055238F lea eax, [esp+0x50]
    Push(c, c.eax);  // 00552393 push eax
    CallAt(c, R32(0x922BA0u), 0x0055239A);  // 00552394 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0055239A mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0055239C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005523A0 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 005523A3 mov ecx, [0x00921E04]
    W32(c.esp + 0x40u, c.edx);  // 005523A9 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005523AD mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 005523B0 mov [esp+0x44], eax
    c.edx = R32(c.ecx + 0x894u);  // 005523B4 mov edx, [ecx+0x894]
    Push(c, c.edx);  // 005523BA push edx
    c.eax = c.esp + 0x64u;  // 005523BB lea eax, [esp+0x64]
    Push(c, c.eax);  // 005523BF push eax
    CallAt(c, R32(0x922B20u), 0x005523C6);  // 005523C0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005523C6 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 005523C8 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 005523CC mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 005523CF mov ecx, [0x00921E04]
    W32(c.esp + 0x54u, c.edx);  // 005523D5 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 005523D9 mov eax, [eax+0x08]
    Push(c, c.esi);  // 005523DC push esi
    W32(c.esp + 0x5Cu, c.eax);  // 005523DD mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x894u);  // 005523E1 mov eax, [ecx+0x894]
    c.edx = c.esp + 0x48u;  // 005523E7 lea edx, [esp+0x48]
    Push(c, c.edx);  // 005523EB push edx
    c.ecx = c.esp + 0x58u;  // 005523EC lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005523F0 push ecx
    Push(c, 0xCE00786Eu);  // 005523F1 push 0xCE00786E
    Push(c, c.eax);  // 005523F6 push eax
    CallAt(c, R32(0x9224C0u), 0x005523FD);  // 005523F7 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005523FD add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00552400 lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00552404 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x0055240D);  // 00552408 call 0x0011D640
    Push(c, 0x3F000000u);  // 0055240D push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00552417);  // 00552412 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 00552417 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x894u);  // 0055241D mov eax, [edx+0x894]
    Push(c, 0x88288AC0u);  // 00552423 push 0x88288AC0
    Push(c, c.eax);  // 00552428 push eax
    CallAt(c, R32(0x922D34u), 0x0055242F);  // 00552429 call [0x00922D34]
    c.esp = c.esp + 0xCu;  // 0055242F add esp, 0x0C
    c.eax = 0x7151174u;  // 00552432 mov eax, 0x7151174
    Push(c, c.eax);  // 00552437 push eax
    Push(c, c.ecx);  // 00552438 push ecx
    c.ecx = R32(0x921E04u);  // 00552439 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x894u);  // 0055243F mov edx, [ecx+0x894]
    c.eax = c.esp;  // 00552445 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00552447 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0055244B mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x00552452);  // 0055244D call 0x001AD3F0
    c.eax = R32(c.esp + 0x30u);  // 00552452 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00552456 push eax
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 00552457 mov dword ptr [esp+0x78], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00552464);  // 0055245F call 0x002F5E10
    c.ecx = R32(c.esp + 0x70u);  // 00552464 mov ecx, [esp+0x70]
    c.esp = c.esp + 0xCu;  // 00552468 add esp, 0x0C
    c.edi = Pop(c);  // 0055246B pop edi
    c.esi = Pop(c);  // 0055246C pop esi
    W32(c.fs_base, c.ecx);  // 0055246D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00552474 pop ebx
    c.esp = c.esp + 0x64u;  // 00552475 add esp, 0x64
    return Ret(c);  // 00552478 ret
}

// BroLvl_kasserine_Event3HawkinsGetShot_RunOn_553030 (00553030): a piece of BroLvl_kasserine_Event3HawkinsGetShot (+0x560); the texts heal, heal_to_crouch; calls DynArray_Resize, Scr_WaitTillArgs, ScrHandle_GetString2C40, Scr_HashName, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_Free; the script interface's 0x9221A4, 0x922B20, 0x9224C0; an SEH frame
void BroLvl_kasserine_Event3HawkinsGetShot_RunOn_553030(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00553030 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00553036 push 0xFFFFFFFF
    Push(c, 0x34B1F1u);  // 00553038 push 0x34B1F1
    Push(c, c.eax);  // 0055303D push eax
    c.eax = R32(0x921E04u);  // 0055303E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00553043 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 0055304A sub esp, 0x54
    Push(c, c.ebx);  // 0055304D push ebx
    Push(c, c.ebp);  // 0055304E push ebp
    c.ebx = 0u;  // 0055304F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00553053 push esi
    Push(c, c.edi);  // 00553054 push edi
    if (ua != ub) {  // 00553055 jz 0x0055305C
        c.eax = c.eax + 0x4u;  // 00553057 add eax, 0x04
        goto loc_0055305E;  // 0055305A jmp 0x0055305E
    }
    c.eax = 0u;  // 0055305C xor eax, eax
loc_0055305E:
    c.eax = R32(c.eax);  // 0055305E mov eax, [eax]
    Push(c, 0xA6B1FE5Cu);  // 00553060 push 0xA6B1FE5C
    Push(c, c.eax);  // 00553065 push eax
    CallAt(c, R32(0x9221A4u), 0x0055306C);  // 00553066 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0055306C add esp, 0x08
    W32(c.esp + 0x34u, c.ebx);  // 0055306F mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00553073 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00553077 mov [esp+0x3C], ebx
    Push(c, 0x4u);  // 0055307B push 0x04
    Push(c, 0x1u);  // 0055307D push 0x01
    c.ecx = c.esp + 0x3Cu;  // 0055307F lea ecx, [esp+0x3C]
    W32(c.esp + 0x74u, c.ebx);  // 00553083 mov [esp+0x74], ebx
    CallAt(c, 0x00015A90, 0x0055308C);  // 00553087 call 0x00015A90
    c.eax = R32(0x921E04u);  // 0055308C mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 00553091 mov ecx, [eax+0x890]
    c.ebp = R32(c.esp + 0x34u);  // 00553097 mov ebp, [esp+0x34]
    Push(c, c.ecx);  // 0055309B push ecx
    W32(c.ebp, c.ecx);  // 0055309C mov [ebp], ecx
    c.eax = c.esp;  // 0055309F mov eax, esp
    W32(c.eax, c.ebx);  // 005530A1 mov [eax], ebx
    W32(c.esp + 0x20u, c.esp);  // 005530A3 mov [esp+0x20], esp
    Push(c, c.ecx);  // 005530A7 push ecx
    c.eax = c.esp;  // 005530A8 mov eax, esp
    W32(c.eax, c.ebx);  // 005530AA mov [eax], ebx
    c.edx = R32(0x921E04u);  // 005530AC mov edx, [0x00921E04]
    W32(c.esp + 0x24u, c.esp);  // 005530B2 mov [esp+0x24], esp
    c.eax = 0x199A4u;  // 005530B6 mov eax, 0x199A4
    Push(c, c.eax);  // 005530BB push eax
    c.ecx = 0x7C70A61Eu;  // 005530BC mov ecx, 0x7C70A61E
    Push(c, c.ecx);  // 005530C1 push ecx
    Push(c, c.ecx);  // 005530C2 push ecx
    c.ecx = R32(c.edx + 0x890u);  // 005530C3 mov ecx, [edx+0x890]
    c.eax = c.esp;  // 005530C9 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005530CB mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005530CF mov [eax], ecx
    CallAt(c, 0x0011E650, 0x005530D6);  // 005530D1 call 0x0011E650
    c.ecx = R32(0x921E04u);  // 005530D6 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 005530DC add esp, 0x14
    c.edx = c.esp + 0x1Cu;  // 005530DF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005530E3 push edx
    c.ecx = c.ecx + 0x890u;  // 005530E4 add ecx, 0x890
    CallAt(c, 0x0011A170, 0x005530EF);  // 005530EA call 0x0011A170
    c.esi = c.eax;  // 005530EF mov esi, eax
    c.eax = c.esp + 0x24u;  // 005530F1 lea eax, [esp+0x24]
    Push(c, 0x804478u);  // 005530F5 push 0x804478
    Push(c, c.eax);  // 005530FA push eax
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 005530FB mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D890, 0x00553105);  // 00553100 call 0x0011D890
    c.ecx = c.esp + 0x30u;  // 00553105 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 00553109 push esi
    Push(c, c.ecx);  // 0055310A push ecx
    c.edi = c.eax;  // 0055310B mov edi, eax
    CallAt(c, 0x0011D8B0, 0x00553112);  // 0055310D call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 00553112 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00553118 add esp, 0x10
    Push(c, c.eax);  // 0055311B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0055311C add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00553127);  // 00553122 call 0x004641E0
    c.esi = c.eax;  // 00553127 mov esi, eax
    Push(c, c.edi);  // 00553129 push edi
    c.edx = c.esp + 0x14u;  // 0055312A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0055312E push edx
    c.ecx = c.esi;  // 0055312F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00553136);  // 00553131 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00553136 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00553139 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0055313F jnz 0x0055315E
        c.eax = R32(c.edi);  // 00553141 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 00553143 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00553147 push ecx
        c.edx = c.esp + 0x30u;  // 00553148 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0055314C push edx
        c.ecx = c.esi;  // 0055314D mov ecx, esi
        W32(c.esp + 0x18u, c.eax);  // 0055314F mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, c.ebx);  // 00553153 mov [esp+0x1C], ebx
        CallAt(c, 0x004608A0, 0x0055315C);  // 00553157 call 0x004608A0
        c.eax = R32(c.eax);  // 0055315C mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 0055315E mov esi, [eax+0x0C]
    c.xmm[0] = X86Xmm{};  // 00553161 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 00553164 movss xmm1, dword ptr [0x0083EFCC]
    c.eax = R32(0x921E04u);  // 0055316C mov eax, [0x00921E04]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00553171 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00553177 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0055317D movss [esp+0x48], xmm0
    c.ecx = R32(c.eax + 0x890u);  // 00553183 mov ecx, [eax+0x890]
    Push(c, c.ecx);  // 00553189 push ecx
    c.edx = c.esp + 0x14u;  // 0055318A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0055318E push edx
    CallAt(c, R32(0x922B20u), 0x00553195);  // 0055318F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00553195 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00553197 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055319B mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055319E mov ecx, [0x00921E04]
    W32(c.esp + 0x58u, c.edx);  // 005531A4 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 005531A8 mov eax, [eax+0x08]
    Push(c, c.esi);  // 005531AB push esi
    W32(c.esp + 0x60u, c.eax);  // 005531AC mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x890u);  // 005531B0 mov eax, [ecx+0x890]
    c.edx = c.esp + 0x4Cu;  // 005531B6 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005531BA push edx
    c.ecx = c.esp + 0x5Cu;  // 005531BB lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 005531BF push ecx
    Push(c, 0xCE00786Eu);  // 005531C0 push 0xCE00786E
    Push(c, c.eax);  // 005531C5 push eax
    CallAt(c, R32(0x9224C0u), 0x005531CC);  // 005531C6 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 005531CC add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 005531CF lea ecx, [esp+0x1C]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 005531D3 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x005531DC);  // 005531D7 call 0x0011D640
    Push(c, c.ecx);  // 005531DC push ecx
    c.eax = c.esp;  // 005531DD mov eax, esp
    W32(c.eax, c.ebx);  // 005531DF mov [eax], ebx
    W32(c.esp + 0x2Cu, c.esp);  // 005531E1 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 005531E5 push ecx
    c.eax = c.esp;  // 005531E6 mov eax, esp
    W32(c.eax, c.ebx);  // 005531E8 mov [eax], ebx
    c.edx = R32(0x921E04u);  // 005531EA mov edx, [0x00921E04]
    W32(c.esp + 0x30u, c.esp);  // 005531F0 mov [esp+0x30], esp
    c.eax = 0x199A4u;  // 005531F4 mov eax, 0x199A4
    Push(c, c.eax);  // 005531F9 push eax
    c.ecx = 0xCE00786Eu;  // 005531FA mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 005531FF push ecx
    Push(c, c.ecx);  // 00553200 push ecx
    c.ecx = R32(c.edx + 0x890u);  // 00553201 mov ecx, [edx+0x890]
    c.eax = c.esp;  // 00553207 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00553209 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0055320D mov [eax], ecx
    CallAt(c, 0x0011E650, 0x00553214);  // 0055320F call 0x0011E650
    c.ecx = R32(0x921E04u);  // 00553214 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0055321A add esp, 0x14
    c.edx = c.esp + 0x10u;  // 0055321D lea edx, [esp+0x10]
    Push(c, c.edx);  // 00553221 push edx
    c.ecx = c.ecx + 0x890u;  // 00553222 add ecx, 0x890
    CallAt(c, 0x0011A170, 0x0055322D);  // 00553228 call 0x0011A170
    c.esi = c.eax;  // 0055322D mov esi, eax
    c.eax = c.esp + 0x28u;  // 0055322F lea eax, [esp+0x28]
    Push(c, 0x804468u);  // 00553233 push 0x804468
    Push(c, c.eax);  // 00553238 push eax
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 00553239 mov byte ptr [esp+0x74], 0x02
    CallAt(c, 0x0011D890, 0x00553243);  // 0055323E call 0x0011D890
    c.ecx = c.esp + 0x2Cu;  // 00553243 lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 00553247 push esi
    Push(c, c.ecx);  // 00553248 push ecx
    c.edi = c.eax;  // 00553249 mov edi, eax
    CallAt(c, 0x0011D8B0, 0x00553250);  // 0055324B call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 00553250 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00553256 add esp, 0x10
    Push(c, c.eax);  // 00553259 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0055325A add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00553265);  // 00553260 call 0x004641E0
    c.esi = c.eax;  // 00553265 mov esi, eax
    Push(c, c.edi);  // 00553267 push edi
    c.edx = c.esp + 0x20u;  // 00553268 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0055326C push edx
    c.ecx = c.esi;  // 0055326D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00553274);  // 0055326F call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 00553274 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x1Cu);  // 00553277 mov ecx, [esp+0x1C]
    if (c.ecx == c.eax) {  // 0055327D jnz 0x0055329C
        c.eax = R32(c.edi);  // 0055327F mov eax, [edi]
        c.ecx = c.esp + 0x1Cu;  // 00553281 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00553285 push ecx
        c.edx = c.esp + 0x30u;  // 00553286 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0055328A push edx
        c.ecx = c.esi;  // 0055328B mov ecx, esi
        W32(c.esp + 0x24u, c.eax);  // 0055328D mov [esp+0x24], eax
        W32(c.esp + 0x28u, c.ebx);  // 00553291 mov [esp+0x28], ebx
        CallAt(c, 0x004608A0, 0x0055329A);  // 00553295 call 0x004608A0
        c.ecx = R32(c.eax);  // 0055329A mov ecx, [eax]
    }
    c.esi = R32(c.ecx + 0xCu);  // 0055329C mov esi, [ecx+0x0C]
    c.xmm[0] = X86Xmm{};  // 0055329F xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 005532A2 movss xmm1, dword ptr [0x0083EFCC]
    c.eax = R32(0x921E04u);  // 005532AA mov eax, [0x00921E04]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005532AF movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 005532B5 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005532BB movss [esp+0x54], xmm0
    c.ecx = R32(c.eax + 0x890u);  // 005532C1 mov ecx, [eax+0x890]
    Push(c, c.ecx);  // 005532C7 push ecx
    c.edx = c.esp + 0x5Cu;  // 005532C8 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 005532CC push edx
    CallAt(c, R32(0x922B20u), 0x005532D3);  // 005532CD call [0x00922B20]
    c.ecx = R32(c.eax);  // 005532D3 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 005532D5 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 005532D9 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 005532DC mov ecx, [0x00921E04]
    W32(c.esp + 0x4Cu, c.edx);  // 005532E2 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 005532E6 mov eax, [eax+0x08]
    Push(c, c.esi);  // 005532E9 push esi
    W32(c.esp + 0x54u, c.eax);  // 005532EA mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x890u);  // 005532EE mov eax, [ecx+0x890]
    c.edx = c.esp + 0x58u;  // 005532F4 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005532F8 push edx
    c.ecx = c.esp + 0x50u;  // 005532F9 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005532FD push ecx
    Push(c, 0xCE00786Eu);  // 005532FE push 0xCE00786E
    Push(c, c.eax);  // 00553303 push eax
    CallAt(c, R32(0x9224C0u), 0x0055330A);  // 00553304 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 0055330A add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0055330D lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00553311 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x0055331A);  // 00553315 call 0x0011D640
    Push(c, c.ecx);  // 0055331A push ecx
    c.eax = c.esp;  // 0055331B mov eax, esp
    W32(c.eax, c.ebx);  // 0055331D mov [eax], ebx
    W32(c.esp + 0x20u, c.esp);  // 0055331F mov [esp+0x20], esp
    Push(c, c.ecx);  // 00553323 push ecx
    c.eax = c.esp;  // 00553324 mov eax, esp
    W32(c.eax, c.ebx);  // 00553326 mov [eax], ebx
    c.edx = R32(0x921E04u);  // 00553328 mov edx, [0x00921E04]
    W32(c.esp + 0x24u, c.esp);  // 0055332E mov [esp+0x24], esp
    c.eax = 0x199A4u;  // 00553332 mov eax, 0x199A4
    Push(c, c.eax);  // 00553337 push eax
    c.ecx = 0xCE00786Eu;  // 00553338 mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 0055333D push ecx
    Push(c, c.ecx);  // 0055333E push ecx
    c.ecx = R32(c.edx + 0x890u);  // 0055333F mov ecx, [edx+0x890]
    c.eax = c.esp;  // 00553345 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00553347 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0055334B mov [eax], ecx
    CallAt(c, 0x0011E650, 0x00553352);  // 0055334D call 0x0011E650
    Push(c, c.ebp);  // 00553352 push ebp
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 00553353 mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00553363);  // 0055335E call 0x002F5E10
    c.ecx = R32(c.esp + 0x7Cu);  // 00553363 mov ecx, [esp+0x7C]
    c.esp = c.esp + 0x18u;  // 00553367 add esp, 0x18
    c.edi = Pop(c);  // 0055336A pop edi
    c.esi = Pop(c);  // 0055336B pop esi
    c.ebp = Pop(c);  // 0055336C pop ebp
    W32(c.fs_base, c.ecx);  // 0055336D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00553374 pop ebx
    c.esp = c.esp + 0x60u;  // 00553375 add esp, 0x60
    return Ret(c);  // 00553378 ret
}

// BroLvl_kasserine_Event7CallOverSitDown_WaitFramesLoop_553870 (00553870): the texts ev07_stop_call_over, call_over, sit_down, ev07_stop_sit_loop, sit; calls Scr_WaitTillArgs, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_FromText, Scr_HashName, Scr_StartThread_ent_arrent_hash_vec_vec_b_str_KASSRINE, ScriptString_Release, Scr_WaitFrames, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_Free; the script interface's 0x92261C, 0x922620, 0x922928, 0x92216C, 0x9221A4, 0x9224C0; a loop; an SEH frame
void BroLvl_kasserine_Event7CallOverSitDown_WaitFramesLoop_553870(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00553870 push 0xFFFFFFFF
    Push(c, 0x34B24Du);  // 00553872 push 0x34B24D
    c.eax = R32(c.fs_base);  // 00553877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0055387D push eax
    W32(c.fs_base, c.esp);  // 0055387E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00553885 sub esp, 0x40
    Push(c, c.ebx);  // 00553888 push ebx
    Push(c, c.ebp);  // 00553889 push ebp
    Push(c, c.esi);  // 0055388A push esi
    c.esi = R32(c.esp + 0x5Cu);  // 0055388B mov esi, [esp+0x5C]
    Push(c, c.edi);  // 0055388F push edi
    Push(c, c.ecx);  // 00553890 push ecx
    c.eax = c.esp;  // 00553891 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00553893 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00553897 push ecx
    c.ebx = 0u;  // 00553898 xor ebx, ebx
    W32(c.eax, c.ebx);  // 0055389A mov [eax], ebx
    c.eax = c.esp;  // 0055389C mov eax, esp
    W32(c.eax, c.ebx);  // 0055389E mov [eax], ebx
    W32(c.esp + 0x18u, c.esp);  // 005538A0 mov [esp+0x18], esp
    c.eax = 0x199A4u;  // 005538A4 mov eax, 0x199A4
    Push(c, c.eax);  // 005538A9 push eax
    c.ecx = 0xCE00786Eu;  // 005538AA mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 005538AF push ecx
    Push(c, c.ecx);  // 005538B0 push ecx
    c.eax = c.esp;  // 005538B1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005538B3 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 005538B7 mov [eax], esi
    CallAt(c, 0x0011E650, 0x005538BE);  // 005538B9 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 005538BE add esp, 0x14
    W32(c.esp + 0x2Cu, c.ebx);  // 005538C1 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 005538C5 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 005538C9 mov [esp+0x34], ebx
    Push(c, 0x4u);  // 005538CD push 0x04
    Push(c, 0x1u);  // 005538CF push 0x01
    c.ecx = c.esp + 0x34u;  // 005538D1 lea ecx, [esp+0x34]
    W32(c.esp + 0x60u, c.ebx);  // 005538D5 mov [esp+0x60], ebx
    CallAt(c, 0x00015A90, 0x005538DE);  // 005538D9 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 005538DE mov eax, [esp+0x2C]
    Push(c, c.esi);  // 005538E2 push esi
    W32(c.eax, c.esi);  // 005538E3 mov [eax], esi
    CallAt(c, 0x0011DB20, 0x005538EA);  // 005538E5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005538EA add esp, 0x04
    if (c.eax == c.ebx) {  // 005538EF jnz 0x005538F6
        c.eax = 0x922E94u;  // 005538F1 mov eax, 0x922E94
    }
    Push(c, 0x31A2EBC9u);  // 005538F6 push 0x31A2EBC9
    c.ecx = c.eax;  // 005538FB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00553902);  // 005538FD call 0x00458DA0
    c.ecx = R32(0x921E04u);  // 00553902 mov ecx, [0x00921E04]
    LoadSS(c, 0, R32(0x922EB8u));  // 00553908 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.ecx + 0x898u);  // 00553910 mov ecx, [ecx+0x898]
    Push(c, c.eax);  // 00553916 push eax
    c.edx = c.esp + 0x24u;  // 00553917 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0055391B push edx
    Push(c, c.ecx);  // 0055391C push ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0055391D movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00553923 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00553929 movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x00553935);  // 0055392F call [0x0092261C]
    c.eax = R32(c.esp + 0x2Cu);  // 00553935 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 00553939 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0055393D mov edx, [esp+0x34]
    Push(c, c.esi);  // 00553941 push esi
    W32(c.esp + 0x54u, c.eax);  // 00553942 mov [esp+0x54], eax
    W32(c.esp + 0x58u, c.ecx);  // 00553946 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0055394A mov [esp+0x5C], edx
    CallAt(c, 0x0011DB20, 0x00553953);  // 0055394E call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 00553953 add esp, 0x10
    if (c.eax == c.ebx) {  // 00553958 jnz 0x0055395F
        c.eax = 0x922E94u;  // 0055395A mov eax, 0x922E94
    }
    Push(c, 0x31A2EBC9u);  // 0055395F push 0x31A2EBC9
    c.ecx = c.eax;  // 00553964 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0055396B);  // 00553966 call 0x00458DA0
    c.ecx = R32(0x921E04u);  // 0055396B mov ecx, [0x00921E04]
    LoadSS(c, 0, R32(0x922EB8u));  // 00553971 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.ecx + 0x898u);  // 00553979 mov ecx, [ecx+0x898]
    Push(c, c.eax);  // 0055397F push eax
    c.edx = c.esp + 0x24u;  // 00553980 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00553984 push edx
    Push(c, c.ecx);  // 00553985 push ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00553986 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0055398C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00553992 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x0055399E);  // 00553998 call [0x00922620]
    c.edi = R32(c.esp + 0x70u);  // 0055399E mov edi, [esp+0x70]
    c.eax = R32(c.esp + 0x2Cu);  // 005539A2 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 005539A6 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 005539AA mov edx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 005539AE add esp, 0x0C
    ua = c.edi; ub = 0x4u;
    W32(c.esp + 0x38u, c.eax);  // 005539B4 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ecx);  // 005539B8 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 005539BC mov [esp+0x40], edx
    if (ua != ub) {  // 005539C0 jz 0x005539CB
        if (c.edi != 0x5u) goto loc_00553B74;  // 005539C5 jnz 0x00553B74
    }
    Push(c, 0x8044BCu);  // 005539CB push 0x8044BC
    c.ecx = c.esp + 0x14u;  // 005539D0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005539D9);  // 005539D4 call 0x0011EB50
    Push(c, c.eax);  // 005539D9 push eax
    c.eax = c.esp + 0x68u;  // 005539DA lea eax, [esp+0x68]
    Push(c, c.eax);  // 005539DE push eax
    c.ecx = c.esp + 0x40u;  // 005539DF lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005539E3 push ecx
    c.edx = c.esp + 0x50u;  // 005539E4 lea edx, [esp+0x50]
    Push(c, c.edx);  // 005539E8 push edx
    c.eax = c.esp + 0x28u;  // 005539E9 lea eax, [esp+0x28]
    Push(c, 0x8044B0u);  // 005539ED push 0x8044B0
    Push(c, c.eax);  // 005539F2 push eax
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 005539F3 mov byte ptr [esp+0x70], 0x01
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 005539F8 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D890, 0x00553A01);  // 005539FC call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00553A01 add esp, 0x08
    Push(c, c.eax);  // 00553A04 push eax
    c.ecx = c.esp + 0x40u;  // 00553A05 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00553A09 push ecx
    Push(c, c.ecx);  // 00553A0A push ecx
    c.eax = c.esp;  // 00553A0B mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00553A0D mov [esp+0x38], esp
    Push(c, 0x53B920u);  // 00553A11 push 0x53B920
    Push(c, c.ebx);  // 00553A16 push ebx
    Push(c, c.ebx);  // 00553A17 push ebx
    Push(c, c.ebx);  // 00553A18 push ebx
    Push(c, c.ebx);  // 00553A19 push ebx
    W32(c.eax, c.esi);  // 00553A1A mov [eax], esi
    CallAt(c, 0x00565D30, 0x00553A21);  // 00553A1C call 0x00565D30
    c.esp = c.esp + 0x30u;  // 00553A21 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00553A24 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00553A28 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00553A31);  // 00553A2C call 0x0011D640
    if (c.edi != 0x4u) goto loc_00553A68;  // 00553A34 jnz 0x00553A68
    Push(c, 0xCu);  // 00553A36 push 0x0C
    CallAt(c, R32(0x922928u), 0x00553A3E);  // 00553A38 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00553A3E add esp, 0x04
    if (c.eax != c.ebx) {  // 00553A43 jz 0x00553A57
        W32(c.eax, 0x7F5BA0u);  // 00553A45 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531310u);  // 00553A4B mov dword ptr [eax+0x04], 0x531310
        W32(c.eax + 0x8u, c.esi);  // 00553A52 mov [eax+0x08], esi
        goto loc_00553A59;  // 00553A55 jmp 0x00553A59
    }
    c.eax = 0u;  // 00553A57 xor eax, eax
loc_00553A59:
    Push(c, c.ebx);  // 00553A59 push ebx
    Push(c, c.eax);  // 00553A5A push eax
    Push(c, c.esi);  // 00553A5B push esi
    Push(c, c.ebx);  // 00553A5C push ebx
    Push(c, c.ebx);  // 00553A5D push ebx
    Push(c, c.ebx);  // 00553A5E push ebx
    CallAt(c, R32(0x92216Cu), 0x00553A65);  // 00553A5F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00553A65 add esp, 0x18
loc_00553A68:
    c.edx = R32(0x921E04u);  // 00553A68 mov edx, [0x00921E04]
    if (uint32_t(R8(c.edx + 0x864u)) != (c.ebx & 0xFF)) goto loc_00553A8E;  // 00553A74 jnz 0x00553A8E
loc_00553A76:
    Push(c, c.ebx);  // 00553A76 push ebx
    CallAt(c, 0x0011E540, 0x00553A7C);  // 00553A77 call 0x0011E540
    c.eax = R32(0x921E04u);  // 00553A7C mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x864u)));  // 00553A81 mov cl, byte ptr [eax+0x864]
    c.esp = c.esp + 0x4u;  // 00553A87 add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00553A76;  // 00553A8C jz 0x00553A76
loc_00553A8E:
    Push(c, 0x317C7BE1u);  // 00553A8E push 0x317C7BE1
    Push(c, c.esi);  // 00553A93 push esi
    CallAt(c, R32(0x9221A4u), 0x00553A9A);  // 00553A94 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00553A9A add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 00553A9D lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00553AA1 push ecx
    c.ecx = c.esp + 0x64u;  // 00553AA2 lea ecx, [esp+0x64]
    CallAt(c, 0x0011A170, 0x00553AAB);  // 00553AA6 call 0x0011A170
    c.edi = c.eax;  // 00553AAB mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 00553AAD lea edx, [esp+0x1C]
    Push(c, 0x8044A4u);  // 00553AB1 push 0x8044A4
    Push(c, c.edx);  // 00553AB6 push edx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 00553AB7 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D890, 0x00553AC1);  // 00553ABC call 0x0011D890
    c.ebp = c.eax;  // 00553AC1 mov ebp, eax
    c.eax = c.esp + 0x20u;  // 00553AC3 lea eax, [esp+0x20]
    Push(c, c.edi);  // 00553AC7 push edi
    Push(c, c.eax);  // 00553AC8 push eax
    CallAt(c, 0x0011D8B0, 0x00553ACE);  // 00553AC9 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 00553ACE mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00553AD4 add esp, 0x10
    Push(c, c.eax);  // 00553AD7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00553AD8 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00553AE3);  // 00553ADE call 0x004641E0
    Push(c, c.ebp);  // 00553AE3 push ebp
    c.ecx = c.esp + 0x64u;  // 00553AE4 lea ecx, [esp+0x64]
    c.edi = c.eax;  // 00553AE8 mov edi, eax
    Push(c, c.ecx);  // 00553AEA push ecx
    c.ecx = c.edi;  // 00553AEB mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00553AF2);  // 00553AED call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00553AF2 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x60u);  // 00553AF5 mov eax, [esp+0x60]
    if (c.eax == c.ecx) {  // 00553AFB jnz 0x00553B1B
        c.edx = R32(c.ebp);  // 00553AFD mov edx, [ebp]
        c.eax = c.esp + 0x10u;  // 00553B00 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00553B04 push eax
        c.ecx = c.esp + 0x24u;  // 00553B05 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00553B09 push ecx
        c.ecx = c.edi;  // 00553B0A mov ecx, edi
        W32(c.esp + 0x18u, c.edx);  // 00553B0C mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.ebx);  // 00553B10 mov [esp+0x1C], ebx
        CallAt(c, 0x004608A0, 0x00553B19);  // 00553B14 call 0x004608A0
        c.eax = R32(c.eax);  // 00553B19 mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 00553B1B mov eax, [eax+0x0C]
    Push(c, c.eax);  // 00553B1E push eax
    c.edx = c.esp + 0x3Cu;  // 00553B1F lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00553B23 push edx
    c.eax = c.esp + 0x4Cu;  // 00553B24 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00553B28 push eax
    Push(c, 0xCE00786Eu);  // 00553B29 push 0xCE00786E
    Push(c, c.esi);  // 00553B2E push esi
    CallAt(c, R32(0x9224C0u), 0x00553B35);  // 00553B2F call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 00553B35 add esp, 0x14
    c.ecx = c.esp + 0x64u;  // 00553B38 lea ecx, [esp+0x64]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00553B3C mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00553B45);  // 00553B40 call 0x0011D640
    Push(c, c.ecx);  // 00553B45 push ecx
    c.eax = c.esp;  // 00553B46 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00553B48 mov [esp+0x64], esp
    Push(c, c.ecx);  // 00553B4C push ecx
    W32(c.eax, c.ebx);  // 00553B4D mov [eax], ebx
    c.eax = c.esp;  // 00553B4F mov eax, esp
    W32(c.eax, c.ebx);  // 00553B51 mov [eax], ebx
    W32(c.esp + 0x68u, c.esp);  // 00553B53 mov [esp+0x68], esp
    c.eax = 0x199A4u;  // 00553B57 mov eax, 0x199A4
    Push(c, c.eax);  // 00553B5C push eax
    c.ecx = 0xCE00786Eu;  // 00553B5D mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 00553B62 push ecx
    Push(c, c.ecx);  // 00553B63 push ecx
    c.eax = c.esp;  // 00553B64 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 00553B66 mov [esp+0x74], esp
    W32(c.eax, c.esi);  // 00553B6A mov [eax], esi
    CallAt(c, 0x0011E650, 0x00553B71);  // 00553B6C call 0x0011E650
    c.esp = c.esp + 0x14u;  // 00553B71 add esp, 0x14
loc_00553B74:
    c.eax = R32(0x921E04u);  // 00553B74 mov eax, [0x00921E04]
    W32(c.eax + 0x8A0u, R32(c.eax + 0x8A0u) + 1u);  // 00553B79 inc [eax+0x8A0]
    Push(c, 0x803E88u);  // 00553B7F push 0x803E88
    c.ecx = c.esp + 0x68u;  // 00553B84 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x00553B8D);  // 00553B88 call 0x0011EB50
    Push(c, c.eax);  // 00553B8D push eax
    c.ecx = c.esp + 0x64u;  // 00553B8E lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00553B92 push ecx
    c.edx = c.esp + 0x40u;  // 00553B93 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00553B97 push edx
    c.eax = c.esp + 0x50u;  // 00553B98 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00553B9C push eax
    c.ecx = c.esp + 0x2Cu;  // 00553B9D lea ecx, [esp+0x2C]
    Push(c, 0x803E84u);  // 00553BA1 push 0x803E84
    Push(c, c.ecx);  // 00553BA6 push ecx
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 00553BA7 mov byte ptr [esp+0x70], 0x03
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00553BAC mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D890, 0x00553BB5);  // 00553BB0 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00553BB5 add esp, 0x08
    Push(c, c.eax);  // 00553BB8 push eax
    c.edx = c.esp + 0x40u;  // 00553BB9 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00553BBD push edx
    Push(c, c.ecx);  // 00553BBE push ecx
    c.eax = c.esp;  // 00553BBF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00553BC1 mov [esp+0x34], esp
    Push(c, 0x53B920u);  // 00553BC5 push 0x53B920
    Push(c, c.ebx);  // 00553BCA push ebx
    Push(c, c.ebx);  // 00553BCB push ebx
    Push(c, c.ebx);  // 00553BCC push ebx
    Push(c, c.ebx);  // 00553BCD push ebx
    W32(c.eax, c.esi);  // 00553BCE mov [eax], esi
    CallAt(c, 0x00565D30, 0x00553BD5);  // 00553BD0 call 0x00565D30
    c.esp = c.esp + 0x30u;  // 00553BD5 add esp, 0x30
    c.ecx = c.esp + 0x64u;  // 00553BD8 lea ecx, [esp+0x64]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00553BDC mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00553BE5);  // 00553BE0 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 00553BE5 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 00553BE9 push eax
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00553BEA mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00553BF7);  // 00553BF2 call 0x002F5E10
    c.ecx = R32(c.esp + 0x54u);  // 00553BF7 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x4u;  // 00553BFB add esp, 0x04
    c.edi = Pop(c);  // 00553BFE pop edi
    c.esi = Pop(c);  // 00553BFF pop esi
    c.ebp = Pop(c);  // 00553C00 pop ebp
    W32(c.fs_base, c.ecx);  // 00553C01 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00553C08 pop ebx
    c.esp = c.esp + 0x4Cu;  // 00553C09 add esp, 0x4C
    return Ret(c);  // 00553C0C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00537EC0) { decomp::BroLvl_kasserine_Ev02BloomfieldCover_WaitTill_537EC0(ctx); }
DECOMP_FUNC(00538620) { decomp::BroLvl_kasserine_HanomagDeath_WaitTillLoop_538620(ctx); }
DECOMP_FUNC(00538A00) { decomp::BroLvl_kasserine_Ev06TanksShootMgBuddies_Wait_538A00(ctx); }
DECOMP_FUNC(0053BEE0) { decomp::BroLvl_kasserine_HanomagMg42_Wait_53BEE0(ctx); }
DECOMP_FUNC(00541D40) { decomp::BroLvl_kasserine_ev05_ev05_respawn_buddies_WaitNotify_541D40(ctx); }
DECOMP_FUNC(00542F2D) { decomp::BroLvl_kasserine_Ev05FirstLedgeRoofy_WaitNotifyLoop_542F2D(ctx); }
DECOMP_FUNC(00547EF0) { decomp::BroLvl_kasserine_TankMg34Turret_Wait_547EF0(ctx); }
DECOMP_FUNC(0054B660) { decomp::BroLvl_kasserine_Event6DestroySecondExit_WaitOnObject_54B660(ctx); }
DECOMP_FUNC(0054FAF0) { decomp::BroLvl_kasserine_Event3LastHouse_WaitTillLoop_54FAF0(ctx); }
DECOMP_FUNC(00552020) { decomp::BroLvl_kasserine_BazookerFire_WaitLoop_552020(ctx); }
DECOMP_FUNC(005520B6) { decomp::BroLvl_kasserine_BazookerFire_WaitLoop_5520B6(ctx); }
DECOMP_FUNC(00553030) { decomp::BroLvl_kasserine_Event3HawkinsGetShot_RunOn_553030(ctx); }
DECOMP_FUNC(00553870) { decomp::BroLvl_kasserine_Event7CallOverSitDown_WaitFramesLoop_553870(ctx); }
