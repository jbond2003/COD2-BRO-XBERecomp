// script / EILEDORF mission section, agent 2 round 34: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_AmbientPlayOutside_PlaySound_outside (0073DAB0): calls BroScr_AmbientPlayOutside ("outside"), the script interface's GScr_PlaySound ("rain_heavy_lc"); in an SEH frame, its script strings released
void BroLvl_eiledorf_AmbientPlayOutside_PlaySound_outside(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073DAB0 push 0xFFFFFFFF
    Push(c, 0x3654C4u);  // 0073DAB2 push 0x3654C4
    c.eax = R32(c.fs_base);  // 0073DAB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073DABD push eax
    W32(c.fs_base, c.esp);  // 0073DABE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073DAC5 sub esp, 0x08
    Push(c, c.ecx);  // 0073DAC8 push ecx
    c.ecx = c.esp;  // 0073DAC9 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0073DACB mov [esp+0x08], esp
    Push(c, 0x81DEE0u);  // 0073DACF push 0x81DEE0
    CallAt(c, 0x0011EB50, 0x0073DAD9);  // 0073DAD4 call 0x0011EB50
    CallAt(c, 0x0018C320, 0x0073DADE);  // 0073DAD9 call 0x0018C320
    c.eax = R32(0x922030u);  // 0073DADE mov eax, [0x00922030]
    W8(c.eax + 0x99Au, uint8_t(0x0u));  // 0073DAE3 mov byte ptr [eax+0x99A], 0x00
    c.ecx = R32(0x922030u);  // 0073DAEA mov ecx, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0073DAF0 add esp, 0x04
    Push(c, 0x82DFEBu);  // 0073DAF3 push 0x82DFEB
    c.ecx = c.ecx + 0x95Cu;  // 0073DAF8 add ecx, 0x95C
    CallAt(c, 0x0011DD20, 0x0073DB03);  // 0073DAFE call 0x0011DD20
    c.ecx = R32(0x922030u);  // 0073DB03 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x850u);  // 0073DB09 mov eax, [ecx+0x850]
    if (c.eax == 0) {  // 0073DB11 jnz 0x0073DB5F
        Push(c, 0x81DED0u);  // 0073DB13 push 0x81DED0
        c.ecx = c.esp + 0x4u;  // 0073DB18 lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0073DB21);  // 0073DB1C call 0x0011EB50
        c.eax = R32(0x922044u);  // 0073DB21 mov eax, [0x00922044]
        Push(c, 0x0u);  // 0073DB26 push 0x00
        Push(c, 0x0u);  // 0073DB28 push 0x00
        Push(c, 0x0u);  // 0073DB2A push 0x00
        c.edx = c.esp + 0xCu;  // 0073DB2C lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0073DB30 push edx
        Push(c, c.eax);  // 0073DB31 push eax
        W32(c.esp + 0x24u, 0x0u);  // 0073DB32 mov dword ptr [esp+0x24], 0x00
        CallAt(c, R32(0x9221DCu), 0x0073DB40);  // 0073DB3A call [0x009221DC]
        c.ecx = R32(0x922030u);  // 0073DB40 mov ecx, [0x00922030]
        W32(c.ecx + 0x850u, c.eax);  // 0073DB46 mov [ecx+0x850], eax
        c.esp = c.esp + 0x14u;  // 0073DB4C add esp, 0x14
        c.ecx = c.esp;  // 0073DB4F lea ecx, [esp]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073DB52 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0073DB5F);  // 0073DB5A call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x8u);  // 0073DB5F mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0073DB63 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0073DB6A add esp, 0x14
    return Ret(c);  // 0073DB6D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073DAB0) { decomp::BroLvl_eiledorf_AmbientPlayOutside_PlaySound_outside(ctx); }
