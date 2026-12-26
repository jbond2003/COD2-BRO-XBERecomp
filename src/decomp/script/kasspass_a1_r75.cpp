// script / KASSPASS mission section, agent 1 round 75: kasspass level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_pass_Wait_4EB7D0 (004EB7D0): calls FUN_004eb740, Scr_Wait; the script interface's 0x9221A4; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_Wait_4EB7D0(X86Context& c) {
    Push(c, c.ecx);  // 004EB7D0 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 004EB7D1 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 004EB7D5 mov eax, esp
    W32(c.eax, c.ecx);  // 004EB7D7 mov [eax], ecx
    CallAt(c, 0x004EB740, 0x004EB7DE);  // 004EB7D9 call 0x004EB740
    Push(c, 0x0u);  // 004EB7DE push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB7E5);  // 004EB7E0 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB7E5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004EB7EA add esp, 0x08
    if (c.eax != 0) {  // 004EB7EF jz 0x004EB7F6
        c.eax = c.eax + 0x4u;  // 004EB7F1 add eax, 0x04
        goto loc_004EB7F8;  // 004EB7F4 jmp 0x004EB7F8
    }
    c.eax = 0u;  // 004EB7F6 xor eax, eax
loc_004EB7F8:
    c.edx = R32(c.eax);  // 004EB7F8 mov edx, [eax]
    Push(c, 0xBBC5A2Bu);  // 004EB7FA push 0xBBC5A2B
    Push(c, c.edx);  // 004EB7FF push edx
    CallAt(c, R32(0x9221A4u), 0x004EB806);  // 004EB800 call [0x009221A4]
    Push(c, 0x0u);  // 004EB806 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB80D);  // 004EB808 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB80D mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EB812 add esp, 0x0C
    if (c.eax != 0) {  // 004EB817 jz 0x004EB81E
        c.eax = c.eax + 0x4u;  // 004EB819 add eax, 0x04
        goto loc_004EB820;  // 004EB81C jmp 0x004EB820
    }
    c.eax = 0u;  // 004EB81E xor eax, eax
loc_004EB820:
    c.eax = R32(c.eax);  // 004EB820 mov eax, [eax]
    Push(c, 0x160DDA44u);  // 004EB822 push 0x160DDA44
    Push(c, c.eax);  // 004EB827 push eax
    CallAt(c, R32(0x9221A4u), 0x004EB82E);  // 004EB828 call [0x009221A4]
    Push(c, 0x0u);  // 004EB82E push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB835);  // 004EB830 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB835 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EB83A add esp, 0x0C
    if (c.eax != 0) {  // 004EB83F jz 0x004EB846
        c.eax = c.eax + 0x4u;  // 004EB841 add eax, 0x04
        goto loc_004EB848;  // 004EB844 jmp 0x004EB848
    }
    c.eax = 0u;  // 004EB846 xor eax, eax
loc_004EB848:
    c.ecx = R32(c.eax);  // 004EB848 mov ecx, [eax]
    Push(c, 0x160DDA44u);  // 004EB84A push 0x160DDA44
    Push(c, c.ecx);  // 004EB84F push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB856);  // 004EB850 call [0x009221A4]
    Push(c, 0x0u);  // 004EB856 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB85D);  // 004EB858 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB85D mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EB862 add esp, 0x0C
    if (c.eax != 0) {  // 004EB867 jz 0x004EB86E
        c.eax = c.eax + 0x4u;  // 004EB869 add eax, 0x04
        goto loc_004EB870;  // 004EB86C jmp 0x004EB870
    }
    c.eax = 0u;  // 004EB86E xor eax, eax
loc_004EB870:
    c.edx = R32(c.eax);  // 004EB870 mov edx, [eax]
    Push(c, 0x160DDA44u);  // 004EB872 push 0x160DDA44
    Push(c, c.edx);  // 004EB877 push edx
    CallAt(c, R32(0x9221A4u), 0x004EB87E);  // 004EB878 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004EB87E add esp, 0x08
    W32(c.esp + 0x4u, 0x0u);  // 004EB881 mov dword ptr [esp+0x04], 0x00
    return Jump(c, 0x0011E4F0);  // 004EB889 jmp 0x0011E4F0
}

// BroLvl_kasserine_pass_Wait_4EB960 (004EB960): calls FUN_004eb8e0, Scr_Wait; the script interface's 0x9221A4
void BroLvl_kasserine_pass_Wait_4EB960(X86Context& c) {
    Push(c, c.ecx);  // 004EB960 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 004EB961 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 004EB965 mov eax, esp
    W32(c.eax, c.ecx);  // 004EB967 mov [eax], ecx
    CallAt(c, 0x004EB8E0, 0x004EB96E);  // 004EB969 call 0x004EB8E0
    Push(c, 0x0u);  // 004EB96E push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB975);  // 004EB970 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB975 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004EB97A add esp, 0x08
    if (c.eax != 0) {  // 004EB97F jz 0x004EB986
        c.eax = c.eax + 0x4u;  // 004EB981 add eax, 0x04
        goto loc_004EB988;  // 004EB984 jmp 0x004EB988
    }
    c.eax = 0u;  // 004EB986 xor eax, eax
loc_004EB988:
    c.edx = R32(c.eax);  // 004EB988 mov edx, [eax]
    Push(c, 0xD08EA204u);  // 004EB98A push 0xD08EA204
    Push(c, c.edx);  // 004EB98F push edx
    CallAt(c, R32(0x9221A4u), 0x004EB996);  // 004EB990 call [0x009221A4]
    Push(c, 0x0u);  // 004EB996 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB99D);  // 004EB998 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB99D mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EB9A2 add esp, 0x0C
    if (c.eax != 0) {  // 004EB9A7 jz 0x004EB9AE
        c.eax = c.eax + 0x4u;  // 004EB9A9 add eax, 0x04
        goto loc_004EB9B0;  // 004EB9AC jmp 0x004EB9B0
    }
    c.eax = 0u;  // 004EB9AE xor eax, eax
loc_004EB9B0:
    c.eax = R32(c.eax);  // 004EB9B0 mov eax, [eax]
    Push(c, 0x605D2365u);  // 004EB9B2 push 0x605D2365
    Push(c, c.eax);  // 004EB9B7 push eax
    CallAt(c, R32(0x9221A4u), 0x004EB9BE);  // 004EB9B8 call [0x009221A4]
    Push(c, 0x0u);  // 004EB9BE push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB9C5);  // 004EB9C0 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB9C5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EB9CA add esp, 0x0C
    if (c.eax != 0) {  // 004EB9CF jz 0x004EB9E7
        c.ecx = R32(c.eax + 0x4u);  // 004EB9D1 mov ecx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 004EB9D4 add eax, 0x04
        Push(c, 0xD08EA204u);  // 004EB9D7 push 0xD08EA204
        Push(c, c.ecx);  // 004EB9DC push ecx
        CallAt(c, R32(0x9221A4u), 0x004EB9E3);  // 004EB9DD call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004EB9E3 add esp, 0x08
        return Ret(c);  // 004EB9E6 ret
    }
    c.eax = 0u;  // 004EB9E7 xor eax, eax
    c.ecx = R32(c.eax);  // 004EB9E9 mov ecx, [eax]
    Push(c, 0xD08EA204u);  // 004EB9EB push 0xD08EA204
    Push(c, c.ecx);  // 004EB9F0 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB9F7);  // 004EB9F1 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004EB9F7 add esp, 0x08
    return Ret(c);  // 004EB9FA ret
}

// BroLvl_kasserine_pass_WaitTill_4EDF30 (004EDF30): calls Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x922890, 0x9221A4, 0x922570, 0x922894, 0x922574
void BroLvl_kasserine_pass_WaitTill_4EDF30(X86Context& c) {
    Push(c, c.esi);  // 004EDF30 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EDF31 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 004EDF35 push 0x6730AE8
    Push(c, c.esi);  // 004EDF3A push esi
    CallAt(c, R32(0x922188u), 0x004EDF41);  // 004EDF3B call [0x00922188]
    Push(c, 0x40A00000u);  // 004EDF41 push 0x40A00000
    Push(c, 0x0u);  // 004EDF46 push 0x00
    Push(c, c.esi);  // 004EDF48 push esi
    CallAt(c, R32(0x922890u), 0x004EDF4F);  // 004EDF49 call [0x00922890]
    Push(c, 0x946D4A3Cu);  // 004EDF4F push 0x946D4A3C
    Push(c, c.esi);  // 004EDF54 push esi
    CallAt(c, R32(0x9221A4u), 0x004EDF5B);  // 004EDF55 call [0x009221A4]
    Push(c, c.esi);  // 004EDF5B push esi
    CallAt(c, R32(0x922570u), 0x004EDF62);  // 004EDF5C call [0x00922570]
    c.ecx = R32(c.esp + 0x2Cu);  // 004EDF62 mov ecx, [esp+0x2C]
    c.eax = R32(0x922EB4u);  // 004EDF66 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x20u;  // 004EDF6B add esp, 0x20
    if (c.ecx == c.eax) goto loc_004EDF96;  // 004EDF70 jz 0x004EDF96
    if (int32_t(c.ecx) == 0) goto loc_004EDF96;  // 004EDF74 jbe 0x004EDF96
    c.eax = R32(0x921DBCu);  // 004EDF76 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004EDF7D jz 0x004EDF84
        c.eax = c.eax + 0x4u;  // 004EDF7F add eax, 0x04
        goto loc_004EDF86;  // 004EDF82 jmp 0x004EDF86
    }
    c.eax = 0u;  // 004EDF84 xor eax, eax
loc_004EDF86:
    c.eax = R32(c.eax);  // 004EDF86 mov eax, [eax]
    Push(c, c.ecx);  // 004EDF88 push ecx
    Push(c, c.ecx);  // 004EDF89 push ecx
    c.ecx = c.esp;  // 004EDF8A mov ecx, esp
    W32(c.ecx, c.eax);  // 004EDF8C mov [ecx], eax
    CallAt(c, 0x0011E570, 0x004EDF93);  // 004EDF8E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004EDF93 add esp, 0x08
loc_004EDF96:
    c.ecx = R32(c.esp + 0x10u);  // 004EDF96 mov ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.ecx);  // 004EDF9A mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 004EDF9E movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 004EDFAB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004EDFAF jnp 0x004EDFBA
        Push(c, c.ecx);  // 004EDFB1 push ecx
        CallAt(c, 0x0011E4F0, 0x004EDFB7);  // 004EDFB2 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004EDFB7 add esp, 0x04
    }
    Push(c, 0x41200000u);  // 004EDFBA push 0x41200000
    Push(c, c.esi);  // 004EDFBF push esi
    CallAt(c, R32(0x922894u), 0x004EDFC6);  // 004EDFC0 call [0x00922894]
    Push(c, c.esi);  // 004EDFC6 push esi
    CallAt(c, R32(0x922574u), 0x004EDFCD);  // 004EDFC7 call [0x00922574]
    c.esp = c.esp + 0xCu;  // 004EDFCD add esp, 0x0C
    c.esi = Pop(c);  // 004EDFD0 pop esi
    return Ret(c);  // 004EDFD1 ret
}

// BroLvl_kasserine_pass_Wait_4EFA40 (004EFA40): the texts script_origin, P38_Over_1; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x9221DC; an SEH frame
void BroLvl_kasserine_pass_Wait_4EFA40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EFA40 push 0xFFFFFFFF
    Push(c, 0x3461AEu);  // 004EFA42 push 0x3461AE
    c.eax = R32(c.fs_base);  // 004EFA47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EFA4D push eax
    W32(c.fs_base, c.esp);  // 004EFA4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004EFA55 sub esp, 0x20
    c.eax = R32(c.esp + 0x34u);  // 004EFA58 mov eax, [esp+0x34]
    Push(c, c.esi);  // 004EFA5C push esi
    Push(c, c.eax);  // 004EFA5D push eax
    CallAt(c, 0x0011E4F0, 0x004EFA63);  // 004EFA5E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004EFA63 add esp, 0x04
    Push(c, 0x83AB88u);  // 004EFA66 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 004EFA6B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EFA74);  // 004EFA6F call 0x0011EB50
    c.ecx = R32(0x921DD0u);  // 004EFA74 mov ecx, [0x00921DD0]
    Push(c, c.ecx);  // 004EFA7A push ecx
    c.edx = c.esp + 0x1Cu;  // 004EFA7B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004EFA7F push edx
    W32(c.esp + 0x34u, 0x0u);  // 004EFA80 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x004EFA8E);  // 004EFA88 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EFA8E mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 004EFA90 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EFA94 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 004EFA97 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 004EFA9B mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004EFA9E push 0x00
    c.ecx = c.esp + 0x18u;  // 004EFAA0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004EFAA4 push ecx
    c.edx = c.esp + 0x14u;  // 004EFAA5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004EFAA9 push edx
    W32(c.esp + 0x28u, c.eax);  // 004EFAAA mov [esp+0x28], eax
    CallAt(c, R32(0x9222F0u), 0x004EFAB4);  // 004EFAAE call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004EFAB4 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004EFAB7 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EFABB mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004EFABD mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EFACA);  // 004EFAC5 call 0x0011D640
    c.eax = R32(0x921DD0u);  // 004EFACA mov eax, [0x00921DD0]
    Push(c, c.eax);  // 004EFACF push eax
    Push(c, c.esi);  // 004EFAD0 push esi
    CallAt(c, R32(0x9224FCu), 0x004EFAD7);  // 004EFAD1 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 004EFAD7 add esp, 0x08
    Push(c, 0x7FD4F8u);  // 004EFADA push 0x7FD4F8
    c.ecx = c.esp + 0xCu;  // 004EFADF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EFAE8);  // 004EFAE3 call 0x0011EB50
    Push(c, 0x0u);  // 004EFAE8 push 0x00
    Push(c, 0x0u);  // 004EFAEA push 0x00
    Push(c, 0x4DCDBD16u);  // 004EFAEC push 0x4DCDBD16
    c.ecx = c.esp + 0x14u;  // 004EFAF1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004EFAF5 push ecx
    Push(c, c.esi);  // 004EFAF6 push esi
    W32(c.esp + 0x40u, 0x1u);  // 004EFAF7 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221DCu), 0x004EFB05);  // 004EFAFF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EFB05 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004EFB08 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004EFB0C mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EFB19);  // 004EFB14 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 004EFB19 mov ecx, [esp+0x24]
    c.esi = Pop(c);  // 004EFB1D pop esi
    W32(c.fs_base, c.ecx);  // 004EFB1E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 004EFB25 add esp, 0x2C
    return Ret(c);  // 004EFB28 ret
}

// BroLvl_kasserine_pass_WaitNotify_4EFB30 (004EFB30): the texts targetname, e2_denley_overwatch_begin, goal; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x9221CC, 0x922688, 0x92268C; an SEH frame
void BroLvl_kasserine_pass_WaitNotify_4EFB30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004EFB30 push 0xFFFFFFFF
    Push(c, 0x3461C8u);  // 004EFB32 push 0x3461C8
    c.eax = R32(c.fs_base);  // 004EFB37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EFB3D push eax
    W32(c.fs_base, c.esp);  // 004EFB3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004EFB45 sub esp, 0x10
    Push(c, 0x82DDA8u);  // 004EFB48 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 004EFB4D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EFB56);  // 004EFB51 call 0x0011EB50
    Push(c, 0x7FFEE4u);  // 004EFB56 push 0x7FFEE4
    c.ecx = c.esp + 0x4u;  // 004EFB5B lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, 0x0u);  // 004EFB5F mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x004EFB6C);  // 004EFB67 call 0x0011EB50
    Push(c, 0x0u);  // 004EFB6C push 0x00
    Push(c, 0x0u);  // 004EFB6E push 0x00
    c.eax = c.esp + 0xCu;  // 004EFB70 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004EFB74 push eax
    c.ecx = c.esp + 0xCu;  // 004EFB75 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004EFB79 push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 004EFB7A mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x004EFB85);  // 004EFB7F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004EFB85 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, c.eax);  // 004EFB8B mov [esp+0x08], eax
    if (ua == ub) {  // 004EFB8F jnz 0x004EFB99
        W32(c.esp + 0x8u, 0x0u);  // 004EFB91 mov dword ptr [esp+0x08], 0x00
    }
    c.ecx = c.esp;  // 004EFB99 lea ecx, [esp]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004EFB9C mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004EFBA6);  // 004EFBA1 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 004EFBA6 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004EFBAA mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EFBB7);  // 004EFBB2 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004EFBB7 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 004EFBBD mov eax, [edx+0x974]
    c.ecx = c.esp + 0x8u;  // 004EFBC3 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004EFBC7 push ecx
    Push(c, c.eax);  // 004EFBC8 push eax
    CallAt(c, R32(0x922688u), 0x004EFBCF);  // 004EFBC9 call [0x00922688]
    c.edx = R32(0x921DBCu);  // 004EFBCF mov edx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004EFBD5 add esp, 0x08
    Push(c, 0x83AD18u);  // 004EFBD8 push 0x83AD18
    Push(c, c.ecx);  // 004EFBDD push ecx
    c.ecx = R32(c.edx + 0x974u);  // 004EFBDE mov ecx, [edx+0x974]
    c.eax = c.esp;  // 004EFBE4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004EFBE6 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004EFBEA mov [eax], ecx
    CallAt(c, 0x0011E750, 0x004EFBF1);  // 004EFBEC call 0x0011E750
    c.edx = R32(0x921DD0u);  // 004EFBF1 mov edx, [0x00921DD0]
    c.eax = R32(0x921DBCu);  // 004EFBF7 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 004EFBFC mov ecx, [eax+0x974]
    Push(c, c.edx);  // 004EFC02 push edx
    Push(c, c.ecx);  // 004EFC03 push ecx
    CallAt(c, R32(0x92268Cu), 0x004EFC0A);  // 004EFC04 call [0x0092268C]
    c.ecx = R32(c.esp + 0x20u);  // 004EFC0A mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 004EFC0E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 004EFC15 add esp, 0x2C
    return Ret(c);  // 004EFC18 ret
}

// BroLvl_kasserine_pass_RunOnLoop_4EFC20 (004EFC20): a piece of FUN_004efb30 (+0xF0); calls ScriptString_FromRep, BroScr_HandleNoteTracks, ScriptString_Release; the script interface's 0x922188, 0x9225E4; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_RunOnLoop_4EFC20(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 004EFC20 mov eax, [0x00921DBC]
    ua = c.eax;
    Push(c, c.ebx);  // 004EFC27 push ebx
    Push(c, c.ebp);  // 004EFC28 push ebp
    Push(c, c.esi);  // 004EFC29 push esi
    Push(c, c.edi);  // 004EFC2A push edi
    if (ua != 0) {  // 004EFC2B jz 0x004EFC32
        c.eax = c.eax + 0x4u;  // 004EFC2D add eax, 0x04
        goto loc_004EFC34;  // 004EFC30 jmp 0x004EFC34
    }
    c.eax = 0u;  // 004EFC32 xor eax, eax
loc_004EFC34:
    c.eax = R32(c.eax);  // 004EFC34 mov eax, [eax]
    Push(c, 0xD91FF504u);  // 004EFC36 push 0xD91FF504
    Push(c, c.eax);  // 004EFC3B push eax
    CallAt(c, R32(0x922188u), 0x004EFC42);  // 004EFC3C call [0x00922188]
    c.eax = R32(c.esp + 0x24u);  // 004EFC42 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 004EFC46 add esp, 0x08
    if (c.eax == 0x1u) {  // 004EFC4C jnz 0x004EFC5C
        c.edi = R32(0x8C87BCu);  // 004EFC4E mov edi, [0x008C87BC]
        c.ebx = R32(0x8C87C8u);  // 004EFC54 mov ebx, [0x008C87C8]
        goto loc_004EFC68;  // 004EFC5A jmp 0x004EFC68
    }
    c.edi = R32(0x8C87D4u);  // 004EFC5C mov edi, [0x008C87D4]
    c.ebx = R32(0x8C87E0u);  // 004EFC62 mov ebx, [0x008C87E0]
loc_004EFC68:
    c.ebp = R32(c.esp + 0x18u);  // 004EFC68 mov ebp, [esp+0x18]
    c.esi = R32(c.esp + 0x14u);  // 004EFC6C mov esi, [esp+0x14]
loc_004EFC70:
    c.eax = R32(0x8C881Cu);  // 004EFC70 mov eax, [0x008C881C]
    Push(c, 0x1u);  // 004EFC75 push 0x01
    Push(c, 0x3F800000u);  // 004EFC77 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 004EFC7C push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 004EFC81 push 0x3F800000
    Push(c, c.eax);  // 004EFC86 push eax
    Push(c, c.edi);  // 004EFC87 push edi
    Push(c, 0xB7F3F874u);  // 004EFC88 push 0xB7F3F874
    Push(c, c.esi);  // 004EFC8D push esi
    CallAt(c, R32(0x9225E4u), 0x004EFC94);  // 004EFC8E call [0x009225E4]
    c.ecx = R32(0x8C881Cu);  // 004EFC94 mov ecx, [0x008C881C]
    Push(c, 0x1u);  // 004EFC9A push 0x01
    Push(c, 0x3F800000u);  // 004EFC9C push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 004EFCA1 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 004EFCA6 push 0x3F800000
    Push(c, c.ecx);  // 004EFCAB push ecx
    Push(c, c.ebx);  // 004EFCAC push ebx
    Push(c, 0xB7F3F874u);  // 004EFCAD push 0xB7F3F874
    Push(c, c.ebp);  // 004EFCB2 push ebp
    CallAt(c, R32(0x9225E4u), 0x004EFCB9);  // 004EFCB3 call [0x009225E4]
    c.esp = c.esp + 0x3Cu;  // 004EFCB9 add esp, 0x3C
    c.ecx = c.esp;  // 004EFCBC mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004EFCBE mov [esp+0x18], esp
    Push(c, 0x0u);  // 004EFCC2 push 0x00
    CallAt(c, 0x0011D5D0, 0x004EFCC9);  // 004EFCC4 call 0x0011D5D0
    Push(c, 0x0u);  // 004EFCC9 push 0x00
    c.eax = 0xB7F3F874u;  // 004EFCCB mov eax, 0xB7F3F874
    Push(c, c.eax);  // 004EFCD0 push eax
    Push(c, c.ecx);  // 004EFCD1 push ecx
    c.eax = c.esp;  // 004EFCD2 mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 004EFCD4 lea edx, [esp+0x2C]
    W32(c.esp + 0x24u, c.esp);  // 004EFCD8 mov [esp+0x24], esp
    Push(c, c.edx);  // 004EFCDC push edx
    W32(c.eax, c.esi);  // 004EFCDD mov [eax], esi
    CallAt(c, 0x001ADA20, 0x004EFCE4);  // 004EFCDF call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 004EFCE4 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004EFCE7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x004EFCF0);  // 004EFCEB call 0x0011D640
    goto loc_004EFC70;  // 004EFCF0 jmp 0x004EFC70
}

// BroLvl_kasserine_pass_WaitOnObject_4EFE20 (004EFE20): the texts e1to3_backgate_warn, e1to3_backgate; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, BroScr_TriggerOn; the script interface's 0x92249C, 0x9221C4; an SEH frame
void BroLvl_kasserine_pass_WaitOnObject_4EFE20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EFE20 push 0xFFFFFFFF
    Push(c, 0x3461F4u);  // 004EFE22 push 0x3461F4
    c.eax = R32(c.fs_base);  // 004EFE27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EFE2D push eax
    W32(c.fs_base, c.esp);  // 004EFE2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EFE35 sub esp, 0x08
    Push(c, c.esi);  // 004EFE38 push esi
    Push(c, 0x0u);  // 004EFE39 push 0x00
    Push(c, 0x45FB8000u);  // 004EFE3B push 0x45FB8000
    Push(c, 0xC4A40000u);  // 004EFE40 push 0xC4A40000
    CallAt(c, R32(0x92249Cu), 0x004EFE4B);  // 004EFE45 call [0x0092249C]
    Push(c, c.eax);  // 004EFE4B push eax
    CallAt(c, 0x0011E780, 0x004EFE51);  // 004EFE4C call 0x0011E780
    c.esp = c.esp + 0x10u;  // 004EFE51 add esp, 0x10
    Push(c, 0x7FFED0u);  // 004EFE54 push 0x7FFED0
    c.ecx = c.esp + 0x8u;  // 004EFE59 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EFE62);  // 004EFE5D call 0x0011EB50
    Push(c, 0x0u);  // 004EFE62 push 0x00
    Push(c, 0x0u);  // 004EFE64 push 0x00
    Push(c, 0x0u);  // 004EFE66 push 0x00
    c.eax = c.esp + 0x10u;  // 004EFE68 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004EFE6C push 0xD786B4C
    Push(c, c.eax);  // 004EFE71 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004EFE72 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004EFE80);  // 004EFE7A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EFE80 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004EFE83 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EFE87 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EFE89 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EFE96);  // 004EFE91 call 0x0011D640
    Push(c, c.ecx);  // 004EFE96 push ecx
    c.eax = c.esp;  // 004EFE97 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004EFE99 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004EFE9D mov [eax], esi
    CallAt(c, 0x0019B940, 0x004EFEA4);  // 004EFE9F call 0x0019B940
    c.esp = c.esp + 0x4u;  // 004EFEA4 add esp, 0x04
    Push(c, 0x7FFEC0u);  // 004EFEA7 push 0x7FFEC0
    c.ecx = c.esp + 0xCu;  // 004EFEAC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EFEB5);  // 004EFEB0 call 0x0011EB50
    Push(c, 0x0u);  // 004EFEB5 push 0x00
    Push(c, 0x0u);  // 004EFEB7 push 0x00
    Push(c, 0x0u);  // 004EFEB9 push 0x00
    c.ecx = c.esp + 0x14u;  // 004EFEBB lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004EFEBF push 0xD786B4C
    Push(c, c.ecx);  // 004EFEC4 push ecx
    W32(c.esp + 0x28u, 0x1u);  // 004EFEC5 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x004EFED3);  // 004EFECD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EFED3 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004EFED6 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004EFEDA mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EFEDC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EFEE9);  // 004EFEE4 call 0x0011D640
    Push(c, c.ecx);  // 004EFEE9 push ecx
    c.eax = c.esp;  // 004EFEEA mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004EFEEC mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004EFEF0 mov [eax], esi
    CallAt(c, 0x0019B940, 0x004EFEF7);  // 004EFEF2 call 0x0019B940
    c.ecx = R32(c.esp + 0x10u);  // 004EFEF7 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004EFEFB add esp, 0x04
    W32(c.fs_base, c.ecx);  // 004EFEFE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EFF05 pop esi
    c.esp = c.esp + 0x14u;  // 004EFF06 add esp, 0x14
    return Ret(c);  // 004EFF09 ret
}

// BroLvl_kasserine_pass_Wait_4F00B0 (004F00B0): the texts e3_player_in_second_foxhole, trigger; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, BroScr_TriggerOn, ScrWait_NotifyName; the script interface's 0x9221C4, 0x9221A4; an SEH frame
void BroLvl_kasserine_pass_Wait_4F00B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F00B0 push 0xFFFFFFFF
    Push(c, 0x346232u);  // 004F00B2 push 0x346232
    c.eax = R32(c.fs_base);  // 004F00B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F00BD push eax
    W32(c.fs_base, c.esp);  // 004F00BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F00C5 sub esp, 0x08
    Push(c, c.esi);  // 004F00C8 push esi
    Push(c, 0x7FFF1Cu);  // 004F00C9 push 0x7FFF1C
    c.ecx = c.esp + 0x8u;  // 004F00CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F00D7);  // 004F00D2 call 0x0011EB50
    Push(c, 0x0u);  // 004F00D7 push 0x00
    Push(c, 0x0u);  // 004F00D9 push 0x00
    Push(c, 0x0u);  // 004F00DB push 0x00
    c.eax = c.esp + 0x10u;  // 004F00DD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004F00E1 push 0xD786B4C
    Push(c, c.eax);  // 004F00E6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004F00E7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F00F5);  // 004F00EF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F00F5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F00F8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004F00FC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F00FE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F010B);  // 004F0106 call 0x0011D640
    Push(c, 0x3F800000u);  // 004F010B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F0115);  // 004F0110 call 0x0011E4F0
    c.eax = c.esp;  // 004F0115 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F0117 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004F011B mov [eax], esi
    CallAt(c, 0x0019B940, 0x004F0122);  // 004F011D call 0x0019B940
    c.esp = c.esp + 0x4u;  // 004F0122 add esp, 0x04
    Push(c, 0x83AA58u);  // 004F0125 push 0x83AA58
    Push(c, c.ecx);  // 004F012A push ecx
    c.eax = c.esp;  // 004F012B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F012D mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 004F0131 mov [eax], esi
    CallAt(c, 0x0011E750, 0x004F0138);  // 004F0133 call 0x0011E750
    c.eax = R32(0x921DBCu);  // 004F0138 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F013D add esp, 0x08
    if (c.eax != 0) {  // 004F0142 jz 0x004F0149
        c.eax = c.eax + 0x4u;  // 004F0144 add eax, 0x04
        goto loc_004F014B;  // 004F0147 jmp 0x004F014B
    }
    c.eax = 0u;  // 004F0149 xor eax, eax
loc_004F014B:
    c.ecx = R32(c.eax);  // 004F014B mov ecx, [eax]
    Push(c, 0x43409A55u);  // 004F014D push 0x43409A55
    Push(c, c.ecx);  // 004F0152 push ecx
    CallAt(c, R32(0x9221A4u), 0x004F0159);  // 004F0153 call [0x009221A4]
    c.ecx = R32(c.esp + 0x14u);  // 004F0159 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 004F015D add esp, 0x08
    W32(c.fs_base, c.ecx);  // 004F0160 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F0167 pop esi
    c.esp = c.esp + 0x14u;  // 004F0168 add esp, 0x14
    return Ret(c);  // 004F016B ret
}

// BroLvl_kasserine_pass_WaitNotify_4F0270 (004F0270): a piece of FUN_004f00b0 (+0x1C0); the texts e3_player_in_foxhole, trigger; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x922188, 0x9221C4, 0x9221A4; an SEH frame
void BroLvl_kasserine_pass_WaitNotify_4F0270(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004F0270 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F0276 push 0xFFFFFFFF
    Push(c, 0x346244u);  // 004F0278 push 0x346244
    Push(c, c.eax);  // 004F027D push eax
    c.eax = R32(0x921DBCu);  // 004F027E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004F0283 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F028A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 004F028F push esi
    if (ua != 0) {  // 004F0290 jz 0x004F0297
        c.eax = c.eax + 0x4u;  // 004F0292 add eax, 0x04
        goto loc_004F0299;  // 004F0295 jmp 0x004F0299
    }
    c.eax = 0u;  // 004F0297 xor eax, eax
loc_004F0299:
    c.eax = R32(c.eax);  // 004F0299 mov eax, [eax]
    Push(c, 0x16F32A11u);  // 004F029B push 0x16F32A11
    Push(c, c.eax);  // 004F02A0 push eax
    CallAt(c, R32(0x922188u), 0x004F02A7);  // 004F02A1 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004F02A7 add esp, 0x08
    Push(c, 0x7FFF38u);  // 004F02AA push 0x7FFF38
    c.ecx = c.esp + 0x8u;  // 004F02AF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F02B8);  // 004F02B3 call 0x0011EB50
    Push(c, 0x0u);  // 004F02B8 push 0x00
    Push(c, 0x0u);  // 004F02BA push 0x00
    Push(c, 0x0u);  // 004F02BC push 0x00
    c.eax = c.esp + 0x10u;  // 004F02BE lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004F02C2 push 0xD786B4C
    Push(c, c.eax);  // 004F02C7 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004F02C8 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F02D6);  // 004F02D0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F02D6 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F02D9 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004F02DD mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F02DF mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F02EC);  // 004F02E7 call 0x0011D640
    Push(c, 0x83AA58u);  // 004F02EC push 0x83AA58
    Push(c, c.ecx);  // 004F02F1 push ecx
    c.eax = c.esp;  // 004F02F2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F02F4 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 004F02F8 mov [eax], esi
    CallAt(c, 0x0011E750, 0x004F02FF);  // 004F02FA call 0x0011E750
    c.eax = R32(0x921DBCu);  // 004F02FF mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F0304 add esp, 0x08
    if (c.eax != 0) {  // 004F0309 jz 0x004F0310
        c.eax = c.eax + 0x4u;  // 004F030B add eax, 0x04
        goto loc_004F0312;  // 004F030E jmp 0x004F0312
    }
    c.eax = 0u;  // 004F0310 xor eax, eax
loc_004F0312:
    c.ecx = R32(c.eax);  // 004F0312 mov ecx, [eax]
    Push(c, 0x16F32A11u);  // 004F0314 push 0x16F32A11
    Push(c, c.ecx);  // 004F0319 push ecx
    CallAt(c, R32(0x9221A4u), 0x004F0320);  // 004F031A call [0x009221A4]
    c.ecx = R32(c.esp + 0x14u);  // 004F0320 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 004F0324 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 004F0327 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F032E pop esi
    c.esp = c.esp + 0x14u;  // 004F032F add esp, 0x14
    return Ret(c);  // 004F0332 ret
}

// BroLvl_kasserine_pass_RunOn_4F17C0 (004F17C0): the texts forceShoot; calls ScriptString_FromText, BroScr_ForceShoot; the script interface's 0x922B20, 0x9221A4; an SEH frame
void BroLvl_kasserine_pass_RunOn_4F17C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F17C0 push 0xFFFFFFFF
    Push(c, 0x346350u);  // 004F17C2 push 0x346350
    c.eax = R32(c.fs_base);  // 004F17C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F17CD push eax
    W32(c.fs_base, c.esp);  // 004F17CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004F17D5 sub esp, 0x18
    Push(c, c.esi);  // 004F17D8 push esi
    Push(c, c.ecx);  // 004F17D9 push ecx
    c.eax = c.esp;  // 004F17DA mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F17DC mov [esp+0x08], esp
    Push(c, c.ecx);  // 004F17E0 push ecx
    W32(c.eax, 0x1u);  // 004F17E1 mov dword ptr [eax], 0x01
    c.ecx = R32(0x922E84u);  // 004F17E7 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004F17ED mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F17EF mov [esp+0x0C], esp
    Push(c, c.ecx);  // 004F17F3 push ecx
    W32(c.eax, c.ecx);  // 004F17F4 mov [eax], ecx
    W32(c.esp + 0x10u, c.esp);  // 004F17F6 mov [esp+0x10], esp
    c.eax = c.esp;  // 004F17FA mov eax, esp
    Push(c, c.ecx);  // 004F17FC push ecx
    c.ecx = c.esp;  // 004F17FD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004F17FF mov [esp+0x14], esp
    Push(c, 0x7F63F0u);  // 004F1803 push 0x7F63F0
    W32(c.eax, 0x1u);  // 004F1808 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F1813);  // 004F180E call 0x0011EB50
    LoadSS(c, 0, R32(0x83EAF4u));  // 004F1813 movss xmm0, dword ptr [0x0083EAF4]
    c.edx = R32(c.esp + 0x40u);  // 004F181B mov edx, [esp+0x40]
    Push(c, c.ecx);  // 004F181F push ecx
    c.eax = c.esp;  // 004F1820 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004F1822 mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 004F1826 movss [eax], xmm0
    Push(c, c.edx);  // 004F182A push edx
    c.eax = c.esp + 0x28u;  // 004F182B lea eax, [esp+0x28]
    Push(c, c.eax);  // 004F182F push eax
    W32(c.esp + 0x40u, 0x0u);  // 004F1830 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x922B20u), 0x004F183E);  // 004F1838 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F183E mov edx, [eax]
    c.esi = R32(c.esp + 0x48u);  // 004F1840 mov esi, [esp+0x48]
    Push(c, c.ecx);  // 004F1844 push ecx
    c.ecx = c.esp;  // 004F1845 mov ecx, esp
    W32(c.ecx, c.edx);  // 004F1847 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004F1849 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F184C mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004F184F mov [ecx+0x04], edx
    Push(c, c.ecx);  // 004F1852 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 004F1853 mov [ecx+0x08], eax
    c.eax = c.esp;  // 004F1856 mov eax, esp
    c.ecx = c.esp + 0x30u;  // 004F1858 lea ecx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 004F185C mov [esp+0x2C], esp
    Push(c, c.ecx);  // 004F1860 push ecx
    W32(c.eax, c.esi);  // 004F1861 mov [eax], esi
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 004F1863 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x001D5410, 0x004F1870);  // 004F186B call 0x001D5410
    Push(c, 0xBC433EB7u);  // 004F1870 push 0xBC433EB7
    Push(c, c.esi);  // 004F1875 push esi
    CallAt(c, R32(0x9221A4u), 0x004F187C);  // 004F1876 call [0x009221A4]
    c.ecx = R32(c.esp + 0x4Cu);  // 004F187C mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x30u;  // 004F1880 add esp, 0x30
    W32(c.fs_base, c.ecx);  // 004F1883 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F188A pop esi
    c.esp = c.esp + 0x24u;  // 004F188B add esp, 0x24
    return Ret(c);  // 004F188E ret
}

// BroLvl_kasserine_pass_WaitNotify_4F4FC0 (004F4FC0): a piece of FUN_004f4e60 (+0x160); the texts trigger; calls ScrWait_NotifyName, BroLvl_kasserine_pass_PanzerIVFakeFire, Scr_StartThread_ent_f_PROLOGUE; the script interface's 0x922230, 0x922B20, 0x922444
void BroLvl_kasserine_pass_WaitNotify_4F4FC0(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 004F4FC0 sub esp, 0x18
    Push(c, 0x83AA58u);  // 004F4FC3 push 0x83AA58
    Push(c, c.ecx);  // 004F4FC8 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 004F4FC9 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 004F4FCD mov eax, esp
    W32(c.eax, c.ecx);  // 004F4FCF mov [eax], ecx
    CallAt(c, 0x0011E750, 0x004F4FD6);  // 004F4FD1 call 0x0011E750
    c.edx = R32(c.esp + 0x28u);  // 004F4FD6 mov edx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 004F4FDA add esp, 0x04
    c.eax = c.esp;  // 004F4FDD mov eax, esp
    Push(c, c.ecx);  // 004F4FDF push ecx
    c.ecx = R32(c.esp + 0x30u);  // 004F4FE0 mov ecx, [esp+0x30]
    W32(c.eax, c.edx);  // 004F4FE4 mov [eax], edx
    c.eax = c.esp;  // 004F4FE6 mov eax, esp
    W32(c.eax, c.ecx);  // 004F4FE8 mov [eax], ecx
    CallAt(c, 0x004EBBD0, 0x004F4FEF);  // 004F4FEA call 0x004EBBD0
    LoadSS(c, 0, R32(0x83EBF8u));  // 004F4FEF movss xmm0, dword ptr [0x0083EBF8]
    Push(c, 0x3E4CCCCDu);  // 004F4FF7 push 0x3E4CCCCD
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F4FFC movss [esp+0x28], xmm0
    CallAt(c, R32(0x922230u), 0x004F5008);  // 004F5002 call [0x00922230]
    c.edx = R32(c.esp + 0x28u);  // 004F5008 mov edx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 004F500C add esp, 0x0C
    c.eax = c.esp + 0x1Cu;  // 004F500F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004F5013 push eax
    Push(c, c.ecx);  // 004F5014 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 004F5015 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 004F5019 mov eax, esp
    W32(c.esp + 0x24u, c.edx);  // 004F501B mov [esp+0x24], edx
    x87_push(c, double(F(c.esp + 0x24u)));  // 004F501F fld [esp+0x24]
    Push(c, 0x4EF7D0u);  // 004F5023 push 0x4EF7D0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 004F5028 fadd st0, st1
    Push(c, 0x0u);  // 004F502A push 0x00
    Push(c, 0x0u);  // 004F502C push 0x00
    FstpF(c, c.esp + 0x30u);  // 004F502E fstp [esp+0x30]
    Push(c, 0x0u);  // 004F5032 push 0x00
    Push(c, 0x0u);  // 004F5034 push 0x00
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004F5036 fstp st0
    W32(c.eax, c.ecx);  // 004F5038 mov [eax], ecx
    CallAt(c, 0x0045A920, 0x004F503F);  // 004F503A call 0x0045A920
    c.edx = R32(0x921DD0u);  // 004F503F mov edx, [0x00921DD0]
    Push(c, c.edx);  // 004F5045 push edx
    c.eax = c.esp + 0x2Cu;  // 004F5046 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004F504A push eax
    CallAt(c, R32(0x922B20u), 0x004F5051);  // 004F504B call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F5051 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 004F5053 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F5057 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 004F505A push 0x44834000
    c.ecx = c.esp + 0x28u;  // 004F505F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004F5063 push ecx
    W32(c.esp + 0x30u, c.edx);  // 004F5064 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004F5068 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 004F506B push 0x40400000
    Push(c, 0x3E4CCCCDu);  // 004F5070 push 0x3E4CCCCD
    W32(c.esp + 0x3Cu, c.eax);  // 004F5075 mov [esp+0x3C], eax
    CallAt(c, R32(0x922444u), 0x004F507F);  // 004F5079 call [0x00922444]
    c.esp = c.esp + 0x4Cu;  // 004F507F add esp, 0x4C
    return Ret(c);  // 004F5082 ret
}

// BroLvl_kasserine_pass_WaitTill_4F6380 (004F6380): calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_StartThread_ent_i_PROLOGUE
void BroLvl_kasserine_pass_WaitTill_4F6380(X86Context& c) {
    Push(c, c.esi);  // 004F6380 push esi
    c.esi = R32(c.esp + 0x8u);  // 004F6381 mov esi, [esp+0x08]
    Push(c, c.edi);  // 004F6385 push edi
    c.eax = 0x6730AE8u;  // 004F6386 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004F638B push eax
    Push(c, c.ecx);  // 004F638C push ecx
    c.eax = c.esp;  // 004F638D mov eax, esp
    W32(c.eax, c.esi);  // 004F638F mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F6396);  // 004F6391 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F6396 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F639B add esp, 0x08
    if (c.eax != 0) {  // 004F63A0 jz 0x004F63A7
        c.edi = c.eax + 0x4u;  // 004F63A2 lea edi, [eax+0x04]
        goto loc_004F63A9;  // 004F63A5 jmp 0x004F63A9
    }
    c.edi = 0u;  // 004F63A7 xor edi, edi
loc_004F63A9:
    Push(c, c.esi);  // 004F63A9 push esi
    CallAt(c, 0x0011DB20, 0x004F63AF);  // 004F63AA call 0x0011DB20
    c.esi = c.eax;  // 004F63AF mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F63B1 add esp, 0x04
    if (c.esi == 0) {  // 004F63B6 jnz 0x004F63BD
        c.esi = 0x922E94u;  // 004F63B8 mov esi, 0x922E94
    }
    Push(c, 0xDE71049Du);  // 004F63BD push 0xDE71049D
    c.ecx = c.esi;  // 004F63C2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F63C9);  // 004F63C4 call 0x0011DB70
    if (c.eax == 0) {  // 004F63CB jnz 0x004F63DF
        c.eax = R32(0x922EC0u);  // 004F63CD mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004F63D2 push eax
        Push(c, 0xDE71049Du);  // 004F63D3 push 0xDE71049D
        c.ecx = c.esi;  // 004F63D8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F63DF);  // 004F63DA call 0x0011EA10
    }
    Push(c, c.eax);  // 004F63DF push eax
    Push(c, c.ecx);  // 004F63E0 push ecx
    c.ecx = R32(c.edi);  // 004F63E1 mov ecx, [edi]
    c.eax = c.esp;  // 004F63E3 mov eax, esp
    Push(c, 0x4F1890u);  // 004F63E5 push 0x4F1890
    Push(c, 0x0u);  // 004F63EA push 0x00
    Push(c, 0x0u);  // 004F63EC push 0x00
    Push(c, 0x0u);  // 004F63EE push 0x00
    Push(c, 0x0u);  // 004F63F0 push 0x00
    W32(c.eax, c.ecx);  // 004F63F2 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x004F63F9);  // 004F63F4 call 0x0045A680
    c.esp = c.esp + 0x1Cu;  // 004F63F9 add esp, 0x1C
    c.edi = Pop(c);  // 004F63FC pop edi
    c.esi = Pop(c);  // 004F63FD pop esi
    return Ret(c);  // 004F63FE ret
}

// BroLvl_kasserine_pass_RunOn_4FBE60 (004FBE60): the texts SQD_DEN_SIT_03_BehindTheW; calls ScrHandle_GetString2C28, Scr_GetArgStrings, ScriptString_FromText, BroLvl_kasserine_pass_RunOn_4FBB80, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_kasserine_pass_RunOn_4FBE60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FBE60 push 0xFFFFFFFF
    Push(c, 0x346B62u);  // 004FBE62 push 0x346B62
    c.eax = R32(c.fs_base);  // 004FBE67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FBE6D push eax
    W32(c.fs_base, c.esp);  // 004FBE6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004FBE75 sub esp, 0x14
    Push(c, c.ebx);  // 004FBE78 push ebx
    c.eax = c.esp + 0x4u;  // 004FBE79 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004FBE7D push eax
    c.ecx = c.esp + 0x2Cu;  // 004FBE7E lea ecx, [esp+0x2C]
    CallAt(c, 0x0011A0D0, 0x004FBE87);  // 004FBE82 call 0x0011A0D0
    c.ebx = 0u;  // 004FBE87 xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 004FBE89 mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 004FBE8D mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004FBE91 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004FBE95 mov [esp+0x14], ebx
    Push(c, c.ebx);  // 004FBE99 push ebx
    c.ecx = c.esp + 0x10u;  // 004FBE9A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004FBE9E push ecx
    c.eax = 0x2D36ED4Eu;  // 004FBE9F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004FBEA4 push eax
    c.edx = c.esp + 0x10u;  // 004FBEA5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004FBEA9 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004FBEAA mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004FBEB4);  // 004FBEAF call 0x0011F5D0
    c.eax = R32(c.esp + 0x24u);  // 004FBEB4 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 004FBEB8 add esp, 0x10
    if (int32_t(c.eax) > int32_t(c.ebx)) {  // 004FBEBD jle 0x004FBEED
        Push(c, c.ecx);  // 004FBEBF push ecx
        c.ecx = c.esp;  // 004FBEC0 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 004FBEC2 mov [esp+0x0C], esp
        Push(c, 0x800854u);  // 004FBEC6 push 0x800854
        CallAt(c, 0x0011EB50, 0x004FBED0);  // 004FBECB call 0x0011EB50
        Push(c, c.ecx);  // 004FBED0 push ecx
        c.ecx = R32(0x921DBCu);  // 004FBED1 mov ecx, [0x00921DBC]
        c.edx = R32(c.ecx + 0x974u);  // 004FBED7 mov edx, [ecx+0x974]
        c.eax = c.esp;  // 004FBEDD mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 004FBEDF mov [esp+0x10], esp
        W32(c.eax, c.edx);  // 004FBEE3 mov [eax], edx
        CallAt(c, 0x004FBB80, 0x004FBEEA);  // 004FBEE5 call 0x004FBB80
        c.esp = c.esp + 0x8u;  // 004FBEEA add esp, 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 004FBEED mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004FBEF3 mov byte ptr [esp+0x20], bl
    if (ua != ub) {  // 004FBEF7 jz 0x004FBF02
        Push(c, c.eax);  // 004FBEF9 push eax
        CallAt(c, 0x002F5E10, 0x004FBEFF);  // 004FBEFA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FBEFF add esp, 0x04
    }
    c.ecx = c.esp + 0x4u;  // 004FBF02 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004FBF06 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FBF13);  // 004FBF0E call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 004FBF13 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 004FBF17 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FBF1E pop ebx
    c.esp = c.esp + 0x20u;  // 004FBF1F add esp, 0x20
    return Ret(c);  // 004FBF22 ret
}

// BroLvl_kasserine_pass_WaitTill_4FBF60 (004FBF60): the texts BAN_DEN_Nowyallmademema; calls Scr_WaitTill, ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release; the script interface's 0x922188, 0x9221A4; an SEH frame
void BroLvl_kasserine_pass_WaitTill_4FBF60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FBF60 push 0xFFFFFFFF
    Push(c, 0x346B74u);  // 004FBF62 push 0x346B74
    c.eax = R32(c.fs_base);  // 004FBF67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FBF6D push eax
    W32(c.fs_base, c.esp);  // 004FBF6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004FBF75 push ecx
    c.eax = R32(0x921DBCu);  // 004FBF76 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004FBF7D jz 0x004FBF84
        c.eax = c.eax + 0x4u;  // 004FBF7F add eax, 0x04
        goto loc_004FBF86;  // 004FBF82 jmp 0x004FBF86
    }
    c.eax = 0u;  // 004FBF84 xor eax, eax
loc_004FBF86:
    c.eax = R32(c.eax);  // 004FBF86 mov eax, [eax]
    Push(c, 0x662BDE9Du);  // 004FBF88 push 0x662BDE9D
    Push(c, c.eax);  // 004FBF8D push eax
    CallAt(c, R32(0x922188u), 0x004FBF94);  // 004FBF8E call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004FBF94 add esp, 0x08
    c.eax = 0x6730AE8u;  // 004FBF97 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004FBF9C push eax
    Push(c, c.ecx);  // 004FBF9D push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004FBF9E mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 004FBFA2 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004FBFA4 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 004FBFA8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004FBFAF);  // 004FBFAA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004FBFAF add esp, 0x08
    Push(c, 0x800888u);  // 004FBFB2 push 0x800888
    c.ecx = c.esp + 0x18u;  // 004FBFB7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004FBFC0);  // 004FBFBB call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004FBFC0 mov edx, [0x00921DBC]
    Push(c, c.eax);  // 004FBFC6 push eax
    Push(c, c.ecx);  // 004FBFC7 push ecx
    c.ecx = R32(c.edx + 0x974u);  // 004FBFC8 mov ecx, [edx+0x974]
    c.eax = c.esp;  // 004FBFCE mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004FBFD0 mov [esp+0x08], esp
    Push(c, 0x4FBB80u);  // 004FBFD4 push 0x4FBB80
    Push(c, 0x0u);  // 004FBFD9 push 0x00
    Push(c, 0x0u);  // 004FBFDB push 0x00
    Push(c, 0x0u);  // 004FBFDD push 0x00
    Push(c, 0x0u);  // 004FBFDF push 0x00
    W32(c.esp + 0x28u, 0x0u);  // 004FBFE1 mov dword ptr [esp+0x28], 0x00
    W32(c.eax, c.ecx);  // 004FBFE9 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x004FBFF0);  // 004FBFEB call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004FBFF0 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 004FBFF3 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004FBFF7 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FC004);  // 004FBFFF call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004FC004 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004FC00B jz 0x004FC012
        c.eax = c.eax + 0x4u;  // 004FC00D add eax, 0x04
        goto loc_004FC014;  // 004FC010 jmp 0x004FC014
    }
    c.eax = 0u;  // 004FC012 xor eax, eax
loc_004FC014:
    c.edx = R32(c.eax);  // 004FC014 mov edx, [eax]
    Push(c, 0x662BDE9Du);  // 004FC016 push 0x662BDE9D
    Push(c, c.edx);  // 004FC01B push edx
    CallAt(c, R32(0x9221A4u), 0x004FC022);  // 004FC01C call [0x009221A4]
    c.ecx = R32(c.esp + 0xCu);  // 004FC022 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004FC026 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004FC02D add esp, 0x18
    return Ret(c);  // 004FC030 ret
}

// BroLvl_kasserine_pass_RunOnLoop_4FF360 (004FF360): the texts end; calls ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_Release; the script interface's 0x922188, 0x92220C; a loop; an SEH frame
void BroLvl_kasserine_pass_RunOnLoop_4FF360(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FF360 push 0xFFFFFFFF
    Push(c, 0x34703Cu);  // 004FF362 push 0x34703C
    c.eax = R32(c.fs_base);  // 004FF367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FF36D push eax
    W32(c.fs_base, c.esp);  // 004FF36E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004FF375 push ecx
    Push(c, c.esi);  // 004FF376 push esi
    c.esi = R32(c.esp + 0x18u);  // 004FF377 mov esi, [esp+0x18]
    Push(c, c.edi);  // 004FF37B push edi
    Push(c, 0x6660B184u);  // 004FF37C push 0x6660B184
    Push(c, c.esi);  // 004FF381 push esi
    CallAt(c, R32(0x922188u), 0x004FF388);  // 004FF382 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004FF388 add esp, 0x08
    Push(c, 0x0u);  // 004FF38B push 0x00
    c.ecx = c.esp + 0x20u;  // 004FF38D lea ecx, [esp+0x20]
    CallAt(c, 0x0011D5D0, 0x004FF396);  // 004FF391 call 0x0011D5D0
    W32(c.esp + 0x14u, 0x0u);  // 004FF396 mov dword ptr [esp+0x14], 0x00
    c.edi = 0xA5C7736u;  // 004FF39E mov edi, 0xA5C7736
loc_004FF3A3:
    c.eax = c.esp + 0x1Cu;  // 004FF3A3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004FF3A7 push eax
    Push(c, c.edi);  // 004FF3A8 push edi
    Push(c, c.ecx);  // 004FF3A9 push ecx
    c.eax = c.esp;  // 004FF3AA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004FF3AC mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004FF3B0 mov [eax], esi
    CallAt(c, 0x004B14F0, 0x004FF3B7);  // 004FF3B2 call 0x004B14F0
    c.eax = R32(c.esp + 0x28u);  // 004FF3B7 mov eax, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 004FF3BB add esp, 0x0C
    if (c.eax == 0) goto loc_004FF3A3;  // 004FF3C0 jz 0x004FF3A3
    c.ecx = c.esp + 0x1Cu;  // 004FF3C2 lea ecx, [esp+0x1C]
    Push(c, 0x832B28u);  // 004FF3C6 push 0x832B28
    Push(c, c.ecx);  // 004FF3CB push ecx
    CallAt(c, 0x0011D7C0, 0x004FF3D1);  // 004FF3CC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FF3D1 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 004FF3D6 jnz 0x004FF3F2
        c.eax = R32(0x921DD0u);  // 004FF3D8 mov eax, [0x00921DD0]
        Push(c, 0x0u);  // 004FF3DD push 0x00
        Push(c, 0x0u);  // 004FF3DF push 0x00
        c.edx = c.esp + 0x24u;  // 004FF3E1 lea edx, [esp+0x24]
        Push(c, c.edx);  // 004FF3E5 push edx
        Push(c, c.eax);  // 004FF3E6 push eax
        CallAt(c, R32(0x92220Cu), 0x004FF3ED);  // 004FF3E7 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 004FF3ED add esp, 0x10
        goto loc_004FF3A3;  // 004FF3F0 jmp 0x004FF3A3
    }
    c.ecx = c.esp + 0x1Cu;  // 004FF3F2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004FF3F6 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FF403);  // 004FF3FE call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004FF403 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 004FF407 pop edi
    W32(c.fs_base, c.ecx);  // 004FF408 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004FF40F pop esi
    c.esp = c.esp + 0x10u;  // 004FF410 add esp, 0x10
    return Ret(c);  // 004FF413 ret
}

// BroLvl_kasserine_pass_ev3_KillTehEnemies_Wait_501750 (00501750): the texts kasserine_pass_ev3::KillTehEnemies; calls Scr_HashName, Scr_WaitTillOutputEnt_ORAN, Scr_Wait; the script interface's 0x9221C0, 0x922D74, 0x9221BC
void BroLvl_kasserine_pass_ev3_KillTehEnemies_Wait_501750(X86Context& c) {
    Push(c, c.ecx);  // 00501750 push ecx
    Push(c, c.esi);  // 00501751 push esi
    Push(c, c.edi);  // 00501752 push edi
    c.eax = c.esp + 0x8u;  // 00501753 lea eax, [esp+0x08]
    Push(c, 0x800CA0u);  // 00501757 push 0x800CA0
    Push(c, c.eax);  // 0050175C push eax
    CallAt(c, 0x0011D890, 0x00501762);  // 0050175D call 0x0011D890
    c.eax = R32(c.eax);  // 00501762 mov eax, [eax]
    c.esi = R32(c.esp + 0x18u);  // 00501764 mov esi, [esp+0x18]
    Push(c, c.eax);  // 00501768 push eax
    Push(c, 0xE2A210CFu);  // 00501769 push 0xE2A210CF
    Push(c, c.esi);  // 0050176E push esi
    CallAt(c, R32(0x9221C0u), 0x00501775);  // 0050176F call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 00501775 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00501778 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0050177C push ecx
    c.eax = 0xE2A210CFu;  // 0050177D mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00501782 push eax
    Push(c, c.ecx);  // 00501783 push ecx
    c.eax = c.esp;  // 00501784 mov eax, esp
    W32(c.esp + 0x1Cu, 0x0u);  // 00501786 mov dword ptr [esp+0x1C], 0x00
    W32(c.eax, c.esi);  // 0050178E mov [eax], esi
    CallAt(c, 0x004B1590, 0x00501795);  // 00501790 call 0x004B1590
    c.eax = R32(0x921DBCu);  // 00501795 mov eax, [0x00921DBC]
    c.edi = R32(c.esp + 0x1Cu);  // 0050179A mov edi, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0050179E add esp, 0x08
    c.ecx = c.esp;  // 005017A1 mov ecx, esp
    c.eax = c.eax + 0x974u;  // 005017A3 add eax, 0x974
    W32(c.ecx, c.edi);  // 005017A8 mov [ecx], edi
    c.edx = R32(c.eax);  // 005017AA mov edx, [eax]
    Push(c, c.edx);  // 005017AC push edx
    CallAt(c, R32(0x922D74u), 0x005017B3);  // 005017AD call [0x00922D74]
    c.eax = R32(0x921DBCu);  // 005017B3 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 005017B8 add esp, 0x04
    c.ecx = c.esp;  // 005017BB mov ecx, esp
    c.eax = c.eax + 0x880u;  // 005017BD add eax, 0x880
    W32(c.ecx, c.edi);  // 005017C2 mov [ecx], edi
    c.eax = R32(c.eax);  // 005017C4 mov eax, [eax]
    Push(c, c.eax);  // 005017C6 push eax
    CallAt(c, R32(0x922D74u), 0x005017CD);  // 005017C7 call [0x00922D74]
    Push(c, 0x40000000u);  // 005017CD push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005017D7);  // 005017D2 call 0x0011E4F0
    c.ecx = c.esp + 0x1Cu;  // 005017D7 lea ecx, [esp+0x1C]
    Push(c, 0x800CA0u);  // 005017DB push 0x800CA0
    Push(c, c.ecx);  // 005017E0 push ecx
    CallAt(c, 0x0011D890, 0x005017E6);  // 005017E1 call 0x0011D890
    c.eax = R32(c.eax);  // 005017E6 mov eax, [eax]
    Push(c, c.eax);  // 005017E8 push eax
    Push(c, 0xE2A210CFu);  // 005017E9 push 0xE2A210CF
    Push(c, c.esi);  // 005017EE push esi
    CallAt(c, R32(0x9221BCu), 0x005017F5);  // 005017EF call [0x009221BC]
    c.esp = c.esp + 0x20u;  // 005017F5 add esp, 0x20
    c.edi = Pop(c);  // 005017F8 pop edi
    c.esi = Pop(c);  // 005017F9 pop esi
    c.ecx = Pop(c);  // 005017FA pop ecx
    return Ret(c);  // 005017FB ret
}

// BroLvl_kasserine_pass_RunOn_50C1E0 (0050C1E0): the texts e9_killed_the_deathbowl_guys_chain; calls FUN_004f4e60, BroLvl_kasspass_LoadVehicleSets, ScriptString_FromText, BroScr_GetFriendlyChainNode, FUN_005085a0, BroLvl_kasserine_pass_RestoreRedshirts; the script interface's 0x922618, 0x92268C, 0x922928, 0x92216C
void BroLvl_kasserine_pass_RunOn_50C1E0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 0050C1E0 mov eax, [0x00921DBC]
    c.esp = c.esp - 0x8u;  // 0050C1E5 sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0050C1EA push esi
    if (ua != 0) {  // 0050C1EB jz 0x0050C1F2
        c.ecx = c.eax + 0x4u;  // 0050C1ED lea ecx, [eax+0x04]
        goto loc_0050C1F4;  // 0050C1F0 jmp 0x0050C1F4
    }
    c.ecx = 0u;  // 0050C1F2 xor ecx, ecx
loc_0050C1F4:
    Push(c, c.ecx);  // 0050C1F4 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0050C1F5 mov [esp+0x08], esp
    c.ecx = R32(c.ecx);  // 0050C1F9 mov ecx, [ecx]
    c.eax = c.esp;  // 0050C1FB mov eax, esp
    W32(c.eax, c.ecx);  // 0050C1FD mov [eax], ecx
    CallAt(c, 0x004F4E60, 0x0050C204);  // 0050C1FF call 0x004F4E60
    CallAt(c, 0x004FB580, 0x0050C209);  // 0050C204 call 0x004FB580
    c.ecx = c.esp;  // 0050C209 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0050C20B mov [esp+0x0C], esp
    Push(c, 0x80122Cu);  // 0050C20F push 0x80122C
    CallAt(c, 0x0011EB50, 0x0050C219);  // 0050C214 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0050C219 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0050C21D push edx
    CallAt(c, 0x001AA3B0, 0x0050C223);  // 0050C21E call 0x001AA3B0
    c.ecx = R32(0x921DD0u);  // 0050C223 mov ecx, [0x00921DD0]
    c.eax = c.esp + 0xCu;  // 0050C229 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0050C22D push eax
    Push(c, c.ecx);  // 0050C22E push ecx
    CallAt(c, R32(0x922618u), 0x0050C235);  // 0050C22F call [0x00922618]
    CallAt(c, 0x005085A0, 0x0050C23A);  // 0050C235 call 0x005085A0
    CallAt(c, 0x004FE060, 0x0050C23F);  // 0050C23A call 0x004FE060
    c.edx = R32(0x921DD0u);  // 0050C23F mov edx, [0x00921DD0]
    c.eax = R32(0x921DBCu);  // 0050C245 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 0050C24A mov ecx, [eax+0x974]
    Push(c, c.edx);  // 0050C250 push edx
    Push(c, c.ecx);  // 0050C251 push ecx
    CallAt(c, R32(0x92268Cu), 0x0050C258);  // 0050C252 call [0x0092268C]
    c.eax = R32(0x921DBCu);  // 0050C258 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050C25D add esp, 0x18
    if (c.eax != 0) {  // 0050C262 jz 0x0050C269
        c.eax = c.eax + 0x4u;  // 0050C264 add eax, 0x04
        goto loc_0050C26B;  // 0050C267 jmp 0x0050C26B
    }
    c.eax = 0u;  // 0050C269 xor eax, eax
loc_0050C26B:
    c.esi = R32(c.eax);  // 0050C26B mov esi, [eax]
    Push(c, 0xCu);  // 0050C26D push 0x0C
    CallAt(c, R32(0x922928u), 0x0050C275);  // 0050C26F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050C275 add esp, 0x04
    if (c.eax != 0) {  // 0050C27A jz 0x0050C28E
        W32(c.eax, 0x7F5BA0u);  // 0050C27C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 0050C282 mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.esi);  // 0050C289 mov [eax+0x08], esi
        goto loc_0050C290;  // 0050C28C jmp 0x0050C290
    }
    c.eax = 0u;  // 0050C28E xor eax, eax
loc_0050C290:
    Push(c, 0x0u);  // 0050C290 push 0x00
    Push(c, c.eax);  // 0050C292 push eax
    Push(c, c.esi);  // 0050C293 push esi
    Push(c, 0x0u);  // 0050C294 push 0x00
    Push(c, 0x0u);  // 0050C296 push 0x00
    Push(c, 0x0u);  // 0050C298 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050C2A0);  // 0050C29A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0050C2A0 add esp, 0x18
    c.esi = Pop(c);  // 0050C2A3 pop esi
    c.esp = c.esp + 0x8u;  // 0050C2A4 add esp, 0x08
    return Ret(c);  // 0050C2A7 ret
}

// BroLvl_kasserine_pass_Event1RoadGuy_Wait_50CAB0 (0050CAB0): a piece of BroLvl_kasserine_pass_Event1RoadGuy (+0x800); calls BroLvl_kasspass_tag_passenger, BroLvl_kasserine_pass_RunOn_4FF5C0, Scr_Wait, Scr_AddThreadImport; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_Event1RoadGuy_Wait_50CAB0(X86Context& c) {
    c.eax = R32(0x8C854Cu);  // 0050CAB0 mov eax, [0x008C854C]
    Push(c, c.eax);  // 0050CAB5 push eax
    CallAt(c, 0x004FF580, 0x0050CABB);  // 0050CAB6 call 0x004FF580
    c.ecx = R32(0x8C8588u);  // 0050CABB mov ecx, [0x008C8588]
    Push(c, c.ecx);  // 0050CAC1 push ecx
    CallAt(c, 0x004FF5C0, 0x0050CAC7);  // 0050CAC2 call 0x004FF5C0
    c.edx = R32(0x8C8558u);  // 0050CAC7 mov edx, [0x008C8558]
    Push(c, c.edx);  // 0050CACD push edx
    CallAt(c, 0x004FF580, 0x0050CAD3);  // 0050CACE call 0x004FF580
    c.eax = R32(0x8C8594u);  // 0050CAD3 mov eax, [0x008C8594]
    Push(c, c.eax);  // 0050CAD8 push eax
    CallAt(c, 0x004FF5C0, 0x0050CADE);  // 0050CAD9 call 0x004FF5C0
    c.ecx = R32(0x8C85A0u);  // 0050CADE mov ecx, [0x008C85A0]
    Push(c, c.ecx);  // 0050CAE4 push ecx
    CallAt(c, 0x004FF5C0, 0x0050CAEA);  // 0050CAE5 call 0x004FF5C0
    c.edx = R32(0x8C8564u);  // 0050CAEA mov edx, [0x008C8564]
    Push(c, c.edx);  // 0050CAF0 push edx
    CallAt(c, 0x004FF580, 0x0050CAF6);  // 0050CAF1 call 0x004FF580
    c.eax = R32(0x8C85ACu);  // 0050CAF6 mov eax, [0x008C85AC]
    Push(c, c.eax);  // 0050CAFB push eax
    CallAt(c, 0x004FF5C0, 0x0050CB01);  // 0050CAFC call 0x004FF5C0
    c.ecx = R32(0x8C8570u);  // 0050CB01 mov ecx, [0x008C8570]
    Push(c, c.ecx);  // 0050CB07 push ecx
    CallAt(c, 0x004FF580, 0x0050CB0D);  // 0050CB08 call 0x004FF580
    c.edx = R32(0x8C85B8u);  // 0050CB0D mov edx, [0x008C85B8]
    Push(c, c.edx);  // 0050CB13 push edx
    CallAt(c, 0x004FF5C0, 0x0050CB19);  // 0050CB14 call 0x004FF5C0
    Push(c, 0x40E66666u);  // 0050CB19 push 0x40E66666
    CallAt(c, 0x0011E4F0, 0x0050CB23);  // 0050CB1E call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0050CB23 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x28u;  // 0050CB28 add esp, 0x28
    if (c.eax != 0) {  // 0050CB2D jz 0x0050CB34
        c.eax = c.eax + 0x4u;  // 0050CB2F add eax, 0x04
        goto loc_0050CB36;  // 0050CB32 jmp 0x0050CB36
    }
    c.eax = 0u;  // 0050CB34 xor eax, eax
loc_0050CB36:
    c.eax = R32(c.eax);  // 0050CB36 mov eax, [eax]
    Push(c, c.ecx);  // 0050CB38 push ecx
    c.ecx = c.esp;  // 0050CB39 mov ecx, esp
    Push(c, 0x508A90u);  // 0050CB3B push 0x508A90
    Push(c, 0x0u);  // 0050CB40 push 0x00
    Push(c, 0x0u);  // 0050CB42 push 0x00
    Push(c, 0x0u);  // 0050CB44 push 0x00
    Push(c, 0x0u);  // 0050CB46 push 0x00
    W32(c.ecx, c.eax);  // 0050CB48 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0050CB4F);  // 0050CB4A call 0x0011A910
    c.ecx = R32(0x8C85C4u);  // 0050CB4F mov ecx, [0x008C85C4]
    Push(c, c.ecx);  // 0050CB55 push ecx
    CallAt(c, 0x004FF5C0, 0x0050CB5B);  // 0050CB56 call 0x004FF5C0
    Push(c, 0x40000000u);  // 0050CB5B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0050CB65);  // 0050CB60 call 0x0011E4F0
    c.edx = R32(0x8C85D0u);  // 0050CB65 mov edx, [0x008C85D0]
    Push(c, c.edx);  // 0050CB6B push edx
    CallAt(c, 0x004FF5C0, 0x0050CB71);  // 0050CB6C call 0x004FF5C0
    Push(c, 0x40A9999Au);  // 0050CB71 push 0x40A9999A
    CallAt(c, 0x0011E4F0, 0x0050CB7B);  // 0050CB76 call 0x0011E4F0
    c.eax = R32(0x8C857Cu);  // 0050CB7B mov eax, [0x008C857C]
    c.esp = c.esp + 0x28u;  // 0050CB80 add esp, 0x28
    W32(c.esp + 0x4u, c.eax);  // 0050CB83 mov [esp+0x04], eax
    return Jump(c, 0x004FF580);  // 0050CB87 jmp 0x004FF580
}

// BroLvl_kasserine_pass_Event6EngineersDone_RunOn_527740 (00527740): a piece of BroLvl_kasserine_pass_Event6EngineersDone (+0x470); calls BroLvl_kasserine_pass_WaitOnObject_4FB4F0, Scr_AddThreadImport
void BroLvl_kasserine_pass_Event6EngineersDone_RunOn_527740(X86Context& c) {
    Push(c, c.ecx);  // 00527740 push ecx
    c.eax = 0x3u;  // 00527741 mov eax, 0x03
    c.ecx = c.esp;  // 00527746 mov ecx, esp
    Push(c, c.eax);  // 00527748 push eax
    W8(c.ecx, uint8_t(0x0u));  // 00527749 mov byte ptr [ecx], 0x00
    CallAt(c, 0x004FB4F0, 0x00527751);  // 0052774C call 0x004FB4F0
    c.eax = R32(0x921DBCu);  // 00527751 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00527756 add esp, 0x08
    if (c.eax != 0) {  // 0052775B jz 0x00527762
        c.ecx = c.eax + 0x4u;  // 0052775D lea ecx, [eax+0x04]
        goto loc_00527764;  // 00527760 jmp 0x00527764
    }
    c.ecx = 0u;  // 00527762 xor ecx, ecx
loc_00527764:
    Push(c, c.ecx);  // 00527764 push ecx
    c.ecx = R32(c.ecx);  // 00527765 mov ecx, [ecx]
    c.eax = c.esp;  // 00527767 mov eax, esp
    Push(c, 0x5160A0u);  // 00527769 push 0x5160A0
    Push(c, 0x0u);  // 0052776E push 0x00
    Push(c, 0x0u);  // 00527770 push 0x00
    Push(c, 0x0u);  // 00527772 push 0x00
    Push(c, 0x0u);  // 00527774 push 0x00
    W32(c.eax, c.ecx);  // 00527776 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0052777D);  // 00527778 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 0052777D mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00527782 add esp, 0x18
    if (c.eax != 0) {  // 00527787 jz 0x0052778E
        c.ecx = c.eax + 0x4u;  // 00527789 lea ecx, [eax+0x04]
        goto loc_00527790;  // 0052778C jmp 0x00527790
    }
    c.ecx = 0u;  // 0052778E xor ecx, ecx
loc_00527790:
    c.edx = R32(c.ecx);  // 00527790 mov edx, [ecx]
    Push(c, c.ecx);  // 00527792 push ecx
    c.eax = c.esp;  // 00527793 mov eax, esp
    Push(c, 0x526090u);  // 00527795 push 0x526090
    Push(c, 0x0u);  // 0052779A push 0x00
    Push(c, 0x0u);  // 0052779C push 0x00
    Push(c, 0x0u);  // 0052779E push 0x00
    Push(c, 0x0u);  // 005277A0 push 0x00
    W32(c.eax, c.edx);  // 005277A2 mov [eax], edx
    CallAt(c, 0x0011A910, 0x005277A9);  // 005277A4 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 005277A9 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005277AE add esp, 0x18
    if (c.eax != 0) {  // 005277B3 jz 0x005277BA
        c.eax = c.eax + 0x4u;  // 005277B5 add eax, 0x04
        goto loc_005277BC;  // 005277B8 jmp 0x005277BC
    }
    c.eax = 0u;  // 005277BA xor eax, eax
loc_005277BC:
    c.eax = R32(c.eax);  // 005277BC mov eax, [eax]
    Push(c, c.ecx);  // 005277BE push ecx
    c.ecx = c.esp;  // 005277BF mov ecx, esp
    Push(c, 0x511160u);  // 005277C1 push 0x511160
    Push(c, 0x0u);  // 005277C6 push 0x00
    Push(c, 0x0u);  // 005277C8 push 0x00
    Push(c, 0x0u);  // 005277CA push 0x00
    Push(c, 0x0u);  // 005277CC push 0x00
    W32(c.ecx, c.eax);  // 005277CE mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005277D5);  // 005277D0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005277D5 add esp, 0x18
    return Ret(c);  // 005277D8 ret
}

// BroLvl_kasserine_pass_Scr_CallThread_ent_ent_str_pathnode_KASSPASS_WaitFrames_52CFD0 (0052CFD0): calls AeThreadFunctor4_ent_u_str_u_KASSPASS_Ctor, Scr_WaitFrames; the script interface's 0x922928, 0x922168, 0x92218C; an SEH frame
void BroLvl_kasserine_pass_Scr_CallThread_ent_ent_str_pathnode_KASSPASS_WaitFrames_52CFD0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052CFD0 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052CFD2 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052CFD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052CFDD push eax
    W32(c.fs_base, c.esp);  // 0052CFDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052CFE5 push ecx
    Push(c, 0x18u);  // 0052CFE6 push 0x18
    CallAt(c, R32(0x922928u), 0x0052CFEE);  // 0052CFE8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052CFEE add esp, 0x04
    W32(c.esp, c.eax);  // 0052CFF1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052CFF6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052CFFE jz 0x0052D022
        c.ecx = R32(c.esp + 0x34u);  // 0052D000 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0052D004 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0052D008 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0052D009 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0052D00D push edx
        Push(c, c.ecx);  // 0052D00E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0052D00F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0052D013 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0052D017 push edx
        Push(c, c.ecx);  // 0052D018 push ecx
        c.ecx = c.eax;  // 0052D019 mov ecx, eax
        CallAt(c, 0x0052C0E0, 0x0052D020);  // 0052D01B call 0x0052C0E0
        goto loc_0052D024;  // 0052D020 jmp 0x0052D024
    }
    c.eax = 0u;  // 0052D022 xor eax, eax
loc_0052D024:
    c.edx = R32(c.esp + 0x14u);  // 0052D024 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0052D028 mov ecx, [esp+0x20]
    Push(c, c.esi);  // 0052D02C push esi
    Push(c, c.edx);  // 0052D02D push edx
    c.edx = R32(c.esp + 0x24u);  // 0052D02E mov edx, [esp+0x24]
    Push(c, c.eax);  // 0052D032 push eax
    c.eax = R32(c.esp + 0x34u);  // 0052D033 mov eax, [esp+0x34]
    Push(c, c.eax);  // 0052D037 push eax
    c.eax = R32(c.esp + 0x28u);  // 0052D038 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 0052D03C push ecx
    Push(c, c.edx);  // 0052D03D push edx
    Push(c, c.eax);  // 0052D03E push eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0052D03F mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(0x922168u), 0x0052D04D);  // 0052D047 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0052D04D add esp, 0x18
    c.esi = c.eax;  // 0052D050 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0052D058);  // 0052D052 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0052D05A jz 0x0052D066
        Push(c, 0x0u);  // 0052D05C push 0x00
        CallAt(c, 0x0011E540, 0x0052D063);  // 0052D05E call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0052D063 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0052D066 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0052D06A mov eax, esi
    c.esi = Pop(c);  // 0052D06C pop esi
    W32(c.fs_base, c.ecx);  // 0052D06D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052D074 add esp, 0x10
    return Ret(c);  // 0052D077 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EB7D0) { decomp::BroLvl_kasserine_pass_Wait_4EB7D0(ctx); }
DECOMP_FUNC(004EB960) { decomp::BroLvl_kasserine_pass_Wait_4EB960(ctx); }
DECOMP_FUNC(004EDF30) { decomp::BroLvl_kasserine_pass_WaitTill_4EDF30(ctx); }
DECOMP_FUNC(004EFA40) { decomp::BroLvl_kasserine_pass_Wait_4EFA40(ctx); }
DECOMP_FUNC(004EFB30) { decomp::BroLvl_kasserine_pass_WaitNotify_4EFB30(ctx); }
DECOMP_FUNC(004EFC20) { decomp::BroLvl_kasserine_pass_RunOnLoop_4EFC20(ctx); }
DECOMP_FUNC(004EFE20) { decomp::BroLvl_kasserine_pass_WaitOnObject_4EFE20(ctx); }
DECOMP_FUNC(004F00B0) { decomp::BroLvl_kasserine_pass_Wait_4F00B0(ctx); }
DECOMP_FUNC(004F0270) { decomp::BroLvl_kasserine_pass_WaitNotify_4F0270(ctx); }
DECOMP_FUNC(004F17C0) { decomp::BroLvl_kasserine_pass_RunOn_4F17C0(ctx); }
DECOMP_FUNC(004F4FC0) { decomp::BroLvl_kasserine_pass_WaitNotify_4F4FC0(ctx); }
DECOMP_FUNC(004F6380) { decomp::BroLvl_kasserine_pass_WaitTill_4F6380(ctx); }
DECOMP_FUNC(004FBE60) { decomp::BroLvl_kasserine_pass_RunOn_4FBE60(ctx); }
DECOMP_FUNC(004FBF60) { decomp::BroLvl_kasserine_pass_WaitTill_4FBF60(ctx); }
DECOMP_FUNC(004FF360) { decomp::BroLvl_kasserine_pass_RunOnLoop_4FF360(ctx); }
DECOMP_FUNC(00501750) { decomp::BroLvl_kasserine_pass_ev3_KillTehEnemies_Wait_501750(ctx); }
DECOMP_FUNC(0050C1E0) { decomp::BroLvl_kasserine_pass_RunOn_50C1E0(ctx); }
DECOMP_FUNC(0050CAB0) { decomp::BroLvl_kasserine_pass_Event1RoadGuy_Wait_50CAB0(ctx); }
DECOMP_FUNC(00527740) { decomp::BroLvl_kasserine_pass_Event6EngineersDone_RunOn_527740(ctx); }
DECOMP_FUNC(0052CFD0) { decomp::BroLvl_kasserine_pass_Scr_CallThread_ent_ent_str_pathnode_KASSPASS_WaitFrames_52CFD0(ctx); }
