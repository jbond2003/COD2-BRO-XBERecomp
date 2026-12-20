// script / PROLOGUE mission section, agent 2 round 33: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_prologue_WaitTill_QueueNotify (0041A7B0): calls Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_Delete (notify hashes 0x1863FE3D, 0x3F800000)
void BroLvl_prologue_WaitTill_QueueNotify(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921CBCu);  // 0041A7B0 mov eax, [0x00921CBC]
    ua = c.eax;
    Push(c, c.esi);  // 0041A7B7 push esi
    if (ua != 0) {  // 0041A7B8 jz 0x0041A7BF
        c.eax = c.eax + 0x4u;  // 0041A7BA add eax, 0x04
        goto loc_0041A7C1;  // 0041A7BD jmp 0x0041A7C1
    }
    c.eax = 0u;  // 0041A7BF xor eax, eax
loc_0041A7C1:
    c.ecx = R32(c.esp + 0xCu);  // 0041A7C1 mov ecx, [esp+0x0C]
    c.edx = R32(c.eax);  // 0041A7C5 mov edx, [eax]
    Push(c, c.ecx);  // 0041A7C7 push ecx
    Push(c, c.ecx);  // 0041A7C8 push ecx
    c.ecx = c.esp;  // 0041A7C9 mov ecx, esp
    W32(c.ecx, c.edx);  // 0041A7CB mov [ecx], edx
    CallAt(c, 0x0011E570, 0x0041A7D2);  // 0041A7CD call 0x0011E570
    c.esi = R32(c.esp + 0x10u);  // 0041A7D2 mov esi, [esp+0x10]
    Push(c, 0x1863FE3Du);  // 0041A7D6 push 0x1863FE3D
    Push(c, c.esi);  // 0041A7DB push esi
    CallAt(c, R32(0x9221A4u), 0x0041A7E2);  // 0041A7DC call [0x009221A4]
    Push(c, 0x3F800000u);  // 0041A7E2 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0041A7EC);  // 0041A7E7 call 0x0011E4F0
    Push(c, c.esi);  // 0041A7EC push esi
    CallAt(c, R32(0x922540u), 0x0041A7F3);  // 0041A7ED call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0041A7F3 add esp, 0x18
    c.esi = Pop(c);  // 0041A7F6 pop esi
    return Ret(c);  // 0041A7F7 ret
}

// BroLvl_prologue_Wait_PlaySound_PROL_Event1_Tank_Scrape (0041CE90): calls Scr_Wait, the script interface's GScr_PlaySound ("PROL_Event1_Tank_Scrape"); in an SEH frame, its script strings released
void BroLvl_prologue_Wait_PlaySound_PROL_Event1_Tank_Scrape(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041CE90 push 0xFFFFFFFF
    Push(c, 0x33B21Au);  // 0041CE92 push 0x33B21A
    c.eax = R32(c.fs_base);  // 0041CE97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041CE9D push eax
    W32(c.fs_base, c.esp);  // 0041CE9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0041CEA5 push ecx
    Push(c, 0x40533333u);  // 0041CEA6 push 0x40533333
    CallAt(c, 0x0011E4F0, 0x0041CEB0);  // 0041CEAB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041CEB0 add esp, 0x04
    Push(c, 0x7F4E60u);  // 0041CEB3 push 0x7F4E60
    c.ecx = c.esp + 0x4u;  // 0041CEB8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0041CEC1);  // 0041CEBC call 0x0011EB50
    c.ecx = R32(c.esp + 0x14u);  // 0041CEC1 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 0041CEC5 push 0x00
    Push(c, 0x0u);  // 0041CEC7 push 0x00
    Push(c, 0x0u);  // 0041CEC9 push 0x00
    c.eax = c.esp + 0xCu;  // 0041CECB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0041CECF push eax
    Push(c, c.ecx);  // 0041CED0 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 0041CED1 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x0041CEDF);  // 0041CED9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041CEDF add esp, 0x14
    c.ecx = c.esp;  // 0041CEE2 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0041CEE5 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041CEF2);  // 0041CEED call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0041CEF2 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0041CEF6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0041CEFD add esp, 0x10
    return Ret(c);  // 0041CF00 ret
}

// BroLvl_prologue_Wait_QueueNotify (0041E700): calls Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x43960000, 0xDC2D6EF1)
void BroLvl_prologue_Wait_QueueNotify(X86Context& c) {
    Push(c, 0x43960000u);  // 0041E700 push 0x43960000
    CallAt(c, 0x0011E4F0, 0x0041E70A);  // 0041E705 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0041E70A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0041E70F add esp, 0x04
    if (c.eax != 0) {  // 0041E714 jz 0x0041E72B
        c.eax = c.eax + 0x4u;  // 0041E716 add eax, 0x04
        c.eax = R32(c.eax);  // 0041E719 mov eax, [eax]
        Push(c, 0xDC2D6EF1u);  // 0041E71B push 0xDC2D6EF1
        Push(c, c.eax);  // 0041E720 push eax
        CallAt(c, R32(0x9221A4u), 0x0041E727);  // 0041E721 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0041E727 add esp, 0x08
        return Ret(c);  // 0041E72A ret
    }
    c.eax = 0u;  // 0041E72B xor eax, eax
    c.eax = R32(c.eax);  // 0041E72D mov eax, [eax]
    Push(c, 0xDC2D6EF1u);  // 0041E72F push 0xDC2D6EF1
    Push(c, c.eax);  // 0041E734 push eax
    CallAt(c, R32(0x9221A4u), 0x0041E73B);  // 0041E735 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0041E73B add esp, 0x08
    return Ret(c);  // 0041E73E ret
}

// BroLvl_prologue_Wait_PlaySoundWithNotify (0041FE40): calls Scr_Wait, the script interface's GScr_PlaySoundWithNotify; in an SEH frame, its script strings released
void BroLvl_prologue_Wait_PlaySoundWithNotify(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0041FE40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041FE46 push 0xFFFFFFFF
    Push(c, 0x33B4ECu);  // 0041FE48 push 0x33B4EC
    Push(c, c.eax);  // 0041FE4D push eax
    W32(c.fs_base, c.esp);  // 0041FE4E mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x18u);  // 0041FE55 mov ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.ecx);  // 0041FE59 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0041FE5D movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0041FE6A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x8u, 0x0u);  // 0041FE6E mov dword ptr [esp+0x08], 0x00
    if (EvenParity(ua & ub)) {  // 0041FE76 jnp 0x0041FE81
        Push(c, c.ecx);  // 0041FE78 push ecx
        CallAt(c, 0x0011E4F0, 0x0041FE7E);  // 0041FE79 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0041FE7E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0041FE81 mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 0041FE85 push 0x00
    Push(c, 0xFACA5D86u);  // 0041FE87 push 0xFACA5D86
    c.eax = c.esp + 0x1Cu;  // 0041FE8C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0041FE90 push eax
    Push(c, c.ecx);  // 0041FE91 push ecx
    CallAt(c, R32(0x92220Cu), 0x0041FE98);  // 0041FE92 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0041FE98 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0041FE9B lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0041FE9F mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041FEAC);  // 0041FEA7 call 0x0011D640
    c.ecx = R32(c.esp);  // 0041FEAC mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0041FEAF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0041FEB6 add esp, 0x0C
    return Ret(c);  // 0041FEB9 ret
}

// BroLvl_prologue_FindZone_WaitOnObject (00421760): calls the script interface's GScr_FindZone, Scr_WaitOnObject; in an SEH frame, its script strings released
void BroLvl_prologue_FindZone_WaitOnObject(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00421760 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00421766 push 0xFFFFFFFF
    Push(c, 0x33B638u);  // 00421768 push 0x33B638
    Push(c, c.eax);  // 0042176D push eax
    W32(c.fs_base, c.esp);  // 0042176E mov fs:[0x00000000], esp
    c.eax = c.esp + 0x14u;  // 00421775 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00421779 push eax
    W32(c.esp + 0xCu, 0x0u);  // 0042177A mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x922494u), 0x00421788);  // 00421782 call [0x00922494]
    Push(c, c.eax);  // 00421788 push eax
    CallAt(c, 0x0011E780, 0x0042178E);  // 00421789 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0042178E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00421791 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00421795 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004217A2);  // 0042179D call 0x0011D640
    c.ecx = R32(c.esp);  // 004217A2 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 004217A5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 004217AC add esp, 0x0C
    return Ret(c);  // 004217AF ret
}

// BroLvl_prologue_Call_425640 (00425640): calls 0x41FE40; in an SEH frame, its script strings released
void BroLvl_prologue_Call_425640(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00425640 push 0xFFFFFFFF
    Push(c, 0x33B779u);  // 00425642 push 0x33B779
    c.eax = R32(c.fs_base);  // 00425647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042564D push eax
    W32(c.fs_base, c.esp);  // 0042564E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00425655 push ecx
    c.eax = R32(0x922EA4u);  // 00425656 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0042565B push eax
    Push(c, c.ecx);  // 0042565C push ecx
    c.edx = c.esp + 0x20u;  // 0042565D lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00425661 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00425663 mov [esp+0x08], esp
    Push(c, c.edx);  // 00425667 push edx
    W32(c.esp + 0x18u, 0x0u);  // 00425668 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00425675);  // 00425670 call 0x0011D5E0
    Push(c, c.ecx);  // 00425675 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00425676 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0042567A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0042567C mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00425680 mov [eax], ecx
    CallAt(c, 0x0041FE40, 0x00425687);  // 00425682 call 0x0041FE40
    c.esp = c.esp + 0xCu;  // 00425687 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0042568A lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0042568E mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042569B);  // 00425696 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0042569B mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0042569F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004256A6 add esp, 0x10
    return Ret(c);  // 004256A9 ret
}

// BroLvl_prologue_Call_425700 (00425700): calls 0x41FEC0
void BroLvl_prologue_Call_425700(X86Context& c) {
    c.edx = R32(c.esp + 0x14u);  // 00425700 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 00425704 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00425705 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00425709 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0042570B mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x20u);  // 0042570E mov eax, [esp+0x20]
    Push(c, c.eax);  // 00425712 push eax
    Push(c, c.ecx);  // 00425713 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00425714 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 00425718 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00425719 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 0042571D sub esp, 0x0C
    c.eax = c.esp;  // 00425720 mov eax, esp
    W32(c.eax, c.ecx);  // 00425722 mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00425724 mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 00425728 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x20u);  // 0042572B mov edx, [esp+0x20]
    Push(c, c.ecx);  // 0042572F push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00425730 mov [eax+0x08], ecx
    c.eax = c.esp;  // 00425733 mov eax, esp
    W32(c.eax, c.edx);  // 00425735 mov [eax], edx
    CallAt(c, 0x0041FEC0, 0x0042573C);  // 00425737 call 0x0041FEC0
    c.esp = c.esp + 0x20u;  // 0042573C add esp, 0x20
    return Ret(c);  // 0042573F ret
}

// BroLvl_prologue_Call_434080 (00434080): calls 0x42AD50; in an SEH frame, its script strings released (the same code as BroLvl_prologue_Call_425640, 0x00425640, of PROLOGUE)
void BroLvl_prologue_Call_434080(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00434080 push 0xFFFFFFFF
    Push(c, 0x33C420u);  // 00434082 push 0x33C420
    c.eax = R32(c.fs_base);  // 00434087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043408D push eax
    W32(c.fs_base, c.esp);  // 0043408E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00434095 push ecx
    c.eax = R32(0x922EA4u);  // 00434096 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0043409B push eax
    Push(c, c.ecx);  // 0043409C push ecx
    c.edx = c.esp + 0x20u;  // 0043409D lea edx, [esp+0x20]
    c.ecx = c.esp;  // 004340A1 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004340A3 mov [esp+0x08], esp
    Push(c, c.edx);  // 004340A7 push edx
    W32(c.esp + 0x18u, 0x0u);  // 004340A8 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x004340B5);  // 004340B0 call 0x0011D5E0
    Push(c, c.ecx);  // 004340B5 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004340B6 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 004340BA mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004340BC mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004340C0 mov [eax], ecx
    CallAt(c, 0x0042AD50, 0x004340C7);  // 004340C2 call 0x0042AD50
    c.esp = c.esp + 0xCu;  // 004340C7 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004340CA lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004340CE mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004340DB);  // 004340D6 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004340DB mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004340DF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004340E6 add esp, 0x10
    return Ret(c);  // 004340E9 ret
}

// BroLvl_prologue_Call_437DC0 (00437DC0): calls 0x430C40
void BroLvl_prologue_Call_437DC0(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00437DC0 mov eax, [esp+0x10]
    c.ecx = R32(0x922EA4u);  // 00437DC4 mov ecx, [0x00922EA4]
    c.edx = R32(0x922E84u);  // 00437DCA mov edx, [0x00922E84]
    Push(c, c.eax);  // 00437DD0 push eax
    Push(c, c.ecx);  // 00437DD1 push ecx
    Push(c, c.ecx);  // 00437DD2 push ecx
    c.eax = c.esp;  // 00437DD3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00437DD5 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00437DD9 mov [eax], edx
    c.eax = 0u;  // 00437DDB xor eax, eax
    Push(c, c.eax);  // 00437DDD push eax
    Push(c, c.ecx);  // 00437DDE push ecx
    c.ecx = c.esp;  // 00437DDF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00437DE1 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 00437DE5 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00437DEF);  // 00437DEA call 0x0011D5E0
    c.eax = R32(c.esp + 0x20u);  // 00437DEF mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x18u);  // 00437DF3 mov edx, [esp+0x18]
    Push(c, c.eax);  // 00437DF7 push eax
    Push(c, c.ecx);  // 00437DF8 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00437DF9 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 00437DFD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00437DFF mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00437E03 push ecx
    W32(c.eax, c.ecx);  // 00437E04 mov [eax], ecx
    c.eax = c.esp;  // 00437E06 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00437E08 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 00437E0C mov [eax], edx
    CallAt(c, 0x00430C40, 0x00437E13);  // 00437E0E call 0x00430C40
    c.esp = c.esp + 0x20u;  // 00437E13 add esp, 0x20
    return Ret(c);  // 00437E16 ret
}

// BroLvl_prologue_Call (0043D470): calls 0x432A80
void BroLvl_prologue_Call(X86Context& c) {
    Push(c, c.ecx);  // 0043D470 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0043D471 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EC0u);  // 0043D479 mov ecx, [0x00922EC0]
    c.edx = R32(c.esp + 0x10u);  // 0043D47F mov edx, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 0043D483 movss [esp], xmm0
    c.eax = R32(c.esp);  // 0043D488 mov eax, [esp]
    Push(c, c.eax);  // 0043D48B push eax
    Push(c, c.ecx);  // 0043D48C push ecx
    Push(c, c.edx);  // 0043D48D push edx
    c.edx = R32(c.esp + 0x14u);  // 0043D48E mov edx, [esp+0x14]
    Push(c, c.ecx);  // 0043D492 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0043D493 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 0043D497 mov eax, esp
    W32(c.eax, c.ecx);  // 0043D499 mov [eax], ecx
    Push(c, c.ecx);  // 0043D49B push ecx
    c.eax = c.esp;  // 0043D49C mov eax, esp
    W32(c.eax, c.edx);  // 0043D49E mov [eax], edx
    CallAt(c, 0x00432A80, 0x0043D4A5);  // 0043D4A0 call 0x00432A80
    c.esp = c.esp + 0x18u;  // 0043D4A5 add esp, 0x18
    return Ret(c);  // 0043D4A8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041A7B0) { decomp::BroLvl_prologue_WaitTill_QueueNotify(ctx); }
DECOMP_FUNC(0041CE90) { decomp::BroLvl_prologue_Wait_PlaySound_PROL_Event1_Tank_Scrape(ctx); }
DECOMP_FUNC(0041E700) { decomp::BroLvl_prologue_Wait_QueueNotify(ctx); }
DECOMP_FUNC(0041FE40) { decomp::BroLvl_prologue_Wait_PlaySoundWithNotify(ctx); }
DECOMP_FUNC(00421760) { decomp::BroLvl_prologue_FindZone_WaitOnObject(ctx); }
DECOMP_FUNC(00425640) { decomp::BroLvl_prologue_Call_425640(ctx); }
DECOMP_FUNC(00425700) { decomp::BroLvl_prologue_Call_425700(ctx); }
DECOMP_FUNC(00434080) { decomp::BroLvl_prologue_Call_434080(ctx); }
DECOMP_FUNC(00437DC0) { decomp::BroLvl_prologue_Call_437DC0(ctx); }
DECOMP_FUNC(0043D470) { decomp::BroLvl_prologue_Call(ctx); }
