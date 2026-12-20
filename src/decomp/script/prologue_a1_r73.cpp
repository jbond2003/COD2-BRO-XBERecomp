// script / PROLOGUE mission section, agent 1 round 73: prologue level script functions (one per code shape; the functions of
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

// BroLvl_prologue_WaitTillLoop_41A270 (0041A270): calls Scr_WaitTill; a loop
void BroLvl_prologue_WaitTillLoop_41A270(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0041A270 mov eax, [esp+0x08]
    c.ecx = 0u;  // 0041A274 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0041A278 setnle cl
    Push(c, c.esi);  // 0041A27B push esi
    Push(c, c.edi);  // 0041A27C push edi
    if (c.ecx == 0) goto loc_0041A2B3;  // 0041A27F jz 0x0041A2B3
    c.edi = 0xB1ADA748u;  // 0041A281 mov edi, 0xB1ADA748
    c.esi = c.eax;  // 0041A286 mov esi, eax
    goto loc_0041A290;  // 0041A288 jmp 0x0041A290
loc_0041A290:
    c.eax = R32(0x921CBCu);  // 0041A290 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0041A297 jz 0x0041A29E
        c.ecx = c.eax + 0x4u;  // 0041A299 lea ecx, [eax+0x04]
        goto loc_0041A2A0;  // 0041A29C jmp 0x0041A2A0
    }
    c.ecx = 0u;  // 0041A29E xor ecx, ecx
loc_0041A2A0:
    Push(c, c.edi);  // 0041A2A0 push edi
    Push(c, c.ecx);  // 0041A2A1 push ecx
    c.ecx = R32(c.ecx);  // 0041A2A2 mov ecx, [ecx]
    c.eax = c.esp;  // 0041A2A4 mov eax, esp
    W32(c.eax, c.ecx);  // 0041A2A6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0041A2AD);  // 0041A2A8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0041A2AD add esp, 0x08
    c.esi = c.esi - 1u;  // 0041A2B0 dec esi
    if (c.esi != 0) goto loc_0041A290;  // 0041A2B1 jnz 0x0041A290
loc_0041A2B3:
    c.edi = Pop(c);  // 0041A2B3 pop edi
    c.esi = Pop(c);  // 0041A2B4 pop esi
    return Ret(c);  // 0041A2B5 ret
}

// BroLvl_prologue_WaitTillLoop_41A28A (0041A28A): a piece of FUN_0041a270 (+0x1A); calls Scr_WaitTill; a loop
void BroLvl_prologue_WaitTillLoop_41A28A(X86Context& c) {
    c.ebx = c.ebx;  // 0041A28A lea ebx, [ebx]
loc_0041A290:
    c.eax = R32(0x921CBCu);  // 0041A290 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0041A297 jz 0x0041A29E
        c.ecx = c.eax + 0x4u;  // 0041A299 lea ecx, [eax+0x04]
        goto loc_0041A2A0;  // 0041A29C jmp 0x0041A2A0
    }
    c.ecx = 0u;  // 0041A29E xor ecx, ecx
loc_0041A2A0:
    Push(c, c.edi);  // 0041A2A0 push edi
    Push(c, c.ecx);  // 0041A2A1 push ecx
    c.ecx = R32(c.ecx);  // 0041A2A2 mov ecx, [ecx]
    c.eax = c.esp;  // 0041A2A4 mov eax, esp
    W32(c.eax, c.ecx);  // 0041A2A6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0041A2AD);  // 0041A2A8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0041A2AD add esp, 0x08
    c.esi = c.esi - 1u;  // 0041A2B0 dec esi
    if (c.esi != 0) goto loc_0041A290;  // 0041A2B1 jnz 0x0041A290
    c.edi = Pop(c);  // 0041A2B3 pop edi
    c.esi = Pop(c);  // 0041A2B4 pop esi
    return Ret(c);  // 0041A2B5 ret
}

// BroLvl_prologue_Wait_41A690 (0041A690): a piece of FUN_0041a600 (+0x90); calls ScrField_shellshocked, Scr_Wait
void BroLvl_prologue_Wait_41A690(X86Context& c) {
    Push(c, c.ecx);  // 0041A690 push ecx
    c.ecx = R32(0x921CD0u);  // 0041A691 mov ecx, [0x00921CD0]
    c.eax = c.esp;  // 0041A697 mov eax, esp
    W32(c.eax, c.ecx);  // 0041A699 mov [eax], ecx
    CallAt(c, 0x0012DD40, 0x0041A6A0);  // 0041A69B call 0x0012DD40
    c.edx = R32(c.esp + 0xCu);  // 0041A6A0 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 0041A6A4 push edx
    W8(c.eax, uint8_t(0x1u));  // 0041A6A5 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011E4F0, 0x0041A6AD);  // 0041A6A8 call 0x0011E4F0
    c.ecx = R32(0x921CD0u);  // 0041A6AD mov ecx, [0x00921CD0]
    c.esp = c.esp + 0x4u;  // 0041A6B3 add esp, 0x04
    c.eax = c.esp;  // 0041A6B6 mov eax, esp
    W32(c.eax, c.ecx);  // 0041A6B8 mov [eax], ecx
    CallAt(c, 0x0012DD40, 0x0041A6BF);  // 0041A6BA call 0x0012DD40
    c.esp = c.esp + 0x4u;  // 0041A6BF add esp, 0x04
    W8(c.eax, uint8_t(0x0u));  // 0041A6C2 mov byte ptr [eax], 0x00
    return Ret(c);  // 0041A6C5 ret
}

// BroLvl_prologue_RunOn_41D320 (0041D320): a piece of FUN_0041d290 (+0x90); calls FUN_0041a270
void BroLvl_prologue_RunOn_41D320(X86Context& c) {
    c.eax = R32(0x921CBCu);  // 0041D320 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0041D327 jz 0x0041D32E
        c.eax = c.eax + 0x4u;  // 0041D329 add eax, 0x04
        goto loc_0041D330;  // 0041D32C jmp 0x0041D330
    }
    c.eax = 0u;  // 0041D32E xor eax, eax
loc_0041D330:
    Push(c, c.ecx);  // 0041D330 push ecx
    c.ecx = c.esp;  // 0041D331 mov ecx, esp
    W32(c.ecx, 0x3u);  // 0041D333 mov dword ptr [ecx], 0x03
    c.eax = R32(c.eax);  // 0041D339 mov eax, [eax]
    Push(c, c.ecx);  // 0041D33B push ecx
    c.ecx = c.esp;  // 0041D33C mov ecx, esp
    W32(c.ecx, c.eax);  // 0041D33E mov [ecx], eax
    CallAt(c, 0x0041A270, 0x0041D345);  // 0041D340 call 0x0041A270
    c.ecx = R32(0x921CBCu);  // 0041D345 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0041D34B add esp, 0x08
    W32(c.ecx + 0x8C4u, 0x1u);  // 0041D34E mov dword ptr [ecx+0x8C4], 0x01
    return Ret(c);  // 0041D358 ret
}

// BroLvl_prologue_WaitTill_41E6A0 (0041E6A0): calls Scr_WaitTill; the script interface's 0x922B20, 0x922558
void BroLvl_prologue_WaitTill_41E6A0(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0041E6A0 sub esp, 0x18
    Push(c, c.esi);  // 0041E6A3 push esi
    c.eax = 0x6730AE8u;  // 0041E6A4 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0041E6A9 push eax
    Push(c, c.ecx);  // 0041E6AA push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0041E6AB mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0041E6AF mov eax, esp
    W32(c.eax, c.ecx);  // 0041E6B1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0041E6B8);  // 0041E6B3 call 0x0011E570
    c.esi = R32(c.esp + 0x28u);  // 0041E6B8 mov esi, [esp+0x28]
    c.edx = c.esp + 0x18u;  // 0041E6BC lea edx, [esp+0x18]
    Push(c, c.esi);  // 0041E6C0 push esi
    Push(c, c.edx);  // 0041E6C1 push edx
    CallAt(c, R32(0x922B20u), 0x0041E6C8);  // 0041E6C2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041E6C8 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0041E6CA mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041E6CE mov edx, [eax+0x04]
    c.ecx = c.esp + 0x14u;  // 0041E6D1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0041E6D5 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0041E6D6 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0041E6DA mov eax, [eax+0x08]
    Push(c, 0x461C4000u);  // 0041E6DD push 0x461C4000
    Push(c, c.esi);  // 0041E6E2 push esi
    W32(c.esp + 0x28u, c.eax);  // 0041E6E3 mov [esp+0x28], eax
    CallAt(c, R32(0x922558u), 0x0041E6ED);  // 0041E6E7 call [0x00922558]
    c.esp = c.esp + 0x1Cu;  // 0041E6ED add esp, 0x1C
    c.esi = Pop(c);  // 0041E6F0 pop esi
    c.esp = c.esp + 0x18u;  // 0041E6F1 add esp, 0x18
    return Ret(c);  // 0041E6F4 ret
}

// BroLvl_prologue_ClearDeathCallbacksAndDelete_Wait_420640 (00420640): a piece of BroLvl_prologue_ClearDeathCallbacksAndDelete (+0x90); calls Scr_Wait; the script interface's 0x922540
void BroLvl_prologue_ClearDeathCallbacksAndDelete_Wait_420640(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00420640 mov ecx, [esp+0x08]
    c.xmm[0] = X86Xmm{};  // 00420644 xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.ecx);  // 00420647 mov [esp+0x08], ecx
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 0042064B movss xmm1, dword ptr [esp+0x08]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00420654 jbe 0x0042065D
        c.eax = 0x1u;  // 00420656 mov eax, 0x01
        goto loc_0042065F;  // 0042065B jmp 0x0042065F
    }
    c.eax = 0u;  // 0042065D xor eax, eax
loc_0042065F:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0042065F cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00420666 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0042066A jnp 0x00420675
        Push(c, c.ecx);  // 0042066C push ecx
        CallAt(c, 0x0011E4F0, 0x00420672);  // 0042066D call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00420672 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x4u);  // 00420675 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00420679 push eax
    CallAt(c, R32(0x922540u), 0x00420680);  // 0042067A call [0x00922540]
    c.ecx = Pop(c);  // 00420680 pop ecx
    return Ret(c);  // 00420681 ret
}

// BroLvl_prologue_WaitFrames_4254B0 (004254B0): a piece of FUN_00424fc0 (+0x4F0); calls Scr_WaitFrames, BroLvl_prologue_StageNotReached, Scr_WaitTill, Scr_Wait; the script interface's 0x922540
void BroLvl_prologue_WaitFrames_4254B0(X86Context& c) {
    Push(c, c.esi);  // 004254B0 push esi
    Push(c, 0x2u);  // 004254B1 push 0x02
    CallAt(c, 0x0011E540, 0x004254B8);  // 004254B3 call 0x0011E540
    c.esi = R32(c.esp + 0xCu);  // 004254B8 mov esi, [esp+0x0C]
    c.eax = c.esp;  // 004254BC mov eax, esp
    W32(c.eax, c.esi);  // 004254BE mov [eax], esi
    c.eax = c.esp + 0xCu;  // 004254C0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004254C4 push eax
    CallAt(c, 0x0041FCB0, 0x004254CA);  // 004254C5 call 0x0041FCB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004254CA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004254CC add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 004254D1 jnz 0x004254DF
        Push(c, c.esi);  // 004254D3 push esi
        CallAt(c, R32(0x922540u), 0x004254DA);  // 004254D4 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004254DA add esp, 0x04
        c.esi = Pop(c);  // 004254DD pop esi
        return Ret(c);  // 004254DE ret
    }
    c.eax = 0xE2A210CFu;  // 004254DF mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004254E4 push eax
    Push(c, c.ecx);  // 004254E5 push ecx
    c.eax = c.esp;  // 004254E6 mov eax, esp
    W32(c.eax, c.esi);  // 004254E8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004254EF);  // 004254EA call 0x0011E570
    Push(c, 0x3F800000u);  // 004254EF push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004254F9);  // 004254F4 call 0x0011E4F0
    Push(c, c.esi);  // 004254F9 push esi
    CallAt(c, R32(0x922540u), 0x00425500);  // 004254FA call [0x00922540]
    c.esp = c.esp + 0x10u;  // 00425500 add esp, 0x10
    c.esi = Pop(c);  // 00425503 pop esi
    return Ret(c);  // 00425504 ret
}

// BroLvl_prologue_RunOn_4256B0 (004256B0): a piece of FUN_00425640 (+0x70); calls FUN_0041fec0
void BroLvl_prologue_RunOn_4256B0(X86Context& c) {
    Push(c, c.ecx);  // 004256B0 push ecx
    c.eax = c.esp;  // 004256B1 mov eax, esp
    Push(c, c.ecx);  // 004256B3 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004256B4 mov ecx, [esp+0x1C]
    W8(c.eax, uint8_t(0x0u));  // 004256B8 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 004256BB mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004256BD mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x20u);  // 004256C0 mov eax, [esp+0x20]
    Push(c, c.eax);  // 004256C4 push eax
    c.eax = R32(c.esp + 0x14u);  // 004256C5 mov eax, [esp+0x14]
    Push(c, c.ecx);  // 004256C9 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004256CA mov ecx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 004256CE sub esp, 0x0C
    c.edx = c.esp;  // 004256D1 mov edx, esp
    W32(c.edx, c.eax);  // 004256D3 mov [edx], eax
    c.eax = R32(c.esp + 0x2Cu);  // 004256D5 mov eax, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 004256D9 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 004256DC push ecx
    c.ecx = R32(c.esp + 0x24u);  // 004256DD mov ecx, [esp+0x24]
    W32(c.edx + 0x8u, c.eax);  // 004256E1 mov [edx+0x08], eax
    c.eax = c.esp;  // 004256E4 mov eax, esp
    W32(c.eax, c.ecx);  // 004256E6 mov [eax], ecx
    CallAt(c, 0x0041FEC0, 0x004256ED);  // 004256E8 call 0x0041FEC0
    c.esp = c.esp + 0x20u;  // 004256ED add esp, 0x20
    return Ret(c);  // 004256F0 ret
}

// BroLvl_prologue_RunOn_432C90 (00432C90): a piece of FUN_00432a80 (+0x210); calls BroLvl_prologue_TankTurretFire
void BroLvl_prologue_RunOn_432C90(X86Context& c) {
    Push(c, c.ecx);  // 00432C90 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00432C91 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0x14u);  // 00432C99 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00432C9D mov edx, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00432CA1 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00432CA6 mov eax, [esp]
    Push(c, c.eax);  // 00432CA9 push eax
    Push(c, c.ecx);  // 00432CAA push ecx
    Push(c, c.edx);  // 00432CAB push edx
    c.edx = R32(c.esp + 0x14u);  // 00432CAC mov edx, [esp+0x14]
    Push(c, c.ecx);  // 00432CB0 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00432CB1 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00432CB5 mov eax, esp
    W32(c.eax, c.ecx);  // 00432CB7 mov [eax], ecx
    Push(c, c.ecx);  // 00432CB9 push ecx
    c.eax = c.esp;  // 00432CBA mov eax, esp
    W32(c.eax, c.edx);  // 00432CBC mov [eax], edx
    CallAt(c, 0x00427D50, 0x00432CC3);  // 00432CBE call 0x00427D50
    c.esp = c.esp + 0x18u;  // 00432CC3 add esp, 0x18
    return Ret(c);  // 00432CC6 ret
}

// BroLvl_prologue_RunOn_437D60 (00437D60): a piece of FUN_00437bb0 (+0x1B0); calls ScriptString_Copy, FUN_00430c40
void BroLvl_prologue_RunOn_437D60(X86Context& c) {
    Push(c, c.ecx);  // 00437D60 push ecx
    c.ecx = R32(0x922EA4u);  // 00437D61 mov ecx, [0x00922EA4]
    c.edx = R32(0x922E84u);  // 00437D67 mov edx, [0x00922E84]
    c.eax = 0u;  // 00437D6D xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00437D6F mov al, byte ptr [0x00922ED0]
    Push(c, c.eax);  // 00437D74 push eax
    Push(c, c.ecx);  // 00437D75 push ecx
    Push(c, c.ecx);  // 00437D76 push ecx
    c.eax = c.esp;  // 00437D77 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00437D79 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00437D7D mov [eax], edx
    c.eax = 0u;  // 00437D7F xor eax, eax
    Push(c, c.eax);  // 00437D81 push eax
    Push(c, c.ecx);  // 00437D82 push ecx
    c.ecx = c.esp;  // 00437D83 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00437D85 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 00437D89 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00437D93);  // 00437D8E call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 00437D93 mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x1Cu);  // 00437D97 mov edx, [esp+0x1C]
    Push(c, c.eax);  // 00437D9B push eax
    Push(c, c.ecx);  // 00437D9C push ecx
    c.ecx = R32(c.esp + 0x28u);  // 00437D9D mov ecx, [esp+0x28]
    c.eax = c.esp;  // 00437DA1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00437DA3 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00437DA7 push ecx
    W32(c.eax, c.ecx);  // 00437DA8 mov [eax], ecx
    c.eax = c.esp;  // 00437DAA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00437DAC mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 00437DB0 mov [eax], edx
    CallAt(c, 0x00430C40, 0x00437DB7);  // 00437DB2 call 0x00430C40
    c.esp = c.esp + 0x24u;  // 00437DB7 add esp, 0x24
    return Ret(c);  // 00437DBA ret
}

// BroLvl_prologue_Wait_43D2C0 (0043D2C0): a piece of FUN_0043c390 (+0xF30); the texts prologue_squadcall::PlayerDeath; calls Scr_HashName, Scr_Wait, Scr_AddThreadImport; the script interface's 0x9221C0
void BroLvl_prologue_Wait_43D2C0(X86Context& c) {
    Push(c, c.ecx);  // 0043D2C0 push ecx
    c.eax = c.esp;  // 0043D2C1 lea eax, [esp]
    Push(c, 0x7F7200u);  // 0043D2C4 push 0x7F7200
    Push(c, c.eax);  // 0043D2C9 push eax
    CallAt(c, 0x0011D890, 0x0043D2CF);  // 0043D2CA call 0x0011D890
    c.eax = R32(c.eax);  // 0043D2CF mov eax, [eax]
    c.ecx = R32(0x921CD0u);  // 0043D2D1 mov ecx, [0x00921CD0]
    Push(c, c.eax);  // 0043D2D7 push eax
    Push(c, 0x6730AE8u);  // 0043D2D8 push 0x6730AE8
    Push(c, c.ecx);  // 0043D2DD push ecx
    CallAt(c, R32(0x9221C0u), 0x0043D2E4);  // 0043D2DE call [0x009221C0]
    Push(c, 0x3F000000u);  // 0043D2E4 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0043D2EE);  // 0043D2E9 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0043D2EE mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0043D2F3 add esp, 0x18
    if (c.eax != 0) {  // 0043D2F8 jz 0x0043D2FF
        c.eax = c.eax + 0x4u;  // 0043D2FA add eax, 0x04
        goto loc_0043D301;  // 0043D2FD jmp 0x0043D301
    }
    c.eax = 0u;  // 0043D2FF xor eax, eax
loc_0043D301:
    c.edx = R32(c.eax);  // 0043D301 mov edx, [eax]
    Push(c, c.ecx);  // 0043D303 push ecx
    c.ecx = c.esp;  // 0043D304 mov ecx, esp
    Push(c, 0x432010u);  // 0043D306 push 0x432010
    Push(c, 0x0u);  // 0043D30B push 0x00
    Push(c, 0x0u);  // 0043D30D push 0x00
    Push(c, 0x0u);  // 0043D30F push 0x00
    Push(c, 0x0u);  // 0043D311 push 0x00
    W32(c.ecx, c.edx);  // 0043D313 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0043D31A);  // 0043D315 call 0x0011A910
    c.esp = c.esp + 0x1Cu;  // 0043D31A add esp, 0x1C
    return Ret(c);  // 0043D31D ret
}

// BroLvl_prologue_RunOn_43D4B0 (0043D4B0): a piece of FUN_00432a80 (+0x210); calls BroLvl_prologue_TankTurretFire (the same code as BroLvl_prologue_RunOn_432C90, 0x00432C90, of PROLOGUE)
void BroLvl_prologue_RunOn_43D4B0(X86Context& c) {
    Push(c, c.ecx);  // 0043D4B0 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0043D4B1 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0x14u);  // 0043D4B9 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0043D4BD mov edx, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 0043D4C1 movss [esp], xmm0
    c.eax = R32(c.esp);  // 0043D4C6 mov eax, [esp]
    Push(c, c.eax);  // 0043D4C9 push eax
    Push(c, c.ecx);  // 0043D4CA push ecx
    Push(c, c.edx);  // 0043D4CB push edx
    c.edx = R32(c.esp + 0x14u);  // 0043D4CC mov edx, [esp+0x14]
    Push(c, c.ecx);  // 0043D4D0 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0043D4D1 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 0043D4D5 mov eax, esp
    W32(c.eax, c.ecx);  // 0043D4D7 mov [eax], ecx
    Push(c, c.ecx);  // 0043D4D9 push ecx
    c.eax = c.esp;  // 0043D4DA mov eax, esp
    W32(c.eax, c.edx);  // 0043D4DC mov [eax], edx
    CallAt(c, 0x00432A80, 0x0043D4E3);  // 0043D4DE call 0x00432A80
    c.esp = c.esp + 0x18u;  // 0043D4E3 add esp, 0x18
    return Ret(c);  // 0043D4E6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041A270) { decomp::BroLvl_prologue_WaitTillLoop_41A270(ctx); }
DECOMP_FUNC(0041A28A) { decomp::BroLvl_prologue_WaitTillLoop_41A28A(ctx); }
DECOMP_FUNC(0041A690) { decomp::BroLvl_prologue_Wait_41A690(ctx); }
DECOMP_FUNC(0041D320) { decomp::BroLvl_prologue_RunOn_41D320(ctx); }
DECOMP_FUNC(0041E6A0) { decomp::BroLvl_prologue_WaitTill_41E6A0(ctx); }
DECOMP_FUNC(00420640) { decomp::BroLvl_prologue_ClearDeathCallbacksAndDelete_Wait_420640(ctx); }
DECOMP_FUNC(004254B0) { decomp::BroLvl_prologue_WaitFrames_4254B0(ctx); }
DECOMP_FUNC(004256B0) { decomp::BroLvl_prologue_RunOn_4256B0(ctx); }
DECOMP_FUNC(00432C90) { decomp::BroLvl_prologue_RunOn_432C90(ctx); }
DECOMP_FUNC(00437D60) { decomp::BroLvl_prologue_RunOn_437D60(ctx); }
DECOMP_FUNC(0043D2C0) { decomp::BroLvl_prologue_Wait_43D2C0(ctx); }
DECOMP_FUNC(0043D4B0) { decomp::BroLvl_prologue_RunOn_43D4B0(ctx); }
