// script / PIANLUPO mission section, agent 1 round 84: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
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

// BroLvl_piano_lupo_WaitTillLoop_617CE0 (00617CE0): the texts active, done, checkpoint, chk2, ev3_waypoint, ev3_waypoint_skipto, chk5, ev5a_waypoint, ev5a_waypoint_skipto_b, ev5b_waypoint, ev6_waypoint, skipto, event8, ev8_waypoint, ev8_waypoint_skipto; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, ScrValue_GetString22D8, ScriptString_Equals; the script interface's 0x9222B4, 0x9222D0, 0x9222BC, 0x9221C4, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_piano_lupo_WaitTillLoop_617CE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00617CE0 push 0xFFFFFFFF
    Push(c, 0x354720u);  // 00617CE2 push 0x354720
    c.eax = R32(c.fs_base);  // 00617CE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00617CED push eax
    W32(c.fs_base, c.esp);  // 00617CEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00617CF5 sub esp, 0x20
    Push(c, c.ebx);  // 00617CF8 push ebx
    Push(c, c.ebp);  // 00617CF9 push ebp
    Push(c, c.esi);  // 00617CFA push esi
    Push(c, c.edi);  // 00617CFB push edi
    Push(c, 0x83AECCu);  // 00617CFC push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00617D01 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00617D0A);  // 00617D05 call 0x0011EB50
    LoadSS(c, 0, R32(0x80F8ACu));  // 00617D0A movss xmm0, dword ptr [0x0080F8AC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00617D12 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00617D18 mov eax, [esp+0x18]
    LoadSS(c, 0, R32(0x80F8A8u));  // 00617D1C movss xmm0, dword ptr [0x0080F8A8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00617D24 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00617D2A mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F8A4u));  // 00617D2E movss xmm0, dword ptr [0x0080F8A4]
    W32(c.esp + 0x24u, c.eax);  // 00617D36 mov [esp+0x24], eax
    c.eax = c.esp + 0x24u;  // 00617D3A lea eax, [esp+0x24]
    Push(c, c.eax);  // 00617D3E push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 00617D3F mov [esp+0x2C], ecx
    Push(c, 0xFD719611u);  // 00617D43 push 0xFD719611
    c.ecx = c.esp + 0x18u;  // 00617D48 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00617D4C movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00617D52 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00617D56 push ecx
    c.edi = 0u;  // 00617D57 xor edi, edi
    Push(c, 0x2u);  // 00617D59 push 0x02
    W32(c.esp + 0x48u, c.edi);  // 00617D5B mov [esp+0x48], edi
    W32(c.esp + 0x3Cu, c.edx);  // 00617D5F mov [esp+0x3C], edx
    CallAt(c, R32(0x9222B4u), 0x00617D69);  // 00617D63 call [0x009222B4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00617D69 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00617D6C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00617D6F lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00617D73 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00617D7C);  // 00617D77 call 0x0011D640
    Push(c, 0x2u);  // 00617D7C push 0x02
    CallAt(c, R32(0x9222D0u), 0x00617D84);  // 00617D7E call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00617D84 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00617D89 add esp, 0x04
    if (c.eax != c.edi) {  // 00617D8E jz 0x00617D95
        c.ecx = c.eax + 0x4u;  // 00617D90 lea ecx, [eax+0x04]
        goto loc_00617D97;  // 00617D93 jmp 0x00617D97
    }
    c.ecx = 0u;  // 00617D95 xor ecx, ecx
loc_00617D97:
    c.edx = R32(c.ecx);  // 00617D97 mov edx, [ecx]
    c.eax = 0xD52CC6B7u;  // 00617D99 mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 00617D9E push eax
    Push(c, c.ecx);  // 00617D9F push ecx
    c.eax = c.esp;  // 00617DA0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00617DA2 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00617DA6 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00617DAD);  // 00617DA8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00617DAD add esp, 0x08
    Push(c, 0x83AE34u);  // 00617DB0 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00617DB5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00617DBE);  // 00617DB9 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00617DBE lea eax, [esp+0x10]
    Push(c, c.eax);  // 00617DC2 push eax
    Push(c, 0x2u);  // 00617DC3 push 0x02
    W32(c.esp + 0x40u, 0x1u);  // 00617DC5 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9222BCu), 0x00617DD3);  // 00617DCD call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00617DD3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00617DD6 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00617DDA mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00617DE3);  // 00617DDE call 0x0011D640
    Push(c, 0x83AECCu);  // 00617DE3 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00617DE8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00617DF1);  // 00617DEC call 0x0011EB50
    LoadSS(c, 0, R32(0x80F8A0u));  // 00617DF1 movss xmm0, dword ptr [0x0080F8A0]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00617DF9 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00617DFF mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(0x80F89Cu));  // 00617E03 movss xmm0, dword ptr [0x0080F89C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00617E0B movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 00617E11 mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(0x80C608u));  // 00617E15 movss xmm0, dword ptr [0x0080C608]
    W32(c.esp + 0x24u, c.ecx);  // 00617E1D mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 00617E21 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00617E25 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00617E26 mov [esp+0x2C], edx
    Push(c, 0xFD719612u);  // 00617E2A push 0xFD719612
    c.edx = c.esp + 0x18u;  // 00617E2F lea edx, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00617E33 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00617E39 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00617E3D push edx
    Push(c, 0x2u);  // 00617E3E push 0x02
    W32(c.esp + 0x48u, 0x2u);  // 00617E40 mov dword ptr [esp+0x48], 0x02
    W32(c.esp + 0x3Cu, c.eax);  // 00617E48 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222B4u), 0x00617E52);  // 00617E4C call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00617E52 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00617E55 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00617E59 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00617E62);  // 00617E5D call 0x0011D640
    Push(c, 0x2u);  // 00617E62 push 0x02
    CallAt(c, R32(0x9222D0u), 0x00617E6A);  // 00617E64 call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00617E6A mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00617E6F add esp, 0x04
    if (c.eax != c.edi) {  // 00617E74 jz 0x00617E7B
        c.ecx = c.eax + 0x4u;  // 00617E76 lea ecx, [eax+0x04]
        goto loc_00617E7D;  // 00617E79 jmp 0x00617E7D
    }
    c.ecx = 0u;  // 00617E7B xor ecx, ecx
loc_00617E7D:
    c.eax = 0xD52CC6B7u;  // 00617E7D mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 00617E82 push eax
    Push(c, c.ecx);  // 00617E83 push ecx
    c.ecx = R32(c.ecx);  // 00617E84 mov ecx, [ecx]
    c.eax = c.esp;  // 00617E86 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00617E88 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00617E8C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00617E93);  // 00617E8E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00617E93 add esp, 0x08
    Push(c, 0x83AE34u);  // 00617E96 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00617E9B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00617EA4);  // 00617E9F call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00617EA4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00617EA8 push edx
    Push(c, 0x2u);  // 00617EA9 push 0x02
    W32(c.esp + 0x40u, 0x3u);  // 00617EAB mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9222BCu), 0x00617EB9);  // 00617EB3 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00617EB9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00617EBC lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00617EC0 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00617EC9);  // 00617EC4 call 0x0011D640
    Push(c, 0x83AECCu);  // 00617EC9 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00617ECE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00617ED7);  // 00617ED2 call 0x0011EB50
    LoadSS(c, 0, R32(0x80F898u));  // 00617ED7 movss xmm0, dword ptr [0x0080F898]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00617EDF movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00617EE5 mov eax, [esp+0x18]
    LoadSS(c, 0, R32(0x80F894u));  // 00617EE9 movss xmm0, dword ptr [0x0080F894]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00617EF1 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00617EF7 mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F890u));  // 00617EFB movss xmm0, dword ptr [0x0080F890]
    W32(c.esp + 0x24u, c.eax);  // 00617F03 mov [esp+0x24], eax
    c.eax = c.esp + 0x24u;  // 00617F07 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00617F0B push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 00617F0C mov [esp+0x2C], ecx
    Push(c, 0xFD719616u);  // 00617F10 push 0xFD719616
    c.ecx = c.esp + 0x18u;  // 00617F15 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00617F19 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00617F1F mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00617F23 push ecx
    Push(c, 0x2u);  // 00617F24 push 0x02
    W32(c.esp + 0x48u, 0x4u);  // 00617F26 mov dword ptr [esp+0x48], 0x04
    W32(c.esp + 0x3Cu, c.edx);  // 00617F2E mov [esp+0x3C], edx
    CallAt(c, R32(0x9222B4u), 0x00617F38);  // 00617F32 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00617F38 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00617F3B lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00617F3F mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00617F48);  // 00617F43 call 0x0011D640
    Push(c, 0x2u);  // 00617F48 push 0x02
    CallAt(c, R32(0x9222D0u), 0x00617F50);  // 00617F4A call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00617F50 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00617F55 add esp, 0x04
    if (c.eax != c.edi) {  // 00617F5A jz 0x00617F61
        c.ecx = c.eax + 0x4u;  // 00617F5C lea ecx, [eax+0x04]
        goto loc_00617F63;  // 00617F5F jmp 0x00617F63
    }
    c.ecx = 0u;  // 00617F61 xor ecx, ecx
loc_00617F63:
    c.edx = R32(c.ecx);  // 00617F63 mov edx, [ecx]
    c.eax = 0xD52CC6B7u;  // 00617F65 mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 00617F6A push eax
    Push(c, c.ecx);  // 00617F6B push ecx
    c.eax = c.esp;  // 00617F6C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00617F6E mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00617F72 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00617F79);  // 00617F74 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00617F79 add esp, 0x08
    Push(c, 0x83AE34u);  // 00617F7C push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00617F81 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00617F8A);  // 00617F85 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00617F8A lea eax, [esp+0x10]
    Push(c, c.eax);  // 00617F8E push eax
    Push(c, 0x2u);  // 00617F8F push 0x02
    W32(c.esp + 0x40u, 0x5u);  // 00617F91 mov dword ptr [esp+0x40], 0x05
    CallAt(c, R32(0x9222BCu), 0x00617F9F);  // 00617F99 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00617F9F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00617FA2 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00617FA6 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00617FAF);  // 00617FAA call 0x0011D640
    Push(c, 0x83AECCu);  // 00617FAF push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00617FB4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00617FBD);  // 00617FB8 call 0x0011EB50
    LoadSS(c, 0, R32(0x80F88Cu));  // 00617FBD movss xmm0, dword ptr [0x0080F88C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00617FC5 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00617FCB mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(0x80F888u));  // 00617FCF movss xmm0, dword ptr [0x0080F888]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00617FD7 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 00617FDD mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F884u));  // 00617FE1 movss xmm0, dword ptr [0x0080F884]
    W32(c.esp + 0x24u, c.ecx);  // 00617FE9 mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 00617FED lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00617FF1 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00617FF2 mov [esp+0x2C], edx
    Push(c, 0xAE32C20Fu);  // 00617FF6 push 0xAE32C20F
    c.edx = c.esp + 0x18u;  // 00617FFB lea edx, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00617FFF movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00618005 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00618009 push edx
    Push(c, 0x2u);  // 0061800A push 0x02
    W32(c.esp + 0x48u, 0x6u);  // 0061800C mov dword ptr [esp+0x48], 0x06
    W32(c.esp + 0x3Cu, c.eax);  // 00618014 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222B4u), 0x0061801E);  // 00618018 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 0061801E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00618021 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618025 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0061802E);  // 00618029 call 0x0011D640
    Push(c, 0x2u);  // 0061802E push 0x02
    CallAt(c, R32(0x9222D0u), 0x00618036);  // 00618030 call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00618036 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0061803B add esp, 0x04
    if (c.eax != c.edi) {  // 00618040 jz 0x00618047
        c.ecx = c.eax + 0x4u;  // 00618042 lea ecx, [eax+0x04]
        goto loc_00618049;  // 00618045 jmp 0x00618049
    }
    c.ecx = 0u;  // 00618047 xor ecx, ecx
loc_00618049:
    c.eax = 0xD52CC6B7u;  // 00618049 mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 0061804E push eax
    Push(c, c.ecx);  // 0061804F push ecx
    c.ecx = R32(c.ecx);  // 00618050 mov ecx, [ecx]
    c.eax = c.esp;  // 00618052 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618054 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00618058 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061805F);  // 0061805A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061805F add esp, 0x08
    Push(c, 0x83AE34u);  // 00618062 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00618067 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00618070);  // 0061806B call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00618070 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00618074 push edx
    Push(c, 0x2u);  // 00618075 push 0x02
    W32(c.esp + 0x40u, 0x7u);  // 00618077 mov dword ptr [esp+0x40], 0x07
    CallAt(c, R32(0x9222BCu), 0x00618085);  // 0061807F call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00618085 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00618088 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 0061808C mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618095);  // 00618090 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 00618095 lea eax, [esp+0x10]
    Push(c, 0x8353B8u);  // 00618099 push 0x8353B8
    Push(c, c.eax);  // 0061809E push eax
    CallAt(c, 0x0011A6B0, 0x006180A4);  // 0061809F call 0x0011A6B0
    Push(c, 0x800C98u);  // 006180A4 push 0x800C98
    Push(c, c.eax);  // 006180A9 push eax
    W32(c.esp + 0x48u, 0x8u);  // 006180AA mov dword ptr [esp+0x48], 0x08
    CallAt(c, 0x0011D7C0, 0x006180B7);  // 006180B2 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006180B7 add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006180BA mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 006180BC neg bl
    SetLow8(c.ebx, (c.ebx & 0xFFu) != 0 ? 0xFFu : 0u);  // 006180BE sbb bl, bl (the carry of the neg: the value was not 0)
    c.ecx = c.esp + 0x10u;  // 006180C0 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 006180C4 inc bl
    W32(c.esp + 0x38u, c.esi);  // 006180C6 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006180CF);  // 006180CA call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0x10u;  // 006180D1 lea ecx, [esp+0x10]
    if (ua == 0) goto loc_0061813B;  // 006180D5 jz 0x0061813B
    Push(c, 0x80F874u);  // 006180D7 push 0x80F874
    CallAt(c, 0x0011EB50, 0x006180E1);  // 006180DC call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006180E1 mov eax, [0x00921F04]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x38u, 0x9u);  // 006180E8 mov dword ptr [esp+0x38], 0x09
    if (ua != ub) {  // 006180F0 jz 0x006180F5
        c.edi = c.eax + 0x4u;  // 006180F2 lea edi, [eax+0x04]
    }
    Push(c, 0x0u);  // 006180F5 push 0x00
    Push(c, 0x0u);  // 006180F7 push 0x00
    Push(c, 0x0u);  // 006180F9 push 0x00
    Push(c, 0xD786B4Cu);  // 006180FB push 0xD786B4C
    c.ecx = c.esp + 0x20u;  // 00618100 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00618104 push ecx
loc_00618105:
    CallAt(c, R32(0x9221C4u), 0x0061810B);  // 00618105 call [0x009221C4]
    c.edi = R32(c.edi);  // 0061810B mov edi, [edi]
    Push(c, 0x14u);  // 0061810D push 0x14
    c.ebx = c.eax;  // 0061810F mov ebx, eax
    CallAt(c, R32(0x922928u), 0x00618117);  // 00618111 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00618117 add esp, 0x18
    ua = c.eax;
    c.ebp = 0x611800u;  // 0061811C mov ebp, 0x611800
    if (ua == 0) goto loc_0061816B;  // 00618121 jz 0x0061816B
    W32(c.eax, 0x7F4AF4u);  // 00618123 mov dword ptr [eax], 0x7F4AF4
    W32(c.eax + 0x4u, c.ebp);  // 00618129 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.edi);  // 0061812C mov [eax+0x08], edi
    W32(c.eax + 0xCu, c.ebx);  // 0061812F mov [eax+0x0C], ebx
    W32(c.eax + 0x10u, 0x1u);  // 00618132 mov dword ptr [eax+0x10], 0x01
    goto loc_0061816D;  // 00618139 jmp 0x0061816D
loc_0061813B:
    Push(c, 0x80F860u);  // 0061813B push 0x80F860
    CallAt(c, 0x0011EB50, 0x00618145);  // 00618140 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00618145 mov eax, [0x00921F04]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x38u, 0xAu);  // 0061814C mov dword ptr [esp+0x38], 0x0A
    if (ua != ub) {  // 00618154 jz 0x00618159
        c.edi = c.eax + 0x4u;  // 00618156 lea edi, [eax+0x04]
    }
    Push(c, 0x0u);  // 00618159 push 0x00
    Push(c, 0x0u);  // 0061815B push 0x00
    Push(c, 0x0u);  // 0061815D push 0x00
    Push(c, 0xD786B4Cu);  // 0061815F push 0xD786B4C
    c.edx = c.esp + 0x20u;  // 00618164 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00618168 push edx
    goto loc_00618105;  // 00618169 jmp 0x00618105
loc_0061816B:
    c.eax = 0u;  // 0061816B xor eax, eax
loc_0061816D:
    Push(c, 0x0u);  // 0061816D push 0x00
    Push(c, c.eax);  // 0061816F push eax
    Push(c, c.edi);  // 00618170 push edi
    Push(c, 0x0u);  // 00618171 push 0x00
    Push(c, 0x0u);  // 00618173 push 0x00
    Push(c, 0x0u);  // 00618175 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061817D);  // 00618177 call [0x0092216C]
    c.ecx = c.esp + 0x28u;  // 0061817D lea ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00618181 add esp, 0x18
    W32(c.esp + 0x38u, c.esi);  // 00618184 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0061818D);  // 00618188 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061818D mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00618194 jz 0x0061819B
        c.ecx = c.eax + 0x4u;  // 00618196 lea ecx, [eax+0x04]
        goto loc_0061819D;  // 00618199 jmp 0x0061819D
    }
    c.ecx = 0u;  // 0061819B xor ecx, ecx
loc_0061819D:
    c.eax = 0x5DC0477Du;  // 0061819D mov eax, 0x5DC0477D
    Push(c, c.eax);  // 006181A2 push eax
    Push(c, c.ecx);  // 006181A3 push ecx
    c.ecx = R32(c.ecx);  // 006181A4 mov ecx, [ecx]
    c.eax = c.esp;  // 006181A6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006181A8 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006181AC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006181B3);  // 006181AE call 0x0011E570
    Push(c, 0x2u);  // 006181B3 push 0x02
    CallAt(c, R32(0x9222D0u), 0x006181BB);  // 006181B5 call [0x009222D0]
    c.esp = c.esp + 0xCu;  // 006181BB add esp, 0x0C
    Push(c, 0x83AECCu);  // 006181BE push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 006181C3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006181CC);  // 006181C7 call 0x0011EB50
    LoadSS(c, 0, R32(0x80F85Cu));  // 006181CC movss xmm0, dword ptr [0x0080F85C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006181D4 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 006181DA mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x80F858u));  // 006181DE movss xmm0, dword ptr [0x0080F858]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006181E6 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006181EC mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F854u));  // 006181F0 movss xmm0, dword ptr [0x0080F854]
    W32(c.esp + 0x24u, c.edx);  // 006181F8 mov [esp+0x24], edx
    c.edx = c.esp + 0x24u;  // 006181FC lea edx, [esp+0x24]
    Push(c, c.edx);  // 00618200 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 00618201 mov [esp+0x2C], eax
    Push(c, 0xAE32C20Eu);  // 00618205 push 0xAE32C20E
    c.eax = c.esp + 0x18u;  // 0061820A lea eax, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0061820E movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00618214 mov ecx, [esp+0x28]
    Push(c, c.eax);  // 00618218 push eax
    Push(c, 0x2u);  // 00618219 push 0x02
    W32(c.esp + 0x48u, 0xBu);  // 0061821B mov dword ptr [esp+0x48], 0x0B
    W32(c.esp + 0x3Cu, c.ecx);  // 00618223 mov [esp+0x3C], ecx
    CallAt(c, R32(0x9222B4u), 0x0061822D);  // 00618227 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 0061822D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00618230 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618234 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0061823D);  // 00618238 call 0x0011D640
    Push(c, 0x2u);  // 0061823D push 0x02
    CallAt(c, R32(0x9222D0u), 0x00618245);  // 0061823F call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00618245 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0061824A add esp, 0x04
    if (c.eax != 0) {  // 0061824F jz 0x00618256
        c.ecx = c.eax + 0x4u;  // 00618251 lea ecx, [eax+0x04]
        goto loc_00618258;  // 00618254 jmp 0x00618258
    }
    c.ecx = 0u;  // 00618256 xor ecx, ecx
loc_00618258:
    c.eax = 0xD52CC6B7u;  // 00618258 mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 0061825D push eax
    Push(c, c.ecx);  // 0061825E push ecx
    c.ecx = R32(c.ecx);  // 0061825F mov ecx, [ecx]
    c.eax = c.esp;  // 00618261 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618263 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00618267 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061826E);  // 00618269 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061826E add esp, 0x08
    Push(c, 0x83AE34u);  // 00618271 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00618276 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061827F);  // 0061827A call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0061827F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00618283 push edx
    Push(c, 0x2u);  // 00618284 push 0x02
    W32(c.esp + 0x40u, 0xCu);  // 00618286 mov dword ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x9222BCu), 0x00618294);  // 0061828E call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00618294 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00618297 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 0061829B mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006182A4);  // 0061829F call 0x0011D640
    c.eax = c.esp + 0x10u;  // 006182A4 lea eax, [esp+0x10]
    Push(c, 0x8353B8u);  // 006182A8 push 0x8353B8
    Push(c, c.eax);  // 006182AD push eax
    CallAt(c, 0x0011A6B0, 0x006182B3);  // 006182AE call 0x0011A6B0
    Push(c, 0x800F40u);  // 006182B3 push 0x800F40
    Push(c, c.eax);  // 006182B8 push eax
    W32(c.esp + 0x48u, 0xDu);  // 006182B9 mov dword ptr [esp+0x48], 0x0D
    CallAt(c, 0x0011D7C0, 0x006182C6);  // 006182C1 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006182C6 add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006182C9 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 006182CB neg bl
    SetLow8(c.ebx, (c.ebx & 0xFFu) != 0 ? 0xFFu : 0u);  // 006182CD sbb bl, bl (the carry of the neg: the value was not 0)
    c.ecx = c.esp + 0x10u;  // 006182CF lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 006182D3 inc bl
    W32(c.esp + 0x38u, c.esi);  // 006182D5 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006182DE);  // 006182D9 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0x10u;  // 006182E0 lea ecx, [esp+0x10]
    if (ua == 0) goto loc_00618349;  // 006182E4 jz 0x00618349
    Push(c, 0x80EFB0u);  // 006182E6 push 0x80EFB0
    CallAt(c, 0x0011EB50, 0x006182F0);  // 006182EB call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006182F0 mov eax, [0x00921F04]
    ua = c.eax;
    W32(c.esp + 0x38u, 0xEu);  // 006182F7 mov dword ptr [esp+0x38], 0x0E
    if (ua != 0) {  // 006182FF jz 0x00618306
        c.edi = c.eax + 0x4u;  // 00618301 lea edi, [eax+0x04]
        goto loc_00618308;  // 00618304 jmp 0x00618308
    }
    c.edi = 0u;  // 00618306 xor edi, edi
loc_00618308:
    Push(c, 0x0u);  // 00618308 push 0x00
    Push(c, 0x0u);  // 0061830A push 0x00
    Push(c, 0x0u);  // 0061830C push 0x00
    Push(c, 0xD786B4Cu);  // 0061830E push 0xD786B4C
    c.ecx = c.esp + 0x20u;  // 00618313 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00618317 push ecx
loc_00618318:
    CallAt(c, R32(0x9221C4u), 0x0061831E);  // 00618318 call [0x009221C4]
    c.edi = R32(c.edi);  // 0061831E mov edi, [edi]
    Push(c, 0x14u);  // 00618320 push 0x14
    c.ebx = c.eax;  // 00618322 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0061832A);  // 00618324 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0061832A add esp, 0x18
    if (c.eax == 0) goto loc_0061838A;  // 0061832F jz 0x0061838A
    W32(c.eax, 0x7F4AF4u);  // 00618331 mov dword ptr [eax], 0x7F4AF4
    W32(c.eax + 0x4u, c.ebp);  // 00618337 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.edi);  // 0061833A mov [eax+0x08], edi
    W32(c.eax + 0xCu, c.ebx);  // 0061833D mov [eax+0x0C], ebx
    W32(c.eax + 0x10u, 0x1u);  // 00618340 mov dword ptr [eax+0x10], 0x01
    goto loc_0061838C;  // 00618347 jmp 0x0061838C
loc_00618349:
    Push(c, 0x80EF98u);  // 00618349 push 0x80EF98
    CallAt(c, 0x0011EB50, 0x00618353);  // 0061834E call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00618353 mov eax, [0x00921F04]
    ua = c.eax;
    W32(c.esp + 0x38u, 0xFu);  // 0061835A mov dword ptr [esp+0x38], 0x0F
    if (ua != 0) {  // 00618362 jz 0x00618379
        Push(c, 0x0u);  // 00618364 push 0x00
        Push(c, 0x0u);  // 00618366 push 0x00
        Push(c, 0x0u);  // 00618368 push 0x00
        Push(c, 0xD786B4Cu);  // 0061836A push 0xD786B4C
        c.edx = c.esp + 0x20u;  // 0061836F lea edx, [esp+0x20]
        c.edi = c.eax + 0x4u;  // 00618373 lea edi, [eax+0x04]
        Push(c, c.edx);  // 00618376 push edx
        goto loc_00618318;  // 00618377 jmp 0x00618318
    }
    c.edi = 0u;  // 00618379 xor edi, edi
    Push(c, c.edi);  // 0061837B push edi
    Push(c, c.edi);  // 0061837C push edi
    Push(c, c.edi);  // 0061837D push edi
    Push(c, 0xD786B4Cu);  // 0061837E push 0xD786B4C
    c.edx = c.esp + 0x20u;  // 00618383 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00618387 push edx
    goto loc_00618318;  // 00618388 jmp 0x00618318
loc_0061838A:
    c.eax = 0u;  // 0061838A xor eax, eax
loc_0061838C:
    Push(c, 0x0u);  // 0061838C push 0x00
    Push(c, c.eax);  // 0061838E push eax
    Push(c, c.edi);  // 0061838F push edi
    Push(c, 0x0u);  // 00618390 push 0x00
    Push(c, 0x0u);  // 00618392 push 0x00
    Push(c, 0x0u);  // 00618394 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061839C);  // 00618396 call [0x0092216C]
    c.ecx = c.esp + 0x28u;  // 0061839C lea ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 006183A0 add esp, 0x18
    W32(c.esp + 0x38u, c.esi);  // 006183A3 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006183AC);  // 006183A7 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006183AC mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006183B3 jz 0x006183BA
        c.ecx = c.eax + 0x4u;  // 006183B5 lea ecx, [eax+0x04]
        goto loc_006183BC;  // 006183B8 jmp 0x006183BC
    }
    c.ecx = 0u;  // 006183BA xor ecx, ecx
loc_006183BC:
    c.eax = 0x5DC0477Du;  // 006183BC mov eax, 0x5DC0477D
    Push(c, c.eax);  // 006183C1 push eax
    Push(c, c.ecx);  // 006183C2 push ecx
    c.ecx = R32(c.ecx);  // 006183C3 mov ecx, [ecx]
    c.eax = c.esp;  // 006183C5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006183C7 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006183CB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006183D2);  // 006183CD call 0x0011E570
    Push(c, 0x2u);  // 006183D2 push 0x02
    CallAt(c, R32(0x9222D0u), 0x006183DA);  // 006183D4 call [0x009222D0]
    c.esp = c.esp + 0xCu;  // 006183DA add esp, 0x0C
    Push(c, 0x83AECCu);  // 006183DD push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 006183E2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006183EB);  // 006183E6 call 0x0011EB50
    LoadSS(c, 0, R32(0x80F850u));  // 006183EB movss xmm0, dword ptr [0x0080F850]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006183F3 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 006183F9 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x80F84Cu));  // 006183FD movss xmm0, dword ptr [0x0080F84C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00618405 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 0061840B mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F848u));  // 0061840F movss xmm0, dword ptr [0x0080F848]
    W32(c.esp + 0x24u, c.edx);  // 00618417 mov [esp+0x24], edx
    c.edx = c.esp + 0x24u;  // 0061841B lea edx, [esp+0x24]
    Push(c, c.edx);  // 0061841F push edx
    W32(c.esp + 0x2Cu, c.eax);  // 00618420 mov [esp+0x2C], eax
    Push(c, 0xAE32C20Au);  // 00618424 push 0xAE32C20A
    c.eax = c.esp + 0x18u;  // 00618429 lea eax, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0061842D movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00618433 mov ecx, [esp+0x28]
    Push(c, c.eax);  // 00618437 push eax
    Push(c, 0x2u);  // 00618438 push 0x02
    W32(c.esp + 0x48u, 0x10u);  // 0061843A mov dword ptr [esp+0x48], 0x10
    W32(c.esp + 0x3Cu, c.ecx);  // 00618442 mov [esp+0x3C], ecx
    CallAt(c, R32(0x9222B4u), 0x0061844C);  // 00618446 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 0061844C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0061844F lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618453 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0061845C);  // 00618457 call 0x0011D640
    Push(c, 0x2u);  // 0061845C push 0x02
    CallAt(c, R32(0x9222D0u), 0x00618464);  // 0061845E call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00618464 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00618469 add esp, 0x04
    if (c.eax != 0) {  // 0061846E jz 0x00618475
        c.ecx = c.eax + 0x4u;  // 00618470 lea ecx, [eax+0x04]
        goto loc_00618477;  // 00618473 jmp 0x00618477
    }
    c.ecx = 0u;  // 00618475 xor ecx, ecx
loc_00618477:
    c.eax = 0xD52CC6B7u;  // 00618477 mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 0061847C push eax
    Push(c, c.ecx);  // 0061847D push ecx
    c.ecx = R32(c.ecx);  // 0061847E mov ecx, [ecx]
    c.eax = c.esp;  // 00618480 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618482 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00618486 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061848D);  // 00618488 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061848D add esp, 0x08
    Push(c, 0x83AE34u);  // 00618490 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00618495 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061849E);  // 00618499 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0061849E lea edx, [esp+0x10]
    Push(c, c.edx);  // 006184A2 push edx
    Push(c, 0x2u);  // 006184A3 push 0x02
    W32(c.esp + 0x40u, 0x11u);  // 006184A5 mov dword ptr [esp+0x40], 0x11
    CallAt(c, R32(0x9222BCu), 0x006184B3);  // 006184AD call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006184B3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006184B6 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 006184BA mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006184C3);  // 006184BE call 0x0011D640
    Push(c, 0x80F838u);  // 006184C3 push 0x80F838
    c.ecx = c.esp + 0x14u;  // 006184C8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006184D1);  // 006184CC call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006184D1 mov eax, [0x00921F04]
    ua = c.eax;
    W32(c.esp + 0x38u, 0x12u);  // 006184D8 mov dword ptr [esp+0x38], 0x12
    if (ua != 0) {  // 006184E0 jz 0x006184E7
        c.edi = c.eax + 0x4u;  // 006184E2 lea edi, [eax+0x04]
        goto loc_006184E9;  // 006184E5 jmp 0x006184E9
    }
    c.edi = 0u;  // 006184E7 xor edi, edi
loc_006184E9:
    Push(c, 0x0u);  // 006184E9 push 0x00
    Push(c, 0x0u);  // 006184EB push 0x00
    Push(c, 0x0u);  // 006184ED push 0x00
    c.eax = c.esp + 0x1Cu;  // 006184EF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006184F3 push 0xD786B4C
    Push(c, c.eax);  // 006184F8 push eax
    CallAt(c, R32(0x9221C4u), 0x006184FF);  // 006184F9 call [0x009221C4]
    c.edi = R32(c.edi);  // 006184FF mov edi, [edi]
    Push(c, 0x14u);  // 00618501 push 0x14
    c.ebx = c.eax;  // 00618503 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0061850B);  // 00618505 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0061850B add esp, 0x18
    if (c.eax != 0) {  // 00618510 jz 0x0061852A
        W32(c.eax, 0x7F4AF4u);  // 00618512 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 00618518 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 0061851B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0061851E mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, 0x1u);  // 00618521 mov dword ptr [eax+0x10], 0x01
        goto loc_0061852C;  // 00618528 jmp 0x0061852C
    }
    c.eax = 0u;  // 0061852A xor eax, eax
loc_0061852C:
    Push(c, 0x0u);  // 0061852C push 0x00
    Push(c, c.eax);  // 0061852E push eax
    Push(c, c.edi);  // 0061852F push edi
    Push(c, 0x0u);  // 00618530 push 0x00
    Push(c, 0x0u);  // 00618532 push 0x00
    Push(c, 0x0u);  // 00618534 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061853C);  // 00618536 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061853C add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0061853F lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618543 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0061854C);  // 00618547 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061854C mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00618553 jz 0x0061855A
        c.ecx = c.eax + 0x4u;  // 00618555 lea ecx, [eax+0x04]
        goto loc_0061855C;  // 00618558 jmp 0x0061855C
    }
    c.ecx = 0u;  // 0061855A xor ecx, ecx
loc_0061855C:
    c.eax = 0x5DC0477Du;  // 0061855C mov eax, 0x5DC0477D
    Push(c, c.eax);  // 00618561 push eax
    Push(c, c.ecx);  // 00618562 push ecx
    c.ecx = R32(c.ecx);  // 00618563 mov ecx, [ecx]
    c.eax = c.esp;  // 00618565 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618567 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0061856B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00618572);  // 0061856D call 0x0011E570
    Push(c, 0x2u);  // 00618572 push 0x02
    CallAt(c, R32(0x9222D0u), 0x0061857A);  // 00618574 call [0x009222D0]
    c.esp = c.esp + 0xCu;  // 0061857A add esp, 0x0C
    Push(c, 0x83AECCu);  // 0061857D push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00618582 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061858B);  // 00618586 call 0x0011EB50
    LoadSS(c, 0, R32(0x80F834u));  // 0061858B movss xmm0, dword ptr [0x0080F834]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00618593 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 00618599 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x80F830u));  // 0061859D movss xmm0, dword ptr [0x0080F830]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006185A5 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006185AB mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F82Cu));  // 006185AF movss xmm0, dword ptr [0x0080F82C]
    W32(c.esp + 0x24u, c.edx);  // 006185B7 mov [esp+0x24], edx
    c.edx = c.esp + 0x24u;  // 006185BB lea edx, [esp+0x24]
    Push(c, c.edx);  // 006185BF push edx
    W32(c.esp + 0x2Cu, c.eax);  // 006185C0 mov [esp+0x2C], eax
    Push(c, 0xAE32C209u);  // 006185C4 push 0xAE32C209
    c.eax = c.esp + 0x18u;  // 006185C9 lea eax, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006185CD movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 006185D3 mov ecx, [esp+0x28]
    Push(c, c.eax);  // 006185D7 push eax
    Push(c, 0x2u);  // 006185D8 push 0x02
    W32(c.esp + 0x48u, 0x13u);  // 006185DA mov dword ptr [esp+0x48], 0x13
    W32(c.esp + 0x3Cu, c.ecx);  // 006185E2 mov [esp+0x3C], ecx
    CallAt(c, R32(0x9222B4u), 0x006185EC);  // 006185E6 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006185EC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006185EF lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 006185F3 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006185FC);  // 006185F7 call 0x0011D640
    Push(c, 0x2u);  // 006185FC push 0x02
    CallAt(c, R32(0x9222D0u), 0x00618604);  // 006185FE call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00618604 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00618609 add esp, 0x04
    if (c.eax != 0) {  // 0061860E jz 0x00618615
        c.ecx = c.eax + 0x4u;  // 00618610 lea ecx, [eax+0x04]
        goto loc_00618617;  // 00618613 jmp 0x00618617
    }
    c.ecx = 0u;  // 00618615 xor ecx, ecx
loc_00618617:
    c.eax = 0xD52CC6B7u;  // 00618617 mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 0061861C push eax
    Push(c, c.ecx);  // 0061861D push ecx
    c.ecx = R32(c.ecx);  // 0061861E mov ecx, [ecx]
    c.eax = c.esp;  // 00618620 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618622 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00618626 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061862D);  // 00618628 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061862D add esp, 0x08
    Push(c, 0x83AE34u);  // 00618630 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00618635 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061863E);  // 00618639 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0061863E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00618642 push edx
    Push(c, 0x2u);  // 00618643 push 0x02
    W32(c.esp + 0x40u, 0x14u);  // 00618645 mov dword ptr [esp+0x40], 0x14
    CallAt(c, R32(0x9222BCu), 0x00618653);  // 0061864D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00618653 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00618656 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 0061865A mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618663);  // 0061865E call 0x0011D640
    Push(c, 0x80F81Cu);  // 00618663 push 0x80F81C
    c.ecx = c.esp + 0x14u;  // 00618668 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00618671);  // 0061866C call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00618671 mov eax, [0x00921F04]
    ua = c.eax;
    W32(c.esp + 0x38u, 0x15u);  // 00618678 mov dword ptr [esp+0x38], 0x15
    if (ua != 0) {  // 00618680 jz 0x00618687
        c.edi = c.eax + 0x4u;  // 00618682 lea edi, [eax+0x04]
        goto loc_00618689;  // 00618685 jmp 0x00618689
    }
    c.edi = 0u;  // 00618687 xor edi, edi
loc_00618689:
    Push(c, 0x0u);  // 00618689 push 0x00
    Push(c, 0x0u);  // 0061868B push 0x00
    Push(c, 0x0u);  // 0061868D push 0x00
    c.eax = c.esp + 0x1Cu;  // 0061868F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00618693 push 0xD786B4C
    Push(c, c.eax);  // 00618698 push eax
    CallAt(c, R32(0x9221C4u), 0x0061869F);  // 00618699 call [0x009221C4]
    c.edi = R32(c.edi);  // 0061869F mov edi, [edi]
    Push(c, 0x14u);  // 006186A1 push 0x14
    c.ebx = c.eax;  // 006186A3 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x006186AB);  // 006186A5 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006186AB add esp, 0x18
    if (c.eax != 0) {  // 006186B0 jz 0x006186CA
        W32(c.eax, 0x7F4AF4u);  // 006186B2 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 006186B8 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 006186BB mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 006186BE mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, 0x1u);  // 006186C1 mov dword ptr [eax+0x10], 0x01
        goto loc_006186CC;  // 006186C8 jmp 0x006186CC
    }
    c.eax = 0u;  // 006186CA xor eax, eax
loc_006186CC:
    Push(c, 0x0u);  // 006186CC push 0x00
    Push(c, c.eax);  // 006186CE push eax
    Push(c, c.edi);  // 006186CF push edi
    Push(c, 0x0u);  // 006186D0 push 0x00
    Push(c, 0x0u);  // 006186D2 push 0x00
    Push(c, 0x0u);  // 006186D4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006186DC);  // 006186D6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006186DC add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006186DF lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 006186E3 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006186EC);  // 006186E7 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006186EC mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006186F3 jz 0x006186FA
        c.ecx = c.eax + 0x4u;  // 006186F5 lea ecx, [eax+0x04]
        goto loc_006186FC;  // 006186F8 jmp 0x006186FC
    }
    c.ecx = 0u;  // 006186FA xor ecx, ecx
loc_006186FC:
    c.eax = 0x5DC0477Du;  // 006186FC mov eax, 0x5DC0477D
    Push(c, c.eax);  // 00618701 push eax
    Push(c, c.ecx);  // 00618702 push ecx
    c.ecx = R32(c.ecx);  // 00618703 mov ecx, [ecx]
    c.eax = c.esp;  // 00618705 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618707 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0061870B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00618712);  // 0061870D call 0x0011E570
    Push(c, 0x2u);  // 00618712 push 0x02
    CallAt(c, R32(0x9222D0u), 0x0061871A);  // 00618714 call [0x009222D0]
    c.esp = c.esp + 0xCu;  // 0061871A add esp, 0x0C
    Push(c, 0x83AECCu);  // 0061871D push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00618722 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061872B);  // 00618726 call 0x0011EB50
    LoadSS(c, 0, R32(0x80F818u));  // 0061872B movss xmm0, dword ptr [0x0080F818]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00618733 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 00618739 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x80F814u));  // 0061873D movss xmm0, dword ptr [0x0080F814]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00618745 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 0061874B mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F810u));  // 0061874F movss xmm0, dword ptr [0x0080F810]
    W32(c.esp + 0x24u, c.edx);  // 00618757 mov [esp+0x24], edx
    c.edx = c.esp + 0x24u;  // 0061875B lea edx, [esp+0x24]
    Push(c, c.edx);  // 0061875F push edx
    W32(c.esp + 0x2Cu, c.eax);  // 00618760 mov [esp+0x2C], eax
    Push(c, 0xAE32C208u);  // 00618764 push 0xAE32C208
    c.eax = c.esp + 0x18u;  // 00618769 lea eax, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0061876D movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00618773 mov ecx, [esp+0x28]
    Push(c, c.eax);  // 00618777 push eax
    Push(c, 0x2u);  // 00618778 push 0x02
    W32(c.esp + 0x48u, 0x16u);  // 0061877A mov dword ptr [esp+0x48], 0x16
    W32(c.esp + 0x3Cu, c.ecx);  // 00618782 mov [esp+0x3C], ecx
    CallAt(c, R32(0x9222B4u), 0x0061878C);  // 00618786 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 0061878C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0061878F lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618793 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0061879C);  // 00618797 call 0x0011D640
    Push(c, 0x2u);  // 0061879C push 0x02
    CallAt(c, R32(0x9222D0u), 0x006187A4);  // 0061879E call [0x009222D0]
    c.eax = R32(0x921F04u);  // 006187A4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 006187A9 add esp, 0x04
    if (c.eax != 0) {  // 006187AE jz 0x006187B5
        c.ecx = c.eax + 0x4u;  // 006187B0 lea ecx, [eax+0x04]
        goto loc_006187B7;  // 006187B3 jmp 0x006187B7
    }
    c.ecx = 0u;  // 006187B5 xor ecx, ecx
loc_006187B7:
    c.eax = 0xD52CC6B7u;  // 006187B7 mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 006187BC push eax
    Push(c, c.ecx);  // 006187BD push ecx
    c.ecx = R32(c.ecx);  // 006187BE mov ecx, [ecx]
    c.eax = c.esp;  // 006187C0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006187C2 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006187C6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006187CD);  // 006187C8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006187CD add esp, 0x08
    Push(c, 0x83AE34u);  // 006187D0 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 006187D5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006187DE);  // 006187D9 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 006187DE lea edx, [esp+0x10]
    Push(c, c.edx);  // 006187E2 push edx
    Push(c, 0x2u);  // 006187E3 push 0x02
    W32(c.esp + 0x40u, 0x17u);  // 006187E5 mov dword ptr [esp+0x40], 0x17
    CallAt(c, R32(0x9222BCu), 0x006187F3);  // 006187ED call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006187F3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006187F6 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 006187FA mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618803);  // 006187FE call 0x0011D640
    c.eax = c.esp + 0x10u;  // 00618803 lea eax, [esp+0x10]
    Push(c, 0x7F4CCCu);  // 00618807 push 0x7F4CCC
    Push(c, c.eax);  // 0061880C push eax
    CallAt(c, 0x0011A6B0, 0x00618812);  // 0061880D call 0x0011A6B0
    Push(c, 0x7FCF38u);  // 00618812 push 0x7FCF38
    Push(c, c.eax);  // 00618817 push eax
    W32(c.esp + 0x48u, 0x18u);  // 00618818 mov dword ptr [esp+0x48], 0x18
    CallAt(c, 0x0011D7C0, 0x00618825);  // 00618820 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00618825 add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00618828 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0061882A neg bl
    SetLow8(c.ebx, (c.ebx & 0xFFu) != 0 ? 0xFFu : 0u);  // 0061882C sbb bl, bl (the carry of the neg: the value was not 0)
    c.ecx = c.esp + 0x10u;  // 0061882E lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00618832 inc bl
    W32(c.esp + 0x38u, c.esi);  // 00618834 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0061883D);  // 00618838 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0x10u;  // 0061883F lea ecx, [esp+0x10]
    if (ua == 0) goto loc_006188A8;  // 00618843 jz 0x006188A8
    Push(c, 0x80F800u);  // 00618845 push 0x80F800
    CallAt(c, 0x0011EB50, 0x0061884F);  // 0061884A call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0061884F mov eax, [0x00921F04]
    ua = c.eax;
    W32(c.esp + 0x38u, 0x19u);  // 00618856 mov dword ptr [esp+0x38], 0x19
    if (ua != 0) {  // 0061885E jz 0x00618865
        c.edi = c.eax + 0x4u;  // 00618860 lea edi, [eax+0x04]
        goto loc_00618867;  // 00618863 jmp 0x00618867
    }
    c.edi = 0u;  // 00618865 xor edi, edi
loc_00618867:
    Push(c, 0x0u);  // 00618867 push 0x00
    Push(c, 0x0u);  // 00618869 push 0x00
    Push(c, 0x0u);  // 0061886B push 0x00
    Push(c, 0xD786B4Cu);  // 0061886D push 0xD786B4C
    c.ecx = c.esp + 0x20u;  // 00618872 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00618876 push ecx
loc_00618877:
    CallAt(c, R32(0x9221C4u), 0x0061887D);  // 00618877 call [0x009221C4]
    c.edi = R32(c.edi);  // 0061887D mov edi, [edi]
    Push(c, 0x14u);  // 0061887F push 0x14
    c.ebx = c.eax;  // 00618881 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x00618889);  // 00618883 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00618889 add esp, 0x18
    if (c.eax == 0) goto loc_006188E9;  // 0061888E jz 0x006188E9
    W32(c.eax, 0x7F4AF4u);  // 00618890 mov dword ptr [eax], 0x7F4AF4
    W32(c.eax + 0x4u, c.ebp);  // 00618896 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.edi);  // 00618899 mov [eax+0x08], edi
    W32(c.eax + 0xCu, c.ebx);  // 0061889C mov [eax+0x0C], ebx
    W32(c.eax + 0x10u, 0x1u);  // 0061889F mov dword ptr [eax+0x10], 0x01
    goto loc_006188EB;  // 006188A6 jmp 0x006188EB
loc_006188A8:
    Push(c, 0x80F7ECu);  // 006188A8 push 0x80F7EC
    CallAt(c, 0x0011EB50, 0x006188B2);  // 006188AD call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006188B2 mov eax, [0x00921F04]
    ua = c.eax;
    W32(c.esp + 0x38u, 0x1Au);  // 006188B9 mov dword ptr [esp+0x38], 0x1A
    if (ua != 0) {  // 006188C1 jz 0x006188D8
        Push(c, 0x0u);  // 006188C3 push 0x00
        Push(c, 0x0u);  // 006188C5 push 0x00
        Push(c, 0x0u);  // 006188C7 push 0x00
        Push(c, 0xD786B4Cu);  // 006188C9 push 0xD786B4C
        c.edx = c.esp + 0x20u;  // 006188CE lea edx, [esp+0x20]
        c.edi = c.eax + 0x4u;  // 006188D2 lea edi, [eax+0x04]
        Push(c, c.edx);  // 006188D5 push edx
        goto loc_00618877;  // 006188D6 jmp 0x00618877
    }
    c.edi = 0u;  // 006188D8 xor edi, edi
    Push(c, c.edi);  // 006188DA push edi
    Push(c, c.edi);  // 006188DB push edi
    Push(c, c.edi);  // 006188DC push edi
    Push(c, 0xD786B4Cu);  // 006188DD push 0xD786B4C
    c.edx = c.esp + 0x20u;  // 006188E2 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006188E6 push edx
    goto loc_00618877;  // 006188E7 jmp 0x00618877
loc_006188E9:
    c.eax = 0u;  // 006188E9 xor eax, eax
loc_006188EB:
    Push(c, 0x0u);  // 006188EB push 0x00
    Push(c, c.eax);  // 006188ED push eax
    Push(c, c.edi);  // 006188EE push edi
    Push(c, 0x0u);  // 006188EF push 0x00
    Push(c, 0x0u);  // 006188F1 push 0x00
    Push(c, 0x0u);  // 006188F3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006188FB);  // 006188F5 call [0x0092216C]
    c.ecx = c.esp + 0x28u;  // 006188FB lea ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 006188FF add esp, 0x18
    W32(c.esp + 0x38u, c.esi);  // 00618902 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0061890B);  // 00618906 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061890B mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00618912 jz 0x00618919
        c.ecx = c.eax + 0x4u;  // 00618914 lea ecx, [eax+0x04]
        goto loc_0061891B;  // 00618917 jmp 0x0061891B
    }
    c.ecx = 0u;  // 00618919 xor ecx, ecx
loc_0061891B:
    c.eax = 0x5DC0477Du;  // 0061891B mov eax, 0x5DC0477D
    Push(c, c.eax);  // 00618920 push eax
    Push(c, c.ecx);  // 00618921 push ecx
    c.ecx = R32(c.ecx);  // 00618922 mov ecx, [ecx]
    c.eax = c.esp;  // 00618924 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618926 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0061892A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00618931);  // 0061892C call 0x0011E570
    Push(c, 0x2u);  // 00618931 push 0x02
    CallAt(c, R32(0x9222D0u), 0x00618939);  // 00618933 call [0x009222D0]
    c.esp = c.esp + 0xCu;  // 00618939 add esp, 0x0C
    Push(c, 0x83AECCu);  // 0061893C push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00618941 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061894A);  // 00618945 call 0x0011EB50
    LoadSS(c, 0, R32(0x80F7E8u));  // 0061894A movss xmm0, dword ptr [0x0080F7E8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00618952 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 00618958 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x80F7E4u));  // 0061895C movss xmm0, dword ptr [0x0080F7E4]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00618964 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 0061896A mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F7E0u));  // 0061896E movss xmm0, dword ptr [0x0080F7E0]
    W32(c.esp + 0x24u, c.edx);  // 00618976 mov [esp+0x24], edx
    c.edx = c.esp + 0x24u;  // 0061897A lea edx, [esp+0x24]
    Push(c, c.edx);  // 0061897E push edx
    W32(c.esp + 0x2Cu, c.eax);  // 0061897F mov [esp+0x2C], eax
    Push(c, 0xAE32C207u);  // 00618983 push 0xAE32C207
    c.eax = c.esp + 0x18u;  // 00618988 lea eax, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0061898C movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00618992 mov ecx, [esp+0x28]
    Push(c, c.eax);  // 00618996 push eax
    Push(c, 0x2u);  // 00618997 push 0x02
    W32(c.esp + 0x48u, 0x1Bu);  // 00618999 mov dword ptr [esp+0x48], 0x1B
    W32(c.esp + 0x3Cu, c.ecx);  // 006189A1 mov [esp+0x3C], ecx
    CallAt(c, R32(0x9222B4u), 0x006189AB);  // 006189A5 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006189AB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006189AE lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 006189B2 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006189BB);  // 006189B6 call 0x0011D640
    Push(c, 0x2u);  // 006189BB push 0x02
    CallAt(c, R32(0x9222D0u), 0x006189C3);  // 006189BD call [0x009222D0]
    c.eax = R32(0x921F04u);  // 006189C3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 006189C8 add esp, 0x04
    if (c.eax != 0) {  // 006189CD jz 0x006189D4
        c.ecx = c.eax + 0x4u;  // 006189CF lea ecx, [eax+0x04]
        goto loc_006189D6;  // 006189D2 jmp 0x006189D6
    }
    c.ecx = 0u;  // 006189D4 xor ecx, ecx
loc_006189D6:
    c.eax = 0xD52CC6B7u;  // 006189D6 mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 006189DB push eax
    Push(c, c.ecx);  // 006189DC push ecx
    c.ecx = R32(c.ecx);  // 006189DD mov ecx, [ecx]
    c.eax = c.esp;  // 006189DF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006189E1 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006189E5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006189EC);  // 006189E7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006189EC add esp, 0x08
    Push(c, 0x83AE34u);  // 006189EF push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 006189F4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006189FD);  // 006189F8 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 006189FD lea edx, [esp+0x10]
    Push(c, c.edx);  // 00618A01 push edx
    Push(c, 0x2u);  // 00618A02 push 0x02
    W32(c.esp + 0x40u, 0x1Cu);  // 00618A04 mov dword ptr [esp+0x40], 0x1C
    CallAt(c, R32(0x9222BCu), 0x00618A12);  // 00618A0C call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00618A12 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00618A15 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618A19 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618A22);  // 00618A1D call 0x0011D640
    Push(c, 0x83AECCu);  // 00618A22 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00618A27 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00618A30);  // 00618A2B call 0x0011EB50
    LoadSS(c, 0, R32(0x80F7E8u));  // 00618A30 movss xmm0, dword ptr [0x0080F7E8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00618A38 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00618A3E mov eax, [esp+0x18]
    LoadSS(c, 0, R32(0x80F7DCu));  // 00618A42 movss xmm0, dword ptr [0x0080F7DC]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00618A4A movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00618A50 mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F7D8u));  // 00618A54 movss xmm0, dword ptr [0x0080F7D8]
    W32(c.esp + 0x24u, c.eax);  // 00618A5C mov [esp+0x24], eax
    c.eax = c.esp + 0x24u;  // 00618A60 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00618A64 push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 00618A65 mov [esp+0x2C], ecx
    Push(c, 0xAE32C206u);  // 00618A69 push 0xAE32C206
    c.ecx = c.esp + 0x18u;  // 00618A6E lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00618A72 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00618A78 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00618A7C push ecx
    Push(c, 0x2u);  // 00618A7D push 0x02
    W32(c.esp + 0x48u, 0x1Du);  // 00618A7F mov dword ptr [esp+0x48], 0x1D
    W32(c.esp + 0x3Cu, c.edx);  // 00618A87 mov [esp+0x3C], edx
    CallAt(c, R32(0x9222B4u), 0x00618A91);  // 00618A8B call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00618A91 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00618A94 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618A98 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618AA1);  // 00618A9C call 0x0011D640
    Push(c, 0x2u);  // 00618AA1 push 0x02
    CallAt(c, R32(0x9222D0u), 0x00618AA9);  // 00618AA3 call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00618AA9 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00618AAE add esp, 0x04
    if (c.eax != 0) {  // 00618AB3 jz 0x00618ABA
        c.ecx = c.eax + 0x4u;  // 00618AB5 lea ecx, [eax+0x04]
        goto loc_00618ABC;  // 00618AB8 jmp 0x00618ABC
    }
    c.ecx = 0u;  // 00618ABA xor ecx, ecx
loc_00618ABC:
    c.edx = R32(c.ecx);  // 00618ABC mov edx, [ecx]
    c.eax = 0xD52CC6B7u;  // 00618ABE mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 00618AC3 push eax
    Push(c, c.ecx);  // 00618AC4 push ecx
    c.eax = c.esp;  // 00618AC5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618AC7 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00618ACB mov [eax], edx
    CallAt(c, 0x0011E570, 0x00618AD2);  // 00618ACD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00618AD2 add esp, 0x08
    Push(c, 0x83AE34u);  // 00618AD5 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00618ADA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00618AE3);  // 00618ADE call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00618AE3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00618AE7 push eax
    Push(c, 0x2u);  // 00618AE8 push 0x02
    W32(c.esp + 0x40u, 0x1Eu);  // 00618AEA mov dword ptr [esp+0x40], 0x1E
    CallAt(c, R32(0x9222BCu), 0x00618AF8);  // 00618AF2 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00618AF8 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00618AFB lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618AFF mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618B08);  // 00618B03 call 0x0011D640
    Push(c, 0x83AECCu);  // 00618B08 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00618B0D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00618B16);  // 00618B11 call 0x0011EB50
    LoadSS(c, 0, R32(0x80F7E8u));  // 00618B16 movss xmm0, dword ptr [0x0080F7E8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00618B1E movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00618B24 mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(0x80F7E4u));  // 00618B28 movss xmm0, dword ptr [0x0080F7E4]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00618B30 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 00618B36 mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F7E0u));  // 00618B3A movss xmm0, dword ptr [0x0080F7E0]
    W32(c.esp + 0x24u, c.ecx);  // 00618B42 mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 00618B46 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00618B4A push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00618B4B mov [esp+0x2C], edx
    Push(c, 0xAE32C267u);  // 00618B4F push 0xAE32C267
    c.edx = c.esp + 0x18u;  // 00618B54 lea edx, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00618B58 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00618B5E mov eax, [esp+0x28]
    Push(c, c.edx);  // 00618B62 push edx
    Push(c, 0x2u);  // 00618B63 push 0x02
    W32(c.esp + 0x48u, 0x1Fu);  // 00618B65 mov dword ptr [esp+0x48], 0x1F
    W32(c.esp + 0x3Cu, c.eax);  // 00618B6D mov [esp+0x3C], eax
    CallAt(c, R32(0x9222B4u), 0x00618B77);  // 00618B71 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00618B77 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00618B7A lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618B7E mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618B87);  // 00618B82 call 0x0011D640
    Push(c, 0x2u);  // 00618B87 push 0x02
    CallAt(c, R32(0x9222D0u), 0x00618B8F);  // 00618B89 call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00618B8F mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00618B94 add esp, 0x04
    if (c.eax != 0) {  // 00618B99 jz 0x00618BA0
        c.ecx = c.eax + 0x4u;  // 00618B9B lea ecx, [eax+0x04]
        goto loc_00618BA2;  // 00618B9E jmp 0x00618BA2
    }
    c.ecx = 0u;  // 00618BA0 xor ecx, ecx
loc_00618BA2:
    c.eax = 0xD52CC6B7u;  // 00618BA2 mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 00618BA7 push eax
    Push(c, c.ecx);  // 00618BA8 push ecx
    c.ecx = R32(c.ecx);  // 00618BA9 mov ecx, [ecx]
    c.eax = c.esp;  // 00618BAB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618BAD mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00618BB1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00618BB8);  // 00618BB3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00618BB8 add esp, 0x08
    Push(c, 0x83AE34u);  // 00618BBB push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00618BC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00618BC9);  // 00618BC4 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00618BC9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00618BCD push edx
    Push(c, 0x2u);  // 00618BCE push 0x02
    W32(c.esp + 0x40u, 0x20u);  // 00618BD0 mov dword ptr [esp+0x40], 0x20
    CallAt(c, R32(0x9222BCu), 0x00618BDE);  // 00618BD8 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00618BDE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00618BE1 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618BE5 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618BEE);  // 00618BE9 call 0x0011D640
    Push(c, 0x83AECCu);  // 00618BEE push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00618BF3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00618BFC);  // 00618BF7 call 0x0011EB50
    LoadSS(c, 0, R32(0x80F7D4u));  // 00618BFC movss xmm0, dword ptr [0x0080F7D4]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00618C04 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00618C0A mov eax, [esp+0x18]
    LoadSS(c, 0, R32(0x80F7D0u));  // 00618C0E movss xmm0, dword ptr [0x0080F7D0]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00618C16 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00618C1C mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F7E0u));  // 00618C20 movss xmm0, dword ptr [0x0080F7E0]
    W32(c.esp + 0x24u, c.eax);  // 00618C28 mov [esp+0x24], eax
    c.eax = c.esp + 0x24u;  // 00618C2C lea eax, [esp+0x24]
    Push(c, c.eax);  // 00618C30 push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 00618C31 mov [esp+0x2C], ecx
    Push(c, 0xAE32C266u);  // 00618C35 push 0xAE32C266
    c.ecx = c.esp + 0x18u;  // 00618C3A lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00618C3E movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00618C44 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00618C48 push ecx
    Push(c, 0x2u);  // 00618C49 push 0x02
    W32(c.esp + 0x48u, 0x21u);  // 00618C4B mov dword ptr [esp+0x48], 0x21
    W32(c.esp + 0x3Cu, c.edx);  // 00618C53 mov [esp+0x3C], edx
    CallAt(c, R32(0x9222B4u), 0x00618C5D);  // 00618C57 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00618C5D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00618C60 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618C64 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618C6D);  // 00618C68 call 0x0011D640
    Push(c, 0x2u);  // 00618C6D push 0x02
    CallAt(c, R32(0x9222D0u), 0x00618C75);  // 00618C6F call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00618C75 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00618C7A add esp, 0x04
    if (c.eax != 0) {  // 00618C7F jz 0x00618C86
        c.ecx = c.eax + 0x4u;  // 00618C81 lea ecx, [eax+0x04]
        goto loc_00618C88;  // 00618C84 jmp 0x00618C88
    }
    c.ecx = 0u;  // 00618C86 xor ecx, ecx
loc_00618C88:
    c.edx = R32(c.ecx);  // 00618C88 mov edx, [ecx]
    c.eax = 0xD52CC6B7u;  // 00618C8A mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 00618C8F push eax
    Push(c, c.ecx);  // 00618C90 push ecx
    c.eax = c.esp;  // 00618C91 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618C93 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00618C97 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00618C9E);  // 00618C99 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00618C9E add esp, 0x08
    Push(c, 0x83AE34u);  // 00618CA1 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00618CA6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00618CAF);  // 00618CAA call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00618CAF lea eax, [esp+0x10]
    Push(c, c.eax);  // 00618CB3 push eax
    Push(c, 0x2u);  // 00618CB4 push 0x02
    W32(c.esp + 0x40u, 0x22u);  // 00618CB6 mov dword ptr [esp+0x40], 0x22
    CallAt(c, R32(0x9222BCu), 0x00618CC4);  // 00618CBE call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00618CC4 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00618CC7 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618CCB mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618CD4);  // 00618CCF call 0x0011D640
    Push(c, 0x83AECCu);  // 00618CD4 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00618CD9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00618CE2);  // 00618CDD call 0x0011EB50
    LoadSS(c, 0, R32(0x80F7E8u));  // 00618CE2 movss xmm0, dword ptr [0x0080F7E8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00618CEA movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00618CF0 mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(0x80F7E4u));  // 00618CF4 movss xmm0, dword ptr [0x0080F7E4]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00618CFC movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 00618D02 mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(0x80F7E0u));  // 00618D06 movss xmm0, dword ptr [0x0080F7E0]
    W32(c.esp + 0x24u, c.ecx);  // 00618D0E mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 00618D12 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00618D16 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00618D17 mov [esp+0x2C], edx
    Push(c, 0xAE32C24Cu);  // 00618D1B push 0xAE32C24C
    c.edx = c.esp + 0x18u;  // 00618D20 lea edx, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00618D24 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00618D2A mov eax, [esp+0x28]
    Push(c, c.edx);  // 00618D2E push edx
    Push(c, 0x2u);  // 00618D2F push 0x02
    W32(c.esp + 0x48u, 0x23u);  // 00618D31 mov dword ptr [esp+0x48], 0x23
    W32(c.esp + 0x3Cu, c.eax);  // 00618D39 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222B4u), 0x00618D43);  // 00618D3D call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00618D43 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00618D46 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00618D4A mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618D53);  // 00618D4E call 0x0011D640
    Push(c, 0x2u);  // 00618D53 push 0x02
    CallAt(c, R32(0x9222D0u), 0x00618D5B);  // 00618D55 call [0x009222D0]
    c.eax = R32(0x921F04u);  // 00618D5B mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00618D60 add esp, 0x04
    if (c.eax != 0) {  // 00618D65 jz 0x00618D6C
        c.ecx = c.eax + 0x4u;  // 00618D67 lea ecx, [eax+0x04]
        goto loc_00618D6E;  // 00618D6A jmp 0x00618D6E
    }
    c.ecx = 0u;  // 00618D6C xor ecx, ecx
loc_00618D6E:
    c.eax = 0xD52CC6B7u;  // 00618D6E mov eax, 0xD52CC6B7
    Push(c, c.eax);  // 00618D73 push eax
    Push(c, c.ecx);  // 00618D74 push ecx
    c.ecx = R32(c.ecx);  // 00618D75 mov ecx, [ecx]
    c.eax = c.esp;  // 00618D77 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00618D79 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00618D7D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00618D84);  // 00618D7F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00618D84 add esp, 0x08
    Push(c, 0x83AE34u);  // 00618D87 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 00618D8C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00618D95);  // 00618D90 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00618D95 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00618D99 push edx
    Push(c, 0x2u);  // 00618D9A push 0x02
    W32(c.esp + 0x40u, 0x24u);  // 00618D9C mov dword ptr [esp+0x40], 0x24
    CallAt(c, R32(0x9222BCu), 0x00618DAA);  // 00618DA4 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00618DAA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00618DAD lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.esi);  // 00618DB1 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00618DBA);  // 00618DB5 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00618DBA mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00618DBE pop edi
    c.esi = Pop(c);  // 00618DBF pop esi
    c.ebp = Pop(c);  // 00618DC0 pop ebp
    W32(c.fs_base, c.ecx);  // 00618DC1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00618DC8 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00618DC9 add esp, 0x2C
    return Ret(c);  // 00618DCC ret
}

// BroLvl_piano_lupo_VehicleEventThread_Wait_6397F0 (006397F0): the texts targetname, stuka, Stuka, stuka_flying, wave2, wave3, wave_on_the_way, truck_killer, ev6b_plane, vehicle_explode, aa_crash, crash plane, stuka_hill_bomber1, stuka_hill_bomber4, stuka_hill_bomber2, stuka_hill_bomber3, stuka_ruins_bomber, aa_truck, m3a1_quad, quad50_view, gmc_truck, opel, v_GMCtruck_cover, jeep, willyjeep, v_willysjeep_nogun, PanzerIV, v_PanzerIV, PanzerIV_dead, v_PanzerIV_d1, v_opeltruck_cover, opel_dead, v_opeltruck_cover_mons_d1, hanomag, Halftrack, v_hanomag, hanomag_bridge, ev5_hanomag_spawner, ev6_hano1, ev6_hanomag_spawner1, ev6_hano2, ev6_hanomag_spawner2, ev6_hano3, ev6_hanomag_spawner3, hanomag_ev6, Halftrack_buldam, m13, m1340, v_m13, PanzerIV_ev7, PanzerIV_ev7b, PanzerIV_ev8, tiger_ev8, v_tiger_italy, mini_stuka, stuka_flying_mini, m13_d, v_m13_d1; calls BroLvl_pianlupo_DynArray_ReserveString_PROLOGUE_FindZone, ScriptString_FromText, ScriptString_Release, ScriptString_Equals, BroLvl_pianlupo_GetEntKey8DC89B75, ScriptString_Assign, ScrField_fire_sound_IsDefined_PIANLUPO, Scr_StartThread_ent_i_PROLOGUE, BroLvl_prologue_DynArrayString_At, ScrField_E3659D25_PIANLUPO, Scr_StartThread_ent_i_i_b_PROLOGUE, Scr_StartThread_ent_f_PROLOGUE, Scr_StartThread_ent_b_u_ORAN, Scr_StartThread_ent_ent_ent_PIANLUPO_6604B0, Scr_CallImport221DC, Scr_AddThreadImport, ScrIface_NotifyName, ScrNative_Call4AAA0Empty, ScriptString_EqualsString, Scr_StartThread_ent_str_PROLOGUE, BroLvl_pianlupo_InitEntKeyFD2768EA, Scr_StartThread_ent_str_f_PROLOGUE, Scr_Wait; the script interface's 0x9221D0, 0x9222FC, 0x922B94, 0x92287C, 0x922880; an SEH frame
void BroLvl_piano_lupo_VehicleEventThread_Wait_6397F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006397F0 push 0xFFFFFFFF
    Push(c, 0x3568EFu);  // 006397F2 push 0x3568EF
    c.eax = R32(c.fs_base);  // 006397F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006397FD push eax
    W32(c.fs_base, c.esp);  // 006397FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00639805 sub esp, 0x34
    Push(c, c.ebx);  // 00639808 push ebx
    Push(c, c.ebp);  // 00639809 push ebp
    Push(c, c.esi);  // 0063980A push esi
    Push(c, c.edi);  // 0063980B push edi
    c.eax = R32(c.esp + 0x7Cu);  // 0063980C mov eax, [esp+0x7C]
    LoadSS(c, 0, R32(0x922EACu));  // 00639810 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = 0x3u;  // 00639818 mov ebx, 0x03
    Push(c, c.eax);  // 0063981D push eax
    W32(c.esp + 0x50u, c.ebx);  // 0063981E mov [esp+0x50], ebx
    c.edi = 0u;  // 00639822 xor edi, edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00639824 movss [esp+0x2C], xmm0
    CallAt(c, 0x00627AB0, 0x0063982F);  // 0063982A call 0x00627AB0
    c.ecx = R32(c.esp + 0x68u);  // 0063982F mov ecx, [esp+0x68]
    LoadSS(c, 0, R32(0x922EACu));  // 00639833 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x4u;  // 0063983B add esp, 0x04
    W32(c.esp + 0x1Cu, c.ecx);  // 0063983E mov [esp+0x1C], ecx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00639842 movss xmm1, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0063984B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0063984F jp 0x0063985F
        LoadSS(c, 1, R32(0x83ECE8u));  // 00639851 movss xmm1, dword ptr [0x0083ECE8]
        W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00639859 movss [esp+0x64], xmm1
    }
    c.edx = R32(c.esp + 0x70u);  // 0063985F mov edx, [esp+0x70]
    if (c.edx == R32(0x922EC0u)) {  // 00639869 jnz 0x00639873
        W32(c.esp + 0x70u, 0x1u);  // 0063986B mov dword ptr [esp+0x70], 0x01
    }
    c.eax = R32(c.esp + 0x74u);  // 00639873 mov eax, [esp+0x74]
    W32(c.esp + 0x1Cu, c.eax);  // 00639877 mov [esp+0x1C], eax
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0063987B movss xmm1, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00639884 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00639888 jp 0x00639893
        c.xmm[0] = X86Xmm{};  // 0063988A xorps xmm0, xmm0
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0063988D movss [esp+0x74], xmm0
    }
    Push(c, 0x82DDA8u);  // 00639893 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00639898 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006398A1);  // 0063989C call 0x0011EB50
    Push(c, 0x0u);  // 006398A1 push 0x00
    Push(c, 0x0u);  // 006398A3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006398A5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006398A9 push ecx
    c.edx = c.esp + 0x6Cu;  // 006398AA lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006398AE push edx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 006398AF mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x9221D0u), 0x006398BA);  // 006398B4 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006398BA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006398BD lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 006398C1 mov [esp+0x20], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006398C5 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006398CE);  // 006398C9 call 0x0011D640
    c.eax = R32(c.esp + 0x5Cu);  // 006398CE mov eax, [esp+0x5C]
    if (c.eax == 0) goto loc_0063B524;  // 006398D4 jz 0x0063B524
    c.eax = c.esp + 0x5Cu;  // 006398DA lea eax, [esp+0x5C]
    Push(c, 0x7F4970u);  // 006398DE push 0x7F4970
    Push(c, c.eax);  // 006398E3 push eax
    CallAt(c, 0x0011D7C0, 0x006398E9);  // 006398E4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006398E9 add esp, 0x08
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006398EC or ebp, 0xFFFFFFFF
    if ((c.eax & 0xFF) == 0) goto loc_0063A014;  // 006398F1 jz 0x0063A014
    Push(c, 0x7F60D0u);  // 006398F7 push 0x7F60D0
    c.ecx = c.esp + 0x20u;  // 006398FC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00639905);  // 00639900 call 0x0011EB50
    Push(c, 0x7F60D0u);  // 00639905 push 0x7F60D0
    c.ecx = c.esp + 0x1Cu;  // 0063990A lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 0063990E mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011EB50, 0x00639918);  // 00639913 call 0x0011EB50
    Push(c, 0x7F8DB8u);  // 00639918 push 0x7F8DB8
    c.ecx = c.esp + 0x18u;  // 0063991D lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 00639921 mov byte ptr [esp+0x50], 0x06
    CallAt(c, 0x0011EB50, 0x0063992B);  // 00639926 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0063992B xorps xmm0, xmm0
    c.ecx = R32(0x921F04u);  // 0063992E mov ecx, [0x00921F04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00639934 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063993A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00639940 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00639946 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063994C movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00639952 movss [esp+0x40], xmm0
    c.eax = R32(c.ecx + 0x844u);  // 00639958 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 0063995E push eax
    c.edx = c.esp + 0x30u;  // 0063995F lea edx, [esp+0x30]
    Push(c, c.edx);  // 00639963 push edx
    c.eax = c.esp + 0x40u;  // 00639964 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00639968 push eax
    c.ecx = c.esp + 0x28u;  // 00639969 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0063996D push ecx
    c.edx = c.esp + 0x28u;  // 0063996E lea edx, [esp+0x28]
    Push(c, c.edx);  // 00639972 push edx
    c.eax = c.esp + 0x28u;  // 00639973 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00639977 push eax
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 00639978 mov byte ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9222FCu), 0x00639983);  // 0063997D call [0x009222FC]
    c.edi = c.eax;  // 00639983 mov edi, eax
    c.esp = c.esp + 0x18u;  // 00639985 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00639988 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 0063998C mov [esp+0x24], edi
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 00639990 mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D640, 0x0063999A);  // 00639995 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0063999A lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 0063999E mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D640, 0x006399A8);  // 006399A3 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006399A8 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006399AC mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006399B5);  // 006399B0 call 0x0011D640
    c.ecx = c.esp + 0x78u;  // 006399B5 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 006399B9 push ecx
    Push(c, c.ecx);  // 006399BA push ecx
    c.eax = c.esp;  // 006399BB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006399BD mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 006399C1 mov [eax], edi
    CallAt(c, 0x00612200, 0x006399C8);  // 006399C3 call 0x00612200
    c.esp = c.esp + 0x4u;  // 006399C8 add esp, 0x04
    c.ecx = c.eax;  // 006399CB mov ecx, eax
    CallAt(c, 0x0011D600, 0x006399D2);  // 006399CD call 0x0011D600
    Push(c, c.ecx);  // 006399D2 push ecx
    c.eax = c.esp;  // 006399D3 mov eax, esp
    c.esi = c.esp + 0x17u;  // 006399D5 lea esi, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 006399D9 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006399DD mov [eax], edi
    CallAt(c, 0x00612230, 0x006399E4);  // 006399DF call 0x00612230
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006399E4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006399E6 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0063A014;  // 006399EB jz 0x0063A014
    Push(c, 0x810828u);  // 006399F1 push 0x810828
    Push(c, c.ecx);  // 006399F6 push ecx
    c.eax = c.esp;  // 006399F7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006399F9 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 006399FD mov [eax], edi
    CallAt(c, 0x00612200, 0x00639A04);  // 006399FF call 0x00612200
    c.esp = c.esp + 0x4u;  // 00639A04 add esp, 0x04
    Push(c, c.eax);  // 00639A07 push eax
    CallAt(c, 0x0011D7C0, 0x00639A0D);  // 00639A08 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639A0D add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00639A12 jnz 0x00639A3B
        Push(c, 0x810820u);  // 00639A14 push 0x810820
        Push(c, c.ecx);  // 00639A19 push ecx
        c.eax = c.esp;  // 00639A1A mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00639A1C mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 00639A20 mov [eax], edi
        CallAt(c, 0x00612200, 0x00639A27);  // 00639A22 call 0x00612200
        c.esp = c.esp + 0x4u;  // 00639A27 add esp, 0x04
        Push(c, c.eax);  // 00639A2A push eax
        CallAt(c, 0x0011D7C0, 0x00639A30);  // 00639A2B call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00639A30 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_00639B8E;  // 00639A35 jz 0x00639B8E
    }
    c.edx = c.esp + 0x70u;  // 00639A3B lea edx, [esp+0x70]
    Push(c, c.edx);  // 00639A3F push edx
    Push(c, c.ecx);  // 00639A40 push ecx
    c.eax = c.esp;  // 00639A41 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00639A43 mov [esp+0x24], esp
    Push(c, 0x6241A0u);  // 00639A47 push 0x6241A0
    Push(c, 0x0u);  // 00639A4C push 0x00
    Push(c, 0x0u);  // 00639A4E push 0x00
    Push(c, 0x0u);  // 00639A50 push 0x00
    Push(c, 0x0u);  // 00639A52 push 0x00
    W32(c.eax, c.edi);  // 00639A54 mov [eax], edi
    CallAt(c, 0x0045A680, 0x00639A5B);  // 00639A56 call 0x0045A680
    c.ecx = R32(0x921F04u);  // 00639A5B mov ecx, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 00639A61 add esp, 0x1C
    Push(c, 0x1u);  // 00639A64 push 0x01
    c.ecx = c.ecx + 0x97Cu;  // 00639A66 add ecx, 0x97C
    CallAt(c, 0x0045CDB0, 0x00639A71);  // 00639A6C call 0x0045CDB0
    c.ecx = R32(0x921F04u);  // 00639A71 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x4B0u;  // 00639A77 add ecx, 0x4B0
    Push(c, c.eax);  // 00639A7D push eax
    CallAt(c, 0x0011D600, 0x00639A83);  // 00639A7E call 0x0011D600
    c.ecx = R32(0x921F04u);  // 00639A83 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x97Cu;  // 00639A89 add ecx, 0x97C
    Push(c, 0x1u);  // 00639A8F push 0x01
    CallAt(c, 0x0045CDB0, 0x00639A96);  // 00639A91 call 0x0045CDB0
    c.ecx = R32(0x921F04u);  // 00639A96 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x358u;  // 00639A9C add ecx, 0x358
    Push(c, c.eax);  // 00639AA2 push eax
    CallAt(c, 0x0011D600, 0x00639AA8);  // 00639AA3 call 0x0011D600
    Push(c, c.ecx);  // 00639AA8 push ecx
    c.eax = c.esp;  // 00639AA9 mov eax, esp
    W32(c.eax, c.edi);  // 00639AAB mov [eax], edi
    W32(c.esp + 0x20u, c.esp);  // 00639AAD mov [esp+0x20], esp
    CallAt(c, 0x006126A0, 0x00639AB6);  // 00639AB1 call 0x006126A0
    c.esp = c.esp + 0x4u;  // 00639AB6 add esp, 0x04
    W8(c.eax, uint8_t(0x0u));  // 00639AB9 mov byte ptr [eax], 0x00
    c.eax = c.esp + 0x13u;  // 00639ABC lea eax, [esp+0x13]
    Push(c, c.eax);  // 00639AC0 push eax
    c.ecx = c.esp + 0x6Cu;  // 00639AC1 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00639AC5 push ecx
    c.edx = c.esp + 0x24u;  // 00639AC6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00639ACA push edx
    Push(c, c.ecx);  // 00639ACB push ecx
    c.eax = c.esp;  // 00639ACC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00639ACE mov [esp+0x28], esp
    Push(c, 0x1529C0u);  // 00639AD2 push 0x1529C0
    Push(c, 0x0u);  // 00639AD7 push 0x00
    Push(c, 0x0u);  // 00639AD9 push 0x00
    Push(c, 0x0u);  // 00639ADB push 0x00
    Push(c, 0x0u);  // 00639ADD push 0x00
    W8(c.esp + 0x37u, uint8_t(0x1u));  // 00639ADF mov byte ptr [esp+0x37], 0x01
    W32(c.esp + 0x40u, 0x2u);  // 00639AE4 mov dword ptr [esp+0x40], 0x02
    W32(c.eax, c.edi);  // 00639AEC mov [eax], edi
    CallAt(c, 0x0045ABB0, 0x00639AF3);  // 00639AEE call 0x0045ABB0
    c.esp = c.esp + 0x24u;  // 00639AF3 add esp, 0x24
    c.eax = c.esp + 0x64u;  // 00639AF6 lea eax, [esp+0x64]
    Push(c, c.eax);  // 00639AFA push eax
    Push(c, c.ecx);  // 00639AFB push ecx
    c.eax = c.esp;  // 00639AFC mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00639AFE mov [esp+0x24], esp
    Push(c, 0x6170F0u);  // 00639B02 push 0x6170F0
    Push(c, 0x0u);  // 00639B07 push 0x00
    Push(c, 0x0u);  // 00639B09 push 0x00
    Push(c, 0x0u);  // 00639B0B push 0x00
    Push(c, 0x0u);  // 00639B0D push 0x00
    W32(c.eax, c.edi);  // 00639B0F mov [eax], edi
    CallAt(c, 0x0045A920, 0x00639B16);  // 00639B11 call 0x0045A920
    LoadSS(c, 0, R32(0x83EBF8u));  // 00639B16 movss xmm0, dword ptr [0x0083EBF8]
    c.esp = c.esp + 0x1Cu;  // 00639B1E add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00639B21 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00639B25 push ecx
    c.edx = c.esp + 0x17u;  // 00639B26 lea edx, [esp+0x17]
    Push(c, c.edx);  // 00639B2A push edx
    Push(c, c.ecx);  // 00639B2B push ecx
    c.eax = c.esp;  // 00639B2C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00639B2E mov [esp+0x24], esp
    Push(c, 0x607220u);  // 00639B32 push 0x607220
    Push(c, 0x0u);  // 00639B37 push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00639B39 movss [esp+0x30], xmm0
    W8(c.esp + 0x27u, uint8_t(0x1u));  // 00639B3F mov byte ptr [esp+0x27], 0x01
    Push(c, 0x0u);  // 00639B44 push 0x00
    Push(c, 0x0u);  // 00639B46 push 0x00
    Push(c, 0x0u);  // 00639B48 push 0x00
    W32(c.eax, c.edi);  // 00639B4A mov [eax], edi
    CallAt(c, 0x004B0B70, 0x00639B51);  // 00639B4C call 0x004B0B70
    LoadSS(c, 0, R32(0x83EE48u));  // 00639B51 movss xmm0, dword ptr [0x0083EE48]
    c.esp = c.esp + 0x20u;  // 00639B59 add esp, 0x20
    c.eax = c.esp + 0x1Cu;  // 00639B5C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00639B60 push eax
    c.ecx = c.esp + 0x1Cu;  // 00639B61 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00639B65 push ecx
    Push(c, c.ecx);  // 00639B66 push ecx
    c.eax = c.esp;  // 00639B67 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00639B69 mov [esp+0x20], esp
    Push(c, 0x633830u);  // 00639B6D push 0x633830
    Push(c, 0x0u);  // 00639B72 push 0x00
    Push(c, 0x0u);  // 00639B74 push 0x00
    Push(c, 0x0u);  // 00639B76 push 0x00
    Push(c, 0x0u);  // 00639B78 push 0x00
    W32(c.eax, c.edi);  // 00639B7A mov [eax], edi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00639B7C movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.ebp);  // 00639B82 mov [esp+0x3C], ebp
    CallAt(c, 0x006604B0, 0x00639B8B);  // 00639B86 call 0x006604B0
    c.esp = c.esp + 0x20u;  // 00639B8B add esp, 0x20
loc_00639B8E:
    Push(c, 0x80E6CCu);  // 00639B8E push 0x80E6CC
    Push(c, c.ecx);  // 00639B93 push ecx
    c.eax = c.esp;  // 00639B94 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00639B96 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00639B9A mov [eax], edi
    CallAt(c, 0x00612200, 0x00639BA1);  // 00639B9C call 0x00612200
    c.esp = c.esp + 0x4u;  // 00639BA1 add esp, 0x04
    Push(c, c.eax);  // 00639BA4 push eax
    CallAt(c, 0x0011D7C0, 0x00639BAA);  // 00639BA5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639BAA add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00639BAF jz 0x00639CBF
        c.edx = c.esp + 0x70u;  // 00639BB5 lea edx, [esp+0x70]
        Push(c, c.edx);  // 00639BB9 push edx
        Push(c, c.ecx);  // 00639BBA push ecx
        c.eax = c.esp;  // 00639BBB mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00639BBD mov [esp+0x2C], esp
        Push(c, 0x6241A0u);  // 00639BC1 push 0x6241A0
        Push(c, 0x0u);  // 00639BC6 push 0x00
        Push(c, 0x0u);  // 00639BC8 push 0x00
        Push(c, 0x0u);  // 00639BCA push 0x00
        Push(c, 0x0u);  // 00639BCC push 0x00
        W32(c.eax, c.edi);  // 00639BCE mov [eax], edi
        CallAt(c, 0x0045A680, 0x00639BD5);  // 00639BD0 call 0x0045A680
        c.ecx = R32(0x921F04u);  // 00639BD5 mov ecx, [0x00921F04]
        c.esp = c.esp + 0x1Cu;  // 00639BDB add esp, 0x1C
        Push(c, 0x1u);  // 00639BDE push 0x01
        c.ecx = c.ecx + 0x97Cu;  // 00639BE0 add ecx, 0x97C
        CallAt(c, 0x0045CDB0, 0x00639BEB);  // 00639BE6 call 0x0045CDB0
        c.ecx = R32(0x921F04u);  // 00639BEB mov ecx, [0x00921F04]
        Push(c, c.eax);  // 00639BF1 push eax
        c.ecx = c.ecx + 0x4B0u;  // 00639BF2 add ecx, 0x4B0
        CallAt(c, 0x0011D600, 0x00639BFD);  // 00639BF8 call 0x0011D600
        Push(c, c.ecx);  // 00639BFD push ecx
        c.eax = c.esp;  // 00639BFE mov eax, esp
        W32(c.esp + 0x74u, c.esp);  // 00639C00 mov [esp+0x74], esp
        W32(c.eax, c.edi);  // 00639C04 mov [eax], edi
        CallAt(c, 0x006126A0, 0x00639C0B);  // 00639C06 call 0x006126A0
        c.esp = c.esp + 0x4u;  // 00639C0B add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 00639C0E mov byte ptr [eax], 0x00
        c.eax = c.esp + 0x70u;  // 00639C11 lea eax, [esp+0x70]
        Push(c, c.eax);  // 00639C15 push eax
        c.ecx = c.esp + 0x6Cu;  // 00639C16 lea ecx, [esp+0x6C]
        Push(c, c.ecx);  // 00639C1A push ecx
        c.edx = c.esp + 0x24u;  // 00639C1B lea edx, [esp+0x24]
        Push(c, c.edx);  // 00639C1F push edx
        Push(c, c.ecx);  // 00639C20 push ecx
        c.eax = c.esp;  // 00639C21 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 00639C23 mov [esp+0x34], esp
        Push(c, 0x1529C0u);  // 00639C27 push 0x1529C0
        Push(c, 0x0u);  // 00639C2C push 0x00
        Push(c, 0x0u);  // 00639C2E push 0x00
        Push(c, 0x0u);  // 00639C30 push 0x00
        Push(c, 0x0u);  // 00639C32 push 0x00
        W8(c.esp + 0x94u, uint8_t(0x1u));  // 00639C34 mov byte ptr [esp+0x94], 0x01
        W32(c.esp + 0x40u, 0x0u);  // 00639C3C mov dword ptr [esp+0x40], 0x00
        W32(c.eax, c.edi);  // 00639C44 mov [eax], edi
        CallAt(c, 0x0045ABB0, 0x00639C4B);  // 00639C46 call 0x0045ABB0
        c.esp = c.esp + 0x24u;  // 00639C4B add esp, 0x24
        c.eax = c.esp + 0x64u;  // 00639C4E lea eax, [esp+0x64]
        Push(c, c.eax);  // 00639C52 push eax
        Push(c, c.ecx);  // 00639C53 push ecx
        c.eax = c.esp;  // 00639C54 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 00639C56 mov [esp+0x78], esp
        Push(c, 0x6170F0u);  // 00639C5A push 0x6170F0
        Push(c, 0x0u);  // 00639C5F push 0x00
        Push(c, 0x0u);  // 00639C61 push 0x00
        Push(c, 0x0u);  // 00639C63 push 0x00
        Push(c, 0x0u);  // 00639C65 push 0x00
        W32(c.eax, c.edi);  // 00639C67 mov [eax], edi
        CallAt(c, 0x0045A920, 0x00639C6E);  // 00639C69 call 0x0045A920
        LoadSS(c, 0, R32(0x83EBF8u));  // 00639C6E movss xmm0, dword ptr [0x0083EBF8]
        c.esp = c.esp + 0x1Cu;  // 00639C76 add esp, 0x1C
        c.ecx = c.esp + 0x64u;  // 00639C79 lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 00639C7D push ecx
        c.edx = c.esp + 0x74u;  // 00639C7E lea edx, [esp+0x74]
        Push(c, c.edx);  // 00639C82 push edx
        Push(c, c.ecx);  // 00639C83 push ecx
        c.eax = c.esp;  // 00639C84 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 00639C86 mov [esp+0x30], esp
        Push(c, 0x607220u);  // 00639C8A push 0x607220
        Push(c, 0x0u);  // 00639C8F push 0x00
        Push(c, 0x0u);  // 00639C91 push 0x00
        Push(c, 0x0u);  // 00639C93 push 0x00
        Push(c, 0x0u);  // 00639C95 push 0x00
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00639C97 movss [esp+0x84], xmm0
        W8(c.esp + 0x90u, uint8_t(0x1u));  // 00639CA0 mov byte ptr [esp+0x90], 0x01
        W32(c.eax, c.edi);  // 00639CA8 mov [eax], edi
        CallAt(c, 0x004B0B70, 0x00639CAF);  // 00639CAA call 0x004B0B70
        LoadSS(c, 0, R32(0x83EE48u));  // 00639CAF movss xmm0, dword ptr [0x0083EE48]
        c.esp = c.esp + 0x20u;  // 00639CB7 add esp, 0x20
        goto loc_00639FDF;  // 00639CBA jmp 0x00639FDF
    }
    Push(c, 0x810830u);  // 00639CBF push 0x810830
    Push(c, c.ecx);  // 00639CC4 push ecx
    c.eax = c.esp;  // 00639CC5 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639CC7 mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639CCB mov [eax], edi
    CallAt(c, 0x00612200, 0x00639CD2);  // 00639CCD call 0x00612200
    c.esp = c.esp + 0x4u;  // 00639CD2 add esp, 0x04
    Push(c, c.eax);  // 00639CD5 push eax
    CallAt(c, 0x0011D7C0, 0x00639CDB);  // 00639CD6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639CDB add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00639CE0 jz 0x00639CEF
        W32(c.esp + 0x70u, 0x5u);  // 00639CE2 mov dword ptr [esp+0x70], 0x05
        goto loc_00639EE0;  // 00639CEA jmp 0x00639EE0
    }
    Push(c, 0x810814u);  // 00639CEF push 0x810814
    Push(c, c.ecx);  // 00639CF4 push ecx
    c.eax = c.esp;  // 00639CF5 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639CF7 mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639CFB mov [eax], edi
    CallAt(c, 0x00612200, 0x00639D02);  // 00639CFD call 0x00612200
    c.esp = c.esp + 0x4u;  // 00639D02 add esp, 0x04
    Push(c, c.eax);  // 00639D05 push eax
    CallAt(c, 0x0011D7C0, 0x00639D0B);  // 00639D06 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639D0B add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00639D10 jz 0x00639D67
        Push(c, 0x7F4E40u);  // 00639D12 push 0x7F4E40
        c.ecx = c.esp + 0x74u;  // 00639D17 lea ecx, [esp+0x74]
        CallAt(c, 0x0011EB50, 0x00639D20);  // 00639D1B call 0x0011EB50
        c.ecx = c.esp + 0x70u;  // 00639D20 lea ecx, [esp+0x70]
        Push(c, c.ecx);  // 00639D24 push ecx
        c.edx = c.esp + 0x28u;  // 00639D25 lea edx, [esp+0x28]
        Push(c, c.edx);  // 00639D29 push edx
        W8(c.esp + 0x54u, uint8_t(0x8u));  // 00639D2A mov byte ptr [esp+0x54], 0x08
        CallAt(c, 0x0011A3C0, 0x00639D34);  // 00639D2F call 0x0011A3C0
        c.esp = c.esp + 0x8u;  // 00639D34 add esp, 0x08
        c.ecx = c.esp + 0x70u;  // 00639D37 lea ecx, [esp+0x70]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00639D3B mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x00639D44);  // 00639D3F call 0x0011D640
        Push(c, c.ecx);  // 00639D44 push ecx
        c.eax = c.esp;  // 00639D45 mov eax, esp
        W32(c.esp + 0x74u, c.esp);  // 00639D47 mov [esp+0x74], esp
        Push(c, 0x604330u);  // 00639D4B push 0x604330
        Push(c, 0x0u);  // 00639D50 push 0x00
        Push(c, 0x0u);  // 00639D52 push 0x00
        Push(c, 0x0u);  // 00639D54 push 0x00
        Push(c, 0x0u);  // 00639D56 push 0x00
        W32(c.eax, c.edi);  // 00639D58 mov [eax], edi
        CallAt(c, 0x0011A910, 0x00639D5F);  // 00639D5A call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00639D5F add esp, 0x18
        goto loc_0063A014;  // 00639D62 jmp 0x0063A014
    }
    Push(c, 0x811B24u);  // 00639D67 push 0x811B24
    Push(c, c.ecx);  // 00639D6C push ecx
    c.eax = c.esp;  // 00639D6D mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639D6F mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639D73 mov [eax], edi
    CallAt(c, 0x00612200, 0x00639D7A);  // 00639D75 call 0x00612200
    c.esp = c.esp + 0x4u;  // 00639D7A add esp, 0x04
    Push(c, c.eax);  // 00639D7D push eax
    CallAt(c, 0x0011D7C0, 0x00639D83);  // 00639D7E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639D83 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00639D88 jz 0x00639DB1
        c.eax = R32(0x921F04u);  // 00639D8A mov eax, [0x00921F04]
        W32(c.eax + 0x9A0u, c.edi);  // 00639D8F mov [eax+0x9A0], edi
        c.ecx = R32(0x921F04u);  // 00639D95 mov ecx, [0x00921F04]
        c.ecx = c.ecx + 0x4u;  // 00639D9B add ecx, 0x04
        Push(c, 0x811B18u);  // 00639D9E push 0x811B18
        Push(c, c.ecx);  // 00639DA3 push ecx
        CallAt(c, 0x0011A780, 0x00639DA9);  // 00639DA4 call 0x0011A780
        c.esp = c.esp + 0x8u;  // 00639DA9 add esp, 0x08
        goto loc_0063A014;  // 00639DAC jmp 0x0063A014
    }
    Push(c, 0x811B04u);  // 00639DB1 push 0x811B04
    Push(c, c.ecx);  // 00639DB6 push ecx
    c.eax = c.esp;  // 00639DB7 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639DB9 mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639DBD mov [eax], edi
    CallAt(c, 0x00612200, 0x00639DC4);  // 00639DBF call 0x00612200
    c.esp = c.esp + 0x4u;  // 00639DC4 add esp, 0x04
    Push(c, c.eax);  // 00639DC7 push eax
    CallAt(c, 0x0011D7C0, 0x00639DCD);  // 00639DC8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639DCD add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00639F71;  // 00639DD2 jnz 0x00639F71
    Push(c, 0x811AF0u);  // 00639DD8 push 0x811AF0
    Push(c, c.ecx);  // 00639DDD push ecx
    c.eax = c.esp;  // 00639DDE mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639DE0 mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639DE4 mov [eax], edi
    CallAt(c, 0x00612200, 0x00639DEB);  // 00639DE6 call 0x00612200
    c.esp = c.esp + 0x4u;  // 00639DEB add esp, 0x04
    Push(c, c.eax);  // 00639DEE push eax
    CallAt(c, 0x0011D7C0, 0x00639DF4);  // 00639DEF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639DF4 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00639F71;  // 00639DF9 jnz 0x00639F71
    Push(c, 0x811ADCu);  // 00639DFF push 0x811ADC
    Push(c, c.ecx);  // 00639E04 push ecx
    c.eax = c.esp;  // 00639E05 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639E07 mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639E0B mov [eax], edi
    CallAt(c, 0x00612200, 0x00639E12);  // 00639E0D call 0x00612200
    c.esp = c.esp + 0x4u;  // 00639E12 add esp, 0x04
    Push(c, c.eax);  // 00639E15 push eax
    CallAt(c, 0x0011D7C0, 0x00639E1B);  // 00639E16 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639E1B add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00639EF7;  // 00639E20 jnz 0x00639EF7
    Push(c, 0x811AC8u);  // 00639E26 push 0x811AC8
    Push(c, c.ecx);  // 00639E2B push ecx
    c.eax = c.esp;  // 00639E2C mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639E2E mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639E32 mov [eax], edi
    CallAt(c, 0x00612200, 0x00639E39);  // 00639E34 call 0x00612200
    c.esp = c.esp + 0x4u;  // 00639E39 add esp, 0x04
    Push(c, c.eax);  // 00639E3C push eax
    CallAt(c, 0x0011D7C0, 0x00639E42);  // 00639E3D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639E42 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00639EF7;  // 00639E47 jnz 0x00639EF7
    Push(c, 0x8107ECu);  // 00639E4D push 0x8107EC
    Push(c, c.ecx);  // 00639E52 push ecx
    c.eax = c.esp;  // 00639E53 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639E55 mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639E59 mov [eax], edi
    CallAt(c, 0x00612200, 0x00639E60);  // 00639E5B call 0x00612200
    c.esp = c.esp + 0x4u;  // 00639E60 add esp, 0x04
    Push(c, c.eax);  // 00639E63 push eax
    CallAt(c, 0x0011D7C0, 0x00639E69);  // 00639E64 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00639E69 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0063A014;  // 00639E6E jz 0x0063A014
    c.ecx = R32(0x921F04u);  // 00639E74 mov ecx, [0x00921F04]
    Push(c, 0x4u);  // 00639E7A push 0x04
    c.ecx = c.ecx + 0x97Cu;  // 00639E7C add ecx, 0x97C
    CallAt(c, 0x0045CDB0, 0x00639E87);  // 00639E82 call 0x0045CDB0
    c.ecx = R32(0x921F04u);  // 00639E87 mov ecx, [0x00921F04]
    Push(c, c.eax);  // 00639E8D push eax
    c.ecx = c.ecx + 0x4B0u;  // 00639E8E add ecx, 0x4B0
    CallAt(c, 0x0011D600, 0x00639E99);  // 00639E94 call 0x0011D600
    c.ecx = R32(0x921F04u);  // 00639E99 mov ecx, [0x00921F04]
    Push(c, 0x4u);  // 00639E9F push 0x04
    c.ecx = c.ecx + 0x97Cu;  // 00639EA1 add ecx, 0x97C
    CallAt(c, 0x0045CDB0, 0x00639EAC);  // 00639EA7 call 0x0045CDB0
    c.ecx = R32(0x921F04u);  // 00639EAC mov ecx, [0x00921F04]
    Push(c, c.eax);  // 00639EB2 push eax
    c.ecx = c.ecx + 0x358u;  // 00639EB3 add ecx, 0x358
    CallAt(c, 0x0011D600, 0x00639EBE);  // 00639EB9 call 0x0011D600
    Push(c, c.ecx);  // 00639EBE push ecx
    c.eax = c.esp;  // 00639EBF mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 00639EC1 mov [esp+0x74], esp
    Push(c, c.ecx);  // 00639EC5 push ecx
    W32(c.eax, 0x4u);  // 00639EC6 mov dword ptr [eax], 0x04
    c.eax = c.esp;  // 00639ECC mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639ECE mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639ED2 mov [eax], edi
    CallAt(c, 0x001522E0, 0x00639ED9);  // 00639ED4 call 0x001522E0
    c.esp = c.esp + 0x8u;  // 00639ED9 add esp, 0x08
    W32(c.esp + 0x70u, c.ebx);  // 00639EDC mov [esp+0x70], ebx
loc_00639EE0:
    LoadSS(c, 0, R32(0x83EB68u));  // 00639EE0 movss xmm0, dword ptr [0x0083EB68]
    c.edx = c.esp + 0x70u;  // 00639EE8 lea edx, [esp+0x70]
    Push(c, c.edx);  // 00639EEC push edx
    c.eax = c.esp + 0x68u;  // 00639EED lea eax, [esp+0x68]
    Push(c, c.eax);  // 00639EF1 push eax
    goto loc_00639FED;  // 00639EF2 jmp 0x00639FED
loc_00639EF7:
    c.ecx = R32(0x921F04u);  // 00639EF7 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 00639EFD push ebx
    c.ecx = c.ecx + 0x97Cu;  // 00639EFE add ecx, 0x97C
    CallAt(c, 0x0045CDB0, 0x00639F09);  // 00639F04 call 0x0045CDB0
    c.ecx = R32(0x921F04u);  // 00639F09 mov ecx, [0x00921F04]
    Push(c, c.eax);  // 00639F0F push eax
    c.ecx = c.ecx + 0x4B0u;  // 00639F10 add ecx, 0x4B0
    CallAt(c, 0x0011D600, 0x00639F1B);  // 00639F16 call 0x0011D600
    c.ecx = R32(0x921F04u);  // 00639F1B mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 00639F21 push ebx
    c.ecx = c.ecx + 0x97Cu;  // 00639F22 add ecx, 0x97C
    CallAt(c, 0x0045CDB0, 0x00639F2D);  // 00639F28 call 0x0045CDB0
    c.ecx = R32(0x921F04u);  // 00639F2D mov ecx, [0x00921F04]
    Push(c, c.eax);  // 00639F33 push eax
    c.ecx = c.ecx + 0x358u;  // 00639F34 add ecx, 0x358
    CallAt(c, 0x0011D600, 0x00639F3F);  // 00639F3A call 0x0011D600
    Push(c, c.ecx);  // 00639F3F push ecx
    c.eax = c.esp;  // 00639F40 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 00639F42 mov [esp+0x74], esp
    Push(c, c.ecx);  // 00639F46 push ecx
    W32(c.eax, 0x6u);  // 00639F47 mov dword ptr [eax], 0x06
    c.eax = c.esp;  // 00639F4D mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639F4F mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639F53 mov [eax], edi
    CallAt(c, 0x001522E0, 0x00639F5A);  // 00639F55 call 0x001522E0
    LoadSS(c, 0, R32(0x83EB68u));  // 00639F5A movss xmm0, dword ptr [0x0083EB68]
    c.esp = c.esp + 0x8u;  // 00639F62 add esp, 0x08
    c.ecx = c.esp + 0x70u;  // 00639F65 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00639F69 push ecx
    c.edx = c.esp + 0x68u;  // 00639F6A lea edx, [esp+0x68]
    Push(c, c.edx);  // 00639F6E push edx
    goto loc_00639FE9;  // 00639F6F jmp 0x00639FE9
loc_00639F71:
    c.ecx = R32(0x921F04u);  // 00639F71 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 00639F77 push ebx
    c.ecx = c.ecx + 0x97Cu;  // 00639F78 add ecx, 0x97C
    CallAt(c, 0x0045CDB0, 0x00639F83);  // 00639F7E call 0x0045CDB0
    c.ecx = R32(0x921F04u);  // 00639F83 mov ecx, [0x00921F04]
    Push(c, c.eax);  // 00639F89 push eax
    c.ecx = c.ecx + 0x4B0u;  // 00639F8A add ecx, 0x4B0
    CallAt(c, 0x0011D600, 0x00639F95);  // 00639F90 call 0x0011D600
    c.ecx = R32(0x921F04u);  // 00639F95 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 00639F9B push ebx
    c.ecx = c.ecx + 0x97Cu;  // 00639F9C add ecx, 0x97C
    CallAt(c, 0x0045CDB0, 0x00639FA7);  // 00639FA2 call 0x0045CDB0
    c.ecx = R32(0x921F04u);  // 00639FA7 mov ecx, [0x00921F04]
    Push(c, c.eax);  // 00639FAD push eax
    c.ecx = c.ecx + 0x358u;  // 00639FAE add ecx, 0x358
    CallAt(c, 0x0011D600, 0x00639FB9);  // 00639FB4 call 0x0011D600
    Push(c, c.ecx);  // 00639FB9 push ecx
    c.eax = c.esp;  // 00639FBA mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 00639FBC mov [esp+0x74], esp
    Push(c, c.ecx);  // 00639FC0 push ecx
    W32(c.eax, 0x6u);  // 00639FC1 mov dword ptr [eax], 0x06
    c.eax = c.esp;  // 00639FC7 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00639FC9 mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 00639FCD mov [eax], edi
    CallAt(c, 0x001522E0, 0x00639FD4);  // 00639FCF call 0x001522E0
    LoadSS(c, 0, R32(0x83ED80u));  // 00639FD4 movss xmm0, dword ptr [0x0083ED80]
    c.esp = c.esp + 0x8u;  // 00639FDC add esp, 0x08
loc_00639FDF:
    c.eax = c.esp + 0x70u;  // 00639FDF lea eax, [esp+0x70]
    c.ecx = c.esp + 0x64u;  // 00639FE3 lea ecx, [esp+0x64]
    Push(c, c.eax);  // 00639FE7 push eax
    Push(c, c.ecx);  // 00639FE8 push ecx
loc_00639FE9:
    W32(c.esp + 0x78u, c.ebp);  // 00639FE9 mov [esp+0x78], ebp
loc_00639FED:
    Push(c, c.ecx);  // 00639FED push ecx
    c.eax = c.esp;  // 00639FEE mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00639FF0 mov [esp+0x30], esp
    Push(c, 0x633830u);  // 00639FF4 push 0x633830
    Push(c, 0x0u);  // 00639FF9 push 0x00
    Push(c, 0x0u);  // 00639FFB push 0x00
    Push(c, 0x0u);  // 00639FFD push 0x00
    Push(c, 0x0u);  // 00639FFF push 0x00
    W32(c.eax, c.edi);  // 0063A001 mov [eax], edi
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0063A003 movss [esp+0x84], xmm0
    CallAt(c, 0x006604B0, 0x0063A011);  // 0063A00C call 0x006604B0
    c.esp = c.esp + 0x20u;  // 0063A011 add esp, 0x20
loc_0063A014:
    c.edx = c.esp + 0x5Cu;  // 0063A014 lea edx, [esp+0x5C]
    Push(c, 0x811ABCu);  // 0063A018 push 0x811ABC
    Push(c, c.edx);  // 0063A01D push edx
    CallAt(c, 0x0011D7C0, 0x0063A023);  // 0063A01E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063A023 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063A028 jz 0x0063A107
        Push(c, 0x811AB0u);  // 0063A02E push 0x811AB0
        c.ecx = c.esp + 0x20u;  // 0063A033 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063A03C);  // 0063A037 call 0x0011EB50
        Push(c, 0x811AB0u);  // 0063A03C push 0x811AB0
        c.ecx = c.esp + 0x68u;  // 0063A041 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x9u));  // 0063A045 mov byte ptr [esp+0x50], 0x09
        CallAt(c, 0x0011EB50, 0x0063A04F);  // 0063A04A call 0x0011EB50
        Push(c, 0x811AA4u);  // 0063A04F push 0x811AA4
        c.ecx = c.esp + 0x74u;  // 0063A054 lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0xAu));  // 0063A058 mov byte ptr [esp+0x50], 0x0A
        CallAt(c, 0x0011EB50, 0x0063A062);  // 0063A05D call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063A062 xorps xmm0, xmm0
        c.eax = R32(0x921F04u);  // 0063A065 mov eax, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063A06A movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063A070 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063A076 movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063A07C movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063A082 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063A088 movss [esp+0x34], xmm0
        c.eax = R32(c.eax + 0x844u);  // 0063A08E mov eax, [eax+0x844]
        Push(c, c.eax);  // 0063A094 push eax
        c.ecx = c.esp + 0x3Cu;  // 0063A095 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0063A099 push ecx
        c.edx = c.esp + 0x34u;  // 0063A09A lea edx, [esp+0x34]
        Push(c, c.edx);  // 0063A09E push edx
        c.eax = c.esp + 0x28u;  // 0063A09F lea eax, [esp+0x28]
        Push(c, c.eax);  // 0063A0A3 push eax
        c.ecx = c.esp + 0x74u;  // 0063A0A4 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0063A0A8 push ecx
        c.edx = c.esp + 0x84u;  // 0063A0A9 lea edx, [esp+0x84]
        Push(c, c.edx);  // 0063A0B0 push edx
        W8(c.esp + 0x64u, uint8_t(0xBu));  // 0063A0B1 mov byte ptr [esp+0x64], 0x0B
        CallAt(c, R32(0x9222FCu), 0x0063A0BC);  // 0063A0B6 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063A0BC add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063A0BF lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063A0C3 mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 0063A0C5 mov byte ptr [esp+0x4C], 0x0A
        CallAt(c, 0x0011D640, 0x0063A0CF);  // 0063A0CA call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063A0CF lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x9u));  // 0063A0D3 mov byte ptr [esp+0x4C], 0x09
        CallAt(c, 0x0011D640, 0x0063A0DD);  // 0063A0D8 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063A0DD lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A0E1 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063A0EA);  // 0063A0E5 call 0x0011D640
        c.eax = c.esp + 0x78u;  // 0063A0EA lea eax, [esp+0x78]
        Push(c, c.eax);  // 0063A0EE push eax
        Push(c, c.ecx);  // 0063A0EF push ecx
        c.eax = c.esp;  // 0063A0F0 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063A0F2 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063A0F6 mov [eax], edi
        CallAt(c, 0x00612200, 0x0063A0FD);  // 0063A0F8 call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063A0FD add esp, 0x04
        c.ecx = c.eax;  // 0063A100 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063A107);  // 0063A102 call 0x0011D600
    }
    c.ecx = c.esp + 0x5Cu;  // 0063A107 lea ecx, [esp+0x5C]
    Push(c, 0x811A98u);  // 0063A10B push 0x811A98
    Push(c, c.ecx);  // 0063A110 push ecx
    CallAt(c, 0x0011D7C0, 0x0063A116);  // 0063A111 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063A116 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063A11B jz 0x0063A1FB
        Push(c, 0x80E9E0u);  // 0063A121 push 0x80E9E0
        c.ecx = c.esp + 0x20u;  // 0063A126 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063A12F);  // 0063A12A call 0x0011EB50
        Push(c, 0x80E9E0u);  // 0063A12F push 0x80E9E0
        c.ecx = c.esp + 0x68u;  // 0063A134 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0xCu));  // 0063A138 mov byte ptr [esp+0x50], 0x0C
        CallAt(c, 0x0011EB50, 0x0063A142);  // 0063A13D call 0x0011EB50
        Push(c, 0x811A84u);  // 0063A142 push 0x811A84
        c.ecx = c.esp + 0x74u;  // 0063A147 lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0xDu));  // 0063A14B mov byte ptr [esp+0x50], 0x0D
        CallAt(c, 0x0011EB50, 0x0063A155);  // 0063A150 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063A155 xorps xmm0, xmm0
        c.edx = R32(0x921F04u);  // 0063A158 mov edx, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063A15E movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063A164 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063A16A movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063A170 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063A176 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063A17C movss [esp+0x34], xmm0
        c.eax = R32(c.edx + 0x844u);  // 0063A182 mov eax, [edx+0x844]
        Push(c, c.eax);  // 0063A188 push eax
        c.eax = c.esp + 0x3Cu;  // 0063A189 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 0063A18D push eax
        c.ecx = c.esp + 0x34u;  // 0063A18E lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0063A192 push ecx
        c.edx = c.esp + 0x28u;  // 0063A193 lea edx, [esp+0x28]
        Push(c, c.edx);  // 0063A197 push edx
        c.eax = c.esp + 0x74u;  // 0063A198 lea eax, [esp+0x74]
        Push(c, c.eax);  // 0063A19C push eax
        c.ecx = c.esp + 0x84u;  // 0063A19D lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 0063A1A4 push ecx
        W8(c.esp + 0x64u, uint8_t(0xEu));  // 0063A1A5 mov byte ptr [esp+0x64], 0x0E
        CallAt(c, R32(0x9222FCu), 0x0063A1B0);  // 0063A1AA call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063A1B0 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063A1B3 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063A1B7 mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 0063A1B9 mov byte ptr [esp+0x4C], 0x0D
        CallAt(c, 0x0011D640, 0x0063A1C3);  // 0063A1BE call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063A1C3 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 0063A1C7 mov byte ptr [esp+0x4C], 0x0C
        CallAt(c, 0x0011D640, 0x0063A1D1);  // 0063A1CC call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063A1D1 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A1D5 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063A1DE);  // 0063A1D9 call 0x0011D640
        c.edx = c.esp + 0x78u;  // 0063A1DE lea edx, [esp+0x78]
        Push(c, c.edx);  // 0063A1E2 push edx
        Push(c, c.ecx);  // 0063A1E3 push ecx
        c.eax = c.esp;  // 0063A1E4 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063A1E6 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063A1EA mov [eax], edi
        CallAt(c, 0x00612200, 0x0063A1F1);  // 0063A1EC call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063A1F1 add esp, 0x04
        c.ecx = c.eax;  // 0063A1F4 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063A1FB);  // 0063A1F6 call 0x0011D600
    }
    c.eax = c.esp + 0x5Cu;  // 0063A1FB lea eax, [esp+0x5C]
    Push(c, 0x7F82A4u);  // 0063A1FF push 0x7F82A4
    Push(c, c.eax);  // 0063A204 push eax
    CallAt(c, 0x0011D7C0, 0x0063A20A);  // 0063A205 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063A20A add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063A20F jz 0x0063A2EF
        Push(c, 0x7F4948u);  // 0063A215 push 0x7F4948
        c.ecx = c.esp + 0x20u;  // 0063A21A lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063A223);  // 0063A21E call 0x0011EB50
        Push(c, 0x7F4948u);  // 0063A223 push 0x7F4948
        c.ecx = c.esp + 0x68u;  // 0063A228 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0xFu));  // 0063A22C mov byte ptr [esp+0x50], 0x0F
        CallAt(c, 0x0011EB50, 0x0063A236);  // 0063A231 call 0x0011EB50
        Push(c, 0x7F6618u);  // 0063A236 push 0x7F6618
        c.ecx = c.esp + 0x74u;  // 0063A23B lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x10u));  // 0063A23F mov byte ptr [esp+0x50], 0x10
        CallAt(c, 0x0011EB50, 0x0063A249);  // 0063A244 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063A249 xorps xmm0, xmm0
        c.ecx = R32(0x921F04u);  // 0063A24C mov ecx, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063A252 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063A258 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063A25E movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063A264 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063A26A movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063A270 movss [esp+0x34], xmm0
        c.eax = R32(c.ecx + 0x844u);  // 0063A276 mov eax, [ecx+0x844]
        Push(c, c.eax);  // 0063A27C push eax
        c.edx = c.esp + 0x3Cu;  // 0063A27D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0063A281 push edx
        c.eax = c.esp + 0x34u;  // 0063A282 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0063A286 push eax
        c.ecx = c.esp + 0x28u;  // 0063A287 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0063A28B push ecx
        c.edx = c.esp + 0x74u;  // 0063A28C lea edx, [esp+0x74]
        Push(c, c.edx);  // 0063A290 push edx
        c.eax = c.esp + 0x84u;  // 0063A291 lea eax, [esp+0x84]
        Push(c, c.eax);  // 0063A298 push eax
        W8(c.esp + 0x64u, uint8_t(0x11u));  // 0063A299 mov byte ptr [esp+0x64], 0x11
        CallAt(c, R32(0x9222FCu), 0x0063A2A4);  // 0063A29E call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063A2A4 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063A2A7 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063A2AB mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x10u));  // 0063A2AD mov byte ptr [esp+0x4C], 0x10
        CallAt(c, 0x0011D640, 0x0063A2B7);  // 0063A2B2 call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063A2B7 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0xFu));  // 0063A2BB mov byte ptr [esp+0x4C], 0x0F
        CallAt(c, 0x0011D640, 0x0063A2C5);  // 0063A2C0 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063A2C5 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A2C9 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063A2D2);  // 0063A2CD call 0x0011D640
        c.ecx = c.esp + 0x78u;  // 0063A2D2 lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 0063A2D6 push ecx
        Push(c, c.ecx);  // 0063A2D7 push ecx
        c.eax = c.esp;  // 0063A2D8 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063A2DA mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063A2DE mov [eax], edi
        CallAt(c, 0x00612200, 0x0063A2E5);  // 0063A2E0 call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063A2E5 add esp, 0x04
        c.ecx = c.eax;  // 0063A2E8 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063A2EF);  // 0063A2EA call 0x0011D600
    }
    c.edx = c.esp + 0x5Cu;  // 0063A2EF lea edx, [esp+0x5C]
    Push(c, 0x7F6638u);  // 0063A2F3 push 0x7F6638
    Push(c, c.edx);  // 0063A2F8 push edx
    CallAt(c, 0x0011D7C0, 0x0063A2FE);  // 0063A2F9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063A2FE add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063A303 jz 0x0063A3E2
        Push(c, 0x7F6638u);  // 0063A309 push 0x7F6638
        c.ecx = c.esp + 0x20u;  // 0063A30E lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063A317);  // 0063A312 call 0x0011EB50
        Push(c, 0x7F6638u);  // 0063A317 push 0x7F6638
        c.ecx = c.esp + 0x68u;  // 0063A31C lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x12u));  // 0063A320 mov byte ptr [esp+0x50], 0x12
        CallAt(c, 0x0011EB50, 0x0063A32A);  // 0063A325 call 0x0011EB50
        Push(c, 0x811A78u);  // 0063A32A push 0x811A78
        c.ecx = c.esp + 0x74u;  // 0063A32F lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x13u));  // 0063A333 mov byte ptr [esp+0x50], 0x13
        CallAt(c, 0x0011EB50, 0x0063A33D);  // 0063A338 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063A33D xorps xmm0, xmm0
        c.eax = R32(0x921F04u);  // 0063A340 mov eax, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063A345 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063A34B movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063A351 movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063A357 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063A35D movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063A363 movss [esp+0x34], xmm0
        c.eax = R32(c.eax + 0x844u);  // 0063A369 mov eax, [eax+0x844]
        Push(c, c.eax);  // 0063A36F push eax
        c.ecx = c.esp + 0x3Cu;  // 0063A370 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0063A374 push ecx
        c.edx = c.esp + 0x34u;  // 0063A375 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0063A379 push edx
        c.eax = c.esp + 0x28u;  // 0063A37A lea eax, [esp+0x28]
        Push(c, c.eax);  // 0063A37E push eax
        c.ecx = c.esp + 0x74u;  // 0063A37F lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0063A383 push ecx
        c.edx = c.esp + 0x84u;  // 0063A384 lea edx, [esp+0x84]
        Push(c, c.edx);  // 0063A38B push edx
        W8(c.esp + 0x64u, uint8_t(0x14u));  // 0063A38C mov byte ptr [esp+0x64], 0x14
        CallAt(c, R32(0x9222FCu), 0x0063A397);  // 0063A391 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063A397 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063A39A lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063A39E mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x13u));  // 0063A3A0 mov byte ptr [esp+0x4C], 0x13
        CallAt(c, 0x0011D640, 0x0063A3AA);  // 0063A3A5 call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063A3AA lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x12u));  // 0063A3AE mov byte ptr [esp+0x4C], 0x12
        CallAt(c, 0x0011D640, 0x0063A3B8);  // 0063A3B3 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063A3B8 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A3BC mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063A3C5);  // 0063A3C0 call 0x0011D640
        c.eax = c.esp + 0x78u;  // 0063A3C5 lea eax, [esp+0x78]
        Push(c, c.eax);  // 0063A3C9 push eax
        Push(c, c.ecx);  // 0063A3CA push ecx
        c.eax = c.esp;  // 0063A3CB mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063A3CD mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063A3D1 mov [eax], edi
        CallAt(c, 0x00612200, 0x0063A3D8);  // 0063A3D3 call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063A3D8 add esp, 0x04
        c.ecx = c.eax;  // 0063A3DB mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063A3E2);  // 0063A3DD call 0x0011D600
    }
    c.ecx = c.esp + 0x5Cu;  // 0063A3E2 lea ecx, [esp+0x5C]
    Push(c, 0x811A68u);  // 0063A3E6 push 0x811A68
    Push(c, c.ecx);  // 0063A3EB push ecx
    CallAt(c, 0x0011D7C0, 0x0063A3F1);  // 0063A3EC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063A3F1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063A3F6 jz 0x0063A4D6
        Push(c, 0x7F6638u);  // 0063A3FC push 0x7F6638
        c.ecx = c.esp + 0x20u;  // 0063A401 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063A40A);  // 0063A405 call 0x0011EB50
        Push(c, 0x7F6638u);  // 0063A40A push 0x7F6638
        c.ecx = c.esp + 0x68u;  // 0063A40F lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x15u));  // 0063A413 mov byte ptr [esp+0x50], 0x15
        CallAt(c, 0x0011EB50, 0x0063A41D);  // 0063A418 call 0x0011EB50
        Push(c, 0x811A58u);  // 0063A41D push 0x811A58
        c.ecx = c.esp + 0x74u;  // 0063A422 lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x16u));  // 0063A426 mov byte ptr [esp+0x50], 0x16
        CallAt(c, 0x0011EB50, 0x0063A430);  // 0063A42B call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063A430 xorps xmm0, xmm0
        c.edx = R32(0x921F04u);  // 0063A433 mov edx, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063A439 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063A43F movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063A445 movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063A44B movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063A451 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063A457 movss [esp+0x34], xmm0
        c.eax = R32(c.edx + 0x844u);  // 0063A45D mov eax, [edx+0x844]
        Push(c, c.eax);  // 0063A463 push eax
        c.eax = c.esp + 0x3Cu;  // 0063A464 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 0063A468 push eax
        c.ecx = c.esp + 0x34u;  // 0063A469 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0063A46D push ecx
        c.edx = c.esp + 0x28u;  // 0063A46E lea edx, [esp+0x28]
        Push(c, c.edx);  // 0063A472 push edx
        c.eax = c.esp + 0x74u;  // 0063A473 lea eax, [esp+0x74]
        Push(c, c.eax);  // 0063A477 push eax
        c.ecx = c.esp + 0x84u;  // 0063A478 lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 0063A47F push ecx
        W8(c.esp + 0x64u, uint8_t(0x17u));  // 0063A480 mov byte ptr [esp+0x64], 0x17
        CallAt(c, R32(0x9222FCu), 0x0063A48B);  // 0063A485 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063A48B add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063A48E lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063A492 mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x16u));  // 0063A494 mov byte ptr [esp+0x4C], 0x16
        CallAt(c, 0x0011D640, 0x0063A49E);  // 0063A499 call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063A49E lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x15u));  // 0063A4A2 mov byte ptr [esp+0x4C], 0x15
        CallAt(c, 0x0011D640, 0x0063A4AC);  // 0063A4A7 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063A4AC lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A4B0 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063A4B9);  // 0063A4B4 call 0x0011D640
        c.edx = c.esp + 0x78u;  // 0063A4B9 lea edx, [esp+0x78]
        Push(c, c.edx);  // 0063A4BD push edx
        Push(c, c.ecx);  // 0063A4BE push ecx
        c.eax = c.esp;  // 0063A4BF mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063A4C1 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063A4C5 mov [eax], edi
        CallAt(c, 0x00612200, 0x0063A4CC);  // 0063A4C7 call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063A4CC add esp, 0x04
        c.ecx = c.eax;  // 0063A4CF mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063A4D6);  // 0063A4D1 call 0x0011D600
    }
    c.eax = c.esp + 0x5Cu;  // 0063A4D6 lea eax, [esp+0x5C]
    Push(c, 0x80E9E0u);  // 0063A4DA push 0x80E9E0
    Push(c, c.eax);  // 0063A4DF push eax
    CallAt(c, 0x0011D7C0, 0x0063A4E5);  // 0063A4E0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063A4E5 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063A4EA jz 0x0063A5CA
        Push(c, 0x80E9E0u);  // 0063A4F0 push 0x80E9E0
        c.ecx = c.esp + 0x20u;  // 0063A4F5 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063A4FE);  // 0063A4F9 call 0x0011EB50
        Push(c, 0x80E9E0u);  // 0063A4FE push 0x80E9E0
        c.ecx = c.esp + 0x68u;  // 0063A503 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x18u));  // 0063A507 mov byte ptr [esp+0x50], 0x18
        CallAt(c, 0x0011EB50, 0x0063A511);  // 0063A50C call 0x0011EB50
        Push(c, 0x811A44u);  // 0063A511 push 0x811A44
        c.ecx = c.esp + 0x74u;  // 0063A516 lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x19u));  // 0063A51A mov byte ptr [esp+0x50], 0x19
        CallAt(c, 0x0011EB50, 0x0063A524);  // 0063A51F call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063A524 xorps xmm0, xmm0
        c.ecx = R32(0x921F04u);  // 0063A527 mov ecx, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063A52D movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063A533 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063A539 movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063A53F movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063A545 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063A54B movss [esp+0x34], xmm0
        c.eax = R32(c.ecx + 0x844u);  // 0063A551 mov eax, [ecx+0x844]
        Push(c, c.eax);  // 0063A557 push eax
        c.edx = c.esp + 0x3Cu;  // 0063A558 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0063A55C push edx
        c.eax = c.esp + 0x34u;  // 0063A55D lea eax, [esp+0x34]
        Push(c, c.eax);  // 0063A561 push eax
        c.ecx = c.esp + 0x28u;  // 0063A562 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0063A566 push ecx
        c.edx = c.esp + 0x74u;  // 0063A567 lea edx, [esp+0x74]
        Push(c, c.edx);  // 0063A56B push edx
        c.eax = c.esp + 0x84u;  // 0063A56C lea eax, [esp+0x84]
        Push(c, c.eax);  // 0063A573 push eax
        W8(c.esp + 0x64u, uint8_t(0x1Au));  // 0063A574 mov byte ptr [esp+0x64], 0x1A
        CallAt(c, R32(0x9222FCu), 0x0063A57F);  // 0063A579 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063A57F add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063A582 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063A586 mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x19u));  // 0063A588 mov byte ptr [esp+0x4C], 0x19
        CallAt(c, 0x0011D640, 0x0063A592);  // 0063A58D call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063A592 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x18u));  // 0063A596 mov byte ptr [esp+0x4C], 0x18
        CallAt(c, 0x0011D640, 0x0063A5A0);  // 0063A59B call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063A5A0 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A5A4 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063A5AD);  // 0063A5A8 call 0x0011D640
        c.ecx = c.esp + 0x78u;  // 0063A5AD lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 0063A5B1 push ecx
        Push(c, c.ecx);  // 0063A5B2 push ecx
        c.eax = c.esp;  // 0063A5B3 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063A5B5 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063A5B9 mov [eax], edi
        CallAt(c, 0x00612200, 0x0063A5C0);  // 0063A5BB call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063A5C0 add esp, 0x04
        c.ecx = c.eax;  // 0063A5C3 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063A5CA);  // 0063A5C5 call 0x0011D600
    }
    c.edx = c.esp + 0x5Cu;  // 0063A5CA lea edx, [esp+0x5C]
    Push(c, 0x811A38u);  // 0063A5CE push 0x811A38
    Push(c, c.edx);  // 0063A5D3 push edx
    CallAt(c, 0x0011D7C0, 0x0063A5D9);  // 0063A5D4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063A5D9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063A5DE jz 0x0063A6BD
        Push(c, 0x80E9E0u);  // 0063A5E4 push 0x80E9E0
        c.ecx = c.esp + 0x20u;  // 0063A5E9 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063A5F2);  // 0063A5ED call 0x0011EB50
        Push(c, 0x80E9E0u);  // 0063A5F2 push 0x80E9E0
        c.ecx = c.esp + 0x68u;  // 0063A5F7 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x1Bu));  // 0063A5FB mov byte ptr [esp+0x50], 0x1B
        CallAt(c, 0x0011EB50, 0x0063A605);  // 0063A600 call 0x0011EB50
        Push(c, 0x80E9C4u);  // 0063A605 push 0x80E9C4
        c.ecx = c.esp + 0x74u;  // 0063A60A lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x1Cu));  // 0063A60E mov byte ptr [esp+0x50], 0x1C
        CallAt(c, 0x0011EB50, 0x0063A618);  // 0063A613 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063A618 xorps xmm0, xmm0
        c.eax = R32(0x921F04u);  // 0063A61B mov eax, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063A620 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063A626 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063A62C movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063A632 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063A638 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063A63E movss [esp+0x34], xmm0
        c.eax = R32(c.eax + 0x844u);  // 0063A644 mov eax, [eax+0x844]
        Push(c, c.eax);  // 0063A64A push eax
        c.ecx = c.esp + 0x3Cu;  // 0063A64B lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0063A64F push ecx
        c.edx = c.esp + 0x34u;  // 0063A650 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0063A654 push edx
        c.eax = c.esp + 0x28u;  // 0063A655 lea eax, [esp+0x28]
        Push(c, c.eax);  // 0063A659 push eax
        c.ecx = c.esp + 0x74u;  // 0063A65A lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0063A65E push ecx
        c.edx = c.esp + 0x84u;  // 0063A65F lea edx, [esp+0x84]
        Push(c, c.edx);  // 0063A666 push edx
        W8(c.esp + 0x64u, uint8_t(0x1Du));  // 0063A667 mov byte ptr [esp+0x64], 0x1D
        CallAt(c, R32(0x9222FCu), 0x0063A672);  // 0063A66C call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063A672 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063A675 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063A679 mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x1Cu));  // 0063A67B mov byte ptr [esp+0x4C], 0x1C
        CallAt(c, 0x0011D640, 0x0063A685);  // 0063A680 call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063A685 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x1Bu));  // 0063A689 mov byte ptr [esp+0x4C], 0x1B
        CallAt(c, 0x0011D640, 0x0063A693);  // 0063A68E call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063A693 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A697 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063A6A0);  // 0063A69B call 0x0011D640
        c.eax = c.esp + 0x78u;  // 0063A6A0 lea eax, [esp+0x78]
        Push(c, c.eax);  // 0063A6A4 push eax
        Push(c, c.ecx);  // 0063A6A5 push ecx
        c.eax = c.esp;  // 0063A6A6 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063A6A8 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063A6AC mov [eax], edi
        CallAt(c, 0x00612200, 0x0063A6B3);  // 0063A6AE call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063A6B3 add esp, 0x04
        c.ecx = c.eax;  // 0063A6B6 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063A6BD);  // 0063A6B8 call 0x0011D600
    }
    c.ecx = c.esp + 0x5Cu;  // 0063A6BD lea ecx, [esp+0x5C]
    Push(c, 0x811A30u);  // 0063A6C1 push 0x811A30
    Push(c, c.ecx);  // 0063A6C6 push ecx
    CallAt(c, 0x0011D7C0, 0x0063A6CC);  // 0063A6C7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063A6CC add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0063A9C9;  // 0063A6D1 jz 0x0063A9C9
    Push(c, 0x80C828u);  // 0063A6D7 push 0x80C828
    c.ecx = c.esp + 0x20u;  // 0063A6DC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0063A6E5);  // 0063A6E0 call 0x0011EB50
    Push(c, 0x811A30u);  // 0063A6E5 push 0x811A30
    c.ecx = c.esp + 0x68u;  // 0063A6EA lea ecx, [esp+0x68]
    W8(c.esp + 0x50u, uint8_t(0x1Eu));  // 0063A6EE mov byte ptr [esp+0x50], 0x1E
    CallAt(c, 0x0011EB50, 0x0063A6F8);  // 0063A6F3 call 0x0011EB50
    Push(c, 0x80C808u);  // 0063A6F8 push 0x80C808
    c.ecx = c.esp + 0x74u;  // 0063A6FD lea ecx, [esp+0x74]
    W8(c.esp + 0x50u, uint8_t(0x1Fu));  // 0063A701 mov byte ptr [esp+0x50], 0x1F
    CallAt(c, 0x0011EB50, 0x0063A70B);  // 0063A706 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0063A70B xorps xmm0, xmm0
    c.edx = R32(0x921F04u);  // 0063A70E mov edx, [0x00921F04]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063A714 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063A71A movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063A720 movss [esp+0x40], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063A726 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063A72C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063A732 movss [esp+0x34], xmm0
    c.eax = R32(c.edx + 0x844u);  // 0063A738 mov eax, [edx+0x844]
    Push(c, c.eax);  // 0063A73E push eax
    c.eax = c.esp + 0x3Cu;  // 0063A73F lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0063A743 push eax
    c.ecx = c.esp + 0x34u;  // 0063A744 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0063A748 push ecx
    c.edx = c.esp + 0x28u;  // 0063A749 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0063A74D push edx
    c.eax = c.esp + 0x74u;  // 0063A74E lea eax, [esp+0x74]
    Push(c, c.eax);  // 0063A752 push eax
    c.ecx = c.esp + 0x84u;  // 0063A753 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0063A75A push ecx
    W8(c.esp + 0x64u, uint8_t(0x20u));  // 0063A75B mov byte ptr [esp+0x64], 0x20
    CallAt(c, R32(0x9222FCu), 0x0063A766);  // 0063A760 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0063A766 add esp, 0x18
    c.ecx = c.esp + 0x70u;  // 0063A769 lea ecx, [esp+0x70]
    c.edi = c.eax;  // 0063A76D mov edi, eax
    W8(c.esp + 0x4Cu, uint8_t(0x1Fu));  // 0063A76F mov byte ptr [esp+0x4C], 0x1F
    CallAt(c, 0x0011D640, 0x0063A779);  // 0063A774 call 0x0011D640
    c.ecx = c.esp + 0x64u;  // 0063A779 lea ecx, [esp+0x64]
    W8(c.esp + 0x4Cu, uint8_t(0x1Eu));  // 0063A77D mov byte ptr [esp+0x4C], 0x1E
    CallAt(c, 0x0011D640, 0x0063A787);  // 0063A782 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0063A787 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A78B mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0063A794);  // 0063A78F call 0x0011D640
    c.edx = c.esp + 0x78u;  // 0063A794 lea edx, [esp+0x78]
    Push(c, c.edx);  // 0063A798 push edx
    Push(c, c.ecx);  // 0063A799 push ecx
    c.eax = c.esp;  // 0063A79A mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 0063A79C mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 0063A7A0 mov [eax], edi
    CallAt(c, 0x00612200, 0x0063A7A7);  // 0063A7A2 call 0x00612200
    c.esp = c.esp + 0x4u;  // 0063A7A7 add esp, 0x04
    c.ecx = c.eax;  // 0063A7AA mov ecx, eax
    CallAt(c, 0x0011D600, 0x0063A7B1);  // 0063A7AC call 0x0011D600
    Push(c, 0x8107DCu);  // 0063A7B1 push 0x8107DC
    c.ecx = c.esp + 0x68u;  // 0063A7B6 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x0063A7BF);  // 0063A7BA call 0x0011EB50
    Push(c, c.eax);  // 0063A7BF push eax
    Push(c, c.ecx);  // 0063A7C0 push ecx
    c.eax = c.esp;  // 0063A7C1 mov eax, esp
    W8(c.esp + 0x54u, uint8_t(0x21u));  // 0063A7C3 mov byte ptr [esp+0x54], 0x21
    W32(c.esp + 0x78u, c.esp);  // 0063A7C8 mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 0063A7CC mov [eax], edi
    CallAt(c, 0x00612200, 0x0063A7D3);  // 0063A7CE call 0x00612200
    c.esp = c.esp + 0x4u;  // 0063A7D3 add esp, 0x04
    Push(c, c.eax);  // 0063A7D6 push eax
    CallAt(c, 0x0011D820, 0x0063A7DC);  // 0063A7D7 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0063A7DC add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 0063A7DF lea ecx, [esp+0x64]
    W8(c.esp + 0x70u, uint8_t((c.eax & 0xFF)));  // 0063A7E3 mov byte ptr [esp+0x70], al
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A7E7 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0063A7F0);  // 0063A7EB call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x70u)));  // 0063A7F0 mov al, byte ptr [esp+0x70]
    if ((c.eax & 0xFF) != 0) {  // 0063A7F6 jz 0x0063A837
        Push(c, 0x811A1Cu);  // 0063A7F8 push 0x811A1C
        c.ecx = c.esp + 0x74u;  // 0063A7FD lea ecx, [esp+0x74]
        CallAt(c, 0x0011EB50, 0x0063A806);  // 0063A801 call 0x0011EB50
        Push(c, c.eax);  // 0063A806 push eax
        Push(c, c.ecx);  // 0063A807 push ecx
        c.eax = c.esp;  // 0063A808 mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 0063A80A mov [esp+0x6C], esp
        Push(c, 0x62B210u);  // 0063A80E push 0x62B210
        Push(c, 0x0u);  // 0063A813 push 0x00
        Push(c, 0x0u);  // 0063A815 push 0x00
        Push(c, 0x0u);  // 0063A817 push 0x00
        Push(c, 0x0u);  // 0063A819 push 0x00
        W8(c.esp + 0x68u, uint8_t(0x22u));  // 0063A81B mov byte ptr [esp+0x68], 0x22
        W32(c.eax, c.edi);  // 0063A820 mov [eax], edi
        CallAt(c, 0x0045A7C0, 0x0063A827);  // 0063A822 call 0x0045A7C0
        c.esp = c.esp + 0x1Cu;  // 0063A827 add esp, 0x1C
        c.ecx = c.esp + 0x70u;  // 0063A82A lea ecx, [esp+0x70]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A82E mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063A837);  // 0063A832 call 0x0011D640
    }
    Push(c, 0x8107D0u);  // 0063A837 push 0x8107D0
    c.ecx = c.esp + 0x68u;  // 0063A83C lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x0063A845);  // 0063A840 call 0x0011EB50
    Push(c, c.eax);  // 0063A845 push eax
    Push(c, c.ecx);  // 0063A846 push ecx
    c.eax = c.esp;  // 0063A847 mov eax, esp
    W8(c.esp + 0x54u, uint8_t(0x23u));  // 0063A849 mov byte ptr [esp+0x54], 0x23
    W32(c.esp + 0x78u, c.esp);  // 0063A84E mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 0063A852 mov [eax], edi
    CallAt(c, 0x00612200, 0x0063A859);  // 0063A854 call 0x00612200
    c.esp = c.esp + 0x4u;  // 0063A859 add esp, 0x04
    Push(c, c.eax);  // 0063A85C push eax
    CallAt(c, 0x0011D820, 0x0063A862);  // 0063A85D call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0063A862 add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 0063A865 lea ecx, [esp+0x64]
    W8(c.esp + 0x70u, uint8_t((c.eax & 0xFF)));  // 0063A869 mov byte ptr [esp+0x70], al
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A86D mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0063A876);  // 0063A871 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x70u)));  // 0063A876 mov al, byte ptr [esp+0x70]
    if ((c.eax & 0xFF) != 0) {  // 0063A87C jz 0x0063A8BD
        Push(c, 0x811A04u);  // 0063A87E push 0x811A04
        c.ecx = c.esp + 0x74u;  // 0063A883 lea ecx, [esp+0x74]
        CallAt(c, 0x0011EB50, 0x0063A88C);  // 0063A887 call 0x0011EB50
        Push(c, c.eax);  // 0063A88C push eax
        Push(c, c.ecx);  // 0063A88D push ecx
        c.eax = c.esp;  // 0063A88E mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 0063A890 mov [esp+0x6C], esp
        Push(c, 0x62B210u);  // 0063A894 push 0x62B210
        Push(c, 0x0u);  // 0063A899 push 0x00
        Push(c, 0x0u);  // 0063A89B push 0x00
        Push(c, 0x0u);  // 0063A89D push 0x00
        Push(c, 0x0u);  // 0063A89F push 0x00
        W8(c.esp + 0x68u, uint8_t(0x24u));  // 0063A8A1 mov byte ptr [esp+0x68], 0x24
        W32(c.eax, c.edi);  // 0063A8A6 mov [eax], edi
        CallAt(c, 0x0045A7C0, 0x0063A8AD);  // 0063A8A8 call 0x0045A7C0
        c.esp = c.esp + 0x1Cu;  // 0063A8AD add esp, 0x1C
        c.ecx = c.esp + 0x70u;  // 0063A8B0 lea ecx, [esp+0x70]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A8B4 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063A8BD);  // 0063A8B8 call 0x0011D640
    }
    Push(c, 0x8107C4u);  // 0063A8BD push 0x8107C4
    c.ecx = c.esp + 0x68u;  // 0063A8C2 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x0063A8CB);  // 0063A8C6 call 0x0011EB50
    Push(c, c.eax);  // 0063A8CB push eax
    Push(c, c.ecx);  // 0063A8CC push ecx
    c.eax = c.esp;  // 0063A8CD mov eax, esp
    W8(c.esp + 0x54u, uint8_t(0x25u));  // 0063A8CF mov byte ptr [esp+0x54], 0x25
    W32(c.esp + 0x78u, c.esp);  // 0063A8D4 mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 0063A8D8 mov [eax], edi
    CallAt(c, 0x00612200, 0x0063A8DF);  // 0063A8DA call 0x00612200
    c.esp = c.esp + 0x4u;  // 0063A8DF add esp, 0x04
    Push(c, c.eax);  // 0063A8E2 push eax
    CallAt(c, 0x0011D820, 0x0063A8E8);  // 0063A8E3 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0063A8E8 add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 0063A8EB lea ecx, [esp+0x64]
    W8(c.esp + 0x70u, uint8_t((c.eax & 0xFF)));  // 0063A8EF mov byte ptr [esp+0x70], al
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A8F3 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0063A8FC);  // 0063A8F7 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x70u)));  // 0063A8FC mov al, byte ptr [esp+0x70]
    if ((c.eax & 0xFF) != 0) {  // 0063A902 jz 0x0063A943
        Push(c, 0x8119ECu);  // 0063A904 push 0x8119EC
        c.ecx = c.esp + 0x74u;  // 0063A909 lea ecx, [esp+0x74]
        CallAt(c, 0x0011EB50, 0x0063A912);  // 0063A90D call 0x0011EB50
        Push(c, c.eax);  // 0063A912 push eax
        Push(c, c.ecx);  // 0063A913 push ecx
        c.eax = c.esp;  // 0063A914 mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 0063A916 mov [esp+0x6C], esp
        Push(c, 0x62B210u);  // 0063A91A push 0x62B210
        Push(c, 0x0u);  // 0063A91F push 0x00
        Push(c, 0x0u);  // 0063A921 push 0x00
        Push(c, 0x0u);  // 0063A923 push 0x00
        Push(c, 0x0u);  // 0063A925 push 0x00
        W8(c.esp + 0x68u, uint8_t(0x26u));  // 0063A927 mov byte ptr [esp+0x68], 0x26
        W32(c.eax, c.edi);  // 0063A92C mov [eax], edi
        CallAt(c, 0x0045A7C0, 0x0063A933);  // 0063A92E call 0x0045A7C0
        c.esp = c.esp + 0x1Cu;  // 0063A933 add esp, 0x1C
        c.ecx = c.esp + 0x70u;  // 0063A936 lea ecx, [esp+0x70]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A93A mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063A943);  // 0063A93E call 0x0011D640
    }
    Push(c, 0x8107B8u);  // 0063A943 push 0x8107B8
    c.ecx = c.esp + 0x68u;  // 0063A948 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x0063A951);  // 0063A94C call 0x0011EB50
    Push(c, c.eax);  // 0063A951 push eax
    Push(c, c.ecx);  // 0063A952 push ecx
    c.eax = c.esp;  // 0063A953 mov eax, esp
    W8(c.esp + 0x54u, uint8_t(0x27u));  // 0063A955 mov byte ptr [esp+0x54], 0x27
    W32(c.esp + 0x78u, c.esp);  // 0063A95A mov [esp+0x78], esp
    W32(c.eax, c.edi);  // 0063A95E mov [eax], edi
    CallAt(c, 0x00612200, 0x0063A965);  // 0063A960 call 0x00612200
    c.esp = c.esp + 0x4u;  // 0063A965 add esp, 0x04
    Push(c, c.eax);  // 0063A968 push eax
    CallAt(c, 0x0011D820, 0x0063A96E);  // 0063A969 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0063A96E add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 0063A971 lea ecx, [esp+0x64]
    W8(c.esp + 0x70u, uint8_t((c.eax & 0xFF)));  // 0063A975 mov byte ptr [esp+0x70], al
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A979 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0063A982);  // 0063A97D call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x70u)));  // 0063A982 mov al, byte ptr [esp+0x70]
    if ((c.eax & 0xFF) == 0) goto loc_0063A9C9;  // 0063A988 jz 0x0063A9C9
    Push(c, 0x8119D4u);  // 0063A98A push 0x8119D4
    c.ecx = c.esp + 0x74u;  // 0063A98F lea ecx, [esp+0x74]
    CallAt(c, 0x0011EB50, 0x0063A998);  // 0063A993 call 0x0011EB50
    Push(c, c.eax);  // 0063A998 push eax
    Push(c, c.ecx);  // 0063A999 push ecx
    c.eax = c.esp;  // 0063A99A mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0063A99C mov [esp+0x6C], esp
    Push(c, 0x62B210u);  // 0063A9A0 push 0x62B210
    Push(c, 0x0u);  // 0063A9A5 push 0x00
    Push(c, 0x0u);  // 0063A9A7 push 0x00
    Push(c, 0x0u);  // 0063A9A9 push 0x00
    Push(c, 0x0u);  // 0063A9AB push 0x00
    W8(c.esp + 0x68u, uint8_t(0x28u));  // 0063A9AD mov byte ptr [esp+0x68], 0x28
    W32(c.eax, c.edi);  // 0063A9B2 mov [eax], edi
    CallAt(c, 0x0045A7C0, 0x0063A9B9);  // 0063A9B4 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0063A9B9 add esp, 0x1C
    c.ecx = c.esp + 0x70u;  // 0063A9BC lea ecx, [esp+0x70]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063A9C0 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0063A9C9);  // 0063A9C4 call 0x0011D640
loc_0063A9C9:
    c.eax = c.esp + 0x5Cu;  // 0063A9C9 lea eax, [esp+0x5C]
    Push(c, 0x8119C8u);  // 0063A9CD push 0x8119C8
    Push(c, c.eax);  // 0063A9D2 push eax
    CallAt(c, 0x0011D7C0, 0x0063A9D8);  // 0063A9D3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063A9D8 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063A9DD jz 0x0063ACF3
        Push(c, 0x8119B4u);  // 0063A9E3 push 0x8119B4
        c.ecx = c.esp + 0x20u;  // 0063A9E8 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063A9F1);  // 0063A9EC call 0x0011EB50
        Push(c, 0x811A30u);  // 0063A9F1 push 0x811A30
        c.ecx = c.esp + 0x68u;  // 0063A9F6 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x29u));  // 0063A9FA mov byte ptr [esp+0x50], 0x29
        CallAt(c, 0x0011EB50, 0x0063AA04);  // 0063A9FF call 0x0011EB50
        Push(c, 0x80C808u);  // 0063AA04 push 0x80C808
        c.ecx = c.esp + 0x74u;  // 0063AA09 lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x2Au));  // 0063AA0D mov byte ptr [esp+0x50], 0x2A
        CallAt(c, 0x0011EB50, 0x0063AA17);  // 0063AA12 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063AA17 xorps xmm0, xmm0
        c.ecx = R32(0x921F04u);  // 0063AA1A mov ecx, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063AA20 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063AA26 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063AA2C movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063AA32 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063AA38 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063AA3E movss [esp+0x34], xmm0
        c.eax = R32(c.ecx + 0x844u);  // 0063AA44 mov eax, [ecx+0x844]
        Push(c, c.eax);  // 0063AA4A push eax
        c.edx = c.esp + 0x3Cu;  // 0063AA4B lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0063AA4F push edx
        c.eax = c.esp + 0x34u;  // 0063AA50 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0063AA54 push eax
        c.ecx = c.esp + 0x28u;  // 0063AA55 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0063AA59 push ecx
        c.edx = c.esp + 0x74u;  // 0063AA5A lea edx, [esp+0x74]
        Push(c, c.edx);  // 0063AA5E push edx
        c.eax = c.esp + 0x84u;  // 0063AA5F lea eax, [esp+0x84]
        Push(c, c.eax);  // 0063AA66 push eax
        W8(c.esp + 0x64u, uint8_t(0x2Bu));  // 0063AA67 mov byte ptr [esp+0x64], 0x2B
        CallAt(c, R32(0x9222FCu), 0x0063AA72);  // 0063AA6C call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063AA72 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063AA75 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063AA79 mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x2Au));  // 0063AA7B mov byte ptr [esp+0x4C], 0x2A
        CallAt(c, 0x0011D640, 0x0063AA85);  // 0063AA80 call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063AA85 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x29u));  // 0063AA89 mov byte ptr [esp+0x4C], 0x29
        CallAt(c, 0x0011D640, 0x0063AA93);  // 0063AA8E call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063AA93 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063AA97 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063AAA0);  // 0063AA9B call 0x0011D640
        c.ecx = c.esp + 0x78u;  // 0063AAA0 lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 0063AAA4 push ecx
        Push(c, c.ecx);  // 0063AAA5 push ecx
        c.eax = c.esp;  // 0063AAA6 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063AAA8 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063AAAC mov [eax], edi
        CallAt(c, 0x00612200, 0x0063AAB3);  // 0063AAAE call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063AAB3 add esp, 0x04
        c.ecx = c.eax;  // 0063AAB6 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063AABD);  // 0063AAB8 call 0x0011D600
        Push(c, 0x8107DCu);  // 0063AABD push 0x8107DC
        c.ecx = c.esp + 0x68u;  // 0063AAC2 lea ecx, [esp+0x68]
        CallAt(c, 0x0011EB50, 0x0063AACB);  // 0063AAC6 call 0x0011EB50
        Push(c, c.eax);  // 0063AACB push eax
        Push(c, c.ecx);  // 0063AACC push ecx
        c.eax = c.esp;  // 0063AACD mov eax, esp
        W8(c.esp + 0x54u, uint8_t(0x2Cu));  // 0063AACF mov byte ptr [esp+0x54], 0x2C
        W32(c.esp + 0x78u, c.esp);  // 0063AAD4 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063AAD8 mov [eax], edi
        CallAt(c, 0x00612200, 0x0063AADF);  // 0063AADA call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063AADF add esp, 0x04
        Push(c, c.eax);  // 0063AAE2 push eax
        CallAt(c, 0x0011D820, 0x0063AAE8);  // 0063AAE3 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 0063AAE8 add esp, 0x08
        c.ecx = c.esp + 0x64u;  // 0063AAEB lea ecx, [esp+0x64]
        W8(c.esp + 0x70u, uint8_t((c.eax & 0xFF)));  // 0063AAEF mov byte ptr [esp+0x70], al
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063AAF3 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063AAFC);  // 0063AAF7 call 0x0011D640
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x70u)));  // 0063AAFC mov al, byte ptr [esp+0x70]
        if ((c.eax & 0xFF) != 0) {  // 0063AB02 jz 0x0063AB43
            Push(c, 0x811A1Cu);  // 0063AB04 push 0x811A1C
            c.ecx = c.esp + 0x74u;  // 0063AB09 lea ecx, [esp+0x74]
            CallAt(c, 0x0011EB50, 0x0063AB12);  // 0063AB0D call 0x0011EB50
            Push(c, c.eax);  // 0063AB12 push eax
            Push(c, c.ecx);  // 0063AB13 push ecx
            c.eax = c.esp;  // 0063AB14 mov eax, esp
            W32(c.esp + 0x6Cu, c.esp);  // 0063AB16 mov [esp+0x6C], esp
            Push(c, 0x62B210u);  // 0063AB1A push 0x62B210
            Push(c, 0x0u);  // 0063AB1F push 0x00
            Push(c, 0x0u);  // 0063AB21 push 0x00
            Push(c, 0x0u);  // 0063AB23 push 0x00
            Push(c, 0x0u);  // 0063AB25 push 0x00
            W8(c.esp + 0x68u, uint8_t(0x2Du));  // 0063AB27 mov byte ptr [esp+0x68], 0x2D
            W32(c.eax, c.edi);  // 0063AB2C mov [eax], edi
            CallAt(c, 0x0045A7C0, 0x0063AB33);  // 0063AB2E call 0x0045A7C0
            c.esp = c.esp + 0x1Cu;  // 0063AB33 add esp, 0x1C
            c.ecx = c.esp + 0x70u;  // 0063AB36 lea ecx, [esp+0x70]
            W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063AB3A mov byte ptr [esp+0x4C], bl
            CallAt(c, 0x0011D640, 0x0063AB43);  // 0063AB3E call 0x0011D640
        }
        Push(c, 0x8107D0u);  // 0063AB43 push 0x8107D0
        c.ecx = c.esp + 0x68u;  // 0063AB48 lea ecx, [esp+0x68]
        CallAt(c, 0x0011EB50, 0x0063AB51);  // 0063AB4C call 0x0011EB50
        Push(c, c.eax);  // 0063AB51 push eax
        Push(c, c.ecx);  // 0063AB52 push ecx
        c.eax = c.esp;  // 0063AB53 mov eax, esp
        W8(c.esp + 0x54u, uint8_t(0x2Eu));  // 0063AB55 mov byte ptr [esp+0x54], 0x2E
        W32(c.esp + 0x78u, c.esp);  // 0063AB5A mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063AB5E mov [eax], edi
        CallAt(c, 0x00612200, 0x0063AB65);  // 0063AB60 call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063AB65 add esp, 0x04
        Push(c, c.eax);  // 0063AB68 push eax
        CallAt(c, 0x0011D820, 0x0063AB6E);  // 0063AB69 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 0063AB6E add esp, 0x08
        c.ecx = c.esp + 0x64u;  // 0063AB71 lea ecx, [esp+0x64]
        W8(c.esp + 0x70u, uint8_t((c.eax & 0xFF)));  // 0063AB75 mov byte ptr [esp+0x70], al
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063AB79 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063AB82);  // 0063AB7D call 0x0011D640
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x70u)));  // 0063AB82 mov al, byte ptr [esp+0x70]
        if ((c.eax & 0xFF) != 0) {  // 0063AB88 jz 0x0063ABC9
            Push(c, 0x811A04u);  // 0063AB8A push 0x811A04
            c.ecx = c.esp + 0x74u;  // 0063AB8F lea ecx, [esp+0x74]
            CallAt(c, 0x0011EB50, 0x0063AB98);  // 0063AB93 call 0x0011EB50
            Push(c, c.eax);  // 0063AB98 push eax
            Push(c, c.ecx);  // 0063AB99 push ecx
            c.eax = c.esp;  // 0063AB9A mov eax, esp
            W32(c.esp + 0x6Cu, c.esp);  // 0063AB9C mov [esp+0x6C], esp
            Push(c, 0x62B210u);  // 0063ABA0 push 0x62B210
            Push(c, 0x0u);  // 0063ABA5 push 0x00
            Push(c, 0x0u);  // 0063ABA7 push 0x00
            Push(c, 0x0u);  // 0063ABA9 push 0x00
            Push(c, 0x0u);  // 0063ABAB push 0x00
            W8(c.esp + 0x68u, uint8_t(0x2Fu));  // 0063ABAD mov byte ptr [esp+0x68], 0x2F
            W32(c.eax, c.edi);  // 0063ABB2 mov [eax], edi
            CallAt(c, 0x0045A7C0, 0x0063ABB9);  // 0063ABB4 call 0x0045A7C0
            c.esp = c.esp + 0x1Cu;  // 0063ABB9 add esp, 0x1C
            c.ecx = c.esp + 0x70u;  // 0063ABBC lea ecx, [esp+0x70]
            W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063ABC0 mov byte ptr [esp+0x4C], bl
            CallAt(c, 0x0011D640, 0x0063ABC9);  // 0063ABC4 call 0x0011D640
        }
        Push(c, 0x8107C4u);  // 0063ABC9 push 0x8107C4
        c.ecx = c.esp + 0x68u;  // 0063ABCE lea ecx, [esp+0x68]
        CallAt(c, 0x0011EB50, 0x0063ABD7);  // 0063ABD2 call 0x0011EB50
        Push(c, c.eax);  // 0063ABD7 push eax
        Push(c, c.ecx);  // 0063ABD8 push ecx
        c.eax = c.esp;  // 0063ABD9 mov eax, esp
        W8(c.esp + 0x54u, uint8_t(0x30u));  // 0063ABDB mov byte ptr [esp+0x54], 0x30
        W32(c.esp + 0x78u, c.esp);  // 0063ABE0 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063ABE4 mov [eax], edi
        CallAt(c, 0x00612200, 0x0063ABEB);  // 0063ABE6 call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063ABEB add esp, 0x04
        Push(c, c.eax);  // 0063ABEE push eax
        CallAt(c, 0x0011D820, 0x0063ABF4);  // 0063ABEF call 0x0011D820
        c.esp = c.esp + 0x8u;  // 0063ABF4 add esp, 0x08
        c.ecx = c.esp + 0x64u;  // 0063ABF7 lea ecx, [esp+0x64]
        W8(c.esp + 0x70u, uint8_t((c.eax & 0xFF)));  // 0063ABFB mov byte ptr [esp+0x70], al
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063ABFF mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063AC08);  // 0063AC03 call 0x0011D640
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x70u)));  // 0063AC08 mov al, byte ptr [esp+0x70]
        if ((c.eax & 0xFF) != 0) {  // 0063AC0E jz 0x0063AC4F
            Push(c, 0x8119ECu);  // 0063AC10 push 0x8119EC
            c.ecx = c.esp + 0x74u;  // 0063AC15 lea ecx, [esp+0x74]
            CallAt(c, 0x0011EB50, 0x0063AC1E);  // 0063AC19 call 0x0011EB50
            Push(c, c.eax);  // 0063AC1E push eax
            Push(c, c.ecx);  // 0063AC1F push ecx
            c.eax = c.esp;  // 0063AC20 mov eax, esp
            W32(c.esp + 0x6Cu, c.esp);  // 0063AC22 mov [esp+0x6C], esp
            Push(c, 0x62B210u);  // 0063AC26 push 0x62B210
            Push(c, 0x0u);  // 0063AC2B push 0x00
            Push(c, 0x0u);  // 0063AC2D push 0x00
            Push(c, 0x0u);  // 0063AC2F push 0x00
            Push(c, 0x0u);  // 0063AC31 push 0x00
            W8(c.esp + 0x68u, uint8_t(0x31u));  // 0063AC33 mov byte ptr [esp+0x68], 0x31
            W32(c.eax, c.edi);  // 0063AC38 mov [eax], edi
            CallAt(c, 0x0045A7C0, 0x0063AC3F);  // 0063AC3A call 0x0045A7C0
            c.esp = c.esp + 0x1Cu;  // 0063AC3F add esp, 0x1C
            c.ecx = c.esp + 0x70u;  // 0063AC42 lea ecx, [esp+0x70]
            W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063AC46 mov byte ptr [esp+0x4C], bl
            CallAt(c, 0x0011D640, 0x0063AC4F);  // 0063AC4A call 0x0011D640
        }
        Push(c, 0x8107B8u);  // 0063AC4F push 0x8107B8
        c.ecx = c.esp + 0x68u;  // 0063AC54 lea ecx, [esp+0x68]
        CallAt(c, 0x0011EB50, 0x0063AC5D);  // 0063AC58 call 0x0011EB50
        Push(c, c.eax);  // 0063AC5D push eax
        Push(c, c.ecx);  // 0063AC5E push ecx
        c.eax = c.esp;  // 0063AC5F mov eax, esp
        W8(c.esp + 0x54u, uint8_t(0x32u));  // 0063AC61 mov byte ptr [esp+0x54], 0x32
        W32(c.esp + 0x78u, c.esp);  // 0063AC66 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063AC6A mov [eax], edi
        CallAt(c, 0x00612200, 0x0063AC71);  // 0063AC6C call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063AC71 add esp, 0x04
        Push(c, c.eax);  // 0063AC74 push eax
        CallAt(c, 0x0011D820, 0x0063AC7A);  // 0063AC75 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 0063AC7A add esp, 0x08
        c.ecx = c.esp + 0x64u;  // 0063AC7D lea ecx, [esp+0x64]
        W8(c.esp + 0x70u, uint8_t((c.eax & 0xFF)));  // 0063AC81 mov byte ptr [esp+0x70], al
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063AC85 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063AC8E);  // 0063AC89 call 0x0011D640
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x70u)));  // 0063AC8E mov al, byte ptr [esp+0x70]
        if ((c.eax & 0xFF) != 0) {  // 0063AC94 jz 0x0063ACD5
            Push(c, 0x8119D4u);  // 0063AC96 push 0x8119D4
            c.ecx = c.esp + 0x74u;  // 0063AC9B lea ecx, [esp+0x74]
            CallAt(c, 0x0011EB50, 0x0063ACA4);  // 0063AC9F call 0x0011EB50
            Push(c, c.eax);  // 0063ACA4 push eax
            Push(c, c.ecx);  // 0063ACA5 push ecx
            c.eax = c.esp;  // 0063ACA6 mov eax, esp
            W32(c.esp + 0x6Cu, c.esp);  // 0063ACA8 mov [esp+0x6C], esp
            Push(c, 0x62B210u);  // 0063ACAC push 0x62B210
            Push(c, 0x0u);  // 0063ACB1 push 0x00
            Push(c, 0x0u);  // 0063ACB3 push 0x00
            Push(c, 0x0u);  // 0063ACB5 push 0x00
            Push(c, 0x0u);  // 0063ACB7 push 0x00
            W8(c.esp + 0x68u, uint8_t(0x33u));  // 0063ACB9 mov byte ptr [esp+0x68], 0x33
            W32(c.eax, c.edi);  // 0063ACBE mov [eax], edi
            CallAt(c, 0x0045A7C0, 0x0063ACC5);  // 0063ACC0 call 0x0045A7C0
            c.esp = c.esp + 0x1Cu;  // 0063ACC5 add esp, 0x1C
            c.ecx = c.esp + 0x70u;  // 0063ACC8 lea ecx, [esp+0x70]
            W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063ACCC mov byte ptr [esp+0x4C], bl
            CallAt(c, 0x0011D640, 0x0063ACD5);  // 0063ACD0 call 0x0011D640
        }
        Push(c, c.ecx);  // 0063ACD5 push ecx
        c.eax = c.esp;  // 0063ACD6 mov eax, esp
        W32(c.esp + 0x74u, c.esp);  // 0063ACD8 mov [esp+0x74], esp
        Push(c, 0x60F0A0u);  // 0063ACDC push 0x60F0A0
        Push(c, 0x0u);  // 0063ACE1 push 0x00
        Push(c, 0x0u);  // 0063ACE3 push 0x00
        Push(c, 0x0u);  // 0063ACE5 push 0x00
        Push(c, 0x0u);  // 0063ACE7 push 0x00
        W32(c.eax, c.edi);  // 0063ACE9 mov [eax], edi
        CallAt(c, 0x0011A910, 0x0063ACF0);  // 0063ACEB call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0063ACF0 add esp, 0x18
    }
    c.edx = c.esp + 0x5Cu;  // 0063ACF3 lea edx, [esp+0x5C]
    Push(c, 0x80E9E8u);  // 0063ACF7 push 0x80E9E8
    Push(c, c.edx);  // 0063ACFC push edx
    CallAt(c, 0x0011D7C0, 0x0063AD02);  // 0063ACFD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063AD02 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063AD07 jz 0x0063ADE6
        Push(c, 0x7FECD8u);  // 0063AD0D push 0x7FECD8
        c.ecx = c.esp + 0x20u;  // 0063AD12 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063AD1B);  // 0063AD16 call 0x0011EB50
        Push(c, 0x80E9E8u);  // 0063AD1B push 0x80E9E8
        c.ecx = c.esp + 0x68u;  // 0063AD20 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x34u));  // 0063AD24 mov byte ptr [esp+0x50], 0x34
        CallAt(c, 0x0011EB50, 0x0063AD2E);  // 0063AD29 call 0x0011EB50
        Push(c, 0x7FECC0u);  // 0063AD2E push 0x7FECC0
        c.ecx = c.esp + 0x74u;  // 0063AD33 lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x35u));  // 0063AD37 mov byte ptr [esp+0x50], 0x35
        CallAt(c, 0x0011EB50, 0x0063AD41);  // 0063AD3C call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063AD41 xorps xmm0, xmm0
        c.eax = R32(0x921F04u);  // 0063AD44 mov eax, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063AD49 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063AD4F movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063AD55 movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063AD5B movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063AD61 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063AD67 movss [esp+0x34], xmm0
        c.eax = R32(c.eax + 0x844u);  // 0063AD6D mov eax, [eax+0x844]
        Push(c, c.eax);  // 0063AD73 push eax
        c.ecx = c.esp + 0x3Cu;  // 0063AD74 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0063AD78 push ecx
        c.edx = c.esp + 0x34u;  // 0063AD79 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0063AD7D push edx
        c.eax = c.esp + 0x28u;  // 0063AD7E lea eax, [esp+0x28]
        Push(c, c.eax);  // 0063AD82 push eax
        c.ecx = c.esp + 0x74u;  // 0063AD83 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0063AD87 push ecx
        c.edx = c.esp + 0x84u;  // 0063AD88 lea edx, [esp+0x84]
        Push(c, c.edx);  // 0063AD8F push edx
        W8(c.esp + 0x64u, uint8_t(0x36u));  // 0063AD90 mov byte ptr [esp+0x64], 0x36
        CallAt(c, R32(0x9222FCu), 0x0063AD9B);  // 0063AD95 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063AD9B add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063AD9E lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063ADA2 mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x35u));  // 0063ADA4 mov byte ptr [esp+0x4C], 0x35
        CallAt(c, 0x0011D640, 0x0063ADAE);  // 0063ADA9 call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063ADAE lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x34u));  // 0063ADB2 mov byte ptr [esp+0x4C], 0x34
        CallAt(c, 0x0011D640, 0x0063ADBC);  // 0063ADB7 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063ADBC lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063ADC0 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063ADC9);  // 0063ADC4 call 0x0011D640
        c.eax = c.esp + 0x78u;  // 0063ADC9 lea eax, [esp+0x78]
        Push(c, c.eax);  // 0063ADCD push eax
        Push(c, c.ecx);  // 0063ADCE push ecx
        c.eax = c.esp;  // 0063ADCF mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063ADD1 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063ADD5 mov [eax], edi
        CallAt(c, 0x00612200, 0x0063ADDC);  // 0063ADD7 call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063ADDC add esp, 0x04
        c.ecx = c.eax;  // 0063ADDF mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063ADE6);  // 0063ADE1 call 0x0011D600
    }
    c.ecx = c.esp + 0x5Cu;  // 0063ADE6 lea ecx, [esp+0x5C]
    Push(c, 0x8119A4u);  // 0063ADEA push 0x8119A4
    Push(c, c.ecx);  // 0063ADEF push ecx
    CallAt(c, 0x0011D7C0, 0x0063ADF5);  // 0063ADF0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063ADF5 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063ADFA jz 0x0063AEDA
        Push(c, 0x7F6638u);  // 0063AE00 push 0x7F6638
        c.ecx = c.esp + 0x20u;  // 0063AE05 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063AE0E);  // 0063AE09 call 0x0011EB50
        Push(c, 0x7F6638u);  // 0063AE0E push 0x7F6638
        c.ecx = c.esp + 0x68u;  // 0063AE13 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x37u));  // 0063AE17 mov byte ptr [esp+0x50], 0x37
        CallAt(c, 0x0011EB50, 0x0063AE21);  // 0063AE1C call 0x0011EB50
        Push(c, 0x811A78u);  // 0063AE21 push 0x811A78
        c.ecx = c.esp + 0x74u;  // 0063AE26 lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x38u));  // 0063AE2A mov byte ptr [esp+0x50], 0x38
        CallAt(c, 0x0011EB50, 0x0063AE34);  // 0063AE2F call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063AE34 xorps xmm0, xmm0
        c.edx = R32(0x921F04u);  // 0063AE37 mov edx, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063AE3D movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063AE43 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063AE49 movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063AE4F movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063AE55 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063AE5B movss [esp+0x34], xmm0
        c.eax = R32(c.edx + 0x844u);  // 0063AE61 mov eax, [edx+0x844]
        Push(c, c.eax);  // 0063AE67 push eax
        c.eax = c.esp + 0x3Cu;  // 0063AE68 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 0063AE6C push eax
        c.ecx = c.esp + 0x34u;  // 0063AE6D lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0063AE71 push ecx
        c.edx = c.esp + 0x28u;  // 0063AE72 lea edx, [esp+0x28]
        Push(c, c.edx);  // 0063AE76 push edx
        c.eax = c.esp + 0x74u;  // 0063AE77 lea eax, [esp+0x74]
        Push(c, c.eax);  // 0063AE7B push eax
        c.ecx = c.esp + 0x84u;  // 0063AE7C lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 0063AE83 push ecx
        W8(c.esp + 0x64u, uint8_t(0x39u));  // 0063AE84 mov byte ptr [esp+0x64], 0x39
        CallAt(c, R32(0x9222FCu), 0x0063AE8F);  // 0063AE89 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063AE8F add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063AE92 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063AE96 mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x38u));  // 0063AE98 mov byte ptr [esp+0x4C], 0x38
        CallAt(c, 0x0011D640, 0x0063AEA2);  // 0063AE9D call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063AEA2 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x37u));  // 0063AEA6 mov byte ptr [esp+0x4C], 0x37
        CallAt(c, 0x0011D640, 0x0063AEB0);  // 0063AEAB call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063AEB0 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063AEB4 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063AEBD);  // 0063AEB8 call 0x0011D640
        c.edx = c.esp + 0x78u;  // 0063AEBD lea edx, [esp+0x78]
        Push(c, c.edx);  // 0063AEC1 push edx
        Push(c, c.ecx);  // 0063AEC2 push ecx
        c.eax = c.esp;  // 0063AEC3 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063AEC5 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063AEC9 mov [eax], edi
        CallAt(c, 0x00612200, 0x0063AED0);  // 0063AECB call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063AED0 add esp, 0x04
        c.ecx = c.eax;  // 0063AED3 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063AEDA);  // 0063AED5 call 0x0011D600
    }
    c.eax = c.esp + 0x5Cu;  // 0063AEDA lea eax, [esp+0x5C]
    Push(c, 0x811994u);  // 0063AEDE push 0x811994
    Push(c, c.eax);  // 0063AEE3 push eax
    CallAt(c, 0x0011D7C0, 0x0063AEE9);  // 0063AEE4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063AEE9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063AEEE jz 0x0063AFCE
        Push(c, 0x7F6638u);  // 0063AEF4 push 0x7F6638
        c.ecx = c.esp + 0x20u;  // 0063AEF9 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063AF02);  // 0063AEFD call 0x0011EB50
        Push(c, 0x7F6638u);  // 0063AF02 push 0x7F6638
        c.ecx = c.esp + 0x68u;  // 0063AF07 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x3Au));  // 0063AF0B mov byte ptr [esp+0x50], 0x3A
        CallAt(c, 0x0011EB50, 0x0063AF15);  // 0063AF10 call 0x0011EB50
        Push(c, 0x811A78u);  // 0063AF15 push 0x811A78
        c.ecx = c.esp + 0x74u;  // 0063AF1A lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x3Bu));  // 0063AF1E mov byte ptr [esp+0x50], 0x3B
        CallAt(c, 0x0011EB50, 0x0063AF28);  // 0063AF23 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063AF28 xorps xmm0, xmm0
        c.ecx = R32(0x921F04u);  // 0063AF2B mov ecx, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063AF31 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063AF37 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063AF3D movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063AF43 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063AF49 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063AF4F movss [esp+0x34], xmm0
        c.eax = R32(c.ecx + 0x844u);  // 0063AF55 mov eax, [ecx+0x844]
        Push(c, c.eax);  // 0063AF5B push eax
        c.edx = c.esp + 0x3Cu;  // 0063AF5C lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0063AF60 push edx
        c.eax = c.esp + 0x34u;  // 0063AF61 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0063AF65 push eax
        c.ecx = c.esp + 0x28u;  // 0063AF66 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0063AF6A push ecx
        c.edx = c.esp + 0x74u;  // 0063AF6B lea edx, [esp+0x74]
        Push(c, c.edx);  // 0063AF6F push edx
        c.eax = c.esp + 0x84u;  // 0063AF70 lea eax, [esp+0x84]
        Push(c, c.eax);  // 0063AF77 push eax
        W8(c.esp + 0x64u, uint8_t(0x3Cu));  // 0063AF78 mov byte ptr [esp+0x64], 0x3C
        CallAt(c, R32(0x9222FCu), 0x0063AF83);  // 0063AF7D call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063AF83 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063AF86 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063AF8A mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x3Bu));  // 0063AF8C mov byte ptr [esp+0x4C], 0x3B
        CallAt(c, 0x0011D640, 0x0063AF96);  // 0063AF91 call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063AF96 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x3Au));  // 0063AF9A mov byte ptr [esp+0x4C], 0x3A
        CallAt(c, 0x0011D640, 0x0063AFA4);  // 0063AF9F call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063AFA4 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063AFA8 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063AFB1);  // 0063AFAC call 0x0011D640
        c.ecx = c.esp + 0x78u;  // 0063AFB1 lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 0063AFB5 push ecx
        Push(c, c.ecx);  // 0063AFB6 push ecx
        c.eax = c.esp;  // 0063AFB7 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063AFB9 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063AFBD mov [eax], edi
        CallAt(c, 0x00612200, 0x0063AFC4);  // 0063AFBF call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063AFC4 add esp, 0x04
        c.ecx = c.eax;  // 0063AFC7 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063AFCE);  // 0063AFC9 call 0x0011D600
    }
    c.edx = c.esp + 0x5Cu;  // 0063AFCE lea edx, [esp+0x5C]
    Push(c, 0x811984u);  // 0063AFD2 push 0x811984
    Push(c, c.edx);  // 0063AFD7 push edx
    CallAt(c, 0x0011D7C0, 0x0063AFDD);  // 0063AFD8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063AFDD add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063AFE2 jz 0x0063B107
        Push(c, 0x7F6638u);  // 0063AFE8 push 0x7F6638
        c.ecx = c.esp + 0x20u;  // 0063AFED lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063AFF6);  // 0063AFF1 call 0x0011EB50
        Push(c, 0x7F6638u);  // 0063AFF6 push 0x7F6638
        c.ecx = c.esp + 0x68u;  // 0063AFFB lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x3Du));  // 0063AFFF mov byte ptr [esp+0x50], 0x3D
        CallAt(c, 0x0011EB50, 0x0063B009);  // 0063B004 call 0x0011EB50
        Push(c, 0x811A78u);  // 0063B009 push 0x811A78
        c.ecx = c.esp + 0x74u;  // 0063B00E lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x3Eu));  // 0063B012 mov byte ptr [esp+0x50], 0x3E
        CallAt(c, 0x0011EB50, 0x0063B01C);  // 0063B017 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063B01C xorps xmm0, xmm0
        c.eax = R32(0x921F04u);  // 0063B01F mov eax, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063B024 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063B02A movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063B030 movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063B036 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063B03C movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063B042 movss [esp+0x34], xmm0
        c.eax = R32(c.eax + 0x844u);  // 0063B048 mov eax, [eax+0x844]
        Push(c, c.eax);  // 0063B04E push eax
        c.ecx = c.esp + 0x3Cu;  // 0063B04F lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0063B053 push ecx
        c.edx = c.esp + 0x34u;  // 0063B054 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0063B058 push edx
        c.eax = c.esp + 0x28u;  // 0063B059 lea eax, [esp+0x28]
        Push(c, c.eax);  // 0063B05D push eax
        c.ecx = c.esp + 0x74u;  // 0063B05E lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0063B062 push ecx
        c.edx = c.esp + 0x84u;  // 0063B063 lea edx, [esp+0x84]
        Push(c, c.edx);  // 0063B06A push edx
        W8(c.esp + 0x64u, uint8_t(0x3Fu));  // 0063B06B mov byte ptr [esp+0x64], 0x3F
        CallAt(c, R32(0x9222FCu), 0x0063B076);  // 0063B070 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063B076 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063B079 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063B07D mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x3Eu));  // 0063B07F mov byte ptr [esp+0x4C], 0x3E
        CallAt(c, 0x0011D640, 0x0063B089);  // 0063B084 call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063B089 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x3Du));  // 0063B08D mov byte ptr [esp+0x4C], 0x3D
        CallAt(c, 0x0011D640, 0x0063B097);  // 0063B092 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063B097 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063B09B mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063B0A4);  // 0063B09F call 0x0011D640
        c.eax = R32(0x921F04u);  // 0063B0A4 mov eax, [0x00921F04]
        W32(c.eax + 0x930u, R32(c.eax + 0x930u) + 1u);  // 0063B0A9 inc [eax+0x930]
        c.eax = c.esp + 0x78u;  // 0063B0AF lea eax, [esp+0x78]
        Push(c, c.eax);  // 0063B0B3 push eax
        Push(c, c.ecx);  // 0063B0B4 push ecx
        c.eax = c.esp;  // 0063B0B5 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063B0B7 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063B0BB mov [eax], edi
        CallAt(c, 0x00612200, 0x0063B0C2);  // 0063B0BD call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063B0C2 add esp, 0x04
        c.ecx = c.eax;  // 0063B0C5 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063B0CC);  // 0063B0C7 call 0x0011D600
        Push(c, c.ecx);  // 0063B0CC push ecx
        c.eax = c.esp;  // 0063B0CD mov eax, esp
        W32(c.esp + 0x74u, c.esp);  // 0063B0CF mov [esp+0x74], esp
        Push(c, 0x62E0E0u);  // 0063B0D3 push 0x62E0E0
        Push(c, 0x0u);  // 0063B0D8 push 0x00
        Push(c, 0x0u);  // 0063B0DA push 0x00
        Push(c, 0x0u);  // 0063B0DC push 0x00
        Push(c, 0x0u);  // 0063B0DE push 0x00
        W32(c.eax, c.edi);  // 0063B0E0 mov [eax], edi
        CallAt(c, 0x0011A910, 0x0063B0E7);  // 0063B0E2 call 0x0011A910
        c.esp = c.esp + 0x14u;  // 0063B0E7 add esp, 0x14
        c.eax = c.esp;  // 0063B0EA mov eax, esp
        W32(c.esp + 0x74u, c.esp);  // 0063B0EC mov [esp+0x74], esp
        Push(c, 0x6256E0u);  // 0063B0F0 push 0x6256E0
        Push(c, 0x0u);  // 0063B0F5 push 0x00
        Push(c, 0x0u);  // 0063B0F7 push 0x00
        Push(c, 0x0u);  // 0063B0F9 push 0x00
        Push(c, 0x0u);  // 0063B0FB push 0x00
        W32(c.eax, c.edi);  // 0063B0FD mov [eax], edi
        CallAt(c, 0x0011A910, 0x0063B104);  // 0063B0FF call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0063B104 add esp, 0x18
    }
    c.ecx = c.esp + 0x5Cu;  // 0063B107 lea ecx, [esp+0x5C]
    Push(c, 0x811978u);  // 0063B10B push 0x811978
    Push(c, c.ecx);  // 0063B110 push ecx
    CallAt(c, 0x0011D7C0, 0x0063B116);  // 0063B111 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063B116 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063B11B jz 0x0063B248
        Push(c, 0x7F6638u);  // 0063B121 push 0x7F6638
        c.ecx = c.esp + 0x20u;  // 0063B126 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063B12F);  // 0063B12A call 0x0011EB50
        Push(c, 0x7F6638u);  // 0063B12F push 0x7F6638
        c.ecx = c.esp + 0x68u;  // 0063B134 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x40u));  // 0063B138 mov byte ptr [esp+0x50], 0x40
        CallAt(c, 0x0011EB50, 0x0063B142);  // 0063B13D call 0x0011EB50
        Push(c, 0x80F6D4u);  // 0063B142 push 0x80F6D4
        c.ecx = c.esp + 0x74u;  // 0063B147 lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x41u));  // 0063B14B mov byte ptr [esp+0x50], 0x41
        CallAt(c, 0x0011EB50, 0x0063B155);  // 0063B150 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063B155 xorps xmm0, xmm0
        c.edx = R32(0x921F04u);  // 0063B158 mov edx, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063B15E movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063B164 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063B16A movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063B170 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063B176 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063B17C movss [esp+0x34], xmm0
        c.eax = R32(c.edx + 0x844u);  // 0063B182 mov eax, [edx+0x844]
        Push(c, c.eax);  // 0063B188 push eax
        c.eax = c.esp + 0x3Cu;  // 0063B189 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 0063B18D push eax
        c.ecx = c.esp + 0x34u;  // 0063B18E lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0063B192 push ecx
        c.edx = c.esp + 0x28u;  // 0063B193 lea edx, [esp+0x28]
        Push(c, c.edx);  // 0063B197 push edx
        c.eax = c.esp + 0x74u;  // 0063B198 lea eax, [esp+0x74]
        Push(c, c.eax);  // 0063B19C push eax
        c.ecx = c.esp + 0x84u;  // 0063B19D lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 0063B1A4 push ecx
        W8(c.esp + 0x64u, uint8_t(0x42u));  // 0063B1A5 mov byte ptr [esp+0x64], 0x42
        CallAt(c, R32(0x9222FCu), 0x0063B1B0);  // 0063B1AA call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063B1B0 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063B1B3 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063B1B7 mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x41u));  // 0063B1B9 mov byte ptr [esp+0x4C], 0x41
        CallAt(c, 0x0011D640, 0x0063B1C3);  // 0063B1BE call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063B1C3 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x40u));  // 0063B1C7 mov byte ptr [esp+0x4C], 0x40
        CallAt(c, 0x0011D640, 0x0063B1D1);  // 0063B1CC call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063B1D1 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063B1D5 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063B1DE);  // 0063B1D9 call 0x0011D640
        c.eax = R32(0x921F04u);  // 0063B1DE mov eax, [0x00921F04]
        c.ecx = R32(c.eax + 0x930u);  // 0063B1E3 mov ecx, [eax+0x930]
        c.edx = c.esp + 0x78u;  // 0063B1E9 lea edx, [esp+0x78]
        c.ecx = c.ecx + 1u;  // 0063B1ED inc ecx
        Push(c, c.edx);  // 0063B1EE push edx
        Push(c, c.ecx);  // 0063B1EF push ecx
        W32(c.eax + 0x930u, c.ecx);  // 0063B1F0 mov [eax+0x930], ecx
        c.eax = c.esp;  // 0063B1F6 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063B1F8 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063B1FC mov [eax], edi
        CallAt(c, 0x00612200, 0x0063B203);  // 0063B1FE call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063B203 add esp, 0x04
        c.ecx = c.eax;  // 0063B206 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063B20D);  // 0063B208 call 0x0011D600
        Push(c, c.ecx);  // 0063B20D push ecx
        c.eax = c.esp;  // 0063B20E mov eax, esp
        W32(c.esp + 0x74u, c.esp);  // 0063B210 mov [esp+0x74], esp
        Push(c, 0x62E0E0u);  // 0063B214 push 0x62E0E0
        Push(c, 0x0u);  // 0063B219 push 0x00
        Push(c, 0x0u);  // 0063B21B push 0x00
        Push(c, 0x0u);  // 0063B21D push 0x00
        Push(c, 0x0u);  // 0063B21F push 0x00
        W32(c.eax, c.edi);  // 0063B221 mov [eax], edi
        CallAt(c, 0x0011A910, 0x0063B228);  // 0063B223 call 0x0011A910
        c.esp = c.esp + 0x14u;  // 0063B228 add esp, 0x14
        c.eax = c.esp;  // 0063B22B mov eax, esp
        W32(c.esp + 0x74u, c.esp);  // 0063B22D mov [esp+0x74], esp
        Push(c, 0x6256E0u);  // 0063B231 push 0x6256E0
        Push(c, 0x0u);  // 0063B236 push 0x00
        Push(c, 0x0u);  // 0063B238 push 0x00
        Push(c, 0x0u);  // 0063B23A push 0x00
        Push(c, 0x0u);  // 0063B23C push 0x00
        W32(c.eax, c.edi);  // 0063B23E mov [eax], edi
        CallAt(c, 0x0011A910, 0x0063B245);  // 0063B240 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0063B245 add esp, 0x18
    }
    c.eax = c.esp + 0x5Cu;  // 0063B248 lea eax, [esp+0x5C]
    Push(c, 0x81196Cu);  // 0063B24C push 0x81196C
    Push(c, c.eax);  // 0063B251 push eax
    CallAt(c, 0x0011D7C0, 0x0063B257);  // 0063B252 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063B257 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063B25C jz 0x0063B33C
        Push(c, 0x7F60D0u);  // 0063B262 push 0x7F60D0
        c.ecx = c.esp + 0x20u;  // 0063B267 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063B270);  // 0063B26B call 0x0011EB50
        Push(c, 0x7F60D0u);  // 0063B270 push 0x7F60D0
        c.ecx = c.esp + 0x68u;  // 0063B275 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x43u));  // 0063B279 mov byte ptr [esp+0x50], 0x43
        CallAt(c, 0x0011EB50, 0x0063B283);  // 0063B27E call 0x0011EB50
        Push(c, 0x811958u);  // 0063B283 push 0x811958
        c.ecx = c.esp + 0x74u;  // 0063B288 lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x44u));  // 0063B28C mov byte ptr [esp+0x50], 0x44
        CallAt(c, 0x0011EB50, 0x0063B296);  // 0063B291 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063B296 xorps xmm0, xmm0
        c.ecx = R32(0x921F04u);  // 0063B299 mov ecx, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063B29F movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063B2A5 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063B2AB movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063B2B1 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063B2B7 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063B2BD movss [esp+0x34], xmm0
        c.eax = R32(c.ecx + 0x844u);  // 0063B2C3 mov eax, [ecx+0x844]
        Push(c, c.eax);  // 0063B2C9 push eax
        c.edx = c.esp + 0x3Cu;  // 0063B2CA lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0063B2CE push edx
        c.eax = c.esp + 0x34u;  // 0063B2CF lea eax, [esp+0x34]
        Push(c, c.eax);  // 0063B2D3 push eax
        c.ecx = c.esp + 0x28u;  // 0063B2D4 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0063B2D8 push ecx
        c.edx = c.esp + 0x74u;  // 0063B2D9 lea edx, [esp+0x74]
        Push(c, c.edx);  // 0063B2DD push edx
        c.eax = c.esp + 0x84u;  // 0063B2DE lea eax, [esp+0x84]
        Push(c, c.eax);  // 0063B2E5 push eax
        W8(c.esp + 0x64u, uint8_t(0x45u));  // 0063B2E6 mov byte ptr [esp+0x64], 0x45
        CallAt(c, R32(0x9222FCu), 0x0063B2F1);  // 0063B2EB call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063B2F1 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063B2F4 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063B2F8 mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x44u));  // 0063B2FA mov byte ptr [esp+0x4C], 0x44
        CallAt(c, 0x0011D640, 0x0063B304);  // 0063B2FF call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063B304 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x43u));  // 0063B308 mov byte ptr [esp+0x4C], 0x43
        CallAt(c, 0x0011D640, 0x0063B312);  // 0063B30D call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063B312 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063B316 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063B31F);  // 0063B31A call 0x0011D640
        c.ecx = c.esp + 0x78u;  // 0063B31F lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 0063B323 push ecx
        Push(c, c.ecx);  // 0063B324 push ecx
        c.eax = c.esp;  // 0063B325 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063B327 mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063B32B mov [eax], edi
        CallAt(c, 0x00612200, 0x0063B332);  // 0063B32D call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063B332 add esp, 0x04
        c.ecx = c.eax;  // 0063B335 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063B33C);  // 0063B337 call 0x0011D600
    }
    c.edx = c.esp + 0x5Cu;  // 0063B33C lea edx, [esp+0x5C]
    Push(c, 0x811950u);  // 0063B340 push 0x811950
    Push(c, c.edx);  // 0063B345 push edx
    CallAt(c, 0x0011D7C0, 0x0063B34B);  // 0063B346 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063B34B add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0063B350 jz 0x0063B42F
        Push(c, 0x7FECD8u);  // 0063B356 push 0x7FECD8
        c.ecx = c.esp + 0x20u;  // 0063B35B lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0063B364);  // 0063B35F call 0x0011EB50
        Push(c, 0x80E9E8u);  // 0063B364 push 0x80E9E8
        c.ecx = c.esp + 0x68u;  // 0063B369 lea ecx, [esp+0x68]
        W8(c.esp + 0x50u, uint8_t(0x46u));  // 0063B36D mov byte ptr [esp+0x50], 0x46
        CallAt(c, 0x0011EB50, 0x0063B377);  // 0063B372 call 0x0011EB50
        Push(c, 0x7FDA48u);  // 0063B377 push 0x7FDA48
        c.ecx = c.esp + 0x74u;  // 0063B37C lea ecx, [esp+0x74]
        W8(c.esp + 0x50u, uint8_t(0x47u));  // 0063B380 mov byte ptr [esp+0x50], 0x47
        CallAt(c, 0x0011EB50, 0x0063B38A);  // 0063B385 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0063B38A xorps xmm0, xmm0
        c.eax = R32(0x921F04u);  // 0063B38D mov eax, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0063B392 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063B398 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0063B39E movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063B3A4 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0063B3AA movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0063B3B0 movss [esp+0x34], xmm0
        c.eax = R32(c.eax + 0x844u);  // 0063B3B6 mov eax, [eax+0x844]
        Push(c, c.eax);  // 0063B3BC push eax
        c.ecx = c.esp + 0x3Cu;  // 0063B3BD lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0063B3C1 push ecx
        c.edx = c.esp + 0x34u;  // 0063B3C2 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0063B3C6 push edx
        c.eax = c.esp + 0x28u;  // 0063B3C7 lea eax, [esp+0x28]
        Push(c, c.eax);  // 0063B3CB push eax
        c.ecx = c.esp + 0x74u;  // 0063B3CC lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0063B3D0 push ecx
        c.edx = c.esp + 0x84u;  // 0063B3D1 lea edx, [esp+0x84]
        Push(c, c.edx);  // 0063B3D8 push edx
        W8(c.esp + 0x64u, uint8_t(0x48u));  // 0063B3D9 mov byte ptr [esp+0x64], 0x48
        CallAt(c, R32(0x9222FCu), 0x0063B3E4);  // 0063B3DE call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0063B3E4 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 0063B3E7 lea ecx, [esp+0x70]
        c.edi = c.eax;  // 0063B3EB mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t(0x47u));  // 0063B3ED mov byte ptr [esp+0x4C], 0x47
        CallAt(c, 0x0011D640, 0x0063B3F7);  // 0063B3F2 call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 0063B3F7 lea ecx, [esp+0x64]
        W8(c.esp + 0x4Cu, uint8_t(0x46u));  // 0063B3FB mov byte ptr [esp+0x4C], 0x46
        CallAt(c, 0x0011D640, 0x0063B405);  // 0063B400 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0063B405 lea ecx, [esp+0x1C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0063B409 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0063B412);  // 0063B40D call 0x0011D640
        c.eax = c.esp + 0x78u;  // 0063B412 lea eax, [esp+0x78]
        Push(c, c.eax);  // 0063B416 push eax
        Push(c, c.ecx);  // 0063B417 push ecx
        c.eax = c.esp;  // 0063B418 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0063B41A mov [esp+0x78], esp
        W32(c.eax, c.edi);  // 0063B41E mov [eax], edi
        CallAt(c, 0x00612200, 0x0063B425);  // 0063B420 call 0x00612200
        c.esp = c.esp + 0x4u;  // 0063B425 add esp, 0x04
        c.ecx = c.eax;  // 0063B428 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0063B42F);  // 0063B42A call 0x0011D600
    }
    c.ecx = R32(c.esp + 0x68u);  // 0063B42F mov ecx, [esp+0x68]
    Push(c, c.ecx);  // 0063B433 push ecx
    Push(c, c.edi);  // 0063B434 push edi
    CallAt(c, R32(0x922B94u), 0x0063B43B);  // 0063B435 call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 0063B43B add esp, 0x04
    c.eax = c.esp;  // 0063B43E mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 0063B440 mov [esp+0x74], esp
    W32(c.eax, c.edi);  // 0063B444 mov [eax], edi
    CallAt(c, 0x006127C0, 0x0063B44B);  // 0063B446 call 0x006127C0
    c.edx = R32(c.esp + 0x24u);  // 0063B44B mov edx, [esp+0x24]
    W32(c.eax, c.edx);  // 0063B44F mov [eax], edx
    c.eax = c.esp + 0x24u;  // 0063B451 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0063B455 push eax
    Push(c, c.edi);  // 0063B456 push edi
    CallAt(c, R32(0x92287Cu), 0x0063B45D);  // 0063B457 call [0x0092287C]
    c.ecx = c.esp + 0x68u;  // 0063B45D lea ecx, [esp+0x68]
    Push(c, 0x811ABCu);  // 0063B461 push 0x811ABC
    Push(c, c.ecx);  // 0063B466 push ecx
    CallAt(c, 0x0011D7C0, 0x0063B46C);  // 0063B467 call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 0063B46C add esp, 0x14
    if ((c.eax & 0xFF) != 0) goto loc_0063B4E1;  // 0063B471 jnz 0x0063B4E1
    c.edx = c.esp + 0x5Cu;  // 0063B473 lea edx, [esp+0x5C]
    Push(c, 0x7F82A4u);  // 0063B477 push 0x7F82A4
    Push(c, c.edx);  // 0063B47C push edx
    CallAt(c, 0x0011D7C0, 0x0063B482);  // 0063B47D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0063B482 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0063B4E1;  // 0063B487 jnz 0x0063B4E1
    Push(c, c.edi);  // 0063B489 push edi
    CallAt(c, R32(0x922880u), 0x0063B490);  // 0063B48A call [0x00922880]
    c.eax = R32(c.esp + 0x70u);  // 0063B490 mov eax, [esp+0x70]
    c.esp = c.esp + 0x4u;  // 0063B494 add esp, 0x04
    if (c.eax != 0) {  // 0063B499 jz 0x0063B4C3
        c.eax = c.esp + 0x28u;  // 0063B49B lea eax, [esp+0x28]
        Push(c, c.eax);  // 0063B49F push eax
        c.ecx = c.esp + 0x70u;  // 0063B4A0 lea ecx, [esp+0x70]
        Push(c, c.ecx);  // 0063B4A4 push ecx
        Push(c, c.ecx);  // 0063B4A5 push ecx
        c.eax = c.esp;  // 0063B4A6 mov eax, esp
        W32(c.esp + 0x7Cu, c.esp);  // 0063B4A8 mov [esp+0x7C], esp
        Push(c, 0x611760u);  // 0063B4AC push 0x611760
        Push(c, 0x0u);  // 0063B4B1 push 0x00
        Push(c, 0x0u);  // 0063B4B3 push 0x00
        Push(c, 0x0u);  // 0063B4B5 push 0x00
        Push(c, 0x0u);  // 0063B4B7 push 0x00
        W32(c.eax, c.edi);  // 0063B4B9 mov [eax], edi
        CallAt(c, 0x0045AC20, 0x0063B4C0);  // 0063B4BB call 0x0045AC20
        c.esp = c.esp + 0x20u;  // 0063B4C0 add esp, 0x20
    }
    Push(c, c.ecx);  // 0063B4C3 push ecx
    c.eax = c.esp;  // 0063B4C4 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 0063B4C6 mov [esp+0x74], esp
    Push(c, 0x638A00u);  // 0063B4CA push 0x638A00
    Push(c, 0x0u);  // 0063B4CF push 0x00
    Push(c, 0x0u);  // 0063B4D1 push 0x00
    Push(c, 0x0u);  // 0063B4D3 push 0x00
    Push(c, 0x0u);  // 0063B4D5 push 0x00
    W32(c.eax, c.edi);  // 0063B4D7 mov [eax], edi
    CallAt(c, 0x0011A910, 0x0063B4DE);  // 0063B4D9 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0063B4DE add esp, 0x18
loc_0063B4E1:
    c.edx = R32(c.esp + 0x74u);  // 0063B4E1 mov edx, [esp+0x74]
    Push(c, c.edx);  // 0063B4E5 push edx
    CallAt(c, 0x0011E4F0, 0x0063B4EB);  // 0063B4E6 call 0x0011E4F0
    c.esi = R32(c.esp + 0x58u);  // 0063B4EB mov esi, [esp+0x58]
    c.esp = c.esp + 0x4u;  // 0063B4EF add esp, 0x04
    c.ecx = c.esp + 0x5Cu;  // 0063B4F2 lea ecx, [esp+0x5C]
    W32(c.esi, c.edi);  // 0063B4F6 mov [esi], edi
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0063B4F8 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x0063B502);  // 0063B4FD call 0x0011D640
    c.ecx = c.esp + 0x60u;  // 0063B502 lea ecx, [esp+0x60]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0063B506 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x0063B510);  // 0063B50B call 0x0011D640
    c.ecx = c.esp + 0x6Cu;  // 0063B510 lea ecx, [esp+0x6C]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 0063B514 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x0063B51E);  // 0063B519 call 0x0011D640
    W32(c.esp + 0x4Cu, c.ebp);  // 0063B51E mov [esp+0x4C], ebp
    goto loc_0063B560;  // 0063B522 jmp 0x0063B560
loc_0063B524:
    c.esi = R32(c.esp + 0x54u);  // 0063B524 mov esi, [esp+0x54]
    c.ecx = c.esp + 0x5Cu;  // 0063B528 lea ecx, [esp+0x5C]
    W32(c.esi, 0x0u);  // 0063B52C mov dword ptr [esi], 0x00
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0063B532 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x0063B53C);  // 0063B537 call 0x0011D640
    c.ecx = c.esp + 0x60u;  // 0063B53C lea ecx, [esp+0x60]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0063B540 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x0063B54A);  // 0063B545 call 0x0011D640
    c.ecx = c.esp + 0x6Cu;  // 0063B54A lea ecx, [esp+0x6C]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 0063B54E mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x0063B558);  // 0063B553 call 0x0011D640
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0063B558 mov dword ptr [esp+0x4C], 0xFFFFFFFF
loc_0063B560:
    c.ecx = c.esp + 0x78u;  // 0063B560 lea ecx, [esp+0x78]
    CallAt(c, 0x0011D640, 0x0063B569);  // 0063B564 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0063B569 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0063B56D pop edi
    c.eax = c.esi;  // 0063B56E mov eax, esi
    c.esi = Pop(c);  // 0063B570 pop esi
    c.ebp = Pop(c);  // 0063B571 pop ebp
    W32(c.fs_base, c.ecx);  // 0063B572 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063B579 pop ebx
    c.esp = c.esp + 0x40u;  // 0063B57A add esp, 0x40
    return Ret(c);  // 0063B57D ret
}

// BroLvl_piano_lupo_SkipToEvent6PostBattle_WaitFrames_63FCE0 (0063FCE0): the texts BG_PIANO_EXT_2, 8192, r_zfar, ev6_post_battle_skipto_playerstart, piano_lupo_zone13, ev6_door_yeah, 150, ev6_navmed_move2, ev6_navmed_move3, naval guy move up 4, naval guy move up 5, ev6_nav_move6, naval guy move up 7, naval guy move up 8, ev6_post_battle_skipto_start1, ev6_post_battle_skipto_start2, ev6_post_battle_skipto_start3, ev6_post_battle_skipto_start4, ev6_post_battle_skipto_start5, ev6_end_mortar_line1, ev6_end_mortar_line2, ev6_end_mortar_line3, ev6_end_mortar_line4, PIA_E07L08_HAW_INTOTHETUN; calls ScriptString_FromText, BroScr_MusicStopThenPlay, ScriptString_Release, Scr_WaitFrames, Scr_WaitTill, Scr_WaitOnObject, BroScr_GetFriendlyChainNode, BroLvl_piano_lupo_SpawnMangin_WaitNotify_612FA0, Scr_Wait, Scr_HashName, Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE; the script interface's 0x9222E4, 0x922928, 0x92216C, 0x9221A4, 0x9221C4, 0x922B20, 0x922494, 0x9227B0, 0x922574, 0x922618, 0x92252C, 0x92250C, 0x92268C, 0x922BA0, 0x9226F8, 0x92220C; an SEH frame
void BroLvl_piano_lupo_SkipToEvent6PostBattle_WaitFrames_63FCE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0063FCE0 push 0xFFFFFFFF
    Push(c, 0x357055u);  // 0063FCE2 push 0x357055
    c.eax = R32(c.fs_base);  // 0063FCE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063FCED push eax
    W32(c.fs_base, c.esp);  // 0063FCEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 0063FCF5 sub esp, 0x5C
    c.eax = R32(0x921F04u);  // 0063FCF8 mov eax, [0x00921F04]
    Push(c, c.ebx);  // 0063FCFD push ebx
    Push(c, c.ebp);  // 0063FCFE push ebp
    Push(c, c.esi);  // 0063FCFF push esi
    Push(c, c.edi);  // 0063FD00 push edi
    Push(c, 0x80DE50u);  // 0063FD01 push 0x80DE50
    c.ecx = c.esp + 0x14u;  // 0063FD06 lea ecx, [esp+0x14]
    W8(c.eax + 0x260u, uint8_t(0x1u));  // 0063FD0A mov byte ptr [eax+0x260], 0x01
    CallAt(c, 0x0011EB50, 0x0063FD16);  // 0063FD11 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0063FD16 lea ecx, [esp+0x10]
    c.ebx = 0u;  // 0063FD1A xor ebx, ebx
    Push(c, c.ecx);  // 0063FD1C push ecx
    W32(c.esp + 0x78u, c.ebx);  // 0063FD1D mov [esp+0x78], ebx
    CallAt(c, 0x00182650, 0x0063FD26);  // 0063FD21 call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 0063FD26 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0063FD29 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0063FD2C lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.edi);  // 0063FD30 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x0063FD39);  // 0063FD34 call 0x0011D640
    Push(c, 0x83C354u);  // 0063FD39 push 0x83C354
    Push(c, 0x83C34Cu);  // 0063FD3E push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x0063FD49);  // 0063FD43 call [0x009222E4]
    c.eax = R32(0x921F04u);  // 0063FD49 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063FD4E add esp, 0x08
    if (c.eax != c.ebx) {  // 0063FD53 jz 0x0063FD5A
        c.eax = c.eax + 0x4u;  // 0063FD55 add eax, 0x04
        goto loc_0063FD5C;  // 0063FD58 jmp 0x0063FD5C
    }
    c.eax = 0u;  // 0063FD5A xor eax, eax
loc_0063FD5C:
    LoadSS(c, 0, R32(0x83EB20u));  // 0063FD5C movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 0063FD64 mov esi, [eax]
    Push(c, 0x14u);  // 0063FD66 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0063FD68 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x0063FD74);  // 0063FD6E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063FD74 add esp, 0x04
    if (c.eax != c.ebx) {  // 0063FD79 jz 0x0063FD98
        c.edx = R32(c.esp + 0x10u);  // 0063FD7B mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 0063FD7F mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0063FD85 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0063FD8C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0063FD8F mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0063FD92 mov byte ptr [eax+0x10], 0x00
        goto loc_0063FD9A;  // 0063FD96 jmp 0x0063FD9A
    }
    c.eax = 0u;  // 0063FD98 xor eax, eax
loc_0063FD9A:
    Push(c, c.ebx);  // 0063FD9A push ebx
    Push(c, c.eax);  // 0063FD9B push eax
    Push(c, c.esi);  // 0063FD9C push esi
    Push(c, c.ebx);  // 0063FD9D push ebx
    Push(c, c.ebx);  // 0063FD9E push ebx
    Push(c, c.ebx);  // 0063FD9F push ebx
    CallAt(c, R32(0x92216Cu), 0x0063FDA6);  // 0063FDA0 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063FDA6 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, 0x6u);  // 0063FDAB mov dword ptr [eax+0x864], 0x06
    c.ecx = R32(0x921F04u);  // 0063FDB5 mov ecx, [0x00921F04]
    W8(c.ecx + 0x8F0u, uint8_t(0x0u));  // 0063FDBB mov byte ptr [ecx+0x8F0], 0x00
    c.edx = R32(0x921F04u);  // 0063FDC2 mov edx, [0x00921F04]
    W32(c.edx + 0x938u, c.ebx);  // 0063FDC8 mov [edx+0x938], ebx
    c.eax = R32(0x921F04u);  // 0063FDCE mov eax, [0x00921F04]
    W32(c.eax + 0x85Cu, c.ebx);  // 0063FDD3 mov [eax+0x85C], ebx
    c.ecx = R32(0x921F04u);  // 0063FDD9 mov ecx, [0x00921F04]
    W32(c.ecx + 0x91Cu, c.ebx);  // 0063FDDF mov [ecx+0x91C], ebx
    c.eax = R32(0x921F04u);  // 0063FDE5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063FDEA add esp, 0x18
    if (c.eax != c.ebx) {  // 0063FDEF jz 0x0063FDF6
        c.eax = c.eax + 0x4u;  // 0063FDF1 add eax, 0x04
        goto loc_0063FDF8;  // 0063FDF4 jmp 0x0063FDF8
    }
    c.eax = 0u;  // 0063FDF6 xor eax, eax
loc_0063FDF8:
    c.eax = R32(c.eax);  // 0063FDF8 mov eax, [eax]
    Push(c, 0x1955BF52u);  // 0063FDFA push 0x1955BF52
    Push(c, c.eax);  // 0063FDFF push eax
    CallAt(c, R32(0x9221A4u), 0x0063FE06);  // 0063FE00 call [0x009221A4]
    Push(c, c.ebx);  // 0063FE06 push ebx
    CallAt(c, 0x0011E540, 0x0063FE0C);  // 0063FE07 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FE0C mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FE11 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FE16 jz 0x0063FE1D
        c.eax = c.eax + 0x4u;  // 0063FE18 add eax, 0x04
        goto loc_0063FE1F;  // 0063FE1B jmp 0x0063FE1F
    }
    c.eax = 0u;  // 0063FE1D xor eax, eax
loc_0063FE1F:
    c.eax = R32(c.eax);  // 0063FE1F mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063FE21 push 0xD52CC6B7
    Push(c, c.eax);  // 0063FE26 push eax
    CallAt(c, R32(0x9221A4u), 0x0063FE2D);  // 0063FE27 call [0x009221A4]
    Push(c, c.ebx);  // 0063FE2D push ebx
    CallAt(c, 0x0011E540, 0x0063FE33);  // 0063FE2E call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FE33 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FE38 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FE3D jz 0x0063FE44
        c.eax = c.eax + 0x4u;  // 0063FE3F add eax, 0x04
        goto loc_0063FE46;  // 0063FE42 jmp 0x0063FE46
    }
    c.eax = 0u;  // 0063FE44 xor eax, eax
loc_0063FE46:
    c.eax = R32(c.eax);  // 0063FE46 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063FE48 push 0xD52CC6B7
    Push(c, c.eax);  // 0063FE4D push eax
    CallAt(c, R32(0x9221A4u), 0x0063FE54);  // 0063FE4E call [0x009221A4]
    Push(c, c.ebx);  // 0063FE54 push ebx
    CallAt(c, 0x0011E540, 0x0063FE5A);  // 0063FE55 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FE5A mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FE5F add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FE64 jz 0x0063FE6B
        c.eax = c.eax + 0x4u;  // 0063FE66 add eax, 0x04
        goto loc_0063FE6D;  // 0063FE69 jmp 0x0063FE6D
    }
    c.eax = 0u;  // 0063FE6B xor eax, eax
loc_0063FE6D:
    c.eax = R32(c.eax);  // 0063FE6D mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063FE6F push 0xD52CC6B7
    Push(c, c.eax);  // 0063FE74 push eax
    CallAt(c, R32(0x9221A4u), 0x0063FE7B);  // 0063FE75 call [0x009221A4]
    Push(c, c.ebx);  // 0063FE7B push ebx
    CallAt(c, 0x0011E540, 0x0063FE81);  // 0063FE7C call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FE81 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FE86 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FE8B jz 0x0063FE92
        c.eax = c.eax + 0x4u;  // 0063FE8D add eax, 0x04
        goto loc_0063FE94;  // 0063FE90 jmp 0x0063FE94
    }
    c.eax = 0u;  // 0063FE92 xor eax, eax
loc_0063FE94:
    c.eax = R32(c.eax);  // 0063FE94 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063FE96 push 0xD52CC6B7
    Push(c, c.eax);  // 0063FE9B push eax
    CallAt(c, R32(0x9221A4u), 0x0063FEA2);  // 0063FE9C call [0x009221A4]
    Push(c, c.ebx);  // 0063FEA2 push ebx
    CallAt(c, 0x0011E540, 0x0063FEA8);  // 0063FEA3 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FEA8 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FEAD add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FEB2 jz 0x0063FEB9
        c.eax = c.eax + 0x4u;  // 0063FEB4 add eax, 0x04
        goto loc_0063FEBB;  // 0063FEB7 jmp 0x0063FEBB
    }
    c.eax = 0u;  // 0063FEB9 xor eax, eax
loc_0063FEBB:
    c.eax = R32(c.eax);  // 0063FEBB mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0063FEBD push 0x5DC0477D
    Push(c, c.eax);  // 0063FEC2 push eax
    CallAt(c, R32(0x9221A4u), 0x0063FEC9);  // 0063FEC3 call [0x009221A4]
    Push(c, c.ebx);  // 0063FEC9 push ebx
    CallAt(c, 0x0011E540, 0x0063FECF);  // 0063FECA call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FECF mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FED4 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FED9 jz 0x0063FEE0
        c.eax = c.eax + 0x4u;  // 0063FEDB add eax, 0x04
        goto loc_0063FEE2;  // 0063FEDE jmp 0x0063FEE2
    }
    c.eax = 0u;  // 0063FEE0 xor eax, eax
loc_0063FEE2:
    c.eax = R32(c.eax);  // 0063FEE2 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063FEE4 push 0xD52CC6B7
    Push(c, c.eax);  // 0063FEE9 push eax
    CallAt(c, R32(0x9221A4u), 0x0063FEF0);  // 0063FEEA call [0x009221A4]
    Push(c, c.ebx);  // 0063FEF0 push ebx
    CallAt(c, 0x0011E540, 0x0063FEF6);  // 0063FEF1 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FEF6 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FEFB add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FF00 jz 0x0063FF07
        c.eax = c.eax + 0x4u;  // 0063FF02 add eax, 0x04
        goto loc_0063FF09;  // 0063FF05 jmp 0x0063FF09
    }
    c.eax = 0u;  // 0063FF07 xor eax, eax
loc_0063FF09:
    c.eax = R32(c.eax);  // 0063FF09 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0063FF0B push 0x5DC0477D
    Push(c, c.eax);  // 0063FF10 push eax
    CallAt(c, R32(0x9221A4u), 0x0063FF17);  // 0063FF11 call [0x009221A4]
    Push(c, c.ebx);  // 0063FF17 push ebx
    CallAt(c, 0x0011E540, 0x0063FF1D);  // 0063FF18 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FF1D mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FF22 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FF27 jz 0x0063FF2E
        c.eax = c.eax + 0x4u;  // 0063FF29 add eax, 0x04
        goto loc_0063FF30;  // 0063FF2C jmp 0x0063FF30
    }
    c.eax = 0u;  // 0063FF2E xor eax, eax
loc_0063FF30:
    c.eax = R32(c.eax);  // 0063FF30 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063FF32 push 0xD52CC6B7
    Push(c, c.eax);  // 0063FF37 push eax
    CallAt(c, R32(0x9221A4u), 0x0063FF3E);  // 0063FF38 call [0x009221A4]
    Push(c, c.ebx);  // 0063FF3E push ebx
    CallAt(c, 0x0011E540, 0x0063FF44);  // 0063FF3F call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FF44 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FF49 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FF4E jz 0x0063FF55
        c.eax = c.eax + 0x4u;  // 0063FF50 add eax, 0x04
        goto loc_0063FF57;  // 0063FF53 jmp 0x0063FF57
    }
    c.eax = 0u;  // 0063FF55 xor eax, eax
loc_0063FF57:
    c.eax = R32(c.eax);  // 0063FF57 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0063FF59 push 0x5DC0477D
    Push(c, c.eax);  // 0063FF5E push eax
    CallAt(c, R32(0x9221A4u), 0x0063FF65);  // 0063FF5F call [0x009221A4]
    Push(c, c.ebx);  // 0063FF65 push ebx
    CallAt(c, 0x0011E540, 0x0063FF6B);  // 0063FF66 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FF6B mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FF70 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FF75 jz 0x0063FF7C
        c.eax = c.eax + 0x4u;  // 0063FF77 add eax, 0x04
        goto loc_0063FF7E;  // 0063FF7A jmp 0x0063FF7E
    }
    c.eax = 0u;  // 0063FF7C xor eax, eax
loc_0063FF7E:
    c.eax = R32(c.eax);  // 0063FF7E mov eax, [eax]
    Push(c, 0xFC720CDEu);  // 0063FF80 push 0xFC720CDE
    Push(c, c.eax);  // 0063FF85 push eax
    CallAt(c, R32(0x9221A4u), 0x0063FF8C);  // 0063FF86 call [0x009221A4]
    Push(c, c.ebx);  // 0063FF8C push ebx
    CallAt(c, 0x0011E540, 0x0063FF92);  // 0063FF8D call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FF92 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FF97 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FF9C jz 0x0063FFA3
        c.eax = c.eax + 0x4u;  // 0063FF9E add eax, 0x04
        goto loc_0063FFA5;  // 0063FFA1 jmp 0x0063FFA5
    }
    c.eax = 0u;  // 0063FFA3 xor eax, eax
loc_0063FFA5:
    c.eax = R32(c.eax);  // 0063FFA5 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063FFA7 push 0xD52CC6B7
    Push(c, c.eax);  // 0063FFAC push eax
    CallAt(c, R32(0x9221A4u), 0x0063FFB3);  // 0063FFAD call [0x009221A4]
    Push(c, c.ebx);  // 0063FFB3 push ebx
    CallAt(c, 0x0011E540, 0x0063FFB9);  // 0063FFB4 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FFB9 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FFBE add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FFC3 jz 0x0063FFCA
        c.eax = c.eax + 0x4u;  // 0063FFC5 add eax, 0x04
        goto loc_0063FFCC;  // 0063FFC8 jmp 0x0063FFCC
    }
    c.eax = 0u;  // 0063FFCA xor eax, eax
loc_0063FFCC:
    c.eax = R32(c.eax);  // 0063FFCC mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0063FFCE push 0x5DC0477D
    Push(c, c.eax);  // 0063FFD3 push eax
    CallAt(c, R32(0x9221A4u), 0x0063FFDA);  // 0063FFD4 call [0x009221A4]
    Push(c, c.ebx);  // 0063FFDA push ebx
    CallAt(c, 0x0011E540, 0x0063FFE0);  // 0063FFDB call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063FFE0 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063FFE5 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0063FFEA jz 0x0063FFF1
        c.eax = c.eax + 0x4u;  // 0063FFEC add eax, 0x04
        goto loc_0063FFF3;  // 0063FFEF jmp 0x0063FFF3
    }
    c.eax = 0u;  // 0063FFF1 xor eax, eax
loc_0063FFF3:
    c.eax = R32(c.eax);  // 0063FFF3 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063FFF5 push 0xD52CC6B7
    Push(c, c.eax);  // 0063FFFA push eax
    CallAt(c, R32(0x9221A4u), 0x00640001);  // 0063FFFB call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00640001 add esp, 0x08
    Push(c, 0x81212Cu);  // 00640004 push 0x81212C
    c.ecx = c.esp + 0x14u;  // 00640009 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00640012);  // 0064000D call 0x0011EB50
    Push(c, 0x0u);  // 00640012 push 0x00
    Push(c, 0x0u);  // 00640014 push 0x00
    Push(c, 0x0u);  // 00640016 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00640018 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064001C push 0xD786B4C
    Push(c, c.edx);  // 00640021 push edx
    W32(c.esp + 0x88u, 0x1u);  // 00640022 mov dword ptr [esp+0x88], 0x01
    CallAt(c, R32(0x9221C4u), 0x00640033);  // 0064002D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00640033 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00640036 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064003A mov esi, eax
    W32(c.esp + 0x74u, c.edi);  // 0064003C mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00640045);  // 00640040 call 0x0011D640
    c.eax = c.esp + 0x3Cu;  // 00640045 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 00640049 push esi
    Push(c, c.eax);  // 0064004A push eax
    CallAt(c, R32(0x922B20u), 0x00640051);  // 0064004B call [0x00922B20]
    c.ecx = R32(c.eax + 0x8u);  // 00640051 mov ecx, [eax+0x08]
    c.edx = R32(0x921F04u);  // 00640054 mov edx, [0x00921F04]
    c.ebp = R32(c.eax);  // 0064005A mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0064005C mov ebx, [eax+0x04]
    c.esi = R32(c.edx + 0x7F8u);  // 0064005F mov esi, [edx+0x7F8]
    Push(c, 0x18u);  // 00640065 push 0x18
    W32(c.esp + 0x5Cu, c.ecx);  // 00640067 mov [esp+0x5C], ecx
    CallAt(c, R32(0x922928u), 0x00640071);  // 0064006B call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00640071 add esp, 0x0C
    if (c.eax != 0) {  // 00640076 jz 0x00640099
        c.edx = R32(c.esp + 0x50u);  // 00640078 mov edx, [esp+0x50]
        c.ecx = c.eax + 0xCu;  // 0064007C lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0064007F mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 00640085 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 0064008C mov [eax+0x08], esi
        W32(c.ecx, c.ebp);  // 0064008F mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 00640091 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.edx);  // 00640094 mov [ecx+0x08], edx
        goto loc_0064009B;  // 00640097 jmp 0x0064009B
    }
    c.eax = 0u;  // 00640099 xor eax, eax
loc_0064009B:
    Push(c, 0x0u);  // 0064009B push 0x00
    Push(c, c.eax);  // 0064009D push eax
    Push(c, c.esi);  // 0064009E push esi
    Push(c, 0x0u);  // 0064009F push 0x00
    Push(c, 0x0u);  // 006400A1 push 0x00
    Push(c, 0x0u);  // 006400A3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006400AB);  // 006400A5 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006400AB mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006400B0 add esp, 0x18
    if (c.eax != 0) {  // 006400B5 jz 0x006400BC
        c.ecx = c.eax + 0x4u;  // 006400B7 lea ecx, [eax+0x04]
        goto loc_006400BE;  // 006400BA jmp 0x006400BE
    }
    c.ecx = 0u;  // 006400BC xor ecx, ecx
loc_006400BE:
    c.eax = 0x15A0EF0u;  // 006400BE mov eax, 0x15A0EF0
    Push(c, c.eax);  // 006400C3 push eax
    Push(c, c.ecx);  // 006400C4 push ecx
    c.ecx = R32(c.ecx);  // 006400C5 mov ecx, [ecx]
    c.eax = c.esp;  // 006400C7 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006400C9 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 006400CD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006400D4);  // 006400CF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006400D4 add esp, 0x08
    Push(c, 0x812118u);  // 006400D7 push 0x812118
    c.ecx = c.esp + 0x14u;  // 006400DC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006400E5);  // 006400E0 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 006400E5 lea edx, [esp+0x10]
    c.ebx = 0x2u;  // 006400E9 mov ebx, 0x02
    Push(c, c.edx);  // 006400EE push edx
    W32(c.esp + 0x78u, c.ebx);  // 006400EF mov [esp+0x78], ebx
    CallAt(c, R32(0x922494u), 0x006400F9);  // 006400F3 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006400F9 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006400FC lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00640100 mov esi, eax
    W32(c.esp + 0x74u, c.edi);  // 00640102 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x0064010B);  // 00640106 call 0x0011D640
    Push(c, c.esi);  // 0064010B push esi
    CallAt(c, 0x0011E780, 0x00640111);  // 0064010C call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00640111 add esp, 0x04
    Push(c, 0x811EC4u);  // 00640114 push 0x811EC4
    c.ecx = c.esp + 0x14u;  // 00640119 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00640122);  // 0064011D call 0x0011EB50
    Push(c, 0x0u);  // 00640122 push 0x00
    Push(c, 0x0u);  // 00640124 push 0x00
    Push(c, 0x0u);  // 00640126 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00640128 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064012C push 0xD786B4C
    Push(c, c.eax);  // 00640131 push eax
    W32(c.esp + 0x88u, 0x3u);  // 00640132 mov dword ptr [esp+0x88], 0x03
    CallAt(c, R32(0x9221C4u), 0x00640143);  // 0064013D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00640143 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00640146 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064014A mov esi, eax
    W32(c.esp + 0x74u, c.edi);  // 0064014C mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00640155);  // 00640150 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00640155 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 0064015A push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 0064015F push 0x3F000000
    Push(c, 0xC2B40000u);  // 00640164 push 0xC2B40000
    Push(c, c.esi);  // 00640169 push esi
    CallAt(c, R32(0x9227B0u), 0x00640170);  // 0064016A call [0x009227B0]
    Push(c, c.esi);  // 00640170 push esi
    CallAt(c, R32(0x922574u), 0x00640177);  // 00640171 call [0x00922574]
    Push(c, 0x0u);  // 00640177 push 0x00
    CallAt(c, 0x0011E540, 0x0064017E);  // 00640179 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0064017E mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 00640183 add esp, 0x1C
    if (c.eax != 0) {  // 00640188 jz 0x0064018F
        c.eax = c.eax + 0x4u;  // 0064018A add eax, 0x04
        goto loc_00640191;  // 0064018D jmp 0x00640191
    }
    c.eax = 0u;  // 0064018F xor eax, eax
loc_00640191:
    c.esi = R32(c.eax);  // 00640191 mov esi, [eax]
    Push(c, 0x10u);  // 00640193 push 0x10
    CallAt(c, R32(0x922928u), 0x0064019B);  // 00640195 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064019B add esp, 0x04
    if (c.eax != 0) {  // 006401A0 jz 0x006401B7
        W32(c.eax, 0x7F4A1Cu);  // 006401A2 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x62D360u);  // 006401A8 mov dword ptr [eax+0x04], 0x62D360
        W32(c.eax + 0x8u, c.esi);  // 006401AF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 006401B2 mov [eax+0x0C], ebx
        goto loc_006401B9;  // 006401B5 jmp 0x006401B9
    }
    c.eax = 0u;  // 006401B7 xor eax, eax
loc_006401B9:
    Push(c, 0x0u);  // 006401B9 push 0x00
    Push(c, c.eax);  // 006401BB push eax
    Push(c, c.esi);  // 006401BC push esi
    Push(c, 0x0u);  // 006401BD push 0x00
    Push(c, 0x0u);  // 006401BF push 0x00
    Push(c, 0x0u);  // 006401C1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006401C9);  // 006401C3 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006401C9 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006401CE add esp, 0x18
    if (c.eax != 0) {  // 006401D3 jz 0x006401DA
        c.eax = c.eax + 0x4u;  // 006401D5 add eax, 0x04
        goto loc_006401DC;  // 006401D8 jmp 0x006401DC
    }
    c.eax = 0u;  // 006401DA xor eax, eax
loc_006401DC:
    c.esi = R32(c.eax);  // 006401DC mov esi, [eax]
    Push(c, 0xCu);  // 006401DE push 0x0C
    CallAt(c, R32(0x922928u), 0x006401E6);  // 006401E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006401E6 add esp, 0x04
    if (c.eax != 0) {  // 006401EB jz 0x006401FF
        W32(c.eax, 0x7F5BA0u);  // 006401ED mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x63C120u);  // 006401F3 mov dword ptr [eax+0x04], 0x63C120
        W32(c.eax + 0x8u, c.esi);  // 006401FA mov [eax+0x08], esi
        goto loc_00640201;  // 006401FD jmp 0x00640201
    }
    c.eax = 0u;  // 006401FF xor eax, eax
loc_00640201:
    Push(c, 0x0u);  // 00640201 push 0x00
    Push(c, c.eax);  // 00640203 push eax
    Push(c, c.esi);  // 00640204 push esi
    Push(c, 0x0u);  // 00640205 push 0x00
    Push(c, 0x0u);  // 00640207 push 0x00
    Push(c, 0x0u);  // 00640209 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00640211);  // 0064020B call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00640211 add esp, 0x14
    c.ecx = c.esp;  // 00640214 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00640216 mov [esp+0x38], esp
    Push(c, 0x811EC0u);  // 0064021A push 0x811EC0
    CallAt(c, 0x0011EB50, 0x00640224);  // 0064021F call 0x0011EB50
    c.ecx = c.esp + 0x38u;  // 00640224 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00640228 push ecx
    CallAt(c, 0x001AA3B0, 0x0064022E);  // 00640229 call 0x001AA3B0
    c.edx = R32(0x921F04u);  // 0064022E mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 00640234 mov ecx, [edx+0x7F8]
    Push(c, c.eax);  // 0064023A push eax
    Push(c, c.ecx);  // 0064023B push ecx
    CallAt(c, R32(0x922618u), 0x00640242);  // 0064023C call [0x00922618]
    c.eax = R32(0x921F04u);  // 00640242 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00640247 add esp, 0x10
    if (c.eax != 0) {  // 0064024C jz 0x00640253
        c.ecx = c.eax + 0x4u;  // 0064024E lea ecx, [eax+0x04]
        goto loc_00640255;  // 00640251 jmp 0x00640255
    }
    c.ecx = 0u;  // 00640253 xor ecx, ecx
loc_00640255:
    Push(c, c.ecx);  // 00640255 push ecx
    c.ecx = R32(c.ecx);  // 00640256 mov ecx, [ecx]
    c.eax = c.esp;  // 00640258 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0064025A mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0064025E mov [eax], ecx
    CallAt(c, 0x00612FA0, 0x00640265);  // 00640260 call 0x00612FA0
    c.eax = R32(0x921F04u);  // 00640265 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0064026A add esp, 0x04
    if (c.eax != 0) {  // 0064026F jz 0x00640276
        c.eax = c.eax + 0x4u;  // 00640271 add eax, 0x04
        goto loc_00640278;  // 00640274 jmp 0x00640278
    }
    c.eax = 0u;  // 00640276 xor eax, eax
loc_00640278:
    c.esi = R32(c.eax);  // 00640278 mov esi, [eax]
    Push(c, 0xCu);  // 0064027A push 0x0C
    CallAt(c, R32(0x922928u), 0x00640282);  // 0064027C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00640282 add esp, 0x04
    if (c.eax != 0) {  // 00640287 jz 0x0064029B
        W32(c.eax, 0x7F5BA0u);  // 00640289 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x605D20u);  // 0064028F mov dword ptr [eax+0x04], 0x605D20
        W32(c.eax + 0x8u, c.esi);  // 00640296 mov [eax+0x08], esi
        goto loc_0064029D;  // 00640299 jmp 0x0064029D
    }
    c.eax = 0u;  // 0064029B xor eax, eax
loc_0064029D:
    Push(c, 0x0u);  // 0064029D push 0x00
    Push(c, c.eax);  // 0064029F push eax
    Push(c, c.esi);  // 006402A0 push esi
    Push(c, 0x0u);  // 006402A1 push 0x00
    Push(c, 0x0u);  // 006402A3 push 0x00
    Push(c, 0x0u);  // 006402A5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006402AD);  // 006402A7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006402AD add esp, 0x18
    Push(c, 0x80E2A0u);  // 006402B0 push 0x80E2A0
    c.ecx = c.esp + 0x14u;  // 006402B5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006402BE);  // 006402B9 call 0x0011EB50
    Push(c, 0x0u);  // 006402BE push 0x00
    Push(c, 0x0u);  // 006402C0 push 0x00
    Push(c, 0x0u);  // 006402C2 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006402C4 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006402C8 push 0xD786B4C
    Push(c, c.edx);  // 006402CD push edx
    W32(c.esp + 0x88u, 0x4u);  // 006402CE mov dword ptr [esp+0x88], 0x04
    CallAt(c, R32(0x9221C4u), 0x006402DF);  // 006402D9 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 006402DF mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 006402E5 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 006402EB push ecx
    Push(c, c.eax);  // 006402EC push eax
    CallAt(c, R32(0x92252Cu), 0x006402F3);  // 006402ED call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 006402F3 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006402F6 lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.edi);  // 006402FA mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00640303);  // 006402FE call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00640303 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0064030D);  // 00640308 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0064030D add esp, 0x04
    Push(c, 0x80E27Cu);  // 00640310 push 0x80E27C
    c.ecx = c.esp + 0x14u;  // 00640315 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064031E);  // 00640319 call 0x0011EB50
    Push(c, 0x0u);  // 0064031E push 0x00
    Push(c, 0x0u);  // 00640320 push 0x00
    Push(c, 0x0u);  // 00640322 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00640324 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00640328 push 0xD786B4C
    Push(c, c.edx);  // 0064032D push edx
    W32(c.esp + 0x88u, 0x5u);  // 0064032E mov dword ptr [esp+0x88], 0x05
    CallAt(c, R32(0x9221C4u), 0x0064033F);  // 00640339 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 0064033F mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00640345 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 0064034B push ecx
    Push(c, c.eax);  // 0064034C push eax
    CallAt(c, R32(0x92252Cu), 0x00640353);  // 0064034D call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00640353 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00640356 lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.edi);  // 0064035A mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00640363);  // 0064035E call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00640363 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0064036D);  // 00640368 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0064036D mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00640372 add esp, 0x04
    if (c.eax != 0) {  // 00640377 jz 0x0064037E
        c.esi = c.eax + 0x4u;  // 00640379 lea esi, [eax+0x04]
        goto loc_00640380;  // 0064037C jmp 0x00640380
    }
    c.esi = 0u;  // 0064037E xor esi, esi
loc_00640380:
    c.edx = c.esp + 0x34u;  // 00640380 lea edx, [esp+0x34]
    Push(c, 0x80E258u);  // 00640384 push 0x80E258
    Push(c, c.edx);  // 00640389 push edx
    CallAt(c, 0x0011D890, 0x0064038F);  // 0064038A call 0x0011D890
    c.eax = R32(c.eax);  // 0064038F mov eax, [eax]
    c.ecx = R32(c.esi);  // 00640391 mov ecx, [esi]
    Push(c, c.eax);  // 00640393 push eax
    Push(c, c.ecx);  // 00640394 push ecx
    CallAt(c, R32(0x9221A4u), 0x0064039B);  // 00640395 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0064039B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006403A5);  // 006403A0 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 006403A5 mov esi, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 006403AB add esp, 0x14
    if (c.esi != 0) {  // 006403B0 jz 0x006403B7
        c.esi = c.esi + 0x4u;  // 006403B2 add esi, 0x04
        goto loc_006403B9;  // 006403B5 jmp 0x006403B9
    }
    c.esi = 0u;  // 006403B7 xor esi, esi
loc_006403B9:
    c.eax = c.esp + 0x34u;  // 006403B9 lea eax, [esp+0x34]
    Push(c, 0x80E234u);  // 006403BD push 0x80E234
    Push(c, c.eax);  // 006403C2 push eax
    CallAt(c, 0x0011D890, 0x006403C8);  // 006403C3 call 0x0011D890
    c.eax = R32(c.eax);  // 006403C8 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006403CA mov ecx, [esi]
    Push(c, c.eax);  // 006403CC push eax
    Push(c, c.ecx);  // 006403CD push ecx
    CallAt(c, R32(0x9221A4u), 0x006403D4);  // 006403CE call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 006403D4 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006403DE);  // 006403D9 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 006403DE add esp, 0x14
    Push(c, 0x80E214u);  // 006403E1 push 0x80E214
    c.ecx = c.esp + 0x14u;  // 006403E6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006403EF);  // 006403EA call 0x0011EB50
    Push(c, 0x0u);  // 006403EF push 0x00
    Push(c, 0x0u);  // 006403F1 push 0x00
    Push(c, 0x0u);  // 006403F3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006403F5 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006403F9 push 0xD786B4C
    Push(c, c.ecx);  // 006403FE push ecx
    W32(c.esp + 0x88u, 0x6u);  // 006403FF mov dword ptr [esp+0x88], 0x06
    CallAt(c, R32(0x9221C4u), 0x00640410);  // 0064040A call [0x009221C4]
    c.edx = R32(0x921F04u);  // 00640410 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 00640416 mov ecx, [edx+0x7F8]
    Push(c, c.ecx);  // 0064041C push ecx
    Push(c, c.eax);  // 0064041D push eax
    CallAt(c, R32(0x92252Cu), 0x00640424);  // 0064041E call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00640424 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00640427 lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.edi);  // 0064042B mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00640434);  // 0064042F call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00640434 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0064043E);  // 00640439 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0064043E mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00640443 add esp, 0x04
    if (c.eax != 0) {  // 00640448 jz 0x0064044F
        c.esi = c.eax + 0x4u;  // 0064044A lea esi, [eax+0x04]
        goto loc_00640451;  // 0064044D jmp 0x00640451
    }
    c.esi = 0u;  // 0064044F xor esi, esi
loc_00640451:
    c.eax = c.esp + 0x34u;  // 00640451 lea eax, [esp+0x34]
    Push(c, 0x80E1E0u);  // 00640455 push 0x80E1E0
    Push(c, c.eax);  // 0064045A push eax
    CallAt(c, 0x0011D890, 0x00640460);  // 0064045B call 0x0011D890
    c.eax = R32(c.eax);  // 00640460 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00640462 mov ecx, [esi]
    Push(c, c.eax);  // 00640464 push eax
    Push(c, c.ecx);  // 00640465 push ecx
    CallAt(c, R32(0x9221A4u), 0x0064046C);  // 00640466 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0064046C push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00640476);  // 00640471 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 00640476 mov esi, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 0064047C add esp, 0x14
    if (c.esi != 0) {  // 00640481 jz 0x00640488
        c.esi = c.esi + 0x4u;  // 00640483 add esi, 0x04
        goto loc_0064048A;  // 00640486 jmp 0x0064048A
    }
    c.esi = 0u;  // 00640488 xor esi, esi
loc_0064048A:
    c.ecx = c.esp + 0x34u;  // 0064048A lea ecx, [esp+0x34]
    Push(c, 0x80E1BCu);  // 0064048E push 0x80E1BC
    Push(c, c.ecx);  // 00640493 push ecx
    CallAt(c, 0x0011D890, 0x00640499);  // 00640494 call 0x0011D890
    c.eax = R32(c.eax);  // 00640499 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0064049B mov ecx, [esi]
    Push(c, c.eax);  // 0064049D push eax
    Push(c, c.ecx);  // 0064049E push ecx
    CallAt(c, R32(0x9221A4u), 0x006404A5);  // 0064049F call [0x009221A4]
    c.edx = R32(0x921F04u);  // 006404A5 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006404AB mov eax, [edx+0x880]
    Push(c, c.eax);  // 006404B1 push eax
    CallAt(c, R32(0x92250Cu), 0x006404B8);  // 006404B2 call [0x0092250C]
    c.esp = c.esp + 0x14u;  // 006404B8 add esp, 0x14
    Push(c, 0x8120F8u);  // 006404BB push 0x8120F8
    c.ecx = c.esp + 0x14u;  // 006404C0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006404C9);  // 006404C4 call 0x0011EB50
    Push(c, 0x0u);  // 006404C9 push 0x00
    Push(c, 0x0u);  // 006404CB push 0x00
    Push(c, 0x0u);  // 006404CD push 0x00
    c.eax = c.esp + 0x1Cu;  // 006404CF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006404D3 push 0xD786B4C
    Push(c, c.eax);  // 006404D8 push eax
    W32(c.esp + 0x88u, 0x7u);  // 006404D9 mov dword ptr [esp+0x88], 0x07
    CallAt(c, R32(0x9221C4u), 0x006404EA);  // 006404E4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006404EA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006404ED lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006404F1 mov esi, eax
    W32(c.esp + 0x74u, c.edi);  // 006404F3 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x006404FC);  // 006404F7 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006404FC mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00640501 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00640507 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 0064050D push ecx
    Push(c, c.eax);  // 0064050E push eax
    CallAt(c, R32(0x92268Cu), 0x00640515);  // 0064050F call [0x0092268C]
    c.ecx = c.esp + 0x5Cu;  // 00640515 lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 00640519 push esi
    Push(c, c.ecx);  // 0064051A push ecx
    CallAt(c, R32(0x922BA0u), 0x00640521);  // 0064051B call [0x00922BA0]
    c.edx = R32(c.eax);  // 00640521 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 00640523 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00640527 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0064052A mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064052E mov edx, [eax+0x08]
    c.eax = c.esp + 0x70u;  // 00640531 lea eax, [esp+0x70]
    Push(c, c.esi);  // 00640535 push esi
    Push(c, c.eax);  // 00640536 push eax
    W32(c.esp + 0x5Cu, c.edx);  // 00640537 mov [esp+0x5C], edx
    CallAt(c, R32(0x922B20u), 0x00640541);  // 0064053B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00640541 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 00640543 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 00640547 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064054A mov ecx, [0x00921F04]
    W32(c.esp + 0x64u, c.edx);  // 00640550 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 00640554 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00640557 push 0x01
    W32(c.esp + 0x6Cu, c.eax);  // 00640559 mov [esp+0x6C], eax
    c.eax = R32(c.ecx + 0x880u);  // 0064055D mov eax, [ecx+0x880]
    c.edx = c.esp + 0x58u;  // 00640563 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00640567 push edx
    c.ecx = c.esp + 0x68u;  // 00640568 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0064056C push ecx
    Push(c, c.eax);  // 0064056D push eax
    CallAt(c, R32(0x9226F8u), 0x00640574);  // 0064056E call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00640574 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0064057A mov eax, [edx+0x854]
    Push(c, c.eax);  // 00640580 push eax
    CallAt(c, R32(0x92250Cu), 0x00640587);  // 00640581 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00640587 add esp, 0x2C
    Push(c, 0x8120D8u);  // 0064058A push 0x8120D8
    c.ecx = c.esp + 0x14u;  // 0064058F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00640598);  // 00640593 call 0x0011EB50
    Push(c, 0x0u);  // 00640598 push 0x00
    Push(c, 0x0u);  // 0064059A push 0x00
    Push(c, 0x0u);  // 0064059C push 0x00
    W32(c.esp + 0x80u, 0x8u);  // 0064059E mov dword ptr [esp+0x80], 0x08
    Push(c, 0xD786B4Cu);  // 006405A9 push 0xD786B4C
    c.eax = c.esp + 0x20u;  // 006405AE lea eax, [esp+0x20]
    Push(c, c.eax);  // 006405B2 push eax
    CallAt(c, R32(0x9221C4u), 0x006405B9);  // 006405B3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006405B9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006405BC lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006405C0 mov esi, eax
    W32(c.esp + 0x74u, c.edi);  // 006405C2 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x006405CB);  // 006405C6 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006405CB mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006405D0 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 006405D6 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 006405DC push ecx
    Push(c, c.eax);  // 006405DD push eax
    CallAt(c, R32(0x92268Cu), 0x006405E4);  // 006405DE call [0x0092268C]
    c.ecx = c.esp + 0x68u;  // 006405E4 lea ecx, [esp+0x68]
    Push(c, c.esi);  // 006405E8 push esi
    Push(c, c.ecx);  // 006405E9 push ecx
    CallAt(c, R32(0x922BA0u), 0x006405F0);  // 006405EA call [0x00922BA0]
    c.edx = R32(c.eax);  // 006405F0 mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 006405F2 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 006405F6 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 006405F9 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006405FD mov edx, [eax+0x08]
    c.eax = c.esp + 0x64u;  // 00640600 lea eax, [esp+0x64]
    Push(c, c.esi);  // 00640604 push esi
    Push(c, c.eax);  // 00640605 push eax
    W32(c.esp + 0x68u, c.edx);  // 00640606 mov [esp+0x68], edx
    CallAt(c, R32(0x922B20u), 0x00640610);  // 0064060A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00640610 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00640612 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 00640616 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00640619 mov ecx, [0x00921F04]
    W32(c.esp + 0x58u, c.edx);  // 0064061F mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 00640623 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00640626 push 0x01
    W32(c.esp + 0x60u, c.eax);  // 00640628 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x854u);  // 0064062C mov eax, [ecx+0x854]
    c.edx = c.esp + 0x64u;  // 00640632 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00640636 push edx
    c.ecx = c.esp + 0x5Cu;  // 00640637 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0064063B push ecx
    Push(c, c.eax);  // 0064063C push eax
    CallAt(c, R32(0x9226F8u), 0x00640643);  // 0064063D call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00640643 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00640649 mov eax, [edx+0x960]
    Push(c, c.eax);  // 0064064F push eax
    CallAt(c, R32(0x92250Cu), 0x00640656);  // 00640650 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00640656 add esp, 0x2C
    Push(c, 0x8120B8u);  // 00640659 push 0x8120B8
    c.ecx = c.esp + 0x14u;  // 0064065E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00640667);  // 00640662 call 0x0011EB50
    Push(c, 0x0u);  // 00640667 push 0x00
    Push(c, 0x0u);  // 00640669 push 0x00
    Push(c, 0x0u);  // 0064066B push 0x00
    c.eax = c.esp + 0x1Cu;  // 0064066D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00640671 push 0xD786B4C
    Push(c, c.eax);  // 00640676 push eax
    W32(c.esp + 0x88u, 0x9u);  // 00640677 mov dword ptr [esp+0x88], 0x09
    CallAt(c, R32(0x9221C4u), 0x00640688);  // 00640682 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00640688 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0064068B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064068F mov esi, eax
    W32(c.esp + 0x74u, c.edi);  // 00640691 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x0064069A);  // 00640695 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064069A mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064069F mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 006406A5 mov eax, [eax+0x960]
    Push(c, c.ecx);  // 006406AB push ecx
    Push(c, c.eax);  // 006406AC push eax
    CallAt(c, R32(0x92268Cu), 0x006406B3);  // 006406AD call [0x0092268C]
    c.ecx = c.esp + 0x68u;  // 006406B3 lea ecx, [esp+0x68]
    Push(c, c.esi);  // 006406B7 push esi
    Push(c, c.ecx);  // 006406B8 push ecx
    CallAt(c, R32(0x922BA0u), 0x006406BF);  // 006406B9 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006406BF mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 006406C1 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 006406C5 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 006406C8 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006406CC mov edx, [eax+0x08]
    W32(c.esp + 0x60u, c.edx);  // 006406CF mov [esp+0x60], edx
    Push(c, c.esi);  // 006406D3 push esi
    c.eax = c.esp + 0x68u;  // 006406D4 lea eax, [esp+0x68]
    Push(c, c.eax);  // 006406D8 push eax
    CallAt(c, R32(0x922B20u), 0x006406DF);  // 006406D9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006406DF mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 006406E1 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 006406E5 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006406E8 mov ecx, [0x00921F04]
    W32(c.esp + 0x58u, c.edx);  // 006406EE mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 006406F2 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 006406F5 push 0x01
    W32(c.esp + 0x60u, c.eax);  // 006406F7 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x960u);  // 006406FB mov eax, [ecx+0x960]
    c.edx = c.esp + 0x64u;  // 00640701 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00640705 push edx
    c.ecx = c.esp + 0x5Cu;  // 00640706 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0064070A push ecx
    Push(c, c.eax);  // 0064070B push eax
    CallAt(c, R32(0x9226F8u), 0x00640712);  // 0064070C call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00640712 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00640718 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 0064071E push eax
    CallAt(c, R32(0x92250Cu), 0x00640725);  // 0064071F call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00640725 add esp, 0x2C
    Push(c, 0x812098u);  // 00640728 push 0x812098
    c.ecx = c.esp + 0x14u;  // 0064072D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00640736);  // 00640731 call 0x0011EB50
    Push(c, 0x0u);  // 00640736 push 0x00
    Push(c, 0x0u);  // 00640738 push 0x00
    Push(c, 0x0u);  // 0064073A push 0x00
    c.eax = c.esp + 0x1Cu;  // 0064073C lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00640740 push 0xD786B4C
    Push(c, c.eax);  // 00640745 push eax
    W32(c.esp + 0x88u, 0xAu);  // 00640746 mov dword ptr [esp+0x88], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00640757);  // 00640751 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00640757 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0064075A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064075E mov esi, eax
    W32(c.esp + 0x74u, c.edi);  // 00640760 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00640769);  // 00640764 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00640769 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064076E mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8B8u);  // 00640774 mov eax, [eax+0x8B8]
    Push(c, c.ecx);  // 0064077A push ecx
    Push(c, c.eax);  // 0064077B push eax
    CallAt(c, R32(0x92268Cu), 0x00640782);  // 0064077C call [0x0092268C]
    c.ecx = c.esp + 0x68u;  // 00640782 lea ecx, [esp+0x68]
    Push(c, c.esi);  // 00640786 push esi
    Push(c, c.ecx);  // 00640787 push ecx
    CallAt(c, R32(0x922BA0u), 0x0064078E);  // 00640788 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0064078E mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 00640790 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 00640794 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 00640797 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064079B mov edx, [eax+0x08]
    c.eax = c.esp + 0x64u;  // 0064079E lea eax, [esp+0x64]
    Push(c, c.esi);  // 006407A2 push esi
    Push(c, c.eax);  // 006407A3 push eax
    W32(c.esp + 0x68u, c.edx);  // 006407A4 mov [esp+0x68], edx
    CallAt(c, R32(0x922B20u), 0x006407AE);  // 006407A8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006407AE mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 006407B0 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 006407B4 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006407B7 mov ecx, [0x00921F04]
    W32(c.esp + 0x58u, c.edx);  // 006407BD mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 006407C1 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 006407C4 push 0x01
    W32(c.esp + 0x60u, c.eax);  // 006407C6 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x8B8u);  // 006407CA mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x64u;  // 006407D0 lea edx, [esp+0x64]
    Push(c, c.edx);  // 006407D4 push edx
    c.ecx = c.esp + 0x5Cu;  // 006407D5 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 006407D9 push ecx
    Push(c, c.eax);  // 006407DA push eax
    CallAt(c, R32(0x9226F8u), 0x006407E1);  // 006407DB call [0x009226F8]
    c.edx = R32(0x921F04u);  // 006407E1 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 006407E7 mov eax, [edx+0x95C]
    Push(c, c.eax);  // 006407ED push eax
    CallAt(c, R32(0x92250Cu), 0x006407F4);  // 006407EE call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 006407F4 add esp, 0x2C
    Push(c, 0x812078u);  // 006407F7 push 0x812078
    c.ecx = c.esp + 0x14u;  // 006407FC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00640805);  // 00640800 call 0x0011EB50
    Push(c, 0x0u);  // 00640805 push 0x00
    Push(c, 0x0u);  // 00640807 push 0x00
    Push(c, 0x0u);  // 00640809 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0064080B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064080F push 0xD786B4C
    Push(c, c.eax);  // 00640814 push eax
    W32(c.esp + 0x88u, 0xBu);  // 00640815 mov dword ptr [esp+0x88], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00640826);  // 00640820 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00640826 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00640829 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064082D mov esi, eax
    W32(c.esp + 0x74u, c.edi);  // 0064082F mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00640838);  // 00640833 call 0x0011D640
    c.ecx = c.esp + 0x60u;  // 00640838 lea ecx, [esp+0x60]
    Push(c, c.esi);  // 0064083C push esi
    Push(c, c.ecx);  // 0064083D push ecx
    CallAt(c, R32(0x922BA0u), 0x00640844);  // 0064083E call [0x00922BA0]
    c.edx = R32(c.eax);  // 00640844 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00640846 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064084A mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0064084D mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00640851 mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 00640854 lea eax, [esp+0x5C]
    Push(c, c.esi);  // 00640858 push esi
    Push(c, c.eax);  // 00640859 push eax
    W32(c.esp + 0x60u, c.edx);  // 0064085A mov [esp+0x60], edx
    CallAt(c, R32(0x922B20u), 0x00640864);  // 0064085E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00640864 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00640866 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064086A mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064086D mov ecx, [0x00921F04]
    W32(c.esp + 0x50u, c.edx);  // 00640873 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 00640877 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0064087A push 0x01
    W32(c.esp + 0x58u, c.eax);  // 0064087C mov [esp+0x58], eax
    c.eax = R32(c.ecx + 0x95Cu);  // 00640880 mov eax, [ecx+0x95C]
    c.edx = c.esp + 0x5Cu;  // 00640886 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0064088A push edx
    c.ecx = c.esp + 0x54u;  // 0064088B lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0064088F push ecx
    Push(c, c.eax);  // 00640890 push eax
    CallAt(c, R32(0x9226F8u), 0x00640897);  // 00640891 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00640897 mov edx, [0x00921F04]
    c.esp = c.esp + 0x20u;  // 0064089D add esp, 0x20
    Push(c, 0x811EA8u);  // 006408A0 push 0x811EA8
    c.ecx = c.esp + 0x14u;  // 006408A5 lea ecx, [esp+0x14]
    W8(c.edx + 0x260u, uint8_t(0x0u));  // 006408A9 mov byte ptr [edx+0x260], 0x00
    CallAt(c, 0x0011EB50, 0x006408B5);  // 006408B0 call 0x0011EB50
    Push(c, 0x0u);  // 006408B5 push 0x00
    Push(c, 0x0u);  // 006408B7 push 0x00
    Push(c, 0x0u);  // 006408B9 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006408BB lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006408BF push 0xD786B4C
    Push(c, c.eax);  // 006408C4 push eax
    W32(c.esp + 0x88u, 0xCu);  // 006408C5 mov dword ptr [esp+0x88], 0x0C
    CallAt(c, R32(0x9221C4u), 0x006408D6);  // 006408D0 call [0x009221C4]
    c.esi = c.eax;  // 006408D6 mov esi, eax
    c.esp = c.esp + 0x14u;  // 006408D8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006408DB lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 006408DF mov [esp+0x28], esi
    W32(c.esp + 0x74u, c.edi);  // 006408E3 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x006408EC);  // 006408E7 call 0x0011D640
    Push(c, 0x811E90u);  // 006408EC push 0x811E90
    c.ecx = c.esp + 0x14u;  // 006408F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006408FA);  // 006408F5 call 0x0011EB50
    Push(c, 0x0u);  // 006408FA push 0x00
    Push(c, 0x0u);  // 006408FC push 0x00
    Push(c, 0x0u);  // 006408FE push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00640900 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00640904 push 0xD786B4C
    Push(c, c.ecx);  // 00640909 push ecx
    W32(c.esp + 0x88u, 0xDu);  // 0064090A mov dword ptr [esp+0x88], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0064091B);  // 00640915 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064091B add esp, 0x14
    W32(c.esp + 0x2Cu, c.eax);  // 0064091E mov [esp+0x2C], eax
    W32(c.esp + 0x74u, c.edi);  // 00640922 mov [esp+0x74], edi
    c.ecx = c.esp + 0x10u;  // 00640926 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0064092F);  // 0064092A call 0x0011D640
    Push(c, 0x811E78u);  // 0064092F push 0x811E78
    c.ecx = c.esp + 0x14u;  // 00640934 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064093D);  // 00640938 call 0x0011EB50
    Push(c, 0x0u);  // 0064093D push 0x00
    Push(c, 0x0u);  // 0064093F push 0x00
    Push(c, 0x0u);  // 00640941 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00640943 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00640947 push 0xD786B4C
    Push(c, c.edx);  // 0064094C push edx
    W32(c.esp + 0x88u, 0xEu);  // 0064094D mov dword ptr [esp+0x88], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0064095E);  // 00640958 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064095E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00640961 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.eax);  // 00640965 mov [esp+0x30], eax
    W32(c.esp + 0x74u, c.edi);  // 00640969 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00640972);  // 0064096D call 0x0011D640
    Push(c, 0x811E60u);  // 00640972 push 0x811E60
    c.ecx = c.esp + 0x14u;  // 00640977 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00640980);  // 0064097B call 0x0011EB50
    Push(c, 0x0u);  // 00640980 push 0x00
    Push(c, 0x0u);  // 00640982 push 0x00
    Push(c, 0x0u);  // 00640984 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00640986 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064098A push 0xD786B4C
    Push(c, c.eax);  // 0064098F push eax
    W32(c.esp + 0x88u, 0xFu);  // 00640990 mov dword ptr [esp+0x88], 0x0F
    CallAt(c, R32(0x9221C4u), 0x006409A1);  // 0064099B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006409A1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006409A4 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.eax);  // 006409A8 mov [esp+0x34], eax
    W32(c.esp + 0x74u, c.edi);  // 006409AC mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x006409B5);  // 006409B0 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006409B5 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006409BC jz 0x006409C3
        c.eax = c.eax + 0x4u;  // 006409BE add eax, 0x04
        goto loc_006409C5;  // 006409C1 jmp 0x006409C5
    }
    c.eax = 0u;  // 006409C3 xor eax, eax
loc_006409C5:
    LoadSS(c, 0, R32(0x83EBA8u));  // 006409C5 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x10u;  // 006409CD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006409D1 push ecx
    c.edx = c.esp + 0x18u;  // 006409D2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006409D6 push edx
    c.ecx = c.esp + 0x20u;  // 006409D7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006409DB push ecx
    c.edx = c.esp + 0x28u;  // 006409DC lea edx, [esp+0x28]
    Push(c, c.edx);  // 006409E0 push edx
    c.ecx = c.esp + 0x30u;  // 006409E1 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006409E5 push ecx
    c.edx = c.esp + 0x38u;  // 006409E6 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006409EA push edx
    c.edx = R32(c.eax);  // 006409EB mov edx, [eax]
    c.ecx = c.esp + 0x40u;  // 006409ED lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006409F1 push ecx
    Push(c, c.ecx);  // 006409F2 push ecx
    c.ecx = c.esp;  // 006409F3 mov ecx, esp
    W32(c.esp + 0x58u, c.esp);  // 006409F5 mov [esp+0x58], esp
    Push(c, 0x174D40u);  // 006409F9 push 0x174D40
    Push(c, 0x0u);  // 006409FE push 0x00
    Push(c, 0x0u);  // 00640A00 push 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00640A02 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00640A08 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 00640A10 push 0x00
    c.ebp = 0xC8u;  // 00640A12 mov ebp, 0xC8
    c.ebx = 0xA0739854u;  // 00640A17 mov ebx, 0xA0739854
    Push(c, 0x0u);  // 00640A1C push 0x00
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00640A1E movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, 0x32u);  // 00640A24 mov dword ptr [esp+0x4C], 0x32
    W32(c.esp + 0x50u, 0x1F4u);  // 00640A2C mov dword ptr [esp+0x50], 0x1F4
    W32(c.esp + 0x54u, c.ebp);  // 00640A34 mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebx);  // 00640A38 mov [esp+0x58], ebx
    W32(c.ecx, c.edx);  // 00640A3C mov [ecx], edx
    CallAt(c, 0x0045AB20, 0x00640A43);  // 00640A3E call 0x0045AB20
    c.eax = R32(0x921F04u);  // 00640A43 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 00640A48 add esp, 0x34
    if (c.eax != 0) {  // 00640A4D jz 0x00640A54
        c.ecx = c.eax + 0x4u;  // 00640A4F lea ecx, [eax+0x04]
        goto loc_00640A56;  // 00640A52 jmp 0x00640A56
    }
    c.ecx = 0u;  // 00640A54 xor ecx, ecx
loc_00640A56:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00640A56 movss xmm0, dword ptr [0x0083EBA8]
    c.eax = c.esp + 0x28u;  // 00640A5E lea eax, [esp+0x28]
    Push(c, c.eax);  // 00640A62 push eax
    c.edx = c.esp + 0x28u;  // 00640A63 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00640A67 push edx
    c.eax = c.esp + 0x28u;  // 00640A68 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00640A6C push eax
    c.edx = c.esp + 0x28u;  // 00640A6D lea edx, [esp+0x28]
    Push(c, c.edx);  // 00640A71 push edx
    c.eax = c.esp + 0x28u;  // 00640A72 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00640A76 push eax
    c.edx = c.esp + 0x28u;  // 00640A77 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00640A7B push edx
    c.eax = c.esp + 0x44u;  // 00640A7C lea eax, [esp+0x44]
    Push(c, c.eax);  // 00640A80 push eax
    Push(c, c.ecx);  // 00640A81 push ecx
    c.ecx = R32(c.ecx);  // 00640A82 mov ecx, [ecx]
    c.eax = c.esp;  // 00640A84 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 00640A86 mov [esp+0x58], esp
    Push(c, 0x174D40u);  // 00640A8A push 0x174D40
    Push(c, 0x0u);  // 00640A8F push 0x00
    Push(c, 0x0u);  // 00640A91 push 0x00
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00640A93 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00640A99 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 00640AA1 push 0x00
    Push(c, 0x0u);  // 00640AA3 push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00640AA5 movss [esp+0x58], xmm0
    W32(c.esp + 0x54u, 0x32u);  // 00640AAB mov dword ptr [esp+0x54], 0x32
    W32(c.esp + 0x50u, 0x1F4u);  // 00640AB3 mov dword ptr [esp+0x50], 0x1F4
    W32(c.esp + 0x4Cu, c.ebp);  // 00640ABB mov [esp+0x4C], ebp
    W32(c.esp + 0x48u, c.ebx);  // 00640ABF mov [esp+0x48], ebx
    W32(c.eax, c.ecx);  // 00640AC3 mov [eax], ecx
    CallAt(c, 0x0045AB20, 0x00640ACA);  // 00640AC5 call 0x0045AB20
    c.eax = R32(0x921F04u);  // 00640ACA mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 00640ACF add esp, 0x34
    if (c.eax != 0) {  // 00640AD4 jz 0x00640ADB
        c.ecx = c.eax + 0x4u;  // 00640AD6 lea ecx, [eax+0x04]
        goto loc_00640ADD;  // 00640AD9 jmp 0x00640ADD
    }
    c.ecx = 0u;  // 00640ADB xor ecx, ecx
loc_00640ADD:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00640ADD movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x2Cu;  // 00640AE5 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00640AE9 push edx
    c.eax = c.esp + 0x2Cu;  // 00640AEA lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00640AEE push eax
    c.edx = c.esp + 0x2Cu;  // 00640AEF lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00640AF3 push edx
    c.eax = c.esp + 0x2Cu;  // 00640AF4 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00640AF8 push eax
    c.edx = c.esp + 0x2Cu;  // 00640AF9 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00640AFD push edx
    c.eax = c.esp + 0x2Cu;  // 00640AFE lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00640B02 push eax
    c.edx = c.esp + 0x48u;  // 00640B03 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00640B07 push edx
    Push(c, c.ecx);  // 00640B08 push ecx
    c.ecx = R32(c.ecx);  // 00640B09 mov ecx, [ecx]
    c.eax = c.esp;  // 00640B0B mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 00640B0D mov [esp+0x58], esp
    Push(c, 0x174D40u);  // 00640B11 push 0x174D40
    Push(c, 0x0u);  // 00640B16 push 0x00
    Push(c, 0x0u);  // 00640B18 push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00640B1A movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00640B20 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 00640B28 push 0x00
    Push(c, 0x0u);  // 00640B2A push 0x00
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00640B2C movss [esp+0x5C], xmm0
    W32(c.esp + 0x58u, 0x32u);  // 00640B32 mov dword ptr [esp+0x58], 0x32
    W32(c.esp + 0x54u, 0x1F4u);  // 00640B3A mov dword ptr [esp+0x54], 0x1F4
    W32(c.esp + 0x50u, c.ebp);  // 00640B42 mov [esp+0x50], ebp
    W32(c.esp + 0x4Cu, c.ebx);  // 00640B46 mov [esp+0x4C], ebx
    W32(c.eax, c.ecx);  // 00640B4A mov [eax], ecx
    CallAt(c, 0x0045AB20, 0x00640B51);  // 00640B4C call 0x0045AB20
    c.eax = R32(0x921F04u);  // 00640B51 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 00640B56 add esp, 0x34
    if (c.eax != 0) {  // 00640B5B jz 0x00640B62
        c.ecx = c.eax + 0x4u;  // 00640B5D lea ecx, [eax+0x04]
        goto loc_00640B64;  // 00640B60 jmp 0x00640B64
    }
    c.ecx = 0u;  // 00640B62 xor ecx, ecx
loc_00640B64:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00640B64 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x30u;  // 00640B6C lea edx, [esp+0x30]
    Push(c, c.edx);  // 00640B70 push edx
    c.eax = c.esp + 0x30u;  // 00640B71 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00640B75 push eax
    c.edx = c.esp + 0x30u;  // 00640B76 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00640B7A push edx
    c.eax = c.esp + 0x30u;  // 00640B7B lea eax, [esp+0x30]
    Push(c, c.eax);  // 00640B7F push eax
    c.edx = c.esp + 0x30u;  // 00640B80 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00640B84 push edx
    c.eax = c.esp + 0x30u;  // 00640B85 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00640B89 push eax
    c.edx = c.esp + 0x4Cu;  // 00640B8A lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00640B8E push edx
    Push(c, c.ecx);  // 00640B8F push ecx
    c.ecx = R32(c.ecx);  // 00640B90 mov ecx, [ecx]
    c.eax = c.esp;  // 00640B92 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 00640B94 mov [esp+0x58], esp
    Push(c, 0x174D40u);  // 00640B98 push 0x174D40
    Push(c, 0x0u);  // 00640B9D push 0x00
    Push(c, 0x0u);  // 00640B9F push 0x00
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00640BA1 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00640BA7 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 00640BAF push 0x00
    Push(c, 0x0u);  // 00640BB1 push 0x00
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00640BB3 movss [esp+0x60], xmm0
    W32(c.esp + 0x5Cu, 0x32u);  // 00640BB9 mov dword ptr [esp+0x5C], 0x32
    W32(c.esp + 0x58u, 0x1F4u);  // 00640BC1 mov dword ptr [esp+0x58], 0x1F4
    W32(c.esp + 0x54u, c.ebp);  // 00640BC9 mov [esp+0x54], ebp
    W32(c.esp + 0x50u, c.ebx);  // 00640BCD mov [esp+0x50], ebx
    W32(c.eax, c.ecx);  // 00640BD1 mov [eax], ecx
    CallAt(c, 0x0045AB20, 0x00640BD8);  // 00640BD3 call 0x0045AB20
    c.esp = c.esp + 0x34u;  // 00640BD8 add esp, 0x34
    Push(c, 0x811E44u);  // 00640BDB push 0x811E44
    c.ecx = c.esp + 0x14u;  // 00640BE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00640BE9);  // 00640BE4 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00640BE9 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00640BEF mov eax, [edx+0x880]
    Push(c, 0x0u);  // 00640BF5 push 0x00
    Push(c, 0x0u);  // 00640BF7 push 0x00
    c.ecx = c.esp + 0x18u;  // 00640BF9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00640BFD push ecx
    Push(c, c.eax);  // 00640BFE push eax
    W32(c.esp + 0x84u, 0x10u);  // 00640BFF mov dword ptr [esp+0x84], 0x10
    CallAt(c, R32(0x92220Cu), 0x00640C10);  // 00640C0A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00640C10 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00640C13 lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.edi);  // 00640C17 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00640C20);  // 00640C1B call 0x0011D640
    c.eax = 0x596979D8u;  // 00640C20 mov eax, 0x596979D8
    Push(c, c.eax);  // 00640C25 push eax
    Push(c, c.ecx);  // 00640C26 push ecx
    c.eax = c.esp;  // 00640C27 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00640C29 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00640C2D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00640C34);  // 00640C2F call 0x0011E570
    c.eax = R32(0x921F04u);  // 00640C34 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00640C39 add esp, 0x08
    if (c.eax != 0) {  // 00640C3E jz 0x00640C45
        c.eax = c.eax + 0x4u;  // 00640C40 add eax, 0x04
        goto loc_00640C47;  // 00640C43 jmp 0x00640C47
    }
    c.eax = 0u;  // 00640C45 xor eax, eax
loc_00640C47:
    c.esi = R32(c.eax);  // 00640C47 mov esi, [eax]
    Push(c, 0xCu);  // 00640C49 push 0x0C
    CallAt(c, R32(0x922928u), 0x00640C51);  // 00640C4B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00640C51 add esp, 0x04
    if (c.eax != 0) {  // 00640C56 jz 0x00640C6A
        W32(c.eax, 0x7F5BA0u);  // 00640C58 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x632BA0u);  // 00640C5E mov dword ptr [eax+0x04], 0x632BA0
        W32(c.eax + 0x8u, c.esi);  // 00640C65 mov [eax+0x08], esi
        goto loc_00640C6C;  // 00640C68 jmp 0x00640C6C
    }
    c.eax = 0u;  // 00640C6A xor eax, eax
loc_00640C6C:
    Push(c, 0x0u);  // 00640C6C push 0x00
    Push(c, c.eax);  // 00640C6E push eax
    Push(c, c.esi);  // 00640C6F push esi
    Push(c, 0x0u);  // 00640C70 push 0x00
    Push(c, 0x0u);  // 00640C72 push 0x00
    Push(c, 0x0u);  // 00640C74 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00640C7C);  // 00640C76 call [0x0092216C]
    c.ecx = R32(c.esp + 0x84u);  // 00640C7C mov ecx, [esp+0x84]
    c.esp = c.esp + 0x18u;  // 00640C83 add esp, 0x18
    c.edi = Pop(c);  // 00640C86 pop edi
    c.esi = Pop(c);  // 00640C87 pop esi
    c.ebp = Pop(c);  // 00640C88 pop ebp
    W32(c.fs_base, c.ecx);  // 00640C89 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00640C90 pop ebx
    c.esp = c.esp + 0x68u;  // 00640C91 add esp, 0x68
    return Ret(c);  // 00640C94 ret
}

// BroLvl_piano_lupo__event3_wave2_end_WaitLoop_64B4D0 (0064B4D0): a piece of Bro_piano_lupo__event3_wave2_end (+0x2E0); the texts PanzerIV_ev8_4, ev8_tankpath_4, PanzerIV_ev8, PanzerIV_ev8_5, ev8_tankpath_5, SQD_HAW_SUP_09_SquadCover, SQD_DEN_SUP_06_LetEmHaveI, PanzerIV_ev8_1, ev8_tankpath_1, PanzerIV_ev8_2, ev8_tankpath_2, PanzerIV_ev8_3, ev8_tankpath_3, SQD_HAW_MVT_08_MoveMove, SQD_BLO_TAC_01_ActionLeft, PanzerIV_ev8_6, ev8_tankpath_6, PanzerIV_ev8_7, ev8_tankpath_7, PanzerIV_ev8_8, ev8_tankpath_8, SQD_BLO_TAC_04_EstablishA, SQD_BLO_INA_02_Incoming, SQD_BLO_TAC_02_ActionRigh, ev8_baz_last_hope, ev8_front_door, PIA_E08L16_BLO_GETOUTTATH, PIA_E08L17_BLO_FALLBACKTO, PIA_E08L19_HAW_TheRadiosU, targetname, ev8_naval_goal10, ev8_bunker_mg_node_rear2; calls ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread, ScriptString_Release, Scr_Wait, Scr_WaitTill; the script interface's 0x922928, 0x92216C, 0x92220C, 0x9221A4, 0x9221C4, 0x922540, 0x9227B0, 0x922574, 0x922730, 0x9221CC, 0x922688; a loop; an SEH frame
void BroLvl_piano_lupo__event3_wave2_end_WaitLoop_64B4D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0064B4D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0064B4D6 push 0xFFFFFFFF
    Push(c, 0x3579DDu);  // 0064B4D8 push 0x3579DD
    Push(c, c.eax);  // 0064B4DD push eax
    c.eax = R32(0x921F04u);  // 0064B4DE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0064B4E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0064B4EA sub esp, 0x1C
    Push(c, c.ebx);  // 0064B4ED push ebx
    c.ebx = 0x1u;  // 0064B4EE mov ebx, 0x01
    W32(c.eax + 0x9ACu, c.ebx);  // 0064B4F3 mov [eax+0x9AC], ebx
    c.ecx = R32(0x921F04u);  // 0064B4F9 mov ecx, [0x00921F04]
    c.eax = 0x8u;  // 0064B4FF mov eax, 0x08
    W32(c.ecx + 0x860u, c.eax);  // 0064B504 mov [ecx+0x860], eax
    c.edx = R32(0x921F04u);  // 0064B50A mov edx, [0x00921F04]
    W32(c.edx + 0x860u, c.eax);  // 0064B510 mov [edx+0x860], eax
    c.eax = R32(0x921F04u);  // 0064B516 mov eax, [0x00921F04]
    ua = c.eax;
    Push(c, c.esi);  // 0064B51D push esi
    Push(c, c.edi);  // 0064B51E push edi
    if (ua != 0) {  // 0064B51F jz 0x0064B526
        c.eax = c.eax + 0x4u;  // 0064B521 add eax, 0x04
        goto loc_0064B528;  // 0064B524 jmp 0x0064B528
    }
    c.eax = 0u;  // 0064B526 xor eax, eax
loc_0064B528:
    c.esi = R32(c.eax);  // 0064B528 mov esi, [eax]
    Push(c, 0xCu);  // 0064B52A push 0x0C
    CallAt(c, R32(0x922928u), 0x0064B532);  // 0064B52C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064B532 add esp, 0x04
    if (c.eax != 0) {  // 0064B537 jz 0x0064B54B
        W32(c.eax, 0x7F5BA0u);  // 0064B539 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62E140u);  // 0064B53F mov dword ptr [eax+0x04], 0x62E140
        W32(c.eax + 0x8u, c.esi);  // 0064B546 mov [eax+0x08], esi
        goto loc_0064B54D;  // 0064B549 jmp 0x0064B54D
    }
    c.eax = 0u;  // 0064B54B xor eax, eax
loc_0064B54D:
    Push(c, 0x0u);  // 0064B54D push 0x00
    Push(c, c.eax);  // 0064B54F push eax
    Push(c, c.esi);  // 0064B550 push esi
    Push(c, 0x0u);  // 0064B551 push 0x00
    Push(c, 0x0u);  // 0064B553 push 0x00
    Push(c, 0x0u);  // 0064B555 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064B55D);  // 0064B557 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064B55D mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064B562 add esp, 0x18
    if (c.eax != 0) {  // 0064B567 jz 0x0064B56E
        c.esi = c.eax + 0x4u;  // 0064B569 lea esi, [eax+0x04]
        goto loc_0064B570;  // 0064B56C jmp 0x0064B570
    }
    c.esi = 0u;  // 0064B56E xor esi, esi
loc_0064B570:
    Push(c, c.ecx);  // 0064B570 push ecx
    W32(c.esp + 0x18u, c.esp);  // 0064B571 mov [esp+0x18], esp
    c.eax = c.esp;  // 0064B575 mov eax, esp
    Push(c, c.ecx);  // 0064B577 push ecx
    c.ecx = c.esp;  // 0064B578 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0064B57A mov [esp+0x1C], esp
    Push(c, 0x80F790u);  // 0064B57E push 0x80F790
    W32(c.eax, 0x7u);  // 0064B583 mov dword ptr [eax], 0x07
    CallAt(c, 0x0011EB50, 0x0064B58E);  // 0064B589 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0064B58E mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0064B593 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0064B599 push eax
    Push(c, c.ecx);  // 0064B59A push ecx
    Push(c, c.ecx);  // 0064B59B push ecx
    c.ecx = c.esp;  // 0064B59C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0064B59E mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0064B5A2 push 0x922E90
    W32(c.esp + 0x48u, 0x0u);  // 0064B5A7 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D5E0, 0x0064B5B4);  // 0064B5AF call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0064B5B4 mov edx, [0x00922EA4]
    c.eax = 0x3E8u;  // 0064B5BA mov eax, 0x3E8
    Push(c, c.eax);  // 0064B5BF push eax
    Push(c, c.edx);  // 0064B5C0 push edx
    Push(c, c.ecx);  // 0064B5C1 push ecx
    c.ecx = c.esp;  // 0064B5C2 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064B5C4 mov [esp+0x2C], esp
    Push(c, 0x812B50u);  // 0064B5C8 push 0x812B50
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0064B5CD mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011EB50, 0x0064B5D6);  // 0064B5D1 call 0x0011EB50
    Push(c, c.ecx);  // 0064B5D6 push ecx
    c.ecx = c.esp;  // 0064B5D7 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0064B5D9 mov [esp+0x48], esp
    Push(c, 0x811984u);  // 0064B5DD push 0x811984
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 0064B5E2 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x0064B5EC);  // 0064B5E7 call 0x0011EB50
    Push(c, c.ecx);  // 0064B5EC push ecx
    c.ecx = R32(c.esi);  // 0064B5ED mov ecx, [esi]
    c.eax = c.esp;  // 0064B5EF mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 0064B5F1 lea edx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 0064B5F5 mov [esp+0x4C], esp
    c.esi = c.esi | 0xFFFFFFFFu;  // 0064B5F9 or esi, 0xFFFFFFFF
    Push(c, c.edx);  // 0064B5FC push edx
    W32(c.eax, c.ecx);  // 0064B5FD mov [eax], ecx
    W32(c.esp + 0x5Cu, c.esi);  // 0064B5FF mov [esp+0x5C], esi
    CallAt(c, 0x006397F0, 0x0064B608);  // 0064B603 call 0x006397F0
    c.eax = R32(0x921F04u);  // 0064B608 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0064B60D add esp, 0x2C
    if (c.eax != 0) {  // 0064B612 jz 0x0064B619
        c.edi = c.eax + 0x4u;  // 0064B614 lea edi, [eax+0x04]
        goto loc_0064B61B;  // 0064B617 jmp 0x0064B61B
    }
    c.edi = 0u;  // 0064B619 xor edi, edi
loc_0064B61B:
    Push(c, c.ecx);  // 0064B61B push ecx
    W32(c.esp + 0x28u, c.esp);  // 0064B61C mov [esp+0x28], esp
    c.eax = c.esp;  // 0064B620 mov eax, esp
    Push(c, c.ecx);  // 0064B622 push ecx
    c.ecx = c.esp;  // 0064B623 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064B625 mov [esp+0x2C], esp
    Push(c, 0x80F780u);  // 0064B629 push 0x80F780
    W32(c.eax, 0x7u);  // 0064B62E mov dword ptr [eax], 0x07
    CallAt(c, 0x0011EB50, 0x0064B639);  // 0064B634 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0064B639 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0064B63E mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0064B644 push eax
    Push(c, c.ecx);  // 0064B645 push ecx
    Push(c, c.ecx);  // 0064B646 push ecx
    c.ecx = c.esp;  // 0064B647 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0064B649 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0064B64D push 0x922E90
    W32(c.esp + 0x48u, 0x3u);  // 0064B652 mov dword ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D5E0, 0x0064B65F);  // 0064B65A call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0064B65F mov edx, [0x00922EA4]
    c.eax = 0x3E8u;  // 0064B665 mov eax, 0x3E8
    Push(c, c.eax);  // 0064B66A push eax
    Push(c, c.edx);  // 0064B66B push edx
    Push(c, c.ecx);  // 0064B66C push ecx
    c.ecx = c.esp;  // 0064B66D mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064B66F mov [esp+0x30], esp
    Push(c, 0x812B40u);  // 0064B673 push 0x812B40
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 0064B678 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011EB50, 0x0064B682);  // 0064B67D call 0x0011EB50
    Push(c, c.ecx);  // 0064B682 push ecx
    c.ecx = c.esp;  // 0064B683 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064B685 mov [esp+0x30], esp
    Push(c, 0x811984u);  // 0064B689 push 0x811984
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 0064B68E mov byte ptr [esp+0x58], 0x05
    CallAt(c, 0x0011EB50, 0x0064B698);  // 0064B693 call 0x0011EB50
    Push(c, c.ecx);  // 0064B698 push ecx
    c.ecx = R32(c.edi);  // 0064B699 mov ecx, [edi]
    c.eax = c.esp;  // 0064B69B mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 0064B69D lea edx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 0064B6A1 mov [esp+0x4C], esp
    Push(c, c.edx);  // 0064B6A5 push edx
    W32(c.eax, c.ecx);  // 0064B6A6 mov [eax], ecx
    W32(c.esp + 0x5Cu, c.esi);  // 0064B6A8 mov [esp+0x5C], esi
    CallAt(c, 0x006397F0, 0x0064B6B1);  // 0064B6AC call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0064B6B1 add esp, 0x2C
    Push(c, 0x80A908u);  // 0064B6B4 push 0x80A908
    c.ecx = c.esp + 0x10u;  // 0064B6B9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064B6C2);  // 0064B6BD call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0064B6C2 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0064B6C7 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 0064B6CD push 0x00
    Push(c, 0x0u);  // 0064B6CF push 0x00
    c.ecx = c.esp + 0x14u;  // 0064B6D1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064B6D5 push ecx
    Push(c, c.eax);  // 0064B6D6 push eax
    W32(c.esp + 0x40u, 0x6u);  // 0064B6D7 mov dword ptr [esp+0x40], 0x06
    CallAt(c, R32(0x92220Cu), 0x0064B6E5);  // 0064B6DF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064B6E5 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0064B6E8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064B6EC mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064B6F5);  // 0064B6F0 call 0x0011D640
    Push(c, 0x40400000u);  // 0064B6F5 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0064B6FF);  // 0064B6FA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0064B6FF add esp, 0x04
    Push(c, 0x80A464u);  // 0064B702 push 0x80A464
    c.ecx = c.esp + 0x10u;  // 0064B707 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064B710);  // 0064B70B call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0064B710 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0064B716 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 0064B71C push 0x00
    Push(c, 0x0u);  // 0064B71E push 0x00
    c.ecx = c.esp + 0x14u;  // 0064B720 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064B724 push ecx
    Push(c, c.eax);  // 0064B725 push eax
    W32(c.esp + 0x40u, 0x7u);  // 0064B726 mov dword ptr [esp+0x40], 0x07
    CallAt(c, R32(0x92220Cu), 0x0064B734);  // 0064B72E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064B734 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0064B737 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064B73B mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064B744);  // 0064B73F call 0x0011D640
    Push(c, 0x3F800000u);  // 0064B744 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0064B74E);  // 0064B749 call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 0064B74E mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x930u);  // 0064B754 mov eax, [ecx+0x930]
    c.edx = 0u;  // 0064B75A xor edx, edx
    c.esp = c.esp + 0x4u;  // 0064B75C add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0064B761 setnle dl
    c.eax = c.edx;  // 0064B764 mov eax, edx
    if (c.eax == 0) goto loc_0064B796;  // 0064B768 jz 0x0064B796
    c.ebx = c.ebx;  // 0064B76A lea ebx, [ebx]
loc_0064B770:
    Push(c, 0x40400000u);  // 0064B770 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0064B77A);  // 0064B775 call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 0064B77A mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x930u);  // 0064B780 mov eax, [ecx+0x930]
    c.edx = 0u;  // 0064B786 xor edx, edx
    c.esp = c.esp + 0x4u;  // 0064B788 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0064B78D setnle dl
    c.eax = c.edx;  // 0064B790 mov eax, edx
    if (c.eax != 0) goto loc_0064B770;  // 0064B794 jnz 0x0064B770
loc_0064B796:
    W32(c.ecx + 0x9ACu, 0x2u);  // 0064B796 mov dword ptr [ecx+0x9AC], 0x02
    c.eax = R32(0x921F04u);  // 0064B7A0 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0064B7A7 jz 0x0064B7AE
        c.eax = c.eax + 0x4u;  // 0064B7A9 add eax, 0x04
        goto loc_0064B7B0;  // 0064B7AC jmp 0x0064B7B0
    }
    c.eax = 0u;  // 0064B7AE xor eax, eax
loc_0064B7B0:
    c.eax = R32(c.eax);  // 0064B7B0 mov eax, [eax]
    Push(c, 0x8C36767Fu);  // 0064B7B2 push 0x8C36767F
    Push(c, c.eax);  // 0064B7B7 push eax
    CallAt(c, R32(0x9221A4u), 0x0064B7BE);  // 0064B7B8 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064B7BE mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064B7C3 add esp, 0x08
    if (c.eax != 0) {  // 0064B7C8 jz 0x0064B7CF
        c.edi = c.eax + 0x4u;  // 0064B7CA lea edi, [eax+0x04]
        goto loc_0064B7D1;  // 0064B7CD jmp 0x0064B7D1
    }
    c.edi = 0u;  // 0064B7CF xor edi, edi
loc_0064B7D1:
    Push(c, c.ecx);  // 0064B7D1 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0064B7D2 mov [esp+0x28], esp
    c.eax = c.esp;  // 0064B7D6 mov eax, esp
    Push(c, c.ecx);  // 0064B7D8 push ecx
    c.ecx = c.esp;  // 0064B7D9 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064B7DB mov [esp+0x2C], esp
    Push(c, 0x80F7C0u);  // 0064B7DF push 0x80F7C0
    W32(c.eax, 0x7u);  // 0064B7E4 mov dword ptr [eax], 0x07
    CallAt(c, 0x0011EB50, 0x0064B7EF);  // 0064B7EA call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0064B7EF mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0064B7F4 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0064B7FA push eax
    Push(c, c.ecx);  // 0064B7FB push ecx
    Push(c, c.ecx);  // 0064B7FC push ecx
    c.ecx = c.esp;  // 0064B7FD mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0064B7FF mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0064B803 push 0x922E90
    W32(c.esp + 0x48u, 0x8u);  // 0064B808 mov dword ptr [esp+0x48], 0x08
    CallAt(c, 0x0011D5E0, 0x0064B815);  // 0064B810 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0064B815 mov edx, [0x00922EA4]
    c.eax = 0x3E8u;  // 0064B81B mov eax, 0x3E8
    Push(c, c.eax);  // 0064B820 push eax
    Push(c, c.edx);  // 0064B821 push edx
    Push(c, c.ecx);  // 0064B822 push ecx
    c.ecx = c.esp;  // 0064B823 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064B825 mov [esp+0x30], esp
    Push(c, 0x812B30u);  // 0064B829 push 0x812B30
    W8(c.esp + 0x54u, uint8_t(0x9u));  // 0064B82E mov byte ptr [esp+0x54], 0x09
    CallAt(c, 0x0011EB50, 0x0064B838);  // 0064B833 call 0x0011EB50
    Push(c, c.ecx);  // 0064B838 push ecx
    c.ecx = c.esp;  // 0064B839 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064B83B mov [esp+0x30], esp
    Push(c, 0x811984u);  // 0064B83F push 0x811984
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 0064B844 mov byte ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011EB50, 0x0064B84E);  // 0064B849 call 0x0011EB50
    Push(c, c.ecx);  // 0064B84E push ecx
    c.ecx = R32(c.edi);  // 0064B84F mov ecx, [edi]
    c.eax = c.esp;  // 0064B851 mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 0064B853 lea edx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 0064B857 mov [esp+0x4C], esp
    Push(c, c.edx);  // 0064B85B push edx
    W32(c.eax, c.ecx);  // 0064B85C mov [eax], ecx
    W32(c.esp + 0x5Cu, c.esi);  // 0064B85E mov [esp+0x5C], esi
    CallAt(c, 0x006397F0, 0x0064B867);  // 0064B862 call 0x006397F0
    c.eax = R32(0x921F04u);  // 0064B867 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0064B86C add esp, 0x2C
    if (c.eax != 0) {  // 0064B871 jz 0x0064B878
        c.edi = c.eax + 0x4u;  // 0064B873 lea edi, [eax+0x04]
        goto loc_0064B87A;  // 0064B876 jmp 0x0064B87A
    }
    c.edi = 0u;  // 0064B878 xor edi, edi
loc_0064B87A:
    Push(c, c.ecx);  // 0064B87A push ecx
    W32(c.esp + 0x28u, c.esp);  // 0064B87B mov [esp+0x28], esp
    c.eax = c.esp;  // 0064B87F mov eax, esp
    Push(c, c.ecx);  // 0064B881 push ecx
    c.ecx = c.esp;  // 0064B882 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064B884 mov [esp+0x2C], esp
    Push(c, 0x80F7B0u);  // 0064B888 push 0x80F7B0
    W32(c.eax, 0x7u);  // 0064B88D mov dword ptr [eax], 0x07
    CallAt(c, 0x0011EB50, 0x0064B898);  // 0064B893 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0064B898 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0064B89D mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0064B8A3 push eax
    Push(c, c.ecx);  // 0064B8A4 push ecx
    Push(c, c.ecx);  // 0064B8A5 push ecx
    c.ecx = c.esp;  // 0064B8A6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0064B8A8 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0064B8AC push 0x922E90
    W32(c.esp + 0x48u, 0xBu);  // 0064B8B1 mov dword ptr [esp+0x48], 0x0B
    CallAt(c, 0x0011D5E0, 0x0064B8BE);  // 0064B8B9 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0064B8BE mov edx, [0x00922EA4]
    c.eax = 0x3E8u;  // 0064B8C4 mov eax, 0x3E8
    Push(c, c.eax);  // 0064B8C9 push eax
    Push(c, c.edx);  // 0064B8CA push edx
    Push(c, c.ecx);  // 0064B8CB push ecx
    c.ecx = c.esp;  // 0064B8CC mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064B8CE mov [esp+0x30], esp
    Push(c, 0x812B20u);  // 0064B8D2 push 0x812B20
    W8(c.esp + 0x54u, uint8_t(0xCu));  // 0064B8D7 mov byte ptr [esp+0x54], 0x0C
    CallAt(c, 0x0011EB50, 0x0064B8E1);  // 0064B8DC call 0x0011EB50
    Push(c, c.ecx);  // 0064B8E1 push ecx
    c.ecx = c.esp;  // 0064B8E2 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064B8E4 mov [esp+0x30], esp
    Push(c, 0x811984u);  // 0064B8E8 push 0x811984
    W8(c.esp + 0x58u, uint8_t(0xDu));  // 0064B8ED mov byte ptr [esp+0x58], 0x0D
    CallAt(c, 0x0011EB50, 0x0064B8F7);  // 0064B8F2 call 0x0011EB50
    Push(c, c.ecx);  // 0064B8F7 push ecx
    c.ecx = R32(c.edi);  // 0064B8F8 mov ecx, [edi]
    c.eax = c.esp;  // 0064B8FA mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 0064B8FC lea edx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 0064B900 mov [esp+0x4C], esp
    Push(c, c.edx);  // 0064B904 push edx
    W32(c.eax, c.ecx);  // 0064B905 mov [eax], ecx
    W32(c.esp + 0x5Cu, c.esi);  // 0064B907 mov [esp+0x5C], esi
    CallAt(c, 0x006397F0, 0x0064B910);  // 0064B90B call 0x006397F0
    c.eax = R32(0x921F04u);  // 0064B910 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0064B915 add esp, 0x2C
    if (c.eax != 0) {  // 0064B91A jz 0x0064B921
        c.edi = c.eax + 0x4u;  // 0064B91C lea edi, [eax+0x04]
        goto loc_0064B923;  // 0064B91F jmp 0x0064B923
    }
    c.edi = 0u;  // 0064B921 xor edi, edi
loc_0064B923:
    Push(c, c.ecx);  // 0064B923 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0064B924 mov [esp+0x28], esp
    c.eax = c.esp;  // 0064B928 mov eax, esp
    Push(c, c.ecx);  // 0064B92A push ecx
    c.ecx = c.esp;  // 0064B92B mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064B92D mov [esp+0x2C], esp
    Push(c, 0x80F7A0u);  // 0064B931 push 0x80F7A0
    W32(c.eax, 0x7u);  // 0064B936 mov dword ptr [eax], 0x07
    CallAt(c, 0x0011EB50, 0x0064B941);  // 0064B93C call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0064B941 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0064B946 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0064B94C push eax
    Push(c, c.ecx);  // 0064B94D push ecx
    Push(c, c.ecx);  // 0064B94E push ecx
    c.ecx = c.esp;  // 0064B94F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0064B951 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0064B955 push 0x922E90
    W32(c.esp + 0x48u, 0xEu);  // 0064B95A mov dword ptr [esp+0x48], 0x0E
    CallAt(c, 0x0011D5E0, 0x0064B967);  // 0064B962 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0064B967 mov edx, [0x00922EA4]
    c.eax = 0x3E8u;  // 0064B96D mov eax, 0x3E8
    Push(c, c.eax);  // 0064B972 push eax
    Push(c, c.edx);  // 0064B973 push edx
    Push(c, c.ecx);  // 0064B974 push ecx
    c.ecx = c.esp;  // 0064B975 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064B977 mov [esp+0x30], esp
    Push(c, 0x812B10u);  // 0064B97B push 0x812B10
    W8(c.esp + 0x54u, uint8_t(0xFu));  // 0064B980 mov byte ptr [esp+0x54], 0x0F
    CallAt(c, 0x0011EB50, 0x0064B98A);  // 0064B985 call 0x0011EB50
    Push(c, c.ecx);  // 0064B98A push ecx
    c.ecx = c.esp;  // 0064B98B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064B98D mov [esp+0x30], esp
    Push(c, 0x811984u);  // 0064B991 push 0x811984
    W8(c.esp + 0x58u, uint8_t(0x10u));  // 0064B996 mov byte ptr [esp+0x58], 0x10
    CallAt(c, 0x0011EB50, 0x0064B9A0);  // 0064B99B call 0x0011EB50
    Push(c, c.ecx);  // 0064B9A0 push ecx
    c.ecx = R32(c.edi);  // 0064B9A1 mov ecx, [edi]
    c.eax = c.esp;  // 0064B9A3 mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 0064B9A5 lea edx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 0064B9A9 mov [esp+0x4C], esp
    Push(c, c.edx);  // 0064B9AD push edx
    W32(c.eax, c.ecx);  // 0064B9AE mov [eax], ecx
    W32(c.esp + 0x5Cu, c.esi);  // 0064B9B0 mov [esp+0x5C], esi
    CallAt(c, 0x006397F0, 0x0064B9B9);  // 0064B9B4 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0064B9B9 add esp, 0x2C
    Push(c, 0x80ADF8u);  // 0064B9BC push 0x80ADF8
    c.ecx = c.esp + 0x10u;  // 0064B9C1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064B9CA);  // 0064B9C5 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0064B9CA mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0064B9CF mov eax, [eax+0x880]
    Push(c, 0x0u);  // 0064B9D5 push 0x00
    Push(c, 0x0u);  // 0064B9D7 push 0x00
    c.ecx = c.esp + 0x14u;  // 0064B9D9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064B9DD push ecx
    Push(c, c.eax);  // 0064B9DE push eax
    W32(c.esp + 0x40u, 0x11u);  // 0064B9DF mov dword ptr [esp+0x40], 0x11
    CallAt(c, R32(0x92220Cu), 0x0064B9ED);  // 0064B9E7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064B9ED add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0064B9F0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064B9F4 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064B9FD);  // 0064B9F8 call 0x0011D640
    Push(c, 0x40400000u);  // 0064B9FD push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0064BA07);  // 0064BA02 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0064BA07 add esp, 0x04
    Push(c, 0x7F587Cu);  // 0064BA0A push 0x7F587C
    c.ecx = c.esp + 0x10u;  // 0064BA0F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064BA18);  // 0064BA13 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0064BA18 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0064BA1E mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0064BA24 push 0x00
    Push(c, 0x0u);  // 0064BA26 push 0x00
    c.ecx = c.esp + 0x14u;  // 0064BA28 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064BA2C push ecx
    Push(c, c.eax);  // 0064BA2D push eax
    W32(c.esp + 0x40u, 0x12u);  // 0064BA2E mov dword ptr [esp+0x40], 0x12
    CallAt(c, R32(0x92220Cu), 0x0064BA3C);  // 0064BA36 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064BA3C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0064BA3F lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064BA43 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064BA4C);  // 0064BA47 call 0x0011D640
    Push(c, 0x40A00000u);  // 0064BA4C push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0064BA56);  // 0064BA51 call 0x0011E4F0
    Push(c, 0x3F800000u);  // 0064BA56 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0064BA60);  // 0064BA5B call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 0064BA60 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x930u);  // 0064BA66 mov eax, [ecx+0x930]
    c.edx = 0u;  // 0064BA6C xor edx, edx
    c.esp = c.esp + 0x8u;  // 0064BA6E add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x2u)) ? 1u : 0u);  // 0064BA74 setnle dl
    c.eax = c.edx;  // 0064BA77 mov eax, edx
    if (c.eax == 0) goto loc_0064BAA7;  // 0064BA7B jz 0x0064BAA7
    c.ecx = c.ecx;  // 0064BA7D lea ecx, [ecx]
loc_0064BA80:
    Push(c, 0x40400000u);  // 0064BA80 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0064BA8A);  // 0064BA85 call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 0064BA8A mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x930u);  // 0064BA90 mov eax, [ecx+0x930]
    c.edx = 0u;  // 0064BA96 xor edx, edx
    c.esp = c.esp + 0x4u;  // 0064BA98 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x2u)) ? 1u : 0u);  // 0064BA9E setnle dl
    c.eax = c.edx;  // 0064BAA1 mov eax, edx
    if (c.eax != 0) goto loc_0064BA80;  // 0064BAA5 jnz 0x0064BA80
loc_0064BAA7:
    W32(c.ecx + 0x9ACu, 0x3u);  // 0064BAA7 mov dword ptr [ecx+0x9AC], 0x03
    c.eax = R32(0x921F04u);  // 0064BAB1 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0064BAB8 jz 0x0064BABF
        c.eax = c.eax + 0x4u;  // 0064BABA add eax, 0x04
        goto loc_0064BAC1;  // 0064BABD jmp 0x0064BAC1
    }
    c.eax = 0u;  // 0064BABF xor eax, eax
loc_0064BAC1:
    c.eax = R32(c.eax);  // 0064BAC1 mov eax, [eax]
    Push(c, 0x8C36757Fu);  // 0064BAC3 push 0x8C36757F
    Push(c, c.eax);  // 0064BAC8 push eax
    CallAt(c, R32(0x9221A4u), 0x0064BACF);  // 0064BAC9 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064BACF mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064BAD4 add esp, 0x08
    if (c.eax != 0) {  // 0064BAD9 jz 0x0064BAE0
        c.edi = c.eax + 0x4u;  // 0064BADB lea edi, [eax+0x04]
        goto loc_0064BAE2;  // 0064BADE jmp 0x0064BAE2
    }
    c.edi = 0u;  // 0064BAE0 xor edi, edi
loc_0064BAE2:
    Push(c, c.ecx);  // 0064BAE2 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0064BAE3 mov [esp+0x28], esp
    c.eax = c.esp;  // 0064BAE7 mov eax, esp
    Push(c, c.ecx);  // 0064BAE9 push ecx
    c.ecx = c.esp;  // 0064BAEA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064BAEC mov [esp+0x2C], esp
    Push(c, 0x80F770u);  // 0064BAF0 push 0x80F770
    W32(c.eax, 0x7u);  // 0064BAF5 mov dword ptr [eax], 0x07
    CallAt(c, 0x0011EB50, 0x0064BB00);  // 0064BAFB call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0064BB00 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0064BB05 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0064BB0B push eax
    Push(c, c.ecx);  // 0064BB0C push ecx
    Push(c, c.ecx);  // 0064BB0D push ecx
    c.ecx = c.esp;  // 0064BB0E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0064BB10 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0064BB14 push 0x922E90
    W32(c.esp + 0x48u, 0x13u);  // 0064BB19 mov dword ptr [esp+0x48], 0x13
    CallAt(c, 0x0011D5E0, 0x0064BB26);  // 0064BB21 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0064BB26 mov edx, [0x00922EA4]
    c.eax = 0x3E8u;  // 0064BB2C mov eax, 0x3E8
    Push(c, c.eax);  // 0064BB31 push eax
    Push(c, c.edx);  // 0064BB32 push edx
    Push(c, c.ecx);  // 0064BB33 push ecx
    c.ecx = c.esp;  // 0064BB34 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064BB36 mov [esp+0x30], esp
    Push(c, 0x812B00u);  // 0064BB3A push 0x812B00
    W8(c.esp + 0x54u, uint8_t(0x14u));  // 0064BB3F mov byte ptr [esp+0x54], 0x14
    CallAt(c, 0x0011EB50, 0x0064BB49);  // 0064BB44 call 0x0011EB50
    Push(c, c.ecx);  // 0064BB49 push ecx
    c.ecx = c.esp;  // 0064BB4A mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064BB4C mov [esp+0x30], esp
    Push(c, 0x811984u);  // 0064BB50 push 0x811984
    W8(c.esp + 0x58u, uint8_t(0x15u));  // 0064BB55 mov byte ptr [esp+0x58], 0x15
    CallAt(c, 0x0011EB50, 0x0064BB5F);  // 0064BB5A call 0x0011EB50
    Push(c, c.ecx);  // 0064BB5F push ecx
    c.ecx = R32(c.edi);  // 0064BB60 mov ecx, [edi]
    c.eax = c.esp;  // 0064BB62 mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 0064BB64 lea edx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 0064BB68 mov [esp+0x4C], esp
    Push(c, c.edx);  // 0064BB6C push edx
    W32(c.eax, c.ecx);  // 0064BB6D mov [eax], ecx
    W32(c.esp + 0x5Cu, c.esi);  // 0064BB6F mov [esp+0x5C], esi
    CallAt(c, 0x006397F0, 0x0064BB78);  // 0064BB73 call 0x006397F0
    c.eax = R32(0x921F04u);  // 0064BB78 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0064BB7D add esp, 0x2C
    if (c.eax != 0) {  // 0064BB82 jz 0x0064BB89
        c.edi = c.eax + 0x4u;  // 0064BB84 lea edi, [eax+0x04]
        goto loc_0064BB8B;  // 0064BB87 jmp 0x0064BB8B
    }
    c.edi = 0u;  // 0064BB89 xor edi, edi
loc_0064BB8B:
    Push(c, c.ecx);  // 0064BB8B push ecx
    W32(c.esp + 0x28u, c.esp);  // 0064BB8C mov [esp+0x28], esp
    c.eax = c.esp;  // 0064BB90 mov eax, esp
    Push(c, c.ecx);  // 0064BB92 push ecx
    c.ecx = c.esp;  // 0064BB93 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064BB95 mov [esp+0x2C], esp
    Push(c, 0x80F760u);  // 0064BB99 push 0x80F760
    W32(c.eax, 0x7u);  // 0064BB9E mov dword ptr [eax], 0x07
    CallAt(c, 0x0011EB50, 0x0064BBA9);  // 0064BBA4 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0064BBA9 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0064BBAE mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0064BBB4 push eax
    Push(c, c.ecx);  // 0064BBB5 push ecx
    Push(c, c.ecx);  // 0064BBB6 push ecx
    c.ecx = c.esp;  // 0064BBB7 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0064BBB9 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0064BBBD push 0x922E90
    W32(c.esp + 0x48u, 0x16u);  // 0064BBC2 mov dword ptr [esp+0x48], 0x16
    CallAt(c, 0x0011D5E0, 0x0064BBCF);  // 0064BBCA call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0064BBCF mov edx, [0x00922EA4]
    c.eax = 0x3E8u;  // 0064BBD5 mov eax, 0x3E8
    Push(c, c.eax);  // 0064BBDA push eax
    Push(c, c.edx);  // 0064BBDB push edx
    Push(c, c.ecx);  // 0064BBDC push ecx
    c.ecx = c.esp;  // 0064BBDD mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064BBDF mov [esp+0x30], esp
    Push(c, 0x812AF0u);  // 0064BBE3 push 0x812AF0
    W8(c.esp + 0x54u, uint8_t(0x17u));  // 0064BBE8 mov byte ptr [esp+0x54], 0x17
    CallAt(c, 0x0011EB50, 0x0064BBF2);  // 0064BBED call 0x0011EB50
    Push(c, c.ecx);  // 0064BBF2 push ecx
    c.ecx = c.esp;  // 0064BBF3 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064BBF5 mov [esp+0x30], esp
    Push(c, 0x811984u);  // 0064BBF9 push 0x811984
    W8(c.esp + 0x58u, uint8_t(0x18u));  // 0064BBFE mov byte ptr [esp+0x58], 0x18
    CallAt(c, 0x0011EB50, 0x0064BC08);  // 0064BC03 call 0x0011EB50
    Push(c, c.ecx);  // 0064BC08 push ecx
    c.ecx = R32(c.edi);  // 0064BC09 mov ecx, [edi]
    c.eax = c.esp;  // 0064BC0B mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 0064BC0D lea edx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 0064BC11 mov [esp+0x4C], esp
    Push(c, c.edx);  // 0064BC15 push edx
    W32(c.eax, c.ecx);  // 0064BC16 mov [eax], ecx
    W32(c.esp + 0x5Cu, c.esi);  // 0064BC18 mov [esp+0x5C], esi
    CallAt(c, 0x006397F0, 0x0064BC21);  // 0064BC1C call 0x006397F0
    c.eax = R32(0x921F04u);  // 0064BC21 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0064BC26 add esp, 0x2C
    if (c.eax != 0) {  // 0064BC2B jz 0x0064BC32
        c.edi = c.eax + 0x4u;  // 0064BC2D lea edi, [eax+0x04]
        goto loc_0064BC34;  // 0064BC30 jmp 0x0064BC34
    }
    c.edi = 0u;  // 0064BC32 xor edi, edi
loc_0064BC34:
    Push(c, c.ecx);  // 0064BC34 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0064BC35 mov [esp+0x28], esp
    c.eax = c.esp;  // 0064BC39 mov eax, esp
    Push(c, c.ecx);  // 0064BC3B push ecx
    c.ecx = c.esp;  // 0064BC3C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064BC3E mov [esp+0x2C], esp
    Push(c, 0x80F750u);  // 0064BC42 push 0x80F750
    W32(c.eax, 0x7u);  // 0064BC47 mov dword ptr [eax], 0x07
    CallAt(c, 0x0011EB50, 0x0064BC52);  // 0064BC4D call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0064BC52 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0064BC57 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0064BC5D push eax
    Push(c, c.ecx);  // 0064BC5E push ecx
    Push(c, c.ecx);  // 0064BC5F push ecx
    c.ecx = c.esp;  // 0064BC60 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0064BC62 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0064BC66 push 0x922E90
    W32(c.esp + 0x48u, 0x19u);  // 0064BC6B mov dword ptr [esp+0x48], 0x19
    CallAt(c, 0x0011D5E0, 0x0064BC78);  // 0064BC73 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0064BC78 mov edx, [0x00922EA4]
    c.eax = 0x3E8u;  // 0064BC7E mov eax, 0x3E8
    Push(c, c.eax);  // 0064BC83 push eax
    Push(c, c.edx);  // 0064BC84 push edx
    Push(c, c.ecx);  // 0064BC85 push ecx
    c.ecx = c.esp;  // 0064BC86 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064BC88 mov [esp+0x30], esp
    Push(c, 0x812AE0u);  // 0064BC8C push 0x812AE0
    W8(c.esp + 0x54u, uint8_t(0x1Au));  // 0064BC91 mov byte ptr [esp+0x54], 0x1A
    CallAt(c, 0x0011EB50, 0x0064BC9B);  // 0064BC96 call 0x0011EB50
    Push(c, c.ecx);  // 0064BC9B push ecx
    c.ecx = c.esp;  // 0064BC9C mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0064BC9E mov [esp+0x30], esp
    Push(c, 0x811984u);  // 0064BCA2 push 0x811984
    W8(c.esp + 0x58u, uint8_t(0x1Bu));  // 0064BCA7 mov byte ptr [esp+0x58], 0x1B
    CallAt(c, 0x0011EB50, 0x0064BCB1);  // 0064BCAC call 0x0011EB50
    Push(c, c.ecx);  // 0064BCB1 push ecx
    c.ecx = R32(c.edi);  // 0064BCB2 mov ecx, [edi]
    c.eax = c.esp;  // 0064BCB4 mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 0064BCB6 lea edx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 0064BCBA mov [esp+0x4C], esp
    Push(c, c.edx);  // 0064BCBE push edx
    W32(c.eax, c.ecx);  // 0064BCBF mov [eax], ecx
    W32(c.esp + 0x5Cu, c.esi);  // 0064BCC1 mov [esp+0x5C], esi
    CallAt(c, 0x006397F0, 0x0064BCCA);  // 0064BCC5 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0064BCCA add esp, 0x2C
    Push(c, 0x7F5844u);  // 0064BCCD push 0x7F5844
    c.ecx = c.esp + 0x10u;  // 0064BCD2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064BCDB);  // 0064BCD6 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0064BCDB mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0064BCE0 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 0064BCE6 push 0x00
    Push(c, 0x0u);  // 0064BCE8 push 0x00
    c.ecx = c.esp + 0x14u;  // 0064BCEA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064BCEE push ecx
    Push(c, c.eax);  // 0064BCEF push eax
    W32(c.esp + 0x40u, 0x1Cu);  // 0064BCF0 mov dword ptr [esp+0x40], 0x1C
    CallAt(c, R32(0x92220Cu), 0x0064BCFE);  // 0064BCF8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064BCFE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0064BD01 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064BD05 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064BD0E);  // 0064BD09 call 0x0011D640
    Push(c, 0x40000000u);  // 0064BD0E push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0064BD18);  // 0064BD13 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0064BD18 add esp, 0x04
    Push(c, 0x7F599Cu);  // 0064BD1B push 0x7F599C
    c.ecx = c.esp + 0x10u;  // 0064BD20 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064BD29);  // 0064BD24 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0064BD29 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0064BD2F mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0064BD35 push 0x00
    Push(c, 0x0u);  // 0064BD37 push 0x00
    c.ecx = c.esp + 0x14u;  // 0064BD39 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064BD3D push ecx
    Push(c, c.eax);  // 0064BD3E push eax
    W32(c.esp + 0x40u, 0x1Du);  // 0064BD3F mov dword ptr [esp+0x40], 0x1D
    CallAt(c, R32(0x92220Cu), 0x0064BD4D);  // 0064BD47 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064BD4D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0064BD50 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064BD54 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064BD5D);  // 0064BD58 call 0x0011D640
    Push(c, 0x40400000u);  // 0064BD5D push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0064BD67);  // 0064BD62 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0064BD67 add esp, 0x04
    Push(c, 0x8089E8u);  // 0064BD6A push 0x8089E8
    c.ecx = c.esp + 0x10u;  // 0064BD6F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064BD78);  // 0064BD73 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0064BD78 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0064BD7E mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0064BD84 push 0x00
    Push(c, 0x0u);  // 0064BD86 push 0x00
    c.ecx = c.esp + 0x14u;  // 0064BD88 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064BD8C push ecx
    Push(c, c.eax);  // 0064BD8D push eax
    W32(c.esp + 0x40u, 0x1Eu);  // 0064BD8E mov dword ptr [esp+0x40], 0x1E
    CallAt(c, R32(0x92220Cu), 0x0064BD9C);  // 0064BD96 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064BD9C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0064BD9F lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064BDA3 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064BDAC);  // 0064BDA7 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0064BDAC mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x930u);  // 0064BDB2 mov eax, [ecx+0x930]
    c.edx = 0u;  // 0064BDB8 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0064BDBC setnle dl
    c.eax = c.edx;  // 0064BDBF mov eax, edx
    if (c.eax == 0) goto loc_0064BDEB;  // 0064BDC3 jz 0x0064BDEB
loc_0064BDC5:
    Push(c, 0x40400000u);  // 0064BDC5 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0064BDCF);  // 0064BDCA call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 0064BDCF mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x930u);  // 0064BDD5 mov eax, [ecx+0x930]
    c.edx = 0u;  // 0064BDDB xor edx, edx
    c.esp = c.esp + 0x4u;  // 0064BDDD add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0064BDE2 setnle dl
    c.eax = c.edx;  // 0064BDE5 mov eax, edx
    if (c.eax != 0) goto loc_0064BDC5;  // 0064BDE9 jnz 0x0064BDC5
loc_0064BDEB:
    c.ecx = R32(c.ecx + 0x4u);  // 0064BDEB mov ecx, [ecx+0x04]
    Push(c, 0x5EB15302u);  // 0064BDEE push 0x5EB15302
    Push(c, c.ecx);  // 0064BDF3 push ecx
    CallAt(c, R32(0x9221A4u), 0x0064BDFA);  // 0064BDF4 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064BDFA mov eax, [0x00921F04]
    W8(c.eax + 0x935u, uint8_t(0x0u));  // 0064BDFF mov byte ptr [eax+0x935], 0x00
    c.eax = R32(0x921F04u);  // 0064BE06 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064BE0B add esp, 0x08
    if (c.eax != 0) {  // 0064BE10 jz 0x0064BE17
        c.eax = c.eax + 0x4u;  // 0064BE12 add eax, 0x04
        goto loc_0064BE19;  // 0064BE15 jmp 0x0064BE19
    }
    c.eax = 0u;  // 0064BE17 xor eax, eax
loc_0064BE19:
    c.edi = R32(c.eax);  // 0064BE19 mov edi, [eax]
    Push(c, 0xCu);  // 0064BE1B push 0x0C
    CallAt(c, R32(0x922928u), 0x0064BE23);  // 0064BE1D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064BE23 add esp, 0x04
    if (c.eax != 0) {  // 0064BE28 jz 0x0064BE3C
        W32(c.eax, 0x7F5BA0u);  // 0064BE2A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x623A60u);  // 0064BE30 mov dword ptr [eax+0x04], 0x623A60
        W32(c.eax + 0x8u, c.edi);  // 0064BE37 mov [eax+0x08], edi
        goto loc_0064BE3E;  // 0064BE3A jmp 0x0064BE3E
    }
    c.eax = 0u;  // 0064BE3C xor eax, eax
loc_0064BE3E:
    Push(c, 0x0u);  // 0064BE3E push 0x00
    Push(c, c.eax);  // 0064BE40 push eax
    Push(c, c.edi);  // 0064BE41 push edi
    Push(c, 0x0u);  // 0064BE42 push 0x00
    Push(c, 0x0u);  // 0064BE44 push 0x00
    Push(c, 0x0u);  // 0064BE46 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064BE4E);  // 0064BE48 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064BE4E add esp, 0x18
    Push(c, 0x812ACCu);  // 0064BE51 push 0x812ACC
    c.ecx = c.esp + 0x10u;  // 0064BE56 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064BE5F);  // 0064BE5A call 0x0011EB50
    Push(c, 0x0u);  // 0064BE5F push 0x00
    Push(c, 0x0u);  // 0064BE61 push 0x00
    Push(c, 0x0u);  // 0064BE63 push 0x00
    c.ecx = c.esp + 0x18u;  // 0064BE65 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0064BE69 push 0xD786B4C
    Push(c, c.ecx);  // 0064BE6E push ecx
    W32(c.esp + 0x44u, 0x1Fu);  // 0064BE6F mov dword ptr [esp+0x44], 0x1F
    CallAt(c, R32(0x9221C4u), 0x0064BE7D);  // 0064BE77 call [0x009221C4]
    Push(c, c.eax);  // 0064BE7D push eax
    CallAt(c, R32(0x922540u), 0x0064BE84);  // 0064BE7E call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0064BE84 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0064BE87 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064BE8B mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064BE94);  // 0064BE8F call 0x0011D640
    Push(c, 0x8129E0u);  // 0064BE94 push 0x8129E0
    c.ecx = c.esp + 0x10u;  // 0064BE99 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064BEA2);  // 0064BE9D call 0x0011EB50
    Push(c, 0x0u);  // 0064BEA2 push 0x00
    Push(c, 0x0u);  // 0064BEA4 push 0x00
    Push(c, 0x0u);  // 0064BEA6 push 0x00
    c.edx = c.esp + 0x18u;  // 0064BEA8 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0064BEAC push 0xD786B4C
    Push(c, c.edx);  // 0064BEB1 push edx
    W32(c.esp + 0x44u, 0x20u);  // 0064BEB2 mov dword ptr [esp+0x44], 0x20
    CallAt(c, R32(0x9221C4u), 0x0064BEC0);  // 0064BEBA call [0x009221C4]
    Push(c, 0x3DCCCCCDu);  // 0064BEC0 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 0064BEC5 push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 0064BECA push 0x3F000000
    Push(c, 0xC2B40000u);  // 0064BECF push 0xC2B40000
    Push(c, c.eax);  // 0064BED4 push eax
    CallAt(c, R32(0x9227B0u), 0x0064BEDB);  // 0064BED5 call [0x009227B0]
    c.esp = c.esp + 0x28u;  // 0064BEDB add esp, 0x28
    c.ecx = c.esp + 0xCu;  // 0064BEDE lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064BEE2 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064BEEB);  // 0064BEE6 call 0x0011D640
    Push(c, 0x8129E0u);  // 0064BEEB push 0x8129E0
    c.ecx = c.esp + 0x10u;  // 0064BEF0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064BEF9);  // 0064BEF4 call 0x0011EB50
    Push(c, 0x0u);  // 0064BEF9 push 0x00
    Push(c, 0x0u);  // 0064BEFB push 0x00
    Push(c, 0x0u);  // 0064BEFD push 0x00
    c.eax = c.esp + 0x18u;  // 0064BEFF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0064BF03 push 0xD786B4C
    Push(c, c.eax);  // 0064BF08 push eax
    W32(c.esp + 0x44u, 0x21u);  // 0064BF09 mov dword ptr [esp+0x44], 0x21
    CallAt(c, R32(0x9221C4u), 0x0064BF17);  // 0064BF11 call [0x009221C4]
    Push(c, c.eax);  // 0064BF17 push eax
    CallAt(c, R32(0x922574u), 0x0064BF1E);  // 0064BF18 call [0x00922574]
    c.esp = c.esp + 0x18u;  // 0064BF1E add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0064BF21 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064BF25 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064BF2E);  // 0064BF29 call 0x0011D640
    Push(c, 0x812AB0u);  // 0064BF2E push 0x812AB0
    c.ecx = c.esp + 0x10u;  // 0064BF33 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064BF3C);  // 0064BF37 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0064BF3C mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x854u);  // 0064BF42 mov eax, [ecx+0x854]
    Push(c, 0x0u);  // 0064BF48 push 0x00
    Push(c, 0x87C3B29Fu);  // 0064BF4A push 0x87C3B29F
    c.edx = c.esp + 0x14u;  // 0064BF4F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0064BF53 push edx
    Push(c, c.eax);  // 0064BF54 push eax
    W32(c.esp + 0x40u, 0x22u);  // 0064BF55 mov dword ptr [esp+0x40], 0x22
    CallAt(c, R32(0x92220Cu), 0x0064BF63);  // 0064BF5D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064BF63 add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0xCu;  // 0064BF68 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0064BF6C setnz bl
    W32(c.esp + 0x30u, c.esi);  // 0064BF6F mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064BF78);  // 0064BF73 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0064BF7A jz 0x0064BF9F
        c.eax = 0x87C3B29Fu;  // 0064BF7C mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0064BF81 push eax
        Push(c, c.ecx);  // 0064BF82 push ecx
        c.ecx = R32(0x921F04u);  // 0064BF83 mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x854u);  // 0064BF89 mov edx, [ecx+0x854]
        c.eax = c.esp;  // 0064BF8F mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0064BF91 mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 0064BF95 mov [eax], edx
        CallAt(c, 0x0011E570, 0x0064BF9C);  // 0064BF97 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0064BF9C add esp, 0x08
    }
    Push(c, 0x812A94u);  // 0064BF9F push 0x812A94
    c.ecx = c.esp + 0x10u;  // 0064BFA4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064BFAD);  // 0064BFA8 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0064BFAD mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 0064BFB2 mov eax, [eax+0x854]
    Push(c, 0x0u);  // 0064BFB8 push 0x00
    Push(c, 0x87C3B29Fu);  // 0064BFBA push 0x87C3B29F
    c.ecx = c.esp + 0x14u;  // 0064BFBF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064BFC3 push ecx
    Push(c, c.eax);  // 0064BFC4 push eax
    W32(c.esp + 0x40u, 0x23u);  // 0064BFC5 mov dword ptr [esp+0x40], 0x23
    CallAt(c, R32(0x92220Cu), 0x0064BFD3);  // 0064BFCD call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064BFD3 add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0xCu;  // 0064BFD8 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0064BFDC setnz bl
    W32(c.esp + 0x30u, c.esi);  // 0064BFDF mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064BFE8);  // 0064BFE3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0064BFEA jz 0x0064C00F
        c.edx = R32(0x921F04u);  // 0064BFEC mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0064BFF2 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0064BFF7 push eax
        Push(c, c.ecx);  // 0064BFF8 push ecx
        c.ecx = R32(c.edx + 0x854u);  // 0064BFF9 mov ecx, [edx+0x854]
        c.eax = c.esp;  // 0064BFFF mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0064C001 mov [esp+0x2C], esp
        W32(c.eax, c.ecx);  // 0064C005 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0064C00C);  // 0064C007 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0064C00C add esp, 0x08
    }
    Push(c, 0x812A78u);  // 0064C00F push 0x812A78
    c.ecx = c.esp + 0x10u;  // 0064C014 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064C01D);  // 0064C018 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0064C01D mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0064C023 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0064C029 push 0x00
    Push(c, 0x87C3B29Fu);  // 0064C02B push 0x87C3B29F
    c.ecx = c.esp + 0x14u;  // 0064C030 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064C034 push ecx
    Push(c, c.eax);  // 0064C035 push eax
    W32(c.esp + 0x40u, 0x24u);  // 0064C036 mov dword ptr [esp+0x40], 0x24
    CallAt(c, R32(0x92220Cu), 0x0064C044);  // 0064C03E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064C044 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0064C047 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 0064C04B mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064C054);  // 0064C04F call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064C054 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0064C05B jz 0x0064C062
        c.eax = c.eax + 0x4u;  // 0064C05D add eax, 0x04
        goto loc_0064C064;  // 0064C060 jmp 0x0064C064
    }
    c.eax = 0u;  // 0064C062 xor eax, eax
loc_0064C064:
    c.eax = R32(c.eax);  // 0064C064 mov eax, [eax]
    Push(c, 0x9AB264E4u);  // 0064C066 push 0x9AB264E4
    Push(c, c.eax);  // 0064C06B push eax
    CallAt(c, R32(0x9221A4u), 0x0064C072);  // 0064C06C call [0x009221A4]
    c.edx = R32(0x921F04u);  // 0064C072 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0064C078 mov eax, [edx+0x880]
    Push(c, c.eax);  // 0064C07E push eax
    CallAt(c, R32(0x922730u), 0x0064C085);  // 0064C07F call [0x00922730]
    c.eax = R32(0x921F04u);  // 0064C085 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0064C08A add esp, 0x0C
    if (c.eax != 0) {  // 0064C08F jz 0x0064C096
        c.eax = c.eax + 0x4u;  // 0064C091 add eax, 0x04
        goto loc_0064C098;  // 0064C094 jmp 0x0064C098
    }
    c.eax = 0u;  // 0064C096 xor eax, eax
loc_0064C098:
    c.edi = R32(c.eax);  // 0064C098 mov edi, [eax]
    Push(c, 0xCu);  // 0064C09A push 0x0C
    CallAt(c, R32(0x922928u), 0x0064C0A2);  // 0064C09C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064C0A2 add esp, 0x04
    if (c.eax != 0) {  // 0064C0A7 jz 0x0064C0BB
        W32(c.eax, 0x7F5BA0u);  // 0064C0A9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608150u);  // 0064C0AF mov dword ptr [eax+0x04], 0x608150
        W32(c.eax + 0x8u, c.edi);  // 0064C0B6 mov [eax+0x08], edi
        goto loc_0064C0BD;  // 0064C0B9 jmp 0x0064C0BD
    }
    c.eax = 0u;  // 0064C0BB xor eax, eax
loc_0064C0BD:
    Push(c, 0x0u);  // 0064C0BD push 0x00
    Push(c, c.eax);  // 0064C0BF push eax
    Push(c, c.edi);  // 0064C0C0 push edi
    Push(c, 0x0u);  // 0064C0C1 push 0x00
    Push(c, 0x0u);  // 0064C0C3 push 0x00
    Push(c, 0x0u);  // 0064C0C5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064C0CD);  // 0064C0C7 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064C0CD mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064C0D2 add esp, 0x18
    if (c.eax != 0) {  // 0064C0D7 jz 0x0064C0DE
        c.eax = c.eax + 0x4u;  // 0064C0D9 add eax, 0x04
        goto loc_0064C0E0;  // 0064C0DC jmp 0x0064C0E0
    }
    c.eax = 0u;  // 0064C0DE xor eax, eax
loc_0064C0E0:
    c.eax = R32(c.eax);  // 0064C0E0 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0064C0E2 push 0xD52CC6B7
    Push(c, c.eax);  // 0064C0E7 push eax
    CallAt(c, R32(0x9221A4u), 0x0064C0EE);  // 0064C0E8 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064C0EE mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064C0F3 add esp, 0x08
    if (c.eax != 0) {  // 0064C0F8 jz 0x0064C0FF
        c.eax = c.eax + 0x4u;  // 0064C0FA add eax, 0x04
        goto loc_0064C101;  // 0064C0FD jmp 0x0064C101
    }
    c.eax = 0u;  // 0064C0FF xor eax, eax
loc_0064C101:
    c.eax = R32(c.eax);  // 0064C101 mov eax, [eax]
    Push(c, 0x13D37340u);  // 0064C103 push 0x13D37340
    Push(c, c.eax);  // 0064C108 push eax
    CallAt(c, R32(0x9221A4u), 0x0064C10F);  // 0064C109 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064C10F mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064C114 add esp, 0x08
    if (c.eax != 0) {  // 0064C119 jz 0x0064C120
        c.eax = c.eax + 0x4u;  // 0064C11B add eax, 0x04
        goto loc_0064C122;  // 0064C11E jmp 0x0064C122
    }
    c.eax = 0u;  // 0064C120 xor eax, eax
loc_0064C122:
    c.edi = R32(c.eax);  // 0064C122 mov edi, [eax]
    Push(c, 0xCu);  // 0064C124 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064C12C);  // 0064C126 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064C12C add esp, 0x04
    if (c.eax != 0) {  // 0064C131 jz 0x0064C145
        W32(c.eax, 0x7F5BA0u);  // 0064C133 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x622E20u);  // 0064C139 mov dword ptr [eax+0x04], 0x622E20
        W32(c.eax + 0x8u, c.edi);  // 0064C140 mov [eax+0x08], edi
        goto loc_0064C147;  // 0064C143 jmp 0x0064C147
    }
    c.eax = 0u;  // 0064C145 xor eax, eax
loc_0064C147:
    Push(c, 0x0u);  // 0064C147 push 0x00
    Push(c, c.eax);  // 0064C149 push eax
    Push(c, c.edi);  // 0064C14A push edi
    Push(c, 0x0u);  // 0064C14B push 0x00
    Push(c, 0x0u);  // 0064C14D push 0x00
    Push(c, 0x0u);  // 0064C14F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064C157);  // 0064C151 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064C157 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064C15C add esp, 0x18
    if (c.eax != 0) {  // 0064C161 jz 0x0064C168
        c.eax = c.eax + 0x4u;  // 0064C163 add eax, 0x04
        goto loc_0064C16A;  // 0064C166 jmp 0x0064C16A
    }
    c.eax = 0u;  // 0064C168 xor eax, eax
loc_0064C16A:
    c.edi = R32(c.eax);  // 0064C16A mov edi, [eax]
    Push(c, 0xCu);  // 0064C16C push 0x0C
    CallAt(c, R32(0x922928u), 0x0064C174);  // 0064C16E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064C174 add esp, 0x04
    if (c.eax != 0) {  // 0064C179 jz 0x0064C18D
        W32(c.eax, 0x7F5BA0u);  // 0064C17B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64A9A0u);  // 0064C181 mov dword ptr [eax+0x04], 0x64A9A0
        W32(c.eax + 0x8u, c.edi);  // 0064C188 mov [eax+0x08], edi
        goto loc_0064C18F;  // 0064C18B jmp 0x0064C18F
    }
    c.eax = 0u;  // 0064C18D xor eax, eax
loc_0064C18F:
    Push(c, 0x0u);  // 0064C18F push 0x00
    Push(c, c.eax);  // 0064C191 push eax
    Push(c, c.edi);  // 0064C192 push edi
    Push(c, 0x0u);  // 0064C193 push 0x00
    Push(c, 0x0u);  // 0064C195 push 0x00
    Push(c, 0x0u);  // 0064C197 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064C19F);  // 0064C199 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064C19F mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064C1A4 add esp, 0x18
    if (c.eax != 0) {  // 0064C1A9 jz 0x0064C1B0
        c.eax = c.eax + 0x4u;  // 0064C1AB add eax, 0x04
        goto loc_0064C1B2;  // 0064C1AE jmp 0x0064C1B2
    }
    c.eax = 0u;  // 0064C1B0 xor eax, eax
loc_0064C1B2:
    c.edi = R32(c.eax);  // 0064C1B2 mov edi, [eax]
    Push(c, 0xCu);  // 0064C1B4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064C1BC);  // 0064C1B6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064C1BC add esp, 0x04
    if (c.eax != 0) {  // 0064C1C1 jz 0x0064C1D5
        W32(c.eax, 0x7F5BA0u);  // 0064C1C3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6163B0u);  // 0064C1C9 mov dword ptr [eax+0x04], 0x6163B0
        W32(c.eax + 0x8u, c.edi);  // 0064C1D0 mov [eax+0x08], edi
        goto loc_0064C1D7;  // 0064C1D3 jmp 0x0064C1D7
    }
    c.eax = 0u;  // 0064C1D5 xor eax, eax
loc_0064C1D7:
    Push(c, 0x0u);  // 0064C1D7 push 0x00
    Push(c, c.eax);  // 0064C1D9 push eax
    Push(c, c.edi);  // 0064C1DA push edi
    Push(c, 0x0u);  // 0064C1DB push 0x00
    Push(c, 0x0u);  // 0064C1DD push 0x00
    Push(c, 0x0u);  // 0064C1DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064C1E7);  // 0064C1E1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064C1E7 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0064C1EA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0064C1EF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064C1F8);  // 0064C1F3 call 0x0011EB50
    c.ebx = 0x25u;  // 0064C1F8 mov ebx, 0x25
    Push(c, 0x80E118u);  // 0064C1FD push 0x80E118
    c.ecx = c.esp + 0x14u;  // 0064C202 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebx);  // 0064C206 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0064C20F);  // 0064C20A call 0x0011EB50
    Push(c, 0x0u);  // 0064C20F push 0x00
    Push(c, 0x0u);  // 0064C211 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0064C213 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0064C217 push eax
    c.ecx = c.esp + 0x1Cu;  // 0064C218 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0064C21C push ecx
    W8(c.esp + 0x40u, uint8_t(0x26u));  // 0064C21D mov byte ptr [esp+0x40], 0x26
    CallAt(c, R32(0x9221CCu), 0x0064C228);  // 0064C222 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0064C228 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 0064C22D mov [esp+0x0C], eax
    if (ua == ub) {  // 0064C231 jnz 0x0064C23B
        W32(c.esp + 0xCu, 0x0u);  // 0064C233 mov dword ptr [esp+0x0C], 0x00
    }
    c.edx = R32(0x921F04u);  // 0064C23B mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0064C241 mov eax, [edx+0x854]
    c.ecx = c.esp + 0xCu;  // 0064C247 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0064C24B push ecx
    Push(c, c.eax);  // 0064C24C push eax
    CallAt(c, R32(0x922688u), 0x0064C253);  // 0064C24D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0064C253 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0064C256 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0064C25A mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0064C263);  // 0064C25E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0064C263 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0064C267 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064C270);  // 0064C26B call 0x0011D640
    Push(c, 0x82DDA8u);  // 0064C270 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0064C275 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0064C27E);  // 0064C279 call 0x0011EB50
    c.ebx = 0x27u;  // 0064C27E mov ebx, 0x27
    Push(c, 0x812A5Cu);  // 0064C283 push 0x812A5C
    c.ecx = c.esp + 0x20u;  // 0064C288 lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.ebx);  // 0064C28C mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0064C295);  // 0064C290 call 0x0011EB50
    Push(c, 0x0u);  // 0064C295 push 0x00
    Push(c, 0x0u);  // 0064C297 push 0x00
    c.edx = c.esp + 0x28u;  // 0064C299 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0064C29D push edx
    c.eax = c.esp + 0x28u;  // 0064C29E lea eax, [esp+0x28]
    Push(c, c.eax);  // 0064C2A2 push eax
    W8(c.esp + 0x40u, uint8_t(0x28u));  // 0064C2A3 mov byte ptr [esp+0x40], 0x28
    CallAt(c, R32(0x9221CCu), 0x0064C2AE);  // 0064C2A8 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0064C2AE add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0064C2B3 mov [esp+0x18], eax
    if (ua == ub) {  // 0064C2B7 jnz 0x0064C2C1
        W32(c.esp + 0x18u, 0x0u);  // 0064C2B9 mov dword ptr [esp+0x18], 0x00
    }
    c.ecx = R32(0x921F04u);  // 0064C2C1 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x960u);  // 0064C2C7 mov eax, [ecx+0x960]
    c.edx = c.esp + 0x18u;  // 0064C2CD lea edx, [esp+0x18]
    Push(c, c.edx);  // 0064C2D1 push edx
    Push(c, c.eax);  // 0064C2D2 push eax
    CallAt(c, R32(0x922688u), 0x0064C2D9);  // 0064C2D3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0064C2D9 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0064C2DC lea ecx, [esp+0x1C]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0064C2E0 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0064C2E9);  // 0064C2E4 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0064C2E9 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.esi);  // 0064C2ED mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0064C2F6);  // 0064C2F1 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0064C2F6 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0064C2FA pop edi
    c.esi = Pop(c);  // 0064C2FB pop esi
    W32(c.fs_base, c.ecx);  // 0064C2FC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0064C303 pop ebx
    c.esp = c.esp + 0x28u;  // 0064C304 add esp, 0x28
    return Ret(c);  // 0064C307 ret
}

// BroLvl_piano_lupo_Event6WoundedSets_WaitTill_64D510 (0064D510): the texts ev6_woundedset1, ev6_woundedset2, ev6_woundedset3, ev6_woundedset4, ev6_map_reader, script_model, c_82ndInf_02, ev6_idlers; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTill, Scr_Wait; the script interface's 0x9221C4, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922674, 0x922C44, 0x9225F0, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_piano_lupo_Event6WoundedSets_WaitTill_64D510(X86Context& c) {
    Push(c, c.ebp);  // 0064D510 push ebp
    c.ebp = c.esp;  // 0064D511 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0064D513 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 0064D516 push 0xFFFFFFFF
    Push(c, 0x357C47u);  // 0064D518 push 0x357C47
    c.eax = R32(c.fs_base);  // 0064D51D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064D523 push eax
    W32(c.fs_base, c.esp);  // 0064D524 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 0064D52B sub esp, 0x64
    Push(c, c.ebx);  // 0064D52E push ebx
    Push(c, c.ebp);  // 0064D52F push ebp
    Push(c, c.esi);  // 0064D530 push esi
    Push(c, c.edi);  // 0064D531 push edi
    Push(c, 0x812C90u);  // 0064D532 push 0x812C90
    c.ecx = c.esp + 0x2Cu;  // 0064D537 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D540);  // 0064D53B call 0x0011EB50
    Push(c, 0x0u);  // 0064D540 push 0x00
    Push(c, 0x0u);  // 0064D542 push 0x00
    Push(c, 0x0u);  // 0064D544 push 0x00
    c.eax = c.esp + 0x34u;  // 0064D546 lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0064D54A push 0xD786B4C
    Push(c, c.eax);  // 0064D54F push eax
    W32(c.esp + 0x90u, 0x0u);  // 0064D550 mov dword ptr [esp+0x90], 0x00
    CallAt(c, R32(0x9221C4u), 0x0064D561);  // 0064D55B call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0064D561 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0064D564 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064D567 lea ecx, [esp+0x28]
    c.edi = c.eax;  // 0064D56B mov edi, eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064D56D mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064D576);  // 0064D571 call 0x0011D640
    Push(c, 0x812C80u);  // 0064D576 push 0x812C80
    c.ecx = c.esp + 0x2Cu;  // 0064D57B lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D584);  // 0064D57F call 0x0011EB50
    Push(c, 0x0u);  // 0064D584 push 0x00
    Push(c, 0x0u);  // 0064D586 push 0x00
    Push(c, 0x0u);  // 0064D588 push 0x00
    c.ecx = c.esp + 0x34u;  // 0064D58A lea ecx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0064D58E push 0xD786B4C
    Push(c, c.ecx);  // 0064D593 push ecx
    W32(c.esp + 0x90u, 0x1u);  // 0064D594 mov dword ptr [esp+0x90], 0x01
    CallAt(c, R32(0x9221C4u), 0x0064D5A5);  // 0064D59F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064D5A5 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064D5A8 lea ecx, [esp+0x28]
    c.ebx = c.eax;  // 0064D5AC mov ebx, eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064D5AE mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064D5B7);  // 0064D5B2 call 0x0011D640
    Push(c, 0x812C70u);  // 0064D5B7 push 0x812C70
    c.ecx = c.esp + 0x2Cu;  // 0064D5BC lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D5C5);  // 0064D5C0 call 0x0011EB50
    Push(c, 0x0u);  // 0064D5C5 push 0x00
    Push(c, 0x0u);  // 0064D5C7 push 0x00
    Push(c, 0x0u);  // 0064D5C9 push 0x00
    c.edx = c.esp + 0x34u;  // 0064D5CB lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0064D5CF push 0xD786B4C
    Push(c, c.edx);  // 0064D5D4 push edx
    W32(c.esp + 0x90u, 0x2u);  // 0064D5D5 mov dword ptr [esp+0x90], 0x02
    CallAt(c, R32(0x9221C4u), 0x0064D5E6);  // 0064D5E0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064D5E6 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064D5E9 lea ecx, [esp+0x28]
    c.ebp = c.eax;  // 0064D5ED mov ebp, eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064D5EF mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064D5F8);  // 0064D5F3 call 0x0011D640
    Push(c, 0x812C60u);  // 0064D5F8 push 0x812C60
    c.ecx = c.esp + 0x2Cu;  // 0064D5FD lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D606);  // 0064D601 call 0x0011EB50
    Push(c, 0x0u);  // 0064D606 push 0x00
    Push(c, 0x0u);  // 0064D608 push 0x00
    Push(c, 0x0u);  // 0064D60A push 0x00
    c.eax = c.esp + 0x34u;  // 0064D60C lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0064D610 push 0xD786B4C
    Push(c, c.eax);  // 0064D615 push eax
    W32(c.esp + 0x90u, 0x3u);  // 0064D616 mov dword ptr [esp+0x90], 0x03
    CallAt(c, R32(0x9221C4u), 0x0064D627);  // 0064D621 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064D627 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064D62A lea ecx, [esp+0x28]
    W32(c.esp + 0x24u, c.eax);  // 0064D62E mov [esp+0x24], eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064D632 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064D63B);  // 0064D636 call 0x0011D640
    Push(c, 0x812C50u);  // 0064D63B push 0x812C50
    c.ecx = c.esp + 0x2Cu;  // 0064D640 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D649);  // 0064D644 call 0x0011EB50
    Push(c, 0x0u);  // 0064D649 push 0x00
    Push(c, 0x0u);  // 0064D64B push 0x00
    W32(c.esp + 0x84u, 0x4u);  // 0064D64D mov dword ptr [esp+0x84], 0x04
    Push(c, 0x0u);  // 0064D658 push 0x00
    c.ecx = c.esp + 0x34u;  // 0064D65A lea ecx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0064D65E push 0xD786B4C
    Push(c, c.ecx);  // 0064D663 push ecx
    CallAt(c, R32(0x9221C4u), 0x0064D66A);  // 0064D664 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064D66A add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064D66D lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 0064D671 mov [esp+0x2C], eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064D675 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064D67E);  // 0064D679 call 0x0011D640
    Push(c, 0x83AB98u);  // 0064D67E push 0x83AB98
    c.ecx = c.esp + 0x2Cu;  // 0064D683 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D68C);  // 0064D687 call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 0064D68C lea edx, [esp+0x44]
    Push(c, c.edi);  // 0064D690 push edi
    Push(c, c.edx);  // 0064D691 push edx
    W32(c.esp + 0x84u, 0x5u);  // 0064D692 mov dword ptr [esp+0x84], 0x05
    CallAt(c, R32(0x922B20u), 0x0064D6A3);  // 0064D69D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064D6A3 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0064D6A5 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064D6A9 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0064D6AC mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0064D6B0 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0064D6B3 push 0x00
    c.ecx = c.esp + 0x60u;  // 0064D6B5 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0064D6B9 push ecx
    c.edx = c.esp + 0x38u;  // 0064D6BA lea edx, [esp+0x38]
    Push(c, c.edx);  // 0064D6BE push edx
    W32(c.esp + 0x70u, c.eax);  // 0064D6BF mov [esp+0x70], eax
    CallAt(c, R32(0x9222F0u), 0x0064D6C9);  // 0064D6C3 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0064D6C9 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064D6CC lea ecx, [esp+0x28]
    W32(c.esp + 0x10u, c.eax);  // 0064D6D0 mov [esp+0x10], eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064D6D4 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064D6DD);  // 0064D6D8 call 0x0011D640
    c.eax = c.esp + 0x54u;  // 0064D6DD lea eax, [esp+0x54]
    Push(c, c.edi);  // 0064D6E1 push edi
    Push(c, c.eax);  // 0064D6E2 push eax
    CallAt(c, R32(0x922BA0u), 0x0064D6E9);  // 0064D6E3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0064D6E9 mov edx, [eax]
    Push(c, c.ecx);  // 0064D6EB push ecx
    c.ecx = c.esp;  // 0064D6EC mov ecx, esp
    W32(c.ecx, c.edx);  // 0064D6EE mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0064D6F0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064D6F3 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0064D6F6 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0064D6F9 mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x1Cu);  // 0064D6FC mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0064D700 push ecx
    CallAt(c, R32(0x922BA4u), 0x0064D707);  // 0064D701 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0064D707 add esp, 0x10
    Push(c, 0x83AB98u);  // 0064D70A push 0x83AB98
    c.ecx = c.esp + 0x2Cu;  // 0064D70F lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D718);  // 0064D713 call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 0064D718 lea edx, [esp+0x44]
    Push(c, c.edi);  // 0064D71C push edi
    Push(c, c.edx);  // 0064D71D push edx
    W32(c.esp + 0x84u, 0x6u);  // 0064D71E mov dword ptr [esp+0x84], 0x06
    CallAt(c, R32(0x922B20u), 0x0064D72F);  // 0064D729 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064D72F mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0064D731 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064D735 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0064D738 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0064D73C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0064D73F push 0x00
    c.ecx = c.esp + 0x60u;  // 0064D741 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0064D745 push ecx
    c.edx = c.esp + 0x38u;  // 0064D746 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0064D74A push edx
    W32(c.esp + 0x70u, c.eax);  // 0064D74B mov [esp+0x70], eax
    CallAt(c, R32(0x9222F0u), 0x0064D755);  // 0064D74F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0064D755 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064D758 lea ecx, [esp+0x28]
    W32(c.esp + 0x14u, c.eax);  // 0064D75C mov [esp+0x14], eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064D760 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064D769);  // 0064D764 call 0x0011D640
    c.eax = c.esp + 0x54u;  // 0064D769 lea eax, [esp+0x54]
    Push(c, c.edi);  // 0064D76D push edi
    Push(c, c.eax);  // 0064D76E push eax
    CallAt(c, R32(0x922BA0u), 0x0064D775);  // 0064D76F call [0x00922BA0]
    c.edx = R32(c.eax);  // 0064D775 mov edx, [eax]
    Push(c, c.ecx);  // 0064D777 push ecx
    c.ecx = c.esp;  // 0064D778 mov ecx, esp
    W32(c.ecx, c.edx);  // 0064D77A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0064D77C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064D77F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0064D782 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0064D785 mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x20u);  // 0064D788 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 0064D78C push ecx
    CallAt(c, R32(0x922BA4u), 0x0064D793);  // 0064D78D call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0064D793 add esp, 0x10
    Push(c, 0x83AB98u);  // 0064D796 push 0x83AB98
    c.ecx = c.esp + 0x2Cu;  // 0064D79B lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D7A4);  // 0064D79F call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 0064D7A4 lea edx, [esp+0x44]
    Push(c, c.ebx);  // 0064D7A8 push ebx
    Push(c, c.edx);  // 0064D7A9 push edx
    W32(c.esp + 0x84u, 0x7u);  // 0064D7AA mov dword ptr [esp+0x84], 0x07
    CallAt(c, R32(0x922B20u), 0x0064D7BB);  // 0064D7B5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064D7BB mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0064D7BD mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064D7C1 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0064D7C4 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0064D7C8 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0064D7CB push 0x00
    c.ecx = c.esp + 0x60u;  // 0064D7CD lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0064D7D1 push ecx
    c.edx = c.esp + 0x38u;  // 0064D7D2 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0064D7D6 push edx
    W32(c.esp + 0x70u, c.eax);  // 0064D7D7 mov [esp+0x70], eax
    CallAt(c, R32(0x9222F0u), 0x0064D7E1);  // 0064D7DB call [0x009222F0]
    c.edi = c.eax;  // 0064D7E1 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0064D7E3 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064D7E6 lea ecx, [esp+0x28]
    W32(c.esp + 0x30u, c.edi);  // 0064D7EA mov [esp+0x30], edi
    W32(c.esp + 0x7Cu, c.esi);  // 0064D7EE mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064D7F7);  // 0064D7F2 call 0x0011D640
    c.eax = c.esp + 0x54u;  // 0064D7F7 lea eax, [esp+0x54]
    Push(c, c.ebx);  // 0064D7FB push ebx
    Push(c, c.eax);  // 0064D7FC push eax
    CallAt(c, R32(0x922BA0u), 0x0064D803);  // 0064D7FD call [0x00922BA0]
    c.edx = R32(c.eax);  // 0064D803 mov edx, [eax]
    Push(c, c.ecx);  // 0064D805 push ecx
    c.ecx = c.esp;  // 0064D806 mov ecx, esp
    W32(c.ecx, c.edx);  // 0064D808 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0064D80A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064D80D mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0064D810 mov [ecx+0x04], edx
    Push(c, c.edi);  // 0064D813 push edi
    W32(c.ecx + 0x8u, c.eax);  // 0064D814 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0064D81D);  // 0064D817 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0064D81D add esp, 0x10
    Push(c, 0x83AB98u);  // 0064D820 push 0x83AB98
    c.ecx = c.esp + 0x2Cu;  // 0064D825 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D82E);  // 0064D829 call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 0064D82E lea ecx, [esp+0x44]
    Push(c, c.ebx);  // 0064D832 push ebx
    Push(c, c.ecx);  // 0064D833 push ecx
    W32(c.esp + 0x84u, 0x8u);  // 0064D834 mov dword ptr [esp+0x84], 0x08
    CallAt(c, R32(0x922B20u), 0x0064D845);  // 0064D83F call [0x00922B20]
    c.edx = R32(c.eax);  // 0064D845 mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 0064D847 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064D84B mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 0064D84E mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064D852 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0064D855 push 0x00
    c.eax = c.esp + 0x60u;  // 0064D857 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0064D85B push eax
    c.ecx = c.esp + 0x38u;  // 0064D85C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0064D860 push ecx
    W32(c.esp + 0x70u, c.edx);  // 0064D861 mov [esp+0x70], edx
    CallAt(c, R32(0x9222F0u), 0x0064D86B);  // 0064D865 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0064D86B add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064D86E lea ecx, [esp+0x28]
    W32(c.esp + 0x18u, c.eax);  // 0064D872 mov [esp+0x18], eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064D876 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064D87F);  // 0064D87A call 0x0011D640
    Push(c, c.ebx);  // 0064D87F push ebx
    c.edx = c.esp + 0x58u;  // 0064D880 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0064D884 push edx
    CallAt(c, R32(0x922BA0u), 0x0064D88B);  // 0064D885 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0064D88B mov edx, [eax]
    Push(c, c.ecx);  // 0064D88D push ecx
    c.ecx = c.esp;  // 0064D88E mov ecx, esp
    W32(c.ecx, c.edx);  // 0064D890 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0064D892 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064D895 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0064D898 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0064D89B mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x24u);  // 0064D89E mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0064D8A2 push ecx
    CallAt(c, R32(0x922BA4u), 0x0064D8A9);  // 0064D8A3 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0064D8A9 add esp, 0x10
    Push(c, 0x83AB98u);  // 0064D8AC push 0x83AB98
    c.ecx = c.esp + 0x2Cu;  // 0064D8B1 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D8BA);  // 0064D8B5 call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 0064D8BA lea edx, [esp+0x44]
    Push(c, c.ebp);  // 0064D8BE push ebp
    Push(c, c.edx);  // 0064D8BF push edx
    W32(c.esp + 0x84u, 0x9u);  // 0064D8C0 mov dword ptr [esp+0x84], 0x09
    CallAt(c, R32(0x922B20u), 0x0064D8D1);  // 0064D8CB call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064D8D1 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0064D8D3 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064D8D7 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0064D8DA mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0064D8DE mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0064D8E1 push 0x00
    c.ecx = c.esp + 0x60u;  // 0064D8E3 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0064D8E7 push ecx
    c.edx = c.esp + 0x38u;  // 0064D8E8 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0064D8EC push edx
    W32(c.esp + 0x70u, c.eax);  // 0064D8ED mov [esp+0x70], eax
    CallAt(c, R32(0x9222F0u), 0x0064D8F7);  // 0064D8F1 call [0x009222F0]
    c.ebx = c.eax;  // 0064D8F7 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 0064D8F9 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064D8FC lea ecx, [esp+0x28]
    W32(c.esp + 0x34u, c.ebx);  // 0064D900 mov [esp+0x34], ebx
    W32(c.esp + 0x7Cu, c.esi);  // 0064D904 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064D90D);  // 0064D908 call 0x0011D640
    c.eax = c.esp + 0x54u;  // 0064D90D lea eax, [esp+0x54]
    Push(c, c.ebp);  // 0064D911 push ebp
    Push(c, c.eax);  // 0064D912 push eax
    CallAt(c, R32(0x922BA0u), 0x0064D919);  // 0064D913 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0064D919 mov edx, [eax]
    Push(c, c.ecx);  // 0064D91B push ecx
    c.ecx = c.esp;  // 0064D91C mov ecx, esp
    W32(c.ecx, c.edx);  // 0064D91E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0064D920 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064D923 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0064D926 mov [ecx+0x04], edx
    Push(c, c.ebx);  // 0064D929 push ebx
    W32(c.ecx + 0x8u, c.eax);  // 0064D92A mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0064D933);  // 0064D92D call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0064D933 add esp, 0x10
    Push(c, 0x83AB98u);  // 0064D936 push 0x83AB98
    c.ecx = c.esp + 0x2Cu;  // 0064D93B lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D944);  // 0064D93F call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 0064D944 lea ecx, [esp+0x44]
    Push(c, c.ebp);  // 0064D948 push ebp
    Push(c, c.ecx);  // 0064D949 push ecx
    W32(c.esp + 0x84u, 0xAu);  // 0064D94A mov dword ptr [esp+0x84], 0x0A
    CallAt(c, R32(0x922B20u), 0x0064D95B);  // 0064D955 call [0x00922B20]
    c.edx = R32(c.eax);  // 0064D95B mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 0064D95D mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064D961 mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 0064D964 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064D968 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0064D96B push 0x00
    c.eax = c.esp + 0x60u;  // 0064D96D lea eax, [esp+0x60]
    Push(c, c.eax);  // 0064D971 push eax
    c.ecx = c.esp + 0x38u;  // 0064D972 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0064D976 push ecx
    W32(c.esp + 0x70u, c.edx);  // 0064D977 mov [esp+0x70], edx
    CallAt(c, R32(0x9222F0u), 0x0064D981);  // 0064D97B call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0064D981 add esp, 0x14
    W32(c.esp + 0x1Cu, c.eax);  // 0064D984 mov [esp+0x1C], eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064D988 mov [esp+0x7C], esi
    c.ecx = c.esp + 0x28u;  // 0064D98C lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x0064D995);  // 0064D990 call 0x0011D640
    c.edx = c.esp + 0x54u;  // 0064D995 lea edx, [esp+0x54]
    Push(c, c.ebp);  // 0064D999 push ebp
    Push(c, c.edx);  // 0064D99A push edx
    CallAt(c, R32(0x922BA0u), 0x0064D9A1);  // 0064D99B call [0x00922BA0]
    c.edx = R32(c.eax);  // 0064D9A1 mov edx, [eax]
    Push(c, c.ecx);  // 0064D9A3 push ecx
    c.ecx = c.esp;  // 0064D9A4 mov ecx, esp
    W32(c.ecx, c.edx);  // 0064D9A6 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0064D9A8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064D9AB mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0064D9AE mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0064D9B1 mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x28u);  // 0064D9B4 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0064D9B8 push ecx
    CallAt(c, R32(0x922BA4u), 0x0064D9BF);  // 0064D9B9 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0064D9BF add esp, 0x10
    Push(c, 0x83AB98u);  // 0064D9C2 push 0x83AB98
    c.ecx = c.esp + 0x2Cu;  // 0064D9C7 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064D9D0);  // 0064D9CB call 0x0011EB50
    c.edx = R32(c.esp + 0x24u);  // 0064D9D0 mov edx, [esp+0x24]
    Push(c, c.edx);  // 0064D9D4 push edx
    c.eax = c.esp + 0x48u;  // 0064D9D5 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0064D9D9 push eax
    W32(c.esp + 0x84u, 0xBu);  // 0064D9DA mov dword ptr [esp+0x84], 0x0B
    CallAt(c, R32(0x922B20u), 0x0064D9EB);  // 0064D9E5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064D9EB mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0064D9ED mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064D9F1 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0064D9F4 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0064D9F8 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0064D9FB push 0x00
    c.ecx = c.esp + 0x60u;  // 0064D9FD lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0064DA01 push ecx
    c.edx = c.esp + 0x38u;  // 0064DA02 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0064DA06 push edx
    W32(c.esp + 0x70u, c.eax);  // 0064DA07 mov [esp+0x70], eax
    CallAt(c, R32(0x9222F0u), 0x0064DA11);  // 0064DA0B call [0x009222F0]
    c.ebp = c.eax;  // 0064DA11 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 0064DA13 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064DA16 lea ecx, [esp+0x28]
    W32(c.esp + 0x38u, c.ebp);  // 0064DA1A mov [esp+0x38], ebp
    W32(c.esp + 0x7Cu, c.esi);  // 0064DA1E mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DA27);  // 0064DA22 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 0064DA27 mov eax, [esp+0x24]
    Push(c, c.eax);  // 0064DA2B push eax
    c.ecx = c.esp + 0x58u;  // 0064DA2C lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064DA30 push ecx
    CallAt(c, R32(0x922BA0u), 0x0064DA37);  // 0064DA31 call [0x00922BA0]
    Push(c, c.ecx);  // 0064DA37 push ecx
    c.ecx = R32(c.eax);  // 0064DA38 mov ecx, [eax]
    c.edx = c.esp;  // 0064DA3A mov edx, esp
    W32(c.edx, c.ecx);  // 0064DA3C mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0064DA3E mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064DA41 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0064DA44 mov [edx+0x04], ecx
    Push(c, c.ebp);  // 0064DA47 push ebp
    W32(c.edx + 0x8u, c.eax);  // 0064DA48 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0064DA51);  // 0064DA4B call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0064DA51 add esp, 0x10
    Push(c, 0x83AB98u);  // 0064DA54 push 0x83AB98
    c.ecx = c.esp + 0x2Cu;  // 0064DA59 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064DA62);  // 0064DA5D call 0x0011EB50
    c.ecx = R32(c.esp + 0x24u);  // 0064DA62 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0064DA66 push ecx
    c.edx = c.esp + 0x48u;  // 0064DA67 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0064DA6B push edx
    W32(c.esp + 0x84u, 0xCu);  // 0064DA6C mov dword ptr [esp+0x84], 0x0C
    CallAt(c, R32(0x922B20u), 0x0064DA7D);  // 0064DA77 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064DA7D mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0064DA7F mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064DA83 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0064DA86 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0064DA8A mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0064DA8D push 0x00
    c.ecx = c.esp + 0x60u;  // 0064DA8F lea ecx, [esp+0x60]
    W32(c.esp + 0x68u, c.eax);  // 0064DA93 mov [esp+0x68], eax
    Push(c, c.ecx);  // 0064DA97 push ecx
    c.edx = c.esp + 0x38u;  // 0064DA98 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0064DA9C push edx
    CallAt(c, R32(0x9222F0u), 0x0064DAA3);  // 0064DA9D call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0064DAA3 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064DAA6 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.eax);  // 0064DAAA mov [esp+0x20], eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064DAAE mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DAB7);  // 0064DAB2 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 0064DAB7 mov eax, [esp+0x24]
    Push(c, c.eax);  // 0064DABB push eax
    c.ecx = c.esp + 0x58u;  // 0064DABC lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064DAC0 push ecx
    CallAt(c, R32(0x922BA0u), 0x0064DAC7);  // 0064DAC1 call [0x00922BA0]
    Push(c, c.ecx);  // 0064DAC7 push ecx
    c.ecx = R32(c.eax);  // 0064DAC8 mov ecx, [eax]
    c.edx = c.esp;  // 0064DACA mov edx, esp
    W32(c.edx, c.ecx);  // 0064DACC mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0064DACE mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064DAD1 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0064DAD4 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0064DAD7 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064DADB push ecx
    W32(c.edx + 0x8u, c.eax);  // 0064DADC mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0064DAE5);  // 0064DADF call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0064DAE5 add esp, 0x10
    Push(c, 0x83AB98u);  // 0064DAE8 push 0x83AB98
    c.ecx = c.esp + 0x2Cu;  // 0064DAED lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0064DAF6);  // 0064DAF1 call 0x0011EB50
    c.edx = R32(c.esp + 0x2Cu);  // 0064DAF6 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 0064DAFA push edx
    c.eax = c.esp + 0x48u;  // 0064DAFB lea eax, [esp+0x48]
    Push(c, c.eax);  // 0064DAFF push eax
    W32(c.esp + 0x84u, 0xDu);  // 0064DB00 mov dword ptr [esp+0x84], 0x0D
    CallAt(c, R32(0x922B20u), 0x0064DB11);  // 0064DB0B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064DB11 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0064DB13 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064DB17 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0064DB1A mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0064DB1E mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0064DB21 push 0x00
    c.ecx = c.esp + 0x60u;  // 0064DB23 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0064DB27 push ecx
    c.edx = c.esp + 0x38u;  // 0064DB28 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0064DB2C push edx
    W32(c.esp + 0x70u, c.eax);  // 0064DB2D mov [esp+0x70], eax
    CallAt(c, R32(0x9222F0u), 0x0064DB37);  // 0064DB31 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0064DB37 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0064DB3A lea ecx, [esp+0x28]
    W32(c.esp + 0x24u, c.eax);  // 0064DB3E mov [esp+0x24], eax
    W32(c.esp + 0x7Cu, c.esi);  // 0064DB42 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DB4B);  // 0064DB46 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 0064DB4B mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0064DB4F push eax
    c.ecx = c.esp + 0x58u;  // 0064DB50 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064DB54 push ecx
    CallAt(c, R32(0x922BA0u), 0x0064DB5B);  // 0064DB55 call [0x00922BA0]
    Push(c, c.ecx);  // 0064DB5B push ecx
    c.ecx = R32(c.eax);  // 0064DB5C mov ecx, [eax]
    c.edx = c.esp;  // 0064DB5E mov edx, esp
    W32(c.edx, c.ecx);  // 0064DB60 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0064DB62 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064DB65 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0064DB68 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x30u);  // 0064DB6B mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0064DB6F push ecx
    W32(c.edx + 0x8u, c.eax);  // 0064DB70 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0064DB79);  // 0064DB73 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0064DB79 add esp, 0x10
    Push(c, 0x812C40u);  // 0064DB7C push 0x812C40
    c.ecx = c.esp + 0x30u;  // 0064DB81 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DB8A);  // 0064DB85 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0064DB8A mov eax, [esp+0x10]
    c.edx = c.esp + 0x2Cu;  // 0064DB8E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0064DB92 push edx
    Push(c, c.eax);  // 0064DB93 push eax
    W32(c.esp + 0x84u, 0xEu);  // 0064DB94 mov dword ptr [esp+0x84], 0x0E
    CallAt(c, R32(0x922674u), 0x0064DBA5);  // 0064DB9F call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0064DBA5 add esp, 0x08
    W32(c.esp + 0x7Cu, c.esi);  // 0064DBA8 mov [esp+0x7C], esi
    c.ecx = c.esp + 0x2Cu;  // 0064DBAC lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x0064DBB5);  // 0064DBB0 call 0x0011D640
    Push(c, 0x812C40u);  // 0064DBB5 push 0x812C40
    c.ecx = c.esp + 0x30u;  // 0064DBBA lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DBC3);  // 0064DBBE call 0x0011EB50
    c.edx = R32(c.esp + 0x14u);  // 0064DBC3 mov edx, [esp+0x14]
    c.ecx = c.esp + 0x2Cu;  // 0064DBC7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064DBCB push ecx
    Push(c, c.edx);  // 0064DBCC push edx
    W32(c.esp + 0x84u, 0xFu);  // 0064DBCD mov dword ptr [esp+0x84], 0x0F
    CallAt(c, R32(0x922674u), 0x0064DBDE);  // 0064DBD8 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0064DBDE add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DBE1 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DBE5 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DBEE);  // 0064DBE9 call 0x0011D640
    Push(c, 0x812C40u);  // 0064DBEE push 0x812C40
    c.ecx = c.esp + 0x30u;  // 0064DBF3 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DBFC);  // 0064DBF7 call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 0064DBFC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0064DC00 push eax
    Push(c, c.edi);  // 0064DC01 push edi
    W32(c.esp + 0x84u, 0x10u);  // 0064DC02 mov dword ptr [esp+0x84], 0x10
    CallAt(c, R32(0x922674u), 0x0064DC13);  // 0064DC0D call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0064DC13 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DC16 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DC1A mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DC23);  // 0064DC1E call 0x0011D640
    Push(c, 0x812C40u);  // 0064DC23 push 0x812C40
    c.ecx = c.esp + 0x30u;  // 0064DC28 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DC31);  // 0064DC2C call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 0064DC31 mov edx, [esp+0x18]
    c.ecx = c.esp + 0x2Cu;  // 0064DC35 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064DC39 push ecx
    Push(c, c.edx);  // 0064DC3A push edx
    W32(c.esp + 0x84u, 0x11u);  // 0064DC3B mov dword ptr [esp+0x84], 0x11
    CallAt(c, R32(0x922674u), 0x0064DC4C);  // 0064DC46 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0064DC4C add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DC4F lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DC53 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DC5C);  // 0064DC57 call 0x0011D640
    Push(c, 0x812C40u);  // 0064DC5C push 0x812C40
    c.ecx = c.esp + 0x30u;  // 0064DC61 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DC6A);  // 0064DC65 call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 0064DC6A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0064DC6E push eax
    Push(c, c.ebx);  // 0064DC6F push ebx
    W32(c.esp + 0x84u, 0x12u);  // 0064DC70 mov dword ptr [esp+0x84], 0x12
    CallAt(c, R32(0x922674u), 0x0064DC81);  // 0064DC7B call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0064DC81 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DC84 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DC88 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DC91);  // 0064DC8C call 0x0011D640
    Push(c, 0x812C40u);  // 0064DC91 push 0x812C40
    c.ecx = c.esp + 0x30u;  // 0064DC96 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DC9F);  // 0064DC9A call 0x0011EB50
    c.edx = R32(c.esp + 0x1Cu);  // 0064DC9F mov edx, [esp+0x1C]
    c.ecx = c.esp + 0x2Cu;  // 0064DCA3 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064DCA7 push ecx
    Push(c, c.edx);  // 0064DCA8 push edx
    W32(c.esp + 0x84u, 0x13u);  // 0064DCA9 mov dword ptr [esp+0x84], 0x13
    CallAt(c, R32(0x922674u), 0x0064DCBA);  // 0064DCB4 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0064DCBA add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DCBD lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DCC1 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DCCA);  // 0064DCC5 call 0x0011D640
    Push(c, 0x812C40u);  // 0064DCCA push 0x812C40
    c.ecx = c.esp + 0x30u;  // 0064DCCF lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DCD8);  // 0064DCD3 call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 0064DCD8 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0064DCDC push eax
    Push(c, c.ebp);  // 0064DCDD push ebp
    W32(c.esp + 0x84u, 0x14u);  // 0064DCDE mov dword ptr [esp+0x84], 0x14
    CallAt(c, R32(0x922674u), 0x0064DCEF);  // 0064DCE9 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0064DCEF add esp, 0x08
    W32(c.esp + 0x7Cu, c.esi);  // 0064DCF2 mov [esp+0x7C], esi
    c.ecx = c.esp + 0x2Cu;  // 0064DCF6 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x0064DCFF);  // 0064DCFA call 0x0011D640
    Push(c, 0x812C40u);  // 0064DCFF push 0x812C40
    c.ecx = c.esp + 0x30u;  // 0064DD04 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DD0D);  // 0064DD08 call 0x0011EB50
    c.edx = R32(c.esp + 0x20u);  // 0064DD0D mov edx, [esp+0x20]
    c.ecx = c.esp + 0x2Cu;  // 0064DD11 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064DD15 push ecx
    Push(c, c.edx);  // 0064DD16 push edx
    W32(c.esp + 0x84u, 0x15u);  // 0064DD17 mov dword ptr [esp+0x84], 0x15
    CallAt(c, R32(0x922674u), 0x0064DD28);  // 0064DD22 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0064DD28 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DD2B lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DD2F mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DD38);  // 0064DD33 call 0x0011D640
    Push(c, 0x812C40u);  // 0064DD38 push 0x812C40
    c.ecx = c.esp + 0x30u;  // 0064DD3D lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DD46);  // 0064DD41 call 0x0011EB50
    c.ecx = R32(c.esp + 0x24u);  // 0064DD46 mov ecx, [esp+0x24]
    c.eax = c.esp + 0x2Cu;  // 0064DD4A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0064DD4E push eax
    Push(c, c.ecx);  // 0064DD4F push ecx
    W32(c.esp + 0x84u, 0x16u);  // 0064DD50 mov dword ptr [esp+0x84], 0x16
    CallAt(c, R32(0x922674u), 0x0064DD61);  // 0064DD5B call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0064DD61 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DD64 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DD68 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DD71);  // 0064DD6C call 0x0011D640
    Push(c, 0x812C34u);  // 0064DD71 push 0x812C34
    c.ecx = c.esp + 0x30u;  // 0064DD76 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DD7F);  // 0064DD7A call 0x0011EB50
    Push(c, c.ecx);  // 0064DD7F push ecx
    c.edx = c.esp + 0x30u;  // 0064DD80 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0064DD84 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0064DD86 mov [esp+0x48], esp
    Push(c, c.edx);  // 0064DD8A push edx
    W32(c.esp + 0x84u, 0x17u);  // 0064DD8B mov dword ptr [esp+0x84], 0x17
    CallAt(c, 0x0011D5E0, 0x0064DD9B);  // 0064DD96 call 0x0011D5E0
    c.eax = R32(c.esp + 0x14u);  // 0064DD9B mov eax, [esp+0x14]
    Push(c, c.eax);  // 0064DD9F push eax
    CallAt(c, R32(0x922C44u), 0x0064DDA6);  // 0064DDA0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0064DDA6 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DDA9 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DDAD mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DDB6);  // 0064DDB1 call 0x0011D640
    Push(c, 0x812C34u);  // 0064DDB6 push 0x812C34
    c.ecx = c.esp + 0x30u;  // 0064DDBB lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DDC4);  // 0064DDBF call 0x0011EB50
    Push(c, c.ecx);  // 0064DDC4 push ecx
    c.edx = c.esp + 0x30u;  // 0064DDC5 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0064DDC9 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0064DDCB mov [esp+0x48], esp
    Push(c, c.edx);  // 0064DDCF push edx
    W32(c.esp + 0x84u, 0x18u);  // 0064DDD0 mov dword ptr [esp+0x84], 0x18
    CallAt(c, 0x0011D5E0, 0x0064DDE0);  // 0064DDDB call 0x0011D5E0
    c.eax = R32(c.esp + 0x18u);  // 0064DDE0 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0064DDE4 push eax
    CallAt(c, R32(0x922C44u), 0x0064DDEB);  // 0064DDE5 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0064DDEB add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DDEE lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DDF2 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DDFB);  // 0064DDF6 call 0x0011D640
    Push(c, 0x812C34u);  // 0064DDFB push 0x812C34
    c.ecx = c.esp + 0x30u;  // 0064DE00 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DE09);  // 0064DE04 call 0x0011EB50
    Push(c, c.ecx);  // 0064DE09 push ecx
    c.edx = c.esp + 0x30u;  // 0064DE0A lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0064DE0E mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0064DE10 mov [esp+0x48], esp
    Push(c, c.edx);  // 0064DE14 push edx
    W32(c.esp + 0x84u, 0x19u);  // 0064DE15 mov dword ptr [esp+0x84], 0x19
    CallAt(c, 0x0011D5E0, 0x0064DE25);  // 0064DE20 call 0x0011D5E0
    Push(c, c.edi);  // 0064DE25 push edi
    CallAt(c, R32(0x922C44u), 0x0064DE2C);  // 0064DE26 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0064DE2C add esp, 0x08
    W32(c.esp + 0x7Cu, c.esi);  // 0064DE2F mov [esp+0x7C], esi
    c.ecx = c.esp + 0x2Cu;  // 0064DE33 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x0064DE3C);  // 0064DE37 call 0x0011D640
    Push(c, 0x812C34u);  // 0064DE3C push 0x812C34
    c.ecx = c.esp + 0x30u;  // 0064DE41 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DE4A);  // 0064DE45 call 0x0011EB50
    Push(c, c.ecx);  // 0064DE4A push ecx
    c.eax = c.esp + 0x30u;  // 0064DE4B lea eax, [esp+0x30]
    c.ecx = c.esp;  // 0064DE4F mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0064DE51 mov [esp+0x48], esp
    Push(c, c.eax);  // 0064DE55 push eax
    W32(c.esp + 0x84u, 0x1Au);  // 0064DE56 mov dword ptr [esp+0x84], 0x1A
    CallAt(c, 0x0011D5E0, 0x0064DE66);  // 0064DE61 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x1Cu);  // 0064DE66 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0064DE6A push ecx
    CallAt(c, R32(0x922C44u), 0x0064DE71);  // 0064DE6B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0064DE71 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DE74 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DE78 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DE81);  // 0064DE7C call 0x0011D640
    Push(c, 0x812C34u);  // 0064DE81 push 0x812C34
    c.ecx = c.esp + 0x30u;  // 0064DE86 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DE8F);  // 0064DE8A call 0x0011EB50
    Push(c, c.ecx);  // 0064DE8F push ecx
    c.edx = c.esp + 0x30u;  // 0064DE90 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0064DE94 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0064DE96 mov [esp+0x48], esp
    Push(c, c.edx);  // 0064DE9A push edx
    W32(c.esp + 0x84u, 0x1Bu);  // 0064DE9B mov dword ptr [esp+0x84], 0x1B
    CallAt(c, 0x0011D5E0, 0x0064DEAB);  // 0064DEA6 call 0x0011D5E0
    Push(c, c.ebx);  // 0064DEAB push ebx
    CallAt(c, R32(0x922C44u), 0x0064DEB2);  // 0064DEAC call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0064DEB2 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DEB5 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DEB9 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DEC2);  // 0064DEBD call 0x0011D640
    Push(c, 0x812C34u);  // 0064DEC2 push 0x812C34
    c.ecx = c.esp + 0x30u;  // 0064DEC7 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DED0);  // 0064DECB call 0x0011EB50
    Push(c, c.ecx);  // 0064DED0 push ecx
    c.eax = c.esp + 0x30u;  // 0064DED1 lea eax, [esp+0x30]
    c.ecx = c.esp;  // 0064DED5 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0064DED7 mov [esp+0x48], esp
    Push(c, c.eax);  // 0064DEDB push eax
    W32(c.esp + 0x84u, 0x1Cu);  // 0064DEDC mov dword ptr [esp+0x84], 0x1C
    CallAt(c, 0x0011D5E0, 0x0064DEEC);  // 0064DEE7 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x20u);  // 0064DEEC mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 0064DEF0 push ecx
    CallAt(c, R32(0x922C44u), 0x0064DEF7);  // 0064DEF1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0064DEF7 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DEFA lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DEFE mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DF07);  // 0064DF02 call 0x0011D640
    Push(c, 0x812C34u);  // 0064DF07 push 0x812C34
    c.ecx = c.esp + 0x30u;  // 0064DF0C lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DF15);  // 0064DF10 call 0x0011EB50
    Push(c, c.ecx);  // 0064DF15 push ecx
    c.edx = c.esp + 0x30u;  // 0064DF16 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0064DF1A mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0064DF1C mov [esp+0x48], esp
    Push(c, c.edx);  // 0064DF20 push edx
    W32(c.esp + 0x84u, 0x1Du);  // 0064DF21 mov dword ptr [esp+0x84], 0x1D
    CallAt(c, 0x0011D5E0, 0x0064DF31);  // 0064DF2C call 0x0011D5E0
    Push(c, c.ebp);  // 0064DF31 push ebp
    CallAt(c, R32(0x922C44u), 0x0064DF38);  // 0064DF32 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0064DF38 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DF3B lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DF3F mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DF48);  // 0064DF43 call 0x0011D640
    Push(c, 0x812C34u);  // 0064DF48 push 0x812C34
    c.ecx = c.esp + 0x30u;  // 0064DF4D lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DF56);  // 0064DF51 call 0x0011EB50
    Push(c, c.ecx);  // 0064DF56 push ecx
    W32(c.esp + 0x80u, 0x1Eu);  // 0064DF57 mov dword ptr [esp+0x80], 0x1E
    c.ecx = c.esp;  // 0064DF62 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0064DF64 mov [esp+0x48], esp
    c.eax = c.esp + 0x30u;  // 0064DF68 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0064DF6C push eax
    CallAt(c, 0x0011D5E0, 0x0064DF72);  // 0064DF6D call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0064DF72 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0064DF76 push ecx
    CallAt(c, R32(0x922C44u), 0x0064DF7D);  // 0064DF77 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0064DF7D add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DF80 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DF84 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DF8D);  // 0064DF88 call 0x0011D640
    Push(c, 0x812C34u);  // 0064DF8D push 0x812C34
    c.ecx = c.esp + 0x30u;  // 0064DF92 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0064DF9B);  // 0064DF96 call 0x0011EB50
    Push(c, c.ecx);  // 0064DF9B push ecx
    c.edx = c.esp + 0x30u;  // 0064DF9C lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0064DFA0 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0064DFA2 mov [esp+0x48], esp
    Push(c, c.edx);  // 0064DFA6 push edx
    W32(c.esp + 0x84u, 0x1Fu);  // 0064DFA7 mov dword ptr [esp+0x84], 0x1F
    CallAt(c, 0x0011D5E0, 0x0064DFB7);  // 0064DFB2 call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 0064DFB7 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0064DFBB push eax
    CallAt(c, R32(0x922C44u), 0x0064DFC2);  // 0064DFBC call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0064DFC2 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064DFC5 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064DFC9 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064DFD2);  // 0064DFCD call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0064DFD2 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064DFD6 push ecx
    c.ecx = c.esp + 0x14u;  // 0064DFD7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x0064DFE0);  // 0064DFDB call 0x0011A170
    Push(c, c.eax);  // 0064DFE0 push eax
    c.edx = c.esp + 0x48u;  // 0064DFE1 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0064DFE5 push edx
    W32(c.esp + 0x84u, 0x20u);  // 0064DFE6 mov dword ptr [esp+0x84], 0x20
    CallAt(c, 0x0011D8B0, 0x0064DFF6);  // 0064DFF1 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064DFF6 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064DFFC add esp, 0x08
    Push(c, c.eax);  // 0064DFFF push eax
    c.ecx = c.ecx + 0x238u;  // 0064E000 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0064E00B);  // 0064E006 call 0x00461120
    Push(c, c.eax);  // 0064E00B push eax
    c.eax = R32(c.esp + 0x14u);  // 0064E00C mov eax, [esp+0x14]
    Push(c, c.eax);  // 0064E010 push eax
    CallAt(c, R32(0x9225F0u), 0x0064E017);  // 0064E011 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0064E017 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064E01A lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E01E mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E027);  // 0064E022 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0064E027 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064E02B push ecx
    c.ecx = c.esp + 0x18u;  // 0064E02C lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x0064E035);  // 0064E030 call 0x0011A170
    Push(c, c.eax);  // 0064E035 push eax
    c.edx = c.esp + 0x48u;  // 0064E036 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0064E03A push edx
    W32(c.esp + 0x84u, 0x21u);  // 0064E03B mov dword ptr [esp+0x84], 0x21
    CallAt(c, 0x0011D8B0, 0x0064E04B);  // 0064E046 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E04B mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E051 add esp, 0x08
    Push(c, c.eax);  // 0064E054 push eax
    c.ecx = c.ecx + 0x238u;  // 0064E055 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0064E060);  // 0064E05B call 0x00461120
    Push(c, c.eax);  // 0064E060 push eax
    c.eax = R32(c.esp + 0x18u);  // 0064E061 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0064E065 push eax
    CallAt(c, R32(0x9225F0u), 0x0064E06C);  // 0064E066 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0064E06C add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064E06F lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E073 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E07C);  // 0064E077 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0064E07C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064E080 push ecx
    c.ecx = c.esp + 0x34u;  // 0064E081 lea ecx, [esp+0x34]
    CallAt(c, 0x0011A170, 0x0064E08A);  // 0064E085 call 0x0011A170
    W32(c.esp + 0x7Cu, 0x22u);  // 0064E08A mov dword ptr [esp+0x7C], 0x22
    Push(c, c.eax);  // 0064E092 push eax
    c.edx = c.esp + 0x48u;  // 0064E093 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0064E097 push edx
    CallAt(c, 0x0011D8B0, 0x0064E09D);  // 0064E098 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E09D mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E0A3 add esp, 0x08
    Push(c, c.eax);  // 0064E0A6 push eax
    c.ecx = c.ecx + 0x238u;  // 0064E0A7 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0064E0B2);  // 0064E0AD call 0x00461120
    Push(c, c.eax);  // 0064E0B2 push eax
    Push(c, c.edi);  // 0064E0B3 push edi
    CallAt(c, R32(0x9225F0u), 0x0064E0BA);  // 0064E0B4 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0064E0BA add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064E0BD lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E0C1 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E0CA);  // 0064E0C5 call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 0064E0CA lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0064E0CE push eax
    c.ecx = c.esp + 0x1Cu;  // 0064E0CF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x0064E0D8);  // 0064E0D3 call 0x0011A170
    Push(c, c.eax);  // 0064E0D8 push eax
    c.ecx = c.esp + 0x48u;  // 0064E0D9 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0064E0DD push ecx
    W32(c.esp + 0x84u, 0x23u);  // 0064E0DE mov dword ptr [esp+0x84], 0x23
    CallAt(c, 0x0011D8B0, 0x0064E0EE);  // 0064E0E9 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E0EE mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E0F4 add esp, 0x08
    Push(c, c.eax);  // 0064E0F7 push eax
    c.ecx = c.ecx + 0x238u;  // 0064E0F8 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0064E103);  // 0064E0FE call 0x00461120
    c.edx = R32(c.esp + 0x18u);  // 0064E103 mov edx, [esp+0x18]
    Push(c, c.eax);  // 0064E107 push eax
    Push(c, c.edx);  // 0064E108 push edx
    CallAt(c, R32(0x9225F0u), 0x0064E10F);  // 0064E109 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0064E10F add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064E112 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E116 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E11F);  // 0064E11A call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 0064E11F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0064E123 push eax
    c.ecx = c.esp + 0x38u;  // 0064E124 lea ecx, [esp+0x38]
    CallAt(c, 0x0011A170, 0x0064E12D);  // 0064E128 call 0x0011A170
    Push(c, c.eax);  // 0064E12D push eax
    c.ecx = c.esp + 0x48u;  // 0064E12E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0064E132 push ecx
    W32(c.esp + 0x84u, 0x24u);  // 0064E133 mov dword ptr [esp+0x84], 0x24
    CallAt(c, 0x0011D8B0, 0x0064E143);  // 0064E13E call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E143 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E149 add esp, 0x08
    Push(c, c.eax);  // 0064E14C push eax
    c.ecx = c.ecx + 0x238u;  // 0064E14D add ecx, 0x238
    CallAt(c, 0x00461120, 0x0064E158);  // 0064E153 call 0x00461120
    Push(c, c.eax);  // 0064E158 push eax
    Push(c, c.ebx);  // 0064E159 push ebx
    CallAt(c, R32(0x9225F0u), 0x0064E160);  // 0064E15A call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0064E160 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064E163 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E167 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E170);  // 0064E16B call 0x0011D640
    c.edx = c.esp + 0x2Cu;  // 0064E170 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0064E174 push edx
    c.ecx = c.esp + 0x20u;  // 0064E175 lea ecx, [esp+0x20]
    CallAt(c, 0x0011A170, 0x0064E17E);  // 0064E179 call 0x0011A170
    Push(c, c.eax);  // 0064E17E push eax
    c.eax = c.esp + 0x48u;  // 0064E17F lea eax, [esp+0x48]
    Push(c, c.eax);  // 0064E183 push eax
    W32(c.esp + 0x84u, 0x25u);  // 0064E184 mov dword ptr [esp+0x84], 0x25
    CallAt(c, 0x0011D8B0, 0x0064E194);  // 0064E18F call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E194 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E19A add esp, 0x08
    Push(c, c.eax);  // 0064E19D push eax
    c.ecx = c.ecx + 0x238u;  // 0064E19E add ecx, 0x238
    CallAt(c, 0x00461120, 0x0064E1A9);  // 0064E1A4 call 0x00461120
    c.ecx = R32(c.esp + 0x1Cu);  // 0064E1A9 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0064E1AD push eax
    Push(c, c.ecx);  // 0064E1AE push ecx
    CallAt(c, R32(0x9225F0u), 0x0064E1B5);  // 0064E1AF call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0064E1B5 add esp, 0x08
    W32(c.esp + 0x7Cu, c.esi);  // 0064E1B8 mov [esp+0x7C], esi
    c.ecx = c.esp + 0x2Cu;  // 0064E1BC lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x0064E1C5);  // 0064E1C0 call 0x0011D640
    c.edx = c.esp + 0x2Cu;  // 0064E1C5 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0064E1C9 push edx
    c.ecx = c.esp + 0x3Cu;  // 0064E1CA lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A170, 0x0064E1D3);  // 0064E1CE call 0x0011A170
    Push(c, c.eax);  // 0064E1D3 push eax
    c.eax = c.esp + 0x48u;  // 0064E1D4 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0064E1D8 push eax
    W32(c.esp + 0x84u, 0x26u);  // 0064E1D9 mov dword ptr [esp+0x84], 0x26
    CallAt(c, 0x0011D8B0, 0x0064E1E9);  // 0064E1E4 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E1E9 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E1EF add esp, 0x08
    Push(c, c.eax);  // 0064E1F2 push eax
    c.ecx = c.ecx + 0x238u;  // 0064E1F3 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0064E1FE);  // 0064E1F9 call 0x00461120
    Push(c, c.eax);  // 0064E1FE push eax
    Push(c, c.ebp);  // 0064E1FF push ebp
    CallAt(c, R32(0x9225F0u), 0x0064E206);  // 0064E200 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0064E206 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064E209 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E20D mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E216);  // 0064E211 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0064E216 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064E21A push ecx
    c.ecx = c.esp + 0x24u;  // 0064E21B lea ecx, [esp+0x24]
    CallAt(c, 0x0011A170, 0x0064E224);  // 0064E21F call 0x0011A170
    Push(c, c.eax);  // 0064E224 push eax
    c.edx = c.esp + 0x48u;  // 0064E225 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0064E229 push edx
    W32(c.esp + 0x84u, 0x27u);  // 0064E22A mov dword ptr [esp+0x84], 0x27
    CallAt(c, 0x0011D8B0, 0x0064E23A);  // 0064E235 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E23A mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E240 add esp, 0x08
    Push(c, c.eax);  // 0064E243 push eax
    c.ecx = c.ecx + 0x238u;  // 0064E244 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0064E24F);  // 0064E24A call 0x00461120
    Push(c, c.eax);  // 0064E24F push eax
    c.eax = R32(c.esp + 0x24u);  // 0064E250 mov eax, [esp+0x24]
    Push(c, c.eax);  // 0064E254 push eax
    CallAt(c, R32(0x9225F0u), 0x0064E25B);  // 0064E255 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0064E25B add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064E25E lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E262 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E26B);  // 0064E266 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0064E26B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064E26F push ecx
    c.ecx = c.esp + 0x28u;  // 0064E270 lea ecx, [esp+0x28]
    CallAt(c, 0x0011A170, 0x0064E279);  // 0064E274 call 0x0011A170
    Push(c, c.eax);  // 0064E279 push eax
    c.edx = c.esp + 0x48u;  // 0064E27A lea edx, [esp+0x48]
    Push(c, c.edx);  // 0064E27E push edx
    W32(c.esp + 0x84u, 0x28u);  // 0064E27F mov dword ptr [esp+0x84], 0x28
    CallAt(c, 0x0011D8B0, 0x0064E28F);  // 0064E28A call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E28F mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E295 add esp, 0x08
    Push(c, c.eax);  // 0064E298 push eax
    c.ecx = c.ecx + 0x238u;  // 0064E299 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0064E2A4);  // 0064E29F call 0x00461120
    Push(c, c.eax);  // 0064E2A4 push eax
    c.eax = R32(c.esp + 0x28u);  // 0064E2A5 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0064E2A9 push eax
    CallAt(c, R32(0x9225F0u), 0x0064E2B0);  // 0064E2AA call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0064E2B0 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0064E2B3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E2B7 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E2C0);  // 0064E2BB call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 0064E2C0 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0064E2C4 push ecx
    c.ecx = c.esp + 0x14u;  // 0064E2C5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x0064E2CE);  // 0064E2C9 call 0x0011A170
    Push(c, c.eax);  // 0064E2CE push eax
    c.edx = c.esp + 0x58u;  // 0064E2CF lea edx, [esp+0x58]
    Push(c, c.edx);  // 0064E2D3 push edx
    W32(c.esp + 0x84u, 0x29u);  // 0064E2D4 mov dword ptr [esp+0x84], 0x29
    W32(c.esp + 0x34u, 0xD360D04u);  // 0064E2DF mov dword ptr [esp+0x34], 0xD360D04
    CallAt(c, 0x0011D8B0, 0x0064E2EC);  // 0064E2E7 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0064E2EC add esp, 0x08
    c.ecx = R32(0x921F04u);  // 0064E2EF mov ecx, [0x00921F04]
    Push(c, c.eax);  // 0064E2F5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064E2F6 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064E301);  // 0064E2FC call 0x004641E0
    c.ecx = c.esp + 0x2Cu;  // 0064E301 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064E305 push ecx
    c.edx = c.esp + 0x2Cu;  // 0064E306 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0064E30A push edx
    c.ecx = c.eax;  // 0064E30B mov ecx, eax
    W32(c.esp + 0x44u, c.eax);  // 0064E30D mov [esp+0x44], eax
    CallAt(c, 0x0045E6D0, 0x0064E316);  // 0064E311 call 0x0045E6D0
    c.ecx = R32(c.esp + 0x3Cu);  // 0064E316 mov ecx, [esp+0x3C]
    c.eax = R32(c.ecx + 0x8u);  // 0064E31A mov eax, [ecx+0x08]
    if (R32(c.esp + 0x28u) == c.eax) {  // 0064E321 jnz 0x0064E348
        c.eax = c.esp + 0x60u;  // 0064E323 lea eax, [esp+0x60]
        Push(c, c.eax);  // 0064E327 push eax
        c.edx = c.esp + 0x40u;  // 0064E328 lea edx, [esp+0x40]
        Push(c, c.edx);  // 0064E32C push edx
        W32(c.esp + 0x68u, 0xD360D04u);  // 0064E32D mov dword ptr [esp+0x68], 0xD360D04
        W32(c.esp + 0x6Cu, 0x0u);  // 0064E335 mov dword ptr [esp+0x6C], 0x00
        CallAt(c, 0x004608A0, 0x0064E342);  // 0064E33D call 0x004608A0
        c.eax = R32(c.eax);  // 0064E342 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 0064E344 mov [esp+0x28], eax
    }
    Push(c, 0x10u);  // 0064E348 push 0x10
    CallAt(c, R32(0x922928u), 0x0064E350);  // 0064E34A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064E350 add esp, 0x04
    if (c.eax != 0) {  // 0064E355 jz 0x0064E377
        c.ecx = R32(c.esp + 0x10u);  // 0064E357 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x28u);  // 0064E35B mov edx, [esp+0x28]
        W32(c.eax, 0x7FFB54u);  // 0064E35F mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x604290u);  // 0064E365 mov dword ptr [eax+0x04], 0x604290
        W32(c.eax + 0x8u, c.ecx);  // 0064E36C mov [eax+0x08], ecx
        c.ecx = R32(c.edx + 0xCu);  // 0064E36F mov ecx, [edx+0x0C]
        W32(c.eax + 0xCu, c.ecx);  // 0064E372 mov [eax+0x0C], ecx
        goto loc_0064E379;  // 0064E375 jmp 0x0064E379
    }
    c.eax = 0u;  // 0064E377 xor eax, eax
loc_0064E379:
    c.edx = R32(c.esp + 0x10u);  // 0064E379 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 0064E37D push 0x00
    Push(c, c.eax);  // 0064E37F push eax
    Push(c, c.edx);  // 0064E380 push edx
    Push(c, 0x0u);  // 0064E381 push 0x00
    Push(c, 0x0u);  // 0064E383 push 0x00
    Push(c, 0x0u);  // 0064E385 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064E38D);  // 0064E387 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064E38D add esp, 0x18
    c.ecx = c.esp + 0x44u;  // 0064E390 lea ecx, [esp+0x44]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E394 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E39D);  // 0064E398 call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 0064E39D lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0064E3A1 push eax
    c.ecx = c.esp + 0x18u;  // 0064E3A2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x0064E3AB);  // 0064E3A6 call 0x0011A170
    Push(c, c.eax);  // 0064E3AB push eax
    c.ecx = c.esp + 0x58u;  // 0064E3AC lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064E3B0 push ecx
    W32(c.esp + 0x84u, 0x2Au);  // 0064E3B1 mov dword ptr [esp+0x84], 0x2A
    W32(c.esp + 0x4Cu, 0xA251A038u);  // 0064E3BC mov dword ptr [esp+0x4C], 0xA251A038
    CallAt(c, 0x0011D8B0, 0x0064E3C9);  // 0064E3C4 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E3C9 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E3CF add esp, 0x08
    Push(c, c.eax);  // 0064E3D2 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064E3D3 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064E3DE);  // 0064E3D9 call 0x004641E0
    c.edx = c.esp + 0x44u;  // 0064E3DE lea edx, [esp+0x44]
    Push(c, c.edx);  // 0064E3E2 push edx
    c.ecx = c.esp + 0x2Cu;  // 0064E3E3 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064E3E7 push ecx
    c.ecx = c.eax;  // 0064E3E8 mov ecx, eax
    W32(c.esp + 0x44u, c.eax);  // 0064E3EA mov [esp+0x44], eax
    CallAt(c, 0x0045E6D0, 0x0064E3F3);  // 0064E3EE call 0x0045E6D0
    c.ecx = R32(c.esp + 0x3Cu);  // 0064E3F3 mov ecx, [esp+0x3C]
    c.eax = R32(c.ecx + 0x8u);  // 0064E3F7 mov eax, [ecx+0x08]
    if (R32(c.esp + 0x28u) == c.eax) {  // 0064E3FE jnz 0x0064E425
        c.edx = c.esp + 0x60u;  // 0064E400 lea edx, [esp+0x60]
        Push(c, c.edx);  // 0064E404 push edx
        c.eax = c.esp + 0x48u;  // 0064E405 lea eax, [esp+0x48]
        Push(c, c.eax);  // 0064E409 push eax
        W32(c.esp + 0x68u, 0xA251A038u);  // 0064E40A mov dword ptr [esp+0x68], 0xA251A038
        W32(c.esp + 0x6Cu, 0x0u);  // 0064E412 mov dword ptr [esp+0x6C], 0x00
        CallAt(c, 0x004608A0, 0x0064E41F);  // 0064E41A call 0x004608A0
        c.ecx = R32(c.eax);  // 0064E41F mov ecx, [eax]
        W32(c.esp + 0x28u, c.ecx);  // 0064E421 mov [esp+0x28], ecx
    }
    Push(c, 0x10u);  // 0064E425 push 0x10
    CallAt(c, R32(0x922928u), 0x0064E42D);  // 0064E427 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064E42D add esp, 0x04
    if (c.eax != 0) {  // 0064E432 jz 0x0064E454
        c.edx = R32(c.esp + 0x14u);  // 0064E434 mov edx, [esp+0x14]
        c.ecx = R32(c.esp + 0x28u);  // 0064E438 mov ecx, [esp+0x28]
        W32(c.eax, 0x7FFB54u);  // 0064E43C mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x604290u);  // 0064E442 mov dword ptr [eax+0x04], 0x604290
        W32(c.eax + 0x8u, c.edx);  // 0064E449 mov [eax+0x08], edx
        c.edx = R32(c.ecx + 0xCu);  // 0064E44C mov edx, [ecx+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 0064E44F mov [eax+0x0C], edx
        goto loc_0064E456;  // 0064E452 jmp 0x0064E456
    }
    c.eax = 0u;  // 0064E454 xor eax, eax
loc_0064E456:
    Push(c, 0x0u);  // 0064E456 push 0x00
    Push(c, c.eax);  // 0064E458 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0064E459 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0064E45D push eax
    Push(c, 0x0u);  // 0064E45E push 0x00
    Push(c, 0x0u);  // 0064E460 push 0x00
    Push(c, 0x0u);  // 0064E462 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064E46A);  // 0064E464 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064E46A add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 0064E46D lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E471 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E47A);  // 0064E475 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0064E47A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064E47E push ecx
    c.ecx = c.esp + 0x34u;  // 0064E47F lea ecx, [esp+0x34]
    CallAt(c, 0x0011A170, 0x0064E488);  // 0064E483 call 0x0011A170
    Push(c, c.eax);  // 0064E488 push eax
    c.edx = c.esp + 0x58u;  // 0064E489 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0064E48D push edx
    W32(c.esp + 0x84u, 0x2Bu);  // 0064E48E mov dword ptr [esp+0x84], 0x2B
    W32(c.esp + 0x4Cu, 0x3D4DB5C1u);  // 0064E499 mov dword ptr [esp+0x4C], 0x3D4DB5C1
    CallAt(c, 0x0011D8B0, 0x0064E4A6);  // 0064E4A1 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E4A6 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E4AC add esp, 0x08
    Push(c, c.eax);  // 0064E4AF push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064E4B0 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064E4BB);  // 0064E4B6 call 0x004641E0
    c.ecx = c.esp + 0x44u;  // 0064E4BB lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0064E4BF push ecx
    c.edx = c.esp + 0x2Cu;  // 0064E4C0 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0064E4C4 push edx
    c.ecx = c.eax;  // 0064E4C5 mov ecx, eax
    W32(c.esp + 0x44u, c.eax);  // 0064E4C7 mov [esp+0x44], eax
    CallAt(c, 0x0045E6D0, 0x0064E4D0);  // 0064E4CB call 0x0045E6D0
    c.ecx = R32(c.esp + 0x3Cu);  // 0064E4D0 mov ecx, [esp+0x3C]
    c.eax = R32(c.ecx + 0x8u);  // 0064E4D4 mov eax, [ecx+0x08]
    if (R32(c.esp + 0x28u) == c.eax) {  // 0064E4DB jnz 0x0064E502
        c.eax = c.esp + 0x60u;  // 0064E4DD lea eax, [esp+0x60]
        Push(c, c.eax);  // 0064E4E1 push eax
        c.edx = c.esp + 0x48u;  // 0064E4E2 lea edx, [esp+0x48]
        Push(c, c.edx);  // 0064E4E6 push edx
        W32(c.esp + 0x68u, 0x3D4DB5C1u);  // 0064E4E7 mov dword ptr [esp+0x68], 0x3D4DB5C1
        W32(c.esp + 0x6Cu, 0x0u);  // 0064E4EF mov dword ptr [esp+0x6C], 0x00
        CallAt(c, 0x004608A0, 0x0064E4FC);  // 0064E4F7 call 0x004608A0
        c.eax = R32(c.eax);  // 0064E4FC mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 0064E4FE mov [esp+0x28], eax
    }
    Push(c, 0x10u);  // 0064E502 push 0x10
    CallAt(c, R32(0x922928u), 0x0064E50A);  // 0064E504 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064E50A add esp, 0x04
    if (c.eax != 0) {  // 0064E50F jz 0x0064E52D
        c.ecx = R32(c.esp + 0x28u);  // 0064E511 mov ecx, [esp+0x28]
        W32(c.eax, 0x7FFB54u);  // 0064E515 mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x604290u);  // 0064E51B mov dword ptr [eax+0x04], 0x604290
        W32(c.eax + 0x8u, c.edi);  // 0064E522 mov [eax+0x08], edi
        c.edx = R32(c.ecx + 0xCu);  // 0064E525 mov edx, [ecx+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 0064E528 mov [eax+0x0C], edx
        goto loc_0064E52F;  // 0064E52B jmp 0x0064E52F
    }
    c.eax = 0u;  // 0064E52D xor eax, eax
loc_0064E52F:
    Push(c, 0x0u);  // 0064E52F push 0x00
    Push(c, c.eax);  // 0064E531 push eax
    Push(c, c.edi);  // 0064E532 push edi
    Push(c, 0x0u);  // 0064E533 push 0x00
    Push(c, 0x0u);  // 0064E535 push 0x00
    Push(c, 0x0u);  // 0064E537 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064E53F);  // 0064E539 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064E53F add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 0064E542 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E546 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E54F);  // 0064E54A call 0x0011D640
    c.eax = c.esp + 0x30u;  // 0064E54F lea eax, [esp+0x30]
    Push(c, c.eax);  // 0064E553 push eax
    c.ecx = c.esp + 0x1Cu;  // 0064E554 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x0064E55D);  // 0064E558 call 0x0011A170
    Push(c, c.eax);  // 0064E55D push eax
    c.ecx = c.esp + 0x58u;  // 0064E55E lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064E562 push ecx
    W32(c.esp + 0x84u, 0x2Cu);  // 0064E563 mov dword ptr [esp+0x84], 0x2C
    W32(c.esp + 0x4Cu, 0xA251A020u);  // 0064E56E mov dword ptr [esp+0x4C], 0xA251A020
    CallAt(c, 0x0011D8B0, 0x0064E57B);  // 0064E576 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E57B mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E581 add esp, 0x08
    Push(c, c.eax);  // 0064E584 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064E585 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064E590);  // 0064E58B call 0x004641E0
    c.edx = c.esp + 0x44u;  // 0064E590 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0064E594 push edx
    c.ecx = c.esp + 0x2Cu;  // 0064E595 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064E599 push ecx
    c.ecx = c.eax;  // 0064E59A mov ecx, eax
    W32(c.esp + 0x44u, c.eax);  // 0064E59C mov [esp+0x44], eax
    CallAt(c, 0x0045E6D0, 0x0064E5A5);  // 0064E5A0 call 0x0045E6D0
    c.ecx = R32(c.esp + 0x3Cu);  // 0064E5A5 mov ecx, [esp+0x3C]
    c.eax = R32(c.ecx + 0x8u);  // 0064E5A9 mov eax, [ecx+0x08]
    if (R32(c.esp + 0x28u) == c.eax) {  // 0064E5B0 jnz 0x0064E5D7
        c.edx = c.esp + 0x60u;  // 0064E5B2 lea edx, [esp+0x60]
        Push(c, c.edx);  // 0064E5B6 push edx
        c.eax = c.esp + 0x48u;  // 0064E5B7 lea eax, [esp+0x48]
        Push(c, c.eax);  // 0064E5BB push eax
        W32(c.esp + 0x68u, 0xA251A020u);  // 0064E5BC mov dword ptr [esp+0x68], 0xA251A020
        W32(c.esp + 0x6Cu, 0x0u);  // 0064E5C4 mov dword ptr [esp+0x6C], 0x00
        CallAt(c, 0x004608A0, 0x0064E5D1);  // 0064E5CC call 0x004608A0
        c.ecx = R32(c.eax);  // 0064E5D1 mov ecx, [eax]
        W32(c.esp + 0x28u, c.ecx);  // 0064E5D3 mov [esp+0x28], ecx
    }
    Push(c, 0x10u);  // 0064E5D7 push 0x10
    CallAt(c, R32(0x922928u), 0x0064E5DF);  // 0064E5D9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064E5DF add esp, 0x04
    if (c.eax != 0) {  // 0064E5E4 jz 0x0064E606
        c.edx = R32(c.esp + 0x18u);  // 0064E5E6 mov edx, [esp+0x18]
        c.ecx = R32(c.esp + 0x28u);  // 0064E5EA mov ecx, [esp+0x28]
        W32(c.eax, 0x7FFB54u);  // 0064E5EE mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x604290u);  // 0064E5F4 mov dword ptr [eax+0x04], 0x604290
        W32(c.eax + 0x8u, c.edx);  // 0064E5FB mov [eax+0x08], edx
        c.edx = R32(c.ecx + 0xCu);  // 0064E5FE mov edx, [ecx+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 0064E601 mov [eax+0x0C], edx
        goto loc_0064E608;  // 0064E604 jmp 0x0064E608
    }
    c.eax = 0u;  // 0064E606 xor eax, eax
loc_0064E608:
    Push(c, 0x0u);  // 0064E608 push 0x00
    Push(c, c.eax);  // 0064E60A push eax
    c.eax = R32(c.esp + 0x20u);  // 0064E60B mov eax, [esp+0x20]
    Push(c, c.eax);  // 0064E60F push eax
    Push(c, 0x0u);  // 0064E610 push 0x00
    Push(c, 0x0u);  // 0064E612 push 0x00
    Push(c, 0x0u);  // 0064E614 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064E61C);  // 0064E616 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064E61C add esp, 0x18
    c.ecx = c.esp + 0x30u;  // 0064E61F lea ecx, [esp+0x30]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E623 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E62C);  // 0064E627 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 0064E62C lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0064E630 push ecx
    c.ecx = c.esp + 0x38u;  // 0064E631 lea ecx, [esp+0x38]
    CallAt(c, 0x0011A170, 0x0064E63A);  // 0064E635 call 0x0011A170
    Push(c, c.eax);  // 0064E63A push eax
    c.edx = c.esp + 0x58u;  // 0064E63B lea edx, [esp+0x58]
    Push(c, c.edx);  // 0064E63F push edx
    W32(c.esp + 0x84u, 0x2Du);  // 0064E640 mov dword ptr [esp+0x84], 0x2D
    W32(c.esp + 0x4Cu, 0xBF3065C8u);  // 0064E64B mov dword ptr [esp+0x4C], 0xBF3065C8
    CallAt(c, 0x0011D8B0, 0x0064E658);  // 0064E653 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E658 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E65E add esp, 0x08
    Push(c, c.eax);  // 0064E661 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064E662 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064E66D);  // 0064E668 call 0x004641E0
    c.ecx = c.esp + 0x44u;  // 0064E66D lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0064E671 push ecx
    c.edx = c.esp + 0x2Cu;  // 0064E672 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0064E676 push edx
    c.ecx = c.eax;  // 0064E677 mov ecx, eax
    W32(c.esp + 0x44u, c.eax);  // 0064E679 mov [esp+0x44], eax
    CallAt(c, 0x0045E6D0, 0x0064E682);  // 0064E67D call 0x0045E6D0
    c.ecx = R32(c.esp + 0x3Cu);  // 0064E682 mov ecx, [esp+0x3C]
    c.eax = R32(c.ecx + 0x8u);  // 0064E686 mov eax, [ecx+0x08]
    if (R32(c.esp + 0x28u) == c.eax) {  // 0064E68D jnz 0x0064E6B4
        c.eax = c.esp + 0x60u;  // 0064E68F lea eax, [esp+0x60]
        Push(c, c.eax);  // 0064E693 push eax
        c.edx = c.esp + 0x48u;  // 0064E694 lea edx, [esp+0x48]
        Push(c, c.edx);  // 0064E698 push edx
        W32(c.esp + 0x68u, 0xBF3065C8u);  // 0064E699 mov dword ptr [esp+0x68], 0xBF3065C8
        W32(c.esp + 0x6Cu, 0x0u);  // 0064E6A1 mov dword ptr [esp+0x6C], 0x00
        CallAt(c, 0x004608A0, 0x0064E6AE);  // 0064E6A9 call 0x004608A0
        c.eax = R32(c.eax);  // 0064E6AE mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 0064E6B0 mov [esp+0x28], eax
    }
    Push(c, 0x10u);  // 0064E6B4 push 0x10
    CallAt(c, R32(0x922928u), 0x0064E6BC);  // 0064E6B6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064E6BC add esp, 0x04
    if (c.eax != 0) {  // 0064E6C1 jz 0x0064E6DF
        c.ecx = R32(c.esp + 0x28u);  // 0064E6C3 mov ecx, [esp+0x28]
        W32(c.eax, 0x7FFB54u);  // 0064E6C7 mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x604290u);  // 0064E6CD mov dword ptr [eax+0x04], 0x604290
        W32(c.eax + 0x8u, c.ebx);  // 0064E6D4 mov [eax+0x08], ebx
        c.edx = R32(c.ecx + 0xCu);  // 0064E6D7 mov edx, [ecx+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 0064E6DA mov [eax+0x0C], edx
        goto loc_0064E6E1;  // 0064E6DD jmp 0x0064E6E1
    }
    c.eax = 0u;  // 0064E6DF xor eax, eax
loc_0064E6E1:
    Push(c, 0x0u);  // 0064E6E1 push 0x00
    Push(c, c.eax);  // 0064E6E3 push eax
    Push(c, c.ebx);  // 0064E6E4 push ebx
    Push(c, 0x0u);  // 0064E6E5 push 0x00
    Push(c, 0x0u);  // 0064E6E7 push 0x00
    Push(c, 0x0u);  // 0064E6E9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064E6F1);  // 0064E6EB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064E6F1 add esp, 0x18
    c.ecx = c.esp + 0x30u;  // 0064E6F4 lea ecx, [esp+0x30]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E6F8 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E701);  // 0064E6FC call 0x0011D640
    c.eax = c.esp + 0x34u;  // 0064E701 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0064E705 push eax
    c.ecx = c.esp + 0x20u;  // 0064E706 lea ecx, [esp+0x20]
    CallAt(c, 0x0011A170, 0x0064E70F);  // 0064E70A call 0x0011A170
    Push(c, c.eax);  // 0064E70F push eax
    c.ecx = c.esp + 0x58u;  // 0064E710 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064E714 push ecx
    W32(c.esp + 0x84u, 0x2Eu);  // 0064E715 mov dword ptr [esp+0x84], 0x2E
    W32(c.esp + 0x4Cu, 0x8897374Fu);  // 0064E720 mov dword ptr [esp+0x4C], 0x8897374F
    CallAt(c, 0x0011D8B0, 0x0064E72D);  // 0064E728 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E72D mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E733 add esp, 0x08
    Push(c, c.eax);  // 0064E736 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064E737 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064E742);  // 0064E73D call 0x004641E0
    c.edx = c.esp + 0x44u;  // 0064E742 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0064E746 push edx
    c.ecx = c.esp + 0x2Cu;  // 0064E747 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064E74B push ecx
    c.ecx = c.eax;  // 0064E74C mov ecx, eax
    W32(c.esp + 0x44u, c.eax);  // 0064E74E mov [esp+0x44], eax
    CallAt(c, 0x0045E6D0, 0x0064E757);  // 0064E752 call 0x0045E6D0
    c.ecx = R32(c.esp + 0x3Cu);  // 0064E757 mov ecx, [esp+0x3C]
    c.eax = R32(c.ecx + 0x8u);  // 0064E75B mov eax, [ecx+0x08]
    if (R32(c.esp + 0x28u) == c.eax) {  // 0064E762 jnz 0x0064E789
        c.edx = c.esp + 0x60u;  // 0064E764 lea edx, [esp+0x60]
        Push(c, c.edx);  // 0064E768 push edx
        c.eax = c.esp + 0x48u;  // 0064E769 lea eax, [esp+0x48]
        Push(c, c.eax);  // 0064E76D push eax
        W32(c.esp + 0x68u, 0x8897374Fu);  // 0064E76E mov dword ptr [esp+0x68], 0x8897374F
        W32(c.esp + 0x6Cu, 0x0u);  // 0064E776 mov dword ptr [esp+0x6C], 0x00
        CallAt(c, 0x004608A0, 0x0064E783);  // 0064E77E call 0x004608A0
        c.ecx = R32(c.eax);  // 0064E783 mov ecx, [eax]
        W32(c.esp + 0x28u, c.ecx);  // 0064E785 mov [esp+0x28], ecx
    }
    Push(c, 0x10u);  // 0064E789 push 0x10
    CallAt(c, R32(0x922928u), 0x0064E791);  // 0064E78B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064E791 add esp, 0x04
    if (c.eax != 0) {  // 0064E796 jz 0x0064E7B8
        c.edx = R32(c.esp + 0x1Cu);  // 0064E798 mov edx, [esp+0x1C]
        c.ecx = R32(c.esp + 0x28u);  // 0064E79C mov ecx, [esp+0x28]
        W32(c.eax, 0x7FFB54u);  // 0064E7A0 mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x604290u);  // 0064E7A6 mov dword ptr [eax+0x04], 0x604290
        W32(c.eax + 0x8u, c.edx);  // 0064E7AD mov [eax+0x08], edx
        c.edx = R32(c.ecx + 0xCu);  // 0064E7B0 mov edx, [ecx+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 0064E7B3 mov [eax+0x0C], edx
        goto loc_0064E7BA;  // 0064E7B6 jmp 0x0064E7BA
    }
    c.eax = 0u;  // 0064E7B8 xor eax, eax
loc_0064E7BA:
    Push(c, 0x0u);  // 0064E7BA push 0x00
    Push(c, c.eax);  // 0064E7BC push eax
    c.eax = R32(c.esp + 0x24u);  // 0064E7BD mov eax, [esp+0x24]
    Push(c, c.eax);  // 0064E7C1 push eax
    Push(c, 0x0u);  // 0064E7C2 push 0x00
    Push(c, 0x0u);  // 0064E7C4 push 0x00
    Push(c, 0x0u);  // 0064E7C6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064E7CE);  // 0064E7C8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064E7CE add esp, 0x18
    c.ecx = c.esp + 0x34u;  // 0064E7D1 lea ecx, [esp+0x34]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E7D5 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E7DE);  // 0064E7D9 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 0064E7DE lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0064E7E2 push ecx
    c.ecx = c.esp + 0x3Cu;  // 0064E7E3 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A170, 0x0064E7EC);  // 0064E7E7 call 0x0011A170
    Push(c, c.eax);  // 0064E7EC push eax
    c.edx = c.esp + 0x58u;  // 0064E7ED lea edx, [esp+0x58]
    Push(c, c.edx);  // 0064E7F1 push edx
    W32(c.esp + 0x84u, 0x2Fu);  // 0064E7F2 mov dword ptr [esp+0x84], 0x2F
    W32(c.esp + 0x4Cu, 0x314DB5C1u);  // 0064E7FD mov dword ptr [esp+0x4C], 0x314DB5C1
    CallAt(c, 0x0011D8B0, 0x0064E80A);  // 0064E805 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E80A mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E810 add esp, 0x08
    Push(c, c.eax);  // 0064E813 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064E814 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064E81F);  // 0064E81A call 0x004641E0
    c.ecx = c.esp + 0x44u;  // 0064E81F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0064E823 push ecx
    c.edx = c.esp + 0x2Cu;  // 0064E824 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0064E828 push edx
    c.ecx = c.eax;  // 0064E829 mov ecx, eax
    W32(c.esp + 0x44u, c.eax);  // 0064E82B mov [esp+0x44], eax
    CallAt(c, 0x0045E6D0, 0x0064E834);  // 0064E82F call 0x0045E6D0
    c.ecx = R32(c.esp + 0x3Cu);  // 0064E834 mov ecx, [esp+0x3C]
    c.eax = R32(c.ecx + 0x8u);  // 0064E838 mov eax, [ecx+0x08]
    if (R32(c.esp + 0x28u) == c.eax) {  // 0064E83F jnz 0x0064E866
        c.eax = c.esp + 0x60u;  // 0064E841 lea eax, [esp+0x60]
        Push(c, c.eax);  // 0064E845 push eax
        c.edx = c.esp + 0x48u;  // 0064E846 lea edx, [esp+0x48]
        Push(c, c.edx);  // 0064E84A push edx
        W32(c.esp + 0x68u, 0x314DB5C1u);  // 0064E84B mov dword ptr [esp+0x68], 0x314DB5C1
        W32(c.esp + 0x6Cu, 0x0u);  // 0064E853 mov dword ptr [esp+0x6C], 0x00
        CallAt(c, 0x004608A0, 0x0064E860);  // 0064E85B call 0x004608A0
        c.eax = R32(c.eax);  // 0064E860 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 0064E862 mov [esp+0x28], eax
    }
    Push(c, 0x10u);  // 0064E866 push 0x10
    CallAt(c, R32(0x922928u), 0x0064E86E);  // 0064E868 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064E86E add esp, 0x04
    if (c.eax != 0) {  // 0064E873 jz 0x0064E891
        c.ecx = R32(c.esp + 0x28u);  // 0064E875 mov ecx, [esp+0x28]
        W32(c.eax, 0x7FFB54u);  // 0064E879 mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x604290u);  // 0064E87F mov dword ptr [eax+0x04], 0x604290
        W32(c.eax + 0x8u, c.ebp);  // 0064E886 mov [eax+0x08], ebp
        c.edx = R32(c.ecx + 0xCu);  // 0064E889 mov edx, [ecx+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 0064E88C mov [eax+0x0C], edx
        goto loc_0064E893;  // 0064E88F jmp 0x0064E893
    }
    c.eax = 0u;  // 0064E891 xor eax, eax
loc_0064E893:
    Push(c, 0x0u);  // 0064E893 push 0x00
    Push(c, c.eax);  // 0064E895 push eax
    Push(c, c.ebp);  // 0064E896 push ebp
    Push(c, 0x0u);  // 0064E897 push 0x00
    Push(c, 0x0u);  // 0064E899 push 0x00
    Push(c, 0x0u);  // 0064E89B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064E8A3);  // 0064E89D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064E8A3 add esp, 0x18
    c.ecx = c.esp + 0x34u;  // 0064E8A6 lea ecx, [esp+0x34]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E8AA mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E8B3);  // 0064E8AE call 0x0011D640
    c.eax = c.esp + 0x38u;  // 0064E8B3 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0064E8B7 push eax
    c.ecx = c.esp + 0x24u;  // 0064E8B8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011A170, 0x0064E8C1);  // 0064E8BC call 0x0011A170
    Push(c, c.eax);  // 0064E8C1 push eax
    c.ecx = c.esp + 0x58u;  // 0064E8C2 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064E8C6 push ecx
    W32(c.esp + 0x84u, 0x30u);  // 0064E8C7 mov dword ptr [esp+0x84], 0x30
    W32(c.esp + 0x4Cu, 0xA251A010u);  // 0064E8D2 mov dword ptr [esp+0x4C], 0xA251A010
    CallAt(c, 0x0011D8B0, 0x0064E8DF);  // 0064E8DA call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E8DF mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E8E5 add esp, 0x08
    Push(c, c.eax);  // 0064E8E8 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064E8E9 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064E8F4);  // 0064E8EF call 0x004641E0
    c.edx = c.esp + 0x44u;  // 0064E8F4 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0064E8F8 push edx
    c.ecx = c.esp + 0x2Cu;  // 0064E8F9 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064E8FD push ecx
    c.ecx = c.eax;  // 0064E8FE mov ecx, eax
    W32(c.esp + 0x44u, c.eax);  // 0064E900 mov [esp+0x44], eax
    CallAt(c, 0x0045E6D0, 0x0064E909);  // 0064E904 call 0x0045E6D0
    c.ecx = R32(c.esp + 0x3Cu);  // 0064E909 mov ecx, [esp+0x3C]
    c.eax = R32(c.ecx + 0x8u);  // 0064E90D mov eax, [ecx+0x08]
    if (R32(c.esp + 0x28u) == c.eax) {  // 0064E914 jnz 0x0064E93B
        c.edx = c.esp + 0x60u;  // 0064E916 lea edx, [esp+0x60]
        Push(c, c.edx);  // 0064E91A push edx
        c.eax = c.esp + 0x48u;  // 0064E91B lea eax, [esp+0x48]
        Push(c, c.eax);  // 0064E91F push eax
        W32(c.esp + 0x68u, 0xA251A010u);  // 0064E920 mov dword ptr [esp+0x68], 0xA251A010
        W32(c.esp + 0x6Cu, 0x0u);  // 0064E928 mov dword ptr [esp+0x6C], 0x00
        CallAt(c, 0x004608A0, 0x0064E935);  // 0064E930 call 0x004608A0
        c.ecx = R32(c.eax);  // 0064E935 mov ecx, [eax]
        W32(c.esp + 0x28u, c.ecx);  // 0064E937 mov [esp+0x28], ecx
    }
    Push(c, 0x10u);  // 0064E93B push 0x10
    CallAt(c, R32(0x922928u), 0x0064E943);  // 0064E93D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064E943 add esp, 0x04
    if (c.eax != 0) {  // 0064E948 jz 0x0064E96A
        c.edx = R32(c.esp + 0x20u);  // 0064E94A mov edx, [esp+0x20]
        c.ecx = R32(c.esp + 0x28u);  // 0064E94E mov ecx, [esp+0x28]
        W32(c.eax, 0x7FFB54u);  // 0064E952 mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x604290u);  // 0064E958 mov dword ptr [eax+0x04], 0x604290
        W32(c.eax + 0x8u, c.edx);  // 0064E95F mov [eax+0x08], edx
        c.edx = R32(c.ecx + 0xCu);  // 0064E962 mov edx, [ecx+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 0064E965 mov [eax+0x0C], edx
        goto loc_0064E96C;  // 0064E968 jmp 0x0064E96C
    }
    c.eax = 0u;  // 0064E96A xor eax, eax
loc_0064E96C:
    Push(c, 0x0u);  // 0064E96C push 0x00
    Push(c, c.eax);  // 0064E96E push eax
    c.eax = R32(c.esp + 0x28u);  // 0064E96F mov eax, [esp+0x28]
    Push(c, c.eax);  // 0064E973 push eax
    Push(c, 0x0u);  // 0064E974 push 0x00
    Push(c, 0x0u);  // 0064E976 push 0x00
    Push(c, 0x0u);  // 0064E978 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064E980);  // 0064E97A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064E980 add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 0064E983 lea ecx, [esp+0x38]
    W32(c.esp + 0x7Cu, c.esi);  // 0064E987 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064E990);  // 0064E98B call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 0064E990 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0064E994 push ecx
    c.ecx = c.esp + 0x28u;  // 0064E995 lea ecx, [esp+0x28]
    CallAt(c, 0x0011A170, 0x0064E99E);  // 0064E999 call 0x0011A170
    Push(c, c.eax);  // 0064E99E push eax
    c.edx = c.esp + 0x64u;  // 0064E99F lea edx, [esp+0x64]
    Push(c, c.edx);  // 0064E9A3 push edx
    W32(c.esp + 0x84u, 0x31u);  // 0064E9A4 mov dword ptr [esp+0x84], 0x31
    W32(c.esp + 0x4Cu, 0xDCAE40D6u);  // 0064E9AF mov dword ptr [esp+0x4C], 0xDCAE40D6
    CallAt(c, 0x0011D8B0, 0x0064E9BC);  // 0064E9B7 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064E9BC mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064E9C2 add esp, 0x08
    Push(c, c.eax);  // 0064E9C5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064E9C6 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064E9D1);  // 0064E9CC call 0x004641E0
    c.ecx = c.esp + 0x44u;  // 0064E9D1 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0064E9D5 push ecx
    c.edx = c.esp + 0x2Cu;  // 0064E9D6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0064E9DA push edx
    c.ecx = c.eax;  // 0064E9DB mov ecx, eax
    W32(c.esp + 0x44u, c.eax);  // 0064E9DD mov [esp+0x44], eax
    CallAt(c, 0x0045E6D0, 0x0064E9E6);  // 0064E9E1 call 0x0045E6D0
    c.ecx = R32(c.esp + 0x3Cu);  // 0064E9E6 mov ecx, [esp+0x3C]
    c.eax = R32(c.ecx + 0x8u);  // 0064E9EA mov eax, [ecx+0x08]
    if (R32(c.esp + 0x28u) == c.eax) {  // 0064E9F1 jnz 0x0064EA18
        c.eax = c.esp + 0x54u;  // 0064E9F3 lea eax, [esp+0x54]
        Push(c, c.eax);  // 0064E9F7 push eax
        c.edx = c.esp + 0x6Cu;  // 0064E9F8 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 0064E9FC push edx
        W32(c.esp + 0x5Cu, 0xDCAE40D6u);  // 0064E9FD mov dword ptr [esp+0x5C], 0xDCAE40D6
        W32(c.esp + 0x60u, 0x0u);  // 0064EA05 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x0064EA12);  // 0064EA0D call 0x004608A0
        c.eax = R32(c.eax);  // 0064EA12 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 0064EA14 mov [esp+0x28], eax
    }
    Push(c, 0x10u);  // 0064EA18 push 0x10
    CallAt(c, R32(0x922928u), 0x0064EA20);  // 0064EA1A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064EA20 add esp, 0x04
    if (c.eax != 0) {  // 0064EA25 jz 0x0064EA47
        c.ecx = R32(c.esp + 0x24u);  // 0064EA27 mov ecx, [esp+0x24]
        c.edx = R32(c.esp + 0x28u);  // 0064EA2B mov edx, [esp+0x28]
        W32(c.eax, 0x7FFB54u);  // 0064EA2F mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x604290u);  // 0064EA35 mov dword ptr [eax+0x04], 0x604290
        W32(c.eax + 0x8u, c.ecx);  // 0064EA3C mov [eax+0x08], ecx
        c.ecx = R32(c.edx + 0xCu);  // 0064EA3F mov ecx, [edx+0x0C]
        W32(c.eax + 0xCu, c.ecx);  // 0064EA42 mov [eax+0x0C], ecx
        goto loc_0064EA49;  // 0064EA45 jmp 0x0064EA49
    }
    c.eax = 0u;  // 0064EA47 xor eax, eax
loc_0064EA49:
    c.edx = R32(c.esp + 0x24u);  // 0064EA49 mov edx, [esp+0x24]
    Push(c, 0x0u);  // 0064EA4D push 0x00
    Push(c, c.eax);  // 0064EA4F push eax
    Push(c, c.edx);  // 0064EA50 push edx
    Push(c, 0x0u);  // 0064EA51 push 0x00
    Push(c, 0x0u);  // 0064EA53 push 0x00
    Push(c, 0x0u);  // 0064EA55 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064EA5D);  // 0064EA57 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064EA5D add esp, 0x18
    c.ecx = c.esp + 0x50u;  // 0064EA60 lea ecx, [esp+0x50]
    W32(c.esp + 0x7Cu, c.esi);  // 0064EA64 mov [esp+0x7C], esi
    CallAt(c, 0x0011D640, 0x0064EA6D);  // 0064EA68 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064EA6D mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0064EA74 jz 0x0064EA7B
        c.ecx = c.eax + 0x4u;  // 0064EA76 lea ecx, [eax+0x04]
        goto loc_0064EA7D;  // 0064EA79 jmp 0x0064EA7D
    }
    c.ecx = 0u;  // 0064EA7B xor ecx, ecx
loc_0064EA7D:
    c.eax = 0x674B4D0Au;  // 0064EA7D mov eax, 0x674B4D0A
    Push(c, c.eax);  // 0064EA82 push eax
    Push(c, c.ecx);  // 0064EA83 push ecx
    c.ecx = R32(c.ecx);  // 0064EA84 mov ecx, [ecx]
    c.eax = c.esp;  // 0064EA86 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0064EA88 mov [esp+0x5C], esp
    W32(c.eax, c.ecx);  // 0064EA8C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0064EA93);  // 0064EA8E call 0x0011E570
    Push(c, 0x3F000000u);  // 0064EA93 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0064EA9D);  // 0064EA98 call 0x0011E4F0
    c.edx = R32(c.esp + 0x1Cu);  // 0064EA9D mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0064EAA1 push edx
    CallAt(c, R32(0x922540u), 0x0064EAA8);  // 0064EAA2 call [0x00922540]
    c.eax = R32(c.esp + 0x24u);  // 0064EAA8 mov eax, [esp+0x24]
    Push(c, c.eax);  // 0064EAAC push eax
    CallAt(c, R32(0x922540u), 0x0064EAB3);  // 0064EAAD call [0x00922540]
    Push(c, c.edi);  // 0064EAB3 push edi
    CallAt(c, R32(0x922540u), 0x0064EABA);  // 0064EAB4 call [0x00922540]
    c.ecx = R32(c.esp + 0x30u);  // 0064EABA mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0064EABE push ecx
    CallAt(c, R32(0x922540u), 0x0064EAC5);  // 0064EABF call [0x00922540]
    Push(c, c.ebx);  // 0064EAC5 push ebx
    CallAt(c, R32(0x922540u), 0x0064EACC);  // 0064EAC6 call [0x00922540]
    c.edx = R32(c.esp + 0x3Cu);  // 0064EACC mov edx, [esp+0x3C]
    Push(c, c.edx);  // 0064EAD0 push edx
    CallAt(c, R32(0x922540u), 0x0064EAD7);  // 0064EAD1 call [0x00922540]
    Push(c, c.ebp);  // 0064EAD7 push ebp
    CallAt(c, R32(0x922540u), 0x0064EADE);  // 0064EAD8 call [0x00922540]
    c.eax = R32(c.esp + 0x48u);  // 0064EADE mov eax, [esp+0x48]
    Push(c, c.eax);  // 0064EAE2 push eax
    CallAt(c, R32(0x922540u), 0x0064EAE9);  // 0064EAE3 call [0x00922540]
    c.ecx = R32(c.esp + 0x50u);  // 0064EAE9 mov ecx, [esp+0x50]
    Push(c, c.ecx);  // 0064EAED push ecx
    CallAt(c, R32(0x922540u), 0x0064EAF4);  // 0064EAEE call [0x00922540]
    c.ecx = R32(c.esp + 0xA4u);  // 0064EAF4 mov ecx, [esp+0xA4]
    c.esp = c.esp + 0x30u;  // 0064EAFB add esp, 0x30
    c.edi = Pop(c);  // 0064EAFE pop edi
    W32(c.fs_base, c.ecx);  // 0064EAFF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0064EB06 pop esi
    c.ebp = Pop(c);  // 0064EB07 pop ebp
    c.ebx = Pop(c);  // 0064EB08 pop ebx
    c.esp = c.ebp;  // 0064EB09 mov esp, ebp
    c.ebp = Pop(c);  // 0064EB0B pop ebp
    return Ret(c);  // 0064EB0C ret
}

// BroLvl_piano_lupo_SkipToEvent8Battle_WaitFrames_6553A0 (006553A0): the texts BG_PIANO_EXT_3, 10000, r_zfar, ev8_battle_skipto_playerstart, piano_lupo_zone15, ev8_very_far_mortars, ev8_close_mortars, shooting_drone_trig, ev6_navmed_move2, ev6_navmed_move3, naval guy move up 4, naval guy move up 5, ev6_nav_move6, naval guy move up 7, naval guy move up 8, ev6_nav_move9, naval guy move up 9b, naval guy move up 10, naval guy move up 11, ev8_battle_skipto_start4, ev8_battle_skipto_start1, ev8_battle_skipto_start2, ev8_battle_skipto_start5, ev8_battle_skipto_start3, ev8_front_door, targetname, ev8_naval_goal11; calls ScriptString_FromText, BroScr_MusicStopThenPlay, ScriptString_Release, Scr_WaitFrames, Scr_WaitTill, Scr_WaitOnObject, Scr_GetArgStrings, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, BroLvl_piano_lupo_SpawnMangin_WaitNotify_612FA0, Scr_Wait, Scr_HashName, Scr_Free; the script interface's 0x9222E4, 0x922928, 0x92216C, 0x9221A4, 0x9221C4, 0x922B20, 0x922494, 0x92252C, 0x92250C, 0x922BA0, 0x9226F8, 0x922214, 0x922210, 0x922570, 0x9221CC; an SEH frame
void BroLvl_piano_lupo_SkipToEvent8Battle_WaitFrames_6553A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006553A0 push 0xFFFFFFFF
    Push(c, 0x358074u);  // 006553A2 push 0x358074
    c.eax = R32(c.fs_base);  // 006553A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006553AD push eax
    W32(c.fs_base, c.esp);  // 006553AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 006553B5 sub esp, 0x54
    c.eax = R32(0x921F04u);  // 006553B8 mov eax, [0x00921F04]
    Push(c, c.ebx);  // 006553BD push ebx
    Push(c, c.ebp);  // 006553BE push ebp
    Push(c, c.esi);  // 006553BF push esi
    Push(c, c.edi);  // 006553C0 push edi
    Push(c, 0x80F378u);  // 006553C1 push 0x80F378
    c.ecx = c.esp + 0x14u;  // 006553C6 lea ecx, [esp+0x14]
    W8(c.eax + 0x260u, uint8_t(0x1u));  // 006553CA mov byte ptr [eax+0x260], 0x01
    CallAt(c, 0x0011EB50, 0x006553D6);  // 006553D1 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 006553D6 lea ecx, [esp+0x10]
    c.edi = 0u;  // 006553DA xor edi, edi
    Push(c, c.ecx);  // 006553DC push ecx
    W32(c.esp + 0x70u, c.edi);  // 006553DD mov [esp+0x70], edi
    CallAt(c, 0x00182650, 0x006553E6);  // 006553E1 call 0x00182650
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006553E6 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 006553E9 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006553EC lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.ebx);  // 006553F0 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x006553F9);  // 006553F4 call 0x0011D640
    c.edx = R32(0x921F04u);  // 006553F9 mov edx, [0x00921F04]
    W8(c.edx + 0x8F0u, uint8_t(0x0u));  // 006553FF mov byte ptr [edx+0x8F0], 0x00
    c.eax = R32(0x921F04u);  // 00655406 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, 0x7u);  // 0065540B mov dword ptr [eax+0x864], 0x07
    c.ecx = R32(0x921F04u);  // 00655415 mov ecx, [0x00921F04]
    W32(c.ecx + 0x938u, c.edi);  // 0065541B mov [ecx+0x938], edi
    c.edx = R32(0x921F04u);  // 00655421 mov edx, [0x00921F04]
    W32(c.edx + 0x85Cu, c.edi);  // 00655427 mov [edx+0x85C], edi
    c.eax = R32(0x921F04u);  // 0065542D mov eax, [0x00921F04]
    Push(c, 0x839704u);  // 00655432 push 0x839704
    Push(c, 0x83C34Cu);  // 00655437 push 0x83C34C
    W32(c.eax + 0x91Cu, c.edi);  // 0065543C mov [eax+0x91C], edi
    CallAt(c, R32(0x9222E4u), 0x00655448);  // 00655442 call [0x009222E4]
    c.eax = R32(0x921F04u);  // 00655448 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065544D add esp, 0x08
    if (c.eax != c.edi) {  // 00655452 jz 0x00655459
        c.eax = c.eax + 0x4u;  // 00655454 add eax, 0x04
        goto loc_0065545B;  // 00655457 jmp 0x0065545B
    }
    c.eax = 0u;  // 00655459 xor eax, eax
loc_0065545B:
    LoadSS(c, 0, R32(0x83EB20u));  // 0065545B movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00655463 mov esi, [eax]
    Push(c, 0x14u);  // 00655465 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00655467 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00655473);  // 0065546D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00655473 add esp, 0x04
    if (c.eax != c.edi) {  // 00655478 jz 0x00655497
        c.ecx = R32(c.esp + 0x14u);  // 0065547A mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4BE4u);  // 0065547E mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00655484 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0065548B mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0065548E mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00655491 mov byte ptr [eax+0x10], 0x00
        goto loc_00655499;  // 00655495 jmp 0x00655499
    }
    c.eax = 0u;  // 00655497 xor eax, eax
loc_00655499:
    Push(c, c.edi);  // 00655499 push edi
    Push(c, c.eax);  // 0065549A push eax
    Push(c, c.esi);  // 0065549B push esi
    Push(c, c.edi);  // 0065549C push edi
    Push(c, c.edi);  // 0065549D push edi
    Push(c, c.edi);  // 0065549E push edi
    CallAt(c, R32(0x92216Cu), 0x006554A5);  // 0065549F call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006554A5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006554AA add esp, 0x18
    if (c.eax != c.edi) {  // 006554AF jz 0x006554B6
        c.eax = c.eax + 0x4u;  // 006554B1 add eax, 0x04
        goto loc_006554B8;  // 006554B4 jmp 0x006554B8
    }
    c.eax = 0u;  // 006554B6 xor eax, eax
loc_006554B8:
    c.eax = R32(c.eax);  // 006554B8 mov eax, [eax]
    Push(c, 0x1955BF52u);  // 006554BA push 0x1955BF52
    Push(c, c.eax);  // 006554BF push eax
    CallAt(c, R32(0x9221A4u), 0x006554C6);  // 006554C0 call [0x009221A4]
    Push(c, c.edi);  // 006554C6 push edi
    CallAt(c, 0x0011E540, 0x006554CC);  // 006554C7 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006554CC mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006554D1 add esp, 0x0C
    if (c.eax != c.edi) {  // 006554D6 jz 0x006554DD
        c.eax = c.eax + 0x4u;  // 006554D8 add eax, 0x04
        goto loc_006554DF;  // 006554DB jmp 0x006554DF
    }
    c.eax = 0u;  // 006554DD xor eax, eax
loc_006554DF:
    c.eax = R32(c.eax);  // 006554DF mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 006554E1 push 0xD52CC6B7
    Push(c, c.eax);  // 006554E6 push eax
    CallAt(c, R32(0x9221A4u), 0x006554ED);  // 006554E7 call [0x009221A4]
    Push(c, c.edi);  // 006554ED push edi
    CallAt(c, 0x0011E540, 0x006554F3);  // 006554EE call 0x0011E540
    c.eax = R32(0x921F04u);  // 006554F3 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006554F8 add esp, 0x0C
    if (c.eax != c.edi) {  // 006554FD jz 0x00655504
        c.eax = c.eax + 0x4u;  // 006554FF add eax, 0x04
        goto loc_00655506;  // 00655502 jmp 0x00655506
    }
    c.eax = 0u;  // 00655504 xor eax, eax
loc_00655506:
    c.eax = R32(c.eax);  // 00655506 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00655508 push 0xD52CC6B7
    Push(c, c.eax);  // 0065550D push eax
    CallAt(c, R32(0x9221A4u), 0x00655514);  // 0065550E call [0x009221A4]
    Push(c, c.edi);  // 00655514 push edi
    CallAt(c, 0x0011E540, 0x0065551A);  // 00655515 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0065551A mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0065551F add esp, 0x0C
    if (c.eax != c.edi) {  // 00655524 jz 0x0065552B
        c.eax = c.eax + 0x4u;  // 00655526 add eax, 0x04
        goto loc_0065552D;  // 00655529 jmp 0x0065552D
    }
    c.eax = 0u;  // 0065552B xor eax, eax
loc_0065552D:
    c.eax = R32(c.eax);  // 0065552D mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0065552F push 0xD52CC6B7
    Push(c, c.eax);  // 00655534 push eax
    CallAt(c, R32(0x9221A4u), 0x0065553B);  // 00655535 call [0x009221A4]
    Push(c, c.edi);  // 0065553B push edi
    CallAt(c, 0x0011E540, 0x00655541);  // 0065553C call 0x0011E540
    c.eax = R32(0x921F04u);  // 00655541 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00655546 add esp, 0x0C
    if (c.eax != c.edi) {  // 0065554B jz 0x00655552
        c.eax = c.eax + 0x4u;  // 0065554D add eax, 0x04
        goto loc_00655554;  // 00655550 jmp 0x00655554
    }
    c.eax = 0u;  // 00655552 xor eax, eax
loc_00655554:
    c.eax = R32(c.eax);  // 00655554 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00655556 push 0xD52CC6B7
    Push(c, c.eax);  // 0065555B push eax
    CallAt(c, R32(0x9221A4u), 0x00655562);  // 0065555C call [0x009221A4]
    Push(c, c.edi);  // 00655562 push edi
    CallAt(c, 0x0011E540, 0x00655568);  // 00655563 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00655568 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0065556D add esp, 0x0C
    if (c.eax != c.edi) {  // 00655572 jz 0x00655579
        c.eax = c.eax + 0x4u;  // 00655574 add eax, 0x04
        goto loc_0065557B;  // 00655577 jmp 0x0065557B
    }
    c.eax = 0u;  // 00655579 xor eax, eax
loc_0065557B:
    c.eax = R32(c.eax);  // 0065557B mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0065557D push 0x5DC0477D
    Push(c, c.eax);  // 00655582 push eax
    CallAt(c, R32(0x9221A4u), 0x00655589);  // 00655583 call [0x009221A4]
    Push(c, c.edi);  // 00655589 push edi
    CallAt(c, 0x0011E540, 0x0065558F);  // 0065558A call 0x0011E540
    c.eax = R32(0x921F04u);  // 0065558F mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00655594 add esp, 0x0C
    if (c.eax != c.edi) {  // 00655599 jz 0x006555A0
        c.eax = c.eax + 0x4u;  // 0065559B add eax, 0x04
        goto loc_006555A2;  // 0065559E jmp 0x006555A2
    }
    c.eax = 0u;  // 006555A0 xor eax, eax
loc_006555A2:
    c.eax = R32(c.eax);  // 006555A2 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 006555A4 push 0xD52CC6B7
    Push(c, c.eax);  // 006555A9 push eax
    CallAt(c, R32(0x9221A4u), 0x006555B0);  // 006555AA call [0x009221A4]
    Push(c, c.edi);  // 006555B0 push edi
    CallAt(c, 0x0011E540, 0x006555B6);  // 006555B1 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006555B6 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006555BB add esp, 0x0C
    if (c.eax != c.edi) {  // 006555C0 jz 0x006555C7
        c.eax = c.eax + 0x4u;  // 006555C2 add eax, 0x04
        goto loc_006555C9;  // 006555C5 jmp 0x006555C9
    }
    c.eax = 0u;  // 006555C7 xor eax, eax
loc_006555C9:
    c.eax = R32(c.eax);  // 006555C9 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 006555CB push 0x5DC0477D
    Push(c, c.eax);  // 006555D0 push eax
    CallAt(c, R32(0x9221A4u), 0x006555D7);  // 006555D1 call [0x009221A4]
    Push(c, c.edi);  // 006555D7 push edi
    CallAt(c, 0x0011E540, 0x006555DD);  // 006555D8 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006555DD mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006555E2 add esp, 0x0C
    if (c.eax != c.edi) {  // 006555E7 jz 0x006555EE
        c.eax = c.eax + 0x4u;  // 006555E9 add eax, 0x04
        goto loc_006555F0;  // 006555EC jmp 0x006555F0
    }
    c.eax = 0u;  // 006555EE xor eax, eax
loc_006555F0:
    c.eax = R32(c.eax);  // 006555F0 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 006555F2 push 0xD52CC6B7
    Push(c, c.eax);  // 006555F7 push eax
    CallAt(c, R32(0x9221A4u), 0x006555FE);  // 006555F8 call [0x009221A4]
    Push(c, c.edi);  // 006555FE push edi
    CallAt(c, 0x0011E540, 0x00655604);  // 006555FF call 0x0011E540
    c.eax = R32(0x921F04u);  // 00655604 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00655609 add esp, 0x0C
    if (c.eax != c.edi) {  // 0065560E jz 0x00655615
        c.eax = c.eax + 0x4u;  // 00655610 add eax, 0x04
        goto loc_00655617;  // 00655613 jmp 0x00655617
    }
    c.eax = 0u;  // 00655615 xor eax, eax
loc_00655617:
    c.eax = R32(c.eax);  // 00655617 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 00655619 push 0x5DC0477D
    Push(c, c.eax);  // 0065561E push eax
    CallAt(c, R32(0x9221A4u), 0x00655625);  // 0065561F call [0x009221A4]
    Push(c, c.edi);  // 00655625 push edi
    CallAt(c, 0x0011E540, 0x0065562B);  // 00655626 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0065562B mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00655630 add esp, 0x0C
    if (c.eax != c.edi) {  // 00655635 jz 0x0065563C
        c.eax = c.eax + 0x4u;  // 00655637 add eax, 0x04
        goto loc_0065563E;  // 0065563A jmp 0x0065563E
    }
    c.eax = 0u;  // 0065563C xor eax, eax
loc_0065563E:
    c.eax = R32(c.eax);  // 0065563E mov eax, [eax]
    Push(c, 0xFC720CDEu);  // 00655640 push 0xFC720CDE
    Push(c, c.eax);  // 00655645 push eax
    CallAt(c, R32(0x9221A4u), 0x0065564C);  // 00655646 call [0x009221A4]
    Push(c, c.edi);  // 0065564C push edi
    CallAt(c, 0x0011E540, 0x00655652);  // 0065564D call 0x0011E540
    c.eax = R32(0x921F04u);  // 00655652 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00655657 add esp, 0x0C
    if (c.eax != c.edi) {  // 0065565C jz 0x00655663
        c.eax = c.eax + 0x4u;  // 0065565E add eax, 0x04
        goto loc_00655665;  // 00655661 jmp 0x00655665
    }
    c.eax = 0u;  // 00655663 xor eax, eax
loc_00655665:
    c.eax = R32(c.eax);  // 00655665 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00655667 push 0xD52CC6B7
    Push(c, c.eax);  // 0065566C push eax
    CallAt(c, R32(0x9221A4u), 0x00655673);  // 0065566D call [0x009221A4]
    Push(c, c.edi);  // 00655673 push edi
    CallAt(c, 0x0011E540, 0x00655679);  // 00655674 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00655679 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0065567E add esp, 0x0C
    if (c.eax != c.edi) {  // 00655683 jz 0x0065568A
        c.eax = c.eax + 0x4u;  // 00655685 add eax, 0x04
        goto loc_0065568C;  // 00655688 jmp 0x0065568C
    }
    c.eax = 0u;  // 0065568A xor eax, eax
loc_0065568C:
    c.eax = R32(c.eax);  // 0065568C mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0065568E push 0x5DC0477D
    Push(c, c.eax);  // 00655693 push eax
    CallAt(c, R32(0x9221A4u), 0x0065569A);  // 00655694 call [0x009221A4]
    Push(c, c.edi);  // 0065569A push edi
    CallAt(c, 0x0011E540, 0x006556A0);  // 0065569B call 0x0011E540
    c.eax = R32(0x921F04u);  // 006556A0 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006556A5 add esp, 0x0C
    if (c.eax != c.edi) {  // 006556AA jz 0x006556B1
        c.eax = c.eax + 0x4u;  // 006556AC add eax, 0x04
        goto loc_006556B3;  // 006556AF jmp 0x006556B3
    }
    c.eax = 0u;  // 006556B1 xor eax, eax
loc_006556B3:
    c.eax = R32(c.eax);  // 006556B3 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 006556B5 push 0xD52CC6B7
    Push(c, c.eax);  // 006556BA push eax
    CallAt(c, R32(0x9221A4u), 0x006556C1);  // 006556BB call [0x009221A4]
    Push(c, c.edi);  // 006556C1 push edi
    CallAt(c, 0x0011E540, 0x006556C7);  // 006556C2 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006556C7 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006556CC add esp, 0x0C
    if (c.eax != c.edi) {  // 006556D1 jz 0x006556D8
        c.eax = c.eax + 0x4u;  // 006556D3 add eax, 0x04
        goto loc_006556DA;  // 006556D6 jmp 0x006556DA
    }
    c.eax = 0u;  // 006556D8 xor eax, eax
loc_006556DA:
    c.eax = R32(c.eax);  // 006556DA mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 006556DC push 0x5DC0477D
    Push(c, c.eax);  // 006556E1 push eax
    CallAt(c, R32(0x9221A4u), 0x006556E8);  // 006556E2 call [0x009221A4]
    Push(c, c.edi);  // 006556E8 push edi
    CallAt(c, 0x0011E540, 0x006556EE);  // 006556E9 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006556EE mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006556F3 add esp, 0x0C
    if (c.eax != c.edi) {  // 006556F8 jz 0x006556FF
        c.eax = c.eax + 0x4u;  // 006556FA add eax, 0x04
        goto loc_00655701;  // 006556FD jmp 0x00655701
    }
    c.eax = 0u;  // 006556FF xor eax, eax
loc_00655701:
    c.eax = R32(c.eax);  // 00655701 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00655703 push 0xD52CC6B7
    Push(c, c.eax);  // 00655708 push eax
    CallAt(c, R32(0x9221A4u), 0x0065570F);  // 00655709 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0065570F add esp, 0x08
    Push(c, 0x812DF0u);  // 00655712 push 0x812DF0
    c.ecx = c.esp + 0x14u;  // 00655717 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655720);  // 0065571B call 0x0011EB50
    Push(c, c.edi);  // 00655720 push edi
    Push(c, c.edi);  // 00655721 push edi
    Push(c, c.edi);  // 00655722 push edi
    c.edx = c.esp + 0x1Cu;  // 00655723 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00655727 push 0xD786B4C
    Push(c, c.edx);  // 0065572C push edx
    W32(c.esp + 0x80u, 0x1u);  // 0065572D mov dword ptr [esp+0x80], 0x01
    CallAt(c, R32(0x9221C4u), 0x0065573E);  // 00655738 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0065573E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00655741 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00655745 mov esi, eax
    W32(c.esp + 0x6Cu, c.ebx);  // 00655747 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x00655750);  // 0065574B call 0x0011D640
    c.eax = R32(0x921F04u);  // 00655750 mov eax, [0x00921F04]
    if (c.eax != c.edi) {  // 00655757 jz 0x0065575E
        c.eax = c.eax + 0x4u;  // 00655759 add eax, 0x04
        goto loc_00655760;  // 0065575C jmp 0x00655760
    }
    c.eax = 0u;  // 0065575E xor eax, eax
loc_00655760:
    c.eax = R32(c.eax);  // 00655760 mov eax, [eax]
    Push(c, 0x930FA551u);  // 00655762 push 0x930FA551
    Push(c, c.eax);  // 00655767 push eax
    CallAt(c, R32(0x9221A4u), 0x0065576E);  // 00655768 call [0x009221A4]
    Push(c, 0x0u);  // 0065576E push 0x00
    CallAt(c, 0x0011E540, 0x00655775);  // 00655770 call 0x0011E540
    Push(c, 0x0u);  // 00655775 push 0x00
    CallAt(c, 0x0011E540, 0x0065577C);  // 00655777 call 0x0011E540
    c.eax = c.esp + 0x50u;  // 0065577C lea eax, [esp+0x50]
    Push(c, c.esi);  // 00655780 push esi
    Push(c, c.eax);  // 00655781 push eax
    CallAt(c, R32(0x922B20u), 0x00655788);  // 00655782 call [0x00922B20]
    c.ecx = R32(0x921F04u);  // 00655788 mov ecx, [0x00921F04]
    c.edi = R32(c.eax);  // 0065578E mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00655790 mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 00655793 mov ebp, [eax+0x08]
    c.esi = R32(c.ecx + 0x7F8u);  // 00655796 mov esi, [ecx+0x7F8]
    Push(c, 0x18u);  // 0065579C push 0x18
    CallAt(c, R32(0x922928u), 0x006557A4);  // 0065579E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006557A4 add esp, 0x1C
    if (c.eax != 0) {  // 006557A9 jz 0x006557CA
        c.edx = c.eax + 0xCu;  // 006557AB lea edx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 006557AE mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 006557B4 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 006557BB mov [eax+0x08], esi
        W32(c.edx, c.edi);  // 006557BE mov [edx], edi
        W32(c.edx + 0x4u, c.ebx);  // 006557C0 mov [edx+0x04], ebx
        W32(c.edx + 0x8u, c.ebp);  // 006557C3 mov [edx+0x08], ebp
        c.ebp = 0u;  // 006557C6 xor ebp, ebp
        goto loc_006557CE;  // 006557C8 jmp 0x006557CE
    }
    c.ebp = 0u;  // 006557CA xor ebp, ebp
    c.eax = 0u;  // 006557CC xor eax, eax
loc_006557CE:
    Push(c, c.ebp);  // 006557CE push ebp
    Push(c, c.eax);  // 006557CF push eax
    Push(c, c.esi);  // 006557D0 push esi
    Push(c, c.ebp);  // 006557D1 push ebp
    Push(c, c.ebp);  // 006557D2 push ebp
    Push(c, c.ebp);  // 006557D3 push ebp
    CallAt(c, R32(0x92216Cu), 0x006557DA);  // 006557D4 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006557DA mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006557DF add esp, 0x18
    if (c.eax != c.ebp) {  // 006557E4 jz 0x006557EB
        c.ecx = c.eax + 0x4u;  // 006557E6 lea ecx, [eax+0x04]
        goto loc_006557ED;  // 006557E9 jmp 0x006557ED
    }
    c.ecx = 0u;  // 006557EB xor ecx, ecx
loc_006557ED:
    c.eax = 0x15A0EF0u;  // 006557ED mov eax, 0x15A0EF0
    Push(c, c.eax);  // 006557F2 push eax
    Push(c, c.ecx);  // 006557F3 push ecx
    c.ecx = R32(c.ecx);  // 006557F4 mov ecx, [ecx]
    c.eax = c.esp;  // 006557F6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006557F8 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006557FC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00655803);  // 006557FE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00655803 add esp, 0x08
    Push(c, 0x80E648u);  // 00655806 push 0x80E648
    c.ecx = c.esp + 0x14u;  // 0065580B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655814);  // 0065580F call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00655814 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00655818 push edx
    W32(c.esp + 0x70u, 0x2u);  // 00655819 mov dword ptr [esp+0x70], 0x02
    CallAt(c, R32(0x922494u), 0x00655827);  // 00655821 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 00655827 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0065582A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0065582E mov esi, eax
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00655830 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0065583D);  // 00655838 call 0x0011D640
    Push(c, c.esi);  // 0065583D push esi
    CallAt(c, 0x0011E780, 0x00655843);  // 0065583E call 0x0011E780
    c.eax = R32(0x921F04u);  // 00655843 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00655848 add esp, 0x04
    if (c.eax != c.ebp) {  // 0065584D jz 0x00655854
        c.eax = c.eax + 0x4u;  // 0065584F add eax, 0x04
        goto loc_00655856;  // 00655852 jmp 0x00655856
    }
    c.eax = 0u;  // 00655854 xor eax, eax
loc_00655856:
    c.esi = R32(c.eax);  // 00655856 mov esi, [eax]
    Push(c, 0xCu);  // 00655858 push 0x0C
    CallAt(c, R32(0x922928u), 0x00655860);  // 0065585A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00655860 add esp, 0x04
    if (c.eax != c.ebp) {  // 00655865 jz 0x00655879
        W32(c.eax, 0x7F5BA0u);  // 00655867 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x632D60u);  // 0065586D mov dword ptr [eax+0x04], 0x632D60
        W32(c.eax + 0x8u, c.esi);  // 00655874 mov [eax+0x08], esi
        goto loc_0065587B;  // 00655877 jmp 0x0065587B
    }
    c.eax = 0u;  // 00655879 xor eax, eax
loc_0065587B:
    Push(c, c.ebp);  // 0065587B push ebp
    Push(c, c.eax);  // 0065587C push eax
    Push(c, c.esi);  // 0065587D push esi
    Push(c, c.ebp);  // 0065587E push ebp
    Push(c, c.ebp);  // 0065587F push ebp
    Push(c, c.ebp);  // 00655880 push ebp
    CallAt(c, R32(0x92216Cu), 0x00655887);  // 00655881 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00655887 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065588C add esp, 0x18
    if (c.eax != c.ebp) {  // 00655891 jz 0x00655898
        c.eax = c.eax + 0x4u;  // 00655893 add eax, 0x04
        goto loc_0065589A;  // 00655896 jmp 0x0065589A
    }
    c.eax = 0u;  // 00655898 xor eax, eax
loc_0065589A:
    c.esi = R32(c.eax);  // 0065589A mov esi, [eax]
    Push(c, 0xCu);  // 0065589C push 0x0C
    CallAt(c, R32(0x922928u), 0x006558A4);  // 0065589E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006558A4 add esp, 0x04
    if (c.eax != c.ebp) {  // 006558A9 jz 0x006558BD
        W32(c.eax, 0x7F5BA0u);  // 006558AB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x621B80u);  // 006558B1 mov dword ptr [eax+0x04], 0x621B80
        W32(c.eax + 0x8u, c.esi);  // 006558B8 mov [eax+0x08], esi
        goto loc_006558BF;  // 006558BB jmp 0x006558BF
    }
    c.eax = 0u;  // 006558BD xor eax, eax
loc_006558BF:
    Push(c, c.ebp);  // 006558BF push ebp
    Push(c, c.eax);  // 006558C0 push eax
    Push(c, c.esi);  // 006558C1 push esi
    Push(c, c.ebp);  // 006558C2 push ebp
    Push(c, c.ebp);  // 006558C3 push ebp
    Push(c, c.ebp);  // 006558C4 push ebp
    CallAt(c, R32(0x92216Cu), 0x006558CB);  // 006558C5 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006558CB mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006558D0 add esp, 0x18
    if (c.eax != c.ebp) {  // 006558D5 jz 0x006558DC
        c.eax = c.eax + 0x4u;  // 006558D7 add eax, 0x04
        goto loc_006558DE;  // 006558DA jmp 0x006558DE
    }
    c.eax = 0u;  // 006558DC xor eax, eax
loc_006558DE:
    c.esi = R32(c.eax);  // 006558DE mov esi, [eax]
    Push(c, 0xCu);  // 006558E0 push 0x0C
    CallAt(c, R32(0x922928u), 0x006558E8);  // 006558E2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006558E8 add esp, 0x04
    if (c.eax != c.ebp) {  // 006558ED jz 0x00655901
        W32(c.eax, 0x7F5BA0u);  // 006558EF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x633130u);  // 006558F5 mov dword ptr [eax+0x04], 0x633130
        W32(c.eax + 0x8u, c.esi);  // 006558FC mov [eax+0x08], esi
        goto loc_00655903;  // 006558FF jmp 0x00655903
    }
    c.eax = 0u;  // 00655901 xor eax, eax
loc_00655903:
    Push(c, c.ebp);  // 00655903 push ebp
    Push(c, c.eax);  // 00655904 push eax
    Push(c, c.esi);  // 00655905 push esi
    Push(c, c.ebp);  // 00655906 push ebp
    Push(c, c.ebp);  // 00655907 push ebp
    Push(c, c.ebp);  // 00655908 push ebp
    CallAt(c, R32(0x92216Cu), 0x0065590F);  // 00655909 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065590F mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00655914 add esp, 0x18
    if (c.eax != c.ebp) {  // 00655919 jz 0x00655920
        c.eax = c.eax + 0x4u;  // 0065591B add eax, 0x04
        goto loc_00655922;  // 0065591E jmp 0x00655922
    }
    c.eax = 0u;  // 00655920 xor eax, eax
loc_00655922:
    c.esi = R32(c.eax);  // 00655922 mov esi, [eax]
    Push(c, 0xCu);  // 00655924 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065592C);  // 00655926 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065592C add esp, 0x04
    if (c.eax != c.ebp) {  // 00655931 jz 0x00655945
        W32(c.eax, 0x7F5BA0u);  // 00655933 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x621920u);  // 00655939 mov dword ptr [eax+0x04], 0x621920
        W32(c.eax + 0x8u, c.esi);  // 00655940 mov [eax+0x08], esi
        goto loc_00655947;  // 00655943 jmp 0x00655947
    }
    c.eax = 0u;  // 00655945 xor eax, eax
loc_00655947:
    Push(c, c.ebp);  // 00655947 push ebp
    Push(c, c.eax);  // 00655948 push eax
    Push(c, c.esi);  // 00655949 push esi
    Push(c, c.ebp);  // 0065594A push ebp
    Push(c, c.ebp);  // 0065594B push ebp
    Push(c, c.ebp);  // 0065594C push ebp
    CallAt(c, R32(0x92216Cu), 0x00655953);  // 0065594D call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00655953 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00655958 add esp, 0x18
    if (c.eax != c.ebp) {  // 0065595D jz 0x00655964
        c.eax = c.eax + 0x4u;  // 0065595F add eax, 0x04
        goto loc_00655966;  // 00655962 jmp 0x00655966
    }
    c.eax = 0u;  // 00655964 xor eax, eax
loc_00655966:
    c.esi = R32(c.eax);  // 00655966 mov esi, [eax]
    Push(c, 0xCu);  // 00655968 push 0x0C
    CallAt(c, R32(0x922928u), 0x00655970);  // 0065596A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00655970 add esp, 0x04
    if (c.eax != c.ebp) {  // 00655975 jz 0x00655989
        W32(c.eax, 0x7F5BA0u);  // 00655977 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x604590u);  // 0065597D mov dword ptr [eax+0x04], 0x604590
        W32(c.eax + 0x8u, c.esi);  // 00655984 mov [eax+0x08], esi
        goto loc_0065598B;  // 00655987 jmp 0x0065598B
    }
    c.eax = 0u;  // 00655989 xor eax, eax
loc_0065598B:
    Push(c, c.ebp);  // 0065598B push ebp
    Push(c, c.eax);  // 0065598C push eax
    Push(c, c.esi);  // 0065598D push esi
    Push(c, c.ebp);  // 0065598E push ebp
    Push(c, c.ebp);  // 0065598F push ebp
    Push(c, c.ebp);  // 00655990 push ebp
    CallAt(c, R32(0x92216Cu), 0x00655997);  // 00655991 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00655997 add esp, 0x18
    W32(c.esp + 0x28u, c.ebp);  // 0065599A mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0065599E mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 006559A2 mov [esp+0x30], ebp
    W32(c.esp + 0x6Cu, 0x3u);  // 006559A6 mov dword ptr [esp+0x6C], 0x03
    W32(c.esp + 0x1Cu, c.ebp);  // 006559AE mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006559B2 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 006559B6 mov [esp+0x24], ebp
    SetLow8(c.ebx, 0x4u);  // 006559BA mov bl, 0x04
    Push(c, 0x811550u);  // 006559BC push 0x811550
    c.ecx = c.esp + 0x14u;  // 006559C1 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 006559C5 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011EB50, 0x006559CE);  // 006559C9 call 0x0011EB50
    Push(c, c.ebp);  // 006559CE push ebp
    c.ecx = c.esp + 0x2Cu;  // 006559CF lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006559D3 push ecx
    c.eax = 0xD786B4Cu;  // 006559D4 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006559D9 push eax
    c.edx = c.esp + 0x1Cu;  // 006559DA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006559DE push edx
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 006559DF mov byte ptr [esp+0x7C], 0x05
    CallAt(c, 0x0011F5D0, 0x006559E9);  // 006559E4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006559E9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006559EC lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 006559F0 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x006559F9);  // 006559F4 call 0x0011D640
    Push(c, 0x81153Cu);  // 006559F9 push 0x81153C
    c.ecx = c.esp + 0x14u;  // 006559FE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655A07);  // 00655A02 call 0x0011EB50
    Push(c, c.ebp);  // 00655A07 push ebp
    c.ecx = c.esp + 0x20u;  // 00655A08 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00655A0C push ecx
    c.eax = 0xD786B4Cu;  // 00655A0D mov eax, 0xD786B4C
    Push(c, c.eax);  // 00655A12 push eax
    c.edx = c.esp + 0x1Cu;  // 00655A13 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00655A17 push edx
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 00655A18 mov byte ptr [esp+0x7C], 0x06
    CallAt(c, 0x0011F5D0, 0x00655A22);  // 00655A1D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00655A22 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00655A25 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00655A29 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00655A32);  // 00655A2D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00655A32 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00655A39 jz 0x00655A40
        c.ecx = c.eax + 0x4u;  // 00655A3B lea ecx, [eax+0x04]
        goto loc_00655A42;  // 00655A3E jmp 0x00655A42
    }
    c.ecx = 0u;  // 00655A40 xor ecx, ecx
loc_00655A42:
    c.eax = c.esp + 0x14u;  // 00655A42 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00655A46 push eax
    c.edx = c.esp + 0x14u;  // 00655A47 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00655A4B push edx
    c.eax = c.esp + 0x30u;  // 00655A4C lea eax, [esp+0x30]
    Push(c, c.eax);  // 00655A50 push eax
    Push(c, c.ecx);  // 00655A51 push ecx
    c.ecx = R32(c.ecx);  // 00655A52 mov ecx, [ecx]
    c.eax = c.esp;  // 00655A54 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00655A56 mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 00655A5A push 0x170A90
    Push(c, c.ebp);  // 00655A5F push ebp
    Push(c, c.ebp);  // 00655A60 push ebp
    Push(c, c.ebp);  // 00655A61 push ebp
    Push(c, c.ebp);  // 00655A62 push ebp
    W32(c.esp + 0x38u, 0xC90EB997u);  // 00655A63 mov dword ptr [esp+0x38], 0xC90EB997
    W32(c.esp + 0x34u, 0x13D37340u);  // 00655A6B mov dword ptr [esp+0x34], 0x13D37340
    W32(c.eax, c.ecx);  // 00655A73 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x00655A7A);  // 00655A75 call 0x0045DEF0
    c.eax = R32(0x921F04u);  // 00655A7A mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 00655A7F add esp, 0x24
    if (c.eax != c.ebp) {  // 00655A84 jz 0x00655A8B
        c.ecx = c.eax + 0x4u;  // 00655A86 lea ecx, [eax+0x04]
        goto loc_00655A8D;  // 00655A89 jmp 0x00655A8D
    }
    c.ecx = 0u;  // 00655A8B xor ecx, ecx
loc_00655A8D:
    c.edx = c.esp + 0x14u;  // 00655A8D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00655A91 push edx
    c.eax = c.esp + 0x14u;  // 00655A92 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00655A96 push eax
    c.edx = c.esp + 0x24u;  // 00655A97 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00655A9B push edx
    Push(c, c.ecx);  // 00655A9C push ecx
    c.ecx = R32(c.ecx);  // 00655A9D mov ecx, [ecx]
    c.eax = c.esp;  // 00655A9F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00655AA1 mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 00655AA5 push 0x170A90
    Push(c, c.ebp);  // 00655AAA push ebp
    Push(c, c.ebp);  // 00655AAB push ebp
    Push(c, c.ebp);  // 00655AAC push ebp
    Push(c, c.ebp);  // 00655AAD push ebp
    W32(c.esp + 0x38u, 0x5ADF6764u);  // 00655AAE mov dword ptr [esp+0x38], 0x5ADF6764
    W32(c.esp + 0x34u, 0xEC0FCFFBu);  // 00655AB6 mov dword ptr [esp+0x34], 0xEC0FCFFB
    W32(c.eax, c.ecx);  // 00655ABE mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x00655AC5);  // 00655AC0 call 0x0045DEF0
    Push(c, c.ebp);  // 00655AC5 push ebp
    CallAt(c, 0x0011E540, 0x00655ACB);  // 00655AC6 call 0x0011E540
    c.esp = c.esp + 0x28u;  // 00655ACB add esp, 0x28
    Push(c, 0x811568u);  // 00655ACE push 0x811568
    c.ecx = c.esp + 0x14u;  // 00655AD3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655ADC);  // 00655AD7 call 0x0011EB50
    Push(c, c.ebp);  // 00655ADC push ebp
    Push(c, c.ebp);  // 00655ADD push ebp
    Push(c, c.ebp);  // 00655ADE push ebp
    c.edx = c.esp + 0x1Cu;  // 00655ADF lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00655AE3 push 0xD786B4C
    Push(c, c.edx);  // 00655AE8 push edx
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 00655AE9 mov byte ptr [esp+0x80], 0x07
    CallAt(c, R32(0x9221C4u), 0x00655AF7);  // 00655AF1 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00655AF7 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00655AFD mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00655B03 push ecx
    Push(c, c.eax);  // 00655B04 push eax
    CallAt(c, R32(0x92252Cu), 0x00655B0B);  // 00655B05 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00655B0B add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00655B0E lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00655B12 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00655B1B);  // 00655B16 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00655B1B mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00655B22 jz 0x00655B29
        c.ecx = c.eax + 0x4u;  // 00655B24 lea ecx, [eax+0x04]
        goto loc_00655B2B;  // 00655B27 jmp 0x00655B2B
    }
    c.ecx = 0u;  // 00655B29 xor ecx, ecx
loc_00655B2B:
    c.edx = R32(c.ecx);  // 00655B2B mov edx, [ecx]
    Push(c, c.ecx);  // 00655B2D push ecx
    c.eax = c.esp;  // 00655B2E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00655B30 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00655B34 mov [eax], edx
    CallAt(c, 0x00612FA0, 0x00655B3B);  // 00655B36 call 0x00612FA0
    c.eax = R32(0x921F04u);  // 00655B3B mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00655B40 add esp, 0x04
    if (c.eax != c.ebp) {  // 00655B45 jz 0x00655B4C
        c.eax = c.eax + 0x4u;  // 00655B47 add eax, 0x04
        goto loc_00655B4E;  // 00655B4A jmp 0x00655B4E
    }
    c.eax = 0u;  // 00655B4C xor eax, eax
loc_00655B4E:
    c.esi = R32(c.eax);  // 00655B4E mov esi, [eax]
    Push(c, 0xCu);  // 00655B50 push 0x0C
    CallAt(c, R32(0x922928u), 0x00655B58);  // 00655B52 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00655B58 add esp, 0x04
    if (c.eax != c.ebp) {  // 00655B5D jz 0x00655B71
        W32(c.eax, 0x7F5BA0u);  // 00655B5F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x605D20u);  // 00655B65 mov dword ptr [eax+0x04], 0x605D20
        W32(c.eax + 0x8u, c.esi);  // 00655B6C mov [eax+0x08], esi
        goto loc_00655B73;  // 00655B6F jmp 0x00655B73
    }
    c.eax = 0u;  // 00655B71 xor eax, eax
loc_00655B73:
    Push(c, c.ebp);  // 00655B73 push ebp
    Push(c, c.eax);  // 00655B74 push eax
    Push(c, c.esi);  // 00655B75 push esi
    Push(c, c.ebp);  // 00655B76 push ebp
    Push(c, c.ebp);  // 00655B77 push ebp
    Push(c, c.ebp);  // 00655B78 push ebp
    CallAt(c, R32(0x92216Cu), 0x00655B7F);  // 00655B79 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00655B7F add esp, 0x18
    Push(c, 0x80E2A0u);  // 00655B82 push 0x80E2A0
    c.ecx = c.esp + 0x14u;  // 00655B87 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655B90);  // 00655B8B call 0x0011EB50
    Push(c, c.ebp);  // 00655B90 push ebp
    Push(c, c.ebp);  // 00655B91 push ebp
    Push(c, c.ebp);  // 00655B92 push ebp
    c.eax = c.esp + 0x1Cu;  // 00655B93 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00655B97 push 0xD786B4C
    Push(c, c.eax);  // 00655B9C push eax
    W8(c.esp + 0x80u, uint8_t(0x8u));  // 00655B9D mov byte ptr [esp+0x80], 0x08
    CallAt(c, R32(0x9221C4u), 0x00655BAB);  // 00655BA5 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00655BAB mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00655BB1 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00655BB7 push ecx
    Push(c, c.eax);  // 00655BB8 push eax
    CallAt(c, R32(0x92252Cu), 0x00655BBF);  // 00655BB9 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00655BBF add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00655BC2 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00655BC6 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00655BCF);  // 00655BCA call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00655BCF push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00655BD9);  // 00655BD4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00655BD9 add esp, 0x04
    Push(c, 0x80E27Cu);  // 00655BDC push 0x80E27C
    c.ecx = c.esp + 0x14u;  // 00655BE1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655BEA);  // 00655BE5 call 0x0011EB50
    Push(c, c.ebp);  // 00655BEA push ebp
    Push(c, c.ebp);  // 00655BEB push ebp
    Push(c, c.ebp);  // 00655BEC push ebp
    c.edx = c.esp + 0x1Cu;  // 00655BED lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00655BF1 push 0xD786B4C
    Push(c, c.edx);  // 00655BF6 push edx
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 00655BF7 mov byte ptr [esp+0x80], 0x09
    CallAt(c, R32(0x9221C4u), 0x00655C05);  // 00655BFF call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00655C05 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00655C0B mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00655C11 push ecx
    Push(c, c.eax);  // 00655C12 push eax
    CallAt(c, R32(0x92252Cu), 0x00655C19);  // 00655C13 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00655C19 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00655C1C lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00655C20 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00655C29);  // 00655C24 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00655C29 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00655C33);  // 00655C2E call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00655C33 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00655C38 add esp, 0x04
    if (c.eax != c.ebp) {  // 00655C3D jz 0x00655C44
        c.esi = c.eax + 0x4u;  // 00655C3F lea esi, [eax+0x04]
        goto loc_00655C46;  // 00655C42 jmp 0x00655C46
    }
    c.esi = 0u;  // 00655C44 xor esi, esi
loc_00655C46:
    c.edx = c.esp + 0x18u;  // 00655C46 lea edx, [esp+0x18]
    Push(c, 0x80E258u);  // 00655C4A push 0x80E258
    Push(c, c.edx);  // 00655C4F push edx
    CallAt(c, 0x0011D890, 0x00655C55);  // 00655C50 call 0x0011D890
    c.eax = R32(c.eax);  // 00655C55 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00655C57 mov ecx, [esi]
    Push(c, c.eax);  // 00655C59 push eax
    Push(c, c.ecx);  // 00655C5A push ecx
    CallAt(c, R32(0x9221A4u), 0x00655C61);  // 00655C5B call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00655C61 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00655C6B);  // 00655C66 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00655C6B mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00655C70 add esp, 0x14
    if (c.eax != c.ebp) {  // 00655C75 jz 0x00655C7C
        c.esi = c.eax + 0x4u;  // 00655C77 lea esi, [eax+0x04]
        goto loc_00655C7E;  // 00655C7A jmp 0x00655C7E
    }
    c.esi = 0u;  // 00655C7C xor esi, esi
loc_00655C7E:
    c.eax = c.esp + 0x18u;  // 00655C7E lea eax, [esp+0x18]
    Push(c, 0x80E234u);  // 00655C82 push 0x80E234
    Push(c, c.eax);  // 00655C87 push eax
    CallAt(c, 0x0011D890, 0x00655C8D);  // 00655C88 call 0x0011D890
    c.eax = R32(c.eax);  // 00655C8D mov eax, [eax]
    c.ecx = R32(c.esi);  // 00655C8F mov ecx, [esi]
    Push(c, c.eax);  // 00655C91 push eax
    Push(c, c.ecx);  // 00655C92 push ecx
    CallAt(c, R32(0x9221A4u), 0x00655C99);  // 00655C93 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00655C99 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00655CA3);  // 00655C9E call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00655CA3 add esp, 0x14
    Push(c, 0x80E214u);  // 00655CA6 push 0x80E214
    c.ecx = c.esp + 0x14u;  // 00655CAB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655CB4);  // 00655CAF call 0x0011EB50
    Push(c, c.ebp);  // 00655CB4 push ebp
    Push(c, c.ebp);  // 00655CB5 push ebp
    Push(c, c.ebp);  // 00655CB6 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00655CB7 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00655CBB push 0xD786B4C
    Push(c, c.ecx);  // 00655CC0 push ecx
    W8(c.esp + 0x80u, uint8_t(0xAu));  // 00655CC1 mov byte ptr [esp+0x80], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00655CCF);  // 00655CC9 call [0x009221C4]
    c.edx = R32(0x921F04u);  // 00655CCF mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 00655CD5 mov ecx, [edx+0x7F8]
    Push(c, c.ecx);  // 00655CDB push ecx
    Push(c, c.eax);  // 00655CDC push eax
    CallAt(c, R32(0x92252Cu), 0x00655CE3);  // 00655CDD call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00655CE3 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00655CE6 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00655CEA mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00655CF3);  // 00655CEE call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00655CF3 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00655CFD);  // 00655CF8 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00655CFD mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00655D02 add esp, 0x04
    if (c.eax != c.ebp) {  // 00655D07 jz 0x00655D0E
        c.esi = c.eax + 0x4u;  // 00655D09 lea esi, [eax+0x04]
        goto loc_00655D10;  // 00655D0C jmp 0x00655D10
    }
    c.esi = 0u;  // 00655D0E xor esi, esi
loc_00655D10:
    c.eax = c.esp + 0x18u;  // 00655D10 lea eax, [esp+0x18]
    Push(c, 0x80E1E0u);  // 00655D14 push 0x80E1E0
    Push(c, c.eax);  // 00655D19 push eax
    CallAt(c, 0x0011D890, 0x00655D1F);  // 00655D1A call 0x0011D890
    c.eax = R32(c.eax);  // 00655D1F mov eax, [eax]
    c.ecx = R32(c.esi);  // 00655D21 mov ecx, [esi]
    Push(c, c.eax);  // 00655D23 push eax
    Push(c, c.ecx);  // 00655D24 push ecx
    CallAt(c, R32(0x9221A4u), 0x00655D2B);  // 00655D25 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00655D2B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00655D35);  // 00655D30 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00655D35 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00655D3A add esp, 0x14
    if (c.eax != c.ebp) {  // 00655D3F jz 0x00655D46
        c.esi = c.eax + 0x4u;  // 00655D41 lea esi, [eax+0x04]
        goto loc_00655D48;  // 00655D44 jmp 0x00655D48
    }
    c.esi = 0u;  // 00655D46 xor esi, esi
loc_00655D48:
    c.ecx = c.esp + 0x18u;  // 00655D48 lea ecx, [esp+0x18]
    Push(c, 0x80E1BCu);  // 00655D4C push 0x80E1BC
    Push(c, c.ecx);  // 00655D51 push ecx
    CallAt(c, 0x0011D890, 0x00655D57);  // 00655D52 call 0x0011D890
    c.eax = R32(c.eax);  // 00655D57 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00655D59 mov ecx, [esi]
    Push(c, c.eax);  // 00655D5B push eax
    Push(c, c.ecx);  // 00655D5C push ecx
    CallAt(c, R32(0x9221A4u), 0x00655D63);  // 00655D5D call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00655D63 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00655D6D);  // 00655D68 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00655D6D add esp, 0x14
    Push(c, 0x80E19Cu);  // 00655D70 push 0x80E19C
    c.ecx = c.esp + 0x14u;  // 00655D75 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655D7E);  // 00655D79 call 0x0011EB50
    Push(c, c.ebp);  // 00655D7E push ebp
    Push(c, c.ebp);  // 00655D7F push ebp
    Push(c, c.ebp);  // 00655D80 push ebp
    c.edx = c.esp + 0x1Cu;  // 00655D81 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00655D85 push 0xD786B4C
    Push(c, c.edx);  // 00655D8A push edx
    W8(c.esp + 0x80u, uint8_t(0xBu));  // 00655D8B mov byte ptr [esp+0x80], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00655D99);  // 00655D93 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00655D99 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00655D9F mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00655DA5 push ecx
    Push(c, c.eax);  // 00655DA6 push eax
    CallAt(c, R32(0x92252Cu), 0x00655DAD);  // 00655DA7 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00655DAD add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00655DB0 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00655DB4 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00655DBD);  // 00655DB8 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00655DBD push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00655DC7);  // 00655DC2 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00655DC7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00655DCC add esp, 0x04
    if (c.eax != c.ebp) {  // 00655DD1 jz 0x00655DD8
        c.esi = c.eax + 0x4u;  // 00655DD3 lea esi, [eax+0x04]
        goto loc_00655DDA;  // 00655DD6 jmp 0x00655DDA
    }
    c.esi = 0u;  // 00655DD8 xor esi, esi
loc_00655DDA:
    c.edx = c.esp + 0x18u;  // 00655DDA lea edx, [esp+0x18]
    Push(c, 0x80E158u);  // 00655DDE push 0x80E158
    Push(c, c.edx);  // 00655DE3 push edx
    CallAt(c, 0x0011D890, 0x00655DE9);  // 00655DE4 call 0x0011D890
    c.eax = R32(c.eax);  // 00655DE9 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00655DEB mov ecx, [esi]
    Push(c, c.eax);  // 00655DED push eax
    Push(c, c.ecx);  // 00655DEE push ecx
    CallAt(c, R32(0x9221A4u), 0x00655DF5);  // 00655DEF call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00655DF5 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00655DFF);  // 00655DFA call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00655DFF mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00655E04 add esp, 0x14
    if (c.eax != c.ebp) {  // 00655E09 jz 0x00655E10
        c.esi = c.eax + 0x4u;  // 00655E0B lea esi, [eax+0x04]
        goto loc_00655E12;  // 00655E0E jmp 0x00655E12
    }
    c.esi = 0u;  // 00655E10 xor esi, esi
loc_00655E12:
    c.eax = c.esp + 0x18u;  // 00655E12 lea eax, [esp+0x18]
    Push(c, 0x80E12Cu);  // 00655E16 push 0x80E12C
    Push(c, c.eax);  // 00655E1B push eax
    CallAt(c, 0x0011D890, 0x00655E21);  // 00655E1C call 0x0011D890
    c.eax = R32(c.eax);  // 00655E21 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00655E23 mov ecx, [esi]
    Push(c, c.eax);  // 00655E25 push eax
    Push(c, c.ecx);  // 00655E26 push ecx
    CallAt(c, R32(0x9221A4u), 0x00655E2D);  // 00655E27 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00655E2D push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00655E37);  // 00655E32 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 00655E37 mov esi, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00655E3D add esp, 0x14
    if (c.esi != c.ebp) {  // 00655E42 jz 0x00655E49
        c.esi = c.esi + 0x4u;  // 00655E44 add esi, 0x04
        goto loc_00655E4B;  // 00655E47 jmp 0x00655E4B
    }
    c.esi = 0u;  // 00655E49 xor esi, esi
loc_00655E4B:
    c.ecx = c.esp + 0x18u;  // 00655E4B lea ecx, [esp+0x18]
    Push(c, 0x80E100u);  // 00655E4F push 0x80E100
    Push(c, c.ecx);  // 00655E54 push ecx
    CallAt(c, 0x0011D890, 0x00655E5A);  // 00655E55 call 0x0011D890
    c.eax = R32(c.eax);  // 00655E5A mov eax, [eax]
    c.ecx = R32(c.esi);  // 00655E5C mov ecx, [esi]
    Push(c, c.eax);  // 00655E5E push eax
    Push(c, c.ecx);  // 00655E5F push ecx
    CallAt(c, R32(0x9221A4u), 0x00655E66);  // 00655E60 call [0x009221A4]
    Push(c, c.ebp);  // 00655E66 push ebp
    CallAt(c, 0x0011E540, 0x00655E6C);  // 00655E67 call 0x0011E540
    c.edx = R32(0x921F04u);  // 00655E6C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00655E72 mov eax, [edx+0x880]
    Push(c, c.eax);  // 00655E78 push eax
    CallAt(c, R32(0x92250Cu), 0x00655E7F);  // 00655E79 call [0x0092250C]
    c.esp = c.esp + 0x18u;  // 00655E7F add esp, 0x18
    Push(c, 0x812DD4u);  // 00655E82 push 0x812DD4
    c.ecx = c.esp + 0x14u;  // 00655E87 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655E90);  // 00655E8B call 0x0011EB50
    Push(c, c.ebp);  // 00655E90 push ebp
    Push(c, c.ebp);  // 00655E91 push ebp
    Push(c, c.ebp);  // 00655E92 push ebp
    c.eax = c.esp + 0x1Cu;  // 00655E93 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00655E97 push 0xD786B4C
    Push(c, c.eax);  // 00655E9C push eax
    W8(c.esp + 0x80u, uint8_t(0xCu));  // 00655E9D mov byte ptr [esp+0x80], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00655EAB);  // 00655EA5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00655EAB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00655EAE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00655EB2 mov esi, eax
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00655EB4 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00655EBD);  // 00655EB8 call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 00655EBD lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 00655EC1 push esi
    Push(c, c.ecx);  // 00655EC2 push ecx
    CallAt(c, R32(0x922BA0u), 0x00655EC9);  // 00655EC3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00655EC9 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00655ECB mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00655ECF mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00655ED2 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00655ED6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 00655ED9 lea eax, [esp+0x60]
    Push(c, c.esi);  // 00655EDD push esi
    Push(c, c.eax);  // 00655EDE push eax
    W32(c.esp + 0x4Cu, c.edx);  // 00655EDF mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x00655EE9);  // 00655EE3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00655EE9 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00655EEB mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00655EEF mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00655EF2 mov ecx, [0x00921F04]
    W32(c.esp + 0x54u, c.edx);  // 00655EF8 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00655EFC mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00655EFF push 0x01
    W32(c.esp + 0x5Cu, c.eax);  // 00655F01 mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x880u);  // 00655F05 mov eax, [ecx+0x880]
    c.edx = c.esp + 0x48u;  // 00655F0B lea edx, [esp+0x48]
    Push(c, c.edx);  // 00655F0F push edx
    c.ecx = c.esp + 0x58u;  // 00655F10 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00655F14 push ecx
    Push(c, c.eax);  // 00655F15 push eax
    CallAt(c, R32(0x9226F8u), 0x00655F1C);  // 00655F16 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00655F1C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00655F22 mov eax, [edx+0x854]
    Push(c, c.eax);  // 00655F28 push eax
    CallAt(c, R32(0x92250Cu), 0x00655F2F);  // 00655F29 call [0x0092250C]
    c.esp = c.esp + 0x24u;  // 00655F2F add esp, 0x24
    Push(c, 0x812DB8u);  // 00655F32 push 0x812DB8
    c.ecx = c.esp + 0x14u;  // 00655F37 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655F40);  // 00655F3B call 0x0011EB50
    Push(c, c.ebp);  // 00655F40 push ebp
    Push(c, c.ebp);  // 00655F41 push ebp
    Push(c, c.ebp);  // 00655F42 push ebp
    c.eax = c.esp + 0x1Cu;  // 00655F43 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00655F47 push 0xD786B4C
    Push(c, c.eax);  // 00655F4C push eax
    W8(c.esp + 0x80u, uint8_t(0xDu));  // 00655F4D mov byte ptr [esp+0x80], 0x0D
    CallAt(c, R32(0x9221C4u), 0x00655F5B);  // 00655F55 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00655F5B add esp, 0x14
    c.esi = c.eax;  // 00655F5E mov esi, eax
    c.ecx = c.esp + 0x10u;  // 00655F60 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00655F64 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00655F6D);  // 00655F68 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 00655F6D lea ecx, [esp+0x58]
    Push(c, c.esi);  // 00655F71 push esi
    Push(c, c.ecx);  // 00655F72 push ecx
    CallAt(c, R32(0x922BA0u), 0x00655F79);  // 00655F73 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00655F79 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 00655F7B mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 00655F7F mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00655F82 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00655F86 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 00655F89 lea eax, [esp+0x54]
    Push(c, c.esi);  // 00655F8D push esi
    Push(c, c.eax);  // 00655F8E push eax
    W32(c.esp + 0x58u, c.edx);  // 00655F8F mov [esp+0x58], edx
    CallAt(c, R32(0x922B20u), 0x00655F99);  // 00655F93 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00655F99 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00655F9B mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00655F9F mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00655FA2 mov ecx, [0x00921F04]
    W32(c.esp + 0x48u, c.edx);  // 00655FA8 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00655FAC mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00655FAF push 0x01
    W32(c.esp + 0x50u, c.eax);  // 00655FB1 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x854u);  // 00655FB5 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x54u;  // 00655FBB lea edx, [esp+0x54]
    Push(c, c.edx);  // 00655FBF push edx
    c.ecx = c.esp + 0x4Cu;  // 00655FC0 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00655FC4 push ecx
    Push(c, c.eax);  // 00655FC5 push eax
    CallAt(c, R32(0x9226F8u), 0x00655FCC);  // 00655FC6 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00655FCC mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00655FD2 mov eax, [edx+0x960]
    Push(c, c.eax);  // 00655FD8 push eax
    CallAt(c, R32(0x92250Cu), 0x00655FDF);  // 00655FD9 call [0x0092250C]
    c.esp = c.esp + 0x24u;  // 00655FDF add esp, 0x24
    Push(c, 0x812D9Cu);  // 00655FE2 push 0x812D9C
    c.ecx = c.esp + 0x14u;  // 00655FE7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00655FF0);  // 00655FEB call 0x0011EB50
    Push(c, c.ebp);  // 00655FF0 push ebp
    Push(c, c.ebp);  // 00655FF1 push ebp
    Push(c, c.ebp);  // 00655FF2 push ebp
    c.eax = c.esp + 0x1Cu;  // 00655FF3 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00655FF7 push 0xD786B4C
    Push(c, c.eax);  // 00655FFC push eax
    W8(c.esp + 0x80u, uint8_t(0xEu));  // 00655FFD mov byte ptr [esp+0x80], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0065600B);  // 00656005 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0065600B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0065600E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00656012 mov esi, eax
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00656014 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x0065601D);  // 00656018 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 0065601D lea ecx, [esp+0x58]
    Push(c, c.esi);  // 00656021 push esi
    Push(c, c.ecx);  // 00656022 push ecx
    CallAt(c, R32(0x922BA0u), 0x00656029);  // 00656023 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00656029 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0065602B mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0065602F mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00656032 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00656036 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 00656039 lea eax, [esp+0x54]
    Push(c, c.esi);  // 0065603D push esi
    Push(c, c.eax);  // 0065603E push eax
    W32(c.esp + 0x58u, c.edx);  // 0065603F mov [esp+0x58], edx
    CallAt(c, R32(0x922B20u), 0x00656049);  // 00656043 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00656049 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0065604B mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0065604F mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00656052 mov ecx, [0x00921F04]
    W32(c.esp + 0x48u, c.edx);  // 00656058 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0065605C mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0065605F push 0x01
    W32(c.esp + 0x50u, c.eax);  // 00656061 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x960u);  // 00656065 mov eax, [ecx+0x960]
    c.edx = c.esp + 0x54u;  // 0065606B lea edx, [esp+0x54]
    Push(c, c.edx);  // 0065606F push edx
    c.ecx = c.esp + 0x4Cu;  // 00656070 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00656074 push ecx
    Push(c, c.eax);  // 00656075 push eax
    CallAt(c, R32(0x9226F8u), 0x0065607C);  // 00656076 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 0065607C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00656082 mov eax, [edx+0x95C]
    Push(c, c.eax);  // 00656088 push eax
    CallAt(c, R32(0x92250Cu), 0x0065608F);  // 00656089 call [0x0092250C]
    c.esp = c.esp + 0x24u;  // 0065608F add esp, 0x24
    Push(c, 0x812D80u);  // 00656092 push 0x812D80
    c.ecx = c.esp + 0x14u;  // 00656097 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006560A0);  // 0065609B call 0x0011EB50
    Push(c, c.ebp);  // 006560A0 push ebp
    Push(c, c.ebp);  // 006560A1 push ebp
    Push(c, c.ebp);  // 006560A2 push ebp
    c.eax = c.esp + 0x1Cu;  // 006560A3 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006560A7 push 0xD786B4C
    Push(c, c.eax);  // 006560AC push eax
    W8(c.esp + 0x80u, uint8_t(0xFu));  // 006560AD mov byte ptr [esp+0x80], 0x0F
    CallAt(c, R32(0x9221C4u), 0x006560BB);  // 006560B5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006560BB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006560BE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006560C2 mov esi, eax
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 006560C4 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x006560CD);  // 006560C8 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 006560CD lea ecx, [esp+0x58]
    Push(c, c.esi);  // 006560D1 push esi
    Push(c, c.ecx);  // 006560D2 push ecx
    CallAt(c, R32(0x922BA0u), 0x006560D9);  // 006560D3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006560D9 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 006560DB mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 006560DF mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 006560E2 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006560E6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 006560E9 lea eax, [esp+0x54]
    Push(c, c.esi);  // 006560ED push esi
    Push(c, c.eax);  // 006560EE push eax
    W32(c.esp + 0x58u, c.edx);  // 006560EF mov [esp+0x58], edx
    CallAt(c, R32(0x922B20u), 0x006560F9);  // 006560F3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006560F9 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006560FB mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006560FF mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00656102 mov ecx, [0x00921F04]
    W32(c.esp + 0x48u, c.edx);  // 00656108 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0065610C mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0065610F push 0x01
    W32(c.esp + 0x50u, c.eax);  // 00656111 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x95Cu);  // 00656115 mov eax, [ecx+0x95C]
    c.edx = c.esp + 0x54u;  // 0065611B lea edx, [esp+0x54]
    Push(c, c.edx);  // 0065611F push edx
    c.ecx = c.esp + 0x4Cu;  // 00656120 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00656124 push ecx
    Push(c, c.eax);  // 00656125 push eax
    CallAt(c, R32(0x9226F8u), 0x0065612C);  // 00656126 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 0065612C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00656132 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00656138 push eax
    CallAt(c, R32(0x92250Cu), 0x0065613F);  // 00656139 call [0x0092250C]
    c.esp = c.esp + 0x24u;  // 0065613F add esp, 0x24
    Push(c, 0x812D64u);  // 00656142 push 0x812D64
    c.ecx = c.esp + 0x14u;  // 00656147 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656150);  // 0065614B call 0x0011EB50
    Push(c, c.ebp);  // 00656150 push ebp
    Push(c, c.ebp);  // 00656151 push ebp
    Push(c, c.ebp);  // 00656152 push ebp
    c.eax = c.esp + 0x1Cu;  // 00656153 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656157 push 0xD786B4C
    Push(c, c.eax);  // 0065615C push eax
    W8(c.esp + 0x80u, uint8_t(0x10u));  // 0065615D mov byte ptr [esp+0x80], 0x10
    CallAt(c, R32(0x9221C4u), 0x0065616B);  // 00656165 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0065616B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0065616E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00656172 mov esi, eax
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00656174 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x0065617D);  // 00656178 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 0065617D lea ecx, [esp+0x58]
    Push(c, c.esi);  // 00656181 push esi
    Push(c, c.ecx);  // 00656182 push ecx
    CallAt(c, R32(0x922BA0u), 0x00656189);  // 00656183 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00656189 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0065618B mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0065618F mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00656192 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00656196 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 00656199 lea eax, [esp+0x54]
    Push(c, c.esi);  // 0065619D push esi
    Push(c, c.eax);  // 0065619E push eax
    W32(c.esp + 0x58u, c.edx);  // 0065619F mov [esp+0x58], edx
    CallAt(c, R32(0x922B20u), 0x006561A9);  // 006561A3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006561A9 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006561AB mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006561AF mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006561B2 mov ecx, [0x00921F04]
    W32(c.esp + 0x48u, c.edx);  // 006561B8 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006561BC mov eax, [eax+0x08]
    Push(c, 0x1u);  // 006561BF push 0x01
    W32(c.esp + 0x50u, c.eax);  // 006561C1 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x8B8u);  // 006561C5 mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x54u;  // 006561CB lea edx, [esp+0x54]
    Push(c, c.edx);  // 006561CF push edx
    c.ecx = c.esp + 0x4Cu;  // 006561D0 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006561D4 push ecx
    Push(c, c.eax);  // 006561D5 push eax
    CallAt(c, R32(0x9226F8u), 0x006561DC);  // 006561D6 call [0x009226F8]
    c.eax = R32(0x921F04u);  // 006561DC mov eax, [0x00921F04]
    c.esp = c.esp + 0x20u;  // 006561E1 add esp, 0x20
    if (c.eax != c.ebp) {  // 006561E6 jz 0x006561ED
        c.eax = c.eax + 0x4u;  // 006561E8 add eax, 0x04
        goto loc_006561EF;  // 006561EB jmp 0x006561EF
    }
    c.eax = 0u;  // 006561ED xor eax, eax
loc_006561EF:
    c.esi = R32(c.eax);  // 006561EF mov esi, [eax]
    Push(c, 0xCu);  // 006561F1 push 0x0C
    CallAt(c, R32(0x922928u), 0x006561F9);  // 006561F3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006561F9 add esp, 0x04
    if (c.eax != c.ebp) {  // 006561FE jz 0x00656212
        W32(c.eax, 0x7F5BA0u);  // 00656200 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64ED50u);  // 00656206 mov dword ptr [eax+0x04], 0x64ED50
        W32(c.eax + 0x8u, c.esi);  // 0065620D mov [eax+0x08], esi
        goto loc_00656214;  // 00656210 jmp 0x00656214
    }
    c.eax = 0u;  // 00656212 xor eax, eax
loc_00656214:
    Push(c, c.ebp);  // 00656214 push ebp
    Push(c, c.eax);  // 00656215 push eax
    Push(c, c.esi);  // 00656216 push esi
    Push(c, c.ebp);  // 00656217 push ebp
    Push(c, c.ebp);  // 00656218 push ebp
    Push(c, c.ebp);  // 00656219 push ebp
    CallAt(c, R32(0x92216Cu), 0x00656220);  // 0065621A call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00656220 mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x854u);  // 00656226 mov esi, [edx+0x854]
    Push(c, 0x10u);  // 0065622C push 0x10
    CallAt(c, R32(0x922928u), 0x00656234);  // 0065622E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00656234 add esp, 0x1C
    ua = c.eax; ub = c.ebp;
    c.edi = 0x604870u;  // 00656239 mov edi, 0x604870
    if (ua != ub) {  // 0065623E jz 0x00656255
        W32(c.eax, 0x7F4A1Cu);  // 00656240 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00656246 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00656249 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 0065624C mov dword ptr [eax+0x0C], 0x03
        goto loc_00656257;  // 00656253 jmp 0x00656257
    }
    c.eax = 0u;  // 00656255 xor eax, eax
loc_00656257:
    Push(c, c.ebp);  // 00656257 push ebp
    Push(c, c.eax);  // 00656258 push eax
    Push(c, c.esi);  // 00656259 push esi
    Push(c, c.ebp);  // 0065625A push ebp
    Push(c, c.ebp);  // 0065625B push ebp
    Push(c, c.ebp);  // 0065625C push ebp
    CallAt(c, R32(0x92216Cu), 0x00656263);  // 0065625D call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00656263 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x960u);  // 00656268 mov esi, [eax+0x960]
    Push(c, 0x10u);  // 0065626E push 0x10
    CallAt(c, R32(0x922928u), 0x00656276);  // 00656270 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00656276 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0065627B jz 0x00656292
        W32(c.eax, 0x7F4A1Cu);  // 0065627D mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00656283 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00656286 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 00656289 mov dword ptr [eax+0x0C], 0x01
        goto loc_00656294;  // 00656290 jmp 0x00656294
    }
    c.eax = 0u;  // 00656292 xor eax, eax
loc_00656294:
    Push(c, c.ebp);  // 00656294 push ebp
    Push(c, c.eax);  // 00656295 push eax
    Push(c, c.esi);  // 00656296 push esi
    Push(c, c.ebp);  // 00656297 push ebp
    Push(c, c.ebp);  // 00656298 push ebp
    Push(c, c.ebp);  // 00656299 push ebp
    CallAt(c, R32(0x92216Cu), 0x006562A0);  // 0065629A call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 006562A0 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x8B8u);  // 006562A6 mov edx, [ecx+0x8B8]
    Push(c, c.edx);  // 006562AC push edx
    CallAt(c, R32(0x922214u), 0x006562B3);  // 006562AD call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 006562B3 add esp, 0x1C
    if (c.eax == 0) goto loc_00656314;  // 006562B8 jz 0x00656314
    c.eax = R32(0x921F04u);  // 006562BA mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 006562BF mov eax, [eax+0x8B8]
    Push(c, c.eax);  // 006562C5 push eax
    CallAt(c, R32(0x922210u), 0x006562CC);  // 006562C6 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006562CC add esp, 0x04
    if (c.eax == 0) goto loc_00656314;  // 006562D1 jz 0x00656314
    c.ecx = R32(0x921F04u);  // 006562D3 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x8B8u);  // 006562D9 mov esi, [ecx+0x8B8]
    Push(c, 0x10u);  // 006562DF push 0x10
    CallAt(c, R32(0x922928u), 0x006562E7);  // 006562E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006562E7 add esp, 0x04
    if (c.eax != c.ebp) {  // 006562EC jz 0x00656303
        W32(c.eax, 0x7F4A1Cu);  // 006562EE mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 006562F4 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 006562F7 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 006562FA mov dword ptr [eax+0x0C], 0x02
        goto loc_00656305;  // 00656301 jmp 0x00656305
    }
    c.eax = 0u;  // 00656303 xor eax, eax
loc_00656305:
    Push(c, c.ebp);  // 00656305 push ebp
    Push(c, c.eax);  // 00656306 push eax
    Push(c, c.esi);  // 00656307 push esi
    Push(c, c.ebp);  // 00656308 push ebp
    Push(c, c.ebp);  // 00656309 push ebp
    Push(c, c.ebp);  // 0065630A push ebp
    CallAt(c, R32(0x92216Cu), 0x00656311);  // 0065630B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00656311 add esp, 0x18
loc_00656314:
    Push(c, 0x8129E0u);  // 00656314 push 0x8129E0
    c.ecx = c.esp + 0x14u;  // 00656319 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656322);  // 0065631D call 0x0011EB50
    Push(c, c.ebp);  // 00656322 push ebp
    Push(c, c.ebp);  // 00656323 push ebp
    Push(c, c.ebp);  // 00656324 push ebp
    c.edx = c.esp + 0x1Cu;  // 00656325 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656329 push 0xD786B4C
    Push(c, c.edx);  // 0065632E push edx
    W8(c.esp + 0x80u, uint8_t(0x11u));  // 0065632F mov byte ptr [esp+0x80], 0x11
    CallAt(c, R32(0x9221C4u), 0x0065633D);  // 00656337 call [0x009221C4]
    Push(c, c.eax);  // 0065633D push eax
    CallAt(c, R32(0x922570u), 0x00656344);  // 0065633E call [0x00922570]
    c.esp = c.esp + 0x18u;  // 00656344 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00656347 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 0065634B mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00656354);  // 0065634F call 0x0011D640
    c.eax = R32(0x921F04u);  // 00656354 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0065635B jz 0x00656362
        c.eax = c.eax + 0x4u;  // 0065635D add eax, 0x04
        goto loc_00656364;  // 00656360 jmp 0x00656364
    }
    c.eax = 0u;  // 00656362 xor eax, eax
loc_00656364:
    c.esi = R32(c.eax);  // 00656364 mov esi, [eax]
    Push(c, 0xCu);  // 00656366 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065636E);  // 00656368 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065636E add esp, 0x04
    if (c.eax != c.ebp) {  // 00656373 jz 0x00656387
        W32(c.eax, 0x7F5BA0u);  // 00656375 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x604710u);  // 0065637B mov dword ptr [eax+0x04], 0x604710
        W32(c.eax + 0x8u, c.esi);  // 00656382 mov [eax+0x08], esi
        goto loc_00656389;  // 00656385 jmp 0x00656389
    }
    c.eax = 0u;  // 00656387 xor eax, eax
loc_00656389:
    Push(c, c.ebp);  // 00656389 push ebp
    Push(c, c.eax);  // 0065638A push eax
    Push(c, c.esi);  // 0065638B push esi
    Push(c, c.ebp);  // 0065638C push ebp
    Push(c, c.ebp);  // 0065638D push ebp
    Push(c, c.ebp);  // 0065638E push ebp
    CallAt(c, R32(0x92216Cu), 0x00656395);  // 0065638F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00656395 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00656398 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0065639D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006563A6);  // 006563A1 call 0x0011EB50
    Push(c, 0x80E0ECu);  // 006563A6 push 0x80E0EC
    c.ecx = c.esp + 0x14u;  // 006563AB lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x12u));  // 006563AF mov byte ptr [esp+0x70], 0x12
    CallAt(c, 0x0011EB50, 0x006563B9);  // 006563B4 call 0x0011EB50
    Push(c, c.ebp);  // 006563B9 push ebp
    Push(c, c.ebp);  // 006563BA push ebp
    c.eax = c.esp + 0x1Cu;  // 006563BB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006563BF push eax
    c.ecx = c.esp + 0x1Cu;  // 006563C0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006563C4 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x13u));  // 006563C5 mov byte ptr [esp+0x7C], 0x13
    CallAt(c, R32(0x9221CCu), 0x006563D0);  // 006563CA call [0x009221CC]
    c.edi = c.eax;  // 006563D0 mov edi, eax
    c.esp = c.esp + 0x10u;  // 006563D2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006563D8 lea ecx, [esp+0x10]
    if (c.edi == 0xFFFFFFFFu) c.edi = c.ebp;  // 006563DC cmovz edi, ebp (flags of 006563D5 cmp edi, 0xFFFFFFFF)
    W8(c.esp + 0x6Cu, uint8_t(0x12u));  // 006563DF mov byte ptr [esp+0x6C], 0x12
    CallAt(c, 0x0011D640, 0x006563E9);  // 006563E4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006563E9 lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 006563ED mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x006563F6);  // 006563F1 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006563F6 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 006563FD jz 0x00656404
        c.eax = c.eax + 0x4u;  // 006563FF add eax, 0x04
        goto loc_00656406;  // 00656402 jmp 0x00656406
    }
    c.eax = 0u;  // 00656404 xor eax, eax
loc_00656406:
    c.esi = R32(c.eax);  // 00656406 mov esi, [eax]
    Push(c, 0x10u);  // 00656408 push 0x10
    CallAt(c, R32(0x922928u), 0x00656410);  // 0065640A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00656410 add esp, 0x04
    if (c.eax != c.ebp) {  // 00656415 jz 0x0065642C
        W32(c.eax, 0x7F4AACu);  // 00656417 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x64EC40u);  // 0065641D mov dword ptr [eax+0x04], 0x64EC40
        W32(c.eax + 0x8u, c.esi);  // 00656424 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00656427 mov [eax+0x0C], edi
        goto loc_0065642E;  // 0065642A jmp 0x0065642E
    }
    c.eax = 0u;  // 0065642C xor eax, eax
loc_0065642E:
    Push(c, c.ebp);  // 0065642E push ebp
    Push(c, c.eax);  // 0065642F push eax
    Push(c, c.esi);  // 00656430 push esi
    Push(c, c.ebp);  // 00656431 push ebp
    Push(c, c.ebp);  // 00656432 push ebp
    Push(c, c.ebp);  // 00656433 push ebp
    CallAt(c, R32(0x92216Cu), 0x0065643A);  // 00656434 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065643A mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065643F add esp, 0x18
    if (c.eax != c.ebp) {  // 00656444 jz 0x0065644B
        c.eax = c.eax + 0x4u;  // 00656446 add eax, 0x04
        goto loc_0065644D;  // 00656449 jmp 0x0065644D
    }
    c.eax = 0u;  // 0065644B xor eax, eax
loc_0065644D:
    c.esi = R32(c.eax);  // 0065644D mov esi, [eax]
    Push(c, 0xCu);  // 0065644F push 0x0C
    CallAt(c, R32(0x922928u), 0x00656457);  // 00656451 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00656457 add esp, 0x04
    if (c.eax != c.ebp) {  // 0065645C jz 0x00656470
        W32(c.eax, 0x7F5BA0u);  // 0065645E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x623B30u);  // 00656464 mov dword ptr [eax+0x04], 0x623B30
        W32(c.eax + 0x8u, c.esi);  // 0065646B mov [eax+0x08], esi
        goto loc_00656472;  // 0065646E jmp 0x00656472
    }
    c.eax = 0u;  // 00656470 xor eax, eax
loc_00656472:
    Push(c, c.ebp);  // 00656472 push ebp
    Push(c, c.eax);  // 00656473 push eax
    Push(c, c.esi);  // 00656474 push esi
    Push(c, c.ebp);  // 00656475 push ebp
    Push(c, c.ebp);  // 00656476 push ebp
    Push(c, c.ebp);  // 00656477 push ebp
    CallAt(c, R32(0x92216Cu), 0x0065647E);  // 00656478 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 0065647E mov edx, [0x00921F04]
    W8(c.edx + 0x260u, uint8_t(0x0u));  // 00656484 mov byte ptr [edx+0x260], 0x00
    c.eax = R32(c.esp + 0x34u);  // 0065648B mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0065648F add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 00656494 mov byte ptr [esp+0x6C], 0x03
    if (ua != ub) {  // 00656499 jz 0x006564A4
        Push(c, c.eax);  // 0065649B push eax
        CallAt(c, 0x002F5E10, 0x006564A1);  // 0065649C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006564A1 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 006564A4 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 006564AA mov dword ptr [esp+0x6C], 0xFFFFFFFF
    if (ua != ub) {  // 006564B2 jz 0x006564BD
        Push(c, c.eax);  // 006564B4 push eax
        CallAt(c, 0x002F5E10, 0x006564BA);  // 006564B5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006564BA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x64u);  // 006564BD mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 006564C1 pop edi
    c.esi = Pop(c);  // 006564C2 pop esi
    c.ebp = Pop(c);  // 006564C3 pop ebp
    W32(c.fs_base, c.ecx);  // 006564C4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006564CB pop ebx
    c.esp = c.esp + 0x60u;  // 006564CC add esp, 0x60
    return Ret(c);  // 006564CF ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00617CE0) { decomp::BroLvl_piano_lupo_WaitTillLoop_617CE0(ctx); }
DECOMP_FUNC(006397F0) { decomp::BroLvl_piano_lupo_VehicleEventThread_Wait_6397F0(ctx); }
DECOMP_FUNC(0063FCE0) { decomp::BroLvl_piano_lupo_SkipToEvent6PostBattle_WaitFrames_63FCE0(ctx); }
DECOMP_FUNC(0064B4D0) { decomp::BroLvl_piano_lupo__event3_wave2_end_WaitLoop_64B4D0(ctx); }
DECOMP_FUNC(0064D510) { decomp::BroLvl_piano_lupo_Event6WoundedSets_WaitTill_64D510(ctx); }
DECOMP_FUNC(006553A0) { decomp::BroLvl_piano_lupo_SkipToEvent8Battle_WaitFrames_6553A0(ctx); }
