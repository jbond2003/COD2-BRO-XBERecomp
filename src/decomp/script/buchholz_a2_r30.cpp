// script / BUCHHOLZ mission section, agent 2 round 30: buchholz level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// BroLvl_buchholz_Key4CED49F6Health (0076D4F0): calls the script interface's ScrEnt_GetHealth, ScrField_Slot_4CED49F6, 0x76A730
void BroLvl_buchholz_Key4CED49F6Health(X86Context& c) {
    Push(c, c.esi);  // 0076D4F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0076D4F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0076D4F5 push esi
    CallAt(c, R32(0x922214u), 0x0076D4FC);  // 0076D4F6 call [0x00922214]
    Push(c, c.esi);  // 0076D4FC push esi
    CallAt(c, R32(0x922B90u), 0x0076D503);  // 0076D4FD call [0x00922B90]
    c.ecx = 0u;  // 0076D503 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 0076D505 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0076D50A setnle cl
    c.eax = c.ecx;  // 0076D50D mov eax, ecx
    if (c.eax != 0) {  // 0076D511 jz 0x0076D532
        c.edx = R32(c.esp + 0x8u);  // 0076D513 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 0076D517 push ecx
        c.eax = c.esp;  // 0076D518 mov eax, esp
        W32(c.eax, c.esi);  // 0076D51A mov [eax], esi
        Push(c, c.ecx);  // 0076D51C push ecx
        c.eax = c.esp;  // 0076D51D mov eax, esp
        W32(c.eax, c.edx);  // 0076D51F mov [eax], edx
        CallAt(c, 0x00146B00, 0x0076D526);  // 0076D521 call 0x00146B00
        c.esp = c.esp + 0x4u;  // 0076D526 add esp, 0x04
        Push(c, c.eax);  // 0076D529 push eax
        CallAt(c, 0x0076A730, 0x0076D52F);  // 0076D52A call 0x0076A730
        c.esp = c.esp + 0x8u;  // 0076D52F add esp, 0x08
    }
    c.esi = Pop(c);  // 0076D532 pop esi
    return Ret(c);  // 0076D533 ret
}

// BroLvl_buchholz_CopyEntArrayA (0076D6C0): calls Scr_GetEntArray, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_CopyEntArrayA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0076D6C0 push 0xFFFFFFFF
    Push(c, 0x3684D7u);  // 0076D6C2 push 0x3684D7
    c.eax = R32(c.fs_base);  // 0076D6C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076D6CD push eax
    W32(c.fs_base, c.esp);  // 0076D6CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0076D6D5 sub esp, 0x10
    Push(c, c.ebx);  // 0076D6D8 push ebx
    c.ebx = 0u;  // 0076D6D9 xor ebx, ebx
    Push(c, c.esi);  // 0076D6DB push esi
    W32(c.esp + 0x8u, c.ebx);  // 0076D6DC mov [esp+0x08], ebx
    W32(c.esp + 0x20u, 0x1u);  // 0076D6E0 mov dword ptr [esp+0x20], 0x01
    W32(c.esp + 0xCu, c.ebx);  // 0076D6E8 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0076D6EC mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0076D6F0 mov [esp+0x14], ebx
    c.ecx = R32(c.esp + 0x30u);  // 0076D6F4 mov ecx, [esp+0x30]
    Push(c, c.ebx);  // 0076D6F8 push ebx
    c.eax = c.esp + 0x10u;  // 0076D6F9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0076D6FD push eax
    Push(c, c.ecx);  // 0076D6FE push ecx
    c.edx = c.esp + 0x38u;  // 0076D6FF lea edx, [esp+0x38]
    Push(c, c.edx);  // 0076D703 push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0076D704 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011F5D0, 0x0076D70E);  // 0076D709 call 0x0011F5D0
    c.esi = R32(c.esp + 0x38u);  // 0076D70E mov esi, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 0076D712 add esp, 0x10
    c.eax = c.esp + 0xCu;  // 0076D715 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0076D719 push eax
    c.ecx = c.esi;  // 0076D71A mov ecx, esi
    W32(c.esi, c.ebx);  // 0076D71C mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 0076D71E mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 0076D721 mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x0076D729);  // 0076D724 call 0x0045C270
    c.eax = R32(c.esp + 0xCu);  // 0076D729 mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x8u, 0x1u);  // 0076D72F mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0076D737 mov byte ptr [esp+0x20], 0x01
    if (ua != ub) {  // 0076D73C jz 0x0076D747
        Push(c, c.eax);  // 0076D73E push eax
        CallAt(c, 0x002F5E10, 0x0076D744);  // 0076D73F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076D744 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 0076D747 lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0076D74B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0076D754);  // 0076D74F call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0076D754 mov ecx, [esp+0x18]
    c.eax = c.esi;  // 0076D758 mov eax, esi
    c.esi = Pop(c);  // 0076D75A pop esi
    c.ebx = Pop(c);  // 0076D75B pop ebx
    W32(c.fs_base, c.ecx);  // 0076D75C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0076D763 add esp, 0x1C
    return Ret(c);  // 0076D766 ret
}

// BroLvl_buchholz_CopyEntArrayB (0076D770): calls Scr_GetEntArray, PtrVector_Assign_PROLOGUE_45C270, 0x76AC60, Scr_Free; sets to 1 the byte +0x28 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_CopyEntArrayB(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0076D770 push 0xFFFFFFFF
    Push(c, 0x3684F1u);  // 0076D772 push 0x3684F1
    c.eax = R32(c.fs_base);  // 0076D777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076D77D push eax
    W32(c.fs_base, c.esp);  // 0076D77E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0076D785 sub esp, 0x0C
    Push(c, c.ebx);  // 0076D788 push ebx
    c.ebx = 0u;  // 0076D789 xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 0076D78B mov [esp+0x18], ebx
    W32(c.esp + 0x4u, c.ebx);  // 0076D78F mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 0076D793 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0076D797 mov [esp+0x0C], ebx
    c.ecx = R32(c.esp + 0x24u);  // 0076D79B mov ecx, [esp+0x24]
    Push(c, c.ebx);  // 0076D79F push ebx
    c.eax = c.esp + 0x8u;  // 0076D7A0 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0076D7A4 push eax
    Push(c, c.ecx);  // 0076D7A5 push ecx
    c.edx = c.esp + 0x2Cu;  // 0076D7A6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0076D7AA push edx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0076D7AB mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011F5D0, 0x0076D7B5);  // 0076D7B0 call 0x0011F5D0
    c.eax = R32(c.esp + 0x38u);  // 0076D7B5 mov eax, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 0076D7B9 add esp, 0x10
    Push(c, c.eax);  // 0076D7BC push eax
    c.esp = c.esp - 0xCu;  // 0076D7BD sub esp, 0x0C
    c.ecx = c.esp;  // 0076D7C0 mov ecx, esp
    c.edx = c.esp + 0x14u;  // 0076D7C2 lea edx, [esp+0x14]
    W32(c.esp + 0x38u, c.esp);  // 0076D7C6 mov [esp+0x38], esp
    Push(c, c.edx);  // 0076D7CA push edx
    W32(c.ecx, c.ebx);  // 0076D7CB mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0076D7CD mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0076D7D0 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0076D7D8);  // 0076D7D3 call 0x0045C270
    CallAt(c, 0x0076AC60, 0x0076D7DD);  // 0076D7D8 call 0x0076AC60
    c.eax = R32(c.esp + 0x14u);  // 0076D7DD mov eax, [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0076D7E1 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0076D7E6 mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 0076D7EA jz 0x0076D7F5
        Push(c, c.eax);  // 0076D7EC push eax
        CallAt(c, 0x002F5E10, 0x0076D7F2);  // 0076D7ED call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076D7F2 add esp, 0x04
    }
    c.ecx = c.esp + 0x20u;  // 0076D7F5 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076D7F9 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076D806);  // 0076D801 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0076D806 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0076D80A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076D811 pop ebx
    c.esp = c.esp + 0x18u;  // 0076D812 add esp, 0x18
    return Ret(c);  // 0076D815 ret
}

// Scr_StartThread_ent_i_f_f_BUCHHOLZ (0076D890): calls BroLvl_buchholz_GetEntArrayCall_1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_i_f_f_BUCHHOLZ(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076D890 push 0xFFFFFFFF
    Push(c, 0x368515u);  // 0076D892 push 0x368515
    c.eax = R32(c.fs_base);  // 0076D897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076D89D push eax
    W32(c.fs_base, c.esp);  // 0076D89E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0076D8A5 push ecx
    Push(c, c.ecx);  // 0076D8A6 push ecx
    c.eax = c.esp + 0x18u;  // 0076D8A7 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0076D8AB mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0076D8AD mov [esp+0x04], esp
    Push(c, c.eax);  // 0076D8B1 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0076D8B2 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0076D8BF);  // 0076D8BA call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 0076D8BF lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0076D8C3 push ecx
    CallAt(c, 0x00764E40, 0x0076D8C9);  // 0076D8C4 call 0x00764E40
    Push(c, 0x18u);  // 0076D8C9 push 0x18
    CallAt(c, R32(0x922928u), 0x0076D8D1);  // 0076D8CB call [0x00922928]
    c.ecx = R32(c.esp + 0xCu);  // 0076D8D1 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0076D8D5 add esp, 0x0C
    if (c.eax != 0) {  // 0076D8DA jz 0x0076D905
        c.edx = R32(c.esp + 0x18u);  // 0076D8DC mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A04u);  // 0076D8E0 mov dword ptr [eax], 0x7F4A04
        W32(c.eax + 0x4u, 0x76B0F0u);  // 0076D8E6 mov dword ptr [eax+0x04], 0x76B0F0
        W32(c.eax + 0x8u, c.ecx);  // 0076D8ED mov [eax+0x08], ecx
        W32(c.eax + 0xCu, 0xFFFFFFFFu);  // 0076D8F0 mov dword ptr [eax+0x0C], 0xFFFFFFFF
        W32(c.eax + 0x10u, c.edx);  // 0076D8F7 mov [eax+0x10], edx
        c.edx = R32(0x922EA4u);  // 0076D8FA mov edx, [0x00922EA4]
        W32(c.eax + 0x14u, c.edx);  // 0076D900 mov [eax+0x14], edx
        goto loc_0076D907;  // 0076D903 jmp 0x0076D907
    }
    c.eax = 0u;  // 0076D905 xor eax, eax
loc_0076D907:
    Push(c, 0x0u);  // 0076D907 push 0x00
    Push(c, c.eax);  // 0076D909 push eax
    Push(c, c.ecx);  // 0076D90A push ecx
    Push(c, 0x0u);  // 0076D90B push 0x00
    Push(c, 0x0u);  // 0076D90D push 0x00
    Push(c, 0x0u);  // 0076D90F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076D917);  // 0076D911 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0076D917 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0076D91A lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0076D91E mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076D92B);  // 0076D926 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0076D92B mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0076D92F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0076D936 add esp, 0x10
    return Ret(c);  // 0076D939 ret
}

// Scr_StartThread_ent_i_f_f_BUCHHOLZ_2 (0076D940): calls BroLvl_buchholz_GetEntArrayCall_1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_i_f_f_BUCHHOLZ_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076D940 push 0xFFFFFFFF
    Push(c, 0x368527u);  // 0076D942 push 0x368527
    c.eax = R32(c.fs_base);  // 0076D947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076D94D push eax
    W32(c.fs_base, c.esp);  // 0076D94E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0076D955 push ecx
    Push(c, c.ecx);  // 0076D956 push ecx
    c.eax = c.esp + 0x18u;  // 0076D957 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0076D95B mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0076D95D mov [esp+0x04], esp
    Push(c, c.eax);  // 0076D961 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0076D962 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0076D96F);  // 0076D96A call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 0076D96F lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0076D973 push ecx
    CallAt(c, 0x00764E40, 0x0076D979);  // 0076D974 call 0x00764E40
    Push(c, 0x18u);  // 0076D979 push 0x18
    CallAt(c, R32(0x922928u), 0x0076D981);  // 0076D97B call [0x00922928]
    c.ecx = R32(c.esp + 0xCu);  // 0076D981 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0076D985 add esp, 0x0C
    if (c.eax != 0) {  // 0076D98A jz 0x0076D9B5
        c.edx = R32(c.esp + 0x18u);  // 0076D98C mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A04u);  // 0076D990 mov dword ptr [eax], 0x7F4A04
        W32(c.eax + 0x4u, 0x76B0F0u);  // 0076D996 mov dword ptr [eax+0x04], 0x76B0F0
        W32(c.eax + 0x8u, c.ecx);  // 0076D99D mov [eax+0x08], ecx
        W32(c.eax + 0xCu, 0x1u);  // 0076D9A0 mov dword ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.edx);  // 0076D9A7 mov [eax+0x10], edx
        c.edx = R32(0x922EA4u);  // 0076D9AA mov edx, [0x00922EA4]
        W32(c.eax + 0x14u, c.edx);  // 0076D9B0 mov [eax+0x14], edx
        goto loc_0076D9B7;  // 0076D9B3 jmp 0x0076D9B7
    }
    c.eax = 0u;  // 0076D9B5 xor eax, eax
loc_0076D9B7:
    Push(c, 0x0u);  // 0076D9B7 push 0x00
    Push(c, c.eax);  // 0076D9B9 push eax
    Push(c, c.ecx);  // 0076D9BA push ecx
    Push(c, 0x0u);  // 0076D9BB push 0x00
    Push(c, 0x0u);  // 0076D9BD push 0x00
    Push(c, 0x0u);  // 0076D9BF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076D9C7);  // 0076D9C1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0076D9C7 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0076D9CA lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0076D9CE mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076D9DB);  // 0076D9D6 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0076D9DB mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0076D9DF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0076D9E6 add esp, 0x10
    return Ret(c);  // 0076D9E9 ret
}

// Scr_StartThread_ent_i_f_f_BUCHHOLZ_3 (0076D9F0): calls BroLvl_buchholz_GetEntArrayCall_1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_i_f_f_BUCHHOLZ_3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076D9F0 push 0xFFFFFFFF
    Push(c, 0x368539u);  // 0076D9F2 push 0x368539
    c.eax = R32(c.fs_base);  // 0076D9F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076D9FD push eax
    W32(c.fs_base, c.esp);  // 0076D9FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0076DA05 push ecx
    Push(c, c.ecx);  // 0076DA06 push ecx
    c.eax = c.esp + 0x18u;  // 0076DA07 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0076DA0B mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0076DA0D mov [esp+0x04], esp
    Push(c, c.eax);  // 0076DA11 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0076DA12 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0076DA1F);  // 0076DA1A call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 0076DA1F lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0076DA23 push ecx
    CallAt(c, 0x00764E40, 0x0076DA29);  // 0076DA24 call 0x00764E40
    Push(c, 0x18u);  // 0076DA29 push 0x18
    CallAt(c, R32(0x922928u), 0x0076DA31);  // 0076DA2B call [0x00922928]
    c.ecx = R32(c.esp + 0xCu);  // 0076DA31 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0076DA35 add esp, 0x0C
    if (c.eax != 0) {  // 0076DA3A jz 0x0076DA63
        c.edx = R32(c.esp + 0x18u);  // 0076DA3C mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A04u);  // 0076DA40 mov dword ptr [eax], 0x7F4A04
        W32(c.eax + 0x4u, 0x76B0F0u);  // 0076DA46 mov dword ptr [eax+0x04], 0x76B0F0
        W32(c.eax + 0x8u, c.ecx);  // 0076DA4D mov [eax+0x08], ecx
        W32(c.eax + 0x10u, c.edx);  // 0076DA50 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0076DA53 mov edx, [esp+0x1C]
        W32(c.eax + 0xCu, 0xFFFFFFFFu);  // 0076DA57 mov dword ptr [eax+0x0C], 0xFFFFFFFF
        W32(c.eax + 0x14u, c.edx);  // 0076DA5E mov [eax+0x14], edx
        goto loc_0076DA65;  // 0076DA61 jmp 0x0076DA65
    }
    c.eax = 0u;  // 0076DA63 xor eax, eax
loc_0076DA65:
    Push(c, 0x0u);  // 0076DA65 push 0x00
    Push(c, c.eax);  // 0076DA67 push eax
    Push(c, c.ecx);  // 0076DA68 push ecx
    Push(c, 0x0u);  // 0076DA69 push 0x00
    Push(c, 0x0u);  // 0076DA6B push 0x00
    Push(c, 0x0u);  // 0076DA6D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076DA75);  // 0076DA6F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0076DA75 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0076DA78 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0076DA7C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076DA89);  // 0076DA84 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0076DA89 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0076DA8D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0076DA94 add esp, 0x10
    return Ret(c);  // 0076DA97 ret
}

// Scr_StartThread_ent_i_f_f_BUCHHOLZ_4 (0076DAA0): calls BroLvl_buchholz_GetEntArrayCall_1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_i_f_f_BUCHHOLZ_4(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076DAA0 push 0xFFFFFFFF
    Push(c, 0x36854Bu);  // 0076DAA2 push 0x36854B
    c.eax = R32(c.fs_base);  // 0076DAA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076DAAD push eax
    W32(c.fs_base, c.esp);  // 0076DAAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0076DAB5 push ecx
    Push(c, c.ecx);  // 0076DAB6 push ecx
    c.eax = c.esp + 0x18u;  // 0076DAB7 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0076DABB mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0076DABD mov [esp+0x04], esp
    Push(c, c.eax);  // 0076DAC1 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0076DAC2 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0076DACF);  // 0076DACA call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 0076DACF lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0076DAD3 push ecx
    CallAt(c, 0x00764E40, 0x0076DAD9);  // 0076DAD4 call 0x00764E40
    Push(c, 0x18u);  // 0076DAD9 push 0x18
    CallAt(c, R32(0x922928u), 0x0076DAE1);  // 0076DADB call [0x00922928]
    c.ecx = R32(c.esp + 0xCu);  // 0076DAE1 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0076DAE5 add esp, 0x0C
    if (c.eax != 0) {  // 0076DAEA jz 0x0076DB13
        c.edx = R32(c.esp + 0x18u);  // 0076DAEC mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A04u);  // 0076DAF0 mov dword ptr [eax], 0x7F4A04
        W32(c.eax + 0x4u, 0x76B0F0u);  // 0076DAF6 mov dword ptr [eax+0x04], 0x76B0F0
        W32(c.eax + 0x8u, c.ecx);  // 0076DAFD mov [eax+0x08], ecx
        W32(c.eax + 0x10u, c.edx);  // 0076DB00 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0076DB03 mov edx, [esp+0x1C]
        W32(c.eax + 0xCu, 0x1u);  // 0076DB07 mov dword ptr [eax+0x0C], 0x01
        W32(c.eax + 0x14u, c.edx);  // 0076DB0E mov [eax+0x14], edx
        goto loc_0076DB15;  // 0076DB11 jmp 0x0076DB15
    }
    c.eax = 0u;  // 0076DB13 xor eax, eax
loc_0076DB15:
    Push(c, 0x0u);  // 0076DB15 push 0x00
    Push(c, c.eax);  // 0076DB17 push eax
    Push(c, c.ecx);  // 0076DB18 push ecx
    Push(c, 0x0u);  // 0076DB19 push 0x00
    Push(c, 0x0u);  // 0076DB1B push 0x00
    Push(c, 0x0u);  // 0076DB1D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076DB25);  // 0076DB1F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0076DB25 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0076DB28 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0076DB2C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076DB39);  // 0076DB34 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0076DB39 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0076DB3D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0076DB44 add esp, 0x10
    return Ret(c);  // 0076DB47 ret
}

// BroLvl_buchholz_SpawnedEntsLoop (0076DCC0): calls BroLvl_buchholz_GetSpawnedEnts, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Free; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_SpawnedEntsLoop(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0076DCC0 push 0xFFFFFFFF
    Push(c, 0x368565u);  // 0076DCC2 push 0x368565
    c.eax = R32(c.fs_base);  // 0076DCC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076DCCD push eax
    W32(c.fs_base, c.esp);  // 0076DCCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0076DCD5 sub esp, 0x10
    Push(c, c.esi);  // 0076DCD8 push esi
    Push(c, c.edi);  // 0076DCD9 push edi
    Push(c, c.ecx);  // 0076DCDA push ecx
    c.eax = c.esp + 0x2Cu;  // 0076DCDB lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 0076DCDF mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0076DCE1 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0076DCE5 push eax
    W32(c.esp + 0x28u, 0x0u);  // 0076DCE6 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5E0, 0x0076DCF3);  // 0076DCEE call 0x0011D5E0
    c.ecx = c.esp + 0x10u;  // 0076DCF3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0076DCF7 push ecx
    CallAt(c, 0x0076B780, 0x0076DCFD);  // 0076DCF8 call 0x0076B780
    c.esp = c.esp + 0x8u;  // 0076DCFD add esp, 0x08
    c.ecx = R32(c.esp + 0x14u);  // 0076DD00 mov ecx, [esp+0x14]
    c.eax = 0u;  // 0076DD04 xor eax, eax
    c.esi = 0u;  // 0076DD06 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0076DD0A setnle al
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0076DD0D mov byte ptr [esp+0x20], 0x01
    if (c.eax == 0) goto loc_0076DD85;  // 0076DD14 jz 0x0076DD85
loc_0076DD16:
    if (c.esi >= c.ecx) {  // 0076DD18 jb 0x0076DD2B
        c.eax = c.esi + 0x1u;  // 0076DD1A lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0076DD1D lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0076DD20 push ecx
        Push(c, c.eax);  // 0076DD21 push eax
        c.ecx = c.esp + 0x14u;  // 0076DD22 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x0076DD2B);  // 0076DD26 call 0x00015A90
    }
    c.edx = R32(c.esp + 0xCu);  // 0076DD2B mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 0076DD2F lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0076DD32 mov eax, [eax]
    Push(c, c.eax);  // 0076DD34 push eax
    CallAt(c, 0x0011DB20, 0x0076DD3A);  // 0076DD35 call 0x0011DB20
    c.edi = c.eax;  // 0076DD3A mov edi, eax
    c.esp = c.esp + 0x4u;  // 0076DD3C add esp, 0x04
    if (c.edi == 0) {  // 0076DD41 jnz 0x0076DD48
        c.edi = 0x922E94u;  // 0076DD43 mov edi, 0x922E94
    }
    Push(c, 0xF0525EDu);  // 0076DD48 push 0xF0525ED
    c.ecx = c.edi;  // 0076DD4D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0076DD54);  // 0076DD4F call 0x0011DB70
    if (c.eax == 0) {  // 0076DD56 jnz 0x0076DD72
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0076DD58 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 0076DD5D mov byte ptr [esp+0x08], al
        c.ecx = R32(c.esp + 0x8u);  // 0076DD61 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 0076DD65 push ecx
        Push(c, 0xF0525EDu);  // 0076DD66 push 0xF0525ED
        c.ecx = c.edi;  // 0076DD6B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0076DD72);  // 0076DD6D call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0076DD72 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x14u);  // 0076DD75 mov ecx, [esp+0x14]
    c.esi = c.esi + 1u;  // 0076DD79 inc esi
    c.eax = 0u;  // 0076DD7A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0076DD7E setl al
    if (c.eax != 0) goto loc_0076DD16;  // 0076DD83 jnz 0x0076DD16
loc_0076DD85:
    c.eax = R32(c.esp + 0xCu);  // 0076DD85 mov eax, [esp+0x0C]
    ua = c.eax;
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0076DD8B mov byte ptr [esp+0x20], 0x00
    if (ua != 0) {  // 0076DD90 jz 0x0076DD9B
        Push(c, c.eax);  // 0076DD92 push eax
        CallAt(c, 0x002F5E10, 0x0076DD98);  // 0076DD93 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076DD98 add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 0076DD9B lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0076DD9F mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076DDAC);  // 0076DDA7 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0076DDAC mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0076DDB0 pop edi
    W32(c.fs_base, c.ecx);  // 0076DDB1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076DDB8 pop esi
    c.esp = c.esp + 0x1Cu;  // 0076DDB9 add esp, 0x1C
    return Ret(c);  // 0076DDBC ret
}

// BroLvl_buchholz_DroneArrayThreads (0076E280): calls DynArray_Resize, Scr_StartThread_ent_arrent_str_i_f_f_b_BUCHHOLZ, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_DroneArrayThreads(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076E280 push 0xFFFFFFFF
    Push(c, 0x3685B1u);  // 0076E282 push 0x3685B1
    c.eax = R32(c.fs_base);  // 0076E287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076E28D push eax
    W32(c.fs_base, c.esp);  // 0076E28E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0076E295 sub esp, 0x18
    Push(c, c.esi);  // 0076E298 push esi
    Push(c, c.edi);  // 0076E299 push edi
    c.edi = 0u;  // 0076E29A xor edi, edi
    W32(c.esp + 0x14u, c.edi);  // 0076E29C mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 0076E2A0 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 0076E2A4 mov [esp+0x1C], edi
    Push(c, 0x4u);  // 0076E2A8 push 0x04
    Push(c, 0x1u);  // 0076E2AA push 0x01
    c.ecx = c.esp + 0x1Cu;  // 0076E2AC lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.edi);  // 0076E2B0 mov [esp+0x30], edi
    CallAt(c, 0x00015A90, 0x0076E2B9);  // 0076E2B4 call 0x00015A90
    c.eax = R32(0x922078u);  // 0076E2B9 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x870u);  // 0076E2BE mov ecx, [eax+0x870]
    c.esi = R32(c.esp + 0x14u);  // 0076E2C4 mov esi, [esp+0x14]
    W32(c.esi, c.ecx);  // 0076E2C8 mov [esi], ecx
    c.eax = R32(0x922078u);  // 0076E2CA mov eax, [0x00922078]
    if (c.eax != c.edi) {  // 0076E2D1 jz 0x0076E2D8
        c.ecx = c.eax + 0x4u;  // 0076E2D3 lea ecx, [eax+0x04]
        goto loc_0076E2DA;  // 0076E2D6 jmp 0x0076E2DA
    }
    c.ecx = 0u;  // 0076E2D8 xor ecx, ecx
loc_0076E2DA:
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0076E2DA mov dl, byte ptr [0x00922ED0]
    c.eax = c.esp + 0xBu;  // 0076E2E0 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 0076E2E4 push eax
    Push(c, 0x922E84u);  // 0076E2E5 push 0x922E84
    Push(c, 0x922EA0u);  // 0076E2EA push 0x922EA0
    Push(c, 0x922E90u);  // 0076E2EF push 0x922E90
    W8(c.esp + 0x1Bu, uint8_t((c.edx & 0xFF)));  // 0076E2F4 mov byte ptr [esp+0x1B], dl
    c.edx = c.esp + 0x1Cu;  // 0076E2F8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0076E2FC push edx
    c.eax = c.esp + 0x28u;  // 0076E2FD lea eax, [esp+0x28]
    Push(c, c.eax);  // 0076E301 push eax
    Push(c, c.ecx);  // 0076E302 push ecx
    c.ecx = R32(c.ecx);  // 0076E303 mov ecx, [ecx]
    c.eax = c.esp;  // 0076E305 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0076E307 mov [esp+0x2C], esp
    Push(c, 0x767770u);  // 0076E30B push 0x767770
    Push(c, c.edi);  // 0076E310 push edi
    Push(c, c.edi);  // 0076E311 push edi
    Push(c, c.edi);  // 0076E312 push edi
    Push(c, c.edi);  // 0076E313 push edi
    W32(c.esp + 0x3Cu, 0xAF3E289Au);  // 0076E314 mov dword ptr [esp+0x3C], 0xAF3E289A
    W32(c.eax, c.ecx);  // 0076E31C mov [eax], ecx
    CallAt(c, 0x0078B6D0, 0x0076E323);  // 0076E31E call 0x0078B6D0
    Push(c, c.esi);  // 0076E323 push esi
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0076E324 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x0076E331);  // 0076E32C call 0x002F5E10
    c.ecx = R32(c.esp + 0x54u);  // 0076E331 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x34u;  // 0076E335 add esp, 0x34
    c.edi = Pop(c);  // 0076E338 pop edi
    W32(c.fs_base, c.ecx);  // 0076E339 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076E340 pop esi
    c.esp = c.esp + 0x24u;  // 0076E341 add esp, 0x24
    return Ret(c);  // 0076E344 ret
}

// BroLvl_buchholz_TurretTagRandom (0076F100): calls the script interface's Scr_RandomIntRange, ScrIface_Jump9E8 ("tag_turret"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetTagOrigin, the script interface's GScr_LocationalTraceSurface; sets to 1 the byte +0x6C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_TurretTagRandom(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 0076F100 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076F106 push 0xFFFFFFFF
    Push(c, 0x36866Cu);  // 0076F108 push 0x36866C
    Push(c, c.eax);  // 0076F10D push eax
    W32(c.fs_base, c.esp);  // 0076F10E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0076F115 sub esp, 0x58
    Push(c, c.esi);  // 0076F118 push esi
    Push(c, c.edi);  // 0076F119 push edi
    Push(c, 0x64u);  // 0076F11A push 0x64
    Push(c, 0x0u);  // 0076F11C push 0x00
    CallAt(c, R32(0x922234u), 0x0076F124);  // 0076F11E call [0x00922234]
    c.esp = c.esp + 0x8u;  // 0076F124 add esp, 0x08
    if (int32_t(c.eax) > int32_t(0x1Eu)) {  // 0076F12A jle 0x0076F2BB
        LoadSS(c, 0, R32(0x922EB8u));  // 0076F130 movss xmm0, dword ptr [0x00922EB8]
        Push(c, 0x0u);  // 0076F138 push 0x00
        c.ecx = c.esp + 0x60u;  // 0076F13A lea ecx, [esp+0x60]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0076F13E movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0076F144 movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0076F14A movss [esp+0x4C], xmm0
        W32(c.esp + 0x50u, 0x0u);  // 0076F150 mov dword ptr [esp+0x50], 0x00
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0076F158 movss [esp+0x54], xmm0
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0076F15E movss [esp+0x58], xmm0
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0076F164 movss [esp+0x5C], xmm0
        CallAt(c, 0x0011D5D0, 0x0076F16F);  // 0076F16A call 0x0011D5D0
        Push(c, 0x838A48u);  // 0076F16F push 0x838A48
        c.ecx = c.esp + 0xCu;  // 0076F174 lea ecx, [esp+0x0C]
        W32(c.esp + 0x6Cu, 0x0u);  // 0076F178 mov dword ptr [esp+0x6C], 0x00
        CallAt(c, 0x0011EB50, 0x0076F185);  // 0076F180 call 0x0011EB50
        c.edi = R32(c.esp + 0x74u);  // 0076F185 mov edi, [esp+0x74]
        Push(c, c.edi);  // 0076F189 push edi
        W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 0076F18A mov byte ptr [esp+0x6C], 0x01
        CallAt(c, 0x0011DB20, 0x0076F194);  // 0076F18F call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0076F194 add esp, 0x04
        if (c.eax == 0) {  // 0076F199 jnz 0x0076F1A0
            c.eax = 0x922E94u;  // 0076F19B mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 0076F1A0 push 0xB527D7F6
        c.ecx = c.eax;  // 0076F1A5 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0076F1AC);  // 0076F1A7 call 0x0045CD50
        c.esi = c.eax;  // 0076F1AC mov esi, eax
        c.eax = R32(c.esi + 0x8u);  // 0076F1AE mov eax, [esi+0x08]
        if (int32_t(c.eax) == 0) {  // 0076F1B3 jnbe 0x0076F1C0
            Push(c, 0x4u);  // 0076F1B5 push 0x04
            Push(c, 0x1u);  // 0076F1B7 push 0x01
            c.ecx = c.esi;  // 0076F1B9 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0076F1C0);  // 0076F1BB call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0076F1C0 mov esi, [esi]
        c.eax = R32(c.esi);  // 0076F1C2 mov eax, [esi]
        Push(c, c.eax);  // 0076F1C4 push eax
        c.ecx = c.esp + 0x34u;  // 0076F1C5 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0076F1C9 push ecx
        CallAt(c, R32(0x922B20u), 0x0076F1D0);  // 0076F1CA call [0x00922B20]
        c.edx = R32(c.eax);  // 0076F1D0 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0076F1D2 mov ecx, [eax+0x04]
        W32(c.esp + 0x14u, c.edx);  // 0076F1D5 mov [esp+0x14], edx
        c.edx = R32(c.eax + 0x8u);  // 0076F1D9 mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x14u));  // 0076F1DC movss xmm2, dword ptr [esp+0x14]
        W32(c.esp + 0x18u, c.ecx);  // 0076F1E2 mov [esp+0x18], ecx
        LoadSS(c, 1, R32(c.esp + 0x18u));  // 0076F1E6 movss xmm1, dword ptr [esp+0x18]
        c.eax = c.esp + 0x10u;  // 0076F1EC lea eax, [esp+0x10]
        W32(c.esp + 0x1Cu, c.edx);  // 0076F1F0 mov [esp+0x1C], edx
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0076F1F4 movss xmm0, dword ptr [esp+0x1C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC30u));  // 0076F1FA addss xmm0, [0x0083EC30]
        Push(c, c.eax);  // 0076F202 push eax
        c.ecx = c.esp + 0x18u;  // 0076F203 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0076F207 push ecx
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0076F208 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0076F20E movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edi);  // 0076F216 push edi
        W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0076F217 movss [esp+0x2C], xmm2
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0076F21D movss [esp+0x30], xmm1
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0076F223 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0076F229 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0076F22F movss [esp+0x28], xmm0
        CallAt(c, R32(0x92261Cu), 0x0076F23B);  // 0076F235 call [0x0092261C]
        c.edx = R32(c.esp + 0x20u);  // 0076F23B mov edx, [esp+0x20]
        c.eax = R32(c.esp + 0x24u);  // 0076F23F mov eax, [esp+0x24]
        c.ecx = R32(c.esp + 0x28u);  // 0076F243 mov ecx, [esp+0x28]
        Push(c, c.edi);  // 0076F247 push edi
        W32(c.esp + 0x3Cu, c.edx);  // 0076F248 mov [esp+0x3C], edx
        Push(c, 0x0u);  // 0076F24C push 0x00
        c.edx = c.esp + 0x34u;  // 0076F24E lea edx, [esp+0x34]
        W32(c.esp + 0x44u, c.eax);  // 0076F252 mov [esp+0x44], eax
        Push(c, c.edx);  // 0076F256 push edx
        c.eax = c.esp + 0x44u;  // 0076F257 lea eax, [esp+0x44]
        W32(c.esp + 0x4Cu, c.ecx);  // 0076F25B mov [esp+0x4C], ecx
        Push(c, c.eax);  // 0076F25F push eax
        c.ecx = c.esp + 0x60u;  // 0076F260 lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 0076F264 push ecx
        CallAt(c, R32(0x922414u), 0x0076F26B);  // 0076F265 call [0x00922414]
        c.esp = c.esp + 0x28u;  // 0076F26B add esp, 0x28
        c.ecx = c.esp + 0x8u;  // 0076F26E lea ecx, [esp+0x08]
        W8(c.esp + 0x68u, uint8_t(0x0u));  // 0076F272 mov byte ptr [esp+0x68], 0x00
        CallAt(c, 0x0011D640, 0x0076F27C);  // 0076F277 call 0x0011D640
        LoadSS(c, 0, R32(0x83EC18u));  // 0076F27C movss xmm0, dword ptr [0x0083EC18]
        fa = c.xmm[0].f[0]; fb = F(c.esp + 0x3Cu);
        c.ecx = c.esp + 0x5Cu;  // 0076F289 lea ecx, [esp+0x5C]
        W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 0076F28D mov dword ptr [esp+0x68], 0xFFFFFFFF
        if (fa > fb) {  // 0076F295 jbe 0x0076F2B6
            c.esi = R32(c.esp + 0x70u);  // 0076F297 mov esi, [esp+0x70]
            W8(c.esi, uint8_t(0x0u));  // 0076F29B mov byte ptr [esi], 0x00
            CallAt(c, 0x0011D640, 0x0076F2A3);  // 0076F29E call 0x0011D640
            c.eax = c.esi;  // 0076F2A3 mov eax, esi
            c.ecx = R32(c.esp + 0x60u);  // 0076F2A5 mov ecx, [esp+0x60]
            W32(c.fs_base, c.ecx);  // 0076F2A9 mov fs:[0x00000000], ecx
            c.edi = Pop(c);  // 0076F2B0 pop edi
            c.esi = Pop(c);  // 0076F2B1 pop esi
            c.esp = c.esp + 0x64u;  // 0076F2B2 add esp, 0x64
            return Ret(c);  // 0076F2B5 ret
        }
        CallAt(c, 0x0011D640, 0x0076F2BB);  // 0076F2B6 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x70u);  // 0076F2BB mov eax, [esp+0x70]
    c.ecx = R32(c.esp + 0x60u);  // 0076F2BF mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 0076F2C3 pop edi
    W8(c.eax, uint8_t(0x1u));  // 0076F2C4 mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 0076F2C7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076F2CE pop esi
    c.esp = c.esp + 0x64u;  // 0076F2CF add esp, 0x64
    return Ret(c);  // 0076F2D2 ret
}

// BroLvl_buchholz_AlliesKeyCheck (0076F310): calls ScrField_B527D7F6_IsDefined_BUCHHOLZ, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsAlive, ScrField_IsSet_484FD687, ScrField_Default_484FD687, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, ScrField_script_team ("allies"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorNormalize, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorNormalize
void BroLvl_buchholz_AlliesKeyCheck(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x50u;  // 0076F310 sub esp, 0x50
    Push(c, c.ebx);  // 0076F313 push ebx
    Push(c, c.esi);  // 0076F314 push esi
    c.esi = R32(c.esp + 0x64u);  // 0076F315 mov esi, [esp+0x64]
    Push(c, c.edi);  // 0076F319 push edi
    Push(c, c.esi);  // 0076F31A push esi
    CallAt(c, R32(0x922214u), 0x0076F321);  // 0076F31B call [0x00922214]
    c.edi = R32(c.esp + 0x68u);  // 0076F321 mov edi, [esp+0x68]
    c.esp = c.esp + 0x4u;  // 0076F325 add esp, 0x04
    if (c.eax == 0) {  // 0076F32A jnz 0x0076F3A1
        Push(c, c.ecx);  // 0076F32C push ecx
        c.eax = c.esp;  // 0076F32D mov eax, esp
        c.esi = c.esp + 0x13u;  // 0076F32F lea esi, [esp+0x13]
        W32(c.eax, c.edi);  // 0076F333 mov [eax], edi
        CallAt(c, 0x0076DC50, 0x0076F33A);  // 0076F335 call 0x0076DC50
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076F33A mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 0076F33C add esp, 0x04
        if ((c.ecx & 0xFF) == 0) goto loc_0076F61C;  // 0076F341 jz 0x0076F61C
        Push(c, c.edi);  // 0076F347 push edi
        CallAt(c, 0x0011DB20, 0x0076F34D);  // 0076F348 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0076F34D add esp, 0x04
        if (c.eax == 0) {  // 0076F352 jnz 0x0076F359
            c.eax = 0x922E94u;  // 0076F354 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 0076F359 push 0xB527D7F6
        c.ecx = c.eax;  // 0076F35E mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0076F365);  // 0076F360 call 0x0045CD50
        c.esi = c.eax;  // 0076F365 mov esi, eax
        c.eax = R32(c.esi + 0x8u);  // 0076F367 mov eax, [esi+0x08]
        if (int32_t(c.eax) == 0) {  // 0076F36C jnbe 0x0076F379
            Push(c, 0x4u);  // 0076F36E push 0x04
            Push(c, 0x1u);  // 0076F370 push 0x01
            c.ecx = c.esi;  // 0076F372 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0076F379);  // 0076F374 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0076F379 mov esi, [esi]
        c.esi = R32(c.esi);  // 0076F37B mov esi, [esi]
        Push(c, c.esi);  // 0076F37D push esi
        CallAt(c, R32(0x922214u), 0x0076F384);  // 0076F37E call [0x00922214]
        c.esp = c.esp + 0x4u;  // 0076F384 add esp, 0x04
        if (c.eax == 0) goto loc_0076F61C;  // 0076F389 jz 0x0076F61C
        Push(c, c.esi);  // 0076F38F push esi
        CallAt(c, R32(0x922210u), 0x0076F396);  // 0076F390 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 0076F396 add esp, 0x04
        if (c.eax == 0) goto loc_0076F61C;  // 0076F39B jz 0x0076F61C
    }
    Push(c, c.ecx);  // 0076F3A1 push ecx
    c.eax = c.esp;  // 0076F3A2 mov eax, esp
    W32(c.eax, c.edi);  // 0076F3A4 mov [eax], edi
    c.eax = c.esp + 0x13u;  // 0076F3A6 lea eax, [esp+0x13]
    Push(c, c.eax);  // 0076F3AA push eax
    CallAt(c, 0x0012AB00, 0x0076F3B0);  // 0076F3AB call 0x0012AB00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076F3B0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0076F3B2 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0076F44C;  // 0076F3B7 jz 0x0076F44C
    Push(c, c.ecx);  // 0076F3BD push ecx
    c.eax = c.esp;  // 0076F3BE mov eax, esp
    W32(c.eax, c.edi);  // 0076F3C0 mov [eax], edi
    CallAt(c, 0x0012AAC0, 0x0076F3C7);  // 0076F3C2 call 0x0012AAC0
    c.ecx = c.esp + 0x3Cu;  // 0076F3C7 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 0076F3CB push edi
    Push(c, c.ecx);  // 0076F3CC push ecx
    c.ebx = c.eax;  // 0076F3CD mov ebx, eax
    CallAt(c, R32(0x922B20u), 0x0076F3D5);  // 0076F3CF call [0x00922B20]
    c.edx = R32(c.eax);  // 0076F3D5 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0076F3D7 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0076F3DB mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0076F3DE mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0076F3E2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x20u;  // 0076F3E5 lea eax, [esp+0x20]
    Push(c, c.esi);  // 0076F3E9 push esi
    Push(c, c.eax);  // 0076F3EA push eax
    W32(c.esp + 0x48u, c.edx);  // 0076F3EB mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x0076F3F5);  // 0076F3EF call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076F3F5 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0076F3F7 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076F3FB mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0076F3FE mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0076F402 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 0076F405 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0076F409 push ecx
    c.edx = c.esp + 0x38u;  // 0076F40A lea edx, [esp+0x38]
    Push(c, c.edx);  // 0076F40E push edx
    W32(c.esp + 0x44u, c.eax);  // 0076F40F mov [esp+0x44], eax
    CallAt(c, R32(0x922268u), 0x0076F419);  // 0076F413 call [0x00922268]
    c.eax = R32(c.ebx);  // 0076F419 mov eax, [ebx]
    W32(c.esp + 0x2Cu, c.eax);  // 0076F41B mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0076F41F fild [esp+0x2C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0076F423 fxch st1
    c.esp = c.esp + 0x1Cu;  // 0076F425 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0076F428 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0076F42A fstp st0
    if (da > db) {  // 0076F42C jbe 0x0076F435
        c.eax = 0x1u;  // 0076F42E mov eax, 0x01
        goto loc_0076F437;  // 0076F433 jmp 0x0076F437
    }
    c.eax = 0u;  // 0076F435 xor eax, eax
loc_0076F437:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0076F437 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0076F442 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0076F61C;  // 0076F446 jp 0x0076F61C
loc_0076F44C:
    Push(c, 0x832084u);  // 0076F44C push 0x832084
    Push(c, c.ecx);  // 0076F451 push ecx
    c.eax = c.esp;  // 0076F452 mov eax, esp
    W32(c.eax, c.edi);  // 0076F454 mov [eax], edi
    CallAt(c, 0x001925B0, 0x0076F45B);  // 0076F456 call 0x001925B0
    c.esp = c.esp + 0x4u;  // 0076F45B add esp, 0x04
    Push(c, c.eax);  // 0076F45E push eax
    CallAt(c, 0x0011D7C0, 0x0076F464);  // 0076F45F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0076F464 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0076F62A;  // 0076F469 jz 0x0076F62A
    c.ecx = c.esp + 0x38u;  // 0076F46F lea ecx, [esp+0x38]
    Push(c, c.edi);  // 0076F473 push edi
    Push(c, c.ecx);  // 0076F474 push ecx
    CallAt(c, R32(0x922B20u), 0x0076F47B);  // 0076F475 call [0x00922B20]
    c.edx = R32(c.eax);  // 0076F47B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0076F47D mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0076F480 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 0076F484 mov edx, [eax+0x08]
    c.eax = R32(0x92208Cu);  // 0076F487 mov eax, [0x0092208C]
    W32(c.esp + 0x2Cu, c.ecx);  // 0076F48C mov [esp+0x2C], ecx
    Push(c, c.eax);  // 0076F490 push eax
    c.ecx = c.esp + 0x50u;  // 0076F491 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0076F495 push ecx
    W32(c.esp + 0x38u, c.edx);  // 0076F496 mov [esp+0x38], edx
    CallAt(c, R32(0x922B20u), 0x0076F4A0);  // 0076F49A call [0x00922B20]
    c.edx = R32(c.eax);  // 0076F4A0 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0076F4A2 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0076F4A5 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 0076F4A9 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0076F4AC movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 0076F4B2 subss xmm0, [esp+0x30]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0076F4B8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.ecx);  // 0076F4BE mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0076F4C2 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 0076F4C8 subss xmm0, [esp+0x34]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0076F4CE movss [esp+0x40], xmm0
    W32(c.esp + 0x2Cu, c.edx);  // 0076F4D4 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0076F4D8 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 0076F4DE subss xmm0, [esp+0x38]
    c.eax = c.esp + 0x3Cu;  // 0076F4E4 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0076F4E8 push eax
    c.ecx = c.esp + 0x28u;  // 0076F4E9 lea ecx, [esp+0x28]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0076F4ED movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0076F4F3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0076F4FB push ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0076F4FC movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0076F502 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0076F508 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922280u), 0x0076F514);  // 0076F50E call [0x00922280]
    c.edx = R32(c.esp + 0x2Cu);  // 0076F514 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 0076F518 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 0076F51C mov ecx, [esp+0x34]
    W32(c.esp + 0x44u, c.edx);  // 0076F520 mov [esp+0x44], edx
    c.edx = c.esp + 0x5Cu;  // 0076F524 lea edx, [esp+0x5C]
    Push(c, c.edi);  // 0076F528 push edi
    Push(c, c.edx);  // 0076F529 push edx
    W32(c.esp + 0x50u, c.eax);  // 0076F52A mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.ecx);  // 0076F52E mov [esp+0x54], ecx
    CallAt(c, R32(0x922B20u), 0x0076F538);  // 0076F532 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076F538 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0076F53A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0076F53D mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 0076F540 mov [esp+0x34], ecx
    c.ecx = c.esp + 0x70u;  // 0076F544 lea ecx, [esp+0x70]
    Push(c, c.esi);  // 0076F548 push esi
    Push(c, c.ecx);  // 0076F549 push ecx
    W32(c.esp + 0x40u, c.edx);  // 0076F54A mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 0076F54E mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x0076F558);  // 0076F552 call [0x00922B20]
    c.edx = R32(c.eax);  // 0076F558 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0076F55A mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 0076F55D mov [esp+0x48], edx
    c.edx = R32(c.eax + 0x8u);  // 0076F561 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0076F564 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 0076F56A subss xmm0, [esp+0x3C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0076F570 movss [esp+0x60], xmm0
    W32(c.esp + 0x4Cu, c.ecx);  // 0076F576 mov [esp+0x4C], ecx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0076F57A movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 0076F580 subss xmm0, [esp+0x40]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0076F586 movss [esp+0x64], xmm0
    W32(c.esp + 0x50u, c.edx);  // 0076F58C mov [esp+0x50], edx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0076F590 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 0076F596 subss xmm0, [esp+0x44]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0076F59C movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0076F5A2 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x60u;  // 0076F5AA lea eax, [esp+0x60]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0076F5AE movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0076F5B4 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0076F5BA movss [esp+0x44], xmm0
    Push(c, c.eax);  // 0076F5C0 push eax
    c.ecx = c.esp + 0x40u;  // 0076F5C1 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0076F5C5 push ecx
    CallAt(c, R32(0x922280u), 0x0076F5CC);  // 0076F5C6 call [0x00922280]
    c.eax = R32(c.esp + 0x48u);  // 0076F5CC mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x4Cu);  // 0076F5D0 mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x44u);  // 0076F5D4 mov edx, [esp+0x44]
    W32(c.esp + 0x54u, c.eax);  // 0076F5D8 mov [esp+0x54], eax
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0076F5DC movss xmm1, dword ptr [esp+0x54]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x60u));  // 0076F5E2 mulss xmm1, [esp+0x60]
    W32(c.esp + 0x58u, c.ecx);  // 0076F5E8 mov [esp+0x58], ecx
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0076F5EC movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 0076F5F2 mulss xmm0, [esp+0x64]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0076F5F8 addss xmm0, xmm1
    W32(c.esp + 0x50u, c.edx);  // 0076F5FC mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0076F600 movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x5Cu));  // 0076F606 mulss xmm1, [esp+0x5C]
    c.esp = c.esp + 0x30u;  // 0076F60C add esp, 0x30
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0076F60F addss xmm0, xmm1
    if (!(c.xmm[0].f[0] > F(0x83EC18u))) goto loc_0076F62A;  // 0076F61A jbe 0x0076F62A
loc_0076F61C:
    c.eax = R32(c.esp + 0x60u);  // 0076F61C mov eax, [esp+0x60]
    W8(c.eax, uint8_t(0x0u));  // 0076F620 mov byte ptr [eax], 0x00
    c.edi = Pop(c);  // 0076F623 pop edi
    c.esi = Pop(c);  // 0076F624 pop esi
    c.ebx = Pop(c);  // 0076F625 pop ebx
    c.esp = c.esp + 0x50u;  // 0076F626 add esp, 0x50
    return Ret(c);  // 0076F629 ret
loc_0076F62A:
    c.eax = R32(c.esp + 0x60u);  // 0076F62A mov eax, [esp+0x60]
    c.edi = Pop(c);  // 0076F62E pop edi
    c.esi = Pop(c);  // 0076F62F pop esi
    W8(c.eax, uint8_t(0x1u));  // 0076F630 mov byte ptr [eax], 0x01
    c.ebx = Pop(c);  // 0076F633 pop ebx
    c.esp = c.esp + 0x50u;  // 0076F634 add esp, 0x50
    return Ret(c);  // 0076F637 ret
}

// BroLvl_buchholz_AlliesTeamOrigin (0076F640): calls ScrField_script_team ("allies"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorNormalize, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorNormalize
void BroLvl_buchholz_AlliesTeamOrigin(X86Context& c) {
    c.esp = c.esp - 0x48u;  // 0076F640 sub esp, 0x48
    Push(c, c.esi);  // 0076F643 push esi
    c.esi = R32(c.esp + 0x54u);  // 0076F644 mov esi, [esp+0x54]
    Push(c, 0x832084u);  // 0076F648 push 0x832084
    Push(c, c.ecx);  // 0076F64D push ecx
    c.eax = c.esp;  // 0076F64E mov eax, esp
    W32(c.eax, c.esi);  // 0076F650 mov [eax], esi
    CallAt(c, 0x001925B0, 0x0076F657);  // 0076F652 call 0x001925B0
    c.esp = c.esp + 0x4u;  // 0076F657 add esp, 0x04
    Push(c, c.eax);  // 0076F65A push eax
    CallAt(c, 0x0011D7C0, 0x0076F660);  // 0076F65B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0076F660 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0076F85B;  // 0076F665 jz 0x0076F85B
    c.eax = c.esp + 0x28u;  // 0076F66B lea eax, [esp+0x28]
    Push(c, c.esi);  // 0076F66F push esi
    Push(c, c.eax);  // 0076F670 push eax
    CallAt(c, R32(0x922B20u), 0x0076F677);  // 0076F671 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076F677 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0076F679 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0076F67C mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0076F67F mov [esp+0x18], ecx
    c.ecx = R32(0x92208Cu);  // 0076F683 mov ecx, [0x0092208C]
    W32(c.esp + 0x1Cu, c.edx);  // 0076F689 mov [esp+0x1C], edx
    Push(c, c.ecx);  // 0076F68D push ecx
    c.edx = c.esp + 0x40u;  // 0076F68E lea edx, [esp+0x40]
    Push(c, c.edx);  // 0076F692 push edx
    W32(c.esp + 0x28u, c.eax);  // 0076F693 mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x0076F69D);  // 0076F697 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076F69D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0076F69F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0076F6A2 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 0076F6A5 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0076F6A9 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 0076F6AF subss xmm0, [esp+0x20]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0076F6B5 movss [esp+0x2C], xmm0
    W32(c.esp + 0x18u, c.edx);  // 0076F6BB mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0076F6BF movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 0076F6C5 subss xmm0, [esp+0x24]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0076F6CB movss [esp+0x30], xmm0
    W32(c.esp + 0x1Cu, c.eax);  // 0076F6D1 mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0076F6D5 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 0076F6DB subss xmm0, [esp+0x28]
    c.ecx = c.esp + 0x2Cu;  // 0076F6E1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0076F6E5 push ecx
    c.edx = c.esp + 0x18u;  // 0076F6E6 lea edx, [esp+0x18]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0076F6EA movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0076F6F0 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0076F6F8 push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0076F6F9 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0076F6FF movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0076F705 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922280u), 0x0076F711);  // 0076F70B call [0x00922280]
    c.eax = R32(c.esp + 0x1Cu);  // 0076F711 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 0076F715 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0076F719 mov edx, [esp+0x24]
    W32(c.esp + 0x34u, c.eax);  // 0076F71D mov [esp+0x34], eax
    c.eax = c.esp + 0x4Cu;  // 0076F721 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 0076F725 push esi
    Push(c, c.eax);  // 0076F726 push eax
    W32(c.esp + 0x40u, c.ecx);  // 0076F727 mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 0076F72B mov [esp+0x44], edx
    CallAt(c, R32(0x922B20u), 0x0076F735);  // 0076F72F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076F735 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0076F737 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0076F73A mov eax, [eax+0x08]
    Push(c, c.esi);  // 0076F73D push esi
    W32(c.esp + 0x28u, c.ecx);  // 0076F73E mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0076F742 mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 0076F746 mov [esp+0x30], eax
    CallAt(c, 0x0011DB20, 0x0076F74F);  // 0076F74A call 0x0011DB20
    c.esp = c.esp + 0x24u;  // 0076F74F add esp, 0x24
    if (c.eax == 0) {  // 0076F754 jnz 0x0076F75B
        c.eax = 0x922E94u;  // 0076F756 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 0076F75B push 0xB527D7F6
    c.ecx = c.eax;  // 0076F760 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0076F767);  // 0076F762 call 0x0045CD50
    c.esi = c.eax;  // 0076F767 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0076F769 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0076F76E jnbe 0x0076F77B
        Push(c, 0x4u);  // 0076F770 push 0x04
        Push(c, 0x1u);  // 0076F772 push 0x01
        c.ecx = c.esi;  // 0076F774 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0076F77B);  // 0076F776 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0076F77B mov esi, [esi]
    c.ecx = R32(c.esi);  // 0076F77D mov ecx, [esi]
    Push(c, c.ecx);  // 0076F77F push ecx
    c.edx = c.esp + 0x44u;  // 0076F780 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0076F784 push edx
    CallAt(c, R32(0x922B20u), 0x0076F78B);  // 0076F785 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076F78B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0076F78D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0076F790 mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0076F793 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0076F797 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 0076F79D subss xmm0, [esp+0x0C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0076F7A3 movss [esp+0x30], xmm0
    W32(c.esp + 0x1Cu, c.edx);  // 0076F7A9 mov [esp+0x1C], edx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0076F7AD movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 0076F7B3 subss xmm0, [esp+0x10]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0076F7B9 movss [esp+0x34], xmm0
    W32(c.esp + 0x20u, c.eax);  // 0076F7BF mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0076F7C3 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0076F7C9 subss xmm0, [esp+0x14]
    c.ecx = c.esp + 0x30u;  // 0076F7CF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0076F7D3 push ecx
    c.edx = c.esp + 0x10u;  // 0076F7D4 lea edx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0076F7D8 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0076F7DE movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0076F7E6 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0076F7E7 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0076F7ED movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0076F7F3 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922280u), 0x0076F7FF);  // 0076F7F9 call [0x00922280]
    c.ecx = R32(c.esp + 0x18u);  // 0076F7FF mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0076F803 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x14u);  // 0076F807 mov eax, [esp+0x14]
    W32(c.esp + 0x24u, c.ecx);  // 0076F80B mov [esp+0x24], ecx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0076F80F movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 0076F815 mulss xmm1, [esp+0x30]
    W32(c.esp + 0x28u, c.edx);  // 0076F81B mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0076F81F movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 0076F825 mulss xmm0, [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0076F82B addss xmm0, xmm1
    W32(c.esp + 0x20u, c.eax);  // 0076F82F mov [esp+0x20], eax
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0076F833 movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x2Cu));  // 0076F839 mulss xmm1, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 0076F83F add esp, 0x10
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0076F842 addss xmm0, xmm1
    if (!(c.xmm[0].f[0] > F(0x83EC18u))) goto loc_0076F85B;  // 0076F84D jbe 0x0076F85B
    c.eax = R32(c.esp + 0x50u);  // 0076F84F mov eax, [esp+0x50]
    W8(c.eax, uint8_t(0x1u));  // 0076F853 mov byte ptr [eax], 0x01
    c.esi = Pop(c);  // 0076F856 pop esi
    c.esp = c.esp + 0x48u;  // 0076F857 add esp, 0x48
    return Ret(c);  // 0076F85A ret
loc_0076F85B:
    c.eax = R32(c.esp + 0x50u);  // 0076F85B mov eax, [esp+0x50]
    W8(c.eax, uint8_t(0x0u));  // 0076F85F mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0076F862 pop esi
    c.esp = c.esp + 0x48u;  // 0076F863 add esp, 0x48
    return Ret(c);  // 0076F866 ret
}

// BroLvl_buchholz_CopyEntArrayByName (0076F8C0): calls 0x76D6C0; in an SEH frame, its script strings released
void BroLvl_buchholz_CopyEntArrayByName(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076F8C0 push 0xFFFFFFFF
    Push(c, 0x368697u);  // 0076F8C2 push 0x368697
    c.eax = R32(c.fs_base);  // 0076F8C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076F8CD push eax
    W32(c.fs_base, c.esp);  // 0076F8CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0076F8D5 sub esp, 0x08
    Push(c, c.esi);  // 0076F8D8 push esi
    W32(c.esp + 0x4u, 0x0u);  // 0076F8D9 mov dword ptr [esp+0x04], 0x00
    c.eax = 0x2D36ED4Eu;  // 0076F8E1 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0076F8E6 push eax
    Push(c, c.ecx);  // 0076F8E7 push ecx
    c.eax = c.esp + 0x28u;  // 0076F8E8 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0076F8EC mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0076F8EE mov [esp+0x10], esp
    Push(c, c.eax);  // 0076F8F2 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0076F8F3 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0076F900);  // 0076F8FB call 0x0011D5E0
    c.esi = R32(c.esp + 0x24u);  // 0076F900 mov esi, [esp+0x24]
    Push(c, c.esi);  // 0076F904 push esi
    CallAt(c, 0x0076D6C0, 0x0076F90A);  // 0076F905 call 0x0076D6C0
    c.esp = c.esp + 0xCu;  // 0076F90A add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 0076F90D lea ecx, [esp+0x20]
    W32(c.esp + 0x4u, 0x1u);  // 0076F911 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0076F919 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0076F923);  // 0076F91E call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0076F923 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0076F927 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0076F929 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076F930 pop esi
    c.esp = c.esp + 0x14u;  // 0076F931 add esp, 0x14
    return Ret(c);  // 0076F934 ret
}

// BroLvl_buchholz_DeleteLoop (0076FF70): calls DynArray_Resize, the script interface's GScr_Delete, DynArray_Resize
void BroLvl_buchholz_DeleteLoop(X86Context& c) {
    c.eax = R32(0x922078u);  // 0076FF70 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076FF75 mov ecx, [eax+0x924]
    Push(c, c.esi);  // 0076FF7B push esi
    c.esi = 0u;  // 0076FF7C xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0076FFC6;  // 0076FF80 jle 0x0076FFC6
    Push(c, c.edi);  // 0076FF82 push edi
loc_0076FF83:
    c.edi = c.eax + 0x91Cu;  // 0076FF83 lea edi, [eax+0x91C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0076FF8C jnb 0x0076FF95
        c.eax = R32(c.edi);  // 0076FF8E mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0076FF90 lea eax, [eax+esi*4]
        goto loc_0076FFA9;  // 0076FF93 jmp 0x0076FFA9
    }
    c.eax = c.esi + 0x1u;  // 0076FF95 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0076FF98 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0076FF9B push ecx
    Push(c, c.eax);  // 0076FF9C push eax
    c.ecx = c.edi;  // 0076FF9D mov ecx, edi
    CallAt(c, 0x00015A90, 0x0076FFA4);  // 0076FF9F call 0x00015A90
    c.edx = R32(c.edi);  // 0076FFA4 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0076FFA6 lea eax, [edx+esi*4]
loc_0076FFA9:
    c.eax = R32(c.eax);  // 0076FFA9 mov eax, [eax]
    Push(c, c.eax);  // 0076FFAB push eax
    CallAt(c, R32(0x922540u), 0x0076FFB2);  // 0076FFAC call [0x00922540]
    c.eax = R32(0x922078u);  // 0076FFB2 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076FFB7 mov ecx, [eax+0x924]
    c.esp = c.esp + 0x4u;  // 0076FFBD add esp, 0x04
    c.esi = c.esi + 1u;  // 0076FFC0 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0076FF83;  // 0076FFC3 jl 0x0076FF83
    c.edi = Pop(c);  // 0076FFC5 pop edi
loc_0076FFC6:
    Push(c, 0x0u);  // 0076FFC6 push 0x00
    Push(c, 0x0u);  // 0076FFC8 push 0x00
    c.ecx = c.eax + 0x91Cu;  // 0076FFCA lea ecx, [eax+0x91C]
    CallAt(c, 0x00015A90, 0x0076FFD5);  // 0076FFD0 call 0x00015A90
    c.esi = Pop(c);  // 0076FFD5 pop esi
    return Ret(c);  // 0076FFD6 ret
}

// BroLvl_buchholz_TriggerOnLoop (00771610): calls 0x76F8C0, BroScr_TriggerOn, DynArray_Resize, BroScr_TriggerOn, DynArray_Resize, BroScr_TriggerOff, Scr_Free; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_TriggerOnLoop(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00771610 push 0xFFFFFFFF
    Push(c, 0x368809u);  // 00771612 push 0x368809
    c.eax = R32(c.fs_base);  // 00771617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077161D push eax
    W32(c.fs_base, c.esp);  // 0077161E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00771625 sub esp, 0x10
    Push(c, c.ebp);  // 00771628 push ebp
    Push(c, c.esi);  // 00771629 push esi
    Push(c, c.edi);  // 0077162A push edi
    Push(c, c.ecx);  // 0077162B push ecx
    c.eax = c.esp + 0x30u;  // 0077162C lea eax, [esp+0x30]
    c.ecx = c.esp;  // 00771630 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00771632 mov [esp+0x10], esp
    Push(c, c.eax);  // 00771636 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00771637 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x00771644);  // 0077163F call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 00771644 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00771648 push ecx
    CallAt(c, 0x0076F8C0, 0x0077164E);  // 00771649 call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 0077164E add esp, 0x08
    c.eax = R32(c.esp + 0x18u);  // 00771651 mov eax, [esp+0x18]
    c.ecx = 0u;  // 00771655 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00771659 setnle cl
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0077165C mov byte ptr [esp+0x24], 0x01
    c.ebp = c.eax;  // 00771661 mov ebp, eax
    if (c.ecx == 0) goto loc_00771716;  // 00771665 jz 0x00771716
    c.edi = 0u;  // 0077166B xor edi, edi
    c.esi = 0x1u;  // 0077166D mov esi, 0x01
    goto loc_00771678;  // 00771672 jmp 0x00771678
loc_00771674:
    c.eax = R32(c.esp + 0x18u);  // 00771674 mov eax, [esp+0x18]
loc_00771678:
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x30u)));  // 00771678 mov cl, byte ptr [esp+0x30]
    if ((c.ecx & 0xFF) != 0) {  // 0077167E jz 0x007716C6
        c.edx = c.esi - 0x1u;  // 00771680 lea edx, [esi-0x01]
        if (c.edx < c.eax) {  // 00771685 jnb 0x0077169F
            c.eax = R32(c.esp + 0x10u);  // 00771687 mov eax, [esp+0x10]
            Push(c, c.ecx);  // 0077168B push ecx
            c.eax = c.eax + c.edi;  // 0077168C add eax, edi
            c.eax = R32(c.eax);  // 0077168E mov eax, [eax]
            c.ecx = c.esp;  // 00771690 mov ecx, esp
            W32(c.esp + 0x10u, c.esp);  // 00771692 mov [esp+0x10], esp
            W32(c.ecx, c.eax);  // 00771696 mov [ecx], eax
            CallAt(c, 0x0019B940, 0x0077169D);  // 00771698 call 0x0019B940
            goto loc_007716FB;  // 0077169D jmp 0x007716FB
        }
        c.ecx = c.esi + 0x3u;  // 0077169F lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 007716A2 push ecx
        Push(c, c.esi);  // 007716A3 push esi
        c.ecx = c.esp + 0x18u;  // 007716A4 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x007716AD);  // 007716A8 call 0x00015A90
        c.edx = R32(c.esp + 0x10u);  // 007716AD mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 007716B1 lea eax, [edi+edx*1]
        c.eax = R32(c.eax);  // 007716B4 mov eax, [eax]
        Push(c, c.ecx);  // 007716B6 push ecx
        c.ecx = c.esp;  // 007716B7 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 007716B9 mov [esp+0x10], esp
        W32(c.ecx, c.eax);  // 007716BD mov [ecx], eax
        CallAt(c, 0x0019B940, 0x007716C4);  // 007716BF call 0x0019B940
        goto loc_007716FB;  // 007716C4 jmp 0x007716FB
    }
    c.ecx = c.esi - 0x1u;  // 007716C6 lea ecx, [esi-0x01]
    if (c.ecx < c.eax) {  // 007716CB jnb 0x007716D6
        c.edx = R32(c.esp + 0x10u);  // 007716CD mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 007716D1 lea eax, [edi+edx*1]
        goto loc_007716EB;  // 007716D4 jmp 0x007716EB
    }
    c.eax = c.esi + 0x3u;  // 007716D6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 007716D9 push eax
    Push(c, c.esi);  // 007716DA push esi
    c.ecx = c.esp + 0x18u;  // 007716DB lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007716E4);  // 007716DF call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 007716E4 mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 007716E8 lea eax, [edi+ecx*1]
loc_007716EB:
    c.edx = R32(c.eax);  // 007716EB mov edx, [eax]
    Push(c, c.ecx);  // 007716ED push ecx
    c.ecx = c.esp;  // 007716EE mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007716F0 mov [esp+0x10], esp
    W32(c.ecx, c.edx);  // 007716F4 mov [ecx], edx
    CallAt(c, 0x0019B830, 0x007716FB);  // 007716F6 call 0x0019B830
loc_007716FB:
    c.esp = c.esp + 0x4u;  // 007716FB add esp, 0x04
    c.esi = c.esi + 1u;  // 007716FE inc esi
    c.ecx = 0u;  // 007716FF xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00771701 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00771704 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 00771709 setl cl
    c.eax = c.ecx;  // 0077170C mov eax, ecx
    if (c.eax != 0) goto loc_00771674;  // 00771710 jnz 0x00771674
loc_00771716:
    c.eax = R32(c.esp + 0x10u);  // 00771716 mov eax, [esp+0x10]
    ua = c.eax;
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0077171C mov byte ptr [esp+0x24], 0x00
    if (ua != 0) {  // 00771721 jz 0x0077172C
        Push(c, c.eax);  // 00771723 push eax
        CallAt(c, 0x002F5E10, 0x00771729);  // 00771724 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00771729 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 0077172C lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00771730 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077173D);  // 00771738 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0077173D mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00771741 pop edi
    c.esi = Pop(c);  // 00771742 pop esi
    W32(c.fs_base, c.ecx);  // 00771743 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0077174A pop ebp
    c.esp = c.esp + 0x1Cu;  // 0077174B add esp, 0x1C
    return Ret(c);  // 0077174E ret
}

// BroLvl_buchholz_Event3Flak1Thread (00771750): calls BroLvl_buchholz_GetEntArrayCall_1 ("event3_flak1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void BroLvl_buchholz_Event3Flak1Thread(X86Context& c) {
    Push(c, c.ecx);  // 00771750 push ecx
    Push(c, c.ecx);  // 00771751 push ecx
    c.ecx = c.esp;  // 00771752 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00771754 mov [esp+0x04], esp
    Push(c, 0x7FF624u);  // 00771758 push 0x7FF624
    CallAt(c, 0x0011EB50, 0x00771762);  // 0077175D call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00771762 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00771766 push eax
    CallAt(c, 0x00764E40, 0x0077176C);  // 00771767 call 0x00764E40
    Push(c, 0xCu);  // 0077176C push 0x0C
    CallAt(c, R32(0x922928u), 0x00771774);  // 0077176E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00771774 add esp, 0x0C
    if (c.eax != 0) {  // 00771779 jz 0x00771790
        W32(c.eax, 0x7F5BA0u);  // 0077177B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76ED60u);  // 00771781 mov dword ptr [eax+0x04], 0x76ED60
        c.ecx = R32(c.esp);  // 00771788 mov ecx, [esp]
        W32(c.eax + 0x8u, c.ecx);  // 0077178B mov [eax+0x08], ecx
        goto loc_00771792;  // 0077178E jmp 0x00771792
    }
    c.eax = 0u;  // 00771790 xor eax, eax
loc_00771792:
    c.edx = R32(c.esp);  // 00771792 mov edx, [esp]
    Push(c, 0x0u);  // 00771795 push 0x00
    Push(c, c.eax);  // 00771797 push eax
    Push(c, c.edx);  // 00771798 push edx
    Push(c, 0x0u);  // 00771799 push 0x00
    Push(c, 0x0u);  // 0077179B push 0x00
    Push(c, 0x0u);  // 0077179D push 0x00
    CallAt(c, R32(0x92216Cu), 0x007717A5);  // 0077179F call [0x0092216C]
    c.esp = c.esp + 0x1Cu;  // 007717A5 add esp, 0x1C
    return Ret(c);  // 007717A8 ret
}

// BroLvl_buchholz_Ev4FinalTriggersOn (00771F50): calls 0x76F8C0 ("ev4_final_triggers"), DynArray_Resize, BroScr_TriggerOn, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_Ev4FinalTriggersOn(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00771F50 push 0xFFFFFFFF
    Push(c, 0x36886Fu);  // 00771F52 push 0x36886F
    c.eax = R32(c.fs_base);  // 00771F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00771F5D push eax
    W32(c.fs_base, c.esp);  // 00771F5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00771F65 sub esp, 0x10
    Push(c, c.esi);  // 00771F68 push esi
    Push(c, c.ecx);  // 00771F69 push ecx
    c.ecx = c.esp;  // 00771F6A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00771F6C mov [esp+0x08], esp
    Push(c, 0x820EC4u);  // 00771F70 push 0x820EC4
    CallAt(c, 0x0011EB50, 0x00771F7A);  // 00771F75 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00771F7A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00771F7E push eax
    CallAt(c, 0x0076F8C0, 0x00771F84);  // 00771F7F call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 00771F84 add esp, 0x08
    c.ecx = R32(c.esp + 0x10u);  // 00771F87 mov ecx, [esp+0x10]
    c.eax = 0u;  // 00771F8B xor eax, eax
    c.esi = 0u;  // 00771F8D xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00771F91 setnle al
    W32(c.esp + 0x1Cu, 0x0u);  // 00771F94 mov dword ptr [esp+0x1C], 0x00
    if (c.eax == 0) goto loc_00771FE8;  // 00771F9E jz 0x00771FE8
loc_00771FA0:
    if (c.esi < c.ecx) {  // 00771FA2 jnb 0x00771FAD
        c.ecx = R32(c.esp + 0x8u);  // 00771FA4 mov ecx, [esp+0x08]
        c.eax = c.ecx + c.esi * 4;  // 00771FA8 lea eax, [ecx+esi*4]
        goto loc_00771FC5;  // 00771FAB jmp 0x00771FC5
    }
    c.eax = c.esi + 0x1u;  // 00771FAD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00771FB0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00771FB3 push edx
    Push(c, c.eax);  // 00771FB4 push eax
    c.ecx = c.esp + 0x10u;  // 00771FB5 lea ecx, [esp+0x10]
    CallAt(c, 0x00015A90, 0x00771FBE);  // 00771FB9 call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 00771FBE mov eax, [esp+0x08]
    c.eax = c.eax + c.esi * 4;  // 00771FC2 lea eax, [eax+esi*4]
loc_00771FC5:
    c.edx = R32(c.eax);  // 00771FC5 mov edx, [eax]
    Push(c, c.ecx);  // 00771FC7 push ecx
    c.ecx = c.esp;  // 00771FC8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00771FCA mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 00771FCE mov [ecx], edx
    CallAt(c, 0x0019B940, 0x00771FD5);  // 00771FD0 call 0x0019B940
    c.ecx = R32(c.esp + 0x14u);  // 00771FD5 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00771FD9 add esp, 0x04
    c.esi = c.esi + 1u;  // 00771FDC inc esi
    c.eax = 0u;  // 00771FDD xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00771FE1 setl al
    if (c.eax != 0) goto loc_00771FA0;  // 00771FE6 jnz 0x00771FA0
loc_00771FE8:
    c.eax = R32(c.esp + 0x8u);  // 00771FE8 mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00771FEE mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != 0) {  // 00771FF6 jz 0x00772001
        Push(c, c.eax);  // 00771FF8 push eax
        CallAt(c, 0x002F5E10, 0x00771FFE);  // 00771FF9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00771FFE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 00772001 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00772005 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077200C pop esi
    c.esp = c.esp + 0x1Cu;  // 0077200D add esp, 0x1C
    return Ret(c);  // 00772010 ret
}

// BroLvl_buchholz_BarnDoorsOpen (00773040): calls Scr_GetNodeArray ("targetname"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrField_F8063D02_BUCHHOLZ, ScrField_2F258724_BUCHHOLZ, ScrField_21023515_BUCHHOLZ, DynArray_Resize (2 times), the script interface's GScr_IsAlive, ScrField_F8063D02_BUCHHOLZ, DynArray_Resize, Scr_StartThread_ent_str_f_f_MONS1, DynArray_ReserveInt0_PROLOGUE, DynArray_Resize, Scr_StartThread_ent_str_str_f_f_b_BUCHHOLZ_78A8E0, Scr_Free (2 times); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Ev2Barn1Clear; in an SEH frame, its script strings released
void BroLvl_buchholz_BarnDoorsOpen(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00773040 push 0xFFFFFFFF
    Push(c, 0x368915u);  // 00773042 push 0x368915
    c.eax = R32(c.fs_base);  // 00773047 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077304D push eax
    W32(c.fs_base, c.esp);  // 0077304E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00773055 sub esp, 0x34
    Push(c, c.ebx);  // 00773058 push ebx
    Push(c, c.ebp);  // 00773059 push ebp
    Push(c, c.esi);  // 0077305A push esi
    Push(c, c.edi);  // 0077305B push edi
    c.ebp = 0u;  // 0077305C xor ebp, ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 0077305E mov [esp+0x4C], ebp
    if (R32(c.esp + 0x5Cu) == c.ebp) goto loc_00773317;  // 00773066 jz 0x00773317
    W32(c.esp + 0x20u, c.ebp);  // 0077306C mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00773070 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00773074 mov [esp+0x28], ebp
    Push(c, 0x82DDA8u);  // 00773078 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0077307D lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00773081 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x0077308B);  // 00773086 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0077308B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0077308F push eax
    c.ecx = c.esp + 0x14u;  // 00773090 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00773094 push ecx
    c.edx = c.esp + 0x6Cu;  // 00773095 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00773099 push edx
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0077309A mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011F1B0, 0x007730A4);  // 0077309F call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 007730A4 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 007730A7 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 007730AB mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x007730B5);  // 007730B0 call 0x0011D640
    if (R32(c.esp + 0x24u) == c.ebp) goto loc_00773301;  // 007730B9 jz 0x00773301
    Push(c, 0x83AB88u);  // 007730BF push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 007730C4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007730CD);  // 007730C8 call 0x0011EB50
    c.eax = R32(0x92208Cu);  // 007730CD mov eax, [0x0092208C]
    Push(c, c.eax);  // 007730D2 push eax
    c.ecx = c.esp + 0x3Cu;  // 007730D3 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 007730D7 push ecx
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 007730D8 mov byte ptr [esp+0x54], 0x04
    CallAt(c, R32(0x922B20u), 0x007730E3);  // 007730DD call [0x00922B20]
    c.edx = R32(c.eax);  // 007730E3 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 007730E5 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 007730E9 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 007730EC mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 007730F0 mov edx, [eax+0x08]
    Push(c, c.ebp);  // 007730F3 push ebp
    c.eax = c.esp + 0x38u;  // 007730F4 lea eax, [esp+0x38]
    Push(c, c.eax);  // 007730F8 push eax
    c.ecx = c.esp + 0x24u;  // 007730F9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 007730FD push ecx
    W32(c.esp + 0x48u, c.edx);  // 007730FE mov [esp+0x48], edx
    CallAt(c, R32(0x9222F0u), 0x00773108);  // 00773102 call [0x009222F0]
    c.ebx = c.eax;  // 00773108 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 0077310A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0077310D lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.ebx);  // 00773111 mov [esp+0x10], ebx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00773115 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x0077311F);  // 0077311A call 0x0011D640
    Push(c, c.ecx);  // 0077311F push ecx
    c.eax = c.esp;  // 00773120 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00773122 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 00773126 mov [eax], ebx
    CallAt(c, 0x00763E90, 0x0077312D);  // 00773128 call 0x00763E90
    W32(c.eax, c.ebp);  // 0077312D mov [eax], ebp
    c.eax = c.esp;  // 0077312F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00773131 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 00773135 mov [eax], ebx
    CallAt(c, 0x00763E50, 0x0077313C);  // 00773137 call 0x00763E50
    W32(c.eax, c.ebp);  // 0077313C mov [eax], ebp
    c.eax = c.esp;  // 0077313E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00773140 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 00773144 mov [eax], ebx
    CallAt(c, 0x00763860, 0x0077314B);  // 00773146 call 0x00763860
    W32(c.eax, c.ebp);  // 0077314B mov [eax], ebp
    c.edx = R32(c.esp + 0x2Cu);  // 0077314D mov edx, [esp+0x2C]
    c.eax = 0u;  // 00773151 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00773153 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00773158 setnle al
    if (c.eax == c.ebp) goto loc_00773301;  // 0077315D jz 0x00773301
    c.esi = 0x1u;  // 00773163 mov esi, 0x01
    goto loc_00773170;  // 00773168 jmp 0x00773170
loc_00773170:
    c.ecx = R32(c.esp + 0x60u);  // 00773170 mov ecx, [esp+0x60]
    c.eax = c.esi - 0x1u;  // 00773174 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00773179 jnb 0x00773184
        c.edx = R32(c.esp + 0x58u);  // 0077317B mov edx, [esp+0x58]
        c.edi = c.edx + c.ebp * 1;  // 0077317F lea edi, [edx+ebp*1]
        goto loc_00773199;  // 00773182 jmp 0x00773199
    }
    c.eax = c.esi + 0x3u;  // 00773184 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00773187 push eax
    Push(c, c.esi);  // 00773188 push esi
    c.ecx = c.esp + 0x60u;  // 00773189 lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x00773192);  // 0077318D call 0x00015A90
    c.ecx = R32(c.esp + 0x58u);  // 00773192 mov ecx, [esp+0x58]
    c.edi = c.ecx + c.ebp * 1;  // 00773196 lea edi, [ecx+ebp*1]
loc_00773199:
    c.eax = c.edi;  // 00773199 mov eax, edi
    c.edx = R32(c.eax);  // 0077319B mov edx, [eax]
    Push(c, c.edx);  // 0077319D push edx
    CallAt(c, R32(0x922214u), 0x007731A4);  // 0077319E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007731A4 add esp, 0x04
    if (c.eax == 0) goto loc_007732E5;  // 007731A9 jz 0x007732E5
    c.ecx = R32(c.esp + 0x60u);  // 007731AF mov ecx, [esp+0x60]
    c.eax = c.esi - 0x1u;  // 007731B3 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 007731B8 jb 0x007731CF
        c.eax = c.esi + 0x3u;  // 007731BA lea eax, [esi+0x03]
        Push(c, c.eax);  // 007731BD push eax
        Push(c, c.esi);  // 007731BE push esi
        c.ecx = c.esp + 0x60u;  // 007731BF lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x007731C8);  // 007731C3 call 0x00015A90
        c.ecx = R32(c.esp + 0x58u);  // 007731C8 mov ecx, [esp+0x58]
        c.edi = c.ecx + c.ebp * 1;  // 007731CC lea edi, [ecx+ebp*1]
    }
    c.eax = c.edi;  // 007731CF mov eax, edi
    c.eax = R32(c.eax);  // 007731D1 mov eax, [eax]
    Push(c, c.eax);  // 007731D3 push eax
    CallAt(c, R32(0x922210u), 0x007731DA);  // 007731D4 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007731DA add esp, 0x04
    if (c.eax == 0) goto loc_007732E5;  // 007731DF jz 0x007732E5
    Push(c, c.ecx);  // 007731E5 push ecx
    c.eax = c.esp;  // 007731E6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007731E8 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 007731EC mov [eax], ebx
    CallAt(c, 0x00763E90, 0x007731F3);  // 007731EE call 0x00763E90
    c.edx = R32(c.eax);  // 007731F3 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 007731F5 add esp, 0x04
    c.edx = c.edx + 1u;  // 007731F8 inc edx
    W32(c.eax, c.edx);  // 007731F9 mov [eax], edx
    c.eax = R32(0x922078u);  // 007731FB mov eax, [0x00922078]
    if (c.eax != 0) {  // 00773202 jz 0x0077320D
        c.eax = c.eax + 0x4u;  // 00773204 add eax, 0x04
        W32(c.esp + 0x18u, c.eax);  // 00773207 mov [esp+0x18], eax
        goto loc_00773215;  // 0077320B jmp 0x00773215
    }
    W32(c.esp + 0x18u, 0x0u);  // 0077320D mov dword ptr [esp+0x18], 0x00
loc_00773215:
    c.eax = R32(c.esp + 0x60u);  // 00773215 mov eax, [esp+0x60]
    c.ebx = c.esi - 0x1u;  // 00773219 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 0077321E jb 0x00773235
        c.edx = c.esi + 0x3u;  // 00773220 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00773223 push edx
        Push(c, c.esi);  // 00773224 push esi
        c.ecx = c.esp + 0x60u;  // 00773225 lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x0077322E);  // 00773229 call 0x00015A90
        c.eax = R32(c.esp + 0x58u);  // 0077322E mov eax, [esp+0x58]
        c.edi = c.eax + c.ebp * 1;  // 00773232 lea edi, [eax+ebp*1]
    }
    c.ecx = c.esp + 0x64u;  // 00773235 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00773239 push ecx
    c.edx = c.esp + 0x14u;  // 0077323A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077323E push edx
    c.eax = c.edi;  // 0077323F mov eax, edi
    Push(c, c.eax);  // 00773241 push eax
    Push(c, c.ecx);  // 00773242 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 00773243 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 00773247 mov edx, [ecx]
    c.eax = c.esp;  // 00773249 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0077324B mov [esp+0x2C], esp
    Push(c, 0x764110u);  // 0077324F push 0x764110
    Push(c, 0x0u);  // 00773254 push 0x00
    Push(c, 0x0u);  // 00773256 push 0x00
    Push(c, 0x0u);  // 00773258 push 0x00
    Push(c, 0x0u);  // 0077325A push 0x00
    W32(c.eax, c.edx);  // 0077325C mov [eax], edx
    CallAt(c, 0x0073A9E0, 0x00773263);  // 0077325E call 0x0073A9E0
    c.eax = R32(c.esp + 0x4Cu);  // 00773263 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x24u;  // 00773267 add esp, 0x24
    if (c.ebx < c.eax) {  // 0077326C jnb 0x00773277
        c.eax = R32(c.esp + 0x20u);  // 0077326E mov eax, [esp+0x20]
        c.ebx = c.eax + c.ebp * 1;  // 00773272 lea ebx, [eax+ebp*1]
        goto loc_0077328C;  // 00773275 jmp 0x0077328C
    }
    c.ecx = c.esi + 0x3u;  // 00773277 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0077327A push ecx
    Push(c, c.esi);  // 0077327B push esi
    c.ecx = c.esp + 0x28u;  // 0077327C lea ecx, [esp+0x28]
    CallAt(c, 0x0045D480, 0x00773285);  // 00773280 call 0x0045D480
    c.edx = R32(c.esp + 0x20u);  // 00773285 mov edx, [esp+0x20]
    c.ebx = c.edx + c.ebp * 1;  // 00773289 lea ebx, [edx+ebp*1]
loc_0077328C:
    c.ecx = R32(c.esp + 0x60u);  // 0077328C mov ecx, [esp+0x60]
    c.eax = c.esi - 0x1u;  // 00773290 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00773295 jb 0x007732AC
        c.eax = c.esi + 0x3u;  // 00773297 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0077329A push eax
        Push(c, c.esi);  // 0077329B push esi
        c.ecx = c.esp + 0x60u;  // 0077329C lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x007732A5);  // 007732A0 call 0x00015A90
        c.ecx = R32(c.esp + 0x58u);  // 007732A5 mov ecx, [esp+0x58]
        c.edi = c.ecx + c.ebp * 1;  // 007732A9 lea edi, [ecx+ebp*1]
    }
    c.edx = c.esp + 0x6Cu;  // 007732AC lea edx, [esp+0x6C]
    Push(c, c.edx);  // 007732B0 push edx
    c.eax = c.esp + 0x6Cu;  // 007732B1 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 007732B5 push eax
    c.ecx = c.esp + 0x6Cu;  // 007732B6 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 007732BA push ecx
    c.edx = c.esp + 0x1Cu;  // 007732BB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007732BF push edx
    Push(c, c.ebx);  // 007732C0 push ebx
    Push(c, c.ecx);  // 007732C1 push ecx
    c.ecx = R32(c.edi);  // 007732C2 mov ecx, [edi]
    c.eax = c.esp;  // 007732C4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 007732C6 mov [esp+0x34], esp
    Push(c, 0x76FFE0u);  // 007732CA push 0x76FFE0
    Push(c, 0x0u);  // 007732CF push 0x00
    Push(c, 0x0u);  // 007732D1 push 0x00
    Push(c, 0x0u);  // 007732D3 push 0x00
    Push(c, 0x0u);  // 007732D5 push 0x00
    W32(c.eax, c.ecx);  // 007732D7 mov [eax], ecx
    CallAt(c, 0x0078A8E0, 0x007732DE);  // 007732D9 call 0x0078A8E0
    c.ebx = R32(c.esp + 0x3Cu);  // 007732DE mov ebx, [esp+0x3C]
    c.esp = c.esp + 0x2Cu;  // 007732E2 add esp, 0x2C
loc_007732E5:
    c.edi = R32(c.esp + 0x28u);  // 007732E5 mov edi, [esp+0x28]
    c.esi = c.esi + 1u;  // 007732E9 inc esi
    c.eax = 0u;  // 007732EA xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 007732EC add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 007732EF lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 007732F4 setl al
    if (c.eax != 0) goto loc_00773170;  // 007732F9 jnz 0x00773170
    c.ebp = 0u;  // 007732FF xor ebp, ebp
loc_00773301:
    c.eax = R32(c.esp + 0x20u);  // 00773301 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00773307 mov byte ptr [esp+0x4C], 0x01
    if (ua == ub) goto loc_00773317;  // 0077330C jz 0x00773317
    Push(c, c.eax);  // 0077330E push eax
    CallAt(c, 0x002F5E10, 0x00773314);  // 0077330F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00773314 add esp, 0x04
loc_00773317:
    c.eax = R32(c.esp + 0x58u);  // 00773317 mov eax, [esp+0x58]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 0077331D mov byte ptr [esp+0x4C], 0x00
    if (ua != ub) {  // 00773322 jz 0x0077332D
        Push(c, c.eax);  // 00773324 push eax
        CallAt(c, 0x002F5E10, 0x0077332A);  // 00773325 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077332A add esp, 0x04
    }
    c.ecx = c.esp + 0x64u;  // 0077332D lea ecx, [esp+0x64]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00773331 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077333E);  // 00773339 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0077333E mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00773342 pop edi
    c.esi = Pop(c);  // 00773343 pop esi
    c.ebp = Pop(c);  // 00773344 pop ebp
    W32(c.fs_base, c.ecx);  // 00773345 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077334C pop ebx
    c.esp = c.esp + 0x40u;  // 0077334D add esp, 0x40
    return Ret(c);  // 00773350 ret
}

// BroLvl_buchholz_AliveLoopTail (0077316A): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, ScrField_F8063D02_BUCHHOLZ, DynArray_Resize, Scr_StartThread_ent_str_f_f_MONS1, DynArray_ReserveInt0_PROLOGUE, DynArray_Resize, Scr_StartThread_ent_str_str_f_f_b_BUCHHOLZ_78A8E0, Scr_Free (2 times); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Ev2Barn1Clear; in an SEH frame, its script strings released
void BroLvl_buchholz_AliveLoopTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0077316A lea ebx, [ebx]
loc_00773170:
    c.ecx = R32(c.esp + 0x60u);  // 00773170 mov ecx, [esp+0x60]
    c.eax = c.esi - 0x1u;  // 00773174 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00773179 jnb 0x00773184
        c.edx = R32(c.esp + 0x58u);  // 0077317B mov edx, [esp+0x58]
        c.edi = c.edx + c.ebp * 1;  // 0077317F lea edi, [edx+ebp*1]
        goto loc_00773199;  // 00773182 jmp 0x00773199
    }
    c.eax = c.esi + 0x3u;  // 00773184 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00773187 push eax
    Push(c, c.esi);  // 00773188 push esi
    c.ecx = c.esp + 0x60u;  // 00773189 lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x00773192);  // 0077318D call 0x00015A90
    c.ecx = R32(c.esp + 0x58u);  // 00773192 mov ecx, [esp+0x58]
    c.edi = c.ecx + c.ebp * 1;  // 00773196 lea edi, [ecx+ebp*1]
loc_00773199:
    c.eax = c.edi;  // 00773199 mov eax, edi
    c.edx = R32(c.eax);  // 0077319B mov edx, [eax]
    Push(c, c.edx);  // 0077319D push edx
    CallAt(c, R32(0x922214u), 0x007731A4);  // 0077319E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007731A4 add esp, 0x04
    if (c.eax == 0) goto loc_007732E5;  // 007731A9 jz 0x007732E5
    c.ecx = R32(c.esp + 0x60u);  // 007731AF mov ecx, [esp+0x60]
    c.eax = c.esi - 0x1u;  // 007731B3 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 007731B8 jb 0x007731CF
        c.eax = c.esi + 0x3u;  // 007731BA lea eax, [esi+0x03]
        Push(c, c.eax);  // 007731BD push eax
        Push(c, c.esi);  // 007731BE push esi
        c.ecx = c.esp + 0x60u;  // 007731BF lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x007731C8);  // 007731C3 call 0x00015A90
        c.ecx = R32(c.esp + 0x58u);  // 007731C8 mov ecx, [esp+0x58]
        c.edi = c.ecx + c.ebp * 1;  // 007731CC lea edi, [ecx+ebp*1]
    }
    c.eax = c.edi;  // 007731CF mov eax, edi
    c.eax = R32(c.eax);  // 007731D1 mov eax, [eax]
    Push(c, c.eax);  // 007731D3 push eax
    CallAt(c, R32(0x922210u), 0x007731DA);  // 007731D4 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007731DA add esp, 0x04
    if (c.eax == 0) goto loc_007732E5;  // 007731DF jz 0x007732E5
    Push(c, c.ecx);  // 007731E5 push ecx
    c.eax = c.esp;  // 007731E6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007731E8 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 007731EC mov [eax], ebx
    CallAt(c, 0x00763E90, 0x007731F3);  // 007731EE call 0x00763E90
    c.edx = R32(c.eax);  // 007731F3 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 007731F5 add esp, 0x04
    c.edx = c.edx + 1u;  // 007731F8 inc edx
    W32(c.eax, c.edx);  // 007731F9 mov [eax], edx
    c.eax = R32(0x922078u);  // 007731FB mov eax, [0x00922078]
    if (c.eax != 0) {  // 00773202 jz 0x0077320D
        c.eax = c.eax + 0x4u;  // 00773204 add eax, 0x04
        W32(c.esp + 0x18u, c.eax);  // 00773207 mov [esp+0x18], eax
        goto loc_00773215;  // 0077320B jmp 0x00773215
    }
    W32(c.esp + 0x18u, 0x0u);  // 0077320D mov dword ptr [esp+0x18], 0x00
loc_00773215:
    c.eax = R32(c.esp + 0x60u);  // 00773215 mov eax, [esp+0x60]
    c.ebx = c.esi - 0x1u;  // 00773219 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 0077321E jb 0x00773235
        c.edx = c.esi + 0x3u;  // 00773220 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00773223 push edx
        Push(c, c.esi);  // 00773224 push esi
        c.ecx = c.esp + 0x60u;  // 00773225 lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x0077322E);  // 00773229 call 0x00015A90
        c.eax = R32(c.esp + 0x58u);  // 0077322E mov eax, [esp+0x58]
        c.edi = c.eax + c.ebp * 1;  // 00773232 lea edi, [eax+ebp*1]
    }
    c.ecx = c.esp + 0x64u;  // 00773235 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00773239 push ecx
    c.edx = c.esp + 0x14u;  // 0077323A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077323E push edx
    c.eax = c.edi;  // 0077323F mov eax, edi
    Push(c, c.eax);  // 00773241 push eax
    Push(c, c.ecx);  // 00773242 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 00773243 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 00773247 mov edx, [ecx]
    c.eax = c.esp;  // 00773249 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0077324B mov [esp+0x2C], esp
    Push(c, 0x764110u);  // 0077324F push 0x764110
    Push(c, 0x0u);  // 00773254 push 0x00
    Push(c, 0x0u);  // 00773256 push 0x00
    Push(c, 0x0u);  // 00773258 push 0x00
    Push(c, 0x0u);  // 0077325A push 0x00
    W32(c.eax, c.edx);  // 0077325C mov [eax], edx
    CallAt(c, 0x0073A9E0, 0x00773263);  // 0077325E call 0x0073A9E0
    c.eax = R32(c.esp + 0x4Cu);  // 00773263 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x24u;  // 00773267 add esp, 0x24
    if (c.ebx < c.eax) {  // 0077326C jnb 0x00773277
        c.eax = R32(c.esp + 0x20u);  // 0077326E mov eax, [esp+0x20]
        c.ebx = c.eax + c.ebp * 1;  // 00773272 lea ebx, [eax+ebp*1]
        goto loc_0077328C;  // 00773275 jmp 0x0077328C
    }
    c.ecx = c.esi + 0x3u;  // 00773277 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0077327A push ecx
    Push(c, c.esi);  // 0077327B push esi
    c.ecx = c.esp + 0x28u;  // 0077327C lea ecx, [esp+0x28]
    CallAt(c, 0x0045D480, 0x00773285);  // 00773280 call 0x0045D480
    c.edx = R32(c.esp + 0x20u);  // 00773285 mov edx, [esp+0x20]
    c.ebx = c.edx + c.ebp * 1;  // 00773289 lea ebx, [edx+ebp*1]
loc_0077328C:
    c.ecx = R32(c.esp + 0x60u);  // 0077328C mov ecx, [esp+0x60]
    c.eax = c.esi - 0x1u;  // 00773290 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00773295 jb 0x007732AC
        c.eax = c.esi + 0x3u;  // 00773297 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0077329A push eax
        Push(c, c.esi);  // 0077329B push esi
        c.ecx = c.esp + 0x60u;  // 0077329C lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x007732A5);  // 007732A0 call 0x00015A90
        c.ecx = R32(c.esp + 0x58u);  // 007732A5 mov ecx, [esp+0x58]
        c.edi = c.ecx + c.ebp * 1;  // 007732A9 lea edi, [ecx+ebp*1]
    }
    c.edx = c.esp + 0x6Cu;  // 007732AC lea edx, [esp+0x6C]
    Push(c, c.edx);  // 007732B0 push edx
    c.eax = c.esp + 0x6Cu;  // 007732B1 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 007732B5 push eax
    c.ecx = c.esp + 0x6Cu;  // 007732B6 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 007732BA push ecx
    c.edx = c.esp + 0x1Cu;  // 007732BB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007732BF push edx
    Push(c, c.ebx);  // 007732C0 push ebx
    Push(c, c.ecx);  // 007732C1 push ecx
    c.ecx = R32(c.edi);  // 007732C2 mov ecx, [edi]
    c.eax = c.esp;  // 007732C4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 007732C6 mov [esp+0x34], esp
    Push(c, 0x76FFE0u);  // 007732CA push 0x76FFE0
    Push(c, 0x0u);  // 007732CF push 0x00
    Push(c, 0x0u);  // 007732D1 push 0x00
    Push(c, 0x0u);  // 007732D3 push 0x00
    Push(c, 0x0u);  // 007732D5 push 0x00
    W32(c.eax, c.ecx);  // 007732D7 mov [eax], ecx
    CallAt(c, 0x0078A8E0, 0x007732DE);  // 007732D9 call 0x0078A8E0
    c.ebx = R32(c.esp + 0x3Cu);  // 007732DE mov ebx, [esp+0x3C]
    c.esp = c.esp + 0x2Cu;  // 007732E2 add esp, 0x2C
loc_007732E5:
    c.edi = R32(c.esp + 0x28u);  // 007732E5 mov edi, [esp+0x28]
    c.esi = c.esi + 1u;  // 007732E9 inc esi
    c.eax = 0u;  // 007732EA xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 007732EC add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 007732EF lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 007732F4 setl al
    if (c.eax != 0) goto loc_00773170;  // 007732F9 jnz 0x00773170
    c.ebp = 0u;  // 007732FF xor ebp, ebp
    c.eax = R32(c.esp + 0x20u);  // 00773301 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00773307 mov byte ptr [esp+0x4C], 0x01
    if (ua != ub) {  // 0077330C jz 0x00773317
        Push(c, c.eax);  // 0077330E push eax
        CallAt(c, 0x002F5E10, 0x00773314);  // 0077330F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00773314 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x58u);  // 00773317 mov eax, [esp+0x58]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 0077331D mov byte ptr [esp+0x4C], 0x00
    if (ua != ub) {  // 00773322 jz 0x0077332D
        Push(c, c.eax);  // 00773324 push eax
        CallAt(c, 0x002F5E10, 0x0077332A);  // 00773325 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077332A add esp, 0x04
    }
    c.ecx = c.esp + 0x64u;  // 0077332D lea ecx, [esp+0x64]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00773331 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077333E);  // 00773339 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0077333E mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00773342 pop edi
    c.esi = Pop(c);  // 00773343 pop esi
    c.ebp = Pop(c);  // 00773344 pop ebp
    W32(c.fs_base, c.ecx);  // 00773345 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077334C pop ebx
    c.esp = c.esp + 0x40u;  // 0077334D add esp, 0x40
    return Ret(c);  // 00773350 ret
}

// Bro_buchholz_event7__Flak88Damage (00774780): calls Scr_HashName ("buchholz_event7::Flak88Damage"), the script interface's GScr_GetEntVar, ScrCall_ScrEnt_GetTarget, BroLvl_buchholz_GetEntArrayCall_1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Delete
void Bro_buchholz_event7__Flak88Damage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x922078u);  // 00774780 mov ecx, [0x00922078]
    c.eax = R32(c.esp + 0x8u);  // 00774786 mov eax, [esp+0x08]
    ua = c.eax; ub = R32(c.ecx + 0x6ECu);
    Push(c, c.esi);  // 00774790 push esi
    if (ua != ub) goto loc_0077481B;  // 00774791 jnz 0x0077481B
    c.edx = c.esp + 0xCu;  // 00774797 lea edx, [esp+0x0C]
    Push(c, 0x820FBCu);  // 0077479B push 0x820FBC
    Push(c, c.edx);  // 007747A0 push edx
    CallAt(c, 0x0011D890, 0x007747A6);  // 007747A1 call 0x0011D890
    c.eax = R32(c.eax);  // 007747A6 mov eax, [eax]
    c.esi = R32(c.esp + 0x10u);  // 007747A8 mov esi, [esp+0x10]
    Push(c, c.eax);  // 007747AC push eax
    Push(c, 0xE2A210CFu);  // 007747AD push 0xE2A210CF
    Push(c, c.esi);  // 007747B2 push esi
    CallAt(c, R32(0x9221C0u), 0x007747B9);  // 007747B3 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 007747B9 add esp, 0x10
    c.eax = c.esp;  // 007747BC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007747BE mov [esp+0x10], esp
    Push(c, c.eax);  // 007747C2 push eax
    c.ecx = c.esp + 0x10u;  // 007747C3 lea ecx, [esp+0x10]
    CallAt(c, 0x00119E50, 0x007747CC);  // 007747C7 call 0x00119E50
    c.ecx = c.esp + 0x10u;  // 007747CC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007747D0 push ecx
    CallAt(c, 0x00764E40, 0x007747D6);  // 007747D1 call 0x00764E40
    Push(c, 0xCu);  // 007747D6 push 0x0C
    CallAt(c, R32(0x922928u), 0x007747DE);  // 007747D8 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007747DE add esp, 0x0C
    if (c.eax != 0) {  // 007747E3 jz 0x007747FB
        W32(c.eax, 0x7F5BA0u);  // 007747E5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x773CC0u);  // 007747EB mov dword ptr [eax+0x04], 0x773CC0
        c.edx = R32(c.esp + 0xCu);  // 007747F2 mov edx, [esp+0x0C]
        W32(c.eax + 0x8u, c.edx);  // 007747F6 mov [eax+0x08], edx
        goto loc_007747FD;  // 007747F9 jmp 0x007747FD
    }
    c.eax = 0u;  // 007747FB xor eax, eax
loc_007747FD:
    Push(c, 0x0u);  // 007747FD push 0x00
    Push(c, c.eax);  // 007747FF push eax
    c.eax = R32(c.esp + 0x14u);  // 00774800 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00774804 push eax
    Push(c, 0x0u);  // 00774805 push 0x00
    Push(c, 0x0u);  // 00774807 push 0x00
    Push(c, 0x0u);  // 00774809 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00774811);  // 0077480B call [0x0092216C]
    Push(c, c.esi);  // 00774811 push esi
    CallAt(c, R32(0x922540u), 0x00774818);  // 00774812 call [0x00922540]
    c.esp = c.esp + 0x1Cu;  // 00774818 add esp, 0x1C
loc_0077481B:
    c.esi = Pop(c);  // 0077481B pop esi
    return Ret(c);  // 0077481C ret
}

// BroLvl_buchholz_AddObjective (007748B0): calls HashMap_Index_BUCHHOLZ_14 ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, HashMap_Index_BUCHHOLZ_14 ("active"), the script interface's Scr_SetStringByName, 0x760280, the script interface's GScr_ObjectiveCurrent; in an SEH frame, its script strings released
void BroLvl_buchholz_AddObjective(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 007748B0 mov eax, fs:[0x00000000]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 007748B6 movss xmm1, dword ptr [esp+0x08]
    LoadSS(c, 0, R32(0x922EB8u));  // 007748BC movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0xFFFFFFFFu);  // 007748C4 push 0xFFFFFFFF
    Push(c, 0x3689BBu);  // 007748C6 push 0x3689BB
    Push(c, c.eax);  // 007748CB push eax
    W32(c.fs_base, c.esp);  // 007748CC mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007748D3 sub esp, 0x10
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 007748D9 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 007748DD push esi
    if (EvenParity(ua & ub)) goto loc_007748FE;  // 007748DE jp 0x007748FE
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 007748E0 movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 007748E9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007748FE;  // 007748ED jp 0x007748FE
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 007748EF movss xmm1, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 007748F8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00774963;  // 007748FC jnp 0x00774963
loc_007748FE:
    Push(c, 0x83AECCu);  // 007748FE push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00774903 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0077490C);  // 00774907 call 0x0011EB50
    c.ecx = R32(0x922078u);  // 0077490C mov ecx, [0x00922078]
    c.eax = c.esp + 0x24u;  // 00774912 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00774916 push eax
    c.ecx = c.ecx + 0x8D8u;  // 00774917 add ecx, 0x8D8
    W32(c.esp + 0x20u, 0x0u);  // 0077491D mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0078D440, 0x0077492A);  // 00774925 call 0x0078D440
    c.edx = R32(c.esp + 0x2Cu);  // 0077492A mov edx, [esp+0x2C]
    c.eax = R32(c.eax);  // 0077492E mov eax, [eax]
    c.ecx = R32(c.esp + 0x28u);  // 00774930 mov ecx, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 00774934 mov esi, [esp+0x24]
    W32(c.esp + 0xCu, c.edx);  // 00774938 mov [esp+0x0C], edx
    c.edx = c.esp + 0x8u;  // 0077493C lea edx, [esp+0x08]
    Push(c, c.edx);  // 00774940 push edx
    Push(c, c.eax);  // 00774941 push eax
    c.eax = c.esp + 0xCu;  // 00774942 lea eax, [esp+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 00774946 mov [esp+0x10], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0077494A mov ecx, [esp+0x38]
    Push(c, c.eax);  // 0077494E push eax
    Push(c, c.esi);  // 0077494F push esi
    W32(c.esp + 0x20u, c.ecx);  // 00774950 mov [esp+0x20], ecx
    CallAt(c, R32(0x9222B4u), 0x0077495A);  // 00774954 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 0077495A add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0077495D lea ecx, [esp+0x04]
    goto loc_007749A9;  // 00774961 jmp 0x007749A9
loc_00774963:
    Push(c, 0x83AECCu);  // 00774963 push 0x83AECC
    c.ecx = c.esp + 0x2Cu;  // 00774968 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00774971);  // 0077496C call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 00774971 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00774975 push ecx
    c.ecx = R32(0x922078u);  // 00774976 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x8D8u;  // 0077497C add ecx, 0x8D8
    W32(c.esp + 0x20u, 0x1u);  // 00774982 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0078D440, 0x0077498F);  // 0077498A call 0x0078D440
    c.eax = R32(c.eax);  // 0077498F mov eax, [eax]
    c.esi = R32(c.esp + 0x24u);  // 00774991 mov esi, [esp+0x24]
    Push(c, c.eax);  // 00774995 push eax
    c.edx = c.esp + 0x2Cu;  // 00774996 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0077499A push edx
    Push(c, c.esi);  // 0077499B push esi
    CallAt(c, R32(0x9222B0u), 0x007749A2);  // 0077499C call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 007749A2 add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 007749A5 lea ecx, [esp+0x28]
loc_007749A9:
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 007749A9 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007749B6);  // 007749B1 call 0x0011D640
    c.eax = c.esi - 0x1u;  // 007749B6 lea eax, [esi-0x01]
    if (int32_t(c.eax) > int32_t(0xFFFFFFFFu)) {  // 007749BC jle 0x007749C7
        Push(c, c.eax);  // 007749BE push eax
        CallAt(c, 0x00760280, 0x007749C4);  // 007749BF call 0x00760280
        c.esp = c.esp + 0x4u;  // 007749C4 add esp, 0x04
    }
    c.eax = R32(0x922078u);  // 007749C7 mov eax, [0x00922078]
    Push(c, c.esi);  // 007749CC push esi
    W32(c.eax + 0x964u, c.esi);  // 007749CD mov [eax+0x964], esi
    CallAt(c, R32(0x9222D0u), 0x007749D9);  // 007749D3 call [0x009222D0]
    c.ecx = R32(c.esp + 0x18u);  // 007749D9 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007749DD add esp, 0x04
    c.esi = Pop(c);  // 007749E0 pop esi
    W32(c.fs_base, c.ecx);  // 007749E1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 007749E8 add esp, 0x1C
    return Ret(c);  // 007749EB ret
}

// BroLvl_buchholz_ReplaceObjective (007749F0): calls the script interface's Objective_Delete, BroLvl_buchholz_AddObjective, the script interface's Objective_SetOrigin
void BroLvl_buchholz_ReplaceObjective(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 007749F0 mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) != 0) {  // 007749F6 jz 0x00774A39
        c.eax = R32(0x922078u);  // 007749F8 mov eax, [0x00922078]
        c.ecx = R32(c.eax + 0x964u);  // 007749FD mov ecx, [eax+0x964]
        Push(c, c.ecx);  // 00774A03 push ecx
        CallAt(c, R32(0x9222B8u), 0x00774A0A);  // 00774A04 call [0x009222B8]
        c.eax = R32(c.esp + 0x8u);  // 00774A0A mov eax, [esp+0x08]
        c.ecx = R32(c.esp + 0xCu);  // 00774A0E mov ecx, [esp+0x0C]
        c.esp = c.esp - 0x8u;  // 00774A12 sub esp, 0x08
        c.edx = c.esp;  // 00774A15 mov edx, esp
        W32(c.edx, c.eax);  // 00774A17 mov [edx], eax
        c.eax = R32(c.esp + 0x18u);  // 00774A19 mov eax, [esp+0x18]
        W32(c.edx + 0x4u, c.ecx);  // 00774A1D mov [edx+0x04], ecx
        c.ecx = R32(0x922078u);  // 00774A20 mov ecx, [0x00922078]
        W32(c.edx + 0x8u, c.eax);  // 00774A26 mov [edx+0x08], eax
        c.edx = R32(c.ecx + 0x964u);  // 00774A29 mov edx, [ecx+0x964]
        Push(c, c.edx);  // 00774A2F push edx
        CallAt(c, 0x007748B0, 0x00774A35);  // 00774A30 call 0x007748B0
        c.esp = c.esp + 0x10u;  // 00774A35 add esp, 0x10
        return Ret(c);  // 00774A38 ret
    }
    c.ecx = R32(0x922078u);  // 00774A39 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x964u);  // 00774A3F mov edx, [ecx+0x964]
    c.eax = c.esp + 0x4u;  // 00774A45 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00774A49 push eax
    Push(c, c.edx);  // 00774A4A push edx
    CallAt(c, R32(0x9222CCu), 0x00774A51);  // 00774A4B call [0x009222CC]
    c.esp = c.esp + 0x8u;  // 00774A51 add esp, 0x08
    return Ret(c);  // 00774A54 ret
}

// BroLvl_buchholz_ShermanVsPanzer (00774E50): calls ScrCall_ScrEnt_GetModel, BroScr_NormalizeTeamName ("xmodel/v_us_lnd_sherman", "allies", "axis"), the script interface's GScr_UseAnimTree ("panzerIV"), ScrField_Default_6E688ECD, the script interface's Scr_RandomInt, the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrField_Default_8473DD9D, StringMap_Index_PROLOGUE_461120, BroScr_SetWheelSmokeFx ("day"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x1C of an object it holds (the level object for a notify); threads of BroScr_VehicleHealthThink, BroLvl_buchholz_PanzerIVDeath, BroScr_VehicleTurretFireLoop_BUCHHOLZ_2, BroScr_TankStunOnDamage, BroScr_SpawnWheelOrigins; in an SEH frame, its script strings released
void BroLvl_buchholz_ShermanVsPanzer(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00774E50 push 0xFFFFFFFF
    Push(c, 0x3689EFu);  // 00774E52 push 0x3689EF
    c.eax = R32(c.fs_base);  // 00774E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00774E5D push eax
    W32(c.fs_base, c.esp);  // 00774E5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00774E65 push ecx
    Push(c, c.ebx);  // 00774E66 push ebx
    Push(c, c.esi);  // 00774E67 push esi
    c.eax = c.esp + 0x8u;  // 00774E68 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00774E6C push eax
    c.ecx = c.esp + 0x20u;  // 00774E6D lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0x0u);  // 00774E71 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x00119DE0, 0x00774E7E);  // 00774E79 call 0x00119DE0
    Push(c, 0x821020u);  // 00774E7E push 0x821020
    Push(c, c.eax);  // 00774E83 push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00774E84 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D7C0, 0x00774E8E);  // 00774E89 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00774E8E add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00774E91 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00774E95 mov bl, al
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00774E97 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00774EA1);  // 00774E9C call 0x0011D640
    ua = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 00774EA3 push ecx
    W32(c.esp + 0xCu, c.esp);  // 00774EA4 mov [esp+0x0C], esp
    c.ecx = c.esp;  // 00774EA8 mov ecx, esp
    if (ua != 0) {  // 00774EAA jz 0x00774EB3
        Push(c, 0x832084u);  // 00774EAC push 0x832084
        goto loc_00774EB8;  // 00774EB1 jmp 0x00774EB8
    }
    Push(c, 0x83208Cu);  // 00774EB3 push 0x83208C
loc_00774EB8:
    CallAt(c, 0x0011EB50, 0x00774EBD);  // 00774EB8 call 0x0011EB50
    c.esi = R32(c.esp + 0x20u);  // 00774EBD mov esi, [esp+0x20]
    Push(c, c.ecx);  // 00774EC1 push ecx
    c.eax = c.esp;  // 00774EC2 mov eax, esp
    W32(c.eax, c.esi);  // 00774EC4 mov [eax], esi
    W32(c.esp + 0x10u, c.esp);  // 00774EC6 mov [esp+0x10], esp
    CallAt(c, 0x00123470, 0x00774ECF);  // 00774ECA call 0x00123470
    c.esp = c.esp + 0x8u;  // 00774ECF add esp, 0x08
    Push(c, 0x7F499Cu);  // 00774ED2 push 0x7F499C
    c.ecx = c.esp + 0x20u;  // 00774ED7 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00774EE0);  // 00774EDB call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 00774EE0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00774EE4 push ecx
    Push(c, c.esi);  // 00774EE5 push esi
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 00774EE6 mov byte ptr [esp+0x1C], 0x02
    CallAt(c, R32(0x9225F0u), 0x00774EF1);  // 00774EEB call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00774EF1 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00774EF4 lea ecx, [esp+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00774EF8 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00774F02);  // 00774EFD call 0x0011D640
    c.edx = R32(0x922078u);  // 00774F02 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x6ECu);  // 00774F08 mov eax, [edx+0x6EC]
    Push(c, c.eax);  // 00774F0E push eax
    CallAt(c, R32(0x922214u), 0x00774F15);  // 00774F0F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00774F15 add esp, 0x04
    if (c.eax != 0) {  // 00774F1A jz 0x00774F3B
        Push(c, c.ecx);  // 00774F1C push ecx
        c.eax = c.esp;  // 00774F1D mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00774F1F mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 00774F23 mov [eax], esi
        CallAt(c, 0x0012A620, 0x00774F2A);  // 00774F25 call 0x0012A620
        c.ecx = R32(0x922078u);  // 00774F2A mov ecx, [0x00922078]
        c.edx = R32(c.ecx + 0x6ECu);  // 00774F30 mov edx, [ecx+0x6EC]
        c.esp = c.esp + 0x4u;  // 00774F36 add esp, 0x04
        W32(c.eax, c.edx);  // 00774F39 mov [eax], edx
    }
    Push(c, 0x7D0u);  // 00774F3B push 0x7D0
    CallAt(c, R32(0x92222Cu), 0x00774F46);  // 00774F40 call [0x0092222C]
    c.eax = c.eax + 0x1F4u;  // 00774F46 add eax, 0x1F4
    Push(c, c.eax);  // 00774F4B push eax
    Push(c, c.esi);  // 00774F4C push esi
    CallAt(c, R32(0x922B94u), 0x00774F53);  // 00774F4D call [0x00922B94]
    Push(c, 0xCu);  // 00774F53 push 0x0C
    CallAt(c, R32(0x922928u), 0x00774F5B);  // 00774F55 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00774F5B add esp, 0x10
    if (c.eax != 0) {  // 00774F60 jz 0x00774F74
        W32(c.eax, 0x7F5BA0u);  // 00774F62 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14D0A0u);  // 00774F68 mov dword ptr [eax+0x04], 0x14D0A0
        W32(c.eax + 0x8u, c.esi);  // 00774F6F mov [eax+0x08], esi
        goto loc_00774F76;  // 00774F72 jmp 0x00774F76
    }
    c.eax = 0u;  // 00774F74 xor eax, eax
loc_00774F76:
    Push(c, 0x0u);  // 00774F76 push 0x00
    Push(c, c.eax);  // 00774F78 push eax
    Push(c, c.esi);  // 00774F79 push esi
    Push(c, 0x0u);  // 00774F7A push 0x00
    Push(c, 0x0u);  // 00774F7C push 0x00
    Push(c, 0x0u);  // 00774F7E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00774F86);  // 00774F80 call [0x0092216C]
    Push(c, 0xCu);  // 00774F86 push 0x0C
    CallAt(c, R32(0x922928u), 0x00774F8E);  // 00774F88 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00774F8E add esp, 0x1C
    if (c.eax != 0) {  // 00774F93 jz 0x00774FA7
        W32(c.eax, 0x7F5BA0u);  // 00774F95 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76A040u);  // 00774F9B mov dword ptr [eax+0x04], 0x76A040
        W32(c.eax + 0x8u, c.esi);  // 00774FA2 mov [eax+0x08], esi
        goto loc_00774FA9;  // 00774FA5 jmp 0x00774FA9
    }
    c.eax = 0u;  // 00774FA7 xor eax, eax
loc_00774FA9:
    Push(c, 0x0u);  // 00774FA9 push 0x00
    Push(c, c.eax);  // 00774FAB push eax
    Push(c, c.esi);  // 00774FAC push esi
    Push(c, 0x0u);  // 00774FAD push 0x00
    Push(c, 0x0u);  // 00774FAF push 0x00
    Push(c, 0x0u);  // 00774FB1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00774FB9);  // 00774FB3 call [0x0092216C]
    Push(c, 0xCu);  // 00774FB9 push 0x0C
    CallAt(c, R32(0x922928u), 0x00774FC1);  // 00774FBB call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00774FC1 add esp, 0x1C
    if (c.eax != 0) {  // 00774FC6 jz 0x00774FDA
        W32(c.eax, 0x7F5BA0u);  // 00774FC8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x764DE0u);  // 00774FCE mov dword ptr [eax+0x04], 0x764DE0
        W32(c.eax + 0x8u, c.esi);  // 00774FD5 mov [eax+0x08], esi
        goto loc_00774FDC;  // 00774FD8 jmp 0x00774FDC
    }
    c.eax = 0u;  // 00774FDA xor eax, eax
loc_00774FDC:
    Push(c, 0x0u);  // 00774FDC push 0x00
    Push(c, c.eax);  // 00774FDE push eax
    Push(c, c.esi);  // 00774FDF push esi
    Push(c, 0x0u);  // 00774FE0 push 0x00
    Push(c, 0x0u);  // 00774FE2 push 0x00
    Push(c, 0x0u);  // 00774FE4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00774FEC);  // 00774FE6 call [0x0092216C]
    Push(c, 0x10u);  // 00774FEC push 0x10
    CallAt(c, R32(0x922928u), 0x00774FF4);  // 00774FEE call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00774FF4 add esp, 0x1C
    if (c.eax != 0) {  // 00774FF9 jz 0x00775014
        W32(c.eax, 0x7F4A1Cu);  // 00774FFB mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x134A90u);  // 00775001 mov dword ptr [eax+0x04], 0x134A90
        W32(c.eax + 0x8u, c.esi);  // 00775008 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 0077500B mov dword ptr [eax+0x0C], 0x01
        goto loc_00775016;  // 00775012 jmp 0x00775016
    }
    c.eax = 0u;  // 00775014 xor eax, eax
loc_00775016:
    Push(c, 0x0u);  // 00775016 push 0x00
    Push(c, c.eax);  // 00775018 push eax
    Push(c, c.esi);  // 00775019 push esi
    Push(c, 0x0u);  // 0077501A push 0x00
    Push(c, 0x0u);  // 0077501C push 0x00
    Push(c, 0x0u);  // 0077501E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00775026);  // 00775020 call [0x0092216C]
    Push(c, 0xCu);  // 00775026 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077502E);  // 00775028 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0077502E add esp, 0x1C
    if (c.eax != 0) {  // 00775033 jz 0x00775047
        W32(c.eax, 0x7F5BA0u);  // 00775035 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7723D0u);  // 0077503B mov dword ptr [eax+0x04], 0x7723D0
        W32(c.eax + 0x8u, c.esi);  // 00775042 mov [eax+0x08], esi
        goto loc_00775049;  // 00775045 jmp 0x00775049
    }
    c.eax = 0u;  // 00775047 xor eax, eax
loc_00775049:
    Push(c, 0x0u);  // 00775049 push 0x00
    Push(c, c.eax);  // 0077504B push eax
    Push(c, c.esi);  // 0077504C push esi
    Push(c, 0x0u);  // 0077504D push 0x00
    Push(c, 0x0u);  // 0077504F push 0x00
    Push(c, 0x0u);  // 00775051 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00775059);  // 00775053 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00775059 add esp, 0x14
    c.eax = c.esp;  // 0077505C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0077505E mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00775062 mov [eax], esi
    CallAt(c, 0x0012B830, 0x00775069);  // 00775064 call 0x0012B830
    W32(c.eax, 0x10u);  // 00775069 mov dword ptr [eax], 0x10
    c.ecx = R32(0x922078u);  // 0077506F mov ecx, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00775075 add esp, 0x04
    c.eax = c.esp + 0x1Cu;  // 00775078 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0077507C push eax
    c.ecx = c.ecx + 0x57Cu;  // 0077507D add ecx, 0x57C
    W32(c.esp + 0x20u, 0x438C482Fu);  // 00775083 mov dword ptr [esp+0x20], 0x438C482F
    CallAt(c, 0x00461120, 0x00775090);  // 0077508B call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 00775093 jnz 0x007750B7
        Push(c, c.ecx);  // 00775095 push ecx
        c.ecx = c.esp;  // 00775096 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00775098 mov [esp+0x20], esp
        Push(c, 0x7FF364u);  // 0077509C push 0x7FF364
        CallAt(c, 0x0011EB50, 0x007750A6);  // 007750A1 call 0x0011EB50
        Push(c, c.ecx);  // 007750A6 push ecx
        c.eax = c.esp;  // 007750A7 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 007750A9 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 007750AD mov [eax], esi
        CallAt(c, 0x0015D170, 0x007750B4);  // 007750AF call 0x0015D170
        c.esp = c.esp + 0x8u;  // 007750B4 add esp, 0x08
    }
    Push(c, 0xCu);  // 007750B7 push 0x0C
    CallAt(c, R32(0x922928u), 0x007750BF);  // 007750B9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007750BF add esp, 0x04
    if (c.eax != 0) {  // 007750C4 jz 0x007750D8
        W32(c.eax, 0x7F5BA0u);  // 007750C6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1655F0u);  // 007750CC mov dword ptr [eax+0x04], 0x1655F0
        W32(c.eax + 0x8u, c.esi);  // 007750D3 mov [eax+0x08], esi
        goto loc_007750DA;  // 007750D6 jmp 0x007750DA
    }
    c.eax = 0u;  // 007750D8 xor eax, eax
loc_007750DA:
    Push(c, 0x0u);  // 007750DA push 0x00
    Push(c, c.eax);  // 007750DC push eax
    Push(c, c.esi);  // 007750DD push esi
    Push(c, 0x0u);  // 007750DE push 0x00
    Push(c, 0x0u);  // 007750E0 push 0x00
    Push(c, 0x0u);  // 007750E2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007750EA);  // 007750E4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007750EA add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 007750ED lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 007750F1 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007750FE);  // 007750F9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 007750FE mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 00775102 pop esi
    W32(c.fs_base, c.ecx);  // 00775103 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077510A pop ebx
    c.esp = c.esp + 0x10u;  // 0077510B add esp, 0x10
    return Ret(c);  // 0077510E ret
}

// BroLvl_buchholz_AssignStringArray (00775110): calls 0x78D350, DynArray_AssignString_KASSPASS, Scr_Free, the script interface's GScr_IsAlive, the script interface's Scr_RandomIntRange, DynArray_ReserveString_PROLOGUE, the script interface's GScr_PlaySoundWithNotify, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_AssignStringArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00775110 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00775116 push 0xFFFFFFFF
    Push(c, 0x368A01u);  // 00775118 push 0x368A01
    Push(c, c.eax);  // 0077511D push eax
    SetLow8(c.eax, uint32_t(R8(0x92209Cu)));  // 0077511E mov al, byte ptr [0x0092209C]
    W32(c.fs_base, c.esp);  // 00775123 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0077512A sub esp, 0x0C
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 0077512F jnz 0x00775142
        W32(0x92209Cu, R32(0x92209Cu) | 0x1u);  // 00775131 or dword ptr [0x0092209C], 0x01
        c.eax = R32(0x922EC0u);  // 00775138 mov eax, [0x00922EC0]
        W32(0x922098u, c.eax);  // 0077513D mov [0x00922098], eax
    }
    Push(c, c.ebx);  // 00775142 push ebx
    Push(c, c.ebp);  // 00775143 push ebp
    c.ecx = c.esp + 0x28u;  // 00775144 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00775148 push ecx
    c.ecx = R32(0x922078u);  // 00775149 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x87Cu;  // 0077514F add ecx, 0x87C
    CallAt(c, 0x0078D350, 0x0077515A);  // 00775155 call 0x0078D350
    c.ebp = 0u;  // 0077515A xor ebp, ebp
    Push(c, c.eax);  // 0077515C push eax
    c.ecx = c.esp + 0xCu;  // 0077515D lea ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ebp);  // 00775161 mov [esp+0x0C], ebp
    W32(c.esp + 0x10u, c.ebp);  // 00775165 mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 00775169 mov [esp+0x14], ebp
    CallAt(c, 0x0052D4A0, 0x00775172);  // 0077516D call 0x0052D4A0
    c.ebx = R32(c.esp + 0x10u);  // 00775172 mov ebx, [esp+0x10]
    ua = c.ebx; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.ebp);  // 00775178 mov [esp+0x1C], ebp
    if (ua == ub) {  // 0077517C jnz 0x007751AC
        c.eax = R32(c.esp + 0x8u);  // 0077517E mov eax, [esp+0x08]
        ua = c.eax; ub = c.ebp;
        W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00775184 mov dword ptr [esp+0x1C], 0xFFFFFFFF
        if (ua == ub) goto loc_00775269;  // 0077518C jz 0x00775269
        Push(c, c.eax);  // 00775192 push eax
        CallAt(c, 0x002F5E10, 0x00775198);  // 00775193 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00775198 add esp, 0x04
        c.ebp = Pop(c);  // 0077519B pop ebp
        c.ebx = Pop(c);  // 0077519C pop ebx
        c.ecx = R32(c.esp + 0xCu);  // 0077519D mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 007751A1 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x18u;  // 007751A8 add esp, 0x18
        return Ret(c);  // 007751AB ret
    }
    c.edx = R32(c.esp + 0x24u);  // 007751AC mov edx, [esp+0x24]
    Push(c, c.esi);  // 007751B0 push esi
    Push(c, c.edi);  // 007751B1 push edi
    Push(c, c.edx);  // 007751B2 push edx
    CallAt(c, R32(0x922210u), 0x007751B9);  // 007751B3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007751B9 add esp, 0x04
    if (c.eax == 0) goto loc_00775233;  // 007751BE jz 0x00775233
    c.eax = 0u;  // 007751C0 xor eax, eax
    c.esi = 0u;  // 007751C2 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(0x1u)) ? 1u : 0u);  // 007751C7 setnle al
    if (c.eax == c.ebp) goto loc_007751F6;  // 007751CC jz 0x007751F6
    c.edi = c.ebx - 0x1u;  // 007751CE lea edi, [ebx-0x01]
    Push(c, c.edi);  // 007751D1 push edi
    Push(c, c.ebp);  // 007751D2 push ebp
    CallAt(c, R32(0x922234u), 0x007751D9);  // 007751D3 call [0x00922234]
    c.esi = c.eax;  // 007751D9 mov esi, eax
    c.eax = R32(0x922098u);  // 007751DB mov eax, [0x00922098]
    c.esp = c.esp + 0x8u;  // 007751E0 add esp, 0x08
    if (c.esi != c.eax) goto loc_007751F6;  // 007751E5 jnz 0x007751F6
    c.eax = 0u;  // 007751E7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 007751EB setl al
    if (c.eax != c.ebp) {  // 007751F0 jz 0x007751F5
        c.esi = c.esi + 1u;  // 007751F2 inc esi
        goto loc_007751F6;  // 007751F3 jmp 0x007751F6
    }
    c.esi = c.esi - 1u;  // 007751F5 dec esi
loc_007751F6:
    if (c.esi >= c.ebx) {  // 007751F8 jb 0x0077520F
        c.eax = c.esi + 0x4u;  // 007751FA lea eax, [esi+0x04]
        Push(c, c.eax);  // 007751FD push eax
        c.ecx = c.esi + 0x1u;  // 007751FE lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00775201 push ecx
        c.ecx = c.esp + 0x18u;  // 00775202 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x0077520B);  // 00775206 call 0x0045C2E0
        c.ebx = R32(c.esp + 0x18u);  // 0077520B mov ebx, [esp+0x18]
    }
    c.edi = R32(c.esp + 0x10u);  // 0077520F mov edi, [esp+0x10]
    c.edx = R32(c.esp + 0x2Cu);  // 00775213 mov edx, [esp+0x2C]
    Push(c, c.ebp);  // 00775217 push ebp
    c.eax = c.edi + c.esi * 4;  // 00775218 lea eax, [edi+esi*4]
    Push(c, 0xF7458E42u);  // 0077521B push 0xF7458E42
    Push(c, c.eax);  // 00775220 push eax
    Push(c, c.edx);  // 00775221 push edx
    CallAt(c, R32(0x92220Cu), 0x00775228);  // 00775222 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00775228 add esp, 0x10
    W32(0x922098u, c.esi);  // 0077522B mov [0x00922098], esi
    goto loc_00775237;  // 00775231 jmp 0x00775237
loc_00775233:
    c.edi = R32(c.esp + 0x10u);  // 00775233 mov edi, [esp+0x10]
loc_00775237:
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00775239 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua == ub) goto loc_00775267;  // 00775241 jz 0x00775267
    c.ebx = c.edi + c.ebx * 4;  // 00775243 lea ebx, [edi+ebx*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 00775248 mov esi, edi
    if (ua == ub) goto loc_0077525E;  // 0077524A jz 0x0077525E
    c.esp = c.esp;  // 0077524C lea esp, [esp]
loc_00775250:
    c.ecx = c.esi;  // 00775250 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00775257);  // 00775252 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00775257 add esi, 0x04
    if (c.esi != c.ebx) goto loc_00775250;  // 0077525C jnz 0x00775250
loc_0077525E:
    Push(c, c.edi);  // 0077525E push edi
    CallAt(c, 0x002F5E10, 0x00775264);  // 0077525F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00775264 add esp, 0x04
loc_00775267:
    c.edi = Pop(c);  // 00775267 pop edi
    c.esi = Pop(c);  // 00775268 pop esi
loc_00775269:
    c.ecx = R32(c.esp + 0x14u);  // 00775269 mov ecx, [esp+0x14]
    c.ebp = Pop(c);  // 0077526D pop ebp
    c.ebx = Pop(c);  // 0077526E pop ebx
    W32(c.fs_base, c.ecx);  // 0077526F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00775276 add esp, 0x18
    return Ret(c);  // 00775279 ret
}

// BroLvl_buchholz_OriginsThenStrings (007755C0): calls 0x76B4D0, 0x775110
void BroLvl_buchholz_OriginsThenStrings(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 007755C0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 007755C4 push eax
    Push(c, c.ecx);  // 007755C5 push ecx
    Push(c, c.esp);  // 007755C6 push esp
    CallAt(c, 0x0076B4D0, 0x007755CC);  // 007755C7 call 0x0076B4D0
    c.esp = c.esp + 0x4u;  // 007755CC add esp, 0x04
    CallAt(c, 0x00775110, 0x007755D4);  // 007755CF call 0x00775110
    c.esp = c.esp + 0x8u;  // 007755D4 add esp, 0x08
    return Ret(c);  // 007755D7 ret
}

// BroLvl_buchholz_AddObjectiveB (00777270): calls BroLvl_buchholz_AddObjective
void BroLvl_buchholz_AddObjectiveB(X86Context& c) {
    c.ecx = R32(0x922EC4u);  // 00777270 mov ecx, [0x00922EC4]
    c.edx = R32(0x922EC8u);  // 00777276 mov edx, [0x00922EC8]
    c.esp = c.esp - 0xCu;  // 0077727C sub esp, 0x0C
    c.eax = c.esp;  // 0077727F mov eax, esp
    W32(c.eax, c.ecx);  // 00777281 mov [eax], ecx
    c.ecx = R32(0x922ECCu);  // 00777283 mov ecx, [0x00922ECC]
    W32(c.eax + 0x4u, c.edx);  // 00777289 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x10u);  // 0077728C mov edx, [esp+0x10]
    Push(c, c.edx);  // 00777290 push edx
    W32(c.eax + 0x8u, c.ecx);  // 00777291 mov [eax+0x08], ecx
    CallAt(c, 0x007748B0, 0x00777299);  // 00777294 call 0x007748B0
    c.esp = c.esp + 0x10u;  // 00777299 add esp, 0x10
    return Ret(c);  // 0077729C ret
}

// BroLvl_buchholz_ReplaceObjectiveCall (007772A0): calls 0x7749F0
void BroLvl_buchholz_ReplaceObjectiveCall(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 007772A0 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 007772A4 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 007772A5 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 007772A9 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 007772AB mov byte ptr [eax], 0x01
    c.esp = c.esp - 0xCu;  // 007772AE sub esp, 0x0C
    c.eax = c.esp;  // 007772B1 mov eax, esp
    W32(c.eax, c.ecx);  // 007772B3 mov [eax], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 007772B5 mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 007772B9 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 007772BC mov [eax+0x08], ecx
    CallAt(c, 0x007749F0, 0x007772C4);  // 007772BF call 0x007749F0
    c.esp = c.esp + 0x10u;  // 007772C4 add esp, 0x10
    return Ret(c);  // 007772C7 ret
}

// BroLvl_buchholz_Ev2ObjectiveC (00778590): calls the script interface's Scr_QueueNotify, BroLvl_buchholz_GetEntArrayCall_1 ("ev2_objective_c"), the script interface's ScrEnt_GetOrigin, 0x7749F0 (notify hash 0x6051B4F0); sets to 1 the byte +0x910 of an object it holds (the level object for a notify)
void BroLvl_buchholz_Ev2ObjectiveC(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00778590 sub esp, 0x10
    c.eax = R32(0x922078u);  // 00778593 mov eax, [0x00922078]
    W8(c.eax + 0x910u, uint8_t(0x1u));  // 00778598 mov byte ptr [eax+0x910], 0x01
    c.ecx = R32(0x922078u);  // 0077859F mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x4u);  // 007785A5 mov edx, [ecx+0x04]
    Push(c, c.esi);  // 007785A8 push esi
    Push(c, 0x6051B4F0u);  // 007785A9 push 0x6051B4F0
    Push(c, c.edx);  // 007785AE push edx
    CallAt(c, R32(0x9221A4u), 0x007785B5);  // 007785AF call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 007785B5 add esp, 0x04
    c.ecx = c.esp;  // 007785B8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007785BA mov [esp+0x08], esp
    Push(c, 0x821128u);  // 007785BE push 0x821128
    CallAt(c, 0x0011EB50, 0x007785C8);  // 007785C3 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007785C8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007785CC push eax
    CallAt(c, 0x00764E40, 0x007785D2);  // 007785CD call 0x00764E40
    c.ecx = R32(c.eax);  // 007785D2 mov ecx, [eax]
    Push(c, c.ecx);  // 007785D4 push ecx
    c.edx = c.esp + 0x14u;  // 007785D5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007785D9 push edx
    CallAt(c, R32(0x922B20u), 0x007785E0);  // 007785DA call [0x00922B20]
    c.ecx = R32(c.eax);  // 007785E0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007785E2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007785E5 mov eax, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 007785E8 add esp, 0x0C
    c.esi = c.esp;  // 007785EB mov esi, esp
    W8(c.esi, uint8_t(0x1u));  // 007785ED mov byte ptr [esi], 0x01
    c.esp = c.esp - 0xCu;  // 007785F0 sub esp, 0x0C
    c.esi = c.esp;  // 007785F3 mov esi, esp
    W32(c.esi, c.ecx);  // 007785F5 mov [esi], ecx
    W32(c.esi + 0x4u, c.edx);  // 007785F7 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 007785FA mov [esi+0x08], eax
    CallAt(c, 0x007749F0, 0x00778602);  // 007785FD call 0x007749F0
    c.eax = R32(c.esp + 0x28u);  // 00778602 mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00778606 add esp, 0x10
    W32(c.eax, 0x0u);  // 00778609 mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 0077860F pop esi
    c.esp = c.esp + 0x10u;  // 00778610 add esp, 0x10
    return Ret(c);  // 00778613 ret
}

// BroLvl_buchholz_Ev2ObjectiveE (00778620): calls the script interface's Scr_QueueNotify, BroLvl_buchholz_GetEntArrayCall_1 ("ev2_objective_e"), the script interface's ScrEnt_GetOrigin, 0x7749F0 (notify hash 0x6E51B4F0); sets to 1 the byte +0x912 of an object it holds (the level object for a notify)
void BroLvl_buchholz_Ev2ObjectiveE(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00778620 sub esp, 0x10
    c.eax = R32(0x922078u);  // 00778623 mov eax, [0x00922078]
    W8(c.eax + 0x912u, uint8_t(0x1u));  // 00778628 mov byte ptr [eax+0x912], 0x01
    c.ecx = R32(0x922078u);  // 0077862F mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x4u);  // 00778635 mov edx, [ecx+0x04]
    Push(c, c.esi);  // 00778638 push esi
    Push(c, 0x6E51B4F0u);  // 00778639 push 0x6E51B4F0
    Push(c, c.edx);  // 0077863E push edx
    CallAt(c, R32(0x9221A4u), 0x00778645);  // 0077863F call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 00778645 add esp, 0x04
    c.ecx = c.esp;  // 00778648 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077864A mov [esp+0x08], esp
    Push(c, 0x821138u);  // 0077864E push 0x821138
    CallAt(c, 0x0011EB50, 0x00778658);  // 00778653 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00778658 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0077865C push eax
    CallAt(c, 0x00764E40, 0x00778662);  // 0077865D call 0x00764E40
    c.ecx = R32(c.eax);  // 00778662 mov ecx, [eax]
    Push(c, c.ecx);  // 00778664 push ecx
    c.edx = c.esp + 0x14u;  // 00778665 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00778669 push edx
    CallAt(c, R32(0x922B20u), 0x00778670);  // 0077866A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00778670 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00778672 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00778675 mov eax, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 00778678 add esp, 0x0C
    c.esi = c.esp;  // 0077867B mov esi, esp
    W8(c.esi, uint8_t(0x1u));  // 0077867D mov byte ptr [esi], 0x01
    c.esp = c.esp - 0xCu;  // 00778680 sub esp, 0x0C
    c.esi = c.esp;  // 00778683 mov esi, esp
    W32(c.esi, c.ecx);  // 00778685 mov [esi], ecx
    W32(c.esi + 0x4u, c.edx);  // 00778687 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 0077868A mov [esi+0x08], eax
    CallAt(c, 0x007749F0, 0x00778692);  // 0077868D call 0x007749F0
    c.eax = R32(c.esp + 0x28u);  // 00778692 mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00778696 add esp, 0x10
    W32(c.eax, 0x0u);  // 00778699 mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 0077869F pop esi
    c.esp = c.esp + 0x10u;  // 007786A0 add esp, 0x10
    return Ret(c);  // 007786A3 ret
}

// BroLvl_buchholz_AddObjectiveC (007792A0): calls BroLvl_buchholz_AddObjective (3 times)
void BroLvl_buchholz_AddObjectiveC(X86Context& c) {
    Push(c, c.esi);  // 007792A0 push esi
    Push(c, c.edi);  // 007792A1 push edi
    c.edi = R32(c.esp + 0xCu);  // 007792A2 mov edi, [esp+0x0C]
    c.esi = 0u;  // 007792A6 xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_007792DD;  // 007792AA jle 0x007792DD
    c.esp = c.esp;  // 007792AC lea esp, [esp]
loc_007792B0:
    c.ecx = R32(0x922EC4u);  // 007792B0 mov ecx, [0x00922EC4]
    c.edx = R32(0x922EC8u);  // 007792B6 mov edx, [0x00922EC8]
    c.esp = c.esp - 0xCu;  // 007792BC sub esp, 0x0C
    c.eax = c.esp;  // 007792BF mov eax, esp
    W32(c.eax, c.ecx);  // 007792C1 mov [eax], ecx
    c.ecx = R32(0x922ECCu);  // 007792C3 mov ecx, [0x00922ECC]
    W32(c.eax + 0x4u, c.edx);  // 007792C9 mov [eax+0x04], edx
    Push(c, c.esi);  // 007792CC push esi
    W32(c.eax + 0x8u, c.ecx);  // 007792CD mov [eax+0x08], ecx
    CallAt(c, 0x007748B0, 0x007792D5);  // 007792D0 call 0x007748B0
    c.esp = c.esp + 0x10u;  // 007792D5 add esp, 0x10
    c.esi = c.esi + 1u;  // 007792D8 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_007792B0;  // 007792DB jl 0x007792B0
loc_007792DD:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 007792DD mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_0077936A;  // 007792E3 jz 0x0077936A
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 007792E9 movss xmm1, dword ptr [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 007792EF movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 007792FA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0077931E;  // 007792FE jp 0x0077931E
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00779300 movss xmm1, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00779309 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0077931E;  // 0077930D jp 0x0077931E
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0077930F movss xmm1, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00779318 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00779343;  // 0077931C jnp 0x00779343
loc_0077931E:
    c.eax = R32(c.esp + 0x14u);  // 0077931E mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 00779322 mov ecx, [esp+0x18]
    c.esp = c.esp - 0xCu;  // 00779326 sub esp, 0x0C
    c.edx = c.esp;  // 00779329 mov edx, esp
    W32(c.edx, c.eax);  // 0077932B mov [edx], eax
    c.eax = R32(c.esp + 0x28u);  // 0077932D mov eax, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 00779331 mov [edx+0x04], ecx
    Push(c, c.edi);  // 00779334 push edi
    W32(c.edx + 0x8u, c.eax);  // 00779335 mov [edx+0x08], eax
    CallAt(c, 0x007748B0, 0x0077933D);  // 00779338 call 0x007748B0
    c.esp = c.esp + 0x10u;  // 0077933D add esp, 0x10
    c.edi = Pop(c);  // 00779340 pop edi
    c.esi = Pop(c);  // 00779341 pop esi
    return Ret(c);  // 00779342 ret
loc_00779343:
    c.edx = R32(0x922EC4u);  // 00779343 mov edx, [0x00922EC4]
    c.eax = R32(0x922EC8u);  // 00779349 mov eax, [0x00922EC8]
    c.esp = c.esp - 0xCu;  // 0077934E sub esp, 0x0C
    c.ecx = c.esp;  // 00779351 mov ecx, esp
    W32(c.ecx, c.edx);  // 00779353 mov [ecx], edx
    c.edx = R32(0x922ECCu);  // 00779355 mov edx, [0x00922ECC]
    W32(c.ecx + 0x4u, c.eax);  // 0077935B mov [ecx+0x04], eax
    Push(c, c.edi);  // 0077935E push edi
    W32(c.ecx + 0x8u, c.edx);  // 0077935F mov [ecx+0x08], edx
    CallAt(c, 0x007748B0, 0x00779367);  // 00779362 call 0x007748B0
    c.esp = c.esp + 0x10u;  // 00779367 add esp, 0x10
loc_0077936A:
    c.edi = Pop(c);  // 0077936A pop edi
    c.esi = Pop(c);  // 0077936B pop esi
    return Ret(c);  // 0077936C ret
}

// BroLvl_buchholz_FlakGunCrew (00779540): calls ScrCall_ScrEnt_GetTarget (2 times), Scr_GetEntArray, DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's Ent_Set29C, the script interface's GScr_SetEntVar, Scr_HashName ("buchholz_flakgun::GuyDeath"), the script interface's GScr_SetEntVar, Scr_HashName ("buchholz_flakgun::GuyPain"), the script interface's GScr_SetEntVar, ScrField_0032BC4B_BUCHHOLZ, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_1378, the script interface's ScrActor_SetFloat_82c, the script interface's ScrActor_SetInt_7e8, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrField_hasweapon, BroScr_PutGunInHand, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE, ScrField_DC26B4C4_BUCHHOLZ, Scr_Free; sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_FlakGunCrew(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00779540 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00779546 push 0xFFFFFFFF
    Push(c, 0x368BE6u);  // 00779548 push 0x368BE6
    Push(c, c.eax);  // 0077954D push eax
    W32(c.fs_base, c.esp);  // 0077954E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00779555 sub esp, 0x1C
    Push(c, c.ebx);  // 00779558 push ebx
    Push(c, c.ebp);  // 00779559 push ebp
    Push(c, c.esi);  // 0077955A push esi
    Push(c, c.edi);  // 0077955B push edi
    c.edi = R32(c.esp + 0x3Cu);  // 0077955C mov edi, [esp+0x3C]
    Push(c, c.edi);  // 00779560 push edi
    CallAt(c, R32(0x922214u), 0x00779567);  // 00779561 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00779567 add esp, 0x04
    if (c.eax == 0) goto loc_007797EB;  // 0077956C jz 0x007797EB
    c.eax = c.esp + 0x10u;  // 00779572 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00779576 push eax
    c.ecx = c.esp + 0x40u;  // 00779577 lea ecx, [esp+0x40]
    CallAt(c, 0x00119E50, 0x00779580);  // 0077957B call 0x00119E50
    c.ecx = R32(c.eax);  // 00779580 mov ecx, [eax]
    c.esi = 0u;  // 00779582 xor esi, esi
    ua = c.ecx; ub = c.esi;
    c.ecx = c.esp + 0x10u;  // 00779586 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0077958A setz bl
    CallAt(c, 0x0011D640, 0x00779592);  // 0077958D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_007797EB;  // 00779594 jnz 0x007797EB
    W32(c.esp + 0x20u, c.esi);  // 0077959A mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 0077959E mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 007795A2 mov [esp+0x28], esi
    c.ecx = c.esp + 0x10u;  // 007795A6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007795AA push ecx
    c.ecx = c.esp + 0x40u;  // 007795AB lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.esi);  // 007795AF mov [esp+0x38], esi
    CallAt(c, 0x00119E50, 0x007795B8);  // 007795B3 call 0x00119E50
    Push(c, c.esi);  // 007795B8 push esi
    c.edx = c.esp + 0x24u;  // 007795B9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 007795BD push edx
    c.ecx = 0xD786B4Cu;  // 007795BE mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 007795C3 push ecx
    Push(c, c.eax);  // 007795C4 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 007795C5 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x007795CF);  // 007795CA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 007795CF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 007795D2 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 007795D6 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x007795DF);  // 007795DA call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 007795DF mov ecx, [esp+0x28]
    c.ebp = 0u;  // 007795E3 xor ebp, ebp
    c.eax = 0u;  // 007795E5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 007795E9 setnle al
    W32(c.esp + 0x10u, c.ebp);  // 007795EC mov [esp+0x10], ebp
    if (c.eax == c.esi) goto loc_007797D2;  // 007795F2 jz 0x007797D2
loc_007795F8:
    c.eax = 0u;  // 007795F8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(0x2u)) ? 1u : 0u);  // 007795FD setnle al
    if (c.eax == c.esi) {  // 00779602 jnz 0x007797BE
        if (c.ebp >= c.ecx) {  // 0077960A jb 0x0077961D
            c.ecx = c.ebp + 0x4u;  // 0077960C lea ecx, [ebp+0x04]
            Push(c, c.ecx);  // 0077960F push ecx
            c.edx = c.ebp + 0x1u;  // 00779610 lea edx, [ebp+0x01]
            Push(c, c.edx);  // 00779613 push edx
            c.ecx = c.esp + 0x28u;  // 00779614 lea ecx, [esp+0x28]
            CallAt(c, 0x00015A90, 0x0077961D);  // 00779618 call 0x00015A90
        }
        c.eax = R32(c.esp + 0x20u);  // 0077961D mov eax, [esp+0x20]
        c.ebx = c.ebp * 4;  // 00779621 lea ebx, [ebp*4]
        c.eax = c.eax + c.ebx;  // 00779628 add eax, ebx
        c.eax = R32(c.eax);  // 0077962A mov eax, [eax]
        Push(c, c.esi);  // 0077962C push esi
        Push(c, c.eax);  // 0077962D push eax
        CallAt(c, R32(0x922520u), 0x00779634);  // 0077962E call [0x00922520]
        c.esi = c.eax;  // 00779634 mov esi, eax
        Push(c, c.esi);  // 00779636 push esi
        CallAt(c, R32(0x922214u), 0x0077963D);  // 00779637 call [0x00922214]
        c.esp = c.esp + 0xCu;  // 0077963D add esp, 0x0C
        if (c.eax != 0) {  // 00779642 jz 0x007797A4
            SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 00779648 mov al, byte ptr [esp+0x44]
            if ((c.eax & 0xFF) != 0) {  // 0077964E jz 0x0077965C
                Push(c, 0x0u);  // 00779650 push 0x00
                Push(c, c.esi);  // 00779652 push esi
                CallAt(c, R32(0x92255Cu), 0x00779659);  // 00779653 call [0x0092255C]
                c.esp = c.esp + 0x8u;  // 00779659 add esp, 0x08
            }
            c.eax = R32(c.esp + 0x40u);  // 0077965C mov eax, [esp+0x40]
            if (c.eax != R32(0x922EB4u)) {  // 00779666 jz 0x00779678
                Push(c, c.eax);  // 00779668 push eax
                Push(c, 0x6730AE8u);  // 00779669 push 0x6730AE8
                Push(c, c.esi);  // 0077966E push esi
                CallAt(c, R32(0x9221BCu), 0x00779675);  // 0077966F call [0x009221BC]
                c.esp = c.esp + 0xCu;  // 00779675 add esp, 0x0C
            }
            c.ecx = c.esp + 0x14u;  // 00779678 lea ecx, [esp+0x14]
            Push(c, 0x821164u);  // 0077967C push 0x821164
            Push(c, c.ecx);  // 00779681 push ecx
            CallAt(c, 0x0011D890, 0x00779687);  // 00779682 call 0x0011D890
            c.eax = R32(c.eax);  // 00779687 mov eax, [eax]
            Push(c, c.eax);  // 00779689 push eax
            Push(c, 0x6730AE8u);  // 0077968A push 0x6730AE8
            Push(c, c.esi);  // 0077968F push esi
            CallAt(c, R32(0x9221BCu), 0x00779696);  // 00779690 call [0x009221BC]
            c.edx = c.esp + 0x2Cu;  // 00779696 lea edx, [esp+0x2C]
            Push(c, 0x821148u);  // 0077969A push 0x821148
            Push(c, c.edx);  // 0077969F push edx
            CallAt(c, 0x0011D890, 0x007796A5);  // 007796A0 call 0x0011D890
            c.eax = R32(c.eax);  // 007796A5 mov eax, [eax]
            Push(c, c.eax);  // 007796A7 push eax
            Push(c, 0xCE270885u);  // 007796A8 push 0xCE270885
            Push(c, c.esi);  // 007796AD push esi
            CallAt(c, R32(0x9221BCu), 0x007796B4);  // 007796AE call [0x009221BC]
            c.esp = c.esp + 0x24u;  // 007796B4 add esp, 0x24
            c.eax = c.esp;  // 007796B7 mov eax, esp
            W32(c.esp + 0x20u, c.esp);  // 007796B9 mov [esp+0x20], esp
            W32(c.eax, c.esi);  // 007796BD mov [eax], esi
            CallAt(c, 0x00763BD0, 0x007796C4);  // 007796BF call 0x00763BD0
            Push(c, 0x1u);  // 007796C4 push 0x01
            Push(c, c.esi);  // 007796C6 push esi
            W32(c.eax, c.edi);  // 007796C7 mov [eax], edi
            CallAt(c, R32(0x922E0Cu), 0x007796CF);  // 007796C9 call [0x00922E0C]
            Push(c, 0x0u);  // 007796CF push 0x00
            Push(c, c.esi);  // 007796D1 push esi
            CallAt(c, R32(0x922D94u), 0x007796D8);  // 007796D2 call [0x00922D94]
            Push(c, 0x47800000u);  // 007796D8 push 0x47800000
            Push(c, c.esi);  // 007796DD push esi
            CallAt(c, R32(0x922C8Cu), 0x007796E4);  // 007796DE call [0x00922C8C]
            Push(c, 0x1u);  // 007796E4 push 0x01
            Push(c, c.esi);  // 007796E6 push esi
            CallAt(c, R32(0x922D14u), 0x007796ED);  // 007796E7 call [0x00922D14]
            Push(c, c.edi);  // 007796ED push edi
            CallAt(c, 0x0011DB20, 0x007796F3);  // 007796EE call 0x0011DB20
            c.esp = c.esp + 0x28u;  // 007796F3 add esp, 0x28
            if (c.eax == 0) {  // 007796F8 jnz 0x007796FF
                c.eax = 0x922E94u;  // 007796FA mov eax, 0x922E94
            }
            Push(c, 0x5E241A2Au);  // 007796FF push 0x5E241A2A
            c.ecx = c.eax;  // 00779704 mov ecx, eax
            CallAt(c, 0x0045CD50, 0x0077970B);  // 00779706 call 0x0045CD50
            c.edi = c.eax;  // 0077970B mov edi, eax
            if (c.ebp >= R32(c.edi + 0x8u)) {  // 00779710 jb 0x00779721
                c.eax = c.ebp + 0x4u;  // 00779712 lea eax, [ebp+0x04]
                Push(c, c.eax);  // 00779715 push eax
                c.ecx = c.ebp + 0x1u;  // 00779716 lea ecx, [ebp+0x01]
                Push(c, c.ecx);  // 00779719 push ecx
                c.ecx = c.edi;  // 0077971A mov ecx, edi
                CallAt(c, 0x00015A90, 0x00779721);  // 0077971C call 0x00015A90
            }
            c.eax = R32(c.edi);  // 00779721 mov eax, [edi]
            c.eax = c.eax + c.ebx;  // 00779723 add eax, ebx
            Push(c, c.ecx);  // 00779725 push ecx
            W32(c.eax, c.esi);  // 00779726 mov [eax], esi
            c.eax = c.esp;  // 00779728 mov eax, esp
            W32(c.esp + 0x20u, c.esp);  // 0077972A mov [esp+0x20], esp
            W32(c.eax, c.esi);  // 0077972E mov [eax], esi
            CallAt(c, 0x001951F0, 0x00779735);  // 00779730 call 0x001951F0
            W32(c.eax, 0x0u);  // 00779735 mov dword ptr [eax], 0x00
            c.esp = c.esp + 0x4u;  // 0077973B add esp, 0x04
            c.eax = 0x36B1A5u;  // 0077973E mov eax, 0x36B1A5
            Push(c, c.eax);  // 00779743 push eax
            Push(c, c.ecx);  // 00779744 push ecx
            c.eax = c.esp;  // 00779745 mov eax, esp
            W32(c.esp + 0x24u, c.esp);  // 00779747 mov [esp+0x24], esp
            W32(c.eax, c.esi);  // 0077974B mov [eax], esi
            CallAt(c, 0x001AD3F0, 0x00779752);  // 0077974D call 0x001AD3F0
            c.esp = c.esp + 0x8u;  // 00779752 add esp, 0x08
            c.edx = c.esp + 0x10u;  // 00779755 lea edx, [esp+0x10]
            Push(c, c.edx);  // 00779759 push edx
            c.eax = c.esp + 0x40u;  // 0077975A lea eax, [esp+0x40]
            Push(c, c.eax);  // 0077975E push eax
            Push(c, c.ecx);  // 0077975F push ecx
            c.eax = c.esp;  // 00779760 mov eax, esp
            W32(c.esp + 0x28u, c.esp);  // 00779762 mov [esp+0x28], esp
            Push(c, 0x778860u);  // 00779766 push 0x778860
            Push(c, 0x0u);  // 0077976B push 0x00
            Push(c, 0x0u);  // 0077976D push 0x00
            Push(c, 0x0u);  // 0077976F push 0x00
            Push(c, 0x0u);  // 00779771 push 0x00
            W32(c.eax, c.esi);  // 00779773 mov [eax], esi
            CallAt(c, 0x0045AD90, 0x0077977A);  // 00779775 call 0x0045AD90
            c.esp = c.esp + 0x20u;  // 0077977A add esp, 0x20
            c.ecx = c.esp + 0x3Cu;  // 0077977D lea ecx, [esp+0x3C]
            Push(c, c.ecx);  // 00779781 push ecx
            Push(c, c.ecx);  // 00779782 push ecx
            c.eax = c.esp;  // 00779783 mov eax, esp
            W32(c.esp + 0x24u, c.esp);  // 00779785 mov [esp+0x24], esp
            Push(c, 0x779060u);  // 00779789 push 0x779060
            Push(c, 0x0u);  // 0077978E push 0x00
            Push(c, 0x0u);  // 00779790 push 0x00
            Push(c, 0x0u);  // 00779792 push 0x00
            Push(c, 0x0u);  // 00779794 push 0x00
            W32(c.eax, c.esi);  // 00779796 mov [eax], esi
            CallAt(c, 0x0045A6D0, 0x0077979D);  // 00779798 call 0x0045A6D0
            c.edi = R32(c.esp + 0x58u);  // 0077979D mov edi, [esp+0x58]
            c.esp = c.esp + 0x1Cu;  // 007797A1 add esp, 0x1C
        }
        Push(c, c.ecx);  // 007797A4 push ecx
        c.eax = c.esp;  // 007797A5 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 007797A7 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 007797AB mov [eax], edi
        CallAt(c, 0x00763720, 0x007797B2);  // 007797AD call 0x00763720
        c.esp = c.esp + 0x4u;  // 007797B2 add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 007797B5 mov byte ptr [eax], 0x01
        c.ecx = R32(c.esp + 0x28u);  // 007797B8 mov ecx, [esp+0x28]
        c.esi = 0u;  // 007797BC xor esi, esi
    }
    c.ebp = c.ebp + 1u;  // 007797BE inc ebp
    c.eax = 0u;  // 007797BF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.ecx)) ? 1u : 0u);  // 007797C3 setl al
    W32(c.esp + 0x10u, c.ebp);  // 007797C6 mov [esp+0x10], ebp
    if (c.eax != c.esi) goto loc_007795F8;  // 007797CC jnz 0x007795F8
loc_007797D2:
    c.eax = R32(c.esp + 0x20u);  // 007797D2 mov eax, [esp+0x20]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007797D8 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua == ub) goto loc_007797EB;  // 007797E0 jz 0x007797EB
    Push(c, c.eax);  // 007797E2 push eax
    CallAt(c, 0x002F5E10, 0x007797E8);  // 007797E3 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 007797E8 add esp, 0x04
loc_007797EB:
    c.ecx = R32(c.esp + 0x2Cu);  // 007797EB mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 007797EF pop edi
    c.esi = Pop(c);  // 007797F0 pop esi
    c.ebp = Pop(c);  // 007797F1 pop ebp
    W32(c.fs_base, c.ecx);  // 007797F2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007797F9 pop ebx
    c.esp = c.esp + 0x28u;  // 007797FA add esp, 0x28
    return Ret(c);  // 007797FD ret
}

// BroLvl_buchholz_AddObjectiveDefaultA (00779D80): calls 0x7792A0
void BroLvl_buchholz_AddObjectiveDefaultA(X86Context& c) {
    c.ecx = R32(0x922EC4u);  // 00779D80 mov ecx, [0x00922EC4]
    c.edx = R32(0x922EC8u);  // 00779D86 mov edx, [0x00922EC8]
    c.esp = c.esp - 0xCu;  // 00779D8C sub esp, 0x0C
    c.eax = c.esp;  // 00779D8F mov eax, esp
    W32(c.eax, c.ecx);  // 00779D91 mov [eax], ecx
    c.ecx = R32(0x922ECCu);  // 00779D93 mov ecx, [0x00922ECC]
    W32(c.eax + 0x4u, c.edx);  // 00779D99 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x10u);  // 00779D9C mov edx, [esp+0x10]
    Push(c, c.ecx);  // 00779DA0 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00779DA1 mov [eax+0x08], ecx
    c.eax = c.esp;  // 00779DA4 mov eax, esp
    Push(c, c.edx);  // 00779DA6 push edx
    W8(c.eax, uint8_t(0x1u));  // 00779DA7 mov byte ptr [eax], 0x01
    CallAt(c, 0x007792A0, 0x00779DAF);  // 00779DAA call 0x007792A0
    c.esp = c.esp + 0x14u;  // 00779DAF add esp, 0x14
    return Ret(c);  // 00779DB2 ret
}

// BroLvl_buchholz_AddObjectiveDefaultB (00779DC0): calls 0x7792A0
void BroLvl_buchholz_AddObjectiveDefaultB(X86Context& c) {
    c.ecx = R32(0x922EC4u);  // 00779DC0 mov ecx, [0x00922EC4]
    c.edx = R32(0x922EC8u);  // 00779DC6 mov edx, [0x00922EC8]
    c.esp = c.esp - 0xCu;  // 00779DCC sub esp, 0x0C
    c.eax = c.esp;  // 00779DCF mov eax, esp
    W32(c.eax, c.ecx);  // 00779DD1 mov [eax], ecx
    c.ecx = R32(0x922ECCu);  // 00779DD3 mov ecx, [0x00922ECC]
    W32(c.eax + 0x4u, c.edx);  // 00779DD9 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x14u);  // 00779DDC mov edx, [esp+0x14]
    W32(c.eax + 0x8u, c.ecx);  // 00779DE0 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x10u);  // 00779DE3 mov eax, [esp+0x10]
    Push(c, c.edx);  // 00779DE7 push edx
    Push(c, c.eax);  // 00779DE8 push eax
    CallAt(c, 0x007792A0, 0x00779DEE);  // 00779DE9 call 0x007792A0
    c.esp = c.esp + 0x14u;  // 00779DEE add esp, 0x14
    return Ret(c);  // 00779DF1 ret
}

// BroLvl_buchholz_PanzerIVLoop (00779E00): calls Scr_GetEntArray, DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize ("panzeriv"), ScrField_script_uniquename, DynArray_Resize, ScrField_script_health, DynArray_Resize, ScrField_script_delay, Scr_StartThread_ent_str_str_f_f_b_BUCHHOLZ, the script interface's GScr_PlaySoundWithNotify, Scr_Free; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_PanzerIVLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00779E00 push 0xFFFFFFFF
    Push(c, 0x368C4Au);  // 00779E02 push 0x368C4A
    c.eax = R32(c.fs_base);  // 00779E07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00779E0D push eax
    W32(c.fs_base, c.esp);  // 00779E0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00779E15 sub esp, 0x24
    Push(c, c.ebx);  // 00779E18 push ebx
    Push(c, c.ebp);  // 00779E19 push ebp
    Push(c, c.esi);  // 00779E1A push esi
    Push(c, c.edi);  // 00779E1B push edi
    c.ebx = 0u;  // 00779E1C xor ebx, ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00779E1E mov [esp+0x3C], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00779E22 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00779E26 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00779E2A mov [esp+0x30], ebx
    Push(c, c.ebx);  // 00779E2E push ebx
    c.ecx = c.esp + 0x2Cu;  // 00779E2F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00779E33 push ecx
    c.eax = 0xD786B4Cu;  // 00779E34 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00779E39 push eax
    c.edx = c.esp + 0x54u;  // 00779E3A lea edx, [esp+0x54]
    Push(c, c.edx);  // 00779E3E push edx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00779E3F mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011F5D0, 0x00779E49);  // 00779E44 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x40u);  // 00779E49 mov ecx, [esp+0x40]
    c.eax = 0u;  // 00779E4D xor eax, eax
    c.esp = c.esp + 0x10u;  // 00779E4F add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00779E54 setnle al
    if (c.eax == c.ebx) goto loc_00779FE0;  // 00779E59 jz 0x00779FE0
    c.edi = 0u;  // 00779E5F xor edi, edi
    c.esi = 0x1u;  // 00779E61 mov esi, 0x01
loc_00779E66:
    c.eax = R32(0x922078u);  // 00779E66 mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 00779E6D jz 0x00779E78
        c.eax = c.eax + 0x4u;  // 00779E6F add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 00779E72 mov [esp+0x10], eax
        goto loc_00779E7C;  // 00779E76 jmp 0x00779E7C
    }
    W32(c.esp + 0x10u, c.ebx);  // 00779E78 mov [esp+0x10], ebx
loc_00779E7C:
    c.ebx = c.esi - 0x1u;  // 00779E7C lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00779E81 jnb 0x00779E8C
        c.eax = R32(c.esp + 0x28u);  // 00779E83 mov eax, [esp+0x28]
        c.ecx = c.edi + c.eax * 1;  // 00779E87 lea ecx, [edi+eax*1]
        goto loc_00779EA1;  // 00779E8A jmp 0x00779EA1
    }
    c.ecx = c.esi + 0x3u;  // 00779E8C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00779E8F push ecx
    Push(c, c.esi);  // 00779E90 push esi
    c.ecx = c.esp + 0x30u;  // 00779E91 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00779E9A);  // 00779E95 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00779E9A mov edx, [esp+0x28]
    c.ecx = c.edi + c.edx * 1;  // 00779E9E lea ecx, [edi+edx*1]
loc_00779EA1:
    c.eax = c.esp + 0x20u;  // 00779EA1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00779EA5 push eax
    CallAt(c, 0x00119E50, 0x00779EAB);  // 00779EA6 call 0x00119E50
    W32(c.esp + 0x14u, c.eax);  // 00779EAB mov [esp+0x14], eax
    Push(c, 0x7F755Cu);  // 00779EAF push 0x7F755C
    c.ecx = c.esp + 0x20u;  // 00779EB4 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00779EB8 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011EB50, 0x00779EC2);  // 00779EBD call 0x0011EB50
    W32(c.esp + 0x18u, c.eax);  // 00779EC2 mov [esp+0x18], eax
    ua = c.ebx; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00779ECA mov byte ptr [esp+0x3C], 0x04
    if (ua < ub) {  // 00779ECF jnb 0x00779EDA
        c.ecx = R32(c.esp + 0x28u);  // 00779ED1 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 00779ED5 lea eax, [edi+ecx*1]
        goto loc_00779EEE;  // 00779ED8 jmp 0x00779EEE
    }
    c.edx = c.esi + 0x3u;  // 00779EDA lea edx, [esi+0x03]
    Push(c, c.edx);  // 00779EDD push edx
    Push(c, c.esi);  // 00779EDE push esi
    c.ecx = c.esp + 0x30u;  // 00779EDF lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00779EE8);  // 00779EE3 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00779EE8 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 00779EEC add eax, edi
loc_00779EEE:
    c.edx = R32(c.eax);  // 00779EEE mov edx, [eax]
    Push(c, c.ecx);  // 00779EF0 push ecx
    c.ecx = c.esp;  // 00779EF1 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00779EF3 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 00779EF7 mov [ecx], edx
    CallAt(c, 0x0018E790, 0x00779EFE);  // 00779EF9 call 0x0018E790
    c.ebp = c.eax;  // 00779EFE mov ebp, eax
    c.eax = R32(c.esp + 0x34u);  // 00779F00 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00779F04 add esp, 0x04
    if (c.ebx < c.eax) {  // 00779F09 jnb 0x00779F13
        c.eax = R32(c.esp + 0x28u);  // 00779F0B mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 00779F0F add eax, edi
        goto loc_00779F28;  // 00779F11 jmp 0x00779F28
    }
    c.ecx = c.esi + 0x3u;  // 00779F13 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00779F16 push ecx
    Push(c, c.esi);  // 00779F17 push esi
    c.ecx = c.esp + 0x30u;  // 00779F18 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00779F21);  // 00779F1C call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00779F21 mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 00779F25 lea eax, [edi+edx*1]
loc_00779F28:
    c.eax = R32(c.eax);  // 00779F28 mov eax, [eax]
    Push(c, c.ebp);  // 00779F2A push ebp
    Push(c, c.ecx);  // 00779F2B push ecx
    c.ecx = c.esp;  // 00779F2C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00779F2E mov [esp+0x2C], esp
    W32(c.ecx, c.eax);  // 00779F32 mov [ecx], eax
    CallAt(c, 0x00196740, 0x00779F39);  // 00779F34 call 0x00196740
    c.ebp = c.eax;  // 00779F39 mov ebp, eax
    c.eax = R32(c.esp + 0x38u);  // 00779F3B mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00779F3F add esp, 0x04
    if (c.ebx < c.eax) {  // 00779F44 jnb 0x00779F4E
        c.ecx = R32(c.esp + 0x2Cu);  // 00779F46 mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.edi;  // 00779F4A add ecx, edi
        goto loc_00779F63;  // 00779F4C jmp 0x00779F63
    }
    c.edx = c.esi + 0x3u;  // 00779F4E lea edx, [esi+0x03]
    Push(c, c.edx);  // 00779F51 push edx
    Push(c, c.esi);  // 00779F52 push esi
    c.ecx = c.esp + 0x34u;  // 00779F53 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00779F5C);  // 00779F57 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00779F5C mov eax, [esp+0x2C]
    c.ecx = c.edi + c.eax * 1;  // 00779F60 lea ecx, [edi+eax*1]
loc_00779F63:
    Push(c, c.ebp);  // 00779F63 push ebp
    Push(c, c.ecx);  // 00779F64 push ecx
    c.ecx = R32(c.ecx);  // 00779F65 mov ecx, [ecx]
    c.eax = c.esp;  // 00779F67 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00779F69 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00779F6D mov [eax], ecx
    CallAt(c, 0x00190E70, 0x00779F74);  // 00779F6F call 0x00190E70
    c.edx = R32(c.esp + 0x20u);  // 00779F74 mov edx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00779F78 add esp, 0x04
    Push(c, c.eax);  // 00779F7B push eax
    c.eax = R32(c.esp + 0x24u);  // 00779F7C mov eax, [esp+0x24]
    Push(c, c.edx);  // 00779F80 push edx
    Push(c, c.eax);  // 00779F81 push eax
    Push(c, c.ecx);  // 00779F82 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 00779F83 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 00779F87 mov edx, [ecx]
    c.eax = c.esp;  // 00779F89 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00779F8B mov [esp+0x3C], esp
    Push(c, 0x779450u);  // 00779F8F push 0x779450
    Push(c, 0x0u);  // 00779F94 push 0x00
    Push(c, 0x0u);  // 00779F96 push 0x00
    Push(c, 0x0u);  // 00779F98 push 0x00
    Push(c, 0x0u);  // 00779F9A push 0x00
    W32(c.eax, c.edx);  // 00779F9C mov [eax], edx
    CallAt(c, 0x0078A840, 0x00779FA3);  // 00779F9E call 0x0078A840
    c.esp = c.esp + 0x2Cu;  // 00779FA3 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 00779FA6 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00779FAA mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x00779FB4);  // 00779FAF call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00779FB4 lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00779FB8 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x00779FC2);  // 00779FBD call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00779FC2 mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 00779FC6 inc esi
    c.edx = 0u;  // 00779FC7 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00779FC9 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00779FCC add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00779FD1 setl dl
    c.ebx = 0u;  // 00779FD4 xor ebx, ebx
    c.eax = c.edx;  // 00779FD6 mov eax, edx
    if (c.eax != 0) goto loc_00779E66;  // 00779FDA jnz 0x00779E66
loc_00779FE0:
    if (R32(c.esp + 0x4Cu) != c.ebx) {  // 00779FE4 jz 0x0077A001
        c.ecx = R32(0x92208Cu);  // 00779FE6 mov ecx, [0x0092208C]
        Push(c, c.ebx);  // 00779FEC push ebx
        Push(c, 0xF7458E42u);  // 00779FED push 0xF7458E42
        c.eax = c.esp + 0x54u;  // 00779FF2 lea eax, [esp+0x54]
        Push(c, c.eax);  // 00779FF6 push eax
        Push(c, c.ecx);  // 00779FF7 push ecx
        CallAt(c, R32(0x92220Cu), 0x00779FFE);  // 00779FF8 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 00779FFE add esp, 0x10
    }
    c.eax = R32(c.esp + 0x28u);  // 0077A001 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0077A007 mov byte ptr [esp+0x3C], 0x01
    if (ua != ub) {  // 0077A00C jz 0x0077A017
        Push(c, c.eax);  // 0077A00E push eax
        CallAt(c, 0x002F5E10, 0x0077A014);  // 0077A00F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077A014 add esp, 0x04
    }
    c.ecx = c.esp + 0x48u;  // 0077A017 lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0077A01B mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0077A025);  // 0077A020 call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 0077A025 lea ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0077A029 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077A036);  // 0077A031 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0077A036 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0077A03A pop edi
    c.esi = Pop(c);  // 0077A03B pop esi
    c.ebp = Pop(c);  // 0077A03C pop ebp
    W32(c.fs_base, c.ecx);  // 0077A03D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077A044 pop ebx
    c.esp = c.esp + 0x30u;  // 0077A045 add esp, 0x30
    return Ret(c);  // 0077A048 ret
}

// BroLvl_buchholz_StartEntIntIntBoolThread (0077A630): calls Scr_StartThread_ent_i_i_b_BUCHHOLZ; sets to 1 the byte +0x27 of an object it holds (the level object for a notify)
void BroLvl_buchholz_StartEntIntIntBoolThread(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0077A630 sub esp, 0x08
    c.edx = R32(0x922078u);  // 0077A633 mov edx, [0x00922078]
    c.eax = c.esp + 0x3u;  // 0077A639 lea eax, [esp+0x03]
    Push(c, c.eax);  // 0077A63D push eax
    c.ecx = c.esp + 0x8u;  // 0077A63E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077A642 push ecx
    c.edx = c.edx + 0x918u;  // 0077A643 add edx, 0x918
    Push(c, c.edx);  // 0077A649 push edx
    Push(c, c.ecx);  // 0077A64A push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0077A64B mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 0077A64F mov eax, esp
    Push(c, 0x77A330u);  // 0077A651 push 0x77A330
    Push(c, 0x0u);  // 0077A656 push 0x00
    Push(c, 0x0u);  // 0077A658 push 0x00
    Push(c, 0x0u);  // 0077A65A push 0x00
    Push(c, 0x0u);  // 0077A65C push 0x00
    W8(c.esp + 0x27u, uint8_t(0x1u));  // 0077A65E mov byte ptr [esp+0x27], 0x01
    W32(c.esp + 0x28u, 0xDAA5B575u);  // 0077A663 mov dword ptr [esp+0x28], 0xDAA5B575
    W32(c.eax, c.ecx);  // 0077A66B mov [eax], ecx
    CallAt(c, 0x0078AA40, 0x0077A672);  // 0077A66D call 0x0078AA40
    c.esp = c.esp + 0x2Cu;  // 0077A672 add esp, 0x2C
    return Ret(c);  // 0077A675 ret
}

// BroLvl_buchholz_EndOnSetHealth (0077AAB0): calls the script interface's Scr_EndOn (2 times), the script interface's ScrEnt_SetHealth, BroLvl_buchholz_FlakGunCrew, Scr_StartThreadFunctor1
void BroLvl_buchholz_EndOnSetHealth(X86Context& c) {
    Push(c, c.esi);  // 0077AAB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0077AAB1 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 0077AAB5 push 0x6730AE8
    Push(c, c.esi);  // 0077AABA push esi
    CallAt(c, R32(0x922188u), 0x0077AAC1);  // 0077AABB call [0x00922188]
    Push(c, 0xA79D83C5u);  // 0077AAC1 push 0xA79D83C5
    Push(c, c.esi);  // 0077AAC6 push esi
    CallAt(c, R32(0x922188u), 0x0077AACD);  // 0077AAC7 call [0x00922188]
    Push(c, 0x3E8u);  // 0077AACD push 0x3E8
    Push(c, c.esi);  // 0077AAD2 push esi
    CallAt(c, R32(0x922B94u), 0x0077AAD9);  // 0077AAD3 call [0x00922B94]
    c.esp = c.esp + 0x14u;  // 0077AAD9 add esp, 0x14
    c.eax = c.esp;  // 0077AADC mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0077AADE mov byte ptr [eax], 0x00
    c.eax = R32(0x922E88u);  // 0077AAE1 mov eax, [0x00922E88]
    Push(c, c.eax);  // 0077AAE6 push eax
    Push(c, c.ecx);  // 0077AAE7 push ecx
    c.eax = c.esp;  // 0077AAE8 mov eax, esp
    W32(c.eax, c.esi);  // 0077AAEA mov [eax], esi
    CallAt(c, 0x00779540, 0x0077AAF1);  // 0077AAEC call 0x00779540
    c.esp = c.esp + 0x8u;  // 0077AAF1 add esp, 0x08
    c.eax = c.esp;  // 0077AAF4 mov eax, esp
    Push(c, 0x77A680u);  // 0077AAF6 push 0x77A680
    Push(c, 0x0u);  // 0077AAFB push 0x00
    Push(c, 0x0u);  // 0077AAFD push 0x00
    Push(c, 0x0u);  // 0077AAFF push 0x00
    Push(c, 0x0u);  // 0077AB01 push 0x00
    W32(c.eax, c.esi);  // 0077AB03 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0077AB0A);  // 0077AB05 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0077AB0A add esp, 0x18
    c.esi = Pop(c);  // 0077AB0D pop esi
    return Ret(c);  // 0077AB0E ret
}

// BroLvl_buchholz_TargetEntFirst (0077ACC0): calls ScrCall_ScrEnt_GetTarget, BroLvl_buchholz_GetEntArrayCall_1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void BroLvl_buchholz_TargetEntFirst(X86Context& c) {
    Push(c, c.ecx);  // 0077ACC0 push ecx
    Push(c, c.ecx);  // 0077ACC1 push ecx
    c.eax = c.esp;  // 0077ACC2 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0077ACC4 mov [esp+0x04], esp
    Push(c, c.eax);  // 0077ACC8 push eax
    c.ecx = c.esp + 0x10u;  // 0077ACC9 lea ecx, [esp+0x10]
    CallAt(c, 0x00119E50, 0x0077ACD2);  // 0077ACCD call 0x00119E50
    c.ecx = c.esp + 0x4u;  // 0077ACD2 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0077ACD6 push ecx
    CallAt(c, 0x00764E40, 0x0077ACDC);  // 0077ACD7 call 0x00764E40
    Push(c, 0xCu);  // 0077ACDC push 0x0C
    CallAt(c, R32(0x922928u), 0x0077ACE4);  // 0077ACDE call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0077ACE4 add esp, 0x0C
    if (c.eax != 0) {  // 0077ACE9 jz 0x0077AD00
        W32(c.eax, 0x7F5BA0u);  // 0077ACEB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77AAB0u);  // 0077ACF1 mov dword ptr [eax+0x04], 0x77AAB0
        c.edx = R32(c.esp);  // 0077ACF8 mov edx, [esp]
        W32(c.eax + 0x8u, c.edx);  // 0077ACFB mov [eax+0x08], edx
        goto loc_0077AD02;  // 0077ACFE jmp 0x0077AD02
    }
    c.eax = 0u;  // 0077AD00 xor eax, eax
loc_0077AD02:
    Push(c, 0x0u);  // 0077AD02 push 0x00
    Push(c, c.eax);  // 0077AD04 push eax
    c.eax = R32(c.esp + 0x8u);  // 0077AD05 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0077AD09 push eax
    Push(c, 0x0u);  // 0077AD0A push 0x00
    Push(c, 0x0u);  // 0077AD0C push 0x00
    Push(c, 0x0u);  // 0077AD0E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077AD16);  // 0077AD10 call [0x0092216C]
    c.esp = c.esp + 0x1Cu;  // 0077AD16 add esp, 0x1C
    return Ret(c);  // 0077AD19 ret
}

// BroLvl_buchholz_HashMapFindOrInsertA (0077AD20): calls 0x78E420, HashMap_Find_BUCHHOLZ, HashMap_Insert_BUCHHOLZ
void BroLvl_buchholz_HashMapFindOrInsertA(X86Context& c) {
    c.ecx = R32(0x922078u);  // 0077AD20 mov ecx, [0x00922078]
    c.esp = c.esp - 0x10u;  // 0077AD26 sub esp, 0x10
    Push(c, c.esi);  // 0077AD29 push esi
    c.eax = c.esp + 0x18u;  // 0077AD2A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0077AD2E push eax
    c.ecx = c.ecx + 0x938u;  // 0077AD2F add ecx, 0x938
    CallAt(c, 0x0078E420, 0x0077AD3A);  // 0077AD35 call 0x0078E420
    c.esi = c.eax;  // 0077AD3A mov esi, eax
    c.ecx = c.esp + 0x1Cu;  // 0077AD3C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077AD40 push ecx
    c.edx = c.esp + 0x8u;  // 0077AD41 lea edx, [esp+0x08]
    c.esi = c.esi + 0xCu;  // 0077AD45 add esi, 0x0C
    Push(c, c.edx);  // 0077AD48 push edx
    c.ecx = c.esi;  // 0077AD49 mov ecx, esi
    CallAt(c, 0x0078B600, 0x0077AD50);  // 0077AD4B call 0x0078B600
    c.eax = R32(c.esp + 0x4u);  // 0077AD50 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077AD57 jnz 0x0077AD88
        c.eax = R32(c.esp + 0x1Cu);  // 0077AD59 mov eax, [esp+0x1C]
        c.ecx = c.esp + 0x4u;  // 0077AD5D lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0077AD61 push ecx
        c.edx = c.esp + 0x10u;  // 0077AD62 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0077AD66 push edx
        c.ecx = c.esi;  // 0077AD67 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0077AD69 mov [esp+0x0C], eax
        W32(c.esp + 0x10u, 0x0u);  // 0077AD6D mov dword ptr [esp+0x10], 0x00
        CallAt(c, 0x0078CBA0, 0x0077AD7A);  // 0077AD75 call 0x0078CBA0
        c.eax = R32(c.eax);  // 0077AD7A mov eax, [eax]
        c.ecx = R32(c.esp + 0x20u);  // 0077AD7C mov ecx, [esp+0x20]
        W32(c.eax + 0xCu, c.ecx);  // 0077AD80 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 0077AD83 pop esi
        c.esp = c.esp + 0x10u;  // 0077AD84 add esp, 0x10
        return Ret(c);  // 0077AD87 ret
    }
    c.edx = R32(c.esp + 0x20u);  // 0077AD88 mov edx, [esp+0x20]
    W32(c.eax + 0xCu, c.edx);  // 0077AD8C mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0077AD8F pop esi
    c.esp = c.esp + 0x10u;  // 0077AD90 add esp, 0x10
    return Ret(c);  // 0077AD93 ret
}

// BroLvl_buchholz_HashMapFindOrInsertB (0077ADA0): calls 0x78E420, HashMap_Find_BUCHHOLZ, HashMap_Insert_BUCHHOLZ
void BroLvl_buchholz_HashMapFindOrInsertB(X86Context& c) {
    c.ecx = R32(0x922078u);  // 0077ADA0 mov ecx, [0x00922078]
    c.esp = c.esp - 0x10u;  // 0077ADA6 sub esp, 0x10
    Push(c, c.esi);  // 0077ADA9 push esi
    c.eax = c.esp + 0x18u;  // 0077ADAA lea eax, [esp+0x18]
    Push(c, c.eax);  // 0077ADAE push eax
    c.ecx = c.ecx + 0x938u;  // 0077ADAF add ecx, 0x938
    CallAt(c, 0x0078E420, 0x0077ADBA);  // 0077ADB5 call 0x0078E420
    c.esi = c.eax;  // 0077ADBA mov esi, eax
    c.ecx = c.esp + 0x1Cu;  // 0077ADBC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077ADC0 push ecx
    c.edx = c.esp + 0x8u;  // 0077ADC1 lea edx, [esp+0x08]
    c.esi = c.esi + 0x34u;  // 0077ADC5 add esi, 0x34
    Push(c, c.edx);  // 0077ADC8 push edx
    c.ecx = c.esi;  // 0077ADC9 mov ecx, esi
    CallAt(c, 0x0078B600, 0x0077ADD0);  // 0077ADCB call 0x0078B600
    c.eax = R32(c.esp + 0x4u);  // 0077ADD0 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077ADD7 jnz 0x0077AE08
        c.eax = R32(c.esp + 0x1Cu);  // 0077ADD9 mov eax, [esp+0x1C]
        c.ecx = c.esp + 0x4u;  // 0077ADDD lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0077ADE1 push ecx
        c.edx = c.esp + 0x10u;  // 0077ADE2 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0077ADE6 push edx
        c.ecx = c.esi;  // 0077ADE7 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0077ADE9 mov [esp+0x0C], eax
        W32(c.esp + 0x10u, 0x0u);  // 0077ADED mov dword ptr [esp+0x10], 0x00
        CallAt(c, 0x0078CBA0, 0x0077ADFA);  // 0077ADF5 call 0x0078CBA0
        c.eax = R32(c.eax);  // 0077ADFA mov eax, [eax]
        c.ecx = R32(c.esp + 0x20u);  // 0077ADFC mov ecx, [esp+0x20]
        W32(c.eax + 0xCu, c.ecx);  // 0077AE00 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 0077AE03 pop esi
        c.esp = c.esp + 0x10u;  // 0077AE04 add esp, 0x10
        return Ret(c);  // 0077AE07 ret
    }
    c.edx = R32(c.esp + 0x20u);  // 0077AE08 mov edx, [esp+0x20]
    W32(c.eax + 0xCu, c.edx);  // 0077AE0C mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0077AE0F pop esi
    c.esp = c.esp + 0x10u;  // 0077AE10 add esp, 0x10
    return Ret(c);  // 0077AE13 ret
}

// BroLvl_buchholz_HashMapIndexFind (0077BAA0): calls HashMap_Index_BUCHHOLZ_78E350, HashMap_Find_BUCHHOLZ, HashMap_Insert_BUCHHOLZ
void BroLvl_buchholz_HashMapIndexFind(X86Context& c) {
    c.ecx = R32(0x922078u);  // 0077BAA0 mov ecx, [0x00922078]
    c.esp = c.esp - 0x10u;  // 0077BAA6 sub esp, 0x10
    Push(c, c.esi);  // 0077BAA9 push esi
    c.eax = c.esp + 0x18u;  // 0077BAAA lea eax, [esp+0x18]
    Push(c, c.eax);  // 0077BAAE push eax
    c.ecx = c.ecx + 0x968u;  // 0077BAAF add ecx, 0x968
    CallAt(c, 0x0078E350, 0x0077BABA);  // 0077BAB5 call 0x0078E350
    c.ecx = c.esp + 0x1Cu;  // 0077BABA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077BABE push ecx
    c.esi = c.eax;  // 0077BABF mov esi, eax
    c.edx = c.esp + 0x8u;  // 0077BAC1 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0077BAC5 push edx
    c.ecx = c.esi;  // 0077BAC6 mov ecx, esi
    CallAt(c, 0x0078B600, 0x0077BACD);  // 0077BAC8 call 0x0078B600
    c.eax = R32(c.esp + 0x4u);  // 0077BACD mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077BAD4 jnz 0x0077BB05
        c.eax = R32(c.esp + 0x1Cu);  // 0077BAD6 mov eax, [esp+0x1C]
        c.ecx = c.esp + 0x4u;  // 0077BADA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0077BADE push ecx
        c.edx = c.esp + 0x10u;  // 0077BADF lea edx, [esp+0x10]
        Push(c, c.edx);  // 0077BAE3 push edx
        c.ecx = c.esi;  // 0077BAE4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0077BAE6 mov [esp+0x0C], eax
        W32(c.esp + 0x10u, 0x0u);  // 0077BAEA mov dword ptr [esp+0x10], 0x00
        CallAt(c, 0x0078CBA0, 0x0077BAF7);  // 0077BAF2 call 0x0078CBA0
        c.eax = R32(c.eax);  // 0077BAF7 mov eax, [eax]
        c.ecx = R32(c.esp + 0x20u);  // 0077BAF9 mov ecx, [esp+0x20]
        W32(c.eax + 0xCu, c.ecx);  // 0077BAFD mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 0077BB00 pop esi
        c.esp = c.esp + 0x10u;  // 0077BB01 add esp, 0x10
        return Ret(c);  // 0077BB04 ret
    }
    c.edx = R32(c.esp + 0x20u);  // 0077BB05 mov edx, [esp+0x20]
    W32(c.eax + 0xCu, c.edx);  // 0077BB09 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0077BB0C pop esi
    c.esp = c.esp + 0x10u;  // 0077BB0D add esp, 0x10
    return Ret(c);  // 0077BB10 ret
}

// BroLvl_buchholz_Ev6IgcTankerNode (0077BE70): calls 0x77ADA0, 0x764EB0 ("ev6_igc_tanker"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, 0x764EB0 ("ev6_igc_bloomfield"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, 0x764EB0 ("ev6_igc_delaney"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, 0x764EB0 ("ev6_igc_smith"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport
void BroLvl_buchholz_Ev6IgcTankerNode(X86Context& c) {
    c.esp = c.esp - 0x34u;  // 0077BE70 sub esp, 0x34
    Push(c, c.esi);  // 0077BE73 push esi
    c.eax = 0xA5CEA129u;  // 0077BE74 mov eax, 0xA5CEA129
    Push(c, 0x0u);  // 0077BE79 push 0x00
    c.ecx = 0x139B38F6u;  // 0077BE7B mov ecx, 0x139B38F6
    Push(c, c.eax);  // 0077BE80 push eax
    Push(c, c.ecx);  // 0077BE81 push ecx
    CallAt(c, 0x0077ADA0, 0x0077BE87);  // 0077BE82 call 0x0077ADA0
    c.esp = c.esp + 0x8u;  // 0077BE87 add esp, 0x08
    c.ecx = c.esp;  // 0077BE8A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077BE8C mov [esp+0x08], esp
    Push(c, 0x821274u);  // 0077BE90 push 0x821274
    CallAt(c, 0x0011EB50, 0x0077BE9A);  // 0077BE95 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0077BE9A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0077BE9E push eax
    CallAt(c, 0x00764EB0, 0x0077BEA4);  // 0077BE9F call 0x00764EB0
    c.esi = R32(c.esp + 0xCu);  // 0077BEA4 mov esi, [esp+0x0C]
    c.ecx = c.esp + 0x28u;  // 0077BEA8 lea ecx, [esp+0x28]
    Push(c, c.esi);  // 0077BEAC push esi
    Push(c, c.ecx);  // 0077BEAD push ecx
    CallAt(c, R32(0x922AC0u), 0x0077BEB4);  // 0077BEAE call [0x00922AC0]
    c.edx = R32(c.eax);  // 0077BEB4 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0077BEB6 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 0077BEBA mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 0077BEBD mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0077BEC1 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 0077BEC4 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 0077BEC8 push esi
    Push(c, c.eax);  // 0077BEC9 push eax
    W32(c.esp + 0x28u, c.edx);  // 0077BECA mov [esp+0x28], edx
    CallAt(c, R32(0x922AB8u), 0x0077BED4);  // 0077BECE call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0077BED4 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0077BED6 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077BEDA mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0077BEDD mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0077BEE1 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0077BEE4 push 0x00
    W32(c.esp + 0x38u, c.eax);  // 0077BEE6 mov [esp+0x38], eax
    c.eax = R32(0x922078u);  // 0077BEEA mov eax, [0x00922078]
    c.ecx = c.esp + 0x24u;  // 0077BEEF lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0077BEF3 push ecx
    c.ecx = R32(c.eax + 0x868u);  // 0077BEF4 mov ecx, [eax+0x868]
    c.edx = c.esp + 0x34u;  // 0077BEFA lea edx, [esp+0x34]
    Push(c, c.edx);  // 0077BEFE push edx
    Push(c, c.ecx);  // 0077BEFF push ecx
    CallAt(c, R32(0x9226F8u), 0x0077BF06);  // 0077BF00 call [0x009226F8]
    c.esp = c.esp + 0x24u;  // 0077BF06 add esp, 0x24
    c.ecx = c.esp;  // 0077BF09 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077BF0B mov [esp+0x08], esp
    Push(c, 0x821260u);  // 0077BF0F push 0x821260
    CallAt(c, 0x0011EB50, 0x0077BF19);  // 0077BF14 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0077BF19 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0077BF1D push edx
    CallAt(c, 0x00764EB0, 0x0077BF23);  // 0077BF1E call 0x00764EB0
    c.esi = R32(c.eax);  // 0077BF23 mov esi, [eax]
    c.eax = c.esp + 0x34u;  // 0077BF25 lea eax, [esp+0x34]
    Push(c, c.esi);  // 0077BF29 push esi
    Push(c, c.eax);  // 0077BF2A push eax
    CallAt(c, R32(0x922AC0u), 0x0077BF31);  // 0077BF2B call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0077BF31 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0077BF33 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077BF37 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0077BF3A mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0077BF3E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0077BF41 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 0077BF45 push esi
    Push(c, c.ecx);  // 0077BF46 push ecx
    W32(c.esp + 0x34u, c.eax);  // 0077BF47 mov [esp+0x34], eax
    CallAt(c, R32(0x922AB8u), 0x0077BF51);  // 0077BF4B call [0x00922AB8]
    c.edx = R32(c.eax);  // 0077BF51 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0077BF53 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0077BF57 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0077BF5A mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0077BF5E mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0077BF61 push 0x00
    c.eax = c.esp + 0x30u;  // 0077BF63 lea eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.edx);  // 0077BF67 mov [esp+0x2C], edx
    c.edx = R32(0x922078u);  // 0077BF6B mov edx, [0x00922078]
    Push(c, c.eax);  // 0077BF71 push eax
    c.eax = R32(c.edx + 0x874u);  // 0077BF72 mov eax, [edx+0x874]
    c.ecx = c.esp + 0x28u;  // 0077BF78 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0077BF7C push ecx
    Push(c, c.eax);  // 0077BF7D push eax
    CallAt(c, R32(0x9226F8u), 0x0077BF84);  // 0077BF7E call [0x009226F8]
    c.esp = c.esp + 0x24u;  // 0077BF84 add esp, 0x24
    c.ecx = c.esp;  // 0077BF87 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077BF89 mov [esp+0x08], esp
    Push(c, 0x821250u);  // 0077BF8D push 0x821250
    CallAt(c, 0x0011EB50, 0x0077BF97);  // 0077BF92 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0077BF97 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077BF9B push ecx
    CallAt(c, 0x00764EB0, 0x0077BFA1);  // 0077BF9C call 0x00764EB0
    c.esi = R32(c.eax);  // 0077BFA1 mov esi, [eax]
    c.edx = c.esp + 0x34u;  // 0077BFA3 lea edx, [esp+0x34]
    Push(c, c.esi);  // 0077BFA7 push esi
    Push(c, c.edx);  // 0077BFA8 push edx
    CallAt(c, R32(0x922AC0u), 0x0077BFAF);  // 0077BFA9 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0077BFAF mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0077BFB1 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077BFB5 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0077BFB8 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0077BFBC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0077BFBF lea ecx, [esp+0x30]
    Push(c, c.esi);  // 0077BFC3 push esi
    Push(c, c.ecx);  // 0077BFC4 push ecx
    W32(c.esp + 0x34u, c.eax);  // 0077BFC5 mov [esp+0x34], eax
    CallAt(c, R32(0x922AB8u), 0x0077BFCF);  // 0077BFC9 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0077BFCF mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0077BFD1 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0077BFD5 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0077BFD8 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0077BFDC mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0077BFDF push 0x00
    W32(c.esp + 0x2Cu, c.edx);  // 0077BFE1 mov [esp+0x2C], edx
    c.edx = R32(0x922078u);  // 0077BFE5 mov edx, [0x00922078]
    c.eax = c.esp + 0x30u;  // 0077BFEB lea eax, [esp+0x30]
    Push(c, c.eax);  // 0077BFEF push eax
    c.eax = R32(c.edx + 0x870u);  // 0077BFF0 mov eax, [edx+0x870]
    c.ecx = c.esp + 0x28u;  // 0077BFF6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0077BFFA push ecx
    Push(c, c.eax);  // 0077BFFB push eax
    CallAt(c, R32(0x9226F8u), 0x0077C002);  // 0077BFFC call [0x009226F8]
    c.esp = c.esp + 0x24u;  // 0077C002 add esp, 0x24
    c.ecx = c.esp;  // 0077C005 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077C007 mov [esp+0x08], esp
    Push(c, 0x821240u);  // 0077C00B push 0x821240
    CallAt(c, 0x0011EB50, 0x0077C015);  // 0077C010 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0077C015 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077C019 push ecx
    CallAt(c, 0x00764EB0, 0x0077C01F);  // 0077C01A call 0x00764EB0
    c.esi = R32(c.eax);  // 0077C01F mov esi, [eax]
    c.edx = c.esp + 0x34u;  // 0077C021 lea edx, [esp+0x34]
    Push(c, c.esi);  // 0077C025 push esi
    Push(c, c.edx);  // 0077C026 push edx
    CallAt(c, R32(0x922AC0u), 0x0077C02D);  // 0077C027 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0077C02D mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0077C02F mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077C033 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0077C036 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0077C03A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0077C03D lea ecx, [esp+0x30]
    Push(c, c.esi);  // 0077C041 push esi
    Push(c, c.ecx);  // 0077C042 push ecx
    W32(c.esp + 0x34u, c.eax);  // 0077C043 mov [esp+0x34], eax
    CallAt(c, R32(0x922AB8u), 0x0077C04D);  // 0077C047 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0077C04D mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0077C04F mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0077C053 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0077C056 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0077C05A mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0077C05D push 0x00
    W32(c.esp + 0x2Cu, c.edx);  // 0077C05F mov [esp+0x2C], edx
    c.edx = R32(0x922078u);  // 0077C063 mov edx, [0x00922078]
    c.eax = c.esp + 0x30u;  // 0077C069 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0077C06D push eax
    c.eax = R32(c.edx + 0x8D0u);  // 0077C06E mov eax, [edx+0x8D0]
    c.ecx = c.esp + 0x28u;  // 0077C074 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0077C078 push ecx
    Push(c, c.eax);  // 0077C079 push eax
    CallAt(c, R32(0x9226F8u), 0x0077C080);  // 0077C07A call [0x009226F8]
    c.esp = c.esp + 0x28u;  // 0077C080 add esp, 0x28
    c.esi = Pop(c);  // 0077C083 pop esi
    c.esp = c.esp + 0x34u;  // 0077C084 add esp, 0x34
    return Ret(c);  // 0077C087 ret
}

// BroLvl_buchholz_HashMapAssignString (0077CB10): calls HashMap_Index_BUCHHOLZ_78E280, 0x78D350, DynArray_AssignString_KASSPASS, Scr_Free, the script interface's GScr_IsAlive, the script interface's Scr_RandomIntRange, DynArray_ReserveString_PROLOGUE, the script interface's GScr_PlaySoundWithNotify, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_HashMapAssignString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0077CB10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0077CB16 push 0xFFFFFFFF
    Push(c, 0x368D3Au);  // 0077CB18 push 0x368D3A
    Push(c, c.eax);  // 0077CB1D push eax
    SetLow8(c.eax, uint32_t(R8(0x9220C4u)));  // 0077CB1E mov al, byte ptr [0x009220C4]
    W32(c.fs_base, c.esp);  // 0077CB23 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0077CB2A sub esp, 0x0C
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 0077CB2F jnz 0x0077CB42
        W32(0x9220C4u, R32(0x9220C4u) | 0x1u);  // 0077CB31 or dword ptr [0x009220C4], 0x01
        c.eax = R32(0x922EC0u);  // 0077CB38 mov eax, [0x00922EC0]
        W32(0x9220C0u, c.eax);  // 0077CB3D mov [0x009220C0], eax
    }
    Push(c, c.ebx);  // 0077CB42 push ebx
    Push(c, c.esi);  // 0077CB43 push esi
    c.ecx = c.esp + 0x28u;  // 0077CB44 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0077CB48 push ecx
    c.ecx = R32(0x922078u);  // 0077CB49 mov ecx, [0x00922078]
    c.edx = c.esp + 0x28u;  // 0077CB4F lea edx, [esp+0x28]
    Push(c, c.edx);  // 0077CB53 push edx
    c.ecx = c.ecx + 0x8A8u;  // 0077CB54 add ecx, 0x8A8
    CallAt(c, 0x0078E280, 0x0077CB5F);  // 0077CB5A call 0x0078E280
    c.ecx = c.eax;  // 0077CB5F mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077CB66);  // 0077CB61 call 0x0078D350
    c.esi = 0u;  // 0077CB66 xor esi, esi
    Push(c, c.eax);  // 0077CB68 push eax
    c.ecx = c.esp + 0xCu;  // 0077CB69 lea ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.esi);  // 0077CB6D mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 0077CB71 mov [esp+0x10], esi
    W32(c.esp + 0x14u, c.esi);  // 0077CB75 mov [esp+0x14], esi
    CallAt(c, 0x0052D4A0, 0x0077CB7E);  // 0077CB79 call 0x0052D4A0
    c.ebx = R32(c.esp + 0x10u);  // 0077CB7E mov ebx, [esp+0x10]
    ua = c.ebx; ub = c.esi;
    W32(c.esp + 0x1Cu, c.esi);  // 0077CB84 mov [esp+0x1C], esi
    if (ua == ub) {  // 0077CB88 jnz 0x0077CBB8
        c.eax = R32(c.esp + 0x8u);  // 0077CB8A mov eax, [esp+0x08]
        ua = c.eax; ub = c.esi;
        W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0077CB90 mov dword ptr [esp+0x1C], 0xFFFFFFFF
        if (ua == ub) goto loc_0077CCBF;  // 0077CB98 jz 0x0077CCBF
        Push(c, c.eax);  // 0077CB9E push eax
        CallAt(c, 0x002F5E10, 0x0077CBA4);  // 0077CB9F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077CBA4 add esp, 0x04
        c.esi = Pop(c);  // 0077CBA7 pop esi
        c.ebx = Pop(c);  // 0077CBA8 pop ebx
        c.ecx = R32(c.esp + 0xCu);  // 0077CBA9 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 0077CBAD mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x18u;  // 0077CBB4 add esp, 0x18
        return Ret(c);  // 0077CBB7 ret
    }
    c.eax = R32(c.esp + 0x24u);  // 0077CBB8 mov eax, [esp+0x24]
    Push(c, c.ebp);  // 0077CBBC push ebp
    c.ebp = 0u;  // 0077CBBD xor ebp, ebp
    ua = c.eax; ub = 0xCCF134C0u;
    Push(c, c.edi);  // 0077CBC4 push edi
    if (ua == ub) {  // 0077CBC5 jnz 0x0077CBD4
        c.eax = R32(0x922078u);  // 0077CBC7 mov eax, [0x00922078]
        c.ebp = R32(c.eax + 0x870u);  // 0077CBCC mov ebp, [eax+0x870]
        goto loc_0077CC10;  // 0077CBD2 jmp 0x0077CC10
    }
    if (c.eax == 0x7072AE8u) {  // 0077CBD9 jnz 0x0077CBE9
        c.ecx = R32(0x922078u);  // 0077CBDB mov ecx, [0x00922078]
        c.ebp = R32(c.ecx + 0x8D0u);  // 0077CBE1 mov ebp, [ecx+0x8D0]
        goto loc_0077CC10;  // 0077CBE7 jmp 0x0077CC10
    }
    if (c.eax == 0x1C593687u) {  // 0077CBEE jnz 0x0077CBFE
        c.edx = R32(0x922078u);  // 0077CBF0 mov edx, [0x00922078]
        c.ebp = R32(c.edx + 0x874u);  // 0077CBF6 mov ebp, [edx+0x874]
        goto loc_0077CC10;  // 0077CBFC jmp 0x0077CC10
    }
    if (c.eax != 0x6833DF9u) goto loc_0077CC10;  // 0077CC03 jnz 0x0077CC10
    c.eax = R32(0x922078u);  // 0077CC05 mov eax, [0x00922078]
    c.ebp = R32(c.eax + 0x868u);  // 0077CC0A mov ebp, [eax+0x868]
loc_0077CC10:
    Push(c, c.ebp);  // 0077CC10 push ebp
    CallAt(c, R32(0x922210u), 0x0077CC17);  // 0077CC11 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0077CC17 add esp, 0x04
    if (c.eax == 0) goto loc_0077CC8D;  // 0077CC1C jz 0x0077CC8D
    c.eax = 0u;  // 0077CC1E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(0x1u)) ? 1u : 0u);  // 0077CC23 setnle al
    if (c.eax == c.esi) goto loc_0077CC53;  // 0077CC28 jz 0x0077CC53
    c.edi = c.ebx - 0x1u;  // 0077CC2A lea edi, [ebx-0x01]
    Push(c, c.edi);  // 0077CC2D push edi
    Push(c, 0x0u);  // 0077CC2E push 0x00
    CallAt(c, R32(0x922234u), 0x0077CC36);  // 0077CC30 call [0x00922234]
    c.esi = c.eax;  // 0077CC36 mov esi, eax
    c.eax = R32(0x9220C0u);  // 0077CC38 mov eax, [0x009220C0]
    c.esp = c.esp + 0x8u;  // 0077CC3D add esp, 0x08
    if (c.esi != c.eax) goto loc_0077CC53;  // 0077CC42 jnz 0x0077CC53
    c.eax = 0u;  // 0077CC44 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0077CC48 setl al
    if (c.eax != 0) {  // 0077CC4D jz 0x0077CC52
        c.esi = c.esi + 1u;  // 0077CC4F inc esi
        goto loc_0077CC53;  // 0077CC50 jmp 0x0077CC53
    }
    c.esi = c.esi - 1u;  // 0077CC52 dec esi
loc_0077CC53:
    if (c.esi >= c.ebx) {  // 0077CC55 jb 0x0077CC6C
        c.ecx = c.esi + 0x4u;  // 0077CC57 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0077CC5A push ecx
        c.edx = c.esi + 0x1u;  // 0077CC5B lea edx, [esi+0x01]
        Push(c, c.edx);  // 0077CC5E push edx
        c.ecx = c.esp + 0x18u;  // 0077CC5F lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x0077CC68);  // 0077CC63 call 0x0045C2E0
        c.ebx = R32(c.esp + 0x18u);  // 0077CC68 mov ebx, [esp+0x18]
    }
    c.edi = R32(c.esp + 0x10u);  // 0077CC6C mov edi, [esp+0x10]
    Push(c, 0x0u);  // 0077CC70 push 0x00
    c.eax = c.edi + c.esi * 4;  // 0077CC72 lea eax, [edi+esi*4]
    Push(c, 0xF7458E42u);  // 0077CC75 push 0xF7458E42
    Push(c, c.eax);  // 0077CC7A push eax
    Push(c, c.ebp);  // 0077CC7B push ebp
    CallAt(c, R32(0x92220Cu), 0x0077CC82);  // 0077CC7C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0077CC82 add esp, 0x10
    W32(0x9220C0u, c.esi);  // 0077CC85 mov [0x009220C0], esi
    goto loc_0077CC91;  // 0077CC8B jmp 0x0077CC91
loc_0077CC8D:
    c.edi = R32(c.esp + 0x10u);  // 0077CC8D mov edi, [esp+0x10]
loc_0077CC91:
    ua = c.edi;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0077CC93 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua == 0) goto loc_0077CCBD;  // 0077CC9B jz 0x0077CCBD
    c.ebx = c.edi + c.ebx * 4;  // 0077CC9D lea ebx, [edi+ebx*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 0077CCA2 mov esi, edi
    if (ua == ub) goto loc_0077CCB4;  // 0077CCA4 jz 0x0077CCB4
loc_0077CCA6:
    c.ecx = c.esi;  // 0077CCA6 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0077CCAD);  // 0077CCA8 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0077CCAD add esi, 0x04
    if (c.esi != c.ebx) goto loc_0077CCA6;  // 0077CCB2 jnz 0x0077CCA6
loc_0077CCB4:
    Push(c, c.edi);  // 0077CCB4 push edi
    CallAt(c, 0x002F5E10, 0x0077CCBA);  // 0077CCB5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0077CCBA add esp, 0x04
loc_0077CCBD:
    c.edi = Pop(c);  // 0077CCBD pop edi
    c.ebp = Pop(c);  // 0077CCBE pop ebp
loc_0077CCBF:
    c.ecx = R32(c.esp + 0x14u);  // 0077CCBF mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 0077CCC3 pop esi
    c.ebx = Pop(c);  // 0077CCC4 pop ebx
    W32(c.fs_base, c.ecx);  // 0077CCC5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0077CCCC add esp, 0x18
    return Ret(c);  // 0077CCCF ret
}

// BroLvl_buchholz_HashMapFindOrInsertC (0077CCD0): calls 0x78ECC0, HashMap_Find_BUCHHOLZ, HashMap_Insert_BUCHHOLZ
void BroLvl_buchholz_HashMapFindOrInsertC(X86Context& c) {
    c.ecx = R32(0x922078u);  // 0077CCD0 mov ecx, [0x00922078]
    c.esp = c.esp - 0x10u;  // 0077CCD6 sub esp, 0x10
    Push(c, c.esi);  // 0077CCD9 push esi
    c.eax = c.esp + 0x18u;  // 0077CCDA lea eax, [esp+0x18]
    Push(c, c.eax);  // 0077CCDE push eax
    c.ecx = c.ecx + 0x840u;  // 0077CCDF add ecx, 0x840
    CallAt(c, 0x0078ECC0, 0x0077CCEA);  // 0077CCE5 call 0x0078ECC0
    c.ecx = c.esp + 0x1Cu;  // 0077CCEA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077CCEE push ecx
    c.esi = c.eax;  // 0077CCEF mov esi, eax
    c.edx = c.esp + 0x8u;  // 0077CCF1 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0077CCF5 push edx
    c.ecx = c.esi;  // 0077CCF6 mov ecx, esi
    CallAt(c, 0x0078B600, 0x0077CCFD);  // 0077CCF8 call 0x0078B600
    c.eax = R32(c.esp + 0x4u);  // 0077CCFD mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077CD04 jnz 0x0077CD35
        c.eax = R32(c.esp + 0x1Cu);  // 0077CD06 mov eax, [esp+0x1C]
        c.ecx = c.esp + 0x4u;  // 0077CD0A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0077CD0E push ecx
        c.edx = c.esp + 0x10u;  // 0077CD0F lea edx, [esp+0x10]
        Push(c, c.edx);  // 0077CD13 push edx
        c.ecx = c.esi;  // 0077CD14 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0077CD16 mov [esp+0x0C], eax
        W32(c.esp + 0x10u, 0x0u);  // 0077CD1A mov dword ptr [esp+0x10], 0x00
        CallAt(c, 0x0078CBA0, 0x0077CD27);  // 0077CD22 call 0x0078CBA0
        c.eax = R32(c.eax);  // 0077CD27 mov eax, [eax]
        c.ecx = R32(c.esp + 0x20u);  // 0077CD29 mov ecx, [esp+0x20]
        W32(c.eax + 0xCu, c.ecx);  // 0077CD2D mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 0077CD30 pop esi
        c.esp = c.esp + 0x10u;  // 0077CD31 add esp, 0x10
        return Ret(c);  // 0077CD34 ret
    }
    c.edx = R32(c.esp + 0x20u);  // 0077CD35 mov edx, [esp+0x20]
    W32(c.eax + 0xCu, c.edx);  // 0077CD39 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0077CD3C pop esi
    c.esp = c.esp + 0x10u;  // 0077CD3D add esp, 0x10
    return Ret(c);  // 0077CD40 ret
}

// BroLvl_buchholz_HashString (0077D1F0): calls Scr_HashScriptString, 0x77AD20; in an SEH frame, its script strings released
void BroLvl_buchholz_HashString(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077D1F0 push 0xFFFFFFFF
    Push(c, 0x368D96u);  // 0077D1F2 push 0x368D96
    c.eax = R32(c.fs_base);  // 0077D1F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077D1FD push eax
    W32(c.fs_base, c.esp);  // 0077D1FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0077D205 push ecx
    c.eax = c.esp + 0x14u;  // 0077D206 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077D20A push eax
    c.ecx = c.esp + 0x4u;  // 0077D20B lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0077D20F push ecx
    W32(c.esp + 0x14u, 0x0u);  // 0077D210 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D8B0, 0x0077D21D);  // 0077D218 call 0x0011D8B0
    c.edx = R32(c.esp + 0x24u);  // 0077D21D mov edx, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0077D221 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0077D225 push edx
    c.edx = R32(c.eax);  // 0077D226 mov edx, [eax]
    Push(c, c.ecx);  // 0077D228 push ecx
    Push(c, c.edx);  // 0077D229 push edx
    CallAt(c, 0x0077AD20, 0x0077D22F);  // 0077D22A call 0x0077AD20
    c.esp = c.esp + 0x14u;  // 0077D22F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0077D232 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0077D236 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077D243);  // 0077D23E call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0077D243 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0077D247 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0077D24E add esp, 0x10
    return Ret(c);  // 0077D251 ret
}

// BroLvl_buchholz_HashEntArrayNames (0077D640): calls Scr_GetEntArray, Scr_HashScriptString, ScrRecord_Construct, 0x78E420, HashMap_CopyFrom_BUCHHOLZ, 0x78E420, HashMap_CopyFrom_BUCHHOLZ, 0x78E420, HashMap_CopyFrom_BUCHHOLZ (2 times), 0x78C060, 0x78E420, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetString, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_HashEntArrayNames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0077D640 push 0xFFFFFFFF
    Push(c, 0x368DE4u);  // 0077D642 push 0x368DE4
    c.eax = R32(c.fs_base);  // 0077D647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077D64D push eax
    W32(c.fs_base, c.esp);  // 0077D64E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 0077D655 sub esp, 0x70
    Push(c, c.ebx);  // 0077D658 push ebx
    Push(c, c.ebp);  // 0077D659 push ebp
    Push(c, c.esi);  // 0077D65A push esi
    Push(c, c.edi);  // 0077D65B push edi
    c.ebp = 0u;  // 0077D65C xor ebp, ebp
    W32(c.esp + 0x88u, c.ebp);  // 0077D65E mov [esp+0x88], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0077D665 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0077D669 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0077D66D mov [esp+0x20], ebp
    Push(c, c.ebp);  // 0077D671 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0077D672 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077D676 push ecx
    c.eax = 0x2D36ED4Eu;  // 0077D677 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0077D67C push eax
    c.edx = c.esp + 0x9Cu;  // 0077D67D lea edx, [esp+0x9C]
    c.ebx = 0x1u;  // 0077D684 mov ebx, 0x01
    Push(c, c.edx);  // 0077D689 push edx
    W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 0077D68A mov byte ptr [esp+0x98], bl
    CallAt(c, 0x0011F5D0, 0x0077D696);  // 0077D691 call 0x0011F5D0
    c.eax = c.esp + 0xA0u;  // 0077D696 lea eax, [esp+0xA0]
    Push(c, c.eax);  // 0077D69D push eax
    c.ecx = c.esp + 0x24u;  // 0077D69E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0077D6A2 push ecx
    CallAt(c, 0x0011D8B0, 0x0077D6A8);  // 0077D6A3 call 0x0011D8B0
    c.eax = R32(c.esp + 0x38u);  // 0077D6A8 mov eax, [esp+0x38]
    c.edx = 0u;  // 0077D6AC xor edx, edx
    c.esp = c.esp + 0x18u;  // 0077D6AE add esp, 0x18
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0077D6B3 setnle dl
    c.edi = c.eax;  // 0077D6B6 mov edi, eax
    W32(c.esp + 0x14u, c.edi);  // 0077D6B8 mov [esp+0x14], edi
    c.eax = c.edx;  // 0077D6BC mov eax, edx
    if (c.eax != c.ebp) {  // 0077D6C0 jz 0x0077D787
        c.ecx = c.esp + 0x24u;  // 0077D6C6 lea ecx, [esp+0x24]
        CallAt(c, 0x0011D2D0, 0x0077D6CF);  // 0077D6CA call 0x0011D2D0
        c.ecx = R32(0x922078u);  // 0077D6CF mov ecx, [0x00922078]
        c.eax = c.esp + 0x10u;  // 0077D6D5 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0077D6D9 push eax
        c.ecx = c.ecx + 0x938u;  // 0077D6DA add ecx, 0x938
        W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 0077D6E0 mov byte ptr [esp+0x8C], 0x02
        CallAt(c, 0x0078E420, 0x0077D6ED);  // 0077D6E8 call 0x0078E420
        c.eax = c.eax + 0xCu;  // 0077D6ED add eax, 0x0C
        c.ecx = c.esp + 0x30u;  // 0077D6F0 lea ecx, [esp+0x30]
        if (c.ecx != c.eax) {  // 0077D6F6 jz 0x0077D6FE
            Push(c, c.eax);  // 0077D6F8 push eax
            CallAt(c, 0x0078C7A0, 0x0077D6FE);  // 0077D6F9 call 0x0078C7A0
        }
        c.ecx = R32(0x922078u);  // 0077D6FE mov ecx, [0x00922078]
        c.edx = c.esp + 0x10u;  // 0077D704 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0077D708 push edx
        c.ecx = c.ecx + 0x938u;  // 0077D709 add ecx, 0x938
        CallAt(c, 0x0078E420, 0x0077D714);  // 0077D70F call 0x0078E420
        c.eax = c.eax + 0x34u;  // 0077D714 add eax, 0x34
        c.ecx = c.esp + 0x58u;  // 0077D717 lea ecx, [esp+0x58]
        if (c.ecx != c.eax) {  // 0077D71D jz 0x0077D725
            Push(c, c.eax);  // 0077D71F push eax
            CallAt(c, 0x0078C7A0, 0x0077D725);  // 0077D720 call 0x0078C7A0
        }
        c.ecx = R32(0x922078u);  // 0077D725 mov ecx, [0x00922078]
        c.edx = c.esp + 0x10u;  // 0077D72B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0077D72F push edx
        c.ecx = c.ecx + 0x938u;  // 0077D730 add ecx, 0x938
        CallAt(c, 0x0078E420, 0x0077D73B);  // 0077D736 call 0x0078E420
        c.esi = c.eax;  // 0077D73B mov esi, eax
        c.eax = R32(c.esp + 0x24u);  // 0077D73D mov eax, [esp+0x24]
        W32(c.esi, c.eax);  // 0077D741 mov [esi], eax
        c.ecx = R32(c.esp + 0x28u);  // 0077D743 mov ecx, [esp+0x28]
        W32(c.esi + 0x4u, c.ecx);  // 0077D747 mov [esi+0x04], ecx
        c.edx = R32(c.esp + 0x2Cu);  // 0077D74A mov edx, [esp+0x2C]
        c.ecx = c.esi + 0xCu;  // 0077D74E lea ecx, [esi+0x0C]
        c.eax = c.esp + 0x30u;  // 0077D751 lea eax, [esp+0x30]
        ua = c.ecx; ub = c.eax;
        W32(c.esi + 0x8u, c.edx);  // 0077D757 mov [esi+0x08], edx
        if (ua != ub) {  // 0077D75A jz 0x0077D764
            c.edx = c.eax;  // 0077D75C mov edx, eax
            Push(c, c.edx);  // 0077D75E push edx
            CallAt(c, 0x0078C7A0, 0x0077D764);  // 0077D75F call 0x0078C7A0
        }
        c.ecx = c.esi + 0x34u;  // 0077D764 lea ecx, [esi+0x34]
        c.eax = c.esp + 0x58u;  // 0077D767 lea eax, [esp+0x58]
        if (c.ecx != c.eax) {  // 0077D76D jz 0x0077D777
            c.edx = c.eax;  // 0077D76F mov edx, eax
            Push(c, c.edx);  // 0077D771 push edx
            CallAt(c, 0x0078C7A0, 0x0077D777);  // 0077D772 call 0x0078C7A0
        }
        c.ecx = c.esp + 0x24u;  // 0077D777 lea ecx, [esp+0x24]
        W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0077D77B mov byte ptr [esp+0x88], bl
        CallAt(c, 0x0078C060, 0x0077D787);  // 0077D782 call 0x0078C060
    }
    c.eax = 0u;  // 0077D787 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 0077D78B setnle al
    if (c.eax == c.ebp) goto loc_0077D928;  // 0077D790 jz 0x0077D928
    c.edi = 0u;  // 0077D796 xor edi, edi
    c.esi = c.ebx;  // 0077D798 mov esi, ebx
    c.ebx = c.ebx;  // 0077D79A lea ebx, [ebx]
loc_0077D7A0:
    c.ecx = R32(0x922078u);  // 0077D7A0 mov ecx, [0x00922078]
    c.eax = c.esp + 0x10u;  // 0077D7A6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077D7AA push eax
    c.ecx = c.ecx + 0x938u;  // 0077D7AB add ecx, 0x938
    CallAt(c, 0x0078E420, 0x0077D7B6);  // 0077D7B1 call 0x0078E420
    W32(c.eax, R32(c.eax) + 1u);  // 0077D7B6 inc [eax]
    c.eax = R32(c.esp + 0x20u);  // 0077D7B8 mov eax, [esp+0x20]
    c.ebx = c.esi - 0x1u;  // 0077D7BC lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0077D7C1 jnb 0x0077D7CC
        c.ecx = R32(c.esp + 0x18u);  // 0077D7C3 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0077D7C7 lea eax, [edi+ecx*1]
        goto loc_0077D7E0;  // 0077D7CA jmp 0x0077D7E0
    }
    c.edx = c.esi + 0x3u;  // 0077D7CC lea edx, [esi+0x03]
    Push(c, c.edx);  // 0077D7CF push edx
    Push(c, c.esi);  // 0077D7D0 push esi
    c.ecx = c.esp + 0x20u;  // 0077D7D1 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0077D7DA);  // 0077D7D5 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0077D7DA mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0077D7DE add eax, edi
loc_0077D7E0:
    c.eax = R32(c.eax);  // 0077D7E0 mov eax, [eax]
    c.ecx = c.esp + 0x90u;  // 0077D7E2 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 0077D7E9 push ecx
    Push(c, c.eax);  // 0077D7EA push eax
    CallAt(c, 0x0011DB20, 0x0077D7F0);  // 0077D7EB call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077D7F0 add esp, 0x04
    if (c.eax == 0) {  // 0077D7F5 jnz 0x0077D7FC
        c.eax = 0x922E94u;  // 0077D7F7 mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 0077D7FC push 0xFE0595E6
    c.ecx = c.eax;  // 0077D801 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0077D808);  // 0077D803 call 0x00458DA0
    c.ecx = c.eax;  // 0077D808 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0077D80F);  // 0077D80A call 0x0011D600
    if (c.ebx < R32(c.esp + 0x20u)) {  // 0077D813 jnb 0x0077D81E
        c.edx = R32(c.esp + 0x18u);  // 0077D815 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0077D819 lea eax, [edi+edx*1]
        goto loc_0077D833;  // 0077D81C jmp 0x0077D833
    }
    c.eax = c.esi + 0x3u;  // 0077D81E lea eax, [esi+0x03]
    Push(c, c.eax);  // 0077D821 push eax
    Push(c, c.esi);  // 0077D822 push esi
    c.ecx = c.esp + 0x20u;  // 0077D823 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0077D82C);  // 0077D827 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0077D82C mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0077D830 lea eax, [edi+ecx*1]
loc_0077D833:
    ua = c.ebx; ub = R32(c.esp + 0x20u);
    c.ebp = R32(c.eax);  // 0077D837 mov ebp, [eax]
    if (ua >= ub) {  // 0077D839 jb 0x0077D84F
        c.edx = c.esi + 0x3u;  // 0077D83B lea edx, [esi+0x03]
        Push(c, c.edx);  // 0077D83E push edx
        Push(c, c.esi);  // 0077D83F push esi
        c.ecx = c.esp + 0x20u;  // 0077D840 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x0077D849);  // 0077D844 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 0077D849 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0077D84D add eax, edi
    }
    c.ebx = R32(c.eax);  // 0077D84F mov ebx, [eax]
    Push(c, 0xCu);  // 0077D851 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077D859);  // 0077D853 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077D859 add esp, 0x04
    if (c.eax != 0) {  // 0077D85E jz 0x0077D872
        W32(c.eax, 0x7F5BA0u);  // 0077D860 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77AE20u);  // 0077D866 mov dword ptr [eax+0x04], 0x77AE20
        W32(c.eax + 0x8u, c.ebp);  // 0077D86D mov [eax+0x08], ebp
        goto loc_0077D874;  // 0077D870 jmp 0x0077D874
    }
    c.eax = 0u;  // 0077D872 xor eax, eax
loc_0077D874:
    Push(c, c.eax);  // 0077D874 push eax
    Push(c, 0x32304Cu);  // 0077D875 push 0x32304C
    Push(c, c.ebx);  // 0077D87A push ebx
    Push(c, c.ebp);  // 0077D87B push ebp
    Push(c, 0x0u);  // 0077D87C push 0x00
    Push(c, 0x0u);  // 0077D87E push 0x00
    Push(c, 0x0u);  // 0077D880 push 0x00
    CallAt(c, R32(0x922170u), 0x0077D888);  // 0077D882 call [0x00922170]
    c.eax = R32(c.esp + 0x3Cu);  // 0077D888 mov eax, [esp+0x3C]
    c.ebx = c.esi - 0x1u;  // 0077D88C lea ebx, [esi-0x01]
    c.esp = c.esp + 0x1Cu;  // 0077D88F add esp, 0x1C
    if (c.ebx < c.eax) {  // 0077D894 jnb 0x0077D89F
        c.ecx = R32(c.esp + 0x18u);  // 0077D896 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0077D89A lea eax, [edi+ecx*1]
        goto loc_0077D8B3;  // 0077D89D jmp 0x0077D8B3
    }
    c.edx = c.esi + 0x3u;  // 0077D89F lea edx, [esi+0x03]
    Push(c, c.edx);  // 0077D8A2 push edx
    Push(c, c.esi);  // 0077D8A3 push esi
    c.ecx = c.esp + 0x20u;  // 0077D8A4 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0077D8AD);  // 0077D8A8 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0077D8AD mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0077D8B1 add eax, edi
loc_0077D8B3:
    ua = c.ebx; ub = R32(c.esp + 0x20u);
    c.ebp = R32(c.eax);  // 0077D8B7 mov ebp, [eax]
    if (ua >= ub) {  // 0077D8B9 jb 0x0077D8D0
        c.ecx = c.esi + 0x3u;  // 0077D8BB lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0077D8BE push ecx
        Push(c, c.esi);  // 0077D8BF push esi
        c.ecx = c.esp + 0x20u;  // 0077D8C0 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x0077D8C9);  // 0077D8C4 call 0x00015A90
        c.edx = R32(c.esp + 0x18u);  // 0077D8C9 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0077D8CD lea eax, [edi+edx*1]
    }
    c.ebx = R32(c.eax);  // 0077D8D0 mov ebx, [eax]
    Push(c, 0xCu);  // 0077D8D2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077D8DA);  // 0077D8D4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077D8DA add esp, 0x04
    if (c.eax != 0) {  // 0077D8DF jz 0x0077D8F3
        W32(c.eax, 0x7F5BA0u);  // 0077D8E1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77D2D0u);  // 0077D8E7 mov dword ptr [eax+0x04], 0x77D2D0
        W32(c.eax + 0x8u, c.ebp);  // 0077D8EE mov [eax+0x08], ebp
        goto loc_0077D8F5;  // 0077D8F1 jmp 0x0077D8F5
    }
    c.eax = 0u;  // 0077D8F3 xor eax, eax
loc_0077D8F5:
    Push(c, c.eax);  // 0077D8F5 push eax
    Push(c, 0x6730AE8u);  // 0077D8F6 push 0x6730AE8
    Push(c, c.ebx);  // 0077D8FB push ebx
    Push(c, c.ebp);  // 0077D8FC push ebp
    Push(c, 0x0u);  // 0077D8FD push 0x00
    Push(c, 0x0u);  // 0077D8FF push 0x00
    Push(c, 0x0u);  // 0077D901 push 0x00
    CallAt(c, R32(0x922170u), 0x0077D909);  // 0077D903 call [0x00922170]
    c.edx = R32(c.esp + 0x30u);  // 0077D909 mov edx, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 0077D90D add esp, 0x1C
    c.esi = c.esi + 1u;  // 0077D910 inc esi
    c.ecx = 0u;  // 0077D911 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0077D913 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0077D916 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0077D91B setl cl
    c.eax = c.ecx;  // 0077D91E mov eax, ecx
    if (c.eax != 0) goto loc_0077D7A0;  // 0077D922 jnz 0x0077D7A0
loc_0077D928:
    c.eax = R32(c.esp + 0x18u);  // 0077D928 mov eax, [esp+0x18]
    ua = c.eax;
    W8(c.esp + 0x88u, uint8_t(0x0u));  // 0077D92E mov byte ptr [esp+0x88], 0x00
    if (ua != 0) {  // 0077D936 jz 0x0077D941
        Push(c, c.eax);  // 0077D938 push eax
        CallAt(c, 0x002F5E10, 0x0077D93E);  // 0077D939 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077D93E add esp, 0x04
    }
    c.ecx = c.esp + 0x90u;  // 0077D941 lea ecx, [esp+0x90]
    W32(c.esp + 0x88u, 0xFFFFFFFFu);  // 0077D948 mov dword ptr [esp+0x88], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077D958);  // 0077D953 call 0x0011D640
    c.ecx = R32(c.esp + 0x80u);  // 0077D958 mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 0077D95F pop edi
    c.esi = Pop(c);  // 0077D960 pop esi
    c.ebp = Pop(c);  // 0077D961 pop ebp
    W32(c.fs_base, c.ecx);  // 0077D962 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077D969 pop ebx
    c.esp = c.esp + 0x7Cu;  // 0077D96A add esp, 0x7C
    return Ret(c);  // 0077D96D ret
}

// BroLvl_buchholz_Notify1B439266_Flag90E (0077E220): calls the script interface's Scr_QueueNotify, 0x77CB10 (notify hash 0x1B439266); sets to 1 the byte +0x90E of an object it holds (the level object for a notify)
void BroLvl_buchholz_Notify1B439266_Flag90E(X86Context& c) {
    c.eax = R32(0x922078u);  // 0077E220 mov eax, [0x00922078]
    W8(c.eax + 0x90Eu, uint8_t(0x1u));  // 0077E225 mov byte ptr [eax+0x90E], 0x01
    c.ecx = R32(0x922078u);  // 0077E22C mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x4u);  // 0077E232 mov edx, [ecx+0x04]
    Push(c, 0x1B439266u);  // 0077E235 push 0x1B439266
    Push(c, c.edx);  // 0077E23A push edx
    CallAt(c, R32(0x9221A4u), 0x0077E241);  // 0077E23B call [0x009221A4]
    c.eax = 0xE3C75D90u;  // 0077E241 mov eax, 0xE3C75D90
    c.ecx = 0x1C593687u;  // 0077E246 mov ecx, 0x1C593687
    Push(c, c.eax);  // 0077E24B push eax
    Push(c, c.ecx);  // 0077E24C push ecx
    CallAt(c, 0x0077CB10, 0x0077E252);  // 0077E24D call 0x0077CB10
    c.eax = R32(c.esp + 0x14u);  // 0077E252 mov eax, [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0077E256 add esp, 0x10
    W32(c.eax, 0x0u);  // 0077E259 mov dword ptr [eax], 0x00
    return Ret(c);  // 0077E25F ret
}

// BroLvl_buchholz_Ev3House2Guys (0077E6F0): calls 0x77D260 ("ev3_house2_guys")
void BroLvl_buchholz_Ev3House2Guys(X86Context& c) {
    Push(c, c.ecx);  // 0077E6F0 push ecx
    Push(c, 0x0u);  // 0077E6F1 push 0x00
    c.eax = 0xA5CEA129u;  // 0077E6F3 mov eax, 0xA5CEA129
    Push(c, c.eax);  // 0077E6F8 push eax
    Push(c, c.ecx);  // 0077E6F9 push ecx
    c.ecx = c.esp;  // 0077E6FA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077E6FC mov [esp+0x0C], esp
    Push(c, 0x820C5Cu);  // 0077E700 push 0x820C5C
    CallAt(c, 0x0011EB50, 0x0077E70A);  // 0077E705 call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077E70F);  // 0077E70A call 0x0077D260
    c.eax = R32(c.esp + 0x14u);  // 0077E70F mov eax, [esp+0x14]
    W32(c.eax, 0x0u);  // 0077E713 mov dword ptr [eax], 0x00
    c.esp = c.esp + 0x10u;  // 0077E719 add esp, 0x10
    return Ret(c);  // 0077E71C ret
}

// BroLvl_buchholz_RandomDialogA (0077E7B0): calls the script interface's Scr_RandomIntRange, 0x77CB10 (2 times)
void BroLvl_buchholz_RandomDialogA(X86Context& c) {
    Push(c, 0x800u);  // 0077E7B0 push 0x800
    Push(c, 0x0u);  // 0077E7B5 push 0x00
    CallAt(c, R32(0x922234u), 0x0077E7BD);  // 0077E7B7 call [0x00922234]
    c.esp = c.esp + 0x8u;  // 0077E7BD add esp, 0x08
    c.eax = c.eax & 0x80000001u;  // 0077E7C0 and eax, 0x80000001
    if (int32_t(c.eax) < 0) {  // 0077E7C5 jns 0x0077E7CC
        c.eax = c.eax - 1u;  // 0077E7C7 dec eax
        c.eax = c.eax | 0xFFFFFFFEu;  // 0077E7C8 or eax, 0xFFFFFFFE
        c.eax = c.eax + 1u;  // 0077E7CB inc eax
    }
    if (c.eax == 0) goto loc_0077E7E1;  // 0077E7CC jz 0x0077E7E1 (zero after the and, or after the inc)
    c.eax = R32(c.esp + 0xCu);  // 0077E7CE mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x4u);  // 0077E7D2 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 0077E7D6 push eax
    Push(c, c.ecx);  // 0077E7D7 push ecx
    CallAt(c, 0x0077CB10, 0x0077E7DD);  // 0077E7D8 call 0x0077CB10
    c.esp = c.esp + 0x8u;  // 0077E7DD add esp, 0x08
    return Ret(c);  // 0077E7E0 ret
loc_0077E7E1:
    c.edx = R32(c.esp + 0xCu);  // 0077E7E1 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 0077E7E5 mov eax, [esp+0x08]
    Push(c, c.edx);  // 0077E7E9 push edx
    Push(c, c.eax);  // 0077E7EA push eax
    CallAt(c, 0x0077CB10, 0x0077E7F0);  // 0077E7EB call 0x0077CB10
    c.esp = c.esp + 0x8u;  // 0077E7F0 add esp, 0x08
    return Ret(c);  // 0077E7F3 ret
}

// BroLvl_buchholz_RandomDialogB (0077E800): calls the script interface's Scr_RandomIntRange, 0x77CB10 (3 times)
void BroLvl_buchholz_RandomDialogB(X86Context& c) {
    Push(c, c.esi);  // 0077E800 push esi
    Push(c, 0x800u);  // 0077E801 push 0x800
    Push(c, 0x0u);  // 0077E806 push 0x00
    CallAt(c, R32(0x922234u), 0x0077E80E);  // 0077E808 call [0x00922234]
    c.ecx = c.eax;  // 0077E80E mov ecx, eax
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0077E810 cdq
    c.esi = 0x3u;  // 0077E811 mov esi, 0x03
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x77E816, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x77E816, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x77E816, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0077E816 idiv esi
    c.esp = c.esp + 0x8u;  // 0077E818 add esp, 0x08
    c.esi = Pop(c);  // 0077E81B pop esi
    if (c.edx != 0) {  // 0077E81E jz 0x0077E833
        c.eax = R32(c.esp + 0x10u);  // 0077E820 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x4u);  // 0077E824 mov ecx, [esp+0x04]
        Push(c, c.eax);  // 0077E828 push eax
        Push(c, c.ecx);  // 0077E829 push ecx
        CallAt(c, 0x0077CB10, 0x0077E82F);  // 0077E82A call 0x0077CB10
        c.esp = c.esp + 0x8u;  // 0077E82F add esp, 0x08
        return Ret(c);  // 0077E832 ret
    }
    c.ecx = c.ecx & 0x80000001u;  // 0077E833 and ecx, 0x80000001
    if (int32_t(c.ecx) < 0) {  // 0077E839 jns 0x0077E840
        c.ecx = c.ecx - 1u;  // 0077E83B dec ecx
        c.ecx = c.ecx | 0xFFFFFFFEu;  // 0077E83C or ecx, 0xFFFFFFFE
        c.ecx = c.ecx + 1u;  // 0077E83F inc ecx
    }
    if (c.ecx == 0) goto loc_0077E855;  // 0077E840 jz 0x0077E855 (zero after the and, or after the inc)
    c.edx = R32(c.esp + 0x10u);  // 0077E842 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x8u);  // 0077E846 mov eax, [esp+0x08]
    Push(c, c.edx);  // 0077E84A push edx
    Push(c, c.eax);  // 0077E84B push eax
    CallAt(c, 0x0077CB10, 0x0077E851);  // 0077E84C call 0x0077CB10
    c.esp = c.esp + 0x8u;  // 0077E851 add esp, 0x08
    return Ret(c);  // 0077E854 ret
loc_0077E855:
    c.ecx = R32(c.esp + 0x10u);  // 0077E855 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0077E859 mov edx, [esp+0x0C]
    Push(c, c.ecx);  // 0077E85D push ecx
    Push(c, c.edx);  // 0077E85E push edx
    CallAt(c, 0x0077CB10, 0x0077E864);  // 0077E85F call 0x0077CB10
    c.esp = c.esp + 0x8u;  // 0077E864 add esp, 0x08
    return Ret(c);  // 0077E867 ret
}

// Scr_StartThread_ent_BUCHHOLZ_2 (007800F0): calls BroLvl_buchholz_GetEntArrayCall_1 ("event3_flak1"), Scr_StartThread_ent_ent_vec_LIBEATOR, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void Scr_StartThread_ent_BUCHHOLZ_2(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 007800F0 sub esp, 0x14
    Push(c, c.esi);  // 007800F3 push esi
    Push(c, c.ecx);  // 007800F4 push ecx
    c.ecx = c.esp;  // 007800F5 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007800F7 mov [esp+0x08], esp
    Push(c, 0x7FF624u);  // 007800FB push 0x7FF624
    CallAt(c, 0x0011EB50, 0x00780105);  // 00780100 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00780105 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00780109 push eax
    CallAt(c, 0x00764E40, 0x0078010F);  // 0078010A call 0x00764E40
    c.xmm[0] = X86Xmm{};  // 0078010F xorps xmm0, xmm0
    c.esi = R32(c.esp + 0xCu);  // 00780112 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 00780116 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00780119 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0078011D push ecx
    Push(c, 0x92208Cu);  // 0078011E push 0x92208C
    Push(c, c.ecx);  // 00780123 push ecx
    c.eax = c.esp;  // 00780124 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00780126 mov [esp+0x14], esp
    Push(c, 0x77A050u);  // 0078012A push 0x77A050
    Push(c, 0x0u);  // 0078012F push 0x00
    Push(c, 0x0u);  // 00780131 push 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00780133 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00780139 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 0078013F movss xmm0, dword ptr [0x0083EC30]
    Push(c, 0x0u);  // 00780147 push 0x00
    Push(c, 0x0u);  // 00780149 push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0078014B movss [esp+0x34], xmm0
    W32(c.eax, c.esi);  // 00780151 mov [eax], esi
    CallAt(c, 0x005B4860, 0x00780158);  // 00780153 call 0x005B4860
    Push(c, 0xCu);  // 00780158 push 0x0C
    CallAt(c, R32(0x922928u), 0x00780160);  // 0078015A call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00780160 add esp, 0x24
    if (c.eax != 0) {  // 00780165 jz 0x00780179
        W32(c.eax, 0x7F5BA0u);  // 00780167 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77F010u);  // 0078016D mov dword ptr [eax+0x04], 0x77F010
        W32(c.eax + 0x8u, c.esi);  // 00780174 mov [eax+0x08], esi
        goto loc_0078017B;  // 00780177 jmp 0x0078017B
    }
    c.eax = 0u;  // 00780179 xor eax, eax
loc_0078017B:
    Push(c, 0x0u);  // 0078017B push 0x00
    Push(c, c.eax);  // 0078017D push eax
    Push(c, c.esi);  // 0078017E push esi
    Push(c, 0x0u);  // 0078017F push 0x00
    Push(c, 0x0u);  // 00780181 push 0x00
    Push(c, 0x0u);  // 00780183 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078018B);  // 00780185 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0078018B add esp, 0x18
    c.esi = Pop(c);  // 0078018E pop esi
    c.esp = c.esp + 0x14u;  // 0078018F add esp, 0x14
    return Ret(c);  // 00780192 ret
}

// BroLvl_buchholz_SetFloat18LoopTail (0078048D): calls DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's Actor_SetAllowedStances, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_SetFloat18LoopTail(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 0078048D lea ecx, [ecx]
loc_00780490:
    c.ebx = c.esi - 0x1u;  // 00780490 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00780495 jnb 0x007804A0
        c.ecx = R32(c.esp + 0x10u);  // 00780497 mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 0078049B lea eax, [edi+ecx*1]
        goto loc_007804B4;  // 0078049E jmp 0x007804B4
    }
    c.edx = c.esi + 0x3u;  // 007804A0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007804A3 push edx
    Push(c, c.esi);  // 007804A4 push esi
    c.ecx = c.esp + 0x18u;  // 007804A5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007804AE);  // 007804A9 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 007804AE mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 007804B2 add eax, edi
loc_007804B4:
    c.ecx = R32(c.eax);  // 007804B4 mov ecx, [eax]
    Push(c, 0x41200000u);  // 007804B6 push 0x41200000
    Push(c, c.ecx);  // 007804BB push ecx
    CallAt(c, R32(0x922DF4u), 0x007804C2);  // 007804BC call [0x00922DF4]
    c.eax = R32(c.esp + 0x20u);  // 007804C2 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 007804C6 add esp, 0x08
    if (c.ebx < c.eax) {  // 007804CB jnb 0x007804D6
        c.edx = R32(c.esp + 0x10u);  // 007804CD mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 007804D1 lea eax, [edi+edx*1]
        goto loc_007804EB;  // 007804D4 jmp 0x007804EB
    }
    c.eax = c.esi + 0x3u;  // 007804D6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 007804D9 push eax
    Push(c, c.esi);  // 007804DA push esi
    c.ecx = c.esp + 0x18u;  // 007804DB lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007804E4);  // 007804DF call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 007804E4 mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 007804E8 lea eax, [edi+ecx*1]
loc_007804EB:
    c.eax = R32(c.eax);  // 007804EB mov eax, [eax]
    Push(c, 0xC1165808u);  // 007804ED push 0xC1165808
    Push(c, 0xC1165808u);  // 007804F2 push 0xC1165808
    Push(c, 0xC1165808u);  // 007804F7 push 0xC1165808
    Push(c, c.eax);  // 007804FC push eax
    CallAt(c, R32(0x922710u), 0x00780503);  // 007804FD call [0x00922710]
    c.ecx = R32(c.esp + 0x28u);  // 00780503 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00780507 add esp, 0x10
    c.esi = c.esi + 1u;  // 0078050A inc esi
    c.eax = 0u;  // 0078050B xor eax, eax
    c.edi = c.edi + 0x4u;  // 0078050D add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00780510 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00780515 setl al
    if (c.eax != 0) goto loc_00780490;  // 0078051A jnz 0x00780490
    c.eax = R32(c.esp + 0x10u);  // 00780520 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00780526 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != 0) {  // 0078052E jz 0x00780539
        Push(c, c.eax);  // 00780530 push eax
        CallAt(c, 0x002F5E10, 0x00780536);  // 00780531 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00780536 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00780539 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0078053D pop edi
    c.esi = Pop(c);  // 0078053E pop esi
    W32(c.fs_base, c.ecx);  // 0078053F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00780546 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00780547 add esp, 0x1C
    return Ret(c);  // 0078054A ret
}

// BroLvl_buchholz_Ev3BarnAttackersThread (00781C10): calls 0x76DCC0 ("ev3_barn_attackers"), Scr_StartThread_ent_BUCHHOLZ_2 (2 times)
void BroLvl_buchholz_Ev3BarnAttackersThread(X86Context& c) {
    Push(c, c.ecx);  // 00781C10 push ecx
    Push(c, c.ecx);  // 00781C11 push ecx
    c.ecx = c.esp;  // 00781C12 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00781C14 mov [esp+0x04], esp
    Push(c, 0x821678u);  // 00781C18 push 0x821678
    CallAt(c, 0x0011EB50, 0x00781C22);  // 00781C1D call 0x0011EB50
    CallAt(c, 0x0076DCC0, 0x00781C27);  // 00781C22 call 0x0076DCC0
    c.eax = R32(0x922078u);  // 00781C27 mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00781C2C add esp, 0x04
    if (c.eax != 0) {  // 00781C31 jz 0x00781C4A
        Push(c, c.ecx);  // 00781C33 push ecx
        c.eax = c.eax + 0x4u;  // 00781C34 add eax, 0x04
        c.eax = R32(c.eax);  // 00781C37 mov eax, [eax]
        c.ecx = c.esp;  // 00781C39 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 00781C3B mov [esp+0x04], esp
        W32(c.ecx, c.eax);  // 00781C3F mov [ecx], eax
        CallAt(c, 0x007800F0, 0x00781C46);  // 00781C41 call 0x007800F0
        c.esp = c.esp + 0x8u;  // 00781C46 add esp, 0x08
        return Ret(c);  // 00781C49 ret
    }
    Push(c, c.ecx);  // 00781C4A push ecx
    c.eax = 0u;  // 00781C4B xor eax, eax
    c.eax = R32(c.eax);  // 00781C4D mov eax, [eax]
    c.ecx = c.esp;  // 00781C4F mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00781C51 mov [esp+0x04], esp
    W32(c.ecx, c.eax);  // 00781C55 mov [ecx], eax
    CallAt(c, 0x007800F0, 0x00781C5C);  // 00781C57 call 0x007800F0
    c.esp = c.esp + 0x8u;  // 00781C5C add esp, 0x08
    return Ret(c);  // 00781C5F ret
}

// BroLvl_buchholz_StartThreadAndNotify (007824E0): calls Scr_StartThreadFunctor1, the script interface's Scr_QueueNotify (2 times) (notify hash 0xD81186CC)
void BroLvl_buchholz_StartThreadAndNotify(X86Context& c) {
    c.eax = R32(0x922078u);  // 007824E0 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007824E7 jz 0x007824EE
        c.ecx = c.eax + 0x4u;  // 007824E9 lea ecx, [eax+0x04]
        goto loc_007824F0;  // 007824EC jmp 0x007824F0
    }
    c.ecx = 0u;  // 007824EE xor ecx, ecx
loc_007824F0:
    Push(c, c.ecx);  // 007824F0 push ecx
    c.ecx = R32(c.ecx);  // 007824F1 mov ecx, [ecx]
    c.eax = c.esp;  // 007824F3 mov eax, esp
    Push(c, 0x780B90u);  // 007824F5 push 0x780B90
    Push(c, 0x0u);  // 007824FA push 0x00
    Push(c, 0x0u);  // 007824FC push 0x00
    Push(c, 0x0u);  // 007824FE push 0x00
    Push(c, 0x0u);  // 00782500 push 0x00
    W32(c.eax, c.ecx);  // 00782502 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00782509);  // 00782504 call 0x0011A910
    c.eax = R32(0x922078u);  // 00782509 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0078250E add esp, 0x18
    if (c.eax != 0) {  // 00782513 jz 0x0078252B
        c.edx = R32(c.eax + 0x4u);  // 00782515 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00782518 add eax, 0x04
        Push(c, 0xD81186CCu);  // 0078251B push 0xD81186CC
        Push(c, c.edx);  // 00782520 push edx
        CallAt(c, R32(0x9221A4u), 0x00782527);  // 00782521 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00782527 add esp, 0x08
        return Ret(c);  // 0078252A ret
    }
    c.eax = 0u;  // 0078252B xor eax, eax
    c.edx = R32(c.eax);  // 0078252D mov edx, [eax]
    Push(c, 0xD81186CCu);  // 0078252F push 0xD81186CC
    Push(c, c.edx);  // 00782534 push edx
    CallAt(c, R32(0x9221A4u), 0x0078253B);  // 00782535 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0078253B add esp, 0x08
    return Ret(c);  // 0078253E ret
}

// Scr_StartThread_ent_BUCHHOLZ_3 (00782B60): calls the script interface's GScr_GetEntArray ("ev9_flak1_sound"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_buchholz_Event11Start; in an SEH frame, its script strings released
void Scr_StartThread_ent_BUCHHOLZ_3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00782B60 push 0xFFFFFFFF
    Push(c, 0x3691DBu);  // 00782B62 push 0x3691DB
    c.eax = R32(c.fs_base);  // 00782B67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00782B6D push eax
    W32(c.fs_base, c.esp);  // 00782B6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00782B75 push ecx
    Push(c, 0x821C0Cu);  // 00782B76 push 0x821C0C
    c.ecx = c.esp + 0x4u;  // 00782B7B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00782B84);  // 00782B7F call 0x0011EB50
    Push(c, 0x0u);  // 00782B84 push 0x00
    Push(c, 0x0u);  // 00782B86 push 0x00
    Push(c, 0x0u);  // 00782B88 push 0x00
    c.eax = c.esp + 0xCu;  // 00782B8A lea eax, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 00782B8E push 0xD786B4C
    Push(c, c.eax);  // 00782B93 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00782B94 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221C4u), 0x00782BA2);  // 00782B9C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00782BA2 add esp, 0x14
    c.ecx = c.esp;  // 00782BA5 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00782BA8 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00782BB5);  // 00782BB0 call 0x0011D640
    c.eax = R32(0x922078u);  // 00782BB5 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00782BBC jz 0x00782BC3
        c.eax = c.eax + 0x4u;  // 00782BBE add eax, 0x04
        goto loc_00782BC5;  // 00782BC1 jmp 0x00782BC5
    }
    c.eax = 0u;  // 00782BC3 xor eax, eax
loc_00782BC5:
    Push(c, c.esi);  // 00782BC5 push esi
    c.esi = R32(c.eax);  // 00782BC6 mov esi, [eax]
    Push(c, 0xCu);  // 00782BC8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00782BD0);  // 00782BCA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00782BD0 add esp, 0x04
    if (c.eax != 0) {  // 00782BD5 jz 0x00782BE9
        W32(c.eax, 0x7F5BA0u);  // 00782BD7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7814C0u);  // 00782BDD mov dword ptr [eax+0x04], 0x7814C0
        W32(c.eax + 0x8u, c.esi);  // 00782BE4 mov [eax+0x08], esi
        goto loc_00782BEB;  // 00782BE7 jmp 0x00782BEB
    }
    c.eax = 0u;  // 00782BE9 xor eax, eax
loc_00782BEB:
    Push(c, 0x0u);  // 00782BEB push 0x00
    Push(c, c.eax);  // 00782BED push eax
    Push(c, c.esi);  // 00782BEE push esi
    Push(c, 0x0u);  // 00782BEF push 0x00
    Push(c, 0x0u);  // 00782BF1 push 0x00
    Push(c, 0x0u);  // 00782BF3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00782BFB);  // 00782BF5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 00782BFB mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00782BFF add esp, 0x18
    c.esi = Pop(c);  // 00782C02 pop esi
    W32(c.fs_base, c.ecx);  // 00782C03 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00782C0A add esp, 0x10
    return Ret(c);  // 00782C0D ret
}

// BroLvl_buchholz_Ev2Barn1 (00782CA0): calls Scr_StartThread_ent_str_f_KASSPASS ("ev2_node_path_1a"), Scr_StartThread_ent_str_f_KASSPASS ("ev2_node_path_1b"), Scr_StartThread_ent_str_f_KASSPASS ("ev2_node_path_1c"), BroLvl_buchholz_GetEntArrayCall_1 ("ev2_barn1_door_right"), BroLvl_buchholz_GetEntArrayCall_1 ("ev2_barn1_door_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, PtrVector_Assign_PROLOGUE_45C270 ("ev2_barn1_clear"), BroLvl_buchholz_BarnDoorsOpen; threads of BroLvl_buchholz_Ev2Group1; in an SEH frame, its script strings released
void BroLvl_buchholz_Ev2Barn1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00782CA0 push 0xFFFFFFFF
    Push(c, 0x369205u);  // 00782CA2 push 0x369205
    c.eax = R32(c.fs_base);  // 00782CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00782CAD push eax
    W32(c.fs_base, c.esp);  // 00782CAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00782CB5 sub esp, 0x10
    Push(c, c.ebx);  // 00782CB8 push ebx
    Push(c, c.esi);  // 00782CB9 push esi
    Push(c, c.edi);  // 00782CBA push edi
    Push(c, 0x821C80u);  // 00782CBB push 0x821C80
    c.ecx = c.esp + 0x14u;  // 00782CC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00782CC9);  // 00782CC4 call 0x0011EB50
    c.edx = R32(0x922078u);  // 00782CC9 mov edx, [0x00922078]
    c.ecx = c.esp + 0xFu;  // 00782CCF lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00782CD3 push ecx
    Push(c, c.eax);  // 00782CD4 push eax
    Push(c, c.ecx);  // 00782CD5 push ecx
    c.ecx = R32(c.edx + 0x868u);  // 00782CD6 mov ecx, [edx+0x868]
    c.eax = c.esp;  // 00782CDC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00782CDE mov [esp+0x20], esp
    Push(c, 0x76AF00u);  // 00782CE2 push 0x76AF00
    Push(c, 0x0u);  // 00782CE7 push 0x00
    Push(c, 0x0u);  // 00782CE9 push 0x00
    Push(c, 0x0u);  // 00782CEB push 0x00
    c.ebx = 0x1u;  // 00782CED mov ebx, 0x01
    Push(c, 0x0u);  // 00782CF2 push 0x00
    W32(c.esp + 0x44u, 0x0u);  // 00782CF4 mov dword ptr [esp+0x44], 0x00
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 00782CFC mov byte ptr [esp+0x2F], bl
    W32(c.eax, c.ecx);  // 00782D00 mov [eax], ecx
    CallAt(c, 0x0052CDC0, 0x00782D07);  // 00782D02 call 0x0052CDC0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00782D07 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x20u;  // 00782D0A add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 00782D0D lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 00782D11 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00782D1A);  // 00782D15 call 0x0011D640
    Push(c, 0x821C6Cu);  // 00782D1A push 0x821C6C
    c.ecx = c.esp + 0x14u;  // 00782D1F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00782D28);  // 00782D23 call 0x0011EB50
    c.edx = c.esp + 0xFu;  // 00782D28 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00782D2C push edx
    Push(c, c.eax);  // 00782D2D push eax
    Push(c, c.ecx);  // 00782D2E push ecx
    c.ecx = R32(0x922078u);  // 00782D2F mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x930u);  // 00782D35 mov edx, [ecx+0x930]
    c.eax = c.esp;  // 00782D3B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00782D3D mov [esp+0x20], esp
    Push(c, 0x76AF00u);  // 00782D41 push 0x76AF00
    Push(c, 0x0u);  // 00782D46 push 0x00
    Push(c, 0x0u);  // 00782D48 push 0x00
    Push(c, 0x0u);  // 00782D4A push 0x00
    Push(c, 0x0u);  // 00782D4C push 0x00
    W32(c.esp + 0x44u, c.ebx);  // 00782D4E mov [esp+0x44], ebx
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 00782D52 mov byte ptr [esp+0x2F], bl
    W32(c.eax, c.edx);  // 00782D56 mov [eax], edx
    CallAt(c, 0x0052CDC0, 0x00782D5D);  // 00782D58 call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 00782D5D add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 00782D60 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 00782D64 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00782D6D);  // 00782D68 call 0x0011D640
    Push(c, 0x821C58u);  // 00782D6D push 0x821C58
    c.ecx = c.esp + 0x14u;  // 00782D72 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00782D7B);  // 00782D76 call 0x0011EB50
    c.edx = R32(0x922078u);  // 00782D7B mov edx, [0x00922078]
    c.ecx = c.esp + 0xFu;  // 00782D81 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00782D85 push ecx
    Push(c, c.eax);  // 00782D86 push eax
    Push(c, c.ecx);  // 00782D87 push ecx
    c.ecx = R32(c.edx + 0x8D0u);  // 00782D88 mov ecx, [edx+0x8D0]
    c.eax = c.esp;  // 00782D8E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00782D90 mov [esp+0x20], esp
    Push(c, 0x76AF00u);  // 00782D94 push 0x76AF00
    Push(c, 0x0u);  // 00782D99 push 0x00
    Push(c, 0x0u);  // 00782D9B push 0x00
    Push(c, 0x0u);  // 00782D9D push 0x00
    Push(c, 0x0u);  // 00782D9F push 0x00
    W32(c.esp + 0x44u, 0x2u);  // 00782DA1 mov dword ptr [esp+0x44], 0x02
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 00782DA9 mov byte ptr [esp+0x2F], bl
    W32(c.eax, c.ecx);  // 00782DAD mov [eax], ecx
    CallAt(c, 0x0052CDC0, 0x00782DB4);  // 00782DAF call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 00782DB4 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 00782DB7 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 00782DBB mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00782DC4);  // 00782DBF call 0x0011D640
    Push(c, c.ecx);  // 00782DC4 push ecx
    c.ecx = c.esp;  // 00782DC5 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00782DC7 mov [esp+0x18], esp
    Push(c, 0x821C40u);  // 00782DCB push 0x821C40
    CallAt(c, 0x0011EB50, 0x00782DD5);  // 00782DD0 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00782DD5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00782DD9 push edx
    CallAt(c, 0x00764E40, 0x00782DDF);  // 00782DDA call 0x00764E40
    c.esp = c.esp + 0x4u;  // 00782DDF add esp, 0x04
    c.ecx = c.esp;  // 00782DE2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00782DE4 mov [esp+0x14], esp
    Push(c, 0x821C2Cu);  // 00782DE8 push 0x821C2C
    CallAt(c, 0x0011EB50, 0x00782DF2);  // 00782DED call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00782DF2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00782DF6 push eax
    CallAt(c, 0x00764E40, 0x00782DFC);  // 00782DF7 call 0x00764E40
    c.eax = R32(0x922078u);  // 00782DFC mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00782E01 add esp, 0x08
    if (c.eax != 0) {  // 00782E06 jz 0x00782E0D
        c.eax = c.eax + 0x4u;  // 00782E08 add eax, 0x04
        goto loc_00782E0F;  // 00782E0B jmp 0x00782E0F
    }
    c.eax = 0u;  // 00782E0D xor eax, eax
loc_00782E0F:
    c.edi = R32(c.eax);  // 00782E0F mov edi, [eax]
    Push(c, 0xCu);  // 00782E11 push 0x0C
    CallAt(c, R32(0x922928u), 0x00782E19);  // 00782E13 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00782E19 add esp, 0x04
    if (c.eax != 0) {  // 00782E1E jz 0x00782E32
        W32(c.eax, 0x7F5BA0u);  // 00782E20 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7819C0u);  // 00782E26 mov dword ptr [eax+0x04], 0x7819C0
        W32(c.eax + 0x8u, c.edi);  // 00782E2D mov [eax+0x08], edi
        goto loc_00782E34;  // 00782E30 jmp 0x00782E34
    }
    c.eax = 0u;  // 00782E32 xor eax, eax
loc_00782E34:
    Push(c, 0x0u);  // 00782E34 push 0x00
    Push(c, c.eax);  // 00782E36 push eax
    Push(c, c.edi);  // 00782E37 push edi
    Push(c, 0x0u);  // 00782E38 push 0x00
    Push(c, 0x0u);  // 00782E3A push 0x00
    Push(c, 0x0u);  // 00782E3C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00782E44);  // 00782E3E call [0x0092216C]
    c.eax = R32(0x922078u);  // 00782E44 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00782E49 add esp, 0x18
    if (c.eax != 0) {  // 00782E4E jz 0x00782E55
        c.edi = c.eax + 0x4u;  // 00782E50 lea edi, [eax+0x04]
        goto loc_00782E57;  // 00782E53 jmp 0x00782E57
    }
    c.edi = 0u;  // 00782E55 xor edi, edi
loc_00782E57:
    c.edx = R32(c.esp + 0x14u);  // 00782E57 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 00782E5B push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00782E5C mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00782E60 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00782E62 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00782E66 push ecx
    W32(c.eax, c.ecx);  // 00782E67 mov [eax], ecx
    W32(c.esp + 0x20u, c.esp);  // 00782E69 mov [esp+0x20], esp
    c.eax = c.esp;  // 00782E6D mov eax, esp
    Push(c, c.ecx);  // 00782E6F push ecx
    c.ecx = c.esp;  // 00782E70 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00782E72 mov [esp+0x24], esp
    Push(c, 0x820E14u);  // 00782E76 push 0x820E14
    W32(c.eax, c.edx);  // 00782E7B mov [eax], edx
    CallAt(c, 0x0011EB50, 0x00782E82);  // 00782E7D call 0x0011EB50
    c.eax = R32(0x922078u);  // 00782E82 mov eax, [0x00922078]
    c.esp = c.esp - 0xCu;  // 00782E87 sub esp, 0x0C
    c.ecx = c.esp;  // 00782E8A mov ecx, esp
    c.eax = c.eax + 0x91Cu;  // 00782E8C add eax, 0x91C
    W32(c.esp + 0x2Cu, c.esp);  // 00782E91 mov [esp+0x2C], esp
    Push(c, c.eax);  // 00782E95 push eax
    W32(c.esp + 0x40u, 0x3u);  // 00782E96 mov dword ptr [esp+0x40], 0x03
    W32(c.ecx, 0x0u);  // 00782E9E mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 00782EA4 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 00782EAB mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x00782EB7);  // 00782EB2 call 0x0045C270
    Push(c, c.ecx);  // 00782EB7 push ecx
    c.ecx = R32(c.edi);  // 00782EB8 mov ecx, [edi]
    c.eax = c.esp;  // 00782EBA mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00782EBC mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 00782EC0 mov [eax], ecx
    W32(c.esp + 0x40u, c.esi);  // 00782EC2 mov [esp+0x40], esi
    CallAt(c, 0x00773040, 0x00782ECB);  // 00782EC6 call 0x00773040
    c.ecx = R32(c.esp + 0x38u);  // 00782ECB mov ecx, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 00782ECF add esp, 0x1C
    c.edi = Pop(c);  // 00782ED2 pop edi
    c.esi = Pop(c);  // 00782ED3 pop esi
    W32(c.fs_base, c.ecx);  // 00782ED4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00782EDB pop ebx
    c.esp = c.esp + 0x1Cu;  // 00782EDC add esp, 0x1C
    return Ret(c);  // 00782EDF ret
}

// BroLvl_buchholz_Ev3FlakTarget1Thread (007835B0): calls the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayCall_1 ("ev3_flak_target1"), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_AddObjective (notify hash 0x6A51B4F0); sets to 1 the byte +0x914 of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Event3Flak1Bomb
void BroLvl_buchholz_Ev3FlakTarget1Thread(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x922078u);  // 007835B0 mov eax, [0x00922078]
    W8(c.eax + 0x914u, uint8_t(0x1u));  // 007835B5 mov byte ptr [eax+0x914], 0x01
    c.eax = R32(0x922078u);  // 007835BC mov eax, [0x00922078]
    c.esp = c.esp - 0x10u;  // 007835C1 sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 007835C6 push esi
    if (ua != 0) {  // 007835C7 jz 0x007835CE
        c.eax = c.eax + 0x4u;  // 007835C9 add eax, 0x04
        goto loc_007835D0;  // 007835CC jmp 0x007835D0
    }
    c.eax = 0u;  // 007835CE xor eax, eax
loc_007835D0:
    c.eax = R32(c.eax);  // 007835D0 mov eax, [eax]
    Push(c, 0x6A51B4F0u);  // 007835D2 push 0x6A51B4F0
    Push(c, c.eax);  // 007835D7 push eax
    CallAt(c, R32(0x9221A4u), 0x007835DE);  // 007835D8 call [0x009221A4]
    c.eax = R32(0x922078u);  // 007835DE mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 007835E3 add esp, 0x08
    if (c.eax != 0) {  // 007835E8 jz 0x007835EF
        c.eax = c.eax + 0x4u;  // 007835EA add eax, 0x04
        goto loc_007835F1;  // 007835ED jmp 0x007835F1
    }
    c.eax = 0u;  // 007835EF xor eax, eax
loc_007835F1:
    c.esi = R32(c.eax);  // 007835F1 mov esi, [eax]
    Push(c, 0xCu);  // 007835F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x007835FB);  // 007835F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007835FB add esp, 0x04
    if (c.eax != 0) {  // 00783600 jz 0x00783614
        W32(c.eax, 0x7F5BA0u);  // 00783602 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x782EE0u);  // 00783608 mov dword ptr [eax+0x04], 0x782EE0
        W32(c.eax + 0x8u, c.esi);  // 0078360F mov [eax+0x08], esi
        goto loc_00783616;  // 00783612 jmp 0x00783616
    }
    c.eax = 0u;  // 00783614 xor eax, eax
loc_00783616:
    Push(c, 0x0u);  // 00783616 push 0x00
    Push(c, c.eax);  // 00783618 push eax
    Push(c, c.esi);  // 00783619 push esi
    Push(c, 0x0u);  // 0078361A push 0x00
    Push(c, 0x0u);  // 0078361C push 0x00
    Push(c, 0x0u);  // 0078361E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00783626);  // 00783620 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00783626 add esp, 0x14
    c.ecx = c.esp;  // 00783629 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0078362B mov [esp+0x08], esp
    Push(c, 0x821CB8u);  // 0078362F push 0x821CB8
    CallAt(c, 0x0011EB50, 0x00783639);  // 00783634 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 00783639 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0078363D push ecx
    CallAt(c, 0x00764E40, 0x00783643);  // 0078363E call 0x00764E40
    c.edx = R32(c.esp + 0xCu);  // 00783643 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 00783647 push edx
    c.eax = c.esp + 0x14u;  // 00783648 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078364C push eax
    CallAt(c, R32(0x922B20u), 0x00783653);  // 0078364D call [0x00922B20]
    c.edx = R32(c.eax);  // 00783653 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 00783655 add esp, 0x04
    c.ecx = c.esp;  // 00783658 mov ecx, esp
    W32(c.ecx, c.edx);  // 0078365A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0078365C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0078365F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00783662 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00783665 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00783666 mov [ecx+0x08], eax
    c.eax = c.esp;  // 00783669 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0078366B mov [esp+0x14], esp
    W32(c.eax, 0x1u);  // 0078366F mov dword ptr [eax], 0x01
    CallAt(c, 0x007748B0, 0x0078367A);  // 00783675 call 0x007748B0
    c.eax = R32(c.esp + 0x28u);  // 0078367A mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 0078367E add esp, 0x10
    W32(c.eax, 0x0u);  // 00783681 mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 00783687 pop esi
    c.esp = c.esp + 0x10u;  // 00783688 add esp, 0x10
    return Ret(c);  // 0078368B ret
}

// BroLvl_buchholz_SetupEvent2Barn3 (00783BE0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_buchholz_GetEntArrayCall_1 ("ev2_trigger_player_barn3"), Scr_HashName ("buchholz_event2::PlayerTriggerBarn3"), the script interface's GScr_SetEntVar, BroLvl_buchholz_GetEntArrayCall_1 ("ev2_objective_a"), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_AddObjective, 0x77CCD0 (7 times), the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_SetSpeed, ScrField_h147beb00, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_SetSpeed, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_buchholz_Ev2PanzerschreckGuy
void BroLvl_buchholz_SetupEvent2Barn3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x922078u);  // 00783BE0 mov eax, [0x00922078]
    c.esp = c.esp - 0x14u;  // 00783BE5 sub esp, 0x14
    Push(c, c.ebx);  // 00783BE8 push ebx
    c.ebx = 0u;  // 00783BE9 xor ebx, ebx
    W8(c.eax + 0x90Cu, uint8_t((c.ebx & 0xFF)));  // 00783BEB mov byte ptr [eax+0x90C], bl
    c.ecx = R32(0x922078u);  // 00783BF1 mov ecx, [0x00922078]
    W8(c.ecx + 0x90Du, uint8_t((c.ebx & 0xFF)));  // 00783BF7 mov byte ptr [ecx+0x90D], bl
    c.edx = R32(0x922078u);  // 00783BFD mov edx, [0x00922078]
    W8(c.edx + 0x90Eu, uint8_t((c.ebx & 0xFF)));  // 00783C03 mov byte ptr [edx+0x90E], bl
    c.eax = R32(0x922078u);  // 00783C09 mov eax, [0x00922078]
    W8(c.eax + 0x90Fu, uint8_t((c.ebx & 0xFF)));  // 00783C0E mov byte ptr [eax+0x90F], bl
    c.ecx = R32(0x922078u);  // 00783C14 mov ecx, [0x00922078]
    W8(c.ecx + 0x910u, uint8_t((c.ebx & 0xFF)));  // 00783C1A mov byte ptr [ecx+0x910], bl
    c.edx = R32(0x922078u);  // 00783C20 mov edx, [0x00922078]
    W8(c.edx + 0x911u, uint8_t((c.ebx & 0xFF)));  // 00783C26 mov byte ptr [edx+0x911], bl
    c.eax = R32(0x922078u);  // 00783C2C mov eax, [0x00922078]
    W8(c.eax + 0x912u, uint8_t((c.ebx & 0xFF)));  // 00783C31 mov byte ptr [eax+0x912], bl
    c.ecx = R32(0x922078u);  // 00783C37 mov ecx, [0x00922078]
    W8(c.ecx + 0x913u, uint8_t((c.ebx & 0xFF)));  // 00783C3D mov byte ptr [ecx+0x913], bl
    c.edx = R32(0x922078u);  // 00783C43 mov edx, [0x00922078]
    W8(c.edx + 0x914u, uint8_t((c.ebx & 0xFF)));  // 00783C49 mov byte ptr [edx+0x914], bl
    c.eax = R32(0x922078u);  // 00783C4F mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x918u);  // 00783C54 mov eax, [eax+0x918]
    Push(c, c.esi);  // 00783C5A push esi
    Push(c, c.edi);  // 00783C5B push edi
    Push(c, c.eax);  // 00783C5C push eax
    CallAt(c, 0x0011DB20, 0x00783C62);  // 00783C5D call 0x0011DB20
    c.esi = c.eax;  // 00783C62 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00783C64 add esp, 0x04
    if (c.esi == c.ebx) {  // 00783C69 jnz 0x00783C70
        c.esi = 0x922E94u;  // 00783C6B mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00783C70 push 0xAA24D8BA
    c.ecx = c.esi;  // 00783C75 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00783C7C);  // 00783C77 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00783C7E jnz 0x00783C92
        c.eax = R32(0x922EC0u);  // 00783C80 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00783C85 push eax
        Push(c, 0xAA24D8BAu);  // 00783C86 push 0xAA24D8BA
        c.ecx = c.esi;  // 00783C8B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00783C92);  // 00783C8D call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00783C92 mov dword ptr [eax], 0x05
    c.ecx = R32(0x922078u);  // 00783C98 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x878u);  // 00783C9E mov eax, [ecx+0x878]
    Push(c, c.eax);  // 00783CA4 push eax
    CallAt(c, 0x0011DB20, 0x00783CAA);  // 00783CA5 call 0x0011DB20
    c.esi = c.eax;  // 00783CAA mov esi, eax
    c.esp = c.esp + 0x4u;  // 00783CAC add esp, 0x04
    if (c.esi == c.ebx) {  // 00783CB1 jnz 0x00783CB8
        c.esi = 0x922E94u;  // 00783CB3 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00783CB8 push 0xAA24D8BA
    c.ecx = c.esi;  // 00783CBD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00783CC4);  // 00783CBF call 0x0011DB70
    if (c.eax == c.ebx) {  // 00783CC6 jnz 0x00783CDA
        c.eax = R32(0x922EC0u);  // 00783CC8 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00783CCD push eax
        Push(c, 0xAA24D8BAu);  // 00783CCE push 0xAA24D8BA
        c.ecx = c.esi;  // 00783CD3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00783CDA);  // 00783CD5 call 0x0011EA10
    }
    Push(c, c.ecx);  // 00783CDA push ecx
    c.ecx = c.esp;  // 00783CDB mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00783CDD mov [esp+0x10], esp
    Push(c, 0x821D40u);  // 00783CE1 push 0x821D40
    W32(c.eax, 0x5u);  // 00783CE6 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x00783CF1);  // 00783CEC call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00783CF1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00783CF5 push edx
    CallAt(c, 0x00764E40, 0x00783CFB);  // 00783CF6 call 0x00764E40
    c.esi = c.eax;  // 00783CFB mov esi, eax
    c.eax = c.esp + 0x18u;  // 00783CFD lea eax, [esp+0x18]
    Push(c, 0x821D1Cu);  // 00783D01 push 0x821D1C
    Push(c, c.eax);  // 00783D06 push eax
    CallAt(c, 0x0011D890, 0x00783D0C);  // 00783D07 call 0x0011D890
    c.eax = R32(c.eax);  // 00783D0C mov eax, [eax]
    c.esi = R32(c.esi);  // 00783D0E mov esi, [esi]
    Push(c, c.eax);  // 00783D10 push eax
    Push(c, 0xE2A210CFu);  // 00783D11 push 0xE2A210CF
    Push(c, c.esi);  // 00783D16 push esi
    CallAt(c, R32(0x9221BCu), 0x00783D1D);  // 00783D17 call [0x009221BC]
    c.esp = c.esp + 0x18u;  // 00783D1D add esp, 0x18
    c.ecx = c.esp;  // 00783D20 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00783D22 mov [esp+0x14], esp
    Push(c, 0x821D0Cu);  // 00783D26 push 0x821D0C
    CallAt(c, 0x0011EB50, 0x00783D30);  // 00783D2B call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00783D30 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00783D34 push ecx
    CallAt(c, 0x00764E40, 0x00783D3A);  // 00783D35 call 0x00764E40
    c.edx = R32(c.eax);  // 00783D3A mov edx, [eax]
    Push(c, c.edx);  // 00783D3C push edx
    c.eax = c.esp + 0x20u;  // 00783D3D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00783D41 push eax
    CallAt(c, R32(0x922B20u), 0x00783D48);  // 00783D42 call [0x00922B20]
    c.edx = R32(c.eax);  // 00783D48 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 00783D4A add esp, 0x04
    c.ecx = c.esp;  // 00783D4D mov ecx, esp
    W32(c.ecx, c.edx);  // 00783D4F mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00783D51 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00783D54 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00783D57 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00783D5A push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00783D5B mov [ecx+0x08], eax
    c.eax = c.esp;  // 00783D5E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00783D60 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 00783D64 mov [eax], ebx
    CallAt(c, 0x007748B0, 0x00783D6B);  // 00783D66 call 0x007748B0
    c.eax = 0xEFD86FF6u;  // 00783D6B mov eax, 0xEFD86FF6
    Push(c, 0x7834B0u);  // 00783D70 push 0x7834B0
    c.ecx = 0xCD170A73u;  // 00783D75 mov ecx, 0xCD170A73
    Push(c, c.eax);  // 00783D7A push eax
    Push(c, c.ecx);  // 00783D7B push ecx
    CallAt(c, 0x0077CCD0, 0x00783D81);  // 00783D7C call 0x0077CCD0
    c.eax = 0xAC724C3u;  // 00783D81 mov eax, 0xAC724C3
    Push(c, 0x781680u);  // 00783D86 push 0x781680
    c.ecx = 0xCD170A73u;  // 00783D8B mov ecx, 0xCD170A73
    Push(c, c.eax);  // 00783D90 push eax
    Push(c, c.ecx);  // 00783D91 push ecx
    CallAt(c, 0x0077CCD0, 0x00783D97);  // 00783D92 call 0x0077CCD0
    c.eax = 0x649ACC8Eu;  // 00783D97 mov eax, 0x649ACC8E
    Push(c, 0x768790u);  // 00783D9C push 0x768790
    c.ecx = 0xCD170A73u;  // 00783DA1 mov ecx, 0xCD170A73
    Push(c, c.eax);  // 00783DA6 push eax
    Push(c, c.ecx);  // 00783DA7 push ecx
    CallAt(c, 0x0077CCD0, 0x00783DAD);  // 00783DA8 call 0x0077CCD0
    c.eax = 0x41158E0Du;  // 00783DAD mov eax, 0x41158E0D
    Push(c, 0x77DF30u);  // 00783DB2 push 0x77DF30
    c.ecx = 0xCD170A73u;  // 00783DB7 mov ecx, 0xCD170A73
    Push(c, c.eax);  // 00783DBC push eax
    Push(c, c.ecx);  // 00783DBD push ecx
    CallAt(c, 0x0077CCD0, 0x00783DC3);  // 00783DBE call 0x0077CCD0
    c.esp = c.esp + 0x40u;  // 00783DC3 add esp, 0x40
    c.eax = 0x41158E0Cu;  // 00783DC6 mov eax, 0x41158E0C
    Push(c, 0x77DF90u);  // 00783DCB push 0x77DF90
    c.ecx = 0xCD170A73u;  // 00783DD0 mov ecx, 0xCD170A73
    Push(c, c.eax);  // 00783DD5 push eax
    Push(c, c.ecx);  // 00783DD6 push ecx
    CallAt(c, 0x0077CCD0, 0x00783DDC);  // 00783DD7 call 0x0077CCD0
    c.eax = 0x61C1091Au;  // 00783DDC mov eax, 0x61C1091A
    Push(c, 0x77FCC0u);  // 00783DE1 push 0x77FCC0
    c.ecx = 0xCD170A73u;  // 00783DE6 mov ecx, 0xCD170A73
    Push(c, c.eax);  // 00783DEB push eax
    Push(c, c.ecx);  // 00783DEC push ecx
    CallAt(c, 0x0077CCD0, 0x00783DF2);  // 00783DED call 0x0077CCD0
    c.eax = 0xE2A03A63u;  // 00783DF2 mov eax, 0xE2A03A63
    Push(c, 0x7816B0u);  // 00783DF7 push 0x7816B0
    c.ecx = 0xCD170A73u;  // 00783DFC mov ecx, 0xCD170A73
    Push(c, c.eax);  // 00783E01 push eax
    Push(c, c.ecx);  // 00783E02 push ecx
    CallAt(c, 0x0077CCD0, 0x00783E08);  // 00783E03 call 0x0077CCD0
    c.ecx = R32(0x922078u);  // 00783E08 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x918u);  // 00783E0E mov edx, [ecx+0x918]
    Push(c, c.edx);  // 00783E14 push edx
    CallAt(c, R32(0x922880u), 0x00783E1B);  // 00783E15 call [0x00922880]
    c.eax = R32(0x922078u);  // 00783E1B mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x918u);  // 00783E20 mov esi, [eax+0x918]
    Push(c, 0x10u);  // 00783E26 push 0x10
    CallAt(c, R32(0x922928u), 0x00783E2E);  // 00783E28 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 00783E2E add esp, 0x2C
    if (c.eax != c.ebx) {  // 00783E33 jz 0x00783E4E
        W32(c.eax, 0x7F4B00u);  // 00783E35 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x77CD50u);  // 00783E3B mov dword ptr [eax+0x04], 0x77CD50
        W32(c.eax + 0x8u, c.esi);  // 00783E42 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A73u);  // 00783E45 mov dword ptr [eax+0x0C], 0xCD170A73
        goto loc_00783E50;  // 00783E4C jmp 0x00783E50
    }
    c.eax = 0u;  // 00783E4E xor eax, eax
loc_00783E50:
    Push(c, c.ebx);  // 00783E50 push ebx
    Push(c, c.eax);  // 00783E51 push eax
    Push(c, c.esi);  // 00783E52 push esi
    Push(c, c.ebx);  // 00783E53 push ebx
    Push(c, c.ebx);  // 00783E54 push ebx
    Push(c, c.ebx);  // 00783E55 push ebx
    CallAt(c, R32(0x92216Cu), 0x00783E5C);  // 00783E56 call [0x0092216C]
    c.ecx = R32(0x922078u);  // 00783E5C mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x918u);  // 00783E62 mov esi, [ecx+0x918]
    Push(c, 0xCu);  // 00783E68 push 0x0C
    CallAt(c, R32(0x922928u), 0x00783E70);  // 00783E6A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00783E70 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    c.edi = 0x760820u;  // 00783E75 mov edi, 0x760820
    if (ua != ub) {  // 00783E7A jz 0x00783E8A
        W32(c.eax, 0x7F5BA0u);  // 00783E7C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00783E82 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00783E85 mov [eax+0x08], esi
        goto loc_00783E8C;  // 00783E88 jmp 0x00783E8C
    }
    c.eax = 0u;  // 00783E8A xor eax, eax
loc_00783E8C:
    Push(c, c.ebx);  // 00783E8C push ebx
    Push(c, c.eax);  // 00783E8D push eax
    Push(c, c.esi);  // 00783E8E push esi
    Push(c, c.ebx);  // 00783E8F push ebx
    Push(c, c.ebx);  // 00783E90 push ebx
    Push(c, c.ebx);  // 00783E91 push ebx
    CallAt(c, R32(0x92216Cu), 0x00783E98);  // 00783E92 call [0x0092216C]
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC808u)));  // 00783E98 cvtsi2ss xmm0, [0x008CC808]
    c.edx = R32(0x922078u);  // 00783EA0 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 00783EA6 mov eax, [edx+0x918]
    c.esp = c.esp + 0x10u;  // 00783EAC add esp, 0x10
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00783EAF movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC804u)));  // 00783EB5 cvtsi2ss xmm0, [0x008CC804]
    W32(c.esp, c.xmm[0].u[0]);  // 00783EBD movss [esp], xmm0
    Push(c, c.eax);  // 00783EC2 push eax
    CallAt(c, R32(0x922890u), 0x00783EC9);  // 00783EC3 call [0x00922890]
    c.ecx = R32(0x922078u);  // 00783EC9 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x878u);  // 00783ECF mov edx, [ecx+0x878]
    c.esp = c.esp + 0x8u;  // 00783ED5 add esp, 0x08
    c.eax = c.esp;  // 00783ED8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00783EDA mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00783EDE mov [eax], edx
    CallAt(c, 0x0012DA10, 0x00783EE5);  // 00783EE0 call 0x0012DA10
    W32(c.eax, c.ebx);  // 00783EE5 mov [eax], ebx
    c.eax = R32(0x922078u);  // 00783EE7 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x878u);  // 00783EEC mov ecx, [eax+0x878]
    Push(c, c.ecx);  // 00783EF2 push ecx
    CallAt(c, R32(0x922880u), 0x00783EF9);  // 00783EF3 call [0x00922880]
    c.edx = R32(0x922078u);  // 00783EF9 mov edx, [0x00922078]
    c.esi = R32(c.edx + 0x878u);  // 00783EFF mov esi, [edx+0x878]
    Push(c, 0x10u);  // 00783F05 push 0x10
    CallAt(c, R32(0x922928u), 0x00783F0D);  // 00783F07 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00783F0D add esp, 0x0C
    if (c.eax != c.ebx) {  // 00783F12 jz 0x00783F2D
        W32(c.eax, 0x7F4B00u);  // 00783F14 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x77CD50u);  // 00783F1A mov dword ptr [eax+0x04], 0x77CD50
        W32(c.eax + 0x8u, c.esi);  // 00783F21 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 00783F24 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_00783F2F;  // 00783F2B jmp 0x00783F2F
    }
    c.eax = 0u;  // 00783F2D xor eax, eax
loc_00783F2F:
    Push(c, c.ebx);  // 00783F2F push ebx
    Push(c, c.eax);  // 00783F30 push eax
    Push(c, c.esi);  // 00783F31 push esi
    Push(c, c.ebx);  // 00783F32 push ebx
    Push(c, c.ebx);  // 00783F33 push ebx
    Push(c, c.ebx);  // 00783F34 push ebx
    CallAt(c, R32(0x92216Cu), 0x00783F3B);  // 00783F35 call [0x0092216C]
    c.eax = R32(0x922078u);  // 00783F3B mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 00783F40 mov esi, [eax+0x878]
    Push(c, 0xCu);  // 00783F46 push 0x0C
    CallAt(c, R32(0x922928u), 0x00783F4E);  // 00783F48 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00783F4E add esp, 0x1C
    if (c.eax != c.ebx) {  // 00783F53 jz 0x00783F63
        W32(c.eax, 0x7F5BA0u);  // 00783F55 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00783F5B mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00783F5E mov [eax+0x08], esi
        goto loc_00783F65;  // 00783F61 jmp 0x00783F65
    }
    c.eax = 0u;  // 00783F63 xor eax, eax
loc_00783F65:
    Push(c, c.ebx);  // 00783F65 push ebx
    Push(c, c.eax);  // 00783F66 push eax
    Push(c, c.esi);  // 00783F67 push esi
    Push(c, c.ebx);  // 00783F68 push ebx
    Push(c, c.ebx);  // 00783F69 push ebx
    Push(c, c.ebx);  // 00783F6A push ebx
    CallAt(c, R32(0x92216Cu), 0x00783F71);  // 00783F6B call [0x0092216C]
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC808u)));  // 00783F71 cvtsi2ss xmm0, [0x008CC808]
    c.ecx = R32(0x922078u);  // 00783F79 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x878u);  // 00783F7F mov edx, [ecx+0x878]
    c.esp = c.esp + 0x10u;  // 00783F85 add esp, 0x10
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00783F88 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC804u)));  // 00783F8E cvtsi2ss xmm0, [0x008CC804]
    W32(c.esp, c.xmm[0].u[0]);  // 00783F96 movss [esp], xmm0
    Push(c, c.edx);  // 00783F9B push edx
    CallAt(c, R32(0x922890u), 0x00783FA2);  // 00783F9C call [0x00922890]
    c.eax = R32(0x922078u);  // 00783FA2 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 00783FA7 mov esi, [eax+0x878]
    Push(c, 0x14u);  // 00783FAD push 0x14
    c.edi = c.eax + 0x918u;  // 00783FAF lea edi, [eax+0x918]
    CallAt(c, R32(0x922928u), 0x00783FBB);  // 00783FB5 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00783FBB add esp, 0x10
    if (c.eax != c.ebx) {  // 00783FC0 jz 0x00783FDC
        W32(c.eax, 0x802434u);  // 00783FC2 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x7683E0u);  // 00783FC8 mov dword ptr [eax+0x04], 0x7683E0
        W32(c.eax + 0x8u, c.esi);  // 00783FCF mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00783FD2 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00783FD4 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00783FD7 mov byte ptr [eax+0x10], bl
        goto loc_00783FDE;  // 00783FDA jmp 0x00783FDE
    }
    c.eax = 0u;  // 00783FDC xor eax, eax
loc_00783FDE:
    Push(c, c.ebx);  // 00783FDE push ebx
    Push(c, c.eax);  // 00783FDF push eax
    Push(c, c.esi);  // 00783FE0 push esi
    Push(c, c.ebx);  // 00783FE1 push ebx
    Push(c, c.ebx);  // 00783FE2 push ebx
    Push(c, c.ebx);  // 00783FE3 push ebx
    CallAt(c, R32(0x92216Cu), 0x00783FEA);  // 00783FE4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00783FEA add esp, 0x18
    c.edi = Pop(c);  // 00783FED pop edi
    c.esi = Pop(c);  // 00783FEE pop esi
    c.ebx = Pop(c);  // 00783FEF pop ebx
    c.esp = c.esp + 0x14u;  // 00783FF0 add esp, 0x14
    return Ret(c);  // 00783FF3 ret
}

// BroLvl_buchholz_NotifyD413D3FE (00784200): calls the script interface's Scr_QueueNotify, Scr_StartThreadFunctor1 (notify hash 0xD413D3FE)
void BroLvl_buchholz_NotifyD413D3FE(X86Context& c) {
    c.eax = R32(0x922078u);  // 00784200 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00784207 jz 0x0078420E
        c.eax = c.eax + 0x4u;  // 00784209 add eax, 0x04
        goto loc_00784210;  // 0078420C jmp 0x00784210
    }
    c.eax = 0u;  // 0078420E xor eax, eax
loc_00784210:
    c.eax = R32(c.eax);  // 00784210 mov eax, [eax]
    Push(c, 0xD413D3FEu);  // 00784212 push 0xD413D3FE
    Push(c, c.eax);  // 00784217 push eax
    CallAt(c, R32(0x9221A4u), 0x0078421E);  // 00784218 call [0x009221A4]
    c.eax = R32(0x922078u);  // 0078421E mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00784223 add esp, 0x08
    if (c.eax != 0) {  // 00784228 jz 0x0078422F
        c.ecx = c.eax + 0x4u;  // 0078422A lea ecx, [eax+0x04]
        goto loc_00784231;  // 0078422D jmp 0x00784231
    }
    c.ecx = 0u;  // 0078422F xor ecx, ecx
loc_00784231:
    Push(c, c.ecx);  // 00784231 push ecx
    c.ecx = R32(c.ecx);  // 00784232 mov ecx, [ecx]
    c.eax = c.esp;  // 00784234 mov eax, esp
    Push(c, 0x783690u);  // 00784236 push 0x783690
    Push(c, 0x0u);  // 0078423B push 0x00
    Push(c, 0x0u);  // 0078423D push 0x00
    Push(c, 0x0u);  // 0078423F push 0x00
    Push(c, 0x0u);  // 00784241 push 0x00
    W32(c.eax, c.ecx);  // 00784243 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0078424A);  // 00784245 call 0x0011A910
    c.eax = R32(c.esp + 0x1Cu);  // 0078424A mov eax, [esp+0x1C]
    c.esp = c.esp + 0x18u;  // 0078424E add esp, 0x18
    W32(c.eax, 0x0u);  // 00784251 mov dword ptr [eax], 0x00
    return Ret(c);  // 00784257 ret
}

// BroLvl_buchholz_Ev6IgcPlayerPosition (007844E0): calls BroLvl_buchholz_OpenBarnDoorsForTank, the script interface's Ent_SetSightFlags (4 times), BroLvl_buchholz_GetEntArrayCall_1 ("ev6_igc_player_position"), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_AddObjective, the script interface's ScrEnt_SetGroupname ("ev6_igc_group") (4 times), the script interface's ScrSentient_SetFloat_18 (4 times), the script interface's ScrActor_SetFloat_130c (4 times), 0x77ADA0, 0x77AD20, 0x77D640 ("ev6_igc_group"), the script interface's ScrEnt_SetAnimname ("tanker"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_buchholz_Ev6IgcPlayerPosition(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 007844E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007844E6 push 0xFFFFFFFF
    Push(c, 0x369295u);  // 007844E8 push 0x369295
    Push(c, c.eax);  // 007844ED push eax
    c.eax = R32(0x922078u);  // 007844EE mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 007844F3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x960u);  // 007844FA mov ecx, [eax+0x960]
    c.esp = c.esp - 0x14u;  // 00784500 sub esp, 0x14
    ua = c.ecx; ub = 0x6u;
    Push(c, c.esi);  // 00784506 push esi
    Push(c, c.edi);  // 00784507 push edi
    if (ua == ub) {  // 00784508 jnz 0x00784518
        Push(c, c.ecx);  // 0078450A push ecx
        c.eax = c.esp;  // 0078450B mov eax, esp
        W8(c.eax, uint8_t(0x1u));  // 0078450D mov byte ptr [eax], 0x01
        CallAt(c, 0x00769390, 0x00784515);  // 00784510 call 0x00769390
        c.esp = c.esp + 0x4u;  // 00784515 add esp, 0x04
    }
    c.ecx = R32(0x922078u);  // 00784518 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x870u);  // 0078451E mov eax, [ecx+0x870]
    Push(c, 0x0u);  // 00784524 push 0x00
    Push(c, 0x1u);  // 00784526 push 0x01
    Push(c, 0x1u);  // 00784528 push 0x01
    Push(c, c.eax);  // 0078452A push eax
    CallAt(c, R32(0x9223A0u), 0x00784531);  // 0078452B call [0x009223A0]
    c.edx = R32(0x922078u);  // 00784531 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x874u);  // 00784537 mov eax, [edx+0x874]
    Push(c, 0x0u);  // 0078453D push 0x00
    Push(c, 0x1u);  // 0078453F push 0x01
    Push(c, 0x1u);  // 00784541 push 0x01
    Push(c, c.eax);  // 00784543 push eax
    CallAt(c, R32(0x9223A0u), 0x0078454A);  // 00784544 call [0x009223A0]
    c.eax = R32(0x922078u);  // 0078454A mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x868u);  // 0078454F mov eax, [eax+0x868]
    Push(c, 0x0u);  // 00784555 push 0x00
    Push(c, 0x1u);  // 00784557 push 0x01
    Push(c, 0x1u);  // 00784559 push 0x01
    Push(c, c.eax);  // 0078455B push eax
    CallAt(c, R32(0x9223A0u), 0x00784562);  // 0078455C call [0x009223A0]
    c.ecx = R32(0x922078u);  // 00784562 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x8D0u);  // 00784568 mov eax, [ecx+0x8D0]
    Push(c, 0x0u);  // 0078456E push 0x00
    Push(c, 0x1u);  // 00784570 push 0x01
    Push(c, 0x1u);  // 00784572 push 0x01
    Push(c, c.eax);  // 00784574 push eax
    CallAt(c, R32(0x9223A0u), 0x0078457B);  // 00784575 call [0x009223A0]
    c.esp = c.esp + 0x3Cu;  // 0078457B add esp, 0x3C
    c.ecx = c.esp;  // 0078457E mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00784580 mov [esp+0x0C], esp
    Push(c, 0x821DDCu);  // 00784584 push 0x821DDC
    CallAt(c, 0x0011EB50, 0x0078458E);  // 00784589 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0078458E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00784592 push edx
    CallAt(c, 0x00764E40, 0x00784598);  // 00784593 call 0x00764E40
    c.eax = R32(c.esp + 0x10u);  // 00784598 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0078459C push eax
    c.ecx = c.esp + 0x1Cu;  // 0078459D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007845A1 push ecx
    CallAt(c, R32(0x922B20u), 0x007845A8);  // 007845A2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007845A8 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007845AA add esp, 0x04
    c.edx = c.esp;  // 007845AD mov edx, esp
    W32(c.edx, c.ecx);  // 007845AF mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 007845B1 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007845B4 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 007845B7 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 007845BA push ecx
    W32(c.edx + 0x8u, c.eax);  // 007845BB mov [edx+0x08], eax
    c.eax = c.esp;  // 007845BE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007845C0 mov [esp+0x18], esp
    W32(c.eax, 0x7u);  // 007845C4 mov dword ptr [eax], 0x07
    CallAt(c, 0x007748B0, 0x007845CF);  // 007845CA call 0x007748B0
    c.esp = c.esp + 0x10u;  // 007845CF add esp, 0x10
    Push(c, 0x821DCCu);  // 007845D2 push 0x821DCC
    c.ecx = c.esp + 0xCu;  // 007845D7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007845E0);  // 007845DB call 0x0011EB50
    c.esi = R32(0x922078u);  // 007845E0 mov esi, [0x00922078]
    Push(c, c.ecx);  // 007845E6 push ecx
    c.edx = c.esp + 0xCu;  // 007845E7 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 007845EB mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007845ED mov [esp+0x10], esp
    Push(c, c.edx);  // 007845F1 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 007845F2 mov dword ptr [esp+0x2C], 0x00
    c.esi = c.esi + 0x870u;  // 007845FA add esi, 0x870
    CallAt(c, 0x0011D5E0, 0x00784605);  // 00784600 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00784605 mov eax, [esi]
    Push(c, c.eax);  // 00784607 push eax
    CallAt(c, R32(0x922C1Cu), 0x0078460E);  // 00784608 call [0x00922C1C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0078460E or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00784611 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00784614 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00784618 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00784621);  // 0078461C call 0x0011D640
    Push(c, 0x821DCCu);  // 00784621 push 0x821DCC
    c.ecx = c.esp + 0xCu;  // 00784626 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0078462F);  // 0078462A call 0x0011EB50
    W32(c.esp + 0x24u, 0x1u);  // 0078462F mov dword ptr [esp+0x24], 0x01
    c.edi = R32(0x922078u);  // 00784637 mov edi, [0x00922078]
    Push(c, c.ecx);  // 0078463D push ecx
    c.edx = c.esp + 0xCu;  // 0078463E lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00784642 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00784644 mov [esp+0x10], esp
    Push(c, c.edx);  // 00784648 push edx
    c.edi = c.edi + 0x874u;  // 00784649 add edi, 0x874
    CallAt(c, 0x0011D5E0, 0x00784654);  // 0078464F call 0x0011D5E0
    c.eax = R32(c.edi);  // 00784654 mov eax, [edi]
    Push(c, c.eax);  // 00784656 push eax
    CallAt(c, R32(0x922C1Cu), 0x0078465D);  // 00784657 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0078465D add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00784660 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00784664 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0078466D);  // 00784668 call 0x0011D640
    Push(c, 0x821DCCu);  // 0078466D push 0x821DCC
    c.ecx = c.esp + 0xCu;  // 00784672 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0078467B);  // 00784676 call 0x0011EB50
    c.edi = R32(0x922078u);  // 0078467B mov edi, [0x00922078]
    Push(c, c.ecx);  // 00784681 push ecx
    c.edx = c.esp + 0xCu;  // 00784682 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00784686 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00784688 mov [esp+0x10], esp
    Push(c, c.edx);  // 0078468C push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 0078468D mov dword ptr [esp+0x2C], 0x02
    c.edi = c.edi + 0x868u;  // 00784695 add edi, 0x868
    CallAt(c, 0x0011D5E0, 0x007846A0);  // 0078469B call 0x0011D5E0
    c.eax = R32(c.edi);  // 007846A0 mov eax, [edi]
    Push(c, c.eax);  // 007846A2 push eax
    CallAt(c, R32(0x922C1Cu), 0x007846A9);  // 007846A3 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 007846A9 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007846AC lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 007846B0 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x007846B9);  // 007846B4 call 0x0011D640
    Push(c, 0x821DCCu);  // 007846B9 push 0x821DCC
    c.ecx = c.esp + 0xCu;  // 007846BE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007846C7);  // 007846C2 call 0x0011EB50
    c.edi = R32(0x922078u);  // 007846C7 mov edi, [0x00922078]
    Push(c, c.ecx);  // 007846CD push ecx
    c.edx = c.esp + 0xCu;  // 007846CE lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 007846D2 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007846D4 mov [esp+0x10], esp
    Push(c, c.edx);  // 007846D8 push edx
    W32(c.esp + 0x2Cu, 0x3u);  // 007846D9 mov dword ptr [esp+0x2C], 0x03
    c.edi = c.edi + 0x8D0u;  // 007846E1 add edi, 0x8D0
    CallAt(c, 0x0011D5E0, 0x007846EC);  // 007846E7 call 0x0011D5E0
    c.eax = R32(c.edi);  // 007846EC mov eax, [edi]
    Push(c, c.eax);  // 007846EE push eax
    CallAt(c, R32(0x922C1Cu), 0x007846F5);  // 007846EF call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 007846F5 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007846F8 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 007846FC mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00784705);  // 00784700 call 0x0011D640
    c.ecx = R32(0x922078u);  // 00784705 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x868u);  // 0078470B mov edx, [ecx+0x868]
    Push(c, 0x3F800000u);  // 00784711 push 0x3F800000
    Push(c, c.edx);  // 00784716 push edx
    CallAt(c, R32(0x922DF4u), 0x0078471D);  // 00784717 call [0x00922DF4]
    c.eax = R32(0x922078u);  // 0078471D mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x874u);  // 00784722 mov ecx, [eax+0x874]
    Push(c, 0x3F800000u);  // 00784728 push 0x3F800000
    Push(c, c.ecx);  // 0078472D push ecx
    CallAt(c, R32(0x922DF4u), 0x00784734);  // 0078472E call [0x00922DF4]
    c.edx = R32(0x922078u);  // 00784734 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x870u);  // 0078473A mov eax, [edx+0x870]
    Push(c, 0x3F800000u);  // 00784740 push 0x3F800000
    Push(c, c.eax);  // 00784745 push eax
    CallAt(c, R32(0x922DF4u), 0x0078474C);  // 00784746 call [0x00922DF4]
    c.ecx = R32(0x922078u);  // 0078474C mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x8D0u);  // 00784752 mov edx, [ecx+0x8D0]
    Push(c, 0x3F800000u);  // 00784758 push 0x3F800000
    Push(c, c.edx);  // 0078475D push edx
    CallAt(c, R32(0x922DF4u), 0x00784764);  // 0078475E call [0x00922DF4]
    c.eax = R32(0x922078u);  // 00784764 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x868u);  // 00784769 mov ecx, [eax+0x868]
    Push(c, 0x0u);  // 0078476F push 0x00
    Push(c, c.ecx);  // 00784771 push ecx
    CallAt(c, R32(0x922D54u), 0x00784778);  // 00784772 call [0x00922D54]
    Push(c, 0x0u);  // 00784778 push 0x00
    c.edx = R32(0x922078u);  // 0078477A mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x874u);  // 00784780 mov eax, [edx+0x874]
    Push(c, c.eax);  // 00784786 push eax
    CallAt(c, R32(0x922D54u), 0x0078478D);  // 00784787 call [0x00922D54]
    c.ecx = R32(0x922078u);  // 0078478D mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 00784793 mov edx, [ecx+0x870]
    Push(c, 0x0u);  // 00784799 push 0x00
    Push(c, c.edx);  // 0078479B push edx
    CallAt(c, R32(0x922D54u), 0x007847A2);  // 0078479C call [0x00922D54]
    c.eax = R32(0x922078u);  // 007847A2 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x8D0u);  // 007847A7 mov ecx, [eax+0x8D0]
    Push(c, 0x0u);  // 007847AD push 0x00
    Push(c, c.ecx);  // 007847AF push ecx
    CallAt(c, R32(0x922D54u), 0x007847B6);  // 007847B0 call [0x00922D54]
    c.esp = c.esp + 0x40u;  // 007847B6 add esp, 0x40
    c.eax = 0xA5CEA129u;  // 007847B9 mov eax, 0xA5CEA129
    Push(c, 0x784200u);  // 007847BE push 0x784200
    c.ecx = 0x139B38F6u;  // 007847C3 mov ecx, 0x139B38F6
    Push(c, c.eax);  // 007847C8 push eax
    Push(c, c.ecx);  // 007847C9 push ecx
    CallAt(c, 0x0077ADA0, 0x007847CF);  // 007847CA call 0x0077ADA0
    c.eax = 0x4FC2332Fu;  // 007847CF mov eax, 0x4FC2332F
    Push(c, 0x761340u);  // 007847D4 push 0x761340
    c.ecx = 0x139B38F6u;  // 007847D9 mov ecx, 0x139B38F6
    Push(c, c.eax);  // 007847DE push eax
    Push(c, c.ecx);  // 007847DF push ecx
    CallAt(c, 0x0077AD20, 0x007847E5);  // 007847E0 call 0x0077AD20
    c.esp = c.esp + 0x14u;  // 007847E5 add esp, 0x14
    c.ecx = c.esp;  // 007847E8 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007847EA mov [esp+0x10], esp
    Push(c, 0x821DCCu);  // 007847EE push 0x821DCC
    CallAt(c, 0x0011EB50, 0x007847F8);  // 007847F3 call 0x0011EB50
    CallAt(c, 0x0077D640, 0x007847FD);  // 007847F8 call 0x0077D640
    c.esp = c.esp + 0x4u;  // 007847FD add esp, 0x04
    Push(c, 0x82D97Cu);  // 00784800 push 0x82D97C
    c.ecx = c.esp + 0xCu;  // 00784805 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0078480E);  // 00784809 call 0x0011EB50
    c.edi = R32(0x922078u);  // 0078480E mov edi, [0x00922078]
    Push(c, c.ecx);  // 00784814 push ecx
    c.edx = c.esp + 0xCu;  // 00784815 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00784819 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0078481B mov [esp+0x10], esp
    Push(c, c.edx);  // 0078481F push edx
    W32(c.esp + 0x2Cu, 0x4u);  // 00784820 mov dword ptr [esp+0x2C], 0x04
    c.edi = c.edi + 0x868u;  // 00784828 add edi, 0x868
    CallAt(c, 0x0011D5E0, 0x00784833);  // 0078482E call 0x0011D5E0
    c.eax = R32(c.edi);  // 00784833 mov eax, [edi]
    Push(c, c.eax);  // 00784835 push eax
    CallAt(c, R32(0x922C44u), 0x0078483C);  // 00784836 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0078483C add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0078483F lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00784843 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0078484C);  // 00784847 call 0x0011D640
    c.eax = R32(0x922078u);  // 0078484C mov eax, [0x00922078]
    if (c.eax != 0) {  // 00784853 jz 0x0078485A
        c.eax = c.eax + 0x4u;  // 00784855 add eax, 0x04
        goto loc_0078485C;  // 00784858 jmp 0x0078485C
    }
    c.eax = 0u;  // 0078485A xor eax, eax
loc_0078485C:
    c.esi = R32(c.eax);  // 0078485C mov esi, [eax]
    Push(c, 0xCu);  // 0078485E push 0x0C
    CallAt(c, R32(0x922928u), 0x00784866);  // 00784860 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00784866 add esp, 0x04
    if (c.eax != 0) {  // 0078486B jz 0x0078487F
        W32(c.eax, 0x7F5BA0u);  // 0078486D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x784080u);  // 00784873 mov dword ptr [eax+0x04], 0x784080
        W32(c.eax + 0x8u, c.esi);  // 0078487A mov [eax+0x08], esi
        goto loc_00784881;  // 0078487D jmp 0x00784881
    }
    c.eax = 0u;  // 0078487F xor eax, eax
loc_00784881:
    Push(c, 0x0u);  // 00784881 push 0x00
    Push(c, c.eax);  // 00784883 push eax
    Push(c, c.esi);  // 00784884 push esi
    Push(c, 0x0u);  // 00784885 push 0x00
    Push(c, 0x0u);  // 00784887 push 0x00
    Push(c, 0x0u);  // 00784889 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00784891);  // 0078488B call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00784891 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00784895 add esp, 0x18
    c.edi = Pop(c);  // 00784898 pop edi
    W32(c.fs_base, c.ecx);  // 00784899 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007848A0 pop esi
    c.esp = c.esp + 0x20u;  // 007848A1 add esp, 0x20
    return Ret(c);  // 007848A4 ret
}

// BroLvl_buchholz_StartLevelThreads (00784A20): calls Scr_StartThreadFunctor1
void BroLvl_buchholz_StartLevelThreads(X86Context& c) {
    c.eax = R32(0x922078u);  // 00784A20 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00784A27 jz 0x00784A2E
        c.ecx = c.eax + 0x4u;  // 00784A29 lea ecx, [eax+0x04]
        goto loc_00784A30;  // 00784A2C jmp 0x00784A30
    }
    c.ecx = 0u;  // 00784A2E xor ecx, ecx
loc_00784A30:
    Push(c, c.ecx);  // 00784A30 push ecx
    c.ecx = R32(c.ecx);  // 00784A31 mov ecx, [ecx]
    c.eax = c.esp;  // 00784A33 mov eax, esp
    Push(c, 0x7844E0u);  // 00784A35 push 0x7844E0
    Push(c, 0x0u);  // 00784A3A push 0x00
    Push(c, 0x0u);  // 00784A3C push 0x00
    Push(c, 0x0u);  // 00784A3E push 0x00
    Push(c, 0x0u);  // 00784A40 push 0x00
    W32(c.eax, c.ecx);  // 00784A42 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00784A49);  // 00784A44 call 0x0011A910
    c.eax = R32(c.esp + 0x1Cu);  // 00784A49 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x18u;  // 00784A4D add esp, 0x18
    W32(c.eax, 0x0u);  // 00784A50 mov dword ptr [eax], 0x00
    return Ret(c);  // 00784A56 ret
}

// Bro_buchholz_event2__PlayerTriggerBarn3 (00785150): calls Scr_HashName ("buchholz_event2::PlayerTriggerBarn3"), the script interface's GScr_GetEntVar, Scr_StartThreadFunctor1, the script interface's GScr_Delete; threads of BroLvl_buchholz_Ev2Barn3
void Bro_buchholz_event2__PlayerTriggerBarn3(X86Context& c) {
    Push(c, c.ecx);  // 00785150 push ecx
    c.eax = R32(0x922078u);  // 00785151 mov eax, [0x00922078]
    if (int32_t(R32(c.eax + 0x960u)) >= int32_t(0x3u)) goto loc_007851BB;  // 0078515D jnl 0x007851BB
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x912u)));  // 0078515F mov cl, byte ptr [eax+0x912]
    if ((c.ecx & 0xFF) == 0) goto loc_007851C9;  // 00785167 jz 0x007851C9
    c.eax = c.esp;  // 00785169 lea eax, [esp]
    Push(c, 0x821D1Cu);  // 0078516C push 0x821D1C
    Push(c, c.eax);  // 00785171 push eax
    CallAt(c, 0x0011D890, 0x00785177);  // 00785172 call 0x0011D890
    c.eax = R32(c.eax);  // 00785177 mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 00785179 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0078517D push eax
    Push(c, 0xE2A210CFu);  // 0078517E push 0xE2A210CF
    Push(c, c.ecx);  // 00785183 push ecx
    CallAt(c, R32(0x9221C0u), 0x0078518A);  // 00785184 call [0x009221C0]
    c.eax = R32(0x922078u);  // 0078518A mov eax, [0x00922078]
    c.esp = c.esp + 0x14u;  // 0078518F add esp, 0x14
    if (c.eax != 0) {  // 00785194 jz 0x0078519B
        c.eax = c.eax + 0x4u;  // 00785196 add eax, 0x04
        goto loc_0078519D;  // 00785199 jmp 0x0078519D
    }
    c.eax = 0u;  // 0078519B xor eax, eax
loc_0078519D:
    c.edx = R32(c.eax);  // 0078519D mov edx, [eax]
    Push(c, c.ecx);  // 0078519F push ecx
    c.ecx = c.esp;  // 007851A0 mov ecx, esp
    Push(c, 0x784F10u);  // 007851A2 push 0x784F10
    Push(c, 0x0u);  // 007851A7 push 0x00
    Push(c, 0x0u);  // 007851A9 push 0x00
    Push(c, 0x0u);  // 007851AB push 0x00
    Push(c, 0x0u);  // 007851AD push 0x00
    W32(c.ecx, c.edx);  // 007851AF mov [ecx], edx
    CallAt(c, 0x0011A910, 0x007851B6);  // 007851B1 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007851B6 add esp, 0x18
    c.ecx = Pop(c);  // 007851B9 pop ecx
    return Ret(c);  // 007851BA ret
loc_007851BB:
    c.eax = R32(c.esp + 0x8u);  // 007851BB mov eax, [esp+0x08]
    Push(c, c.eax);  // 007851BF push eax
    CallAt(c, R32(0x922540u), 0x007851C6);  // 007851C0 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 007851C6 add esp, 0x04
loc_007851C9:
    c.ecx = Pop(c);  // 007851C9 pop ecx
    return Ret(c);  // 007851CA ret
}

// BroLvl_buchholz_Ev5FinalWave (00785970): calls BroLvl_buchholz_GetEntArrayCall_1 ("ev4_trigger_player_ahead"), the script interface's GScr_Delete, Scr_StartThread_ent_str_f_KASSPASS ("ev5_node_path_1a"), Scr_StartThread_ent_str_f_KASSPASS ("ev5_node_path_1b"), Scr_StartThread_ent_str_f_KASSPASS ("ev5_node_path_1c"), Scr_StartThread_ent_str_f_KASSPASS ("ev5_node_path_1d"), Scr_StartThread_ent_str_f_KASSPASS ("ev5_node_path_1e"), ScrField_Default_2F68C7A5, 0x771F50, BroLvl_buchholz_GetEntArrayCall_1 ("ev4_spawn_final_wave"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait; in an SEH frame, its script strings released
void BroLvl_buchholz_Ev5FinalWave(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00785970 push 0xFFFFFFFF
    Push(c, 0x369347u);  // 00785972 push 0x369347
    c.eax = R32(c.fs_base);  // 00785977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078597D push eax
    W32(c.fs_base, c.esp);  // 0078597E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00785985 sub esp, 0x0C
    Push(c, c.ebx);  // 00785988 push ebx
    Push(c, c.esi);  // 00785989 push esi
    Push(c, c.ecx);  // 0078598A push ecx
    c.ecx = c.esp;  // 0078598B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0078598D mov [esp+0x10], esp
    Push(c, 0x821F14u);  // 00785991 push 0x821F14
    CallAt(c, 0x0011EB50, 0x0078599B);  // 00785996 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0078599B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0078599F push eax
    CallAt(c, 0x00764E40, 0x007859A5);  // 007859A0 call 0x00764E40
    c.eax = R32(c.eax);  // 007859A5 mov eax, [eax]
    Push(c, c.eax);  // 007859A7 push eax
    CallAt(c, R32(0x922540u), 0x007859AE);  // 007859A8 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 007859AE add esp, 0x0C
    Push(c, 0x821F00u);  // 007859B1 push 0x821F00
    c.ecx = c.esp + 0x10u;  // 007859B6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007859BF);  // 007859BA call 0x0011EB50
    c.edx = R32(0x922078u);  // 007859BF mov edx, [0x00922078]
    c.ecx = c.esp + 0xBu;  // 007859C5 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 007859C9 push ecx
    Push(c, c.eax);  // 007859CA push eax
    Push(c, c.ecx);  // 007859CB push ecx
    c.ecx = R32(c.edx + 0x868u);  // 007859CC mov ecx, [edx+0x868]
    c.eax = c.esp;  // 007859D2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007859D4 mov [esp+0x1C], esp
    Push(c, 0x76AF00u);  // 007859D8 push 0x76AF00
    Push(c, 0x0u);  // 007859DD push 0x00
    Push(c, 0x0u);  // 007859DF push 0x00
    Push(c, 0x0u);  // 007859E1 push 0x00
    c.ebx = 0x1u;  // 007859E3 mov ebx, 0x01
    Push(c, 0x0u);  // 007859E8 push 0x00
    W32(c.esp + 0x3Cu, 0x0u);  // 007859EA mov dword ptr [esp+0x3C], 0x00
    W8(c.esp + 0x2Bu, uint8_t((c.ebx & 0xFF)));  // 007859F2 mov byte ptr [esp+0x2B], bl
    W32(c.eax, c.ecx);  // 007859F6 mov [eax], ecx
    CallAt(c, 0x0052CDC0, 0x007859FD);  // 007859F8 call 0x0052CDC0
    c.esi = c.esi | 0xFFFFFFFFu;  // 007859FD or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x20u;  // 00785A00 add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 00785A03 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 00785A07 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00785A10);  // 00785A0B call 0x0011D640
    Push(c, 0x821EECu);  // 00785A10 push 0x821EEC
    c.ecx = c.esp + 0x10u;  // 00785A15 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00785A1E);  // 00785A19 call 0x0011EB50
    c.edx = c.esp + 0xBu;  // 00785A1E lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00785A22 push edx
    Push(c, c.eax);  // 00785A23 push eax
    Push(c, c.ecx);  // 00785A24 push ecx
    c.ecx = R32(0x922078u);  // 00785A25 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 00785A2B mov edx, [ecx+0x870]
    c.eax = c.esp;  // 00785A31 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00785A33 mov [esp+0x1C], esp
    Push(c, 0x76AF00u);  // 00785A37 push 0x76AF00
    Push(c, 0x0u);  // 00785A3C push 0x00
    Push(c, 0x0u);  // 00785A3E push 0x00
    Push(c, 0x0u);  // 00785A40 push 0x00
    Push(c, 0x0u);  // 00785A42 push 0x00
    W32(c.esp + 0x3Cu, c.ebx);  // 00785A44 mov [esp+0x3C], ebx
    W8(c.esp + 0x2Bu, uint8_t((c.ebx & 0xFF)));  // 00785A48 mov byte ptr [esp+0x2B], bl
    W32(c.eax, c.edx);  // 00785A4C mov [eax], edx
    CallAt(c, 0x0052CDC0, 0x00785A53);  // 00785A4E call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 00785A53 add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 00785A56 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 00785A5A mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00785A63);  // 00785A5E call 0x0011D640
    Push(c, 0x821ED8u);  // 00785A63 push 0x821ED8
    c.ecx = c.esp + 0x10u;  // 00785A68 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00785A71);  // 00785A6C call 0x0011EB50
    c.edx = R32(0x922078u);  // 00785A71 mov edx, [0x00922078]
    c.ecx = c.esp + 0xBu;  // 00785A77 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 00785A7B push ecx
    Push(c, c.eax);  // 00785A7C push eax
    Push(c, c.ecx);  // 00785A7D push ecx
    c.ecx = R32(c.edx + 0x8D0u);  // 00785A7E mov ecx, [edx+0x8D0]
    c.eax = c.esp;  // 00785A84 mov eax, esp
    W32(c.esp + 0x28u, 0x2u);  // 00785A86 mov dword ptr [esp+0x28], 0x02
    W8(c.esp + 0x17u, uint8_t((c.ebx & 0xFF)));  // 00785A8E mov byte ptr [esp+0x17], bl
    W32(c.esp + 0x1Cu, c.esp);  // 00785A92 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00785A96 mov [eax], ecx
    Push(c, 0x76AF00u);  // 00785A98 push 0x76AF00
    Push(c, 0x0u);  // 00785A9D push 0x00
    Push(c, 0x0u);  // 00785A9F push 0x00
    Push(c, 0x0u);  // 00785AA1 push 0x00
    Push(c, 0x0u);  // 00785AA3 push 0x00
    CallAt(c, 0x0052CDC0, 0x00785AAA);  // 00785AA5 call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 00785AAA add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 00785AAD lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 00785AB1 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00785ABA);  // 00785AB5 call 0x0011D640
    Push(c, 0x821EC4u);  // 00785ABA push 0x821EC4
    c.ecx = c.esp + 0x10u;  // 00785ABF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00785AC8);  // 00785AC3 call 0x0011EB50
    c.edx = c.esp + 0xBu;  // 00785AC8 lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00785ACC push edx
    Push(c, c.eax);  // 00785ACD push eax
    Push(c, c.ecx);  // 00785ACE push ecx
    c.ecx = R32(0x922078u);  // 00785ACF mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x874u);  // 00785AD5 mov edx, [ecx+0x874]
    c.eax = c.esp;  // 00785ADB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00785ADD mov [esp+0x1C], esp
    Push(c, 0x76AF00u);  // 00785AE1 push 0x76AF00
    Push(c, 0x0u);  // 00785AE6 push 0x00
    Push(c, 0x0u);  // 00785AE8 push 0x00
    Push(c, 0x0u);  // 00785AEA push 0x00
    Push(c, 0x0u);  // 00785AEC push 0x00
    W32(c.esp + 0x3Cu, 0x3u);  // 00785AEE mov dword ptr [esp+0x3C], 0x03
    W8(c.esp + 0x2Bu, uint8_t((c.ebx & 0xFF)));  // 00785AF6 mov byte ptr [esp+0x2B], bl
    W32(c.eax, c.edx);  // 00785AFA mov [eax], edx
    CallAt(c, 0x0052CDC0, 0x00785B01);  // 00785AFC call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 00785B01 add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 00785B04 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 00785B08 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00785B11);  // 00785B0C call 0x0011D640
    Push(c, 0x821EB0u);  // 00785B11 push 0x821EB0
    c.ecx = c.esp + 0x10u;  // 00785B16 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00785B1F);  // 00785B1A call 0x0011EB50
    c.edx = R32(0x922078u);  // 00785B1F mov edx, [0x00922078]
    c.ecx = c.esp + 0xBu;  // 00785B25 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 00785B29 push ecx
    Push(c, c.eax);  // 00785B2A push eax
    Push(c, c.ecx);  // 00785B2B push ecx
    c.ecx = R32(c.edx + 0x930u);  // 00785B2C mov ecx, [edx+0x930]
    c.eax = c.esp;  // 00785B32 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00785B34 mov [esp+0x1C], esp
    Push(c, 0x76AF00u);  // 00785B38 push 0x76AF00
    Push(c, 0x0u);  // 00785B3D push 0x00
    Push(c, 0x0u);  // 00785B3F push 0x00
    Push(c, 0x0u);  // 00785B41 push 0x00
    Push(c, 0x0u);  // 00785B43 push 0x00
    W32(c.esp + 0x3Cu, 0x4u);  // 00785B45 mov dword ptr [esp+0x3C], 0x04
    W8(c.esp + 0x2Bu, uint8_t((c.ebx & 0xFF)));  // 00785B4D mov byte ptr [esp+0x2B], bl
    W32(c.eax, c.ecx);  // 00785B51 mov [eax], ecx
    CallAt(c, 0x0052CDC0, 0x00785B58);  // 00785B53 call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 00785B58 add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 00785B5B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 00785B5F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00785B68);  // 00785B63 call 0x0011D640
    c.edx = R32(0x922078u);  // 00785B68 mov edx, [0x00922078]
    Push(c, c.ecx);  // 00785B6E push ecx
    c.ecx = R32(c.edx + 0x878u);  // 00785B6F mov ecx, [edx+0x878]
    c.eax = c.esp;  // 00785B75 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00785B77 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00785B7B mov [eax], ecx
    CallAt(c, 0x00134E60, 0x00785B82);  // 00785B7D call 0x00134E60
    c.edx = R32(0x922078u);  // 00785B82 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x960u);  // 00785B88 mov eax, [edx+0x960]
    c.esp = c.esp + 0x4u;  // 00785B8E add esp, 0x04
    if (c.eax == 0x5u) goto loc_00785C0E;  // 00785B94 jz 0x00785C0E
    if (c.eax == 0x6u) goto loc_00785C0E;  // 00785B99 jz 0x00785C0E
    CallAt(c, 0x00771F50, 0x00785BA0);  // 00785B9B call 0x00771F50
    Push(c, c.ecx);  // 00785BA0 push ecx
    c.ecx = c.esp;  // 00785BA1 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00785BA3 mov [esp+0x14], esp
    Push(c, 0x820AF0u);  // 00785BA7 push 0x820AF0
    CallAt(c, 0x0011EB50, 0x00785BB1);  // 00785BAC call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00785BB1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00785BB5 push eax
    CallAt(c, 0x00764E40, 0x00785BBB);  // 00785BB6 call 0x00764E40
    c.eax = R32(0x922078u);  // 00785BBB mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00785BC0 add esp, 0x08
    if (c.eax != 0) {  // 00785BC5 jz 0x00785BCC
        c.eax = c.eax + 0x4u;  // 00785BC7 add eax, 0x04
        goto loc_00785BCE;  // 00785BCA jmp 0x00785BCE
    }
    c.eax = 0u;  // 00785BCC xor eax, eax
loc_00785BCE:
    c.esi = R32(c.eax);  // 00785BCE mov esi, [eax]
    Push(c, 0xCu);  // 00785BD0 push 0x0C
    CallAt(c, R32(0x922928u), 0x00785BD8);  // 00785BD2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00785BD8 add esp, 0x04
    if (c.eax != 0) {  // 00785BDD jz 0x00785BF1
        W32(c.eax, 0x7F5BA0u);  // 00785BDF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x785890u);  // 00785BE5 mov dword ptr [eax+0x04], 0x785890
        W32(c.eax + 0x8u, c.esi);  // 00785BEC mov [eax+0x08], esi
        goto loc_00785BF3;  // 00785BEF jmp 0x00785BF3
    }
    c.eax = 0u;  // 00785BF1 xor eax, eax
loc_00785BF3:
    c.ecx = R32(c.esp + 0xCu);  // 00785BF3 mov ecx, [esp+0x0C]
    Push(c, c.eax);  // 00785BF7 push eax
    Push(c, 0xE2A210CFu);  // 00785BF8 push 0xE2A210CF
    Push(c, c.ecx);  // 00785BFD push ecx
    Push(c, c.esi);  // 00785BFE push esi
    Push(c, 0x0u);  // 00785BFF push 0x00
    Push(c, 0x0u);  // 00785C01 push 0x00
    Push(c, 0x0u);  // 00785C03 push 0x00
    CallAt(c, R32(0x922170u), 0x00785C0B);  // 00785C05 call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 00785C0B add esp, 0x1C
loc_00785C0E:
    c.ecx = R32(c.esp + 0x14u);  // 00785C0E mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00785C12 pop esi
    W32(c.fs_base, c.ecx);  // 00785C13 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00785C1A pop ebx
    c.esp = c.esp + 0x18u;  // 00785C1B add esp, 0x18
    return Ret(c);  // 00785C1E ret
}

// BroLvl_buchholz_HandleSkipto (007893E0): calls ScrCall_GScr_GetCvar ("skipto"), the script interface's ScrIface_Alloc ("event2"), the script interface's Scr_CreateThread, ScrCall_GScr_GetCvar ("skipto"), the script interface's ScrIface_Alloc ("event3"), the script interface's Scr_CreateThread, ScrCall_GScr_GetCvar ("skipto"), Scr_StartThreadFunctor1 ("event4"), ScrCall_GScr_GetCvar ("skipto"), Scr_StartThreadFunctor1 ("event5"), ScrCall_GScr_GetCvar ("skipto"), Scr_StartThreadFunctor1 ("event6"), ScrCall_GScr_GetCvar ("skipto"), Scr_StartThreadFunctor1 ("event7"), ScrCall_GScr_GetCvar ("skipto"), Scr_StartThreadFunctor1 ("event11"); threads of BroLvl_buchholz_Ev2Chain0_2, BroLvl_buchholz_Barnes556, BroLvl_buchholz_CheckpointEvent4, BroLvl_buchholz_Barnes359To400, BroLvl_buchholz_Barnes359PlayerAhead, BroLvl_buchholz_Barnes359Zone6, BroLvl_buchholz_PlayerPanzerIV; in an SEH frame, its script strings released
void BroLvl_buchholz_HandleSkipto(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007893E0 push 0xFFFFFFFF
    Push(c, 0x3695BBu);  // 007893E2 push 0x3695BB
    c.eax = R32(c.fs_base);  // 007893E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007893ED push eax
    W32(c.fs_base, c.esp);  // 007893EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007893F5 sub esp, 0x08
    c.eax = R32(0x922078u);  // 007893F8 mov eax, [0x00922078]
    Push(c, c.ebx);  // 007893FD push ebx
    Push(c, c.esi);  // 007893FE push esi
    c.ecx = c.esp + 0x8u;  // 007893FF lea ecx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 00789403 push 0x7F4CCC
    Push(c, c.ecx);  // 00789408 push ecx
    W32(c.eax + 0x960u, 0x0u);  // 00789409 mov dword ptr [eax+0x960], 0x00
    CallAt(c, 0x0011A6B0, 0x00789418);  // 00789413 call 0x0011A6B0
    Push(c, 0x7F8A20u);  // 00789418 push 0x7F8A20
    Push(c, c.eax);  // 0078941D push eax
    W32(c.esp + 0x28u, 0x0u);  // 0078941E mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D7C0, 0x0078942B);  // 00789426 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0078942B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0078942E add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00789431 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00789435 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00789437 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00789440);  // 0078943B call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0078949E;  // 00789442 jz 0x0078949E
    c.eax = R32(0x922078u);  // 00789444 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0078944B jz 0x00789452
        c.eax = c.eax + 0x4u;  // 0078944D add eax, 0x04
        goto loc_00789454;  // 00789450 jmp 0x00789454
    }
    c.eax = 0u;  // 00789452 xor eax, eax
loc_00789454:
    c.esi = R32(c.eax);  // 00789454 mov esi, [eax]
    Push(c, 0xCu);  // 00789456 push 0x0C
    CallAt(c, R32(0x922928u), 0x0078945E);  // 00789458 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078945E add esp, 0x04
    if (c.eax != 0) {  // 00789463 jz 0x00789477
        W32(c.eax, 0x7F5BA0u);  // 00789465 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x788A40u);  // 0078946B mov dword ptr [eax+0x04], 0x788A40
        W32(c.eax + 0x8u, c.esi);  // 00789472 mov [eax+0x08], esi
        goto loc_00789479;  // 00789475 jmp 0x00789479
    }
    c.eax = 0u;  // 00789477 xor eax, eax
loc_00789479:
    Push(c, 0x0u);  // 00789479 push 0x00
    Push(c, c.eax);  // 0078947B push eax
    Push(c, c.esi);  // 0078947C push esi
    Push(c, 0x0u);  // 0078947D push 0x00
    Push(c, 0x0u);  // 0078947F push 0x00
    Push(c, 0x0u);  // 00789481 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00789489);  // 00789483 call [0x0092216C]
    c.edx = R32(0x922078u);  // 00789489 mov edx, [0x00922078]
    W32(c.edx + 0x960u, 0x2u);  // 0078948F mov dword ptr [edx+0x960], 0x02
    goto loc_0078978A;  // 00789499 jmp 0x0078978A
loc_0078949E:
    c.eax = c.esp + 0x8u;  // 0078949E lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 007894A2 push 0x7F4CCC
    Push(c, c.eax);  // 007894A7 push eax
    CallAt(c, 0x0011A6B0, 0x007894AD);  // 007894A8 call 0x0011A6B0
    Push(c, 0x7FCF48u);  // 007894AD push 0x7FCF48
    Push(c, c.eax);  // 007894B2 push eax
    W32(c.esp + 0x28u, 0x1u);  // 007894B3 mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D7C0, 0x007894C0);  // 007894BB call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007894C0 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007894C3 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007894C7 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 007894C9 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x007894D2);  // 007894CD call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00789530;  // 007894D4 jz 0x00789530
    c.eax = R32(0x922078u);  // 007894D6 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007894DD jz 0x007894E4
        c.eax = c.eax + 0x4u;  // 007894DF add eax, 0x04
        goto loc_007894E6;  // 007894E2 jmp 0x007894E6
    }
    c.eax = 0u;  // 007894E4 xor eax, eax
loc_007894E6:
    c.esi = R32(c.eax);  // 007894E6 mov esi, [eax]
    Push(c, 0xCu);  // 007894E8 push 0x0C
    CallAt(c, R32(0x922928u), 0x007894F0);  // 007894EA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007894F0 add esp, 0x04
    if (c.eax != 0) {  // 007894F5 jz 0x00789509
        W32(c.eax, 0x7F5BA0u);  // 007894F7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x788DE0u);  // 007894FD mov dword ptr [eax+0x04], 0x788DE0
        W32(c.eax + 0x8u, c.esi);  // 00789504 mov [eax+0x08], esi
        goto loc_0078950B;  // 00789507 jmp 0x0078950B
    }
    c.eax = 0u;  // 00789509 xor eax, eax
loc_0078950B:
    Push(c, 0x0u);  // 0078950B push 0x00
    Push(c, c.eax);  // 0078950D push eax
    Push(c, c.esi);  // 0078950E push esi
    Push(c, 0x0u);  // 0078950F push 0x00
    Push(c, 0x0u);  // 00789511 push 0x00
    Push(c, 0x0u);  // 00789513 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078951B);  // 00789515 call [0x0092216C]
    c.ecx = R32(0x922078u);  // 0078951B mov ecx, [0x00922078]
    W32(c.ecx + 0x960u, 0x3u);  // 00789521 mov dword ptr [ecx+0x960], 0x03
    goto loc_0078978A;  // 0078952B jmp 0x0078978A
loc_00789530:
    c.edx = c.esp + 0x8u;  // 00789530 lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 00789534 push 0x7F4CCC
    Push(c, c.edx);  // 00789539 push edx
    CallAt(c, 0x0011A6B0, 0x0078953F);  // 0078953A call 0x0011A6B0
    Push(c, 0x802230u);  // 0078953F push 0x802230
    Push(c, c.eax);  // 00789544 push eax
    W32(c.esp + 0x28u, 0x2u);  // 00789545 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D7C0, 0x00789552);  // 0078954D call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00789552 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00789555 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00789559 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 0078955B mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00789564);  // 0078955F call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007895AA;  // 00789566 jz 0x007895AA
    c.eax = R32(0x922078u);  // 00789568 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0078956F jz 0x00789576
        c.eax = c.eax + 0x4u;  // 00789571 add eax, 0x04
        goto loc_00789578;  // 00789574 jmp 0x00789578
    }
    c.eax = 0u;  // 00789576 xor eax, eax
loc_00789578:
    c.eax = R32(c.eax);  // 00789578 mov eax, [eax]
    Push(c, c.ecx);  // 0078957A push ecx
    c.ecx = c.esp;  // 0078957B mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0078957D mov [esp+0x0C], esp
    Push(c, 0x7869B0u);  // 00789581 push 0x7869B0
    Push(c, 0x0u);  // 00789586 push 0x00
    Push(c, 0x0u);  // 00789588 push 0x00
    Push(c, 0x0u);  // 0078958A push 0x00
    Push(c, 0x0u);  // 0078958C push 0x00
    W32(c.ecx, c.eax);  // 0078958E mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00789595);  // 00789590 call 0x0011A910
    c.ecx = R32(0x922078u);  // 00789595 mov ecx, [0x00922078]
    W32(c.ecx + 0x960u, 0x4u);  // 0078959B mov dword ptr [ecx+0x960], 0x04
    goto loc_0078978A;  // 007895A5 jmp 0x0078978A
loc_007895AA:
    c.edx = c.esp + 0x8u;  // 007895AA lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 007895AE push 0x7F4CCC
    Push(c, c.edx);  // 007895B3 push edx
    CallAt(c, 0x0011A6B0, 0x007895B9);  // 007895B4 call 0x0011A6B0
    Push(c, 0x802210u);  // 007895B9 push 0x802210
    Push(c, c.eax);  // 007895BE push eax
    W32(c.esp + 0x28u, 0x3u);  // 007895BF mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D7C0, 0x007895CC);  // 007895C7 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007895CC add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007895CF lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007895D3 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 007895D5 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x007895DE);  // 007895D9 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00789624;  // 007895E0 jz 0x00789624
    c.eax = R32(0x922078u);  // 007895E2 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007895E9 jz 0x007895F0
        c.eax = c.eax + 0x4u;  // 007895EB add eax, 0x04
        goto loc_007895F2;  // 007895EE jmp 0x007895F2
    }
    c.eax = 0u;  // 007895F0 xor eax, eax
loc_007895F2:
    c.eax = R32(c.eax);  // 007895F2 mov eax, [eax]
    Push(c, c.ecx);  // 007895F4 push ecx
    c.ecx = c.esp;  // 007895F5 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007895F7 mov [esp+0x0C], esp
    Push(c, 0x786D10u);  // 007895FB push 0x786D10
    Push(c, 0x0u);  // 00789600 push 0x00
    Push(c, 0x0u);  // 00789602 push 0x00
    Push(c, 0x0u);  // 00789604 push 0x00
    Push(c, 0x0u);  // 00789606 push 0x00
    W32(c.ecx, c.eax);  // 00789608 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0078960F);  // 0078960A call 0x0011A910
    c.ecx = R32(0x922078u);  // 0078960F mov ecx, [0x00922078]
    W32(c.ecx + 0x960u, 0x5u);  // 00789615 mov dword ptr [ecx+0x960], 0x05
    goto loc_0078978A;  // 0078961F jmp 0x0078978A
loc_00789624:
    c.edx = c.esp + 0x8u;  // 00789624 lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 00789628 push 0x7F4CCC
    Push(c, c.edx);  // 0078962D push edx
    CallAt(c, 0x0011A6B0, 0x00789633);  // 0078962E call 0x0011A6B0
    Push(c, 0x7FCF40u);  // 00789633 push 0x7FCF40
    Push(c, c.eax);  // 00789638 push eax
    W32(c.esp + 0x28u, 0x4u);  // 00789639 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D7C0, 0x00789646);  // 00789641 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00789646 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00789649 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0078964D mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 0078964F mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00789658);  // 00789653 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0078969E;  // 0078965A jz 0x0078969E
    c.eax = R32(0x922078u);  // 0078965C mov eax, [0x00922078]
    if (c.eax != 0) {  // 00789663 jz 0x0078966A
        c.eax = c.eax + 0x4u;  // 00789665 add eax, 0x04
        goto loc_0078966C;  // 00789668 jmp 0x0078966C
    }
    c.eax = 0u;  // 0078966A xor eax, eax
loc_0078966C:
    c.eax = R32(c.eax);  // 0078966C mov eax, [eax]
    Push(c, c.ecx);  // 0078966E push ecx
    c.ecx = c.esp;  // 0078966F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00789671 mov [esp+0x0C], esp
    Push(c, 0x787070u);  // 00789675 push 0x787070
    Push(c, 0x0u);  // 0078967A push 0x00
    Push(c, 0x0u);  // 0078967C push 0x00
    Push(c, 0x0u);  // 0078967E push 0x00
    Push(c, 0x0u);  // 00789680 push 0x00
    W32(c.ecx, c.eax);  // 00789682 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00789689);  // 00789684 call 0x0011A910
    c.ecx = R32(0x922078u);  // 00789689 mov ecx, [0x00922078]
    W32(c.ecx + 0x960u, 0x6u);  // 0078968F mov dword ptr [ecx+0x960], 0x06
    goto loc_0078978A;  // 00789699 jmp 0x0078978A
loc_0078969E:
    c.edx = c.esp + 0x8u;  // 0078969E lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 007896A2 push 0x7F4CCC
    Push(c, c.edx);  // 007896A7 push edx
    CallAt(c, 0x0011A6B0, 0x007896AD);  // 007896A8 call 0x0011A6B0
    Push(c, 0x7FAF88u);  // 007896AD push 0x7FAF88
    Push(c, c.eax);  // 007896B2 push eax
    W32(c.esp + 0x28u, 0x5u);  // 007896B3 mov dword ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D7C0, 0x007896C0);  // 007896BB call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007896C0 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007896C3 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007896C7 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 007896C9 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x007896D2);  // 007896CD call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00789715;  // 007896D4 jz 0x00789715
    c.eax = R32(0x922078u);  // 007896D6 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007896DD jz 0x007896E4
        c.eax = c.eax + 0x4u;  // 007896DF add eax, 0x04
        goto loc_007896E6;  // 007896E2 jmp 0x007896E6
    }
    c.eax = 0u;  // 007896E4 xor eax, eax
loc_007896E6:
    c.eax = R32(c.eax);  // 007896E6 mov eax, [eax]
    Push(c, c.ecx);  // 007896E8 push ecx
    c.ecx = c.esp;  // 007896E9 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007896EB mov [esp+0x0C], esp
    Push(c, 0x7873A0u);  // 007896EF push 0x7873A0
    Push(c, 0x0u);  // 007896F4 push 0x00
    Push(c, 0x0u);  // 007896F6 push 0x00
    Push(c, 0x0u);  // 007896F8 push 0x00
    Push(c, 0x0u);  // 007896FA push 0x00
    W32(c.ecx, c.eax);  // 007896FC mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00789703);  // 007896FE call 0x0011A910
    c.ecx = R32(0x922078u);  // 00789703 mov ecx, [0x00922078]
    W32(c.ecx + 0x960u, 0x7u);  // 00789709 mov dword ptr [ecx+0x960], 0x07
    goto loc_0078978A;  // 00789713 jmp 0x0078978A
loc_00789715:
    c.edx = c.esp + 0xCu;  // 00789715 lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00789719 push 0x7F4CCC
    Push(c, c.edx);  // 0078971E push edx
    CallAt(c, 0x0011A6B0, 0x00789724);  // 0078971F call 0x0011A6B0
    Push(c, 0x8159C4u);  // 00789724 push 0x8159C4
    Push(c, c.eax);  // 00789729 push eax
    W32(c.esp + 0x28u, 0x6u);  // 0078972A mov dword ptr [esp+0x28], 0x06
    CallAt(c, 0x0011D7C0, 0x00789737);  // 00789732 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00789737 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0078973A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0078973E mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00789740 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00789749);  // 00789744 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0078978D;  // 0078974B jz 0x0078978D
    c.eax = R32(0x922078u);  // 0078974D mov eax, [0x00922078]
    if (c.eax != 0) {  // 00789754 jz 0x0078975B
        c.eax = c.eax + 0x4u;  // 00789756 add eax, 0x04
        goto loc_0078975D;  // 00789759 jmp 0x0078975D
    }
    c.eax = 0u;  // 0078975B xor eax, eax
loc_0078975D:
    c.eax = R32(c.eax);  // 0078975D mov eax, [eax]
    Push(c, c.ecx);  // 0078975F push ecx
    c.ecx = c.esp;  // 00789760 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00789762 mov [esp+0x0C], esp
    Push(c, 0x7876C0u);  // 00789766 push 0x7876C0
    Push(c, 0x0u);  // 0078976B push 0x00
    Push(c, 0x0u);  // 0078976D push 0x00
    Push(c, 0x0u);  // 0078976F push 0x00
    Push(c, 0x0u);  // 00789771 push 0x00
    W32(c.ecx, c.eax);  // 00789773 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0078977A);  // 00789775 call 0x0011A910
    c.ecx = R32(0x922078u);  // 0078977A mov ecx, [0x00922078]
    W32(c.ecx + 0x960u, 0xBu);  // 00789780 mov dword ptr [ecx+0x960], 0x0B
loc_0078978A:
    c.esp = c.esp + 0x18u;  // 0078978A add esp, 0x18
loc_0078978D:
    c.edx = R32(0x922078u);  // 0078978D mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x960u);  // 00789793 mov eax, [edx+0x960]
    ua = c.eax;
    c.eax = R32(c.esp + 0x20u);  // 0078979B mov eax, [esp+0x20]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0078979F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 007897A2 mov byte ptr [eax], cl
    c.ecx = R32(c.esp + 0x10u);  // 007897A4 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 007897A8 pop esi
    W32(c.fs_base, c.ecx);  // 007897A9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007897B0 pop ebx
    c.esp = c.esp + 0x14u;  // 007897B1 add esp, 0x14
    return Ret(c);  // 007897B4 ret
}

// LevelScript_buchholz_Main (00789ED0): calls Scr_Alloc, 0x78F5E0, Scr_Alloc, anim_wad_Anim_Ctor_PROLOGUE, the script interface's GScr_GetLevelEnt8Handle, the script interface's GScr_GetPlayerHandle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread ("InternalMain", "entrypoint.inl"); threads of LevelScript_buchholz_InternalMain; in an SEH frame, its script strings released
void LevelScript_buchholz_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00789ED0 push 0xFFFFFFFF
    Push(c, 0x369615u);  // 00789ED2 push 0x369615
    c.eax = R32(c.fs_base);  // 00789ED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00789EDD push eax
    W32(c.fs_base, c.esp);  // 00789EDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00789EE5 push ecx
    Push(c, 0x4u);  // 00789EE6 push 0x04
    Push(c, 0x994u);  // 00789EE8 push 0x994
    CallAt(c, 0x002FB3D0, 0x00789EF2);  // 00789EED call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 00789EF2 add esp, 0x08
    W32(c.esp, c.eax);  // 00789EF5 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00789EFA mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00789F02 jz 0x00789F0D
        c.ecx = c.eax;  // 00789F04 mov ecx, eax
        CallAt(c, 0x0078F5E0, 0x00789F0B);  // 00789F06 call 0x0078F5E0
        goto loc_00789F0F;  // 00789F0B jmp 0x00789F0F
    }
    c.eax = 0u;  // 00789F0D xor eax, eax
loc_00789F0F:
    Push(c, c.esi);  // 00789F0F push esi
    Push(c, 0x4u);  // 00789F10 push 0x04
    Push(c, 0x19Cu);  // 00789F12 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00789F17 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x922080u, c.eax);  // 00789F1F mov [0x00922080], eax
    W32(0x922078u, c.eax);  // 00789F24 mov [0x00922078], eax
    W32(0x922EF8u, c.eax);  // 00789F29 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 00789F2E mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x00789F38);  // 00789F33 call 0x002FB3D0
    c.esi = c.eax;  // 00789F38 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00789F3A add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 00789F3D mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 00789F43 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 00789F4B jz 0x00789F5E
        c.ecx = c.esi;  // 00789F4D mov ecx, esi
        CallAt(c, 0x0045D710, 0x00789F54);  // 00789F4F call 0x0045D710
        W32(c.esi, 0x820E08u);  // 00789F54 mov dword ptr [esi], 0x820E08
        c.eax = c.esi;  // 00789F5A mov eax, esi
        goto loc_00789F60;  // 00789F5C jmp 0x00789F60
    }
    c.eax = 0u;  // 00789F5E xor eax, eax
loc_00789F60:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00789F60 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x922084u, c.eax);  // 00789F68 mov [0x00922084], eax
    W32(0x92207Cu, c.eax);  // 00789F6D mov [0x0092207C], eax
    W32(0x922EFCu, c.eax);  // 00789F72 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 00789F77 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x00789F82);  // 00789F7C call [0x009229EC]
    c.ecx = R32(0x922080u);  // 00789F82 mov ecx, [0x00922080]
    W32(c.ecx + 0x4u, c.eax);  // 00789F88 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x00789F91);  // 00789F8B call [0x009229F0]
    Push(c, 0xCu);  // 00789F91 push 0x0C
    W32(0x922EECu, c.eax);  // 00789F93 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 00789F98 mov [0x009236DC], eax
    W32(0x92208Cu, c.eax);  // 00789F9D mov [0x0092208C], eax
    CallAt(c, R32(0x922928u), 0x00789FA8);  // 00789FA2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00789FA8 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 00789FAD pop esi
    if (ua == 0) goto loc_00789FD5;  // 00789FAE jz 0x00789FD5
    c.ecx = R32(0x922080u);  // 00789FB0 mov ecx, [0x00922080]
    if (c.ecx != 0) {  // 00789FB8 jz 0x00789FBF
        c.ecx = c.ecx + 0x4u;  // 00789FBA add ecx, 0x04
        goto loc_00789FC1;  // 00789FBD jmp 0x00789FC1
    }
    c.ecx = 0u;  // 00789FBF xor ecx, ecx
loc_00789FC1:
    W32(c.eax, 0x7F5BA0u);  // 00789FC1 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x789EC0u);  // 00789FC7 mov dword ptr [eax+0x04], 0x789EC0
    c.edx = R32(c.ecx);  // 00789FCE mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 00789FD0 mov [eax+0x08], edx
    goto loc_00789FD7;  // 00789FD3 jmp 0x00789FD7
loc_00789FD5:
    c.eax = 0u;  // 00789FD5 xor eax, eax
loc_00789FD7:
    c.ecx = R32(0x922080u);  // 00789FD7 mov ecx, [0x00922080]
    c.ecx = R32(c.ecx + 0x4u);  // 00789FDD mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 00789FE0 push 0x01
    Push(c, c.eax);  // 00789FE2 push eax
    Push(c, c.ecx);  // 00789FE3 push ecx
    Push(c, 0x7F8B1Cu);  // 00789FE4 push 0x7F8B1C
    Push(c, 0x0u);  // 00789FE9 push 0x00
    Push(c, 0x7F8B0Cu);  // 00789FEB push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x00789FF6);  // 00789FF0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00789FF6 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 00789FFA mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 00789FFF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0078A006 add esp, 0x28
    return Ret(c);  // 0078A009 ret
}

// AeThreadFunctor6_ent_str_str_f_i_str_BUCHHOLZ_Ctor (0078A420): calls ; sets to 1 the byte +0x14 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (ret 0x1C)
void AeThreadFunctor6_ent_str_str_f_i_str_BUCHHOLZ_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078A420 push 0xFFFFFFFF
    Push(c, 0x36794Eu);  // 0078A422 push 0x36794E
    c.eax = R32(c.fs_base);  // 0078A427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078A42D push eax
    W32(c.fs_base, c.esp);  // 0078A42E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078A435 push ecx
    Push(c, c.esi);  // 0078A436 push esi
    c.esi = c.ecx;  // 0078A437 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078A439 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0078A43D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0078A441 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0078A445 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0078A448 mov eax, [esp+0x20]
    W32(c.esi, 0x820554u);  // 0078A44C mov dword ptr [esi], 0x820554
    c.edx = R32(c.ecx);  // 0078A452 mov edx, [ecx]
    Push(c, c.eax);  // 0078A454 push eax
    c.ecx = c.esi + 0xCu;  // 0078A455 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0078A458 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0078A460 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0078A468);  // 0078A463 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0078A468 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0078A46C push ecx
    c.ecx = c.esi + 0x10u;  // 0078A46D lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0078A470 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0078A47A);  // 0078A475 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 0078A47A mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 0078A47E mov eax, [edx]
    c.ecx = R32(c.esp + 0x2Cu);  // 0078A480 mov ecx, [esp+0x2C]
    W32(c.esi + 0x14u, c.eax);  // 0078A484 mov [esi+0x14], eax
    c.edx = R32(c.ecx);  // 0078A487 mov edx, [ecx]
    c.eax = R32(c.esp + 0x30u);  // 0078A489 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0078A48D push eax
    c.ecx = c.esi + 0x1Cu;  // 0078A48E lea ecx, [esi+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 0078A491 mov byte ptr [esp+0x14], 0x02
    W32(c.esi + 0x18u, c.edx);  // 0078A496 mov [esi+0x18], edx
    CallAt(c, 0x0011D5E0, 0x0078A49E);  // 0078A499 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0078A49E mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0078A4A2 mov eax, esi
    c.esi = Pop(c);  // 0078A4A4 pop esi
    W32(c.fs_base, c.ecx);  // 0078A4A5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078A4AC add esp, 0x10
    return Ret(c, 0x1C);  // 0078A4AF ret 0x1C
}

// AeThreadFunctor6_ent_str_str_f_i_str_BUCHHOLZ_Invoke (0078A4C0): calls a call through [esi+0x04]; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void AeThreadFunctor6_ent_str_str_f_i_str_BUCHHOLZ_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078A4C0 push 0xFFFFFFFF
    Push(c, 0x367970u);  // 0078A4C2 push 0x367970
    c.eax = R32(c.fs_base);  // 0078A4C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078A4CD push eax
    W32(c.fs_base, c.esp);  // 0078A4CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0078A4D5 sub esp, 0x0C
    Push(c, c.esi);  // 0078A4D8 push esi
    c.esi = c.ecx;  // 0078A4D9 mov esi, ecx
    Push(c, c.ecx);  // 0078A4DB push ecx
    c.eax = c.esi + 0x1Cu;  // 0078A4DC lea eax, [esi+0x1C]
    c.ecx = c.esp;  // 0078A4DF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0078A4E1 mov [esp+0x08], esp
    Push(c, c.eax);  // 0078A4E5 push eax
    CallAt(c, 0x0011D5E0, 0x0078A4EB);  // 0078A4E6 call 0x0011D5E0
    c.ecx = R32(c.esi + 0x18u);  // 0078A4EB mov ecx, [esi+0x18]
    c.edx = R32(c.esi + 0x14u);  // 0078A4EE mov edx, [esi+0x14]
    Push(c, c.ecx);  // 0078A4F1 push ecx
    Push(c, c.edx);  // 0078A4F2 push edx
    Push(c, c.ecx);  // 0078A4F3 push ecx
    c.eax = c.esi + 0x10u;  // 0078A4F4 lea eax, [esi+0x10]
    c.ecx = c.esp;  // 0078A4F7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0078A4F9 mov [esp+0x18], esp
    Push(c, c.eax);  // 0078A4FD push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0078A4FE mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x0078A50B);  // 0078A506 call 0x0011D5E0
    Push(c, c.ecx);  // 0078A50B push ecx
    c.edx = c.esi + 0xCu;  // 0078A50C lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0078A50F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0078A511 mov [esp+0x20], esp
    Push(c, c.edx);  // 0078A515 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0078A516 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D5E0, 0x0078A520);  // 0078A51B call 0x0011D5E0
    Push(c, c.ecx);  // 0078A520 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0078A521 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0078A524 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0078A526 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0078A52A mov [eax], ecx
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0078A52C mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0078A537);  // 0078A534 call [esi+0x04]
    c.ecx = R32(c.esp + 0x28u);  // 0078A537 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0078A53B add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0078A53E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078A545 pop esi
    c.esp = c.esp + 0x18u;  // 0078A546 add esp, 0x18
    return Ret(c);  // 0078A549 ret
}

// AeThreadFunctor5_ent_i_f_f_b_Invoke_BUCHHOLZ (0078A550): calls a call through [ecx+0x04]
void AeThreadFunctor5_ent_i_f_f_b_Invoke_BUCHHOLZ(X86Context& c) {
    c.edx = R32(c.ecx + 0x14u);  // 0078A550 mov edx, [ecx+0x14]
    c.eax = 0u;  // 0078A553 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x18u)));  // 0078A555 mov al, byte ptr [ecx+0x18]
    Push(c, c.eax);  // 0078A558 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0078A559 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0078A55C push edx
    c.edx = R32(c.ecx + 0xCu);  // 0078A55D mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0078A560 push eax
    Push(c, c.edx);  // 0078A561 push edx
    c.edx = R32(c.ecx + 0x8u);  // 0078A562 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0078A565 push ecx
    c.eax = c.esp;  // 0078A566 mov eax, esp
    W32(c.eax, c.edx);  // 0078A568 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0078A56D);  // 0078A56A call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0078A56D add esp, 0x14
    return Ret(c);  // 0078A570 ret
}

// AeThreadFunctor6_ent_pathnode_ent_str_ent_ent_BUCHHOLZ_Ctor (0078A580): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x1C)
void AeThreadFunctor6_ent_pathnode_ent_str_ent_ent_BUCHHOLZ_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078A580 push 0xFFFFFFFF
    Push(c, 0x369648u);  // 0078A582 push 0x369648
    c.eax = R32(c.fs_base);  // 0078A587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078A58D push eax
    W32(c.fs_base, c.esp);  // 0078A58E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078A595 push ecx
    Push(c, c.esi);  // 0078A596 push esi
    c.esi = c.ecx;  // 0078A597 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078A599 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0078A59D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0078A5A1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0078A5A5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0078A5A8 mov eax, [esp+0x20]
    W32(c.esi, 0x82056Cu);  // 0078A5AC mov dword ptr [esi], 0x82056C
    c.edx = R32(c.ecx);  // 0078A5B2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0078A5B4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0078A5B7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0078A5B9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0078A5BD mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0078A5C0 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 0078A5C4 mov eax, [edx]
    Push(c, c.ecx);  // 0078A5C6 push ecx
    c.ecx = c.esi + 0x14u;  // 0078A5C7 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 0078A5CA mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 0078A5D2 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x0078A5DA);  // 0078A5D5 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 0078A5DA mov edx, [esp+0x2C]
    c.eax = R32(c.edx);  // 0078A5DE mov eax, [edx]
    c.ecx = R32(c.esp + 0x30u);  // 0078A5E0 mov ecx, [esp+0x30]
    W32(c.esi + 0x18u, c.eax);  // 0078A5E4 mov [esi+0x18], eax
    c.edx = R32(c.ecx);  // 0078A5E7 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0078A5E9 mov ecx, [esp+0x08]
    W32(c.esi + 0x1Cu, c.edx);  // 0078A5ED mov [esi+0x1C], edx
    c.eax = c.esi;  // 0078A5F0 mov eax, esi
    c.esi = Pop(c);  // 0078A5F2 pop esi
    W32(c.fs_base, c.ecx);  // 0078A5F3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078A5FA add esp, 0x10
    return Ret(c, 0x1C);  // 0078A5FD ret 0x1C
}

// AeThreadFunctor6_ent_pathnode_ent_str_ent_ent_Invoke_BUCHHOLZ (0078A600): calls a call through [esi+0x04]
void AeThreadFunctor6_ent_pathnode_ent_str_ent_ent_Invoke_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 0078A600 push ecx
    Push(c, c.esi);  // 0078A601 push esi
    Push(c, c.ecx);  // 0078A602 push ecx
    c.esi = c.ecx;  // 0078A603 mov esi, ecx
    c.ecx = R32(c.esi + 0x1Cu);  // 0078A605 mov ecx, [esi+0x1C]
    c.eax = c.esp;  // 0078A608 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0078A60A mov [esp+0x08], esp
    Push(c, c.ecx);  // 0078A60E push ecx
    W32(c.eax, c.ecx);  // 0078A60F mov [eax], ecx
    c.edx = R32(c.esi + 0x18u);  // 0078A611 mov edx, [esi+0x18]
    c.eax = c.esp;  // 0078A614 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0078A616 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 0078A61A push ecx
    W32(c.eax, c.edx);  // 0078A61B mov [eax], edx
    c.eax = c.esi + 0x14u;  // 0078A61D lea eax, [esi+0x14]
    c.ecx = c.esp;  // 0078A620 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0078A622 mov [esp+0x10], esp
    Push(c, c.eax);  // 0078A626 push eax
    CallAt(c, 0x0011D5E0, 0x0078A62C);  // 0078A627 call 0x0011D5E0
    Push(c, c.ecx);  // 0078A62C push ecx
    c.ecx = R32(c.esi + 0x10u);  // 0078A62D mov ecx, [esi+0x10]
    c.eax = c.esp;  // 0078A630 mov eax, esp
    W32(c.eax, c.ecx);  // 0078A632 mov [eax], ecx
    c.edx = R32(c.esi + 0xCu);  // 0078A634 mov edx, [esi+0x0C]
    W32(c.esp + 0x14u, c.esp);  // 0078A637 mov [esp+0x14], esp
    Push(c, c.edx);  // 0078A63B push edx
    Push(c, c.ecx);  // 0078A63C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0078A63D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0078A640 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0078A642 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0078A646 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0078A64B);  // 0078A648 call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0078A64B add esp, 0x18
    c.esi = Pop(c);  // 0078A64E pop esi
    c.ecx = Pop(c);  // 0078A64F pop ecx
    return Ret(c);  // 0078A650 ret
}

// AeThreadFunctor5_ent_ent_ent_ent_pathnode_Invoke_BUCHHOLZ (0078A660): calls a call through [ecx+0x04]
void AeThreadFunctor5_ent_ent_ent_ent_pathnode_Invoke_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 0078A660 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 0078A663 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0078A666 push eax
    Push(c, c.ecx);  // 0078A667 push ecx
    c.eax = c.esp;  // 0078A668 mov eax, esp
    W32(c.eax, c.edx);  // 0078A66A mov [eax], edx
    c.edx = R32(c.ecx + 0x10u);  // 0078A66C mov edx, [ecx+0x10]
    Push(c, c.ecx);  // 0078A66F push ecx
    c.eax = c.esp;  // 0078A670 mov eax, esp
    W32(c.eax, c.edx);  // 0078A672 mov [eax], edx
    c.edx = R32(c.ecx + 0xCu);  // 0078A674 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0078A677 push ecx
    c.eax = c.esp;  // 0078A678 mov eax, esp
    W32(c.eax, c.edx);  // 0078A67A mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0078A67C mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0078A67F push ecx
    c.eax = c.esp;  // 0078A680 mov eax, esp
    W32(c.eax, c.edx);  // 0078A682 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0078A687);  // 0078A684 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0078A687 add esp, 0x14
    return Ret(c);  // 0078A68A ret
}

// AeThreadFunctor4_ent_ent_hash_b_Invoke_BUCHHOLZ (0078A6B0): calls a call through [ecx+0x04]
void AeThreadFunctor4_ent_ent_hash_b_Invoke_BUCHHOLZ(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 0078A6B0 mov edx, [ecx+0x10]
    c.eax = 0u;  // 0078A6B3 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x14u)));  // 0078A6B5 mov al, byte ptr [ecx+0x14]
    Push(c, c.eax);  // 0078A6B8 push eax
    Push(c, c.edx);  // 0078A6B9 push edx
    c.edx = R32(c.ecx + 0xCu);  // 0078A6BA mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0078A6BD push ecx
    c.eax = c.esp;  // 0078A6BE mov eax, esp
    W32(c.eax, c.edx);  // 0078A6C0 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0078A6C2 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0078A6C5 push ecx
    c.eax = c.esp;  // 0078A6C6 mov eax, esp
    W32(c.eax, c.edx);  // 0078A6C8 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0078A6CD);  // 0078A6CA call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0078A6CD add esp, 0x10
    return Ret(c);  // 0078A6D0 ret
}

// AeThreadFunctor7_ent_ent_hash_str_hash_pathnode_ent_BUCHHOLZ_Ctor (0078A710): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x20)
void AeThreadFunctor7_ent_ent_hash_str_hash_pathnode_ent_BUCHHOLZ_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078A710 push 0xFFFFFFFF
    Push(c, 0x369648u);  // 0078A712 push 0x369648
    c.eax = R32(c.fs_base);  // 0078A717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078A71D push eax
    W32(c.fs_base, c.esp);  // 0078A71E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078A725 push ecx
    Push(c, c.esi);  // 0078A726 push esi
    c.esi = c.ecx;  // 0078A727 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078A729 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0078A72D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0078A731 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0078A735 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0078A738 mov eax, [esp+0x20]
    W32(c.esi, 0x8205B4u);  // 0078A73C mov dword ptr [esi], 0x8205B4
    c.edx = R32(c.ecx);  // 0078A742 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0078A744 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0078A747 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0078A749 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0078A74D mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0078A750 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 0078A754 mov eax, [edx]
    Push(c, c.ecx);  // 0078A756 push ecx
    c.ecx = c.esi + 0x14u;  // 0078A757 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 0078A75A mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 0078A762 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x0078A76A);  // 0078A765 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 0078A76A mov edx, [esp+0x2C]
    c.eax = R32(c.edx);  // 0078A76E mov eax, [edx]
    c.ecx = R32(c.esp + 0x30u);  // 0078A770 mov ecx, [esp+0x30]
    W32(c.esi + 0x18u, c.eax);  // 0078A774 mov [esi+0x18], eax
    c.edx = R32(c.ecx);  // 0078A777 mov edx, [ecx]
    c.eax = R32(c.esp + 0x34u);  // 0078A779 mov eax, [esp+0x34]
    W32(c.esi + 0x1Cu, c.edx);  // 0078A77D mov [esi+0x1C], edx
    c.ecx = R32(c.eax);  // 0078A780 mov ecx, [eax]
    W32(c.esi + 0x20u, c.ecx);  // 0078A782 mov [esi+0x20], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0078A785 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0078A789 mov eax, esi
    c.esi = Pop(c);  // 0078A78B pop esi
    W32(c.fs_base, c.ecx);  // 0078A78C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078A793 add esp, 0x10
    return Ret(c, 0x20);  // 0078A796 ret 0x20
}

// AeThreadFunctor7_ent_ent_hash_str_hash_pathnode_ent_Invoke_BUCHHOLZ (0078A7A0): calls a call through [esi+0x04]
void AeThreadFunctor7_ent_ent_hash_str_hash_pathnode_ent_Invoke_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 0078A7A0 push ecx
    Push(c, c.esi);  // 0078A7A1 push esi
    Push(c, c.ecx);  // 0078A7A2 push ecx
    c.esi = c.ecx;  // 0078A7A3 mov esi, ecx
    c.ecx = R32(c.esi + 0x20u);  // 0078A7A5 mov ecx, [esi+0x20]
    c.eax = c.esp;  // 0078A7A8 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0078A7AA mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0078A7AE mov [eax], ecx
    c.edx = R32(c.esi + 0x1Cu);  // 0078A7B0 mov edx, [esi+0x1C]
    c.eax = R32(c.esi + 0x18u);  // 0078A7B3 mov eax, [esi+0x18]
    Push(c, c.edx);  // 0078A7B6 push edx
    Push(c, c.eax);  // 0078A7B7 push eax
    Push(c, c.ecx);  // 0078A7B8 push ecx
    c.edx = c.esi + 0x14u;  // 0078A7B9 lea edx, [esi+0x14]
    c.ecx = c.esp;  // 0078A7BC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0078A7BE mov [esp+0x14], esp
    Push(c, c.edx);  // 0078A7C2 push edx
    CallAt(c, 0x0011D5E0, 0x0078A7C8);  // 0078A7C3 call 0x0011D5E0
    c.eax = R32(c.esi + 0x10u);  // 0078A7C8 mov eax, [esi+0x10]
    Push(c, c.eax);  // 0078A7CB push eax
    Push(c, c.ecx);  // 0078A7CC push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0078A7CD mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0078A7D0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0078A7D2 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0078A7D6 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0078A7D8 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0078A7DB push ecx
    c.eax = c.esp;  // 0078A7DC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0078A7DE mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0078A7E2 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0078A7E7);  // 0078A7E4 call [esi+0x04]
    c.esp = c.esp + 0x1Cu;  // 0078A7E7 add esp, 0x1C
    c.esi = Pop(c);  // 0078A7EA pop esi
    c.ecx = Pop(c);  // 0078A7EB pop ecx
    return Ret(c);  // 0078A7EC ret
}

// Scr_BeginThread_ent_ent_BUCHHOLZ (0078A980): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait
void Scr_BeginThread_ent_ent_BUCHHOLZ(X86Context& c) {
    Push(c, 0x10u);  // 0078A980 push 0x10
    CallAt(c, R32(0x922928u), 0x0078A988);  // 0078A982 call [0x00922928]
    c.ecx = R32(c.esp + 0x20u);  // 0078A988 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0078A98C add esp, 0x04
    if (c.eax != 0) {  // 0078A991 jz 0x0078A9AE
        c.edx = R32(c.esp + 0x18u);  // 0078A993 mov edx, [esp+0x18]
        W32(c.eax + 0x4u, c.edx);  // 0078A997 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x20u);  // 0078A99A mov edx, [esp+0x20]
        W32(c.eax, 0x7F4A28u);  // 0078A99E mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x8u, c.ecx);  // 0078A9A4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0078A9A7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0078A9A9 mov [eax+0x0C], edx
        goto loc_0078A9B0;  // 0078A9AC jmp 0x0078A9B0
    }
    c.eax = 0u;  // 0078A9AE xor eax, eax
loc_0078A9B0:
    c.edx = R32(c.esp + 0x10u);  // 0078A9B0 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0078A9B4 push eax
    c.eax = R32(c.esp + 0x18u);  // 0078A9B5 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0078A9B9 push eax
    c.eax = R32(c.esp + 0x14u);  // 0078A9BA mov eax, [esp+0x14]
    Push(c, c.edx);  // 0078A9BE push edx
    c.edx = R32(c.esp + 0x10u);  // 0078A9BF mov edx, [esp+0x10]
    Push(c, c.ecx);  // 0078A9C3 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0078A9C4 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0078A9C8 push eax
    Push(c, c.ecx);  // 0078A9C9 push ecx
    Push(c, c.edx);  // 0078A9CA push edx
    CallAt(c, R32(0x922170u), 0x0078A9D1);  // 0078A9CB call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 0078A9D1 add esp, 0x1C
    return Ret(c);  // 0078A9D4 ret
}

// Scr_BeginThread_ent_ent_b_BUCHHOLZ (0078A9E0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait
void Scr_BeginThread_ent_ent_b_BUCHHOLZ(X86Context& c) {
    Push(c, 0x14u);  // 0078A9E0 push 0x14
    CallAt(c, R32(0x922928u), 0x0078A9E8);  // 0078A9E2 call [0x00922928]
    c.ecx = R32(c.esp + 0x20u);  // 0078A9E8 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0078A9EC add esp, 0x04
    if (c.eax != 0) {  // 0078A9F1 jz 0x0078AA17
        c.edx = R32(c.esp + 0x18u);  // 0078A9F3 mov edx, [esp+0x18]
        W32(c.eax + 0x4u, c.edx);  // 0078A9F7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x20u);  // 0078A9FA mov edx, [esp+0x20]
        W32(c.eax, 0x802434u);  // 0078A9FE mov dword ptr [eax], 0x802434
        W32(c.eax + 0x8u, c.ecx);  // 0078AA04 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0078AA07 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0078AA09 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x24u);  // 0078AA0C mov edx, [esp+0x24]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0078AA10 mov dl, byte ptr [edx]
        W8(c.eax + 0x10u, uint8_t((c.edx & 0xFF)));  // 0078AA12 mov byte ptr [eax+0x10], dl
        goto loc_0078AA19;  // 0078AA15 jmp 0x0078AA19
    }
    c.eax = 0u;  // 0078AA17 xor eax, eax
loc_0078AA19:
    c.edx = R32(c.esp + 0x10u);  // 0078AA19 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0078AA1D push eax
    c.eax = R32(c.esp + 0x18u);  // 0078AA1E mov eax, [esp+0x18]
    Push(c, c.eax);  // 0078AA22 push eax
    c.eax = R32(c.esp + 0x14u);  // 0078AA23 mov eax, [esp+0x14]
    Push(c, c.edx);  // 0078AA27 push edx
    c.edx = R32(c.esp + 0x10u);  // 0078AA28 mov edx, [esp+0x10]
    Push(c, c.ecx);  // 0078AA2C push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0078AA2D mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0078AA31 push eax
    Push(c, c.ecx);  // 0078AA32 push ecx
    Push(c, c.edx);  // 0078AA33 push edx
    CallAt(c, R32(0x922170u), 0x0078AA3A);  // 0078AA34 call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 0078AA3A add esp, 0x1C
    return Ret(c);  // 0078AA3D ret
}

// BroLvl_buchholz_AllocBlock8 (0078AD10): calls Scr_Alloc (ret 0x08)
void BroLvl_buchholz_AllocBlock8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0078AD10 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0078AD14 push esi
    c.esi = c.eax + c.eax * 2;  // 0078AD15 lea esi, [eax+eax*2]
    c.esi = c.esi << 2u;  // 0078AD18 shl esi, 0x02
    Push(c, 0x4u);  // 0078AD1B push 0x04
    Push(c, c.esi);  // 0078AD1D push esi
    CallAt(c, 0x002FB3D0, 0x0078AD23);  // 0078AD1E call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0078AD23 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0078AD26 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0078AD2B mov ecx, eax
    if (ua == ub) goto loc_0078AD53;  // 0078AD2D jz 0x0078AD53
loc_0078AD30:
    if (c.ecx != 0) {  // 0078AD32 jz 0x0078AD4C
        W32(c.ecx, 0xFFFFFFFFu);  // 0078AD34 mov dword ptr [ecx], 0xFFFFFFFF
        c.esi = R32(0x922EB4u);  // 0078AD3A mov esi, [0x00922EB4]
        W32(c.ecx + 0x4u, c.esi);  // 0078AD40 mov [ecx+0x04], esi
        c.esi = R32(0x922EB4u);  // 0078AD43 mov esi, [0x00922EB4]
        W32(c.ecx + 0x8u, c.esi);  // 0078AD49 mov [ecx+0x08], esi
    }
    c.ecx = c.ecx + 0xCu;  // 0078AD4C add ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0078AD30;  // 0078AD51 jnz 0x0078AD30
loc_0078AD53:
    c.esi = Pop(c);  // 0078AD53 pop esi
    return Ret(c, 0x8);  // 0078AD54 ret 0x08
}

// BroLvl_buchholz_AllocBlock4 (0078AD60): calls Scr_Alloc (ret 0x04)
void BroLvl_buchholz_AllocBlock4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0078AD60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0078AD64 push esi
    c.esi = c.eax + c.eax * 2;  // 0078AD65 lea esi, [eax+eax*2]
    c.esi = c.esi << 2u;  // 0078AD68 shl esi, 0x02
    Push(c, 0x4u);  // 0078AD6B push 0x04
    Push(c, c.esi);  // 0078AD6D push esi
    CallAt(c, 0x002FB3D0, 0x0078AD73);  // 0078AD6E call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0078AD73 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0078AD76 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0078AD7B mov ecx, eax
    if (ua == ub) goto loc_0078ADA3;  // 0078AD7D jz 0x0078ADA3
loc_0078AD80:
    if (c.ecx != 0) {  // 0078AD82 jz 0x0078AD9C
        W32(c.ecx, 0xFFFFFFFFu);  // 0078AD84 mov dword ptr [ecx], 0xFFFFFFFF
        c.esi = R32(0x922EB4u);  // 0078AD8A mov esi, [0x00922EB4]
        W32(c.ecx + 0x4u, c.esi);  // 0078AD90 mov [ecx+0x04], esi
        c.esi = R32(0x922EB4u);  // 0078AD93 mov esi, [0x00922EB4]
        W32(c.ecx + 0x8u, c.esi);  // 0078AD99 mov [ecx+0x08], esi
    }
    c.ecx = c.ecx + 0xCu;  // 0078AD9C add ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0078AD80;  // 0078ADA1 jnz 0x0078AD80
loc_0078ADA3:
    c.esi = Pop(c);  // 0078ADA3 pop esi
    return Ret(c, 0x4);  // 0078ADA4 ret 0x04
}

// BroLvl_buchholz_AllocBlockA (0078AE40): calls Scr_Alloc
void BroLvl_buchholz_AllocBlockA(X86Context& c) {
    Push(c, 0x4u);  // 0078AE40 push 0x04
    Push(c, 0x40u);  // 0078AE42 push 0x40
    CallAt(c, 0x002FB3D0, 0x0078AE49);  // 0078AE44 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0078AE49 add esp, 0x08
    if (c.eax != 0) {  // 0078AE4E jz 0x0078AE52
        W32(c.eax, c.eax);  // 0078AE50 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0078AE52 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0078AE57 jz 0x0078AE5B
        W32(c.ecx, c.eax);  // 0078AE59 mov [ecx], eax
    }
    return Ret(c);  // 0078AE5B ret
}

// BroLvl_buchholz_AllocBlockB (0078AEA0): calls Scr_Alloc
void BroLvl_buchholz_AllocBlockB(X86Context& c) {
    Push(c, 0x4u);  // 0078AEA0 push 0x04
    Push(c, 0x68u);  // 0078AEA2 push 0x68
    CallAt(c, 0x002FB3D0, 0x0078AEA9);  // 0078AEA4 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0078AEA9 add esp, 0x08
    if (c.eax != 0) {  // 0078AEAE jz 0x0078AEB2
        W32(c.eax, c.eax);  // 0078AEB0 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0078AEB2 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0078AEB7 jz 0x0078AEBB
        W32(c.ecx, c.eax);  // 0078AEB9 mov [ecx], eax
    }
    return Ret(c);  // 0078AEBB ret
}

// BroLvl_buchholz_FreeBlocks (0078AF30): calls 0x78AD60, Scr_Free (ret 0x08)
void BroLvl_buchholz_FreeBlocks(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0078AF30 push esi
    c.esi = c.ecx;  // 0078AF31 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0078AF33 mov eax, [esi+0x04]
    Push(c, c.edi);  // 0078AF36 push edi
    c.edi = R32(c.esp + 0xCu);  // 0078AF37 mov edi, [esp+0x0C]
    if (c.edi > c.eax) goto loc_0078AF8B;  // 0078AF3D jnbe 0x0078AF8B
    c.eax = R32(c.esi + 0x8u);  // 0078AF3F mov eax, [esi+0x08]
    if (c.edi <= c.eax) goto loc_0078AFE9;  // 0078AF44 jbe 0x0078AFE9
    c.ecx = R32(c.esi);  // 0078AF4A mov ecx, [esi]
    c.eax = c.eax + c.eax * 2;  // 0078AF4C lea eax, [eax+eax*2]
    c.eax = c.ecx + c.eax * 4;  // 0078AF4F lea eax, [ecx+eax*4]
    c.edx = c.edi + c.edi * 2;  // 0078AF52 lea edx, [edi+edi*2]
    c.ecx = c.ecx + c.edx * 4;  // 0078AF55 lea ecx, [ecx+edx*4]
    if (c.eax == c.ecx) goto loc_0078AFE9;  // 0078AF5A jz 0x0078AFE9
loc_0078AF60:
    if (c.eax != 0) {  // 0078AF62 jz 0x0078AF7C
        W32(c.eax, 0xFFFFFFFFu);  // 0078AF64 mov dword ptr [eax], 0xFFFFFFFF
        c.edx = R32(0x922EB4u);  // 0078AF6A mov edx, [0x00922EB4]
        W32(c.eax + 0x4u, c.edx);  // 0078AF70 mov [eax+0x04], edx
        c.edx = R32(0x922EB4u);  // 0078AF73 mov edx, [0x00922EB4]
        W32(c.eax + 0x8u, c.edx);  // 0078AF79 mov [eax+0x08], edx
    }
    c.eax = c.eax + 0xCu;  // 0078AF7C add eax, 0x0C
    if (c.eax != c.ecx) goto loc_0078AF60;  // 0078AF81 jnz 0x0078AF60
    W32(c.esi + 0x8u, c.edi);  // 0078AF83 mov [esi+0x08], edi
    c.edi = Pop(c);  // 0078AF86 pop edi
    c.esi = Pop(c);  // 0078AF87 pop esi
    return Ret(c, 0x8);  // 0078AF88 ret 0x08
loc_0078AF8B:
    c.eax = R32(c.esp + 0x10u);  // 0078AF8B mov eax, [esp+0x10]
    Push(c, c.ebx);  // 0078AF8F push ebx
    Push(c, c.eax);  // 0078AF90 push eax
    c.ecx = c.esi;  // 0078AF91 mov ecx, esi
    CallAt(c, 0x0078AD60, 0x0078AF98);  // 0078AF93 call 0x0078AD60
    c.ebx = c.eax;  // 0078AF98 mov ebx, eax
    c.edx = 0u;  // 0078AF9A xor edx, edx
    W32(c.esp + 0x10u, c.ebx);  // 0078AF9C mov [esp+0x10], ebx
    c.eax = 0u;  // 0078AFA0 xor eax, eax
    Push(c, c.ebp);  // 0078AFA2 push ebp
loc_0078AFA3:
    c.ecx = R32(c.esi + 0x8u);  // 0078AFA3 mov ecx, [esi+0x08]
    if (c.ecx >= c.edi) c.ecx = c.edi;  // 0078AFA6 cmp ecx, edi; 0078AFA8 cmovnb ecx, edi
    if (c.edx < c.ecx) {  // 0078AFAD jnb 0x0078AFCF
        c.ecx = R32(c.esi);  // 0078AFAF mov ecx, [esi]
        c.ecx = c.ecx + c.eax;  // 0078AFB1 add ecx, eax
        c.ebp = R32(c.ecx);  // 0078AFB3 mov ebp, [ecx]
        c.ebx = c.ebx + c.eax;  // 0078AFB5 add ebx, eax
        W32(c.ebx, c.ebp);  // 0078AFB7 mov [ebx], ebp
        c.ebp = R32(c.ecx + 0x4u);  // 0078AFB9 mov ebp, [ecx+0x04]
        W32(c.ebx + 0x4u, c.ebp);  // 0078AFBC mov [ebx+0x04], ebp
        c.ecx = R32(c.ecx + 0x8u);  // 0078AFBF mov ecx, [ecx+0x08]
        W32(c.ebx + 0x8u, c.ecx);  // 0078AFC2 mov [ebx+0x08], ecx
        c.ebx = R32(c.esp + 0x14u);  // 0078AFC5 mov ebx, [esp+0x14]
        c.edx = c.edx + 1u;  // 0078AFC9 inc edx
        c.eax = c.eax + 0xCu;  // 0078AFCA add eax, 0x0C
        goto loc_0078AFA3;  // 0078AFCD jmp 0x0078AFA3
    }
    c.eax = R32(c.esi);  // 0078AFCF mov eax, [esi]
    ua = c.eax;
    c.ebp = Pop(c);  // 0078AFD3 pop ebp
    if (ua != 0) {  // 0078AFD4 jz 0x0078AFDF
        Push(c, c.eax);  // 0078AFD6 push eax
        CallAt(c, 0x002F5E10, 0x0078AFDC);  // 0078AFD7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078AFDC add esp, 0x04
    }
    c.edx = R32(c.esp + 0x14u);  // 0078AFDF mov edx, [esp+0x14]
    W32(c.esi, c.ebx);  // 0078AFE3 mov [esi], ebx
    W32(c.esi + 0x4u, c.edx);  // 0078AFE5 mov [esi+0x04], edx
    c.ebx = Pop(c);  // 0078AFE8 pop ebx
loc_0078AFE9:
    W32(c.esi + 0x8u, c.edi);  // 0078AFE9 mov [esi+0x08], edi
    c.edi = Pop(c);  // 0078AFEC pop edi
    c.esi = Pop(c);  // 0078AFED pop esi
    return Ret(c, 0x8);  // 0078AFEE ret 0x08
}

// AeThreadFunctor7_ent_arrent_hash_str_pathnode_ent_b_BUCHHOLZ_Ctor (0078B210): calls PtrVector_Assign_PROLOGUE_45C270; sets to 1 the byte +0x14 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (ret 0x20)
void AeThreadFunctor7_ent_arrent_hash_str_pathnode_ent_b_BUCHHOLZ_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078B210 push 0xFFFFFFFF
    Push(c, 0x369693u);  // 0078B212 push 0x369693
    c.eax = R32(c.fs_base);  // 0078B217 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B21D push eax
    W32(c.fs_base, c.esp);  // 0078B21E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078B225 push ecx
    Push(c, c.esi);  // 0078B226 push esi
    c.esi = c.ecx;  // 0078B227 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078B229 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0078B22D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0078B231 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0078B235 mov [esi+0x04], ecx
    W32(c.esi, 0x820BD0u);  // 0078B238 mov dword ptr [esi], 0x820BD0
    c.ecx = R32(c.edx);  // 0078B23E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0078B240 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0078B244 mov [esi+0x08], ecx
    c.eax = 0u;  // 0078B247 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0078B249 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0078B24C push edx
    W32(c.esp + 0x14u, c.eax);  // 0078B24D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0078B251 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0078B253 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0078B256 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0078B25E);  // 0078B259 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0078B25E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 0078B262 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0078B264 mov edx, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 0078B268 mov [esi+0x18], ecx
    Push(c, c.edx);  // 0078B26B push edx
    c.ecx = c.esi + 0x1Cu;  // 0078B26C lea ecx, [esi+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0078B26F mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0078B279);  // 0078B274 call 0x0011D5E0
    c.eax = R32(c.esp + 0x2Cu);  // 0078B279 mov eax, [esp+0x2C]
    c.ecx = R32(c.eax);  // 0078B27D mov ecx, [eax]
    c.edx = R32(c.esp + 0x30u);  // 0078B27F mov edx, [esp+0x30]
    W32(c.esi + 0x20u, c.ecx);  // 0078B283 mov [esi+0x20], ecx
    c.eax = R32(c.edx);  // 0078B286 mov eax, [edx]
    c.ecx = R32(c.esp + 0x34u);  // 0078B288 mov ecx, [esp+0x34]
    W32(c.esi + 0x24u, c.eax);  // 0078B28C mov [esi+0x24], eax
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0078B28F mov dl, byte ptr [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0078B291 mov ecx, [esp+0x08]
    W8(c.esi + 0x28u, uint8_t((c.edx & 0xFF)));  // 0078B295 mov byte ptr [esi+0x28], dl
    c.eax = c.esi;  // 0078B298 mov eax, esi
    c.esi = Pop(c);  // 0078B29A pop esi
    W32(c.fs_base, c.ecx);  // 0078B29B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078B2A2 add esp, 0x10
    return Ret(c, 0x20);  // 0078B2A5 ret 0x20
}

// AeThreadFunctor5_ent_arrent_str_ent_ent_BUCHHOLZ_Ctor (0078B2B0): calls PtrVector_Assign_PROLOGUE_45C270; sets to 1 the byte +0x14 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_arrent_str_ent_ent_BUCHHOLZ_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078B2B0 push 0xFFFFFFFF
    Push(c, 0x369693u);  // 0078B2B2 push 0x369693
    c.eax = R32(c.fs_base);  // 0078B2B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B2BD push eax
    W32(c.fs_base, c.esp);  // 0078B2BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078B2C5 push ecx
    Push(c, c.esi);  // 0078B2C6 push esi
    c.esi = c.ecx;  // 0078B2C7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078B2C9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0078B2CD mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0078B2D1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0078B2D5 mov [esi+0x04], ecx
    W32(c.esi, 0x820BDCu);  // 0078B2D8 mov dword ptr [esi], 0x820BDC
    c.ecx = R32(c.edx);  // 0078B2DE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0078B2E0 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0078B2E4 mov [esi+0x08], ecx
    c.eax = 0u;  // 0078B2E7 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0078B2E9 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0078B2EC push edx
    W32(c.esp + 0x14u, c.eax);  // 0078B2ED mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0078B2F1 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0078B2F3 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0078B2F6 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0078B2FE);  // 0078B2F9 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0078B2FE mov eax, [esp+0x24]
    Push(c, c.eax);  // 0078B302 push eax
    c.ecx = c.esi + 0x18u;  // 0078B303 lea ecx, [esi+0x18]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0078B306 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0078B310);  // 0078B30B call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 0078B310 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 0078B314 mov edx, [ecx]
    c.eax = R32(c.esp + 0x2Cu);  // 0078B316 mov eax, [esp+0x2C]
    W32(c.esi + 0x1Cu, c.edx);  // 0078B31A mov [esi+0x1C], edx
    c.ecx = R32(c.eax);  // 0078B31D mov ecx, [eax]
    W32(c.esi + 0x20u, c.ecx);  // 0078B31F mov [esi+0x20], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0078B322 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0078B326 mov eax, esi
    c.esi = Pop(c);  // 0078B328 pop esi
    W32(c.fs_base, c.ecx);  // 0078B329 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078B330 add esp, 0x10
    return Ret(c, 0x18);  // 0078B333 ret 0x18
}

// AeThreadFunctor7_ent_arrent_hash_str_pathnode_ent_b_BUCHHOLZ_Dtor (0078B360): calls Scr_Free; in an SEH frame, its script strings released
void AeThreadFunctor7_ent_arrent_hash_str_pathnode_ent_b_BUCHHOLZ_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078B360 push 0xFFFFFFFF
    Push(c, 0x369693u);  // 0078B362 push 0x369693
    c.eax = R32(c.fs_base);  // 0078B367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B36D push eax
    W32(c.fs_base, c.esp);  // 0078B36E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078B375 push ecx
    Push(c, c.esi);  // 0078B376 push esi
    c.esi = c.ecx;  // 0078B377 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078B379 mov [esp+0x04], esi
    c.ecx = c.esi + 0x1Cu;  // 0078B37D lea ecx, [esi+0x1C]
    W32(c.esp + 0x10u, 0x1u);  // 0078B380 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0078B38D);  // 0078B388 call 0x0011D640
    c.eax = R32(c.esi + 0xCu);  // 0078B38D mov eax, [esi+0x0C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0078B392 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0078B397 jz 0x0078B3A2
        Push(c, c.eax);  // 0078B399 push eax
        CallAt(c, 0x002F5E10, 0x0078B39F);  // 0078B39A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078B39F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0078B3A2 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0078B3A6 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0078B3AC pop esi
    W32(c.fs_base, c.ecx);  // 0078B3AD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078B3B4 add esp, 0x10
    return Ret(c);  // 0078B3B7 ret
}

// AeThreadFunctor7_ent_arrent_hash_str_pathnode_ent_b_BUCHHOLZ_Invoke (0078B440): calls PtrVector_Assign_PROLOGUE_45C270, a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor7_ent_arrent_hash_str_pathnode_ent_b_BUCHHOLZ_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078B440 push 0xFFFFFFFF
    Push(c, 0x3696A8u);  // 0078B442 push 0x3696A8
    c.eax = R32(c.fs_base);  // 0078B447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B44D push eax
    W32(c.fs_base, c.esp);  // 0078B44E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0078B455 sub esp, 0x08
    Push(c, c.esi);  // 0078B458 push esi
    c.esi = c.ecx;  // 0078B459 mov esi, ecx
    c.eax = 0u;  // 0078B45B xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x28u)));  // 0078B45D mov al, byte ptr [esi+0x28]
    Push(c, c.eax);  // 0078B460 push eax
    Push(c, c.ecx);  // 0078B461 push ecx
    c.ecx = R32(c.esi + 0x24u);  // 0078B462 mov ecx, [esi+0x24]
    c.eax = c.esp;  // 0078B465 mov eax, esp
    W32(c.eax, c.ecx);  // 0078B467 mov [eax], ecx
    c.edx = R32(c.esi + 0x20u);  // 0078B469 mov edx, [esi+0x20]
    W32(c.esp + 0xCu, c.esp);  // 0078B46C mov [esp+0x0C], esp
    Push(c, c.edx);  // 0078B470 push edx
    Push(c, c.ecx);  // 0078B471 push ecx
    c.eax = c.esi + 0x1Cu;  // 0078B472 lea eax, [esi+0x1C]
    c.ecx = c.esp;  // 0078B475 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0078B477 mov [esp+0x14], esp
    Push(c, c.eax);  // 0078B47B push eax
    CallAt(c, 0x0011D5E0, 0x0078B481);  // 0078B47C call 0x0011D5E0
    c.ecx = R32(c.esi + 0x18u);  // 0078B481 mov ecx, [esi+0x18]
    Push(c, c.ecx);  // 0078B484 push ecx
    c.esp = c.esp - 0xCu;  // 0078B485 sub esp, 0x0C
    c.eax = 0u;  // 0078B488 xor eax, eax
    c.ecx = c.esp;  // 0078B48A mov ecx, esp
    c.edx = c.esi + 0xCu;  // 0078B48C lea edx, [esi+0x0C]
    W32(c.esp + 0x28u, c.esp);  // 0078B48F mov [esp+0x28], esp
    Push(c, c.edx);  // 0078B493 push edx
    W32(c.esp + 0x38u, c.eax);  // 0078B494 mov [esp+0x38], eax
    W32(c.ecx, c.eax);  // 0078B498 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0078B49A mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0078B49D mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0078B4A5);  // 0078B4A0 call 0x0045C270
    Push(c, c.ecx);  // 0078B4A5 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0078B4A6 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0078B4A9 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0078B4AB mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0078B4AF mov [eax], ecx
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0078B4B1 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0078B4BC);  // 0078B4B9 call [esi+0x04]
    c.ecx = R32(c.esp + 0x30u);  // 0078B4BC mov ecx, [esp+0x30]
    c.esp = c.esp + 0x24u;  // 0078B4C0 add esp, 0x24
    W32(c.fs_base, c.ecx);  // 0078B4C3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078B4CA pop esi
    c.esp = c.esp + 0x14u;  // 0078B4CB add esp, 0x14
    return Ret(c);  // 0078B4CE ret
}

// AeThreadFunctor5_ent_arrent_str_ent_ent_BUCHHOLZ_Invoke (0078B4D0): calls PtrVector_Assign_PROLOGUE_45C270, a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor5_ent_arrent_str_ent_ent_BUCHHOLZ_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078B4D0 push 0xFFFFFFFF
    Push(c, 0x3696A8u);  // 0078B4D2 push 0x3696A8
    c.eax = R32(c.fs_base);  // 0078B4D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B4DD push eax
    W32(c.fs_base, c.esp);  // 0078B4DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0078B4E5 sub esp, 0x08
    Push(c, c.esi);  // 0078B4E8 push esi
    Push(c, c.ecx);  // 0078B4E9 push ecx
    c.esi = c.ecx;  // 0078B4EA mov esi, ecx
    c.ecx = R32(c.esi + 0x20u);  // 0078B4EC mov ecx, [esi+0x20]
    c.eax = c.esp;  // 0078B4EF mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0078B4F1 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0078B4F5 push ecx
    W32(c.eax, c.ecx);  // 0078B4F6 mov [eax], ecx
    c.edx = R32(c.esi + 0x1Cu);  // 0078B4F8 mov edx, [esi+0x1C]
    c.eax = c.esp;  // 0078B4FB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0078B4FD mov [esp+0x0C], esp
    Push(c, c.ecx);  // 0078B501 push ecx
    W32(c.eax, c.edx);  // 0078B502 mov [eax], edx
    c.eax = c.esi + 0x18u;  // 0078B504 lea eax, [esi+0x18]
    c.ecx = c.esp;  // 0078B507 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0078B509 mov [esp+0x10], esp
    Push(c, c.eax);  // 0078B50D push eax
    CallAt(c, 0x0011D5E0, 0x0078B513);  // 0078B50E call 0x0011D5E0
    c.esp = c.esp - 0xCu;  // 0078B513 sub esp, 0x0C
    c.eax = 0u;  // 0078B516 xor eax, eax
    c.ecx = c.esp;  // 0078B518 mov ecx, esp
    c.edx = c.esi + 0xCu;  // 0078B51A lea edx, [esi+0x0C]
    W32(c.esp + 0x20u, c.esp);  // 0078B51D mov [esp+0x20], esp
    Push(c, c.edx);  // 0078B521 push edx
    W32(c.esp + 0x30u, c.eax);  // 0078B522 mov [esp+0x30], eax
    W32(c.ecx, c.eax);  // 0078B526 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0078B528 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0078B52B mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0078B533);  // 0078B52E call 0x0045C270
    Push(c, c.ecx);  // 0078B533 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0078B534 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0078B537 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0078B539 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0078B53D mov [eax], ecx
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0078B53F mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0078B54A);  // 0078B547 call [esi+0x04]
    c.ecx = R32(c.esp + 0x28u);  // 0078B54A mov ecx, [esp+0x28]
    c.esp = c.esp + 0x1Cu;  // 0078B54E add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 0078B551 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078B558 pop esi
    c.esp = c.esp + 0x14u;  // 0078B559 add esp, 0x14
    return Ret(c);  // 0078B55C ret
}

// BroLvl_buchholz_HashMapDeleteA (0078C000): calls Scr_Free, HashMap_Dtor_BUCHHOLZ; in an SEH frame, its script strings released
void BroLvl_buchholz_HashMapDeleteA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078C000 push 0xFFFFFFFF
    Push(c, 0x369978u);  // 0078C002 push 0x369978
    c.eax = R32(c.fs_base);  // 0078C007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C00D push eax
    W32(c.fs_base, c.esp);  // 0078C00E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078C015 push ecx
    Push(c, c.esi);  // 0078C016 push esi
    c.esi = c.ecx;  // 0078C017 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078C019 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0x28u);  // 0078C01D mov eax, [esi+0x28]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0078C022 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0078C02A jz 0x0078C035
        Push(c, c.eax);  // 0078C02C push eax
        CallAt(c, 0x002F5E10, 0x0078C032);  // 0078C02D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078C032 add esp, 0x04
    }
    c.ecx = c.esi;  // 0078C035 mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0078C037 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0078B9D0, 0x0078C044);  // 0078C03F call 0x0078B9D0
    c.ecx = R32(c.esp + 0x8u);  // 0078C044 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0078C048 pop esi
    W32(c.fs_base, c.ecx);  // 0078C049 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078C050 add esp, 0x10
    return Ret(c);  // 0078C053 ret
}

// BroLvl_buchholz_HashMapDeleteB (0078C060): calls HashMap_Dtor_BUCHHOLZ (2 times); in an SEH frame, its script strings released
void BroLvl_buchholz_HashMapDeleteB(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078C060 push 0xFFFFFFFF
    Push(c, 0x3697BBu);  // 0078C062 push 0x3697BB
    c.eax = R32(c.fs_base);  // 0078C067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C06D push eax
    W32(c.fs_base, c.esp);  // 0078C06E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078C075 push ecx
    Push(c, c.esi);  // 0078C076 push esi
    c.esi = c.ecx;  // 0078C077 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078C079 mov [esp+0x04], esi
    c.ecx = c.esi + 0x34u;  // 0078C07D lea ecx, [esi+0x34]
    W32(c.esp + 0x10u, 0x0u);  // 0078C080 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0078B9D0, 0x0078C08D);  // 0078C088 call 0x0078B9D0
    c.ecx = c.esi + 0xCu;  // 0078C08D lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0078C090 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0078B9D0, 0x0078C09D);  // 0078C098 call 0x0078B9D0
    c.ecx = R32(c.esp + 0x8u);  // 0078C09D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0078C0A1 pop esi
    W32(c.fs_base, c.ecx);  // 0078C0A2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078C0A9 add esp, 0x10
    return Ret(c);  // 0078C0AC ret
}

// BroLvl_buchholz_HashMapFindAssignString (0078D350): calls HashMap_Find_BUCHHOLZ, DynArray_AssignString_KASSPASS, HashMap_Insert_BUCHHOLZ_2, Scr_Free; sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (ret 0x04)
void BroLvl_buchholz_HashMapFindAssignString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0078D350 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0078D356 push 0xFFFFFFFF
    Push(c, 0x369960u);  // 0078D358 push 0x369960
    Push(c, c.eax);  // 0078D35D push eax
    W32(c.fs_base, c.esp);  // 0078D35E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0078D365 sub esp, 0x24
    Push(c, c.esi);  // 0078D368 push esi
    Push(c, c.edi);  // 0078D369 push edi
    c.edi = R32(c.esp + 0x3Cu);  // 0078D36A mov edi, [esp+0x3C]
    Push(c, c.edi);  // 0078D36E push edi
    c.eax = c.esp + 0x40u;  // 0078D36F lea eax, [esp+0x40]
    Push(c, c.eax);  // 0078D373 push eax
    c.esi = c.ecx;  // 0078D374 mov esi, ecx
    CallAt(c, 0x0078B600, 0x0078D37B);  // 0078D376 call 0x0078B600
    c.eax = R32(c.esi + 0x8u);  // 0078D37B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x3Cu);  // 0078D37E mov ecx, [esp+0x3C]
    if (c.ecx != c.eax) goto loc_0078D41F;  // 0078D384 jnz 0x0078D41F
    Push(c, c.ebx);  // 0078D38A push ebx
    c.ebx = 0u;  // 0078D38B xor ebx, ebx
    Push(c, c.ebp);  // 0078D38D push ebp
    W32(c.esp + 0x18u, c.ebx);  // 0078D38E mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0078D392 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0078D396 mov [esp+0x20], ebx
    c.ecx = R32(c.edi);  // 0078D39A mov ecx, [edi]
    c.edx = c.esp + 0x18u;  // 0078D39C lea edx, [esp+0x18]
    W32(c.esp + 0x24u, c.ecx);  // 0078D3A0 mov [esp+0x24], ecx
    Push(c, c.edx);  // 0078D3A4 push edx
    c.ecx = c.esp + 0x2Cu;  // 0078D3A5 lea ecx, [esp+0x2C]
    W32(c.esp + 0x40u, c.ebx);  // 0078D3A9 mov [esp+0x40], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0078D3AD mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0078D3B1 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 0078D3B5 mov [esp+0x34], ebx
    CallAt(c, 0x0052D4A0, 0x0078D3BE);  // 0078D3B9 call 0x0052D4A0
    c.eax = c.esp + 0x24u;  // 0078D3BE lea eax, [esp+0x24]
    Push(c, c.eax);  // 0078D3C2 push eax
    c.ecx = c.esp + 0x14u;  // 0078D3C3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0078D3C7 push ecx
    c.ecx = c.esi;  // 0078D3C8 mov ecx, esi
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0078D3CA mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0078CDF0, 0x0078D3D4);  // 0078D3CF call 0x0078CDF0
    c.edi = R32(c.esp + 0x28u);  // 0078D3D4 mov edi, [esp+0x28]
    ua = c.edi; ub = c.ebx;
    c.ebp = R32(c.eax);  // 0078D3DA mov ebp, [eax]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0078D3DC mov byte ptr [esp+0x3C], bl
    if (ua == ub) goto loc_0078D407;  // 0078D3E0 jz 0x0078D407
    c.edx = R32(c.esp + 0x30u);  // 0078D3E2 mov edx, [esp+0x30]
    c.ebx = c.edi + c.edx * 4;  // 0078D3E6 lea ebx, [edi+edx*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 0078D3EB mov esi, edi
    if (ua == ub) goto loc_0078D3FE;  // 0078D3ED jz 0x0078D3FE
loc_0078D3F0:
    c.ecx = c.esi;  // 0078D3F0 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0078D3F7);  // 0078D3F2 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0078D3F7 add esi, 0x04
    if (c.esi != c.ebx) goto loc_0078D3F0;  // 0078D3FC jnz 0x0078D3F0
loc_0078D3FE:
    Push(c, c.edi);  // 0078D3FE push edi
    CallAt(c, 0x002F5E10, 0x0078D404);  // 0078D3FF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078D404 add esp, 0x04
loc_0078D407:
    c.eax = c.ebp + 0xCu;  // 0078D407 lea eax, [ebp+0x0C]
    c.ebp = Pop(c);  // 0078D40A pop ebp
    c.ebx = Pop(c);  // 0078D40B pop ebx
    c.edi = Pop(c);  // 0078D40C pop edi
    c.esi = Pop(c);  // 0078D40D pop esi
    c.ecx = R32(c.esp + 0x24u);  // 0078D40E mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 0078D412 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 0078D419 add esp, 0x30
    return Ret(c, 0x4);  // 0078D41C ret 0x04
loc_0078D41F:
    c.eax = c.ecx + 0xCu;  // 0078D41F lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0078D422 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0078D426 pop edi
    c.esi = Pop(c);  // 0078D427 pop esi
    W32(c.fs_base, c.ecx);  // 0078D428 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 0078D42F add esp, 0x30
    return Ret(c, 0x4);  // 0078D432 ret 0x04
}

// BroLvl_buchholz_HashMapCopyCtorA (0078D490): calls HashMap_CopyCtor_BUCHHOLZ_78CB30, HashMap_CopyCtor_BUCHHOLZ; in an SEH frame, its script strings released (ret 0x04)
void BroLvl_buchholz_HashMapCopyCtorA(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078D490 push 0xFFFFFFFF
    Push(c, 0x3697BBu);  // 0078D492 push 0x3697BB
    c.eax = R32(c.fs_base);  // 0078D497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078D49D push eax
    W32(c.fs_base, c.esp);  // 0078D49E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078D4A5 push ecx
    Push(c, c.esi);  // 0078D4A6 push esi
    c.esi = c.ecx;  // 0078D4A7 mov esi, ecx
    Push(c, c.edi);  // 0078D4A9 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0078D4AA mov edi, [esp+0x1C]
    c.eax = R32(c.edi);  // 0078D4AE mov eax, [edi]
    W32(c.esi, c.eax);  // 0078D4B0 mov [esi], eax
    c.ecx = R32(c.edi + 0x4u);  // 0078D4B2 mov ecx, [edi+0x04]
    W32(c.esi + 0x4u, c.ecx);  // 0078D4B5 mov [esi+0x04], ecx
    c.edx = R32(c.edi + 0x8u);  // 0078D4B8 mov edx, [edi+0x08]
    c.eax = c.edi + 0xCu;  // 0078D4BB lea eax, [edi+0x0C]
    c.ecx = c.esi + 0xCu;  // 0078D4BE lea ecx, [esi+0x0C]
    Push(c, c.eax);  // 0078D4C1 push eax
    W32(c.esp + 0xCu, c.esi);  // 0078D4C2 mov [esp+0x0C], esi
    W32(c.esi + 0x8u, c.edx);  // 0078D4C6 mov [esi+0x08], edx
    CallAt(c, 0x0078CB30, 0x0078D4CE);  // 0078D4C9 call 0x0078CB30
    c.edi = c.edi + 0x34u;  // 0078D4CE add edi, 0x34
    Push(c, c.edi);  // 0078D4D1 push edi
    c.ecx = c.esi + 0x34u;  // 0078D4D2 lea ecx, [esi+0x34]
    W32(c.esp + 0x18u, 0x0u);  // 0078D4D5 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0078C9B0, 0x0078D4E2);  // 0078D4DD call 0x0078C9B0
    c.ecx = R32(c.esp + 0xCu);  // 0078D4E2 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0078D4E6 pop edi
    c.eax = c.esi;  // 0078D4E7 mov eax, esi
    c.esi = Pop(c);  // 0078D4E9 pop esi
    W32(c.fs_base, c.ecx);  // 0078D4EA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078D4F1 add esp, 0x10
    return Ret(c, 0x4);  // 0078D4F4 ret 0x04
}

// BroLvl_buchholz_HashMapCopyCtorB (0078D5C0): calls HashMap_CopyCtor_BUCHHOLZ_78CB30, Vec3Vector_Assign_BUCHHOLZ; in an SEH frame, its script strings released (ret 0x04)
void BroLvl_buchholz_HashMapCopyCtorB(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078D5C0 push 0xFFFFFFFF
    Push(c, 0x369978u);  // 0078D5C2 push 0x369978
    c.eax = R32(c.fs_base);  // 0078D5C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078D5CD push eax
    W32(c.fs_base, c.esp);  // 0078D5CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078D5D5 push ecx
    Push(c, c.esi);  // 0078D5D6 push esi
    Push(c, c.edi);  // 0078D5D7 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0078D5D8 mov edi, [esp+0x1C]
    c.esi = c.ecx;  // 0078D5DC mov esi, ecx
    Push(c, c.edi);  // 0078D5DE push edi
    W32(c.esp + 0xCu, c.esi);  // 0078D5DF mov [esp+0x0C], esi
    CallAt(c, 0x0078CB30, 0x0078D5E8);  // 0078D5E3 call 0x0078CB30
    c.eax = 0u;  // 0078D5E8 xor eax, eax
    c.ecx = c.esi + 0x28u;  // 0078D5EA lea ecx, [esi+0x28]
    c.edi = c.edi + 0x28u;  // 0078D5ED add edi, 0x28
    Push(c, c.edi);  // 0078D5F0 push edi
    W32(c.esp + 0x18u, c.eax);  // 0078D5F1 mov [esp+0x18], eax
    W32(c.ecx, c.eax);  // 0078D5F5 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0078D5F7 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0078D5FA mov [ecx+0x08], eax
    CallAt(c, 0x0078B0A0, 0x0078D602);  // 0078D5FD call 0x0078B0A0
    c.ecx = R32(c.esp + 0xCu);  // 0078D602 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0078D606 pop edi
    c.eax = c.esi;  // 0078D607 mov eax, esi
    c.esi = Pop(c);  // 0078D609 pop esi
    W32(c.fs_base, c.ecx);  // 0078D60A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078D611 add esp, 0x10
    return Ret(c, 0x4);  // 0078D614 ret 0x04
}

// BroLvl_buchholz_HashMapCloneA (0078D7A0): calls Scr_Alloc, 0x78D490; in an SEH frame, its script strings released (ret 0x0C)
void BroLvl_buchholz_HashMapCloneA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0078D7A0 push ebp
    c.ebp = c.esp;  // 0078D7A1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078D7A3 push 0xFFFFFFFF
    Push(c, 0x3699E1u);  // 0078D7A5 push 0x3699E1
    c.eax = R32(c.fs_base);  // 0078D7AA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078D7B0 push eax
    W32(c.fs_base, c.esp);  // 0078D7B1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0078D7B8 sub esp, 0x0C
    Push(c, c.ebx);  // 0078D7BB push ebx
    Push(c, c.esi);  // 0078D7BC push esi
    Push(c, c.edi);  // 0078D7BD push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078D7BE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0078D7C1 push 0x04
    Push(c, 0x68u);  // 0078D7C3 push 0x68
    CallAt(c, 0x002FB3D0, 0x0078D7CA);  // 0078D7C5 call 0x002FB3D0
    c.esi = c.eax;  // 0078D7CA mov esi, eax
    c.esp = c.esp + 0x8u;  // 0078D7CC add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0078D7CF mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0078D7D2 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 0078D7D9 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0078D7DE mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 0078D7E2 jz 0x0078D803
        c.eax = R32(c.ebp + 0x8u);  // 0078D7E4 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0078D7E7 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0078D7EA mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0078D7EC mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0078D7EF mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 0078D7F2 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0078D7F4 add eax, 0x04
        Push(c, c.eax);  // 0078D7F7 push eax
        c.ecx = c.esi + 0xCu;  // 0078D7F8 lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.edx);  // 0078D7FB mov [esi+0x08], edx
        CallAt(c, 0x0078D490, 0x0078D803);  // 0078D7FE call 0x0078D490
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0078D803 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078D806 pop edi
    c.eax = c.esi;  // 0078D807 mov eax, esi
    c.esi = Pop(c);  // 0078D809 pop esi
    W32(c.fs_base, c.ecx);  // 0078D80A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078D811 pop ebx
    c.esp = c.ebp;  // 0078D812 mov esp, ebp
    c.ebp = Pop(c);  // 0078D814 pop ebp
    return Ret(c, 0xC);  // 0078D815 ret 0x0C
}

// BroLvl_buchholz_HashMapCloneB (0078DB00): calls Scr_Alloc, 0x78D5C0; in an SEH frame, its script strings released (ret 0x0C)
void BroLvl_buchholz_HashMapCloneB(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0078DB00 push ebp
    c.ebp = c.esp;  // 0078DB01 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078DB03 push 0xFFFFFFFF
    Push(c, 0x369A61u);  // 0078DB05 push 0x369A61
    c.eax = R32(c.fs_base);  // 0078DB0A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078DB10 push eax
    W32(c.fs_base, c.esp);  // 0078DB11 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0078DB18 sub esp, 0x0C
    Push(c, c.ebx);  // 0078DB1B push ebx
    Push(c, c.esi);  // 0078DB1C push esi
    Push(c, c.edi);  // 0078DB1D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078DB1E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0078DB21 push 0x04
    Push(c, 0x40u);  // 0078DB23 push 0x40
    CallAt(c, 0x002FB3D0, 0x0078DB2A);  // 0078DB25 call 0x002FB3D0
    c.esi = c.eax;  // 0078DB2A mov esi, eax
    c.esp = c.esp + 0x8u;  // 0078DB2C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0078DB2F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0078DB32 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 0078DB39 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0078DB3E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 0078DB42 jz 0x0078DB63
        c.eax = R32(c.ebp + 0x8u);  // 0078DB44 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0078DB47 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0078DB4A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0078DB4C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0078DB4F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 0078DB52 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0078DB54 add eax, 0x04
        Push(c, c.eax);  // 0078DB57 push eax
        c.ecx = c.esi + 0xCu;  // 0078DB58 lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.edx);  // 0078DB5B mov [esi+0x08], edx
        CallAt(c, 0x0078D5C0, 0x0078DB63);  // 0078DB5E call 0x0078D5C0
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0078DB63 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078DB66 pop edi
    c.eax = c.esi;  // 0078DB67 mov eax, esi
    c.esi = Pop(c);  // 0078DB69 pop esi
    W32(c.fs_base, c.ecx);  // 0078DB6A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078DB71 pop ebx
    c.esp = c.ebp;  // 0078DB72 mov esp, ebp
    c.ebp = Pop(c);  // 0078DB74 pop ebp
    return Ret(c, 0xC);  // 0078DB75 ret 0x0C
}

// BroLvl_buchholz_HashMapFindRecord (0078E420): calls HashMap_Find_BUCHHOLZ, ScrRecord_Construct, 0x78D490, HashMap_Insert_BUCHHOLZ_5, 0x78C060 (2 times); sets to 1 the byte +0xDC of an object it holds (the level object for a notify); in an SEH frame, its script strings released (ret 0x04)
void BroLvl_buchholz_HashMapFindRecord(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0078E420 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0078E426 push 0xFFFFFFFF
    Push(c, 0x369AC3u);  // 0078E428 push 0x369AC3
    Push(c, c.eax);  // 0078E42D push eax
    W32(c.fs_base, c.esp);  // 0078E42E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xC4u;  // 0078E435 sub esp, 0xC4
    Push(c, c.esi);  // 0078E43B push esi
    Push(c, c.edi);  // 0078E43C push edi
    c.edi = R32(c.esp + 0xDCu);  // 0078E43D mov edi, [esp+0xDC]
    Push(c, c.edi);  // 0078E444 push edi
    c.eax = c.esp + 0xCu;  // 0078E445 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0078E449 push eax
    c.esi = c.ecx;  // 0078E44A mov esi, ecx
    CallAt(c, 0x0078B600, 0x0078E451);  // 0078E44C call 0x0078B600
    c.eax = R32(c.esi + 0x8u);  // 0078E451 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x8u);  // 0078E454 mov ecx, [esp+0x08]
    if (c.ecx == c.eax) {  // 0078E45A jnz 0x0078E4C5
        c.ecx = c.esp + 0x70u;  // 0078E45C lea ecx, [esp+0x70]
        CallAt(c, 0x0011D2D0, 0x0078E465);  // 0078E460 call 0x0011D2D0
        c.ecx = R32(c.edi);  // 0078E465 mov ecx, [edi]
        W32(c.esp + 0x10u, c.ecx);  // 0078E467 mov [esp+0x10], ecx
        Push(c, c.eax);  // 0078E46B push eax
        c.ecx = c.esp + 0x18u;  // 0078E46C lea ecx, [esp+0x18]
        W32(c.esp + 0xD8u, 0x0u);  // 0078E470 mov dword ptr [esp+0xD8], 0x00
        CallAt(c, 0x0078D490, 0x0078E480);  // 0078E47B call 0x0078D490
        c.edx = c.esp + 0x10u;  // 0078E480 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0078E484 push edx
        c.eax = c.esp + 0xCu;  // 0078E485 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0078E489 push eax
        c.ecx = c.esi;  // 0078E48A mov ecx, esi
        W8(c.esp + 0xDCu, uint8_t(0x1u));  // 0078E48C mov byte ptr [esp+0xDC], 0x01
        CallAt(c, 0x0078E030, 0x0078E499);  // 0078E494 call 0x0078E030
        c.esi = R32(c.eax);  // 0078E499 mov esi, [eax]
        c.ecx = c.esp + 0x14u;  // 0078E49B lea ecx, [esp+0x14]
        W8(c.esp + 0xD4u, uint8_t(0x0u));  // 0078E49F mov byte ptr [esp+0xD4], 0x00
        CallAt(c, 0x0078C060, 0x0078E4AC);  // 0078E4A7 call 0x0078C060
        c.ecx = c.esp + 0x70u;  // 0078E4AC lea ecx, [esp+0x70]
        W32(c.esp + 0xD4u, 0xFFFFFFFFu);  // 0078E4B0 mov dword ptr [esp+0xD4], 0xFFFFFFFF
        CallAt(c, 0x0078C060, 0x0078E4C0);  // 0078E4BB call 0x0078C060
        c.eax = c.esi + 0xCu;  // 0078E4C0 lea eax, [esi+0x0C]
        goto loc_0078E4C8;  // 0078E4C3 jmp 0x0078E4C8
    }
    c.eax = c.ecx + 0xCu;  // 0078E4C5 lea eax, [ecx+0x0C]
loc_0078E4C8:
    c.ecx = R32(c.esp + 0xCCu);  // 0078E4C8 mov ecx, [esp+0xCC]
    c.edi = Pop(c);  // 0078E4CF pop edi
    c.esi = Pop(c);  // 0078E4D0 pop esi
    W32(c.fs_base, c.ecx);  // 0078E4D1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xD0u;  // 0078E4D8 add esp, 0xD0
    return Ret(c, 0x4);  // 0078E4DE ret 0x04
}

// BroLvl_buchholz_HashMapFindOrCtor (0078ECC0): calls HashMap_Find_BUCHHOLZ, HashMap_Ctor_BUCHHOLZ, 0x78D5C0, HashMap_Insert_BUCHHOLZ_6, 0x78C000 (2 times); sets to 1 the byte +0x94 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (ret 0x04)
void BroLvl_buchholz_HashMapFindOrCtor(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0078ECC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0078ECC6 push 0xFFFFFFFF
    Push(c, 0x369AE0u);  // 0078ECC8 push 0x369AE0
    Push(c, c.eax);  // 0078ECCD push eax
    W32(c.fs_base, c.esp);  // 0078ECCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x78u;  // 0078ECD5 sub esp, 0x78
    Push(c, c.esi);  // 0078ECD8 push esi
    Push(c, c.edi);  // 0078ECD9 push edi
    c.edi = R32(c.esp + 0x90u);  // 0078ECDA mov edi, [esp+0x90]
    Push(c, c.edi);  // 0078ECE1 push edi
    c.eax = c.esp + 0x10u;  // 0078ECE2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0078ECE6 push eax
    c.esi = c.ecx;  // 0078ECE7 mov esi, ecx
    CallAt(c, 0x0078B600, 0x0078ECEE);  // 0078ECE9 call 0x0078B600
    c.eax = R32(c.esi + 0x8u);  // 0078ECEE mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 0078ECF1 mov ecx, [esp+0x0C]
    if (c.ecx == c.eax) {  // 0078ECF7 jnz 0x0078ED7F
        Push(c, c.ebx);  // 0078ECFD push ebx
        c.ecx = c.esp + 0xFu;  // 0078ECFE lea ecx, [esp+0x0F]
        Push(c, c.ecx);  // 0078ED02 push ecx
        c.edx = c.esp + 0x13u;  // 0078ED03 lea edx, [esp+0x13]
        Push(c, c.edx);  // 0078ED07 push edx
        c.ecx = c.esp + 0x20u;  // 0078ED08 lea ecx, [esp+0x20]
        CallAt(c, 0x0078C6A0, 0x0078ED11);  // 0078ED0C call 0x0078C6A0
        c.ebx = 0u;  // 0078ED11 xor ebx, ebx
        W32(c.esp + 0x40u, c.ebx);  // 0078ED13 mov [esp+0x40], ebx
        W32(c.esp + 0x44u, c.ebx);  // 0078ED17 mov [esp+0x44], ebx
        W32(c.esp + 0x48u, c.ebx);  // 0078ED1B mov [esp+0x48], ebx
        c.eax = R32(c.edi);  // 0078ED1F mov eax, [edi]
        c.ecx = c.esp + 0x18u;  // 0078ED21 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0078ED25 push ecx
        c.ecx = c.esp + 0x54u;  // 0078ED26 lea ecx, [esp+0x54]
        W32(c.esp + 0x90u, c.ebx);  // 0078ED2A mov [esp+0x90], ebx
        W32(c.esp + 0x50u, c.eax);  // 0078ED31 mov [esp+0x50], eax
        CallAt(c, 0x0078D5C0, 0x0078ED3A);  // 0078ED35 call 0x0078D5C0
        c.edx = c.esp + 0x4Cu;  // 0078ED3A lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0078ED3E push edx
        c.eax = c.esp + 0x14u;  // 0078ED3F lea eax, [esp+0x14]
        Push(c, c.eax);  // 0078ED43 push eax
        c.ecx = c.esi;  // 0078ED44 mov ecx, esi
        W8(c.esp + 0x94u, uint8_t(0x1u));  // 0078ED46 mov byte ptr [esp+0x94], 0x01
        CallAt(c, 0x0078E4F0, 0x0078ED53);  // 0078ED4E call 0x0078E4F0
        c.esi = R32(c.eax);  // 0078ED53 mov esi, [eax]
        c.ecx = c.esp + 0x50u;  // 0078ED55 lea ecx, [esp+0x50]
        W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0078ED59 mov byte ptr [esp+0x8C], bl
        CallAt(c, 0x0078C000, 0x0078ED65);  // 0078ED60 call 0x0078C000
        c.ecx = c.esp + 0x18u;  // 0078ED65 lea ecx, [esp+0x18]
        W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 0078ED69 mov dword ptr [esp+0x8C], 0xFFFFFFFF
        CallAt(c, 0x0078C000, 0x0078ED79);  // 0078ED74 call 0x0078C000
        c.eax = c.esi + 0xCu;  // 0078ED79 lea eax, [esi+0x0C]
        c.ebx = Pop(c);  // 0078ED7C pop ebx
        goto loc_0078ED82;  // 0078ED7D jmp 0x0078ED82
    }
    c.eax = c.ecx + 0xCu;  // 0078ED7F lea eax, [ecx+0x0C]
loc_0078ED82:
    c.ecx = R32(c.esp + 0x80u);  // 0078ED82 mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 0078ED89 pop edi
    c.esi = Pop(c);  // 0078ED8A pop esi
    W32(c.fs_base, c.ecx);  // 0078ED8B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x84u;  // 0078ED92 add esp, 0x84
    return Ret(c, 0x4);  // 0078ED98 ret 0x04
}

// BroLvl_buchholz_Level_Ctor (0078F5E0): calls util_wad_Level_Ctor_PROLOGUE, HashMap_Ctor_BUCHHOLZ_78DA00, HashMap_Ctor_BUCHHOLZ_78C8B0, HashMap_Ctor_PROLOGUE_28, HashMap_Ctor_BUCHHOLZ_78C930, HashMap_Ctor_BUCHHOLZ_78DA80, HashMap_Ctor_BUCHHOLZ_78D980; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_Level_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078F5E0 push 0xFFFFFFFF
    Push(c, 0x369BACu);  // 0078F5E2 push 0x369BAC
    c.eax = R32(c.fs_base);  // 0078F5E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078F5ED push eax
    W32(c.fs_base, c.esp);  // 0078F5EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0078F5F5 sub esp, 0x08
    Push(c, c.esi);  // 0078F5F8 push esi
    c.esi = c.ecx;  // 0078F5F9 mov esi, ecx
    Push(c, c.edi);  // 0078F5FB push edi
    W32(c.esp + 0xCu, c.esi);  // 0078F5FC mov [esp+0x0C], esi
    CallAt(c, 0x00465BD0, 0x0078F605);  // 0078F600 call 0x00465BD0
    c.eax = c.esp + 0xBu;  // 0078F605 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 0078F609 push eax
    c.edx = c.esp + 0xFu;  // 0078F60A lea edx, [esp+0x0F]
    c.edi = 0u;  // 0078F60E xor edi, edi
    c.ecx = c.esi + 0x840u;  // 0078F610 lea ecx, [esi+0x840]
    Push(c, c.edx);  // 0078F616 push edx
    W32(c.esp + 0x20u, c.edi);  // 0078F617 mov [esp+0x20], edi
    W32(c.esi, 0x821F34u);  // 0078F61B mov dword ptr [esi], 0x821F34
    CallAt(c, 0x0078DA00, 0x0078F626);  // 0078F621 call 0x0078DA00
    W32(c.esi + 0x868u, c.edi);  // 0078F626 mov [esi+0x868], edi
    c.eax = R32(0x922EC0u);  // 0078F62C mov eax, [0x00922EC0]
    W32(c.esi + 0x86Cu, c.eax);  // 0078F631 mov [esi+0x86C], eax
    c.edx = c.esp + 0xBu;  // 0078F637 lea edx, [esp+0x0B]
    W32(c.esi + 0x870u, c.edi);  // 0078F63B mov [esi+0x870], edi
    Push(c, c.edx);  // 0078F641 push edx
    c.eax = c.esp + 0xFu;  // 0078F642 lea eax, [esp+0x0F]
    W32(c.esi + 0x874u, c.edi);  // 0078F646 mov [esi+0x874], edi
    c.ecx = c.esi + 0x87Cu;  // 0078F64C lea ecx, [esi+0x87C]
    Push(c, c.eax);  // 0078F652 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0078F653 mov byte ptr [esp+0x20], 0x01
    W32(c.esi + 0x878u, c.edi);  // 0078F658 mov [esi+0x878], edi
    CallAt(c, 0x0078C8B0, 0x0078F663);  // 0078F65E call 0x0078C8B0
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0078F663 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8A4u, uint8_t((c.ecx & 0xFF)));  // 0078F669 mov byte ptr [esi+0x8A4], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0078F66F mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8A5u, uint8_t((c.edx & 0xFF)));  // 0078F675 mov byte ptr [esi+0x8A5], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0078F67B mov al, byte ptr [0x00922ED0]
    c.edx = c.esp + 0xBu;  // 0078F680 lea edx, [esp+0x0B]
    W8(c.esi + 0x8A6u, uint8_t((c.eax & 0xFF)));  // 0078F684 mov byte ptr [esi+0x8A6], al
    Push(c, c.edx);  // 0078F68A push edx
    c.eax = c.esp + 0xFu;  // 0078F68B lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x8A8u;  // 0078F68F lea ecx, [esi+0x8A8]
    Push(c, c.eax);  // 0078F695 push eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 0078F696 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x00464C80, 0x0078F6A0);  // 0078F69B call 0x00464C80
    W32(c.esi + 0x8D0u, c.edi);  // 0078F6A0 mov [esi+0x8D0], edi
    c.ecx = R32(0x922EC0u);  // 0078F6A6 mov ecx, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 0078F6AC lea edx, [esp+0x0B]
    Push(c, c.edx);  // 0078F6B0 push edx
    c.eax = c.esp + 0xFu;  // 0078F6B1 lea eax, [esp+0x0F]
    W32(c.esi + 0x8D4u, c.ecx);  // 0078F6B5 mov [esi+0x8D4], ecx
    c.ecx = c.esi + 0x8D8u;  // 0078F6BB lea ecx, [esi+0x8D8]
    Push(c, c.eax);  // 0078F6C1 push eax
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 0078F6C2 mov byte ptr [esp+0x20], 0x03
    CallAt(c, 0x0078C930, 0x0078F6CC);  // 0078F6C7 call 0x0078C930
    W32(c.esi + 0x900u, c.edi);  // 0078F6CC mov [esi+0x900], edi
    W32(c.esi + 0x904u, c.edi);  // 0078F6D2 mov [esi+0x904], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0078F6D8 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x908u, uint8_t((c.ecx & 0xFF)));  // 0078F6DE mov byte ptr [esi+0x908], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0078F6E4 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x90Cu, uint8_t((c.edx & 0xFF)));  // 0078F6EA mov byte ptr [esi+0x90C], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0078F6F0 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x90Du, uint8_t((c.eax & 0xFF)));  // 0078F6F5 mov byte ptr [esi+0x90D], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0078F6FB mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x90Eu, uint8_t((c.ecx & 0xFF)));  // 0078F701 mov byte ptr [esi+0x90E], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0078F707 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x90Fu, uint8_t((c.edx & 0xFF)));  // 0078F70D mov byte ptr [esi+0x90F], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0078F713 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x910u, uint8_t((c.eax & 0xFF)));  // 0078F718 mov byte ptr [esi+0x910], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0078F71E mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x911u, uint8_t((c.ecx & 0xFF)));  // 0078F724 mov byte ptr [esi+0x911], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0078F72A mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x912u, uint8_t((c.edx & 0xFF)));  // 0078F730 mov byte ptr [esi+0x912], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0078F736 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x913u, uint8_t((c.eax & 0xFF)));  // 0078F73B mov byte ptr [esi+0x913], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0078F741 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x914u, uint8_t((c.ecx & 0xFF)));  // 0078F747 mov byte ptr [esi+0x914], cl
    W32(c.esi + 0x918u, c.edi);  // 0078F74D mov [esi+0x918], edi
    W32(c.esi + 0x91Cu, c.edi);  // 0078F753 mov [esi+0x91C], edi
    W32(c.esi + 0x920u, c.edi);  // 0078F759 mov [esi+0x920], edi
    W32(c.esi + 0x924u, c.edi);  // 0078F75F mov [esi+0x924], edi
    c.edx = R32(0x922EC0u);  // 0078F765 mov edx, [0x00922EC0]
    W32(c.esi + 0x928u, c.edx);  // 0078F76B mov [esi+0x928], edx
    W32(c.esi + 0x92Cu, c.edi);  // 0078F771 mov [esi+0x92C], edi
    W32(c.esi + 0x930u, c.edi);  // 0078F777 mov [esi+0x930], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0078F77D mov al, byte ptr [0x00922ED0]
    c.edx = c.esp + 0xBu;  // 0078F782 lea edx, [esp+0x0B]
    W8(c.esi + 0x934u, uint8_t((c.eax & 0xFF)));  // 0078F786 mov byte ptr [esi+0x934], al
    Push(c, c.edx);  // 0078F78C push edx
    c.eax = c.esp + 0xFu;  // 0078F78D lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x938u;  // 0078F791 lea ecx, [esi+0x938]
    Push(c, c.eax);  // 0078F797 push eax
    W8(c.esp + 0x20u, uint8_t(0x5u));  // 0078F798 mov byte ptr [esp+0x20], 0x05
    CallAt(c, 0x0078DA80, 0x0078F7A2);  // 0078F79D call 0x0078DA80
    c.ecx = R32(0x922EC0u);  // 0078F7A2 mov ecx, [0x00922EC0]
    W32(c.esi + 0x960u, c.ecx);  // 0078F7A8 mov [esi+0x960], ecx
    c.edx = R32(0x922EC0u);  // 0078F7AE mov edx, [0x00922EC0]
    c.eax = c.esp + 0xBu;  // 0078F7B4 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 0078F7B8 push eax
    c.ecx = c.esp + 0xFu;  // 0078F7B9 lea ecx, [esp+0x0F]
    c.edi = c.esi + 0x968u;  // 0078F7BD lea edi, [esi+0x968]
    Push(c, c.ecx);  // 0078F7C3 push ecx
    c.ecx = c.edi;  // 0078F7C4 mov ecx, edi
    W8(c.esp + 0x20u, uint8_t(0x6u));  // 0078F7C6 mov byte ptr [esp+0x20], 0x06
    W32(c.esi + 0x964u, c.edx);  // 0078F7CB mov [esi+0x964], edx
    CallAt(c, 0x0078D980, 0x0078F7D6);  // 0078F7D1 call 0x0078D980
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0078F7D6 mov dl, byte ptr [0x00922ED0]
    c.ecx = R32(c.esp + 0x10u);  // 0078F7DC mov ecx, [esp+0x10]
    W8(c.edi + 0x28u, uint8_t((c.edx & 0xFF)));  // 0078F7E0 mov byte ptr [edi+0x28], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0078F7E3 mov al, byte ptr [0x00922ED0]
    W8(c.edi + 0x29u, uint8_t((c.eax & 0xFF)));  // 0078F7E8 mov byte ptr [edi+0x29], al
    c.edi = Pop(c);  // 0078F7EB pop edi
    c.eax = c.esi;  // 0078F7EC mov eax, esi
    c.esi = Pop(c);  // 0078F7EE pop esi
    W32(c.fs_base, c.ecx);  // 0078F7EF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0078F7F6 add esp, 0x14
    return Ret(c);  // 0078F7F9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0076D4F0) { decomp::BroLvl_buchholz_Key4CED49F6Health(ctx); }
DECOMP_FUNC(0076D6C0) { decomp::BroLvl_buchholz_CopyEntArrayA(ctx); }
DECOMP_FUNC(0076D770) { decomp::BroLvl_buchholz_CopyEntArrayB(ctx); }
DECOMP_FUNC(0076D890) { decomp::Scr_StartThread_ent_i_f_f_BUCHHOLZ(ctx); }
DECOMP_FUNC(0076D940) { decomp::Scr_StartThread_ent_i_f_f_BUCHHOLZ_2(ctx); }
DECOMP_FUNC(0076D9F0) { decomp::Scr_StartThread_ent_i_f_f_BUCHHOLZ_3(ctx); }
DECOMP_FUNC(0076DAA0) { decomp::Scr_StartThread_ent_i_f_f_BUCHHOLZ_4(ctx); }
DECOMP_FUNC(0076DCC0) { decomp::BroLvl_buchholz_SpawnedEntsLoop(ctx); }
DECOMP_FUNC(0076E280) { decomp::BroLvl_buchholz_DroneArrayThreads(ctx); }
DECOMP_FUNC(0076F100) { decomp::BroLvl_buchholz_TurretTagRandom(ctx); }
DECOMP_FUNC(0076F310) { decomp::BroLvl_buchholz_AlliesKeyCheck(ctx); }
DECOMP_FUNC(0076F640) { decomp::BroLvl_buchholz_AlliesTeamOrigin(ctx); }
DECOMP_FUNC(0076F8C0) { decomp::BroLvl_buchholz_CopyEntArrayByName(ctx); }
DECOMP_FUNC(0076FF70) { decomp::BroLvl_buchholz_DeleteLoop(ctx); }
DECOMP_FUNC(00771610) { decomp::BroLvl_buchholz_TriggerOnLoop(ctx); }
DECOMP_FUNC(00771750) { decomp::BroLvl_buchholz_Event3Flak1Thread(ctx); }
DECOMP_FUNC(00771F50) { decomp::BroLvl_buchholz_Ev4FinalTriggersOn(ctx); }
DECOMP_FUNC(00773040) { decomp::BroLvl_buchholz_BarnDoorsOpen(ctx); }
DECOMP_FUNC(0077316A) { decomp::BroLvl_buchholz_AliveLoopTail(ctx); }
DECOMP_FUNC(00774780) { decomp::Bro_buchholz_event7__Flak88Damage(ctx); }
DECOMP_FUNC(007748B0) { decomp::BroLvl_buchholz_AddObjective(ctx); }
DECOMP_FUNC(007749F0) { decomp::BroLvl_buchholz_ReplaceObjective(ctx); }
DECOMP_FUNC(00774E50) { decomp::BroLvl_buchholz_ShermanVsPanzer(ctx); }
DECOMP_FUNC(00775110) { decomp::BroLvl_buchholz_AssignStringArray(ctx); }
DECOMP_FUNC(007755C0) { decomp::BroLvl_buchholz_OriginsThenStrings(ctx); }
DECOMP_FUNC(00777270) { decomp::BroLvl_buchholz_AddObjectiveB(ctx); }
DECOMP_FUNC(007772A0) { decomp::BroLvl_buchholz_ReplaceObjectiveCall(ctx); }
DECOMP_FUNC(00778590) { decomp::BroLvl_buchholz_Ev2ObjectiveC(ctx); }
DECOMP_FUNC(00778620) { decomp::BroLvl_buchholz_Ev2ObjectiveE(ctx); }
DECOMP_FUNC(007792A0) { decomp::BroLvl_buchholz_AddObjectiveC(ctx); }
DECOMP_FUNC(00779540) { decomp::BroLvl_buchholz_FlakGunCrew(ctx); }
DECOMP_FUNC(00779D80) { decomp::BroLvl_buchholz_AddObjectiveDefaultA(ctx); }
DECOMP_FUNC(00779DC0) { decomp::BroLvl_buchholz_AddObjectiveDefaultB(ctx); }
DECOMP_FUNC(00779E00) { decomp::BroLvl_buchholz_PanzerIVLoop(ctx); }
DECOMP_FUNC(0077A630) { decomp::BroLvl_buchholz_StartEntIntIntBoolThread(ctx); }
DECOMP_FUNC(0077AAB0) { decomp::BroLvl_buchholz_EndOnSetHealth(ctx); }
DECOMP_FUNC(0077ACC0) { decomp::BroLvl_buchholz_TargetEntFirst(ctx); }
DECOMP_FUNC(0077AD20) { decomp::BroLvl_buchholz_HashMapFindOrInsertA(ctx); }
DECOMP_FUNC(0077ADA0) { decomp::BroLvl_buchholz_HashMapFindOrInsertB(ctx); }
DECOMP_FUNC(0077BAA0) { decomp::BroLvl_buchholz_HashMapIndexFind(ctx); }
DECOMP_FUNC(0077BE70) { decomp::BroLvl_buchholz_Ev6IgcTankerNode(ctx); }
DECOMP_FUNC(0077CB10) { decomp::BroLvl_buchholz_HashMapAssignString(ctx); }
DECOMP_FUNC(0077CCD0) { decomp::BroLvl_buchholz_HashMapFindOrInsertC(ctx); }
DECOMP_FUNC(0077D1F0) { decomp::BroLvl_buchholz_HashString(ctx); }
DECOMP_FUNC(0077D640) { decomp::BroLvl_buchholz_HashEntArrayNames(ctx); }
DECOMP_FUNC(0077E220) { decomp::BroLvl_buchholz_Notify1B439266_Flag90E(ctx); }
DECOMP_FUNC(0077E6F0) { decomp::BroLvl_buchholz_Ev3House2Guys(ctx); }
DECOMP_FUNC(0077E7B0) { decomp::BroLvl_buchholz_RandomDialogA(ctx); }
DECOMP_FUNC(0077E800) { decomp::BroLvl_buchholz_RandomDialogB(ctx); }
DECOMP_FUNC(007800F0) { decomp::Scr_StartThread_ent_BUCHHOLZ_2(ctx); }
DECOMP_FUNC(0078048D) { decomp::BroLvl_buchholz_SetFloat18LoopTail(ctx); }
DECOMP_FUNC(00781C10) { decomp::BroLvl_buchholz_Ev3BarnAttackersThread(ctx); }
DECOMP_FUNC(007824E0) { decomp::BroLvl_buchholz_StartThreadAndNotify(ctx); }
DECOMP_FUNC(00782B60) { decomp::Scr_StartThread_ent_BUCHHOLZ_3(ctx); }
DECOMP_FUNC(00782CA0) { decomp::BroLvl_buchholz_Ev2Barn1(ctx); }
DECOMP_FUNC(007835B0) { decomp::BroLvl_buchholz_Ev3FlakTarget1Thread(ctx); }
DECOMP_FUNC(00783BE0) { decomp::BroLvl_buchholz_SetupEvent2Barn3(ctx); }
DECOMP_FUNC(00784200) { decomp::BroLvl_buchholz_NotifyD413D3FE(ctx); }
DECOMP_FUNC(007844E0) { decomp::BroLvl_buchholz_Ev6IgcPlayerPosition(ctx); }
DECOMP_FUNC(00784A20) { decomp::BroLvl_buchholz_StartLevelThreads(ctx); }
DECOMP_FUNC(00785150) { decomp::Bro_buchholz_event2__PlayerTriggerBarn3(ctx); }
DECOMP_FUNC(00785970) { decomp::BroLvl_buchholz_Ev5FinalWave(ctx); }
DECOMP_FUNC(007893E0) { decomp::BroLvl_buchholz_HandleSkipto(ctx); }
DECOMP_FUNC(00789ED0) { decomp::LevelScript_buchholz_Main(ctx); }
DECOMP_FUNC(0078A420) { decomp::AeThreadFunctor6_ent_str_str_f_i_str_BUCHHOLZ_Ctor(ctx); }
DECOMP_FUNC(0078A4C0) { decomp::AeThreadFunctor6_ent_str_str_f_i_str_BUCHHOLZ_Invoke(ctx); }
DECOMP_FUNC(0078A550) { decomp::AeThreadFunctor5_ent_i_f_f_b_Invoke_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A580) { decomp::AeThreadFunctor6_ent_pathnode_ent_str_ent_ent_BUCHHOLZ_Ctor(ctx); }
DECOMP_FUNC(0078A600) { decomp::AeThreadFunctor6_ent_pathnode_ent_str_ent_ent_Invoke_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A660) { decomp::AeThreadFunctor5_ent_ent_ent_ent_pathnode_Invoke_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A6B0) { decomp::AeThreadFunctor4_ent_ent_hash_b_Invoke_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A710) { decomp::AeThreadFunctor7_ent_ent_hash_str_hash_pathnode_ent_BUCHHOLZ_Ctor(ctx); }
DECOMP_FUNC(0078A7A0) { decomp::AeThreadFunctor7_ent_ent_hash_str_hash_pathnode_ent_Invoke_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A980) { decomp::Scr_BeginThread_ent_ent_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A9E0) { decomp::Scr_BeginThread_ent_ent_b_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078AD10) { decomp::BroLvl_buchholz_AllocBlock8(ctx); }
DECOMP_FUNC(0078AD60) { decomp::BroLvl_buchholz_AllocBlock4(ctx); }
DECOMP_FUNC(0078AE40) { decomp::BroLvl_buchholz_AllocBlockA(ctx); }
DECOMP_FUNC(0078AEA0) { decomp::BroLvl_buchholz_AllocBlockB(ctx); }
DECOMP_FUNC(0078AF30) { decomp::BroLvl_buchholz_FreeBlocks(ctx); }
DECOMP_FUNC(0078B210) { decomp::AeThreadFunctor7_ent_arrent_hash_str_pathnode_ent_b_BUCHHOLZ_Ctor(ctx); }
DECOMP_FUNC(0078B2B0) { decomp::AeThreadFunctor5_ent_arrent_str_ent_ent_BUCHHOLZ_Ctor(ctx); }
DECOMP_FUNC(0078B360) { decomp::AeThreadFunctor7_ent_arrent_hash_str_pathnode_ent_b_BUCHHOLZ_Dtor(ctx); }
DECOMP_FUNC(0078B440) { decomp::AeThreadFunctor7_ent_arrent_hash_str_pathnode_ent_b_BUCHHOLZ_Invoke(ctx); }
DECOMP_FUNC(0078B4D0) { decomp::AeThreadFunctor5_ent_arrent_str_ent_ent_BUCHHOLZ_Invoke(ctx); }
DECOMP_FUNC(0078C000) { decomp::BroLvl_buchholz_HashMapDeleteA(ctx); }
DECOMP_FUNC(0078C060) { decomp::BroLvl_buchholz_HashMapDeleteB(ctx); }
DECOMP_FUNC(0078D350) { decomp::BroLvl_buchholz_HashMapFindAssignString(ctx); }
DECOMP_FUNC(0078D490) { decomp::BroLvl_buchholz_HashMapCopyCtorA(ctx); }
DECOMP_FUNC(0078D5C0) { decomp::BroLvl_buchholz_HashMapCopyCtorB(ctx); }
DECOMP_FUNC(0078D7A0) { decomp::BroLvl_buchholz_HashMapCloneA(ctx); }
DECOMP_FUNC(0078DB00) { decomp::BroLvl_buchholz_HashMapCloneB(ctx); }
DECOMP_FUNC(0078E420) { decomp::BroLvl_buchholz_HashMapFindRecord(ctx); }
DECOMP_FUNC(0078ECC0) { decomp::BroLvl_buchholz_HashMapFindOrCtor(ctx); }
DECOMP_FUNC(0078F5E0) { decomp::BroLvl_buchholz_Level_Ctor(ctx); }
