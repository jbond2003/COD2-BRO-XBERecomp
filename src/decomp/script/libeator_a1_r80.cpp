// script / LIBEATOR mission section, agent 1 round 80: libeator level script functions (one per code shape; the functions of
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

// BroLvl_liberator_BombWaterImpact_2_WaitTill_570F20 (00570F20): the texts script_origin, impact_bomb_water_ns; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_06ED1731_IsDefined_LIBEATOR, ScrField_06ED1732_IsDefined_LIBEATOR, ScrField_06ED1733_IsDefined_LIBEATOR, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9221F4, 0x922540, 0x9221DC; an SEH frame
void BroLvl_liberator_BombWaterImpact_2_WaitTill_570F20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00570F20 push 0xFFFFFFFF
    Push(c, 0x34C492u);  // 00570F22 push 0x34C492
    c.eax = R32(c.fs_base);  // 00570F27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00570F2D push eax
    W32(c.fs_base, c.esp);  // 00570F2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00570F35 sub esp, 0x20
    Push(c, c.ebx);  // 00570F38 push ebx
    Push(c, c.esi);  // 00570F39 push esi
    Push(c, c.edi);  // 00570F3A push edi
    c.edi = R32(c.esp + 0x40u);  // 00570F3B mov edi, [esp+0x40]
    c.eax = 0x80CECB27u;  // 00570F3F mov eax, 0x80CECB27
    Push(c, c.eax);  // 00570F44 push eax
    Push(c, c.ecx);  // 00570F45 push ecx
    c.eax = c.esp;  // 00570F46 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00570F48 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00570F4C mov [eax], edi
    CallAt(c, 0x0011E570, 0x00570F53);  // 00570F4E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00570F53 add esp, 0x08
    Push(c, 0x83AB88u);  // 00570F56 push 0x83AB88
    c.ecx = c.esp + 0x44u;  // 00570F5B lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x00570F64);  // 00570F5F call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 00570F64 lea eax, [esp+0x20]
    Push(c, c.edi);  // 00570F68 push edi
    Push(c, c.eax);  // 00570F69 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 00570F6A mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922B20u), 0x00570F78);  // 00570F72 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00570F78 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00570F7A mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00570F7E mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00570F81 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00570F85 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00570F88 push 0x00
    c.ecx = c.esp + 0x20u;  // 00570F8A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00570F8E push ecx
    c.edx = c.esp + 0x50u;  // 00570F8F lea edx, [esp+0x50]
    Push(c, c.edx);  // 00570F93 push edx
    W32(c.esp + 0x30u, c.eax);  // 00570F94 mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x00570F9E);  // 00570F98 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00570F9E add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 00570FA1 lea ecx, [esp+0x40]
    c.ebx = c.eax;  // 00570FA5 mov ebx, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00570FA7 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00570FB4);  // 00570FAF call 0x0011D640
    Push(c, c.ecx);  // 00570FB4 push ecx
    c.eax = c.esp;  // 00570FB5 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00570FB7 mov [esp+0x44], esp
    c.esi = c.esp + 0x44u;  // 00570FBB lea esi, [esp+0x44]
    W32(c.eax, c.edi);  // 00570FBF mov [eax], edi
    CallAt(c, 0x0056AE40, 0x00570FC6);  // 00570FC1 call 0x0056AE40
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00570FC6 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00570FC8 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 00570FCD jz 0x00571011
        Push(c, c.edi);  // 00570FCF push edi
        CallAt(c, 0x0011DB20, 0x00570FD5);  // 00570FD0 call 0x0011DB20
        c.esi = c.eax;  // 00570FD5 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00570FD7 add esp, 0x04
        if (c.esi == 0) {  // 00570FDC jnz 0x00570FE3
            c.esi = 0x922E94u;  // 00570FDE mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00570FE3 push 0x3768B8
        c.ecx = c.esi;  // 00570FE8 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00570FEF);  // 00570FEA call 0x0011DB70
        if (c.eax == 0) {  // 00570FF1 jnz 0x00571005
            c.eax = R32(0x922EC0u);  // 00570FF3 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00570FF8 push eax
            Push(c, 0x3768B8u);  // 00570FF9 push 0x3768B8
            c.ecx = c.esi;  // 00570FFE mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00571005);  // 00571000 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00571005 mov eax, [eax]
        Push(c, c.eax);  // 00571007 push eax
        CallAt(c, R32(0x9221F4u), 0x0057100E);  // 00571008 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0057100E add esp, 0x04
    }
    Push(c, c.ecx);  // 00571011 push ecx
    c.eax = c.esp;  // 00571012 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00571014 mov [esp+0x44], esp
    c.esi = c.esp + 0x44u;  // 00571018 lea esi, [esp+0x44]
    W32(c.eax, c.edi);  // 0057101C mov [eax], edi
    CallAt(c, 0x0056A9C0, 0x00571023);  // 0057101E call 0x0056A9C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00571023 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00571025 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0057102A jz 0x0057106E
        Push(c, c.edi);  // 0057102C push edi
        CallAt(c, 0x0011DB20, 0x00571032);  // 0057102D call 0x0011DB20
        c.esi = c.eax;  // 00571032 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00571034 add esp, 0x04
        if (c.esi == 0) {  // 00571039 jnz 0x00571040
            c.esi = 0x922E94u;  // 0057103B mov esi, 0x922E94
        }
        Push(c, 0x6ED1731u);  // 00571040 push 0x6ED1731
        c.ecx = c.esi;  // 00571045 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057104C);  // 00571047 call 0x0011DB70
        if (c.eax == 0) {  // 0057104E jnz 0x00571062
            c.eax = R32(0x922EC0u);  // 00571050 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00571055 push eax
            Push(c, 0x6ED1731u);  // 00571056 push 0x6ED1731
            c.ecx = c.esi;  // 0057105B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00571062);  // 0057105D call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00571062 mov eax, [eax]
        Push(c, c.eax);  // 00571064 push eax
        CallAt(c, R32(0x9221F4u), 0x0057106B);  // 00571065 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0057106B add esp, 0x04
    }
    Push(c, c.ecx);  // 0057106E push ecx
    c.eax = c.esp;  // 0057106F mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00571071 mov [esp+0x44], esp
    c.esi = c.esp + 0x44u;  // 00571075 lea esi, [esp+0x44]
    W32(c.eax, c.edi);  // 00571079 mov [eax], edi
    CallAt(c, 0x0056AAB0, 0x00571080);  // 0057107B call 0x0056AAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00571080 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00571082 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00571087 jz 0x005710CB
        Push(c, c.edi);  // 00571089 push edi
        CallAt(c, 0x0011DB20, 0x0057108F);  // 0057108A call 0x0011DB20
        c.esi = c.eax;  // 0057108F mov esi, eax
        c.esp = c.esp + 0x4u;  // 00571091 add esp, 0x04
        if (c.esi == 0) {  // 00571096 jnz 0x0057109D
            c.esi = 0x922E94u;  // 00571098 mov esi, 0x922E94
        }
        Push(c, 0x6ED1732u);  // 0057109D push 0x6ED1732
        c.ecx = c.esi;  // 005710A2 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005710A9);  // 005710A4 call 0x0011DB70
        if (c.eax == 0) {  // 005710AB jnz 0x005710BF
            c.eax = R32(0x922EC0u);  // 005710AD mov eax, [0x00922EC0]
            Push(c, c.eax);  // 005710B2 push eax
            Push(c, 0x6ED1732u);  // 005710B3 push 0x6ED1732
            c.ecx = c.esi;  // 005710B8 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x005710BF);  // 005710BA call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 005710BF mov eax, [eax]
        Push(c, c.eax);  // 005710C1 push eax
        CallAt(c, R32(0x9221F4u), 0x005710C8);  // 005710C2 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 005710C8 add esp, 0x04
    }
    Push(c, c.ecx);  // 005710CB push ecx
    c.eax = c.esp;  // 005710CC mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005710CE mov [esp+0x44], esp
    c.esi = c.esp + 0x44u;  // 005710D2 lea esi, [esp+0x44]
    W32(c.eax, c.edi);  // 005710D6 mov [eax], edi
    CallAt(c, 0x0056B150, 0x005710DD);  // 005710D8 call 0x0056B150
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005710DD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005710DF add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005710E4 jz 0x00571128
        Push(c, c.edi);  // 005710E6 push edi
        CallAt(c, 0x0011DB20, 0x005710EC);  // 005710E7 call 0x0011DB20
        c.esi = c.eax;  // 005710EC mov esi, eax
        c.esp = c.esp + 0x4u;  // 005710EE add esp, 0x04
        if (c.esi == 0) {  // 005710F3 jnz 0x005710FA
            c.esi = 0x922E94u;  // 005710F5 mov esi, 0x922E94
        }
        Push(c, 0x6ED1733u);  // 005710FA push 0x6ED1733
        c.ecx = c.esi;  // 005710FF mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00571106);  // 00571101 call 0x0011DB70
        if (c.eax == 0) {  // 00571108 jnz 0x0057111C
            c.eax = R32(0x922EC0u);  // 0057110A mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057110F push eax
            Push(c, 0x6ED1733u);  // 00571110 push 0x6ED1733
            c.ecx = c.esi;  // 00571115 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0057111C);  // 00571117 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0057111C mov eax, [eax]
        Push(c, c.eax);  // 0057111E push eax
        CallAt(c, R32(0x9221F4u), 0x00571125);  // 0057111F call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00571125 add esp, 0x04
    }
    Push(c, c.edi);  // 00571128 push edi
    CallAt(c, R32(0x922540u), 0x0057112F);  // 00571129 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0057112F add esp, 0x04
    Push(c, 0x8057ACu);  // 00571132 push 0x8057AC
    c.ecx = c.esp + 0x10u;  // 00571137 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00571140);  // 0057113B call 0x0011EB50
    Push(c, 0x0u);  // 00571140 push 0x00
    Push(c, 0x0u);  // 00571142 push 0x00
    Push(c, 0x0u);  // 00571144 push 0x00
    c.eax = c.esp + 0x18u;  // 00571146 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0057114A push eax
    Push(c, c.ebx);  // 0057114B push ebx
    W32(c.esp + 0x48u, 0x1u);  // 0057114C mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9221DCu), 0x0057115A);  // 00571154 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0057115A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0057115D lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00571161 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057116E);  // 00571169 call 0x0011D640
    Push(c, 0x3F800000u);  // 0057116E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00571178);  // 00571173 call 0x0011E4F0
    Push(c, c.ebx);  // 00571178 push ebx
    CallAt(c, R32(0x922540u), 0x0057117F);  // 00571179 call [0x00922540]
    c.ecx = R32(c.esp + 0x34u);  // 0057117F mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00571183 add esp, 0x08
    c.edi = Pop(c);  // 00571186 pop edi
    c.esi = Pop(c);  // 00571187 pop esi
    W32(c.fs_base, c.ecx);  // 00571188 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057118F pop ebx
    c.esp = c.esp + 0x2Cu;  // 00571190 add esp, 0x2C
    return Ret(c);  // 00571193 ret
}

// BroLvl_liberator_WaitLoop_573600 (00573600): a piece of FUN_00572f90 (+0x670); the texts Fighter_Attack_1, Fighter_Attack_2, Fighter_Attack_3, Fighter_Attack_4; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitTill; the script interface's 0x922188, 0x922B20, 0x922268, 0x9221DC; a loop; an SEH frame
void BroLvl_liberator_WaitLoop_573600(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00573600 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00573606 push 0xFFFFFFFF
    Push(c, 0x34C656u);  // 00573608 push 0x34C656
    Push(c, c.eax);  // 0057360D push eax
    W32(c.fs_base, c.esp);  // 0057360E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00573615 sub esp, 0x58
    Push(c, c.ebp);  // 00573618 push ebp
    Push(c, c.esi);  // 00573619 push esi
    Push(c, c.edi);  // 0057361A push edi
    c.edi = R32(c.esp + 0x74u);  // 0057361B mov edi, [esp+0x74]
    Push(c, 0x6730AE8u);  // 0057361F push 0x6730AE8
    Push(c, c.edi);  // 00573624 push edi
    CallAt(c, R32(0x922188u), 0x0057362B);  // 00573625 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0057362B add esp, 0x08
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0057362E or ebp, 0xFFFFFFFF
loc_00573631:
    Push(c, c.edi);  // 00573631 push edi
    CallAt(c, 0x0011DB20, 0x00573637);  // 00573632 call 0x0011DB20
    c.esi = c.eax;  // 00573637 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00573639 add esp, 0x04
    if (c.esi == 0) {  // 0057363E jnz 0x00573645
        c.esi = 0x922E94u;  // 00573640 mov esi, 0x922E94
    }
    Push(c, 0x8ECBBB75u);  // 00573645 push 0x8ECBBB75
    c.ecx = c.esi;  // 0057364A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00573651);  // 0057364C call 0x0011DB70
    if (c.eax == 0) {  // 00573653 jnz 0x0057366F
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00573655 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 0057365A mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 0057365E mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 00573662 push ecx
        Push(c, 0x8ECBBB75u);  // 00573663 push 0x8ECBBB75
        c.ecx = c.esi;  // 00573668 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057366F);  // 0057366A call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00573903;  // 00573672 jnz 0x00573903
    c.edx = R32(0x921E68u);  // 00573678 mov edx, [0x00921E68]
    Push(c, c.edx);  // 0057367E push edx
    c.eax = c.esp + 0x50u;  // 0057367F lea eax, [esp+0x50]
    Push(c, c.eax);  // 00573683 push eax
    CallAt(c, R32(0x922B20u), 0x0057368A);  // 00573684 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057368A mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0057368C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00573690 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00573693 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00573697 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 0057369A lea ecx, [esp+0x60]
    Push(c, c.edi);  // 0057369E push edi
    Push(c, c.ecx);  // 0057369F push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 005736A0 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x005736AA);  // 005736A4 call [0x00922B20]
    c.edx = R32(c.eax);  // 005736AA mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 005736AC mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 005736B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 005736B3 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 005736B7 mov edx, [eax+0x08]
    c.eax = c.esp + 0x44u;  // 005736BA lea eax, [esp+0x44]
    Push(c, c.eax);  // 005736BE push eax
    c.ecx = c.esp + 0x54u;  // 005736BF lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005736C3 push ecx
    W32(c.esp + 0x60u, c.edx);  // 005736C4 mov [esp+0x60], edx
    CallAt(c, R32(0x922268u), 0x005736CE);  // 005736C8 call [0x00922268]
    FstpF(c, c.esp + 0x38u);  // 005736CE fstp [esp+0x38]
    Push(c, c.edi);  // 005736D2 push edi
    CallAt(c, 0x0011DB20, 0x005736D8);  // 005736D3 call 0x0011DB20
    c.esi = c.eax;  // 005736D8 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 005736DA add esp, 0x1C
    if (c.esi == 0) {  // 005736DF jnz 0x005736E6
        c.esi = 0x922E94u;  // 005736E1 mov esi, 0x922E94
    }
    Push(c, 0x703296F4u);  // 005736E6 push 0x703296F4
    c.ecx = c.esi;  // 005736EB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005736F2);  // 005736ED call 0x0011DB70
    if (c.eax == 0) {  // 005736F4 jnz 0x00573715
        LoadSS(c, 0, R32(0x922EACu));  // 005736F6 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005736FE movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 00573704 mov edx, [esp+0x1C]
        Push(c, c.edx);  // 00573708 push edx
        Push(c, 0x703296F4u);  // 00573709 push 0x703296F4
        c.ecx = c.esi;  // 0057370E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00573715);  // 00573710 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00573715 mov eax, [eax]
    c.ecx = R32(c.esp + 0x20u);  // 00573717 mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 0057371B mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0057371F movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.ecx);  // 00573725 mov [esp+0x28], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 0057372E jbe 0x00573737
        c.eax = 0x1u;  // 00573730 mov eax, 0x01
        goto loc_00573739;  // 00573735 jmp 0x00573739
    }
    c.eax = 0u;  // 00573737 xor eax, eax
loc_00573739:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00573739 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00573744 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005738F1;  // 00573748 jnp 0x005738F1
    Push(c, c.edi);  // 0057374E push edi
    CallAt(c, 0x0011DB20, 0x00573754);  // 0057374F call 0x0011DB20
    c.esi = c.eax;  // 00573754 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00573756 add esp, 0x04
    if (c.esi == 0) {  // 0057375B jnz 0x00573762
        c.esi = 0x922E94u;  // 0057375D mov esi, 0x922E94
    }
    Push(c, 0x8ECBBB75u);  // 00573762 push 0x8ECBBB75
    c.ecx = c.esi;  // 00573767 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057376E);  // 00573769 call 0x0011DB70
    if (c.eax == 0) {  // 00573770 jnz 0x0057378D
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00573772 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.edx & 0xFF)));  // 00573778 mov byte ptr [esp+0x2C], dl
        c.eax = R32(c.esp + 0x2Cu);  // 0057377C mov eax, [esp+0x2C]
        Push(c, c.eax);  // 00573780 push eax
        Push(c, 0x8ECBBB75u);  // 00573781 push 0x8ECBBB75
        c.ecx = c.esi;  // 00573786 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057378D);  // 00573788 call 0x0011EA10
    }
    Push(c, c.edi);  // 0057378D push edi
    W8(c.eax, uint8_t(0x0u));  // 0057378E mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00573796);  // 00573791 call 0x0011DB20
    c.esi = c.eax;  // 00573796 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00573798 add esp, 0x04
    if (c.esi == 0) {  // 0057379D jnz 0x005737A4
        c.esi = 0x922E94u;  // 0057379F mov esi, 0x922E94
    }
    Push(c, 0x77C745B5u);  // 005737A4 push 0x77C745B5
    c.ecx = c.esi;  // 005737A9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005737B0);  // 005737AB call 0x0011DB70
    if (c.eax == 0) {  // 005737B2 jnz 0x005737C6
        c.eax = R32(0x922EC0u);  // 005737B4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005737B9 push eax
        Push(c, 0x77C745B5u);  // 005737BA push 0x77C745B5
        c.ecx = c.esi;  // 005737BF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005737C6);  // 005737C1 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005737C6 mov eax, [eax]
    if (c.eax > 0x3u) goto loc_005738AF;  // 005737CB jnbe 0x005738AF
    switch (R32(c.eax * 4 + 0x57392Cu)) {  // 005737D1 jmp [eax*4+0x57392C]
    case 0x5737D8u: goto loc_005737D8;
    case 0x573812u: goto loc_00573812;
    case 0x573843u: goto loc_00573843;
    case 0x573874u: goto loc_00573874;
    default: return Jump(c, R32(c.eax * 4 + 0x57392Cu));
    }
loc_005737D8:
    Push(c, 0x805A4Cu);  // 005737D8 push 0x805A4C
    c.ecx = c.esp + 0x78u;  // 005737DD lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x005737E6);  // 005737E1 call 0x0011EB50
    Push(c, 0x0u);  // 005737E6 push 0x00
    Push(c, 0x0u);  // 005737E8 push 0x00
    Push(c, 0x0u);  // 005737EA push 0x00
    c.ecx = c.esp + 0x80u;  // 005737EC lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 005737F3 push ecx
    Push(c, c.edi);  // 005737F4 push edi
    W32(c.esp + 0x80u, 0x0u);  // 005737F5 mov dword ptr [esp+0x80], 0x00
    CallAt(c, R32(0x9221DCu), 0x00573806);  // 00573800 call [0x009221DC]
    c.ecx = c.esp + 0x88u;  // 00573806 lea ecx, [esp+0x88]
    goto loc_005738A3;  // 0057380D jmp 0x005738A3
loc_00573812:
    Push(c, 0x805A38u);  // 00573812 push 0x805A38
    c.ecx = c.esp + 0x10u;  // 00573817 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00573820);  // 0057381B call 0x0011EB50
    Push(c, 0x0u);  // 00573820 push 0x00
    Push(c, 0x0u);  // 00573822 push 0x00
    Push(c, 0x0u);  // 00573824 push 0x00
    c.edx = c.esp + 0x18u;  // 00573826 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0057382A push edx
    Push(c, c.edi);  // 0057382B push edi
    W32(c.esp + 0x80u, 0x1u);  // 0057382C mov dword ptr [esp+0x80], 0x01
    CallAt(c, R32(0x9221DCu), 0x0057383D);  // 00573837 call [0x009221DC]
    c.ecx = c.esp + 0x20u;  // 0057383D lea ecx, [esp+0x20]
    goto loc_005738A3;  // 00573841 jmp 0x005738A3
loc_00573843:
    Push(c, 0x805A24u);  // 00573843 push 0x805A24
    c.ecx = c.esp + 0x14u;  // 00573848 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00573851);  // 0057384C call 0x0011EB50
    Push(c, 0x0u);  // 00573851 push 0x00
    Push(c, 0x0u);  // 00573853 push 0x00
    Push(c, 0x0u);  // 00573855 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00573857 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0057385B push eax
    Push(c, c.edi);  // 0057385C push edi
    W32(c.esp + 0x80u, 0x2u);  // 0057385D mov dword ptr [esp+0x80], 0x02
    CallAt(c, R32(0x9221DCu), 0x0057386E);  // 00573868 call [0x009221DC]
    c.ecx = c.esp + 0x24u;  // 0057386E lea ecx, [esp+0x24]
    goto loc_005738A3;  // 00573872 jmp 0x005738A3
loc_00573874:
    Push(c, 0x805A10u);  // 00573874 push 0x805A10
    c.ecx = c.esp + 0x18u;  // 00573879 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00573882);  // 0057387D call 0x0011EB50
    Push(c, 0x0u);  // 00573882 push 0x00
    Push(c, 0x0u);  // 00573884 push 0x00
    Push(c, 0x0u);  // 00573886 push 0x00
    c.ecx = c.esp + 0x20u;  // 00573888 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0057388C push ecx
    Push(c, c.edi);  // 0057388D push edi
    W32(c.esp + 0x80u, 0x3u);  // 0057388E mov dword ptr [esp+0x80], 0x03
    CallAt(c, R32(0x9221DCu), 0x0057389F);  // 00573899 call [0x009221DC]
    c.ecx = c.esp + 0x28u;  // 0057389F lea ecx, [esp+0x28]
loc_005738A3:
    c.esp = c.esp + 0x14u;  // 005738A3 add esp, 0x14
    W32(c.esp + 0x6Cu, c.ebp);  // 005738A6 mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x005738AF);  // 005738AA call 0x0011D640
loc_005738AF:
    Push(c, c.edi);  // 005738AF push edi
    CallAt(c, 0x0011DB20, 0x005738B5);  // 005738B0 call 0x0011DB20
    c.esi = c.eax;  // 005738B5 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005738B7 add esp, 0x04
    if (c.esi == 0) {  // 005738BC jnz 0x005738C3
        c.esi = 0x922E94u;  // 005738BE mov esi, 0x922E94
    }
    Push(c, 0x8ECBBB75u);  // 005738C3 push 0x8ECBBB75
    c.ecx = c.esi;  // 005738C8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005738CF);  // 005738CA call 0x0011DB70
    if (c.eax == 0) {  // 005738D1 jnz 0x005738EE
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005738D3 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x30u, uint8_t((c.edx & 0xFF)));  // 005738D9 mov byte ptr [esp+0x30], dl
        c.eax = R32(c.esp + 0x30u);  // 005738DD mov eax, [esp+0x30]
        Push(c, c.eax);  // 005738E1 push eax
        Push(c, 0x8ECBBB75u);  // 005738E2 push 0x8ECBBB75
        c.ecx = c.esi;  // 005738E7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005738EE);  // 005738E9 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 005738EE mov byte ptr [eax], 0x01
loc_005738F1:
    Push(c, 0x3E800000u);  // 005738F1 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005738FB);  // 005738F6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005738FB add esp, 0x04
    goto loc_00573631;  // 005738FE jmp 0x00573631
loc_00573903:
    c.eax = 0x9A73C1C0u;  // 00573903 mov eax, 0x9A73C1C0
    Push(c, c.eax);  // 00573908 push eax
    Push(c, c.ecx);  // 00573909 push ecx
    c.eax = c.esp;  // 0057390A mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 0057390C mov [esp+0x7C], esp
    W32(c.eax, c.edi);  // 00573910 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00573917);  // 00573912 call 0x0011E570
    c.ecx = R32(c.esp + 0x6Cu);  // 00573917 mov ecx, [esp+0x6C]
    c.esp = c.esp + 0x8u;  // 0057391B add esp, 0x08
    c.edi = Pop(c);  // 0057391E pop edi
    c.esi = Pop(c);  // 0057391F pop esi
    W32(c.fs_base, c.ecx);  // 00573920 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00573927 pop ebp
    c.esp = c.esp + 0x64u;  // 00573928 add esp, 0x64
    return Ret(c);  // 0057392B ret
}

// BroLvl_liberator_WaitLoop_574160 (00574160): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitFrames; the script interface's 0x922188, 0x92250C, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x9224FC, 0x922928, 0x92216C, 0x92222C, 0x9227A8; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitLoop_574160(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00574160 push 0xFFFFFFFF
    Push(c, 0x34C67Du);  // 00574162 push 0x34C67D
    c.eax = R32(c.fs_base);  // 00574167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057416D push eax
    W32(c.fs_base, c.esp);  // 0057416E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB4u;  // 00574175 sub esp, 0xB4
    c.eax = R32(0x921E54u);  // 0057417B mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0x8ACu);  // 00574180 mov eax, [eax+0x8AC]
    Push(c, c.esi);  // 00574186 push esi
    Push(c, c.edi);  // 00574187 push edi
    Push(c, 0xD38C9EE3u);  // 00574188 push 0xD38C9EE3
    Push(c, c.eax);  // 0057418D push eax
    CallAt(c, R32(0x922188u), 0x00574194);  // 0057418E call [0x00922188]
    c.ecx = R32(0x921E54u);  // 00574194 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0x8ACu);  // 0057419A mov eax, [ecx+0x8AC]
    Push(c, c.eax);  // 005741A0 push eax
    CallAt(c, R32(0x92250Cu), 0x005741A7);  // 005741A1 call [0x0092250C]
    c.esp = c.esp + 0xCu;  // 005741A7 add esp, 0x0C
    Push(c, 0x83AB88u);  // 005741AA push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 005741AF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005741B8);  // 005741B3 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 005741B8 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8ACu);  // 005741BE mov eax, [edx+0x8AC]
    Push(c, c.eax);  // 005741C4 push eax
    c.ecx = c.esp + 0x24u;  // 005741C5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005741C9 push ecx
    W32(c.esp + 0xCCu, 0x0u);  // 005741CA mov dword ptr [esp+0xCC], 0x00
    CallAt(c, R32(0x922B20u), 0x005741DB);  // 005741D5 call [0x00922B20]
    c.edx = R32(c.eax);  // 005741DB mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 005741DD mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005741E1 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 005741E4 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 005741E8 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005741EB push 0x00
    c.eax = c.esp + 0x20u;  // 005741ED lea eax, [esp+0x20]
    Push(c, c.eax);  // 005741F1 push eax
    c.ecx = c.esp + 0x18u;  // 005741F2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005741F6 push ecx
    W32(c.esp + 0x30u, c.edx);  // 005741F7 mov [esp+0x30], edx
    CallAt(c, R32(0x9222F0u), 0x00574201);  // 005741FB call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00574201 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00574204 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00574208 mov esi, eax
    W32(c.esp + 0xC4u, 0xFFFFFFFFu);  // 0057420A mov dword ptr [esp+0xC4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057421A);  // 00574215 call 0x0011D640
    c.edx = R32(0x921E54u);  // 0057421A mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8ACu);  // 00574220 mov eax, [edx+0x8AC]
    Push(c, c.eax);  // 00574226 push eax
    c.ecx = c.esp + 0x24u;  // 00574227 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0057422B push ecx
    CallAt(c, R32(0x922BA0u), 0x00574232);  // 0057422C call [0x00922BA0]
    Push(c, c.ecx);  // 00574232 push ecx
    c.ecx = R32(c.eax);  // 00574233 mov ecx, [eax]
    c.edx = c.esp;  // 00574235 mov edx, esp
    W32(c.edx, c.ecx);  // 00574237 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00574239 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0057423C mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0057423F mov [edx+0x04], ecx
    Push(c, c.esi);  // 00574242 push esi
    W32(c.edx + 0x8u, c.eax);  // 00574243 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0057424C);  // 00574246 call [0x00922BA4]
    c.ecx = R32(0x921E54u);  // 0057424C mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8ACu);  // 00574252 mov edx, [ecx+0x8AC]
    Push(c, c.esi);  // 00574258 push esi
    Push(c, c.edx);  // 00574259 push edx
    CallAt(c, R32(0x9224FCu), 0x00574260);  // 0057425A call [0x009224FC]
    c.eax = R32(0x921E54u);  // 00574260 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 00574265 add esp, 0x18
    if (c.eax != 0) {  // 0057426A jz 0x00574271
        c.eax = c.eax + 0x4u;  // 0057426C add eax, 0x04
        goto loc_00574273;  // 0057426F jmp 0x00574273
    }
    c.eax = 0u;  // 00574271 xor eax, eax
loc_00574273:
    c.edi = R32(c.eax);  // 00574273 mov edi, [eax]
    Push(c, 0x10u);  // 00574275 push 0x10
    CallAt(c, R32(0x922928u), 0x0057427D);  // 00574277 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057427D add esp, 0x04
    if (c.eax != 0) {  // 00574282 jz 0x00574299
        W32(c.eax, 0x7F4A28u);  // 00574284 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x567490u);  // 0057428A mov dword ptr [eax+0x04], 0x567490
        W32(c.eax + 0x8u, c.edi);  // 00574291 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00574294 mov [eax+0x0C], esi
        goto loc_0057429B;  // 00574297 jmp 0x0057429B
    }
    c.eax = 0u;  // 00574299 xor eax, eax
loc_0057429B:
    Push(c, 0x0u);  // 0057429B push 0x00
    Push(c, c.eax);  // 0057429D push eax
    Push(c, c.edi);  // 0057429E push edi
    Push(c, 0x0u);  // 0057429F push 0x00
    Push(c, 0x0u);  // 005742A1 push 0x00
    Push(c, 0x0u);  // 005742A3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005742AB);  // 005742A5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005742AB add esp, 0x18
    c.edi = c.edi;  // 005742AE mov edi, edi
loc_005742B0:
    Push(c, 0x2u);  // 005742B0 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005742B8);  // 005742B2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005742B8 add esp, 0x04
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 005742BB sub eax, 0x00
    if (ua != ub) {  // 005742BE jz 0x00574398
        c.eax = c.eax - 1u;  // 005742C4 dec eax
        if (c.eax != 0) goto loc_005744D4;  // 005742C5 jnz 0x005744D4
        Push(c, 0xAAu);  // 005742CB push 0xAA
        CallAt(c, R32(0x92222Cu), 0x005742D6);  // 005742D0 call [0x0092222C]
        c.eax = c.eax + 0xAu;  // 005742D6 add eax, 0x0A
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 005742D9 cvtsi2ss xmm0, eax
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005742DD movss [esp+0x0C], xmm0
        c.eax = R32(c.esp + 0xCu);  // 005742E3 mov eax, [esp+0x0C]
        W32(c.esp + 0x10u, c.eax);  // 005742E7 mov [esp+0x10], eax
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 005742EB movss xmm0, dword ptr [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x805A74u);  // 005742F1 mulss xmm0, [0x00805A74]
        c.ecx = c.esp + 0x78u;  // 005742F9 lea ecx, [esp+0x78]
        Push(c, c.esi);  // 005742FD push esi
        Push(c, c.ecx);  // 005742FE push ecx
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005742FF movss [esp+0x1C], xmm0
        CallAt(c, R32(0x922BA0u), 0x0057430B);  // 00574305 call [0x00922BA0]
        c.edx = R32(c.eax);  // 0057430B mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0057430D mov ecx, [eax+0x04]
        W32(c.esp + 0x5Cu, c.edx);  // 00574310 mov [esp+0x5C], edx
        c.edx = R32(c.eax + 0x8u);  // 00574314 mov edx, [eax+0x08]
        c.eax = c.esp + 0x98u;  // 00574317 lea eax, [esp+0x98]
        Push(c, c.esi);  // 0057431E push esi
        Push(c, c.eax);  // 0057431F push eax
        W32(c.esp + 0x68u, c.ecx);  // 00574320 mov [esp+0x68], ecx
        W32(c.esp + 0x6Cu, c.edx);  // 00574324 mov [esp+0x6C], edx
        CallAt(c, R32(0x922BA0u), 0x0057432E);  // 00574328 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 0057432E mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00574330 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00574333 mov eax, [eax+0x08]
        W32(c.esp + 0x4Cu, c.ecx);  // 00574336 mov [esp+0x4C], ecx
        c.ecx = c.esp + 0xB8u;  // 0057433A lea ecx, [esp+0xB8]
        Push(c, c.esi);  // 00574341 push esi
        Push(c, c.ecx);  // 00574342 push ecx
        W32(c.esp + 0x58u, c.edx);  // 00574343 mov [esp+0x58], edx
        W32(c.esp + 0x5Cu, c.eax);  // 00574347 mov [esp+0x5C], eax
        CallAt(c, R32(0x922BA0u), 0x00574351);  // 0057434B call [0x00922BA0]
        c.edx = R32(c.eax);  // 00574351 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 00574353 mov ecx, [eax+0x04]
        W32(c.esp + 0x30u, c.edx);  // 00574356 mov [esp+0x30], edx
        c.edx = R32(c.eax + 0x8u);  // 0057435A mov edx, [eax+0x08]
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 0057435D movss xmm0, dword ptr [esp+0x30]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00574363 movss [esp+0x60], xmm0
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 00574369 movss xmm0, dword ptr [esp+0x58]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 0057436F subss xmm0, [esp+0x24]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00574375 movss [esp+0x64], xmm0
        LoadSS(c, 0, R32(c.esp + 0x74u));  // 0057437B movss xmm0, dword ptr [esp+0x74]
        W32(c.esp + 0x34u, c.ecx);  // 00574381 mov [esp+0x34], ecx
        W32(c.esp + 0x38u, c.edx);  // 00574385 mov [esp+0x38], edx
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00574389 movss [esp+0x68], xmm0
        c.eax = c.esp + 0x60u;  // 0057438F lea eax, [esp+0x60]
        goto loc_00574476;  // 00574393 jmp 0x00574476
    }
    Push(c, 0xAAu);  // 00574398 push 0xAA
    CallAt(c, R32(0x92222Cu), 0x005743A3);  // 0057439D call [0x0092222C]
    c.eax = c.eax + 0xAu;  // 005743A3 add eax, 0x0A
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005743A6 cvtsi2ss xmm0, eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005743AA movss [esp+0x0C], xmm0
    c.edi = R32(c.esp + 0xCu);  // 005743B0 mov edi, [esp+0x0C]
    c.ecx = c.esp + 0x84u;  // 005743B4 lea ecx, [esp+0x84]
    W32(c.esp + 0x10u, c.edi);  // 005743BB mov [esp+0x10], edi
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 005743BF movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x805A74u);  // 005743C5 mulss xmm0, [0x00805A74]
    Push(c, c.esi);  // 005743CD push esi
    Push(c, c.ecx);  // 005743CE push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005743CF movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922BA0u), 0x005743DB);  // 005743D5 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005743DB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005743DD mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 005743E0 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 005743E4 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA4u;  // 005743E7 lea eax, [esp+0xA4]
    Push(c, c.esi);  // 005743EE push esi
    Push(c, c.eax);  // 005743EF push eax
    W32(c.esp + 0x38u, c.ecx);  // 005743F0 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 005743F4 mov [esp+0x3C], edx
    CallAt(c, R32(0x922BA0u), 0x005743FE);  // 005743F8 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005743FE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00574400 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00574403 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 00574406 mov [esp+0x40], ecx
    c.ecx = c.esp + 0xC4u;  // 0057440A lea ecx, [esp+0xC4]
    Push(c, c.esi);  // 00574411 push esi
    Push(c, c.ecx);  // 00574412 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00574413 mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 00574417 mov [esp+0x50], eax
    W32(c.esp + 0x28u, c.edi);  // 0057441B mov [esp+0x28], edi
    CallAt(c, R32(0x922BA0u), 0x00574425);  // 0057441F call [0x00922BA0]
    c.edx = R32(c.eax);  // 00574425 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00574427 mov ecx, [eax+0x04]
    W32(c.esp + 0x78u, c.edx);  // 0057442A mov [esp+0x78], edx
    c.edx = R32(c.eax + 0x8u);  // 0057442E mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 00574431 movss xmm0, dword ptr [esp+0x78]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00574437 movss [esp+0x84], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00574440 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x28u);  // 00574446 addss xmm0, [esp+0x28]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0057444C movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00574455 movss xmm0, dword ptr [esp+0x44]
    W32(c.esp + 0x7Cu, c.ecx);  // 0057445B mov [esp+0x7C], ecx
    W32(c.esp + 0x80u, c.edx);  // 0057445F mov [esp+0x80], edx
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00574466 movss [esp+0x8C], xmm0
    c.eax = c.esp + 0x84u;  // 0057446F lea eax, [esp+0x84]
loc_00574476:
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00574476 movss xmm0, dword ptr [esp+0x2C]
    c.edi = R32(c.esp + 0x2Cu);  // 0057447C mov edi, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 00574480 add esp, 0x14
    c.xmm[1] = c.xmm[0];  // 00574483 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83ECA0u);  // 00574486 mulss xmm1, [0x0083ECA0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC24u);  // 0057448E mulss xmm0, [0x0083EC24]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00574496 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 0057449C movss [esp], xmm0
    Push(c, c.edi);  // 005744A1 push edi
    Push(c, c.eax);  // 005744A2 push eax
    Push(c, c.esi);  // 005744A3 push esi
    CallAt(c, R32(0x9227A8u), 0x005744AA);  // 005744A4 call [0x009227A8]
    Push(c, c.edi);  // 005744AA push edi
    CallAt(c, 0x0011E4F0, 0x005744B0);  // 005744AB call 0x0011E4F0
    Push(c, 0x5u);  // 005744B0 push 0x05
    CallAt(c, R32(0x92222Cu), 0x005744B8);  // 005744B2 call [0x0092222C]
    c.esp = c.esp + 0x1Cu;  // 005744B8 add esp, 0x1C
    if (int32_t(c.eax) > int32_t(0x3u)) {  // 005744BE jle 0x005744C2
        c.eax = 0u;  // 005744C0 xor eax, eax
    }
    Push(c, c.ecx);  // 005744C2 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005744C3 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 005744C7 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x005744D1);  // 005744CC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005744D1 add esp, 0x04
loc_005744D4:
    Push(c, 0x0u);  // 005744D4 push 0x00
    CallAt(c, 0x0011E540, 0x005744DB);  // 005744D6 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005744DB add esp, 0x04
    goto loc_005742B0;  // 005744DE jmp 0x005742B0
}

// BroLvl_liberator_Clouds_Wait_574B70 (00574B70): the texts script_origin, liberator_seed_clouds, liberator_generator_clouds_3d_start, liberator_generator_clouds_3d; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize4_PROLOGUE, Scr_Wait, Scr_WaitTill; the script interface's 0x9222F0, 0x9221DC, 0x9221F4; an SEH frame
void BroLvl_liberator_Clouds_Wait_574B70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00574B70 push 0xFFFFFFFF
    Push(c, 0x34C6AFu);  // 00574B72 push 0x34C6AF
    c.eax = R32(c.fs_base);  // 00574B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00574B7D push eax
    W32(c.fs_base, c.esp);  // 00574B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00574B85 sub esp, 0x14
    Push(c, c.ebx);  // 00574B88 push ebx
    Push(c, c.esi);  // 00574B89 push esi
    Push(c, c.edi);  // 00574B8A push edi
    Push(c, 0x83AB88u);  // 00574B8B push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00574B90 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00574B99);  // 00574B94 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00574B99 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00574B9C push 0x00
    c.ecx = c.esp + 0x18u;  // 00574B9E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00574BA2 push ecx
    Push(c, c.eax);  // 00574BA3 push eax
    W32(c.esp + 0x34u, 0x0u);  // 00574BA4 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00574BAC movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00574BB2 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00574BB8 movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x00574BC4);  // 00574BBE call [0x009222F0]
    c.edx = R32(0x921E54u);  // 00574BC4 mov edx, [0x00921E54]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00574BCA or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00574BCD add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00574BD0 lea ecx, [esp+0x0C]
    W32(c.edx + 0xA2Cu, c.eax);  // 00574BD4 mov [edx+0xA2C], eax
    W32(c.esp + 0x28u, c.ebx);  // 00574BDA mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x00574BE3);  // 00574BDE call 0x0011D640
    Push(c, 0x805ABCu);  // 00574BE3 push 0x805ABC
    c.ecx = c.esp + 0x10u;  // 00574BE8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00574BF1);  // 00574BEC call 0x0011EB50
    c.eax = R32(0x921E54u);  // 00574BF1 mov eax, [0x00921E54]
    c.edi = R32(c.eax + 0xA2Cu);  // 00574BF6 mov edi, [eax+0xA2C]
    c.esi = c.eax + 0xA58u;  // 00574BFC lea esi, [eax+0xA58]
    c.eax = R32(c.esi + 0x8u);  // 00574C02 mov eax, [esi+0x08]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x1u);  // 00574C07 mov dword ptr [esp+0x28], 0x01
    if (int32_t(ua) == 0) {  // 00574C0F jnbe 0x00574C1C
        Push(c, 0x4u);  // 00574C11 push 0x04
        Push(c, 0x1u);  // 00574C13 push 0x01
        c.ecx = c.esi;  // 00574C15 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00574C1C);  // 00574C17 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00574C1C mov esi, [esi]
    Push(c, 0x0u);  // 00574C1E push 0x00
    Push(c, 0x0u);  // 00574C20 push 0x00
    Push(c, 0x0u);  // 00574C22 push 0x00
    c.eax = c.esp + 0x18u;  // 00574C24 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00574C28 push eax
    Push(c, c.edi);  // 00574C29 push edi
    CallAt(c, R32(0x9221DCu), 0x00574C30);  // 00574C2A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00574C30 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00574C33 lea ecx, [esp+0x0C]
    W32(c.esi, c.eax);  // 00574C37 mov [esi], eax
    W32(c.esp + 0x28u, c.ebx);  // 00574C39 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x00574C42);  // 00574C3D call 0x0011D640
    Push(c, 0x3D4CCCCDu);  // 00574C42 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00574C4C);  // 00574C47 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00574C4C add esp, 0x04
    Push(c, 0x805A98u);  // 00574C4F push 0x805A98
    c.ecx = c.esp + 0x10u;  // 00574C54 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00574C5D);  // 00574C58 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 00574C5D mov eax, [0x00921E54]
    c.edi = R32(c.eax + 0xA2Cu);  // 00574C62 mov edi, [eax+0xA2C]
    c.esi = c.eax + 0xA58u;  // 00574C68 lea esi, [eax+0xA58]
    ua = R32(c.esi + 0x8u); ub = 0x1u;
    c.ebx = 0x2u;  // 00574C72 mov ebx, 0x02
    W32(c.esp + 0x28u, c.ebx);  // 00574C77 mov [esp+0x28], ebx
    if (ua <= ub) {  // 00574C7B jnbe 0x00574C87
        Push(c, 0x5u);  // 00574C7D push 0x05
        Push(c, c.ebx);  // 00574C7F push ebx
        c.ecx = c.esi;  // 00574C80 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00574C87);  // 00574C82 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00574C87 mov esi, [esi]
    Push(c, 0x0u);  // 00574C89 push 0x00
    Push(c, 0x0u);  // 00574C8B push 0x00
    Push(c, 0x0u);  // 00574C8D push 0x00
    c.ecx = c.esp + 0x18u;  // 00574C8F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00574C93 push ecx
    Push(c, c.edi);  // 00574C94 push edi
    c.esi = c.esi + 0x4u;  // 00574C95 add esi, 0x04
    CallAt(c, R32(0x9221DCu), 0x00574C9E);  // 00574C98 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00574C9E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00574CA1 lea ecx, [esp+0x0C]
    W32(c.esi, c.eax);  // 00574CA5 mov [esi], eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00574CA7 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00574CB4);  // 00574CAF call 0x0011D640
    Push(c, 0x41B40000u);  // 00574CB4 push 0x41B40000
    CallAt(c, 0x0011E4F0, 0x00574CBE);  // 00574CB9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00574CBE add esp, 0x04
    Push(c, 0x805A98u);  // 00574CC1 push 0x805A98
    c.ecx = c.esp + 0x10u;  // 00574CC6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00574CCF);  // 00574CCA call 0x0011EB50
    c.eax = R32(0x921E54u);  // 00574CCF mov eax, [0x00921E54]
    c.edi = R32(c.eax + 0xA2Cu);  // 00574CD4 mov edi, [eax+0xA2C]
    c.esi = c.eax + 0xA58u;  // 00574CDA lea esi, [eax+0xA58]
    ua = R32(c.esi + 0x8u); ub = c.ebx;
    W32(c.esp + 0x28u, 0x3u);  // 00574CE3 mov dword ptr [esp+0x28], 0x03
    if (ua <= ub) {  // 00574CEB jnbe 0x00574CF8
        Push(c, 0x6u);  // 00574CED push 0x06
        Push(c, 0x3u);  // 00574CEF push 0x03
        c.ecx = c.esi;  // 00574CF1 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00574CF8);  // 00574CF3 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00574CF8 mov esi, [esi]
    Push(c, 0x0u);  // 00574CFA push 0x00
    Push(c, 0x0u);  // 00574CFC push 0x00
    Push(c, 0x0u);  // 00574CFE push 0x00
    c.edx = c.esp + 0x18u;  // 00574D00 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00574D04 push edx
    Push(c, c.edi);  // 00574D05 push edi
    c.esi = c.esi + 0x8u;  // 00574D06 add esi, 0x08
    CallAt(c, R32(0x9221DCu), 0x00574D0F);  // 00574D09 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00574D0F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00574D12 lea ecx, [esp+0x0C]
    W32(c.esi, c.eax);  // 00574D16 mov [esi], eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00574D18 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00574D25);  // 00574D20 call 0x0011D640
    Push(c, 0x41B40000u);  // 00574D25 push 0x41B40000
    CallAt(c, 0x0011E4F0, 0x00574D2F);  // 00574D2A call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 00574D2F mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00574D34 add esp, 0x04
    if (c.eax != 0) {  // 00574D39 jz 0x00574D40
        c.ecx = c.eax + 0x4u;  // 00574D3B lea ecx, [eax+0x04]
        goto loc_00574D42;  // 00574D3E jmp 0x00574D42
    }
    c.ecx = 0u;  // 00574D40 xor ecx, ecx
loc_00574D42:
    c.eax = 0x134B464u;  // 00574D42 mov eax, 0x134B464
    Push(c, c.eax);  // 00574D47 push eax
    Push(c, c.ecx);  // 00574D48 push ecx
    c.ecx = R32(c.ecx);  // 00574D49 mov ecx, [ecx]
    c.eax = c.esp;  // 00574D4B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00574D4D mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00574D51 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00574D58);  // 00574D53 call 0x0011E570
    c.esi = R32(0x921E54u);  // 00574D58 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA60u);  // 00574D5E mov eax, [esi+0xA60]
    c.esi = c.esi + 0xA58u;  // 00574D64 add esi, 0xA58
    c.esp = c.esp + 0x8u;  // 00574D6A add esp, 0x08
    if (c.eax <= 0x1u) {  // 00574D70 jnbe 0x00574D7C
        Push(c, 0x5u);  // 00574D72 push 0x05
        Push(c, c.ebx);  // 00574D74 push ebx
        c.ecx = c.esi;  // 00574D75 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00574D7C);  // 00574D77 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00574D7C mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00574D7E add eax, 0x04
    c.eax = R32(c.eax);  // 00574D81 mov eax, [eax]
    Push(c, c.eax);  // 00574D83 push eax
    CallAt(c, R32(0x9221F4u), 0x00574D8A);  // 00574D84 call [0x009221F4]
    c.esi = R32(0x921E54u);  // 00574D8A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA60u);  // 00574D90 mov eax, [esi+0xA60]
    c.esi = c.esi + 0xA58u;  // 00574D96 add esi, 0xA58
    c.esp = c.esp + 0x4u;  // 00574D9C add esp, 0x04
    if (c.eax <= c.ebx) {  // 00574DA1 jnbe 0x00574DAE
        Push(c, 0x6u);  // 00574DA3 push 0x06
        Push(c, 0x3u);  // 00574DA5 push 0x03
        c.ecx = c.esi;  // 00574DA7 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00574DAE);  // 00574DA9 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00574DAE mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00574DB0 add eax, 0x08
    c.eax = R32(c.eax);  // 00574DB3 mov eax, [eax]
    Push(c, c.eax);  // 00574DB5 push eax
    CallAt(c, R32(0x9221F4u), 0x00574DBC);  // 00574DB6 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 00574DBC add esp, 0x04
    Push(c, 0x805A78u);  // 00574DBF push 0x805A78
    c.ecx = c.esp + 0x14u;  // 00574DC4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00574DCD);  // 00574DC8 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 00574DCD mov eax, [0x00921E54]
    c.edi = R32(c.eax + 0xA2Cu);  // 00574DD2 mov edi, [eax+0xA2C]
    c.esi = c.eax + 0xA58u;  // 00574DD8 lea esi, [eax+0xA58]
    ua = R32(c.esi + 0x8u); ub = 0x3u;
    W32(c.esp + 0x28u, 0x4u);  // 00574DE2 mov dword ptr [esp+0x28], 0x04
    if (ua <= ub) {  // 00574DEA jnbe 0x00574DF7
        Push(c, 0x7u);  // 00574DEC push 0x07
        Push(c, 0x4u);  // 00574DEE push 0x04
        c.ecx = c.esi;  // 00574DF0 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00574DF7);  // 00574DF2 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00574DF7 mov esi, [esi]
    Push(c, 0x0u);  // 00574DF9 push 0x00
    Push(c, 0x0u);  // 00574DFB push 0x00
    Push(c, 0x0u);  // 00574DFD push 0x00
    c.edx = c.esp + 0x1Cu;  // 00574DFF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00574E03 push edx
    Push(c, c.edi);  // 00574E04 push edi
    c.esi = c.esi + 0xCu;  // 00574E05 add esi, 0x0C
    CallAt(c, R32(0x9221DCu), 0x00574E0E);  // 00574E08 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00574E0E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00574E11 lea ecx, [esp+0x10]
    W32(c.esi, c.eax);  // 00574E15 mov [esi], eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00574E17 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00574E24);  // 00574E1F call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00574E24 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00574E28 pop edi
    c.esi = Pop(c);  // 00574E29 pop esi
    W32(c.fs_base, c.ecx);  // 00574E2A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00574E31 pop ebx
    c.esp = c.esp + 0x20u;  // 00574E32 add esp, 0x20
    return Ret(c);  // 00574E35 ret
}

// BroLvl_liberator_Wait_574EA0 (00574EA0): calls DynArray_Resize, Scr_Wait, Scr_WaitFrames, Scr_WaitTill, Scr_AddThreadImport; the script interface's 0x922188, 0x9221A4, 0x922794, 0x9227A8
void BroLvl_liberator_Wait_574EA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00574EA0 sub esp, 0x0C
    Push(c, c.ebx);  // 00574EA3 push ebx
    Push(c, c.esi);  // 00574EA4 push esi
    c.esi = R32(0x921E54u);  // 00574EA5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 00574EAB mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 00574EB1 add esi, 0xAE0
    c.ebx = 0x2u;  // 00574EB7 mov ebx, 0x02
    ua = c.eax; ub = c.ebx;
    Push(c, c.edi);  // 00574EBE push edi
    if (ua <= ub) {  // 00574EBF jnbe 0x00574ECC
        Push(c, 0x6u);  // 00574EC1 push 0x06
        Push(c, 0x3u);  // 00574EC3 push 0x03
        c.ecx = c.esi;  // 00574EC5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00574ECC);  // 00574EC7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00574ECC mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00574ECE add eax, 0x08
    c.eax = R32(c.eax);  // 00574ED1 mov eax, [eax]
    Push(c, 0x67D29A7u);  // 00574ED3 push 0x67D29A7
    Push(c, c.eax);  // 00574ED8 push eax
    CallAt(c, R32(0x922188u), 0x00574EDF);  // 00574ED9 call [0x00922188]
    Push(c, 0x41100000u);  // 00574EDF push 0x41100000
    CallAt(c, 0x0011E4F0, 0x00574EE9);  // 00574EE4 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 00574EE9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 00574EEF mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 00574EF5 add esi, 0xAE0
    c.esp = c.esp + 0xCu;  // 00574EFB add esp, 0x0C
    if (c.eax <= c.ebx) {  // 00574F00 jnbe 0x00574F0D
        Push(c, 0x6u);  // 00574F02 push 0x06
        Push(c, 0x3u);  // 00574F04 push 0x03
        c.ecx = c.esi;  // 00574F06 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00574F0D);  // 00574F08 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00574F0D mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00574F0F add eax, 0x08
    c.eax = R32(c.eax);  // 00574F12 mov eax, [eax]
    Push(c, 0x1D084530u);  // 00574F14 push 0x1D084530
    Push(c, c.eax);  // 00574F19 push eax
    CallAt(c, R32(0x9221A4u), 0x00574F20);  // 00574F1A call [0x009221A4]
    Push(c, 0x0u);  // 00574F20 push 0x00
    CallAt(c, 0x0011E540, 0x00574F27);  // 00574F22 call 0x0011E540
    c.esi = R32(0x921E54u);  // 00574F27 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 00574F2D mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 00574F33 add esi, 0xAE0
    c.esp = c.esp + 0xCu;  // 00574F39 add esp, 0x0C
    if (c.eax <= c.ebx) {  // 00574F3E jnbe 0x00574F4B
        Push(c, 0x6u);  // 00574F40 push 0x06
        Push(c, 0x3u);  // 00574F42 push 0x03
        c.ecx = c.esi;  // 00574F44 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00574F4B);  // 00574F46 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00574F4B mov eax, [esi]
    c.ecx = R32(0x921E54u);  // 00574F4D mov ecx, [0x00921E54]
    Push(c, 0x40800000u);  // 00574F53 push 0x40800000
    Push(c, 0x40C00000u);  // 00574F58 push 0x40C00000
    c.eax = c.eax + 0x8u;  // 00574F5D add eax, 0x08
    c.eax = R32(c.eax);  // 00574F60 mov eax, [eax]
    c.ecx = c.ecx + 0xB44u;  // 00574F62 add ecx, 0xB44
    Push(c, 0x41400000u);  // 00574F68 push 0x41400000
    Push(c, c.ecx);  // 00574F6D push ecx
    Push(c, c.eax);  // 00574F6E push eax
    CallAt(c, R32(0x922794u), 0x00574F75);  // 00574F6F call [0x00922794]
    Push(c, 0x3F800000u);  // 00574F75 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00574F7F);  // 00574F7A call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 00574F7F xorps xmm0, xmm0
    c.esi = R32(0x921E54u);  // 00574F82 mov esi, [0x00921E54]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00574F88 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00574F8E movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00574F96 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83F198u));  // 00574F9C movss xmm0, dword ptr [0x0083F198]
    c.esi = c.esi + 0xAE0u;  // 00574FA4 add esi, 0xAE0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00574FAA movss [esp+0x2C], xmm0
    c.eax = R32(c.esi + 0x8u);  // 00574FB0 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 00574FB3 add esp, 0x18
    if (c.eax <= c.ebx) {  // 00574FB8 jnbe 0x00574FC5
        Push(c, 0x6u);  // 00574FBA push 0x06
        Push(c, 0x3u);  // 00574FBC push 0x03
        c.ecx = c.esi;  // 00574FBE mov ecx, esi
        CallAt(c, 0x00015A90, 0x00574FC5);  // 00574FC0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00574FC5 mov eax, [esi]
    Push(c, 0x0u);  // 00574FC7 push 0x00
    Push(c, 0x40400000u);  // 00574FC9 push 0x40400000
    c.eax = c.eax + 0x8u;  // 00574FCE add eax, 0x08
    c.eax = R32(c.eax);  // 00574FD1 mov eax, [eax]
    Push(c, 0x40E00000u);  // 00574FD3 push 0x40E00000
    c.ecx = c.esp + 0x18u;  // 00574FD8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00574FDC push ecx
    Push(c, c.eax);  // 00574FDD push eax
    CallAt(c, R32(0x9227A8u), 0x00574FE4);  // 00574FDE call [0x009227A8]
    c.esi = R32(0x921E54u);  // 00574FE4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 00574FEA mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 00574FF0 add esi, 0xAE0
    c.esp = c.esp + 0x14u;  // 00574FF6 add esp, 0x14
    ua = c.eax; ub = c.ebx;
    c.edi = 0xAE6D9D1Du;  // 00574FFB mov edi, 0xAE6D9D1D
    if (ua <= ub) {  // 00575000 jnbe 0x0057500D
        Push(c, 0x6u);  // 00575002 push 0x06
        Push(c, 0x3u);  // 00575004 push 0x03
        c.ecx = c.esi;  // 00575006 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057500D);  // 00575008 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057500D mov esi, [esi]
    c.edx = R32(c.esi + 0x8u);  // 0057500F mov edx, [esi+0x08]
    Push(c, c.edi);  // 00575012 push edi
    Push(c, c.ecx);  // 00575013 push ecx
    c.esi = c.esi + 0x8u;  // 00575014 add esi, 0x08
    c.eax = c.esp;  // 00575017 mov eax, esp
    W32(c.eax, c.edx);  // 00575019 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00575020);  // 0057501B call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 00575020 xorps xmm0, xmm0
    c.esi = R32(0x921E54u);  // 00575023 mov esi, [0x00921E54]
    c.esi = c.esi + 0xAE0u;  // 00575029 add esi, 0xAE0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0057502F movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00575035 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0057503B movss [esp+0x1C], xmm0
    c.eax = R32(c.esi + 0x8u);  // 00575041 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00575044 add esp, 0x08
    if (c.eax <= c.ebx) {  // 00575049 jnbe 0x00575056
        Push(c, 0x6u);  // 0057504B push 0x06
        Push(c, 0x3u);  // 0057504D push 0x03
        c.ecx = c.esi;  // 0057504F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00575056);  // 00575051 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00575056 mov eax, [esi]
    Push(c, 0x40400000u);  // 00575058 push 0x40400000
    Push(c, 0x0u);  // 0057505D push 0x00
    c.eax = c.eax + 0x8u;  // 0057505F add eax, 0x08
    c.eax = R32(c.eax);  // 00575062 mov eax, [eax]
    Push(c, 0x40A00000u);  // 00575064 push 0x40A00000
    c.ecx = c.esp + 0x18u;  // 00575069 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0057506D push ecx
    Push(c, c.eax);  // 0057506E push eax
    CallAt(c, R32(0x9227A8u), 0x00575075);  // 0057506F call [0x009227A8]
    c.esi = R32(0x921E54u);  // 00575075 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 0057507B mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 00575081 add esi, 0xAE0
    c.esp = c.esp + 0x14u;  // 00575087 add esp, 0x14
    ua = c.eax; ub = c.ebx;
    c.edi = 0xAE6D9D1Du;  // 0057508C mov edi, 0xAE6D9D1D
    if (ua <= ub) {  // 00575091 jnbe 0x0057509E
        Push(c, 0x6u);  // 00575093 push 0x06
        Push(c, 0x3u);  // 00575095 push 0x03
        c.ecx = c.esi;  // 00575097 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057509E);  // 00575099 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057509E mov esi, [esi]
    c.edx = R32(c.esi + 0x8u);  // 005750A0 mov edx, [esi+0x08]
    Push(c, c.edi);  // 005750A3 push edi
    Push(c, c.ecx);  // 005750A4 push ecx
    c.esi = c.esi + 0x8u;  // 005750A5 add esi, 0x08
    c.eax = c.esp;  // 005750A8 mov eax, esp
    W32(c.eax, c.edx);  // 005750AA mov [eax], edx
    CallAt(c, 0x0011E570, 0x005750B1);  // 005750AC call 0x0011E570
    c.esi = R32(0x921E54u);  // 005750B1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005750B7 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005750BD add esi, 0xAE0
    c.esp = c.esp + 0x8u;  // 005750C3 add esp, 0x08
    if (c.eax <= c.ebx) {  // 005750C8 jnbe 0x005750D5
        Push(c, 0x6u);  // 005750CA push 0x06
        Push(c, 0x3u);  // 005750CC push 0x03
        c.ecx = c.esi;  // 005750CE mov ecx, esi
        CallAt(c, 0x00015A90, 0x005750D5);  // 005750D0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005750D5 mov eax, [esi]
    Push(c, c.ecx);  // 005750D7 push ecx
    c.ecx = c.esp;  // 005750D8 mov ecx, esp
    Push(c, 0x56BDA0u);  // 005750DA push 0x56BDA0
    Push(c, 0x0u);  // 005750DF push 0x00
    Push(c, 0x0u);  // 005750E1 push 0x00
    c.eax = c.eax + 0x8u;  // 005750E3 add eax, 0x08
    c.eax = R32(c.eax);  // 005750E6 mov eax, [eax]
    Push(c, 0x0u);  // 005750E8 push 0x00
    Push(c, 0x0u);  // 005750EA push 0x00
    W32(c.ecx, c.eax);  // 005750EC mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005750F3);  // 005750EE call 0x0011A910
    c.esi = R32(0x921E54u);  // 005750F3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005750F9 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005750FF add esi, 0xAE0
    c.esp = c.esp + 0x18u;  // 00575105 add esp, 0x18
    if (c.eax <= c.ebx) {  // 0057510A jnbe 0x00575117
        Push(c, 0x6u);  // 0057510C push 0x06
        Push(c, 0x3u);  // 0057510E push 0x03
        c.ecx = c.esi;  // 00575110 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00575117);  // 00575112 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00575117 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 00575119 mov edx, [eax+0x08]
    Push(c, c.ecx);  // 0057511C push ecx
    c.ecx = c.esp;  // 0057511D mov ecx, esp
    Push(c, 0x56BFE0u);  // 0057511F push 0x56BFE0
    Push(c, 0x0u);  // 00575124 push 0x00
    Push(c, 0x0u);  // 00575126 push 0x00
    c.eax = c.eax + 0x8u;  // 00575128 add eax, 0x08
    Push(c, 0x0u);  // 0057512B push 0x00
    Push(c, 0x0u);  // 0057512D push 0x00
    W32(c.ecx, c.edx);  // 0057512F mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00575136);  // 00575131 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00575136 add esp, 0x18
    c.edi = Pop(c);  // 00575139 pop edi
    c.esi = Pop(c);  // 0057513A pop esi
    c.ebx = Pop(c);  // 0057513B pop ebx
    c.esp = c.esp + 0xCu;  // 0057513C add esp, 0x0C
    return Ret(c);  // 0057513F ret
}

// BroLvl_liberator_CameraShake_Wait_576B30 (00576B30): the texts med_shake, big_shake, script_origin, super_shake; calls Scr_Wait, ScriptString_FromText, BroLvl_prologue_DynArray_At_Resize, ScriptString_Release; the script interface's 0x922188, 0x922B20, 0x922444, 0x9221DC, 0x9222F0; an SEH frame
void BroLvl_liberator_CameraShake_Wait_576B30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00576B30 push 0xFFFFFFFF
    Push(c, 0x34C7B5u);  // 00576B32 push 0x34C7B5
    c.eax = R32(c.fs_base);  // 00576B37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00576B3D push eax
    W32(c.fs_base, c.esp);  // 00576B3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00576B45 sub esp, 0x34
    LoadSS(c, 0, R32(0x922EB8u));  // 00576B48 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921E54u);  // 00576B50 mov eax, [0x00921E54]
    ua = c.eax;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00576B57 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00576B5D movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00576B63 movss [esp+0x18], xmm0
    if (ua != 0) {  // 00576B69 jz 0x00576B70
        c.eax = c.eax + 0x4u;  // 00576B6B add eax, 0x04
        goto loc_00576B72;  // 00576B6E jmp 0x00576B72
    }
    c.eax = 0u;  // 00576B70 xor eax, eax
loc_00576B72:
    c.eax = R32(c.eax);  // 00576B72 mov eax, [eax]
    Push(c, 0xA581DEA3u);  // 00576B74 push 0xA581DEA3
    Push(c, c.eax);  // 00576B79 push eax
    CallAt(c, R32(0x922188u), 0x00576B80);  // 00576B7A call [0x00922188]
    c.eax = R32(0x921E68u);  // 00576B80 mov eax, [0x00921E68]
    Push(c, c.eax);  // 00576B85 push eax
    c.ecx = c.esp + 0x34u;  // 00576B86 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00576B8A push ecx
    CallAt(c, R32(0x922B20u), 0x00576B91);  // 00576B8B call [0x00922B20]
    c.edx = R32(c.eax);  // 00576B91 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 00576B93 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 00576B97 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00576B9A mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00576B9E mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x58u);  // 00576BA1 mov eax, [esp+0x58]
    c.esp = c.esp + 0x10u;  // 00576BA5 add esp, 0x10
    c.eax = c.eax - 1u;  // 00576BA8 dec eax
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x18u, c.edx);  // 00576BAC mov [esp+0x18], edx
    if (ua > ub) goto loc_00576E0E;  // 00576BB0 jnbe 0x00576E0E
    switch (R32(c.eax * 4 + 0x576E20u)) {  // 00576BB6 jmp [eax*4+0x576E20]
    case 0x576BBDu: goto loc_00576BBD;
    case 0x576BF3u: goto loc_00576BF3;
    case 0x576C6Bu: goto loc_00576C6B;
    case 0x576CCEu: goto loc_00576CCE;
    case 0x576D46u: goto loc_00576D46;
    default: return Jump(c, R32(c.eax * 4 + 0x576E20u));
    }
loc_00576BBD:
    Push(c, 0x47C35000u);  // 00576BBD push 0x47C35000
    c.eax = c.esp + 0x14u;  // 00576BC2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00576BC6 push eax
    Push(c, 0x40000000u);  // 00576BC7 push 0x40000000
    Push(c, 0x3D4CCCCDu);  // 00576BCC push 0x3D4CCCCD
    CallAt(c, R32(0x922444u), 0x00576BD7);  // 00576BD1 call [0x00922444]
    Push(c, 0x40000000u);  // 00576BD7 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00576BE1);  // 00576BDC call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00576BE1 add esp, 0x14
    c.ecx = R32(c.esp + 0x34u);  // 00576BE4 mov ecx, [esp+0x34]
    W32(c.fs_base, c.ecx);  // 00576BE8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 00576BEF add esp, 0x40
    return Ret(c);  // 00576BF2 ret
loc_00576BF3:
    Push(c, 0x47C35000u);  // 00576BF3 push 0x47C35000
    c.ecx = c.esp + 0x14u;  // 00576BF8 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00576BFC push ecx
    Push(c, 0x3FC00000u);  // 00576BFD push 0x3FC00000
    Push(c, 0x3DCCCCCDu);  // 00576C02 push 0x3DCCCCCD
    CallAt(c, R32(0x922444u), 0x00576C0D);  // 00576C07 call [0x00922444]
    c.esp = c.esp + 0x10u;  // 00576C0D add esp, 0x10
    Push(c, 0x8054C4u);  // 00576C10 push 0x8054C4
    c.ecx = c.esp + 0x4Cu;  // 00576C15 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x00576C1E);  // 00576C19 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00576C1E mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00576C24 push 0x00
    c.ecx = c.ecx + 0xDB4u;  // 00576C26 add ecx, 0xDB4
    W32(c.esp + 0x40u, 0x0u);  // 00576C2C mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0045CB70, 0x00576C39);  // 00576C34 call 0x0045CB70
    c.eax = R32(c.eax);  // 00576C39 mov eax, [eax]
    Push(c, 0x0u);  // 00576C3B push 0x00
    Push(c, 0x0u);  // 00576C3D push 0x00
    Push(c, 0x0u);  // 00576C3F push 0x00
    c.edx = c.esp + 0x54u;  // 00576C41 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00576C45 push edx
    Push(c, c.eax);  // 00576C46 push eax
    CallAt(c, R32(0x9221DCu), 0x00576C4D);  // 00576C47 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00576C4D add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 00576C50 lea ecx, [esp+0x48]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00576C54 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00576C61);  // 00576C5C call 0x0011D640
    Push(c, 0x3FC00000u);  // 00576C61 push 0x3FC00000
    goto loc_00576E06;  // 00576C66 jmp 0x00576E06
loc_00576C6B:
    Push(c, 0x47C35000u);  // 00576C6B push 0x47C35000
    c.eax = c.esp + 0x14u;  // 00576C70 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00576C74 push eax
    Push(c, 0x3FA00000u);  // 00576C75 push 0x3FA00000
    Push(c, 0x3E19999Au);  // 00576C7A push 0x3E19999A
    CallAt(c, R32(0x922444u), 0x00576C85);  // 00576C7F call [0x00922444]
    c.esp = c.esp + 0x10u;  // 00576C85 add esp, 0x10
    Push(c, 0x8054C4u);  // 00576C88 push 0x8054C4
    c.ecx = c.esp + 0x4u;  // 00576C8D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00576C96);  // 00576C91 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00576C96 mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00576C9C push 0x00
    c.ecx = c.ecx + 0xDB4u;  // 00576C9E add ecx, 0xDB4
    W32(c.esp + 0x40u, 0x1u);  // 00576CA4 mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0045CB70, 0x00576CB1);  // 00576CAC call 0x0045CB70
    c.eax = R32(c.eax);  // 00576CB1 mov eax, [eax]
    Push(c, 0x0u);  // 00576CB3 push 0x00
    Push(c, 0x0u);  // 00576CB5 push 0x00
    Push(c, 0x0u);  // 00576CB7 push 0x00
    c.ecx = c.esp + 0xCu;  // 00576CB9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00576CBD push ecx
    Push(c, c.eax);  // 00576CBE push eax
    CallAt(c, R32(0x9221DCu), 0x00576CC5);  // 00576CBF call [0x009221DC]
    c.ecx = c.esp + 0x14u;  // 00576CC5 lea ecx, [esp+0x14]
    goto loc_00576DF1;  // 00576CC9 jmp 0x00576DF1
loc_00576CCE:
    Push(c, 0x47C35000u);  // 00576CCE push 0x47C35000
    c.edx = c.esp + 0x14u;  // 00576CD3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00576CD7 push edx
    Push(c, 0x3F000000u);  // 00576CD8 push 0x3F000000
    Push(c, 0x3E4CCCCDu);  // 00576CDD push 0x3E4CCCCD
    CallAt(c, R32(0x922444u), 0x00576CE8);  // 00576CE2 call [0x00922444]
    c.esp = c.esp + 0x10u;  // 00576CE8 add esp, 0x10
    Push(c, 0x8054B8u);  // 00576CEB push 0x8054B8
    c.ecx = c.esp + 0x8u;  // 00576CF0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00576CF9);  // 00576CF4 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00576CF9 mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00576CFF push 0x00
    c.ecx = c.ecx + 0xDB4u;  // 00576D01 add ecx, 0xDB4
    W32(c.esp + 0x40u, 0x2u);  // 00576D07 mov dword ptr [esp+0x40], 0x02
    CallAt(c, 0x0045CB70, 0x00576D14);  // 00576D0F call 0x0045CB70
    c.eax = R32(c.eax);  // 00576D14 mov eax, [eax]
    Push(c, 0x0u);  // 00576D16 push 0x00
    Push(c, 0x0u);  // 00576D18 push 0x00
    Push(c, 0x0u);  // 00576D1A push 0x00
    c.ecx = c.esp + 0x10u;  // 00576D1C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00576D20 push ecx
    Push(c, c.eax);  // 00576D21 push eax
    CallAt(c, R32(0x9221DCu), 0x00576D28);  // 00576D22 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00576D28 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00576D2B lea ecx, [esp+0x04]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00576D2F mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00576D3C);  // 00576D37 call 0x0011D640
    Push(c, 0x3F000000u);  // 00576D3C push 0x3F000000
    goto loc_00576E06;  // 00576D41 jmp 0x00576E06
loc_00576D46:
    Push(c, 0x83AB88u);  // 00576D46 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00576D4B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00576D54);  // 00576D4F call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00576D54 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00576D57 push 0x00
    c.edx = c.esp + 0x20u;  // 00576D59 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00576D5D push edx
    Push(c, c.eax);  // 00576D5E push eax
    W32(c.esp + 0x48u, 0x3u);  // 00576D5F mov dword ptr [esp+0x48], 0x03
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00576D67 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00576D6D movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00576D73 movss [esp+0x30], xmm0
    CallAt(c, R32(0x9222F0u), 0x00576D7F);  // 00576D79 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00576D7F add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00576D82 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00576D86 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00576D93);  // 00576D8E call 0x0011D640
    Push(c, 0x47C35000u);  // 00576D93 push 0x47C35000
    c.eax = c.esp + 0x14u;  // 00576D98 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00576D9C push eax
    Push(c, 0x3FA00000u);  // 00576D9D push 0x3FA00000
    Push(c, 0x3F400000u);  // 00576DA2 push 0x3F400000
    CallAt(c, R32(0x922444u), 0x00576DAD);  // 00576DA7 call [0x00922444]
    c.esp = c.esp + 0x10u;  // 00576DAD add esp, 0x10
    Push(c, 0x805B54u);  // 00576DB0 push 0x805B54
    c.ecx = c.esp + 0xCu;  // 00576DB5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00576DBE);  // 00576DB9 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00576DBE mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00576DC4 push 0x00
    c.ecx = c.ecx + 0xDB4u;  // 00576DC6 add ecx, 0xDB4
    W32(c.esp + 0x40u, 0x4u);  // 00576DCC mov dword ptr [esp+0x40], 0x04
    CallAt(c, 0x0045CB70, 0x00576DD9);  // 00576DD4 call 0x0045CB70
    c.eax = R32(c.eax);  // 00576DD9 mov eax, [eax]
    Push(c, 0x0u);  // 00576DDB push 0x00
    Push(c, 0x0u);  // 00576DDD push 0x00
    Push(c, 0x0u);  // 00576DDF push 0x00
    c.ecx = c.esp + 0x14u;  // 00576DE1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00576DE5 push ecx
    Push(c, c.eax);  // 00576DE6 push eax
    CallAt(c, R32(0x9221DCu), 0x00576DED);  // 00576DE7 call [0x009221DC]
    c.ecx = c.esp + 0x1Cu;  // 00576DED lea ecx, [esp+0x1C]
loc_00576DF1:
    c.esp = c.esp + 0x14u;  // 00576DF1 add esp, 0x14
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00576DF4 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00576E01);  // 00576DFC call 0x0011D640
    Push(c, 0x3FA00000u);  // 00576E01 push 0x3FA00000
loc_00576E06:
    CallAt(c, 0x0011E4F0, 0x00576E0B);  // 00576E06 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00576E0B add esp, 0x04
loc_00576E0E:
    c.ecx = R32(c.esp + 0x34u);  // 00576E0E mov ecx, [esp+0x34]
    W32(c.fs_base, c.ecx);  // 00576E12 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 00576E19 add esp, 0x40
    return Ret(c);  // 00576E1C ret
}

// BroLvl_liberator_WaitTill_57ED40 (0057ED40): the texts hide_tg_cp, show_tg_cp; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, DynArray_Resize; the script interface's 0x9221C4, 0x922564, 0x922568, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_WaitTill_57ED40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0057ED40 push 0xFFFFFFFF
    Push(c, 0x34CA44u);  // 0057ED42 push 0x34CA44
    c.eax = R32(c.fs_base);  // 0057ED47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057ED4D push eax
    W32(c.fs_base, c.esp);  // 0057ED4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0057ED55 push ecx
    Push(c, c.ebx);  // 0057ED56 push ebx
    Push(c, c.esi);  // 0057ED57 push esi
    Push(c, 0x805F44u);  // 0057ED58 push 0x805F44
    c.ecx = c.esp + 0xCu;  // 0057ED5D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0057ED66);  // 0057ED61 call 0x0011EB50
    Push(c, 0x0u);  // 0057ED66 push 0x00
    Push(c, 0x0u);  // 0057ED68 push 0x00
    Push(c, 0x0u);  // 0057ED6A push 0x00
    c.eax = c.esp + 0x14u;  // 0057ED6C lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0057ED70 push 0xD786B4C
    Push(c, c.eax);  // 0057ED75 push eax
    W32(c.esp + 0x28u, 0x0u);  // 0057ED76 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0057ED84);  // 0057ED7E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0057ED84 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0057ED87 lea ecx, [esp+0x08]
    c.ebx = c.eax;  // 0057ED8B mov ebx, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0057ED8D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057ED9A);  // 0057ED95 call 0x0011D640
    Push(c, 0x805F38u);  // 0057ED9A push 0x805F38
    c.ecx = c.esp + 0xCu;  // 0057ED9F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0057EDA8);  // 0057EDA3 call 0x0011EB50
    Push(c, 0x0u);  // 0057EDA8 push 0x00
    Push(c, 0x0u);  // 0057EDAA push 0x00
    Push(c, 0x0u);  // 0057EDAC push 0x00
    c.ecx = c.esp + 0x14u;  // 0057EDAE lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0057EDB2 push 0xD786B4C
    Push(c, c.ecx);  // 0057EDB7 push ecx
    W32(c.esp + 0x28u, 0x1u);  // 0057EDB8 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x0057EDC6);  // 0057EDC0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0057EDC6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0057EDC9 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0057EDCD mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0057EDCF mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057EDDC);  // 0057EDD7 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0057EDDC mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0057EDE1 push eax
    Push(c, c.ecx);  // 0057EDE2 push ecx
    c.eax = c.esp;  // 0057EDE3 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0057EDE5 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0057EDE9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057EDF0);  // 0057EDEB call 0x0011E570
    c.esi = R32(0x921E54u);  // 0057EDF0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057EDF6 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057EDFC add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 0057EE02 add esp, 0x08
    if (c.eax <= 0x5u) {  // 0057EE08 jnbe 0x0057EE15
        Push(c, 0x9u);  // 0057EE0A push 0x09
        Push(c, 0x6u);  // 0057EE0C push 0x06
        c.ecx = c.esi;  // 0057EE0E mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057EE15);  // 0057EE10 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057EE15 mov esi, [esi]
    c.esi = c.esi + 0x14u;  // 0057EE17 add esi, 0x14
    c.esi = R32(c.esi);  // 0057EE1A mov esi, [esi]
    Push(c, c.esi);  // 0057EE1C push esi
    CallAt(c, R32(0x922564u), 0x0057EE23);  // 0057EE1D call [0x00922564]
    c.esi = R32(0x921E54u);  // 0057EE23 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057EE29 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057EE2F add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057EE35 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 0057EE3A jnbe 0x0057EE47
        Push(c, 0x4u);  // 0057EE3C push 0x04
        Push(c, 0x1u);  // 0057EE3E push 0x01
        c.ecx = c.esi;  // 0057EE40 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057EE47);  // 0057EE42 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057EE47 mov esi, [esi]
    c.eax = R32(c.esi);  // 0057EE49 mov eax, [esi]
    Push(c, c.eax);  // 0057EE4B push eax
    CallAt(c, R32(0x922564u), 0x0057EE52);  // 0057EE4C call [0x00922564]
    c.esi = R32(0x921E54u);  // 0057EE52 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057EE58 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057EE5E add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057EE64 add esp, 0x04
    if (c.eax <= 0x1u) {  // 0057EE6A jnbe 0x0057EE77
        Push(c, 0x5u);  // 0057EE6C push 0x05
        Push(c, 0x2u);  // 0057EE6E push 0x02
        c.ecx = c.esi;  // 0057EE70 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057EE77);  // 0057EE72 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057EE77 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0057EE79 add eax, 0x04
    c.eax = R32(c.eax);  // 0057EE7C mov eax, [eax]
    Push(c, c.eax);  // 0057EE7E push eax
    CallAt(c, R32(0x922564u), 0x0057EE85);  // 0057EE7F call [0x00922564]
    c.esi = R32(0x921E54u);  // 0057EE85 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057EE8B mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057EE91 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057EE97 add esp, 0x04
    if (c.eax <= 0x2u) {  // 0057EE9D jnbe 0x0057EEAA
        Push(c, 0x6u);  // 0057EE9F push 0x06
        Push(c, 0x3u);  // 0057EEA1 push 0x03
        c.ecx = c.esi;  // 0057EEA3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057EEAA);  // 0057EEA5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057EEAA mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0057EEAC add eax, 0x08
    c.eax = R32(c.eax);  // 0057EEAF mov eax, [eax]
    Push(c, c.eax);  // 0057EEB1 push eax
    CallAt(c, R32(0x922564u), 0x0057EEB8);  // 0057EEB2 call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0057EEB8 add esp, 0x04
    c.eax = 0xE2A210CFu;  // 0057EEBB mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0057EEC0 push eax
    Push(c, c.ecx);  // 0057EEC1 push ecx
    c.eax = c.esp;  // 0057EEC2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0057EEC4 mov [esp+0x10], esp
    W32(c.eax, c.ebx);  // 0057EEC8 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0057EECF);  // 0057EECA call 0x0011E570
    c.esi = R32(0x921E54u);  // 0057EECF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057EED5 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057EEDB add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 0057EEE1 add esp, 0x08
    if (c.eax <= 0x5u) {  // 0057EEE7 jnbe 0x0057EEF4
        Push(c, 0x9u);  // 0057EEE9 push 0x09
        Push(c, 0x6u);  // 0057EEEB push 0x06
        c.ecx = c.esi;  // 0057EEED mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057EEF4);  // 0057EEEF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057EEF4 mov esi, [esi]
    c.edx = R32(c.esi + 0x14u);  // 0057EEF6 mov edx, [esi+0x14]
    c.esi = c.esi + 0x14u;  // 0057EEF9 add esi, 0x14
    Push(c, c.edx);  // 0057EEFC push edx
    CallAt(c, R32(0x922568u), 0x0057EF03);  // 0057EEFD call [0x00922568]
    c.esi = R32(0x921E54u);  // 0057EF03 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057EF09 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057EF0F add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057EF15 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 0057EF1A jnbe 0x0057EF27
        Push(c, 0x4u);  // 0057EF1C push 0x04
        Push(c, 0x1u);  // 0057EF1E push 0x01
        c.ecx = c.esi;  // 0057EF20 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057EF27);  // 0057EF22 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057EF27 mov esi, [esi]
    c.eax = R32(c.esi);  // 0057EF29 mov eax, [esi]
    Push(c, c.eax);  // 0057EF2B push eax
    CallAt(c, R32(0x922568u), 0x0057EF32);  // 0057EF2C call [0x00922568]
    c.esi = R32(0x921E54u);  // 0057EF32 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057EF38 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057EF3E add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057EF44 add esp, 0x04
    if (c.eax <= 0x1u) {  // 0057EF4A jnbe 0x0057EF57
        Push(c, 0x5u);  // 0057EF4C push 0x05
        Push(c, 0x2u);  // 0057EF4E push 0x02
        c.ecx = c.esi;  // 0057EF50 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057EF57);  // 0057EF52 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057EF57 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 0057EF59 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0057EF5C add eax, 0x04
    Push(c, c.ecx);  // 0057EF5F push ecx
    CallAt(c, R32(0x922568u), 0x0057EF66);  // 0057EF60 call [0x00922568]
    c.esi = R32(0x921E54u);  // 0057EF66 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057EF6C mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057EF72 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057EF78 add esp, 0x04
    if (c.eax <= 0x2u) {  // 0057EF7E jnbe 0x0057EF8B
        Push(c, 0x6u);  // 0057EF80 push 0x06
        Push(c, 0x3u);  // 0057EF82 push 0x03
        c.ecx = c.esi;  // 0057EF84 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057EF8B);  // 0057EF86 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057EF8B mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 0057EF8D mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 0057EF90 add eax, 0x08
    Push(c, c.edx);  // 0057EF93 push edx
    CallAt(c, R32(0x922568u), 0x0057EF9A);  // 0057EF94 call [0x00922568]
    c.eax = R32(0x921E54u);  // 0057EF9A mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0057EF9F add esp, 0x04
    if (c.eax != 0) {  // 0057EFA4 jz 0x0057EFAB
        c.eax = c.eax + 0x4u;  // 0057EFA6 add eax, 0x04
        goto loc_0057EFAD;  // 0057EFA9 jmp 0x0057EFAD
    }
    c.eax = 0u;  // 0057EFAB xor eax, eax
loc_0057EFAD:
    c.esi = R32(c.eax);  // 0057EFAD mov esi, [eax]
    Push(c, 0xCu);  // 0057EFAF push 0x0C
    CallAt(c, R32(0x922928u), 0x0057EFB7);  // 0057EFB1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057EFB7 add esp, 0x04
    if (c.eax != 0) {  // 0057EFBC jz 0x0057EFD0
        W32(c.eax, 0x7F5BA0u);  // 0057EFBE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57ED40u);  // 0057EFC4 mov dword ptr [eax+0x04], 0x57ED40
        W32(c.eax + 0x8u, c.esi);  // 0057EFCB mov [eax+0x08], esi
        goto loc_0057EFD2;  // 0057EFCE jmp 0x0057EFD2
    }
    c.eax = 0u;  // 0057EFD0 xor eax, eax
loc_0057EFD2:
    Push(c, 0x0u);  // 0057EFD2 push 0x00
    Push(c, c.eax);  // 0057EFD4 push eax
    Push(c, c.esi);  // 0057EFD5 push esi
    Push(c, 0x0u);  // 0057EFD6 push 0x00
    Push(c, 0x0u);  // 0057EFD8 push 0x00
    Push(c, 0x0u);  // 0057EFDA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057EFE2);  // 0057EFDC call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 0057EFE2 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0057EFE6 add esp, 0x18
    c.esi = Pop(c);  // 0057EFE9 pop esi
    W32(c.fs_base, c.ecx);  // 0057EFEA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057EFF1 pop ebx
    c.esp = c.esp + 0x10u;  // 0057EFF2 add esp, 0x10
    return Ret(c);  // 0057EFF5 ret
}

// BroLvl_liberator_PlayBomberDamageSound_Wait_581A20 (00581A20): the texts BG_Liberator_1, BG_Lib_Dmg_1, BG_Lib_Dmg_2, BG_Lib_Dmg_3; calls BroLvl_prologue_DynArray_At_Resize, ScrField_003768B8_LIBEATOR, Scr_Wait, ScriptString_FromText, Scr_CallImport221DC, ScriptString_Release; the script interface's 0x9221F4; an SEH frame
void BroLvl_liberator_PlayBomberDamageSound_Wait_581A20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00581A20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00581A26 push 0xFFFFFFFF
    Push(c, 0x34CAC4u);  // 00581A28 push 0x34CAC4
    Push(c, c.eax);  // 00581A2D push eax
    c.eax = R32(c.esp + 0x14u);  // 00581A2E mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 00581A32 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00581A39 sub esp, 0x10
    ua = c.eax; ub = 0x3u;
    Push(c, c.esi);  // 00581A3F push esi
    if (ua > ub) goto loc_00581D28;  // 00581A40 jnbe 0x00581D28
    switch (R32(c.eax * 4 + 0x581D38u)) {  // 00581A46 jmp [eax*4+0x581D38]
    case 0x581A4Du: goto loc_00581A4D;
    case 0x581B00u: goto loc_00581B00;
    case 0x581BB3u: goto loc_00581BB3;
    case 0x581C67u: goto loc_00581C67;
    default: return Jump(c, R32(c.eax * 4 + 0x581D38u));
    }
loc_00581A4D:
    c.eax = R32(0x921E54u);  // 00581A4D mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA44u);  // 00581A52 mov ecx, [eax+0xA44]
    c.edx = 0u;  // 00581A58 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00581A5C setnle dl
    c.ecx = c.edx;  // 00581A5F mov ecx, edx
    if (c.ecx != 0) goto loc_00581D28;  // 00581A63 jnz 0x00581D28
    Push(c, c.edx);  // 00581A69 push edx
    c.ecx = c.eax + 0xCFCu;  // 00581A6A lea ecx, [eax+0xCFC]
    CallAt(c, 0x0045CB70, 0x00581A75);  // 00581A70 call 0x0045CB70
    c.eax = R32(c.eax);  // 00581A75 mov eax, [eax]
    Push(c, c.ecx);  // 00581A77 push ecx
    c.ecx = c.esp;  // 00581A78 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00581A7A mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00581A7E mov [ecx], eax
    CallAt(c, 0x0056AE00, 0x00581A85);  // 00581A80 call 0x0056AE00
    c.eax = R32(c.eax);  // 00581A85 mov eax, [eax]
    Push(c, c.eax);  // 00581A87 push eax
    CallAt(c, R32(0x9221F4u), 0x00581A8E);  // 00581A88 call [0x009221F4]
    Push(c, 0x3E800000u);  // 00581A8E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00581A98);  // 00581A93 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00581A98 add esp, 0x0C
    Push(c, 0x805FD8u);  // 00581A9B push 0x805FD8
    c.ecx = c.esp + 0x2Cu;  // 00581AA0 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00581AA9);  // 00581AA4 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00581AA9 mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00581AAF push 0x00
    c.ecx = c.ecx + 0xCFCu;  // 00581AB1 add ecx, 0xCFC
    W32(c.esp + 0x20u, 0x0u);  // 00581AB7 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0045CB70, 0x00581AC4);  // 00581ABF call 0x0045CB70
    c.edx = R32(c.eax);  // 00581AC4 mov edx, [eax]
    Push(c, c.ecx);  // 00581AC6 push ecx
    c.ecx = c.esp;  // 00581AC7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00581AC9 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 00581ACD mov [ecx], edx
    CallAt(c, 0x0056AE00, 0x00581AD4);  // 00581ACF call 0x0056AE00
    c.ecx = R32(0x921E54u);  // 00581AD4 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00581ADA add esp, 0x04
    c.esi = c.eax;  // 00581ADD mov esi, eax
    c.eax = c.esp + 0x28u;  // 00581ADF lea eax, [esp+0x28]
    Push(c, c.eax);  // 00581AE3 push eax
    Push(c, 0x0u);  // 00581AE4 push 0x00
    c.ecx = c.ecx + 0xCFCu;  // 00581AE6 add ecx, 0xCFC
    CallAt(c, 0x0045CB70, 0x00581AF1);  // 00581AEC call 0x0045CB70
    Push(c, c.eax);  // 00581AF1 push eax
    CallAt(c, 0x0011A3C0, 0x00581AF7);  // 00581AF2 call 0x0011A3C0
    c.ecx = c.esp + 0x30u;  // 00581AF7 lea ecx, [esp+0x30]
    goto loc_00581D16;  // 00581AFB jmp 0x00581D16
loc_00581B00:
    c.eax = R32(0x921E54u);  // 00581B00 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA44u);  // 00581B05 mov ecx, [eax+0xA44]
    c.edx = 0u;  // 00581B0B xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00581B0F setnle dl
    c.ecx = c.edx;  // 00581B12 mov ecx, edx
    if (c.ecx != 0) goto loc_00581D28;  // 00581B16 jnz 0x00581D28
    Push(c, c.edx);  // 00581B1C push edx
    c.ecx = c.eax + 0xCFCu;  // 00581B1D lea ecx, [eax+0xCFC]
    CallAt(c, 0x0045CB70, 0x00581B28);  // 00581B23 call 0x0045CB70
    c.eax = R32(c.eax);  // 00581B28 mov eax, [eax]
    Push(c, c.ecx);  // 00581B2A push ecx
    c.ecx = c.esp;  // 00581B2B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00581B2D mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00581B31 mov [ecx], eax
    CallAt(c, 0x0056AE00, 0x00581B38);  // 00581B33 call 0x0056AE00
    c.eax = R32(c.eax);  // 00581B38 mov eax, [eax]
    Push(c, c.eax);  // 00581B3A push eax
    CallAt(c, R32(0x9221F4u), 0x00581B41);  // 00581B3B call [0x009221F4]
    Push(c, 0x3E800000u);  // 00581B41 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00581B4B);  // 00581B46 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00581B4B add esp, 0x0C
    Push(c, 0x805FC8u);  // 00581B4E push 0x805FC8
    c.ecx = c.esp + 0x8u;  // 00581B53 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00581B5C);  // 00581B57 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00581B5C mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00581B62 push 0x00
    c.ecx = c.ecx + 0xCFCu;  // 00581B64 add ecx, 0xCFC
    W32(c.esp + 0x20u, 0x1u);  // 00581B6A mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0045CB70, 0x00581B77);  // 00581B72 call 0x0045CB70
    c.edx = R32(c.eax);  // 00581B77 mov edx, [eax]
    Push(c, c.ecx);  // 00581B79 push ecx
    c.ecx = c.esp;  // 00581B7A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00581B7C mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 00581B80 mov [ecx], edx
    CallAt(c, 0x0056AE00, 0x00581B87);  // 00581B82 call 0x0056AE00
    c.ecx = R32(0x921E54u);  // 00581B87 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00581B8D add esp, 0x04
    c.esi = c.eax;  // 00581B90 mov esi, eax
    c.eax = c.esp + 0x4u;  // 00581B92 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00581B96 push eax
    Push(c, 0x0u);  // 00581B97 push 0x00
    c.ecx = c.ecx + 0xCFCu;  // 00581B99 add ecx, 0xCFC
    CallAt(c, 0x0045CB70, 0x00581BA4);  // 00581B9F call 0x0045CB70
    Push(c, c.eax);  // 00581BA4 push eax
    CallAt(c, 0x0011A3C0, 0x00581BAA);  // 00581BA5 call 0x0011A3C0
    c.ecx = c.esp + 0xCu;  // 00581BAA lea ecx, [esp+0x0C]
    goto loc_00581D16;  // 00581BAE jmp 0x00581D16
loc_00581BB3:
    c.eax = R32(0x921E54u);  // 00581BB3 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA44u);  // 00581BB8 mov ecx, [eax+0xA44]
    c.edx = 0u;  // 00581BBE xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x1u)) ? 1u : 0u);  // 00581BC3 setnle dl
    c.ecx = c.edx;  // 00581BC6 mov ecx, edx
    if (c.ecx != 0) goto loc_00581D28;  // 00581BCA jnz 0x00581D28
    Push(c, c.edx);  // 00581BD0 push edx
    c.ecx = c.eax + 0xCFCu;  // 00581BD1 lea ecx, [eax+0xCFC]
    CallAt(c, 0x0045CB70, 0x00581BDC);  // 00581BD7 call 0x0045CB70
    c.eax = R32(c.eax);  // 00581BDC mov eax, [eax]
    Push(c, c.ecx);  // 00581BDE push ecx
    c.ecx = c.esp;  // 00581BDF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00581BE1 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00581BE5 mov [ecx], eax
    CallAt(c, 0x0056AE00, 0x00581BEC);  // 00581BE7 call 0x0056AE00
    c.eax = R32(c.eax);  // 00581BEC mov eax, [eax]
    Push(c, c.eax);  // 00581BEE push eax
    CallAt(c, R32(0x9221F4u), 0x00581BF5);  // 00581BEF call [0x009221F4]
    Push(c, 0x3E800000u);  // 00581BF5 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00581BFF);  // 00581BFA call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00581BFF add esp, 0x0C
    Push(c, 0x805FB8u);  // 00581C02 push 0x805FB8
    c.ecx = c.esp + 0xCu;  // 00581C07 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00581C10);  // 00581C0B call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00581C10 mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00581C16 push 0x00
    c.ecx = c.ecx + 0xCFCu;  // 00581C18 add ecx, 0xCFC
    W32(c.esp + 0x20u, 0x2u);  // 00581C1E mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x0045CB70, 0x00581C2B);  // 00581C26 call 0x0045CB70
    c.edx = R32(c.eax);  // 00581C2B mov edx, [eax]
    Push(c, c.ecx);  // 00581C2D push ecx
    c.ecx = c.esp;  // 00581C2E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00581C30 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 00581C34 mov [ecx], edx
    CallAt(c, 0x0056AE00, 0x00581C3B);  // 00581C36 call 0x0056AE00
    c.ecx = R32(0x921E54u);  // 00581C3B mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00581C41 add esp, 0x04
    c.esi = c.eax;  // 00581C44 mov esi, eax
    c.eax = c.esp + 0x8u;  // 00581C46 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00581C4A push eax
    Push(c, 0x0u);  // 00581C4B push 0x00
    c.ecx = c.ecx + 0xCFCu;  // 00581C4D add ecx, 0xCFC
    CallAt(c, 0x0045CB70, 0x00581C58);  // 00581C53 call 0x0045CB70
    Push(c, c.eax);  // 00581C58 push eax
    CallAt(c, 0x0011A3C0, 0x00581C5E);  // 00581C59 call 0x0011A3C0
    c.ecx = c.esp + 0x10u;  // 00581C5E lea ecx, [esp+0x10]
    goto loc_00581D16;  // 00581C62 jmp 0x00581D16
loc_00581C67:
    c.eax = R32(0x921E54u);  // 00581C67 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA44u);  // 00581C6C mov ecx, [eax+0xA44]
    c.edx = 0u;  // 00581C72 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x2u)) ? 1u : 0u);  // 00581C77 setnle dl
    c.ecx = c.edx;  // 00581C7A mov ecx, edx
    if (c.ecx != 0) goto loc_00581D28;  // 00581C7E jnz 0x00581D28
    Push(c, c.edx);  // 00581C84 push edx
    c.ecx = c.eax + 0xCFCu;  // 00581C85 lea ecx, [eax+0xCFC]
    CallAt(c, 0x0045CB70, 0x00581C90);  // 00581C8B call 0x0045CB70
    c.eax = R32(c.eax);  // 00581C90 mov eax, [eax]
    Push(c, c.ecx);  // 00581C92 push ecx
    c.ecx = c.esp;  // 00581C93 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00581C95 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00581C99 mov [ecx], eax
    CallAt(c, 0x0056AE00, 0x00581CA0);  // 00581C9B call 0x0056AE00
    c.eax = R32(c.eax);  // 00581CA0 mov eax, [eax]
    Push(c, c.eax);  // 00581CA2 push eax
    CallAt(c, R32(0x9221F4u), 0x00581CA9);  // 00581CA3 call [0x009221F4]
    Push(c, 0x3E800000u);  // 00581CA9 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00581CB3);  // 00581CAE call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00581CB3 add esp, 0x0C
    Push(c, 0x805FA8u);  // 00581CB6 push 0x805FA8
    c.ecx = c.esp + 0x10u;  // 00581CBB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00581CC4);  // 00581CBF call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00581CC4 mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00581CCA push 0x00
    c.ecx = c.ecx + 0xCFCu;  // 00581CCC add ecx, 0xCFC
    W32(c.esp + 0x20u, 0x3u);  // 00581CD2 mov dword ptr [esp+0x20], 0x03
    CallAt(c, 0x0045CB70, 0x00581CDF);  // 00581CDA call 0x0045CB70
    c.edx = R32(c.eax);  // 00581CDF mov edx, [eax]
    Push(c, c.ecx);  // 00581CE1 push ecx
    c.ecx = c.esp;  // 00581CE2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00581CE4 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 00581CE8 mov [ecx], edx
    CallAt(c, 0x0056AE00, 0x00581CEF);  // 00581CEA call 0x0056AE00
    c.ecx = R32(0x921E54u);  // 00581CEF mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00581CF5 add esp, 0x04
    c.esi = c.eax;  // 00581CF8 mov esi, eax
    c.eax = c.esp + 0xCu;  // 00581CFA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00581CFE push eax
    Push(c, 0x0u);  // 00581CFF push 0x00
    c.ecx = c.ecx + 0xCFCu;  // 00581D01 add ecx, 0xCFC
    CallAt(c, 0x0045CB70, 0x00581D0C);  // 00581D07 call 0x0045CB70
    Push(c, c.eax);  // 00581D0C push eax
    CallAt(c, 0x0011A3C0, 0x00581D12);  // 00581D0D call 0x0011A3C0
    c.ecx = c.esp + 0x14u;  // 00581D12 lea ecx, [esp+0x14]
loc_00581D16:
    c.esp = c.esp + 0x8u;  // 00581D16 add esp, 0x08
    W32(c.esi, c.eax);  // 00581D19 mov [esi], eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00581D1B mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00581D28);  // 00581D23 call 0x0011D640
loc_00581D28:
    c.ecx = R32(c.esp + 0x14u);  // 00581D28 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00581D2C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00581D33 pop esi
    c.esp = c.esp + 0x1Cu;  // 00581D34 add esp, 0x1C
    return Ret(c);  // 00581D37 ret
}

// BroLvl_liberator_WaitTillLoop_58DC70 (0058DC70): the texts b24_turret_shoot; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_Wait, BroLvl_liberator_SetDistKeyField, BroLvl_liberator_SetVecKeyField; the script interface's 0x9221A4, 0x922590, 0x92222C, 0x922230, 0x9221DC, 0x922580, 0x922210; a loop; an SEH frame
void BroLvl_liberator_WaitTillLoop_58DC70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0058DC70 push 0xFFFFFFFF
    Push(c, 0x34CDBDu);  // 0058DC72 push 0x34CDBD
    c.eax = R32(c.fs_base);  // 0058DC77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0058DC7D push eax
    W32(c.fs_base, c.esp);  // 0058DC7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0058DC85 sub esp, 0x28
    Push(c, c.ebx);  // 0058DC88 push ebx
    Push(c, c.ebp);  // 0058DC89 push ebp
    Push(c, c.esi);  // 0058DC8A push esi
    c.esi = R32(c.esp + 0x44u);  // 0058DC8B mov esi, [esp+0x44]
    Push(c, c.edi);  // 0058DC8F push edi
    Push(c, 0xD38C9EE3u);  // 0058DC90 push 0xD38C9EE3
    Push(c, c.esi);  // 0058DC95 push esi
    CallAt(c, R32(0x9221A4u), 0x0058DC9C);  // 0058DC96 call [0x009221A4]
    c.ebp = R32(c.esp + 0x54u);  // 0058DC9C mov ebp, [esp+0x54]
    Push(c, c.ebp);  // 0058DCA0 push ebp
    Push(c, c.esi);  // 0058DCA1 push esi
    CallAt(c, R32(0x922590u), 0x0058DCA8);  // 0058DCA2 call [0x00922590]
    Push(c, 0x3u);  // 0058DCA8 push 0x03
    CallAt(c, R32(0x92222Cu), 0x0058DCB0);  // 0058DCAA call [0x0092222C]
    c.ecx = R32(0x922EC0u);  // 0058DCB0 mov ecx, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 0058DCB6 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x14u;  // 0058DCBE add esp, 0x14
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0058DCC1 sub eax, 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0058DCC4 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.ecx);  // 0058DCCA mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.ecx);  // 0058DCCE mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.ecx);  // 0058DCD2 mov [esp+0x18], ecx
    if (ua != ub) {  // 0058DCD6 jz 0x0058DD33
        c.eax = c.eax - 1u;  // 0058DCD8 dec eax
        if (c.eax != 0) {  // 0058DCD9 jz 0x0058DD03
            c.eax = c.eax - 1u;  // 0058DCDB dec eax
            if (c.eax != 0) goto loc_0058DD68;  // 0058DCDC jnz 0x0058DD68
            Push(c, 0x3u);  // 0058DCE2 push 0x03
            CallAt(c, R32(0x92222Cu), 0x0058DCEA);  // 0058DCE4 call [0x0092222C]
            c.eax = c.eax + 1u;  // 0058DCEA inc eax
            W32(c.esp + 0x14u, c.eax);  // 0058DCEB mov [esp+0x14], eax
            c.eax = 0x5u;  // 0058DCEF mov eax, 0x05
            W32(c.esp + 0x18u, c.eax);  // 0058DCF4 mov [esp+0x18], eax
            W32(c.esp + 0x1Cu, c.eax);  // 0058DCF8 mov [esp+0x1C], eax
            Push(c, 0x3F000000u);  // 0058DCFC push 0x3F000000
            goto loc_0058DD55;  // 0058DD01 jmp 0x0058DD55
        }
        Push(c, 0x2u);  // 0058DD03 push 0x02
        CallAt(c, R32(0x92222Cu), 0x0058DD0B);  // 0058DD05 call [0x0092222C]
        c.eax = c.eax + 1u;  // 0058DD0B inc eax
        Push(c, 0x3FC00000u);  // 0058DD0C push 0x3FC00000
        W32(c.esp + 0x18u, c.eax);  // 0058DD11 mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x14u);  // 0058DD15 mov dword ptr [esp+0x1C], 0x14
        W32(c.esp + 0x20u, 0xAu);  // 0058DD1D mov dword ptr [esp+0x20], 0x0A
        CallAt(c, R32(0x922230u), 0x0058DD2B);  // 0058DD25 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0058DD2B fadd [0x0083EB24]
        goto loc_0058DD61;  // 0058DD31 jmp 0x0058DD61
    }
    Push(c, 0x6u);  // 0058DD33 push 0x06
    CallAt(c, R32(0x92222Cu), 0x0058DD3B);  // 0058DD35 call [0x0092222C]
    c.eax = c.eax + 1u;  // 0058DD3B inc eax
    W32(c.esp + 0x14u, c.eax);  // 0058DD3C mov [esp+0x14], eax
    W32(c.esp + 0x18u, 0x2u);  // 0058DD40 mov dword ptr [esp+0x18], 0x02
    W32(c.esp + 0x1Cu, 0x3u);  // 0058DD48 mov dword ptr [esp+0x1C], 0x03
    Push(c, 0x3D4CCCCDu);  // 0058DD50 push 0x3D4CCCCD
loc_0058DD55:
    CallAt(c, R32(0x922230u), 0x0058DD5B);  // 0058DD55 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0058DD5B fadd [0x0083ECA0]
loc_0058DD61:
    FstpF(c, c.esp + 0x24u);  // 0058DD61 fstp [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0058DD65 add esp, 0x08
loc_0058DD68:
    c.edx = R32(c.esp + 0x10u);  // 0058DD68 mov edx, [esp+0x10]
    c.eax = 0u;  // 0058DD6C xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0058DD70 setnle al
    W32(c.esp + 0x2Cu, 0x0u);  // 0058DD73 mov dword ptr [esp+0x2C], 0x00
    if (c.eax == 0) goto loc_0058DEFB;  // 0058DD7D jz 0x0058DEFB
loc_0058DD83:
    c.eax = 0x3D70A110u;  // 0058DD83 mov eax, 0x3D70A110
    Push(c, c.eax);  // 0058DD88 push eax
    Push(c, c.ecx);  // 0058DD89 push ecx
    c.eax = c.esp;  // 0058DD8A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0058DD8C mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 0058DD90 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0058DD97);  // 0058DD92 call 0x0011E570
    c.eax = R32(c.esp + 0x1Cu);  // 0058DD97 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0058DD9B push eax
    CallAt(c, R32(0x92222Cu), 0x0058DDA2);  // 0058DD9C call [0x0092222C]
    c.ecx = R32(c.esp + 0x24u);  // 0058DDA2 mov ecx, [esp+0x24]
    c.ebx = c.eax + c.ecx * 1;  // 0058DDA6 lea ebx, [eax+ecx*1]
    c.eax = 0u;  // 0058DDA9 xor eax, eax
    c.esp = c.esp + 0xCu;  // 0058DDAB add esp, 0x0C
    c.edi = 0u;  // 0058DDAE xor edi, edi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 0058DDB2 setnle al
    if (c.eax == 0) goto loc_0058DE42;  // 0058DDB7 jz 0x0058DE42
    c.ebp = 0x3D70A110u;  // 0058DDBD mov ebp, 0x3D70A110
loc_0058DDC2:
    Push(c, c.ebp);  // 0058DDC2 push ebp
    Push(c, c.ecx);  // 0058DDC3 push ecx
    c.eax = c.esp;  // 0058DDC4 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0058DDC6 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 0058DDCA mov [eax], esi
    CallAt(c, 0x0011E570, 0x0058DDD1);  // 0058DDCC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0058DDD1 add esp, 0x08
    Push(c, 0x80620Cu);  // 0058DDD4 push 0x80620C
    c.ecx = c.esp + 0x28u;  // 0058DDD9 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0058DDE2);  // 0058DDDD call 0x0011EB50
    Push(c, 0x0u);  // 0058DDE2 push 0x00
    Push(c, 0x0u);  // 0058DDE4 push 0x00
    Push(c, 0x0u);  // 0058DDE6 push 0x00
    c.edx = c.esp + 0x30u;  // 0058DDE8 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0058DDEC push edx
    Push(c, c.esi);  // 0058DDED push esi
    W32(c.esp + 0x54u, 0x0u);  // 0058DDEE mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221DCu), 0x0058DDFC);  // 0058DDF6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0058DDFC add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0058DDFF lea ecx, [esp+0x24]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0058DE03 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0058DE10);  // 0058DE0B call 0x0011D640
    Push(c, 0x3D8F5C29u);  // 0058DE10 push 0x3D8F5C29
    CallAt(c, 0x0011E4F0, 0x0058DE1A);  // 0058DE15 call 0x0011E4F0
    Push(c, 0x0u);  // 0058DE1A push 0x00
    Push(c, c.esi);  // 0058DE1C push esi
    CallAt(c, R32(0x922580u), 0x0058DE23);  // 0058DE1D call [0x00922580]
    Push(c, 0x3D8F5C29u);  // 0058DE23 push 0x3D8F5C29
    CallAt(c, 0x0011E4F0, 0x0058DE2D);  // 0058DE28 call 0x0011E4F0
    c.edi = c.edi + 0x2u;  // 0058DE2D add edi, 0x02
    c.eax = 0u;  // 0058DE30 xor eax, eax
    c.esp = c.esp + 0x10u;  // 0058DE32 add esp, 0x10
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 0058DE37 setl al
    if (c.eax != 0) goto loc_0058DDC2;  // 0058DE3C jnz 0x0058DDC2
    c.ebp = R32(c.esp + 0x4Cu);  // 0058DE3E mov ebp, [esp+0x4C]
loc_0058DE42:
    c.eax = R32(c.esp + 0x1Cu);  // 0058DE42 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0058DE46 push eax
    CallAt(c, 0x0011E4F0, 0x0058DE4C);  // 0058DE47 call 0x0011E4F0
    Push(c, c.ebp);  // 0058DE4C push ebp
    CallAt(c, R32(0x922210u), 0x0058DE53);  // 0058DE4D call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0058DE53 add esp, 0x08
    if (c.eax == 0) {  // 0058DE58 jnz 0x0058DE5F
        c.xmm[0] = X86Xmm{};  // 0058DE5A xorps xmm0, xmm0
        goto loc_0058DEAF;  // 0058DE5D jmp 0x0058DEAF
    }
    Push(c, c.ecx);  // 0058DE5F push ecx
    c.eax = c.esp;  // 0058DE60 mov eax, esp
    Push(c, c.ecx);  // 0058DE62 push ecx
    W32(c.eax, c.ebp);  // 0058DE63 mov [eax], ebp
    c.eax = c.esp;  // 0058DE65 mov eax, esp
    c.ecx = c.esp + 0x38u;  // 0058DE67 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0058DE6B push ecx
    W32(c.eax, c.esi);  // 0058DE6C mov [eax], esi
    CallAt(c, 0x00574720, 0x0058DE73);  // 0058DE6E call 0x00574720
    c.edx = R32(c.eax);  // 0058DE73 mov edx, [eax]
    c.xmm[0] = X86Xmm{};  // 0058DE75 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 0058DE78 add esp, 0x0C
    W32(c.esp + 0x28u, c.edx);  // 0058DE7B mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0058DE7F movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0058DE88 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0058DEAF;  // 0058DE8C jnp 0x0058DEAF
    Push(c, c.ecx);  // 0058DE8E push ecx
    c.eax = c.esp;  // 0058DE8F mov eax, esp
    W32(c.eax, c.ebp);  // 0058DE91 mov [eax], ebp
    Push(c, c.ecx);  // 0058DE93 push ecx
    c.eax = c.esp;  // 0058DE94 mov eax, esp
    W32(c.eax, c.esi);  // 0058DE96 mov [eax], esi
    c.eax = c.esp + 0x3Cu;  // 0058DE98 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0058DE9C push eax
    CallAt(c, 0x00574560, 0x0058DEA2);  // 0058DE9D call 0x00574560
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0058DEA2 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 0058DEA8 mulss xmm0, [eax]
    c.esp = c.esp + 0xCu;  // 0058DEAC add esp, 0x0C
loc_0058DEAF:
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0058DEAF movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0058DEB5 mov ecx, [esp+0x20]
    LoadSS(c, 0, R32(0x83ECA0u));  // 0058DEB9 movss xmm0, dword ptr [0x0083ECA0]
    W32(c.esp + 0x28u, c.ecx);  // 0058DEC1 mov [esp+0x28], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 0058DECA jbe 0x0058DED3
        c.eax = 0x1u;  // 0058DECC mov eax, 0x01
        goto loc_0058DED5;  // 0058DED1 jmp 0x0058DED5
    }
    c.eax = 0u;  // 0058DED3 xor eax, eax
loc_0058DED5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0058DED5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0058DEE0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0058DEFB;  // 0058DEE4 jp 0x0058DEFB
    c.eax = R32(c.esp + 0x2Cu);  // 0058DEE6 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x10u);  // 0058DEEA mov ecx, [esp+0x10]
    c.eax = c.eax + 1u;  // 0058DEEE inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x2Cu, c.eax);  // 0058DEF1 mov [esp+0x2C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0058DD83;  // 0058DEF5 jl 0x0058DD83
loc_0058DEFB:
    c.ecx = R32(c.esp + 0x38u);  // 0058DEFB mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0058DEFF pop edi
    c.esi = Pop(c);  // 0058DF00 pop esi
    c.ebp = Pop(c);  // 0058DF01 pop ebp
    W32(c.fs_base, c.ecx);  // 0058DF02 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0058DF09 pop ebx
    c.esp = c.esp + 0x34u;  // 0058DF0A add esp, 0x34
    return Ret(c);  // 0058DF0D ret
}

// BroLvl_liberator_WaitTill_5982A0 (005982A0): a piece of FUN_00597c30 (+0x670); the texts script_origin, smk_trail_fighter_pushed_a_lc; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_i_f_LIBEATOR, DynArray_Resize, BroLvl_liberator_PlayDialogArray, Scr_Wait; the script interface's 0x922188, 0x922230, 0x922B20, 0x9222F0, 0x9224FC; an SEH frame
void BroLvl_liberator_WaitTill_5982A0(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 005982A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005982A6 push 0xFFFFFFFF
    Push(c, 0x34CECAu);  // 005982A8 push 0x34CECA
    Push(c, c.eax);  // 005982AD push eax
    c.eax = R32(0x921E54u);  // 005982AE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005982B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005982BA sub esp, 0x2C
    ua = c.eax;
    Push(c, c.ebp);  // 005982BF push ebp
    Push(c, c.esi);  // 005982C0 push esi
    Push(c, c.edi);  // 005982C1 push edi
    if (ua != 0) {  // 005982C2 jz 0x005982C9
        c.eax = c.eax + 0x4u;  // 005982C4 add eax, 0x04
        goto loc_005982CB;  // 005982C7 jmp 0x005982CB
    }
    c.eax = 0u;  // 005982C9 xor eax, eax
loc_005982CB:
    c.eax = R32(c.eax);  // 005982CB mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 005982CD push 0x7D1E69ED
    Push(c, c.eax);  // 005982D2 push eax
    CallAt(c, R32(0x922188u), 0x005982D9);  // 005982D3 call [0x00922188]
    c.eax = R32(0x921E54u);  // 005982D9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005982DE add esp, 0x08
    if (c.eax != 0) {  // 005982E3 jz 0x005982EA
        c.ecx = c.eax + 0x4u;  // 005982E5 lea ecx, [eax+0x04]
        goto loc_005982EC;  // 005982E8 jmp 0x005982EC
    }
    c.ecx = 0u;  // 005982EA xor ecx, ecx
loc_005982EC:
    c.eax = 0x272139B5u;  // 005982EC mov eax, 0x272139B5
    Push(c, c.eax);  // 005982F1 push eax
    Push(c, c.ecx);  // 005982F2 push ecx
    c.ecx = R32(c.ecx);  // 005982F3 mov ecx, [ecx]
    c.eax = c.esp;  // 005982F5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005982F7 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005982FB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00598302);  // 005982FD call 0x0011E570
    c.edx = R32(0x921E54u);  // 00598302 mov edx, [0x00921E54]
    c.ebp = 0x4u;  // 00598308 mov ebp, 0x04
    W32(c.edx + 0x9F8u, c.ebp);  // 0059830D mov [edx+0x9F8], ebp
    LoadSS(c, 0, R32(0x922EB8u));  // 00598313 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x3F800000u);  // 0059831B push 0x3F800000
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00598320 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00598326 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0059832C movss [esp+0x28], xmm0
    CallAt(c, R32(0x922230u), 0x00598338);  // 00598332 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00598338 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0059833E fxch st1
    c.esp = c.esp + 0xCu;  // 00598340 add esp, 0x0C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00598343 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00598345 fstp st0
    c.edi = 0xFFFFFFFFu;  // 00598347 mov edi, 0xFFFFFFFF
    if (da >= db) {  // 0059834C jb 0x0059844A
        c.eax = R32(0x921E54u);  // 00598352 mov eax, [0x00921E54]
        c.ecx = R32(c.eax + 0xA20u);  // 00598357 mov ecx, [eax+0xA20]
        Push(c, c.ecx);  // 0059835D push ecx
        c.edx = c.esp + 0x30u;  // 0059835E lea edx, [esp+0x30]
        Push(c, c.edx);  // 00598362 push edx
        CallAt(c, R32(0x922B20u), 0x00598369);  // 00598363 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00598369 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0059836B mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0059836E mov eax, [eax+0x08]
        W32(c.esp + 0x28u, c.ecx);  // 00598371 mov [esp+0x28], ecx
        LoadSS(c, 2, R32(c.esp + 0x28u));  // 00598375 movss xmm2, dword ptr [esp+0x28]
        c.xmm[2].f[0] = c.xmm[2].f[0] + F(0x83EED4u);  // 0059837B addss xmm2, [0x0083EED4]
        W32(c.esp + 0x2Cu, c.edx);  // 00598383 mov [esp+0x2C], edx
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00598387 movss xmm1, dword ptr [esp+0x2C]
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x807488u);  // 0059838D addss xmm1, [0x00807488]
        W32(c.esp + 0x30u, c.eax);  // 00598395 mov [esp+0x30], eax
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 00598399 movss xmm0, dword ptr [esp+0x30]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EC84u);  // 0059839F addss xmm0, [0x0083EC84]
        W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 005983A7 movss [esp+0x28], xmm2
        c.ecx = R32(c.esp + 0x28u);  // 005983AD mov ecx, [esp+0x28]
        c.esp = c.esp + 0x8u;  // 005983B1 add esp, 0x08
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 005983B4 movss [esp+0x24], xmm1
        c.edx = R32(c.esp + 0x24u);  // 005983BA mov edx, [esp+0x24]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005983BE movss [esp+0x28], xmm0
        c.eax = R32(c.esp + 0x28u);  // 005983C4 mov eax, [esp+0x28]
        W32(c.esp + 0x14u, c.ecx);  // 005983C8 mov [esp+0x14], ecx
        Push(c, 0x83AB88u);  // 005983CC push 0x83AB88
        c.ecx = c.esp + 0x10u;  // 005983D1 lea ecx, [esp+0x10]
        W32(c.esp + 0x1Cu, c.edx);  // 005983D5 mov [esp+0x1C], edx
        W32(c.esp + 0x20u, c.eax);  // 005983D9 mov [esp+0x20], eax
        CallAt(c, 0x0011EB50, 0x005983E2);  // 005983DD call 0x0011EB50
        Push(c, 0x0u);  // 005983E2 push 0x00
        c.ecx = c.esp + 0x18u;  // 005983E4 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005983E8 push ecx
        c.edx = c.esp + 0x14u;  // 005983E9 lea edx, [esp+0x14]
        Push(c, c.edx);  // 005983ED push edx
        W32(c.esp + 0x4Cu, 0x0u);  // 005983EE mov dword ptr [esp+0x4C], 0x00
        CallAt(c, R32(0x9222F0u), 0x005983FC);  // 005983F6 call [0x009222F0]
        c.esp = c.esp + 0xCu;  // 005983FC add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 005983FF lea ecx, [esp+0x0C]
        c.esi = c.eax;  // 00598403 mov esi, eax
        W32(c.esp + 0x40u, c.edi);  // 00598405 mov [esp+0x40], edi
        CallAt(c, 0x0011D640, 0x0059840E);  // 00598409 call 0x0011D640
        c.eax = R32(0x921E54u);  // 0059840E mov eax, [0x00921E54]
        c.eax = R32(c.eax + 0xA20u);  // 00598413 mov eax, [eax+0xA20]
        Push(c, c.eax);  // 00598419 push eax
        Push(c, c.esi);  // 0059841A push esi
        CallAt(c, R32(0x9224FCu), 0x00598421);  // 0059841B call [0x009224FC]
        c.esp = c.esp + 0x4u;  // 00598421 add esp, 0x04
        c.ecx = c.esp;  // 00598424 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 00598426 mov [esp+0x10], esp
        Push(c, 0x80575Cu);  // 0059842A push 0x80575C
        CallAt(c, 0x0011EB50, 0x00598434);  // 0059842F call 0x0011EB50
        Push(c, c.ecx);  // 00598434 push ecx
        c.eax = c.esp;  // 00598435 mov eax, esp
        c.ecx = c.esp + 0x18u;  // 00598437 lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.esp);  // 0059843B mov [esp+0x14], esp
        Push(c, c.ecx);  // 0059843F push ecx
        W32(c.eax, c.esi);  // 00598440 mov [eax], esi
        CallAt(c, 0x0056F060, 0x00598447);  // 00598442 call 0x0056F060
        c.esp = c.esp + 0xCu;  // 00598447 add esp, 0x0C
    }
    Push(c, 0x3F800000u);  // 0059844A push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00598455);  // 0059844F call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00598455 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0059845B fxch st1
    c.esp = c.esp + 0x4u;  // 0059845D add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00598460 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00598462 fstp st0
    if (da >= db) {  // 00598464 jb 0x00598564
        c.edx = R32(0x921E54u);  // 0059846A mov edx, [0x00921E54]
        c.eax = R32(c.edx + 0xA20u);  // 00598470 mov eax, [edx+0xA20]
        Push(c, c.eax);  // 00598476 push eax
        c.ecx = c.esp + 0x30u;  // 00598477 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0059847B push ecx
        CallAt(c, R32(0x922B20u), 0x00598482);  // 0059847C call [0x00922B20]
        c.edx = R32(c.eax);  // 00598482 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 00598484 mov ecx, [eax+0x04]
        W32(c.esp + 0x28u, c.edx);  // 00598487 mov [esp+0x28], edx
        c.edx = R32(c.eax + 0x8u);  // 0059848B mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x28u));  // 0059848E movss xmm2, dword ptr [esp+0x28]
        c.xmm[2].f[0] = c.xmm[2].f[0] + F(0x83EED4u);  // 00598494 addss xmm2, [0x0083EED4]
        W32(c.esp + 0x2Cu, c.ecx);  // 0059849C mov [esp+0x2C], ecx
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 005984A0 movss xmm1, dword ptr [esp+0x2C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x807488u);  // 005984A6 subss xmm1, [0x00807488]
        W32(c.esp + 0x30u, c.edx);  // 005984AE mov [esp+0x30], edx
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 005984B2 movss xmm0, dword ptr [esp+0x30]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EC84u);  // 005984B8 addss xmm0, [0x0083EC84]
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 005984C0 movss [esp+0x2C], xmm1
        c.ecx = R32(c.esp + 0x2Cu);  // 005984C6 mov ecx, [esp+0x2C]
        c.esp = c.esp + 0x8u;  // 005984CA add esp, 0x08
        W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 005984CD movss [esp+0x20], xmm2
        c.eax = R32(c.esp + 0x20u);  // 005984D3 mov eax, [esp+0x20]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005984D7 movss [esp+0x28], xmm0
        c.edx = R32(c.esp + 0x28u);  // 005984DD mov edx, [esp+0x28]
        W32(c.esp + 0x18u, c.ecx);  // 005984E1 mov [esp+0x18], ecx
        Push(c, 0x83AB88u);  // 005984E5 push 0x83AB88
        c.ecx = c.esp + 0x10u;  // 005984EA lea ecx, [esp+0x10]
        W32(c.esp + 0x18u, c.eax);  // 005984EE mov [esp+0x18], eax
        W32(c.esp + 0x20u, c.edx);  // 005984F2 mov [esp+0x20], edx
        CallAt(c, 0x0011EB50, 0x005984FB);  // 005984F6 call 0x0011EB50
        Push(c, 0x0u);  // 005984FB push 0x00
        c.eax = c.esp + 0x18u;  // 005984FD lea eax, [esp+0x18]
        Push(c, c.eax);  // 00598501 push eax
        c.ecx = c.esp + 0x14u;  // 00598502 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00598506 push ecx
        W32(c.esp + 0x4Cu, 0x1u);  // 00598507 mov dword ptr [esp+0x4C], 0x01
        CallAt(c, R32(0x9222F0u), 0x00598515);  // 0059850F call [0x009222F0]
        c.esp = c.esp + 0xCu;  // 00598515 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 00598518 lea ecx, [esp+0x0C]
        c.esi = c.eax;  // 0059851C mov esi, eax
        W32(c.esp + 0x40u, c.edi);  // 0059851E mov [esp+0x40], edi
        CallAt(c, 0x0011D640, 0x00598527);  // 00598522 call 0x0011D640
        c.edx = R32(0x921E54u);  // 00598527 mov edx, [0x00921E54]
        c.eax = R32(c.edx + 0xA20u);  // 0059852D mov eax, [edx+0xA20]
        Push(c, c.eax);  // 00598533 push eax
        Push(c, c.esi);  // 00598534 push esi
        CallAt(c, R32(0x9224FCu), 0x0059853B);  // 00598535 call [0x009224FC]
        c.esp = c.esp + 0x4u;  // 0059853B add esp, 0x04
        c.ecx = c.esp;  // 0059853E mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 00598540 mov [esp+0x14], esp
        Push(c, 0x80575Cu);  // 00598544 push 0x80575C
        CallAt(c, 0x0011EB50, 0x0059854E);  // 00598549 call 0x0011EB50
        Push(c, c.ecx);  // 0059854E push ecx
        c.eax = c.esp;  // 0059854F mov eax, esp
        W32(c.eax, c.esi);  // 00598551 mov [eax], esi
        c.eax = c.esp + 0x14u;  // 00598553 lea eax, [esp+0x14]
        W32(c.esp + 0x18u, c.esp);  // 00598557 mov [esp+0x18], esp
        Push(c, c.eax);  // 0059855B push eax
        CallAt(c, 0x0056F060, 0x00598561);  // 0059855C call 0x0056F060
        c.esp = c.esp + 0xCu;  // 00598561 add esp, 0x0C
    }
    c.esi = R32(0x921E54u);  // 00598564 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059856A mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 00598570 add esi, 0xC94
    ua = c.eax;
    c.edi = 0x2Du;  // 00598578 mov edi, 0x2D
    if (int32_t(ua) == 0) {  // 0059857D jnbe 0x00598589
        Push(c, c.ebp);  // 0059857F push ebp
        Push(c, 0x1u);  // 00598580 push 0x01
        c.ecx = c.esi;  // 00598582 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00598589);  // 00598584 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00598589 mov esi, [esi]
    c.eax = R32(c.esi);  // 0059858B mov eax, [esi]
    Push(c, c.ecx);  // 0059858D push ecx
    c.ecx = c.esp;  // 0059858E mov ecx, esp
    Push(c, c.edi);  // 00598590 push edi
    Push(c, c.ebp);  // 00598591 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 00598592 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 00598595 push ecx
    c.ecx = c.esp;  // 00598596 mov ecx, esp
    W32(c.ecx, c.eax);  // 00598598 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059859F);  // 0059859A call 0x00593690
    Push(c, 0x40000000u);  // 0059859F push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005985A9);  // 005985A4 call 0x0011E4F0
    c.ecx = R32(0x921E54u);  // 005985A9 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x14u;  // 005985AF add esp, 0x14
    c.edi = Pop(c);  // 005985B2 pop edi
    W8(c.ecx + 0xA8Cu, uint8_t(0x1u));  // 005985B3 mov byte ptr [ecx+0xA8C], 0x01
    c.ecx = R32(c.esp + 0x34u);  // 005985BA mov ecx, [esp+0x34]
    c.esi = Pop(c);  // 005985BE pop esi
    W32(c.fs_base, c.ecx);  // 005985BF mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005985C6 pop ebp
    c.esp = c.esp + 0x38u;  // 005985C7 add esp, 0x38
    return Ret(c);  // 005985CA ret
}

// BroLvl_liberator_WaitLoop_598E80 (00598E80): a piece of FUN_00598e20 (+0x60); the texts Flak_Hit; calls Scr_Wait, ScriptString_FromText, DynArray_Resize, ScriptString_Release, BroLvl_liberator_PlayDialogArray; the script interface's 0x922188, 0x922230, 0x92222C, 0x9221DC, 0x922B20, 0x922558; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitLoop_598E80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00598E80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00598E86 push 0xFFFFFFFF
    Push(c, 0x34CF26u);  // 00598E88 push 0x34CF26
    Push(c, c.eax);  // 00598E8D push eax
    c.eax = R32(0x921E54u);  // 00598E8E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 00598E93 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00598E9A sub esp, 0x20
    Push(c, c.ebx);  // 00598E9D push ebx
    Push(c, c.ebp);  // 00598E9E push ebp
    W8(c.eax + 0x8E4u, uint8_t(0x1u));  // 00598E9F mov byte ptr [eax+0x8E4], 0x01
    c.eax = R32(0x921E54u);  // 00598EA6 mov eax, [0x00921E54]
    c.ebx = 0u;  // 00598EAB xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00598EAF push esi
    Push(c, c.edi);  // 00598EB0 push edi
    if (ua != ub) {  // 00598EB1 jz 0x00598EB8
        c.eax = c.eax + 0x4u;  // 00598EB3 add eax, 0x04
        goto loc_00598EBA;  // 00598EB6 jmp 0x00598EBA
    }
    c.eax = 0u;  // 00598EB8 xor eax, eax
loc_00598EBA:
    c.eax = R32(c.eax);  // 00598EBA mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 00598EBC push 0x7D1E69ED
    Push(c, c.eax);  // 00598EC1 push eax
    CallAt(c, R32(0x922188u), 0x00598EC8);  // 00598EC2 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00598EC8 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00598ECD add esp, 0x08
    if (c.eax != c.ebx) {  // 00598ED2 jz 0x00598ED9
        c.eax = c.eax + 0x4u;  // 00598ED4 add eax, 0x04
        goto loc_00598EDB;  // 00598ED7 jmp 0x00598EDB
    }
    c.eax = 0u;  // 00598ED9 xor eax, eax
loc_00598EDB:
    c.eax = R32(c.eax);  // 00598EDB mov eax, [eax]
    Push(c, 0xAF6736A1u);  // 00598EDD push 0xAF6736A1
    Push(c, c.eax);  // 00598EE2 push eax
    CallAt(c, R32(0x922188u), 0x00598EE9);  // 00598EE3 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00598EE9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00598EEE add esp, 0x08
    if (c.eax != c.ebx) {  // 00598EF3 jz 0x00598EFA
        c.eax = c.eax + 0x4u;  // 00598EF5 add eax, 0x04
        goto loc_00598EFC;  // 00598EF8 jmp 0x00598EFC
    }
    c.eax = 0u;  // 00598EFA xor eax, eax
loc_00598EFC:
    c.eax = R32(c.eax);  // 00598EFC mov eax, [eax]
    Push(c, 0x1455B627u);  // 00598EFE push 0x1455B627
    Push(c, c.eax);  // 00598F03 push eax
    CallAt(c, R32(0x922188u), 0x00598F0A);  // 00598F04 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00598F0A mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00598F0F add esp, 0x08
    if (c.eax != c.ebx) {  // 00598F14 jz 0x00598F1B
        c.eax = c.eax + 0x4u;  // 00598F16 add eax, 0x04
        goto loc_00598F1D;  // 00598F19 jmp 0x00598F1D
    }
    c.eax = 0u;  // 00598F1B xor eax, eax
loc_00598F1D:
    c.eax = R32(c.eax);  // 00598F1D mov eax, [eax]
    Push(c, 0xB6369017u);  // 00598F1F push 0xB6369017
    Push(c, c.eax);  // 00598F24 push eax
    CallAt(c, R32(0x922188u), 0x00598F2B);  // 00598F25 call [0x00922188]
    Push(c, 0x41A00000u);  // 00598F2B push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x00598F35);  // 00598F30 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00598F35 add esp, 0x0C
    goto loc_00598F40;  // 00598F38 jmp 0x00598F40
loc_00598F40:
    Push(c, 0x41200000u);  // 00598F40 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00598F4A);  // 00598F45 call 0x0011E4F0
    c.ecx = R32(0x921E54u);  // 00598F4A mov ecx, [0x00921E54]
    c.esi = R32(c.ecx + 0xC7Cu);  // 00598F50 mov esi, [ecx+0xC7C]
    Push(c, 0x41500000u);  // 00598F56 push 0x41500000
    CallAt(c, R32(0x922230u), 0x00598F61);  // 00598F5B call [0x00922230]
    c.edx = 0x3u;  // 00598F61 mov edx, 0x03
    c.edx = c.edx - c.esi;  // 00598F66 sub edx, esi
    W32(c.esp + 0x1Cu, c.edx);  // 00598F68 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00598F6C fimul [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00598F70 add esp, 0x04
    FstpF(c, c.esp);  // 00598F73 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00598F7B);  // 00598F76 call 0x0011E4F0
    Push(c, 0xAu);  // 00598F7B push 0x0A
    CallAt(c, R32(0x92222Cu), 0x00598F83);  // 00598F7D call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 00598F83 add esp, 0x08
    Push(c, 0x80747Cu);  // 00598F86 push 0x80747C
    c.ecx = c.esp + 0x14u;  // 00598F8B lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00598F8F mov esi, eax
    CallAt(c, 0x0011EB50, 0x00598F96);  // 00598F91 call 0x0011EB50
    c.edi = R32(0x921E54u);  // 00598F96 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x96Cu);  // 00598F9C mov eax, [edi+0x96C]
    c.edi = c.edi + 0x964u;  // 00598FA2 add edi, 0x964
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x38u, c.ebx);  // 00598FAA mov [esp+0x38], ebx
    if (ua >= ub) {  // 00598FAE jb 0x00598FBF
        c.eax = c.esi + 0x4u;  // 00598FB0 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00598FB3 push eax
        c.ecx = c.esi + 0x1u;  // 00598FB4 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00598FB7 push ecx
        c.ecx = c.edi;  // 00598FB8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00598FBF);  // 00598FBA call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00598FBF mov edi, [edi]
    Push(c, c.ebx);  // 00598FC1 push ebx
    Push(c, c.ebx);  // 00598FC2 push ebx
    c.ebp = c.esi * 4;  // 00598FC3 lea ebp, [esi*4]
    Push(c, c.ebx);  // 00598FCA push ebx
    c.edx = c.esp + 0x1Cu;  // 00598FCB lea edx, [esp+0x1C]
    c.edi = c.edi + c.ebp;  // 00598FCF add edi, ebp
    c.edi = R32(c.edi);  // 00598FD1 mov edi, [edi]
    Push(c, c.edx);  // 00598FD3 push edx
    Push(c, c.edi);  // 00598FD4 push edi
    CallAt(c, R32(0x9221DCu), 0x00598FDB);  // 00598FD5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00598FDB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00598FDE lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00598FE2 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00598FEF);  // 00598FEA call 0x0011D640
    c.edi = R32(0x921E54u);  // 00598FEF mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDBCu);  // 00598FF5 mov eax, [edi+0xDBC]
    c.edi = c.edi + 0xDB4u;  // 00598FFB add edi, 0xDB4
    if (c.esi >= c.eax) {  // 00599003 jb 0x00599014
        c.eax = c.esi + 0x4u;  // 00599005 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00599008 push eax
        c.ecx = c.esi + 0x1u;  // 00599009 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0059900C push ecx
        c.ecx = c.edi;  // 0059900D mov ecx, edi
        CallAt(c, 0x00015A90, 0x00599014);  // 0059900F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00599014 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 00599016 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00599019 add eax, ebp
    Push(c, c.edx);  // 0059901B push edx
    c.eax = c.esp + 0x28u;  // 0059901C lea eax, [esp+0x28]
    Push(c, c.eax);  // 00599020 push eax
    CallAt(c, R32(0x922B20u), 0x00599027);  // 00599021 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00599027 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00599029 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059902D mov edx, [eax+0x04]
    c.ecx = R32(0x921E54u);  // 00599030 mov ecx, [0x00921E54]
    W32(c.esp + 0x24u, c.edx);  // 00599036 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0059903A mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 0059903D mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0xC7Cu);  // 00599041 mov eax, [ecx+0xC7C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1388u));  // 00599047 imul eax, eax, 0x1388
    c.eax = c.eax + 0x1388u;  // 0059904D add eax, 0x1388
    c.edi = c.ecx + 0xDB4u;  // 00599052 lea edi, [ecx+0xDB4]
    W32(c.esp + 0x1Cu, c.eax);  // 00599058 mov [esp+0x1C], eax
    c.eax = R32(c.edi + 0x8u);  // 0059905C mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 0059905F add esp, 0x08
    if (c.esi >= c.eax) {  // 00599064 jb 0x00599073
        c.ecx = c.esi + 0x4u;  // 00599066 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00599069 push ecx
        c.esi = c.esi + 1u;  // 0059906A inc esi
        Push(c, c.esi);  // 0059906B push esi
        c.ecx = c.edi;  // 0059906C mov ecx, edi
        CallAt(c, 0x00015A90, 0x00599073);  // 0059906E call 0x00015A90
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00599073 fild [esp+0x14]
    c.eax = R32(c.edi);  // 00599077 mov eax, [edi]
    c.edx = c.esp + 0x18u;  // 00599079 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059907D push edx
    FstpF(c, c.esp + 0x18u);  // 0059907E fstp [esp+0x18]
    c.eax = c.eax + c.ebp;  // 00599082 add eax, ebp
    c.ecx = R32(c.esp + 0x18u);  // 00599084 mov ecx, [esp+0x18]
    c.eax = R32(c.eax);  // 00599088 mov eax, [eax]
    Push(c, c.ecx);  // 0059908A push ecx
    Push(c, c.eax);  // 0059908B push eax
    CallAt(c, R32(0x922558u), 0x00599092);  // 0059908C call [0x00922558]
    Push(c, 0x40400000u);  // 00599092 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0059909C);  // 00599097 call 0x0011E4F0
    c.edx = R32(0x921E54u);  // 0059909C mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x8E4u)));  // 005990A2 mov al, byte ptr [edx+0x8E4]
    c.esp = c.esp + 0x10u;  // 005990A8 add esp, 0x10
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 005990AD jz 0x005990E9
        Push(c, 0x2u);  // 005990AF push 0x02
        CallAt(c, R32(0x92222Cu), 0x005990B7);  // 005990B1 call [0x0092222C]
        c.edx = R32(0x921E68u);  // 005990B7 mov edx, [0x00921E68]
        c.eax = c.eax + 0x11u;  // 005990BD add eax, 0x11
        c.esi = c.esp;  // 005990C0 mov esi, esp
        Push(c, c.eax);  // 005990C2 push eax
        c.ecx = 0x7u;  // 005990C3 mov ecx, 0x07
        Push(c, c.ecx);  // 005990C8 push ecx
        Push(c, c.ecx);  // 005990C9 push ecx
        c.eax = c.esp;  // 005990CA mov eax, esp
        W8(c.esi, uint8_t(0x1u));  // 005990CC mov byte ptr [esi], 0x01
        W32(c.eax, c.edx);  // 005990CF mov [eax], edx
        CallAt(c, 0x00593690, 0x005990D6);  // 005990D1 call 0x00593690
        c.eax = R32(0x921E54u);  // 005990D6 mov eax, [0x00921E54]
        c.esp = c.esp + 0x10u;  // 005990DB add esp, 0x10
        W8(c.eax + 0x8E4u, uint8_t((c.ebx & 0xFF)));  // 005990DE mov byte ptr [eax+0x8E4], bl
        goto loc_00598F40;  // 005990E4 jmp 0x00598F40
    }
    Push(c, 0x3F800000u);  // 005990E9 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005990F4);  // 005990EE call [0x00922230]
    x87_push(c, double(F(0x7E4400u)));  // 005990F4 fld [0x007E4400]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005990FA fxch st1
    c.esp = c.esp + 0x4u;  // 005990FC add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005990FF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00599101 fstp st0
    if (!(da >= db)) goto loc_00598F40;  // 00599103 jb 0x00598F40
    c.ecx = R32(0x921E54u);  // 00599109 mov ecx, [0x00921E54]
    W8(c.ecx + 0x8E4u, uint8_t(0x1u));  // 0059910F mov byte ptr [ecx+0x8E4], 0x01
    goto loc_00598F40;  // 00599116 jmp 0x00598F40
}

// BroLvl_liberator_RunOnLoop_59CDD0 (0059CDD0): the texts SELF.LIBTYPE IS NOT DEFINED; calls ScrField_D41BEA7E_IsDefined_LIBEATOR, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTillOutputEnt_LIBEATOR_5B4DA0, DynArray_Resize, ScrField_7827B39E_LIBEATOR, Scr_AddThreadImport, ScrField_D41BEA7E_LIBEATOR; the script interface's 0x922188, 0x922890, 0x9221A4; a loop
void BroLvl_liberator_RunOnLoop_59CDD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0059CDD0 sub esp, 0x08
    c.eax = R32(0x922EC0u);  // 0059CDD3 mov eax, [0x00922EC0]
    Push(c, c.ebx);  // 0059CDD8 push ebx
    Push(c, c.ebp);  // 0059CDD9 push ebp
    Push(c, c.esi);  // 0059CDDA push esi
    Push(c, c.edi);  // 0059CDDB push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0059CDDC mov edi, [esp+0x1C]
    Push(c, 0x6730AE8u);  // 0059CDE0 push 0x6730AE8
    Push(c, c.edi);  // 0059CDE5 push edi
    W32(c.esp + 0x1Cu, c.eax);  // 0059CDE6 mov [esp+0x1C], eax
    CallAt(c, R32(0x922188u), 0x0059CDF0);  // 0059CDEA call [0x00922188]
    Push(c, 0x485DE552u);  // 0059CDF0 push 0x485DE552
    Push(c, c.edi);  // 0059CDF5 push edi
    CallAt(c, R32(0x922188u), 0x0059CDFC);  // 0059CDF6 call [0x00922188]
    c.eax = R32(0x922EC0u);  // 0059CDFC mov eax, [0x00922EC0]
    c.esp = c.esp + 0xCu;  // 0059CE01 add esp, 0x0C
    c.ebx = c.eax;  // 0059CE04 mov ebx, eax
    c.ebp = c.eax;  // 0059CE06 mov ebp, eax
    W32(c.esp + 0x14u, c.eax);  // 0059CE08 mov [esp+0x14], eax
    c.eax = c.esp;  // 0059CE0C mov eax, esp
    c.esi = c.esp + 0x20u;  // 0059CE0E lea esi, [esp+0x20]
    W32(c.eax, c.edi);  // 0059CE12 mov [eax], edi
    CallAt(c, 0x0056B6C0, 0x0059CE19);  // 0059CE14 call 0x0056B6C0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0059CE19 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0059CE1B add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0059CE20 jnz 0x0059CE37
        Push(c, 0x807628u);  // 0059CE22 push 0x807628
        CallAt(c, 0x005B45B0, 0x0059CE2C);  // 0059CE27 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 0059CE2C add esp, 0x04
        c.edi = Pop(c);  // 0059CE2F pop edi
        c.esi = Pop(c);  // 0059CE30 pop esi
        c.ebp = Pop(c);  // 0059CE31 pop ebp
        c.ebx = Pop(c);  // 0059CE32 pop ebx
        c.esp = c.esp + 0x8u;  // 0059CE33 add esp, 0x08
        return Ret(c);  // 0059CE36 ret
    }
    Push(c, c.edi);  // 0059CE37 push edi
    CallAt(c, 0x0011DB20, 0x0059CE3D);  // 0059CE38 call 0x0011DB20
    c.esi = c.eax;  // 0059CE3D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059CE3F add esp, 0x04
    if (c.esi == 0) {  // 0059CE44 jnz 0x0059CE4B
        c.esi = 0x922E94u;  // 0059CE46 mov esi, 0x922E94
    }
    Push(c, 0xD41BEA7Eu);  // 0059CE4B push 0xD41BEA7E
    c.ecx = c.esi;  // 0059CE50 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059CE57);  // 0059CE52 call 0x0011DB70
    if (c.eax == 0) {  // 0059CE59 jnz 0x0059CE6D
        c.eax = R32(0x922EC0u);  // 0059CE5B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059CE60 push eax
        Push(c, 0xD41BEA7Eu);  // 0059CE61 push 0xD41BEA7E
        c.ecx = c.esi;  // 0059CE66 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059CE6D);  // 0059CE68 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059CE6D mov eax, [eax]
    if (c.eax > 0x4u) goto loc_0059CF10;  // 0059CE72 jnbe 0x0059CF10
    switch (R32(c.eax * 4 + 0x59D09Cu)) {  // 0059CE78 jmp [eax*4+0x59D09C]
    case 0x59CE7Fu: goto loc_0059CE7F;
    case 0x59CE9Cu: goto loc_0059CE9C;
    case 0x59CEB5u: goto loc_0059CEB5;
    case 0x59CED2u: goto loc_0059CED2;
    case 0x59CEEFu: goto loc_0059CEEF;
    default: return Jump(c, R32(c.eax * 4 + 0x59D09Cu));
    }
loc_0059CE7F:
    c.eax = R32(0x921E54u);  // 0059CE7F mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDA0u);  // 0059CE84 mov ecx, [eax+0xDA0]
    c.ebx = R32(c.eax + 0x884u);  // 0059CE8A mov ebx, [eax+0x884]
    c.ebp = R32(c.eax + 0xA68u);  // 0059CE90 mov ebp, [eax+0xA68]
    W32(c.esp + 0x10u, c.ecx);  // 0059CE96 mov [esp+0x10], ecx
    goto loc_0059CF10;  // 0059CE9A jmp 0x0059CF10
loc_0059CE9C:
    c.eax = R32(0x921E54u);  // 0059CE9C mov eax, [0x00921E54]
    c.ebx = R32(c.eax + 0xD1Cu);  // 0059CEA1 mov ebx, [eax+0xD1C]
    c.ebp = R32(c.eax + 0xD9Cu);  // 0059CEA7 mov ebp, [eax+0xD9C]
    c.edx = R32(c.eax + 0xA48u);  // 0059CEAD mov edx, [eax+0xA48]
    goto loc_0059CF06;  // 0059CEB3 jmp 0x0059CF06
loc_0059CEB5:
    c.eax = R32(0x921E54u);  // 0059CEB5 mov eax, [0x00921E54]
    c.ebx = R32(c.eax + 0xA84u);  // 0059CEBA mov ebx, [eax+0xA84]
    c.ebp = R32(c.eax + 0x8A0u);  // 0059CEC0 mov ebp, [eax+0x8A0]
    c.eax = R32(c.eax + 0xB84u);  // 0059CEC6 mov eax, [eax+0xB84]
    W32(c.esp + 0x10u, c.eax);  // 0059CECC mov [esp+0x10], eax
    goto loc_0059CF10;  // 0059CED0 jmp 0x0059CF10
loc_0059CED2:
    c.eax = R32(0x921E54u);  // 0059CED2 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xD4Cu);  // 0059CED7 mov ecx, [eax+0xD4C]
    c.ebx = R32(c.eax + 0xA78u);  // 0059CEDD mov ebx, [eax+0xA78]
    c.ebp = R32(c.eax + 0xA24u);  // 0059CEE3 mov ebp, [eax+0xA24]
    W32(c.esp + 0x10u, c.ecx);  // 0059CEE9 mov [esp+0x10], ecx
    goto loc_0059CF10;  // 0059CEED jmp 0x0059CF10
loc_0059CEEF:
    c.eax = R32(0x921E54u);  // 0059CEEF mov eax, [0x00921E54]
    c.ebx = R32(c.eax + 0xA78u);  // 0059CEF4 mov ebx, [eax+0xA78]
    c.ebp = R32(c.eax + 0xA24u);  // 0059CEFA mov ebp, [eax+0xA24]
    c.edx = R32(c.eax + 0xD4Cu);  // 0059CF00 mov edx, [eax+0xD4C]
loc_0059CF06:
    W32(c.esp + 0x10u, c.edx);  // 0059CF06 mov [esp+0x10], edx
    c.ebx = c.ebx;  // 0059CF0A lea ebx, [ebx]
loc_0059CF10:
    c.eax = c.esp + 0x14u;  // 0059CF10 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0059CF14 push eax
    c.eax = 0xAB47D9CAu;  // 0059CF15 mov eax, 0xAB47D9CA
    Push(c, c.eax);  // 0059CF1A push eax
    Push(c, c.ecx);  // 0059CF1B push ecx
    c.eax = c.esp;  // 0059CF1C mov eax, esp
    W32(c.eax, c.edi);  // 0059CF1E mov [eax], edi
    CallAt(c, 0x005B4DA0, 0x0059CF25);  // 0059CF20 call 0x005B4DA0
    c.eax = R32(c.esp + 0x20u);  // 0059CF25 mov eax, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0059CF29 add esp, 0x0C
    c.eax = c.eax - 1u;  // 0059CF2C dec eax
    if (c.eax > 0x8u) goto loc_0059CF10;  // 0059CF30 jnbe 0x0059CF10
    switch (R32(c.eax * 4 + 0x59D0B0u)) {  // 0059CF32 jmp [eax*4+0x59D0B0]
    case 0x59CF39u: goto loc_0059CF39;
    case 0x59CF54u: goto loc_0059CF54;
    case 0x59CF5Au: goto loc_0059CF5A;
    case 0x59CF62u: goto loc_0059CF62;
    case 0x59CF72u: goto loc_0059CF72;
    case 0x59D015u: goto loc_0059D015;
    case 0x59D03Bu: goto loc_0059D03B;
    case 0x59D062u: goto loc_0059D062;
    case 0x59D076u: goto loc_0059D076;
    default: return Jump(c, R32(c.eax * 4 + 0x59D0B0u));
    }
loc_0059CF39:
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 0059CF39 cvtsi2ss xmm0, ebx
loc_0059CF3D:
    Push(c, 0x43480000u);  // 0059CF3D push 0x43480000
    Push(c, c.ecx);  // 0059CF42 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0059CF43 movss [esp], xmm0
    Push(c, c.edi);  // 0059CF48 push edi
    CallAt(c, R32(0x922890u), 0x0059CF4F);  // 0059CF49 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 0059CF4F add esp, 0x0C
    goto loc_0059CF10;  // 0059CF52 jmp 0x0059CF10
loc_0059CF54:
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0059CF54 cvtsi2ss xmm0, ebp
    goto loc_0059CF3D;  // 0059CF58 jmp 0x0059CF3D
loc_0059CF5A:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 0059CF5A cvtsi2ss xmm0, [esp+0x10]
    goto loc_0059CF3D;  // 0059CF60 jmp 0x0059CF3D
loc_0059CF62:
    c.ecx = R32(0x921E54u);  // 0059CF62 mov ecx, [0x00921E54]
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0xCCCu)));  // 0059CF68 cvtsi2ss xmm0, [ecx+0xCCC]
    goto loc_0059CF3D;  // 0059CF70 jmp 0x0059CF3D
loc_0059CF72:
    c.esi = R32(0x921E54u);  // 0059CF72 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 0059CF78 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 0059CF7E add esi, 0xAE0
    if (c.eax <= 0x3u) {  // 0059CF87 jnbe 0x0059CF94
        Push(c, 0x7u);  // 0059CF89 push 0x07
        Push(c, 0x4u);  // 0059CF8B push 0x04
        c.ecx = c.esi;  // 0059CF8D mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059CF94);  // 0059CF8F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0059CF94 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 0059CF96 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 0059CF99 add eax, 0x0C
    Push(c, c.ecx);  // 0059CF9C push ecx
    c.ecx = c.esp;  // 0059CF9D mov ecx, esp
    W32(c.ecx, c.edx);  // 0059CF9F mov [ecx], edx
    CallAt(c, 0x0056A930, 0x0059CFA6);  // 0059CFA1 call 0x0056A930
    W8(c.eax, uint8_t(0x0u));  // 0059CFA6 mov byte ptr [eax], 0x00
    c.esi = R32(0x921E54u);  // 0059CFA9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 0059CFAF mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 0059CFB5 add esi, 0xAE0
    c.esp = c.esp + 0x4u;  // 0059CFBB add esp, 0x04
    if (c.eax <= 0x3u) {  // 0059CFC1 jnbe 0x0059CFCE
        Push(c, 0x7u);  // 0059CFC3 push 0x07
        Push(c, 0x4u);  // 0059CFC5 push 0x04
        c.ecx = c.esi;  // 0059CFC7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059CFCE);  // 0059CFC9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0059CFCE mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 0059CFD0 add eax, 0x0C
    c.eax = R32(c.eax);  // 0059CFD3 mov eax, [eax]
    Push(c, 0x3664BA5u);  // 0059CFD5 push 0x3664BA5
    Push(c, c.eax);  // 0059CFDA push eax
    CallAt(c, R32(0x9221A4u), 0x0059CFE1);  // 0059CFDB call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0059CFE1 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0059CFE6 add esp, 0x08
    if (c.eax != 0) {  // 0059CFEB jz 0x0059CFF2
        c.ecx = c.eax + 0x4u;  // 0059CFED lea ecx, [eax+0x04]
        goto loc_0059CFF4;  // 0059CFF0 jmp 0x0059CFF4
    }
    c.ecx = 0u;  // 0059CFF2 xor ecx, ecx
loc_0059CFF4:
    Push(c, c.ecx);  // 0059CFF4 push ecx
    c.ecx = R32(c.ecx);  // 0059CFF5 mov ecx, [ecx]
    c.eax = c.esp;  // 0059CFF7 mov eax, esp
    W32(c.eax, c.ecx);  // 0059CFF9 mov [eax], ecx
    Push(c, 0x5998E0u);  // 0059CFFB push 0x5998E0
loc_0059D000:
    Push(c, 0x0u);  // 0059D000 push 0x00
    Push(c, 0x0u);  // 0059D002 push 0x00
    Push(c, 0x0u);  // 0059D004 push 0x00
    Push(c, 0x0u);  // 0059D006 push 0x00
    CallAt(c, 0x0011A910, 0x0059D00D);  // 0059D008 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0059D00D add esp, 0x18
    goto loc_0059CF10;  // 0059D010 jmp 0x0059CF10
loc_0059D015:
    c.eax = R32(0x921E54u);  // 0059D015 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0059D01C jz 0x0059D023
        c.eax = c.eax + 0x4u;  // 0059D01E add eax, 0x04
        goto loc_0059D025;  // 0059D021 jmp 0x0059D025
    }
    c.eax = 0u;  // 0059D023 xor eax, eax
loc_0059D025:
    c.edx = R32(c.eax);  // 0059D025 mov edx, [eax]
    Push(c, 0xB2DF0E48u);  // 0059D027 push 0xB2DF0E48
    Push(c, c.edx);  // 0059D02C push edx
    CallAt(c, R32(0x9221A4u), 0x0059D033);  // 0059D02D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0059D033 add esp, 0x08
    goto loc_0059CF10;  // 0059D036 jmp 0x0059CF10
loc_0059D03B:
    Push(c, c.ecx);  // 0059D03B push ecx
    c.eax = c.esp;  // 0059D03C mov eax, esp
    W32(c.eax, c.edi);  // 0059D03E mov [eax], edi
    CallAt(c, 0x0056B680, 0x0059D045);  // 0059D040 call 0x0056B680
    c.ecx = R32(c.eax);  // 0059D045 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0059D047 add esp, 0x04
    ua = c.ecx; ub = 0x2u;
    Push(c, c.ecx);  // 0059D04D push ecx
    c.eax = c.esp;  // 0059D04E mov eax, esp
    W32(c.eax, c.edi);  // 0059D050 mov [eax], edi
    if (ua == ub) {  // 0059D052 jnz 0x0059D05B
        Push(c, 0x57CB00u);  // 0059D054 push 0x57CB00
        goto loc_0059D000;  // 0059D059 jmp 0x0059D000
    }
    Push(c, 0x5886F0u);  // 0059D05B push 0x5886F0
    goto loc_0059D000;  // 0059D060 jmp 0x0059D000
loc_0059D062:
    Push(c, 0xB6A4530u);  // 0059D062 push 0xB6A4530
    Push(c, c.edi);  // 0059D067 push edi
    CallAt(c, R32(0x9221A4u), 0x0059D06E);  // 0059D068 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0059D06E add esp, 0x08
    goto loc_0059CF10;  // 0059D071 jmp 0x0059CF10
loc_0059D076:
    c.eax = R32(0x921E54u);  // 0059D076 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0059D07D jz 0x0059D084
        c.eax = c.eax + 0x4u;  // 0059D07F add eax, 0x04
        goto loc_0059D086;  // 0059D082 jmp 0x0059D086
    }
    c.eax = 0u;  // 0059D084 xor eax, eax
loc_0059D086:
    c.eax = R32(c.eax);  // 0059D086 mov eax, [eax]
    Push(c, 0xC3130FECu);  // 0059D088 push 0xC3130FEC
    Push(c, c.eax);  // 0059D08D push eax
    CallAt(c, R32(0x9221A4u), 0x0059D094);  // 0059D08E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0059D094 add esp, 0x08
    goto loc_0059CF10;  // 0059D097 jmp 0x0059CF10
}

// BroLvl_liberator_Event4Kill_Wait_5AA800 (005AA800): the texts targetname, event4_kill_1, enemy_notarget, event4_kill_2, enemy; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, BroLvl_liberator_SpawnConvoyPlanes, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9221D0; an SEH frame
void BroLvl_liberator_Event4Kill_Wait_5AA800(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005AA800 push 0xFFFFFFFF
    Push(c, 0x34DAFDu);  // 005AA802 push 0x34DAFD
    c.eax = R32(c.fs_base);  // 005AA807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005AA80D push eax
    W32(c.fs_base, c.esp);  // 005AA80E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005AA815 sub esp, 0x08
    Push(c, c.esi);  // 005AA818 push esi
    Push(c, c.edi);  // 005AA819 push edi
    Push(c, 0x40800000u);  // 005AA81A push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005AA824);  // 005AA81F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005AA824 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005AA827 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 005AA82C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005AA835);  // 005AA830 call 0x0011EB50
    Push(c, 0x808280u);  // 005AA835 push 0x808280
    c.ecx = c.esp + 0x10u;  // 005AA83A lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0x0u);  // 005AA83E mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x005AA84B);  // 005AA846 call 0x0011EB50
    Push(c, 0x0u);  // 005AA84B push 0x00
    Push(c, 0x0u);  // 005AA84D push 0x00
    c.ecx = c.esp + 0x10u;  // 005AA84F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005AA853 push ecx
    Push(c, c.eax);  // 005AA854 push eax
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 005AA855 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221D0u), 0x005AA860);  // 005AA85A call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005AA860 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005AA863 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005AA867 mov esi, eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 005AA869 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x005AA873);  // 005AA86E call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005AA873 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005AA877 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005AA884);  // 005AA87F call 0x0011D640
    c.edi = R32(0x921E54u);  // 005AA884 mov edi, [0x00921E54]
    if (c.edi != 0) {  // 005AA88C jz 0x005AA893
        c.edi = c.edi + 0x4u;  // 005AA88E add edi, 0x04
        goto loc_005AA895;  // 005AA891 jmp 0x005AA895
    }
    c.edi = 0u;  // 005AA893 xor edi, edi
loc_005AA895:
    Push(c, c.ecx);  // 005AA895 push ecx
    c.ecx = c.esp;  // 005AA896 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005AA898 mov [esp+0x10], esp
    Push(c, 0x80823Cu);  // 005AA89C push 0x80823C
    CallAt(c, 0x0011EB50, 0x005AA8A6);  // 005AA8A1 call 0x0011EB50
    Push(c, c.ecx);  // 005AA8A6 push ecx
    W32(c.esp + 0x14u, c.esp);  // 005AA8A7 mov [esp+0x14], esp
    c.eax = c.esp;  // 005AA8AB mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005AA8AD mov byte ptr [eax], 0x01
    Push(c, c.esi);  // 005AA8B0 push esi
    Push(c, c.ecx);  // 005AA8B1 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 005AA8B2 mov [esp+0x1C], esp
    c.eax = c.esp;  // 005AA8B6 mov eax, esp
    W32(c.eax, 0x1u);  // 005AA8B8 mov dword ptr [eax], 0x01
    c.edx = R32(c.edi);  // 005AA8BE mov edx, [edi]
    Push(c, c.ecx);  // 005AA8C0 push ecx
    c.eax = c.esp;  // 005AA8C1 mov eax, esp
    W32(c.eax, c.edx);  // 005AA8C3 mov [eax], edx
    c.eax = c.esp + 0x20u;  // 005AA8C5 lea eax, [esp+0x20]
    W32(c.esp + 0x20u, c.esp);  // 005AA8C9 mov [esp+0x20], esp
    Push(c, c.eax);  // 005AA8CD push eax
    CallAt(c, 0x005A06C0, 0x005AA8D3);  // 005AA8CE call 0x005A06C0
    c.esi = R32(0x921E54u);  // 005AA8D3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005AA8D9 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005AA8DF add esi, 0xAE0
    c.esp = c.esp + 0x18u;  // 005AA8E5 add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 005AA8EA jnbe 0x005AA8F7
        Push(c, 0x4u);  // 005AA8EC push 0x04
        Push(c, 0x1u);  // 005AA8EE push 0x01
        c.ecx = c.esi;  // 005AA8F0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AA8F7);  // 005AA8F2 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0xCu);  // 005AA8F7 mov ecx, [esp+0x0C]
    c.esi = R32(c.esi);  // 005AA8FB mov esi, [esi]
    Push(c, c.ecx);  // 005AA8FD push ecx
    CallAt(c, 0x0011DB20, 0x005AA903);  // 005AA8FE call 0x0011DB20
    c.edi = c.eax;  // 005AA903 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AA905 add esp, 0x04
    if (c.edi == 0) {  // 005AA90A jnz 0x005AA911
        c.edi = 0x922E94u;  // 005AA90C mov edi, 0x922E94
    }
    Push(c, 0xAE2893A2u);  // 005AA911 push 0xAE2893A2
    c.ecx = c.edi;  // 005AA916 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA91D);  // 005AA918 call 0x0011DB70
    if (c.eax == 0) {  // 005AA91F jnz 0x005AA92E
        Push(c, c.eax);  // 005AA921 push eax
        Push(c, 0xAE2893A2u);  // 005AA922 push 0xAE2893A2
        c.ecx = c.edi;  // 005AA927 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA92E);  // 005AA929 call 0x0011EA10
    }
    c.edx = R32(c.esi);  // 005AA92E mov edx, [esi]
    W32(c.eax, c.edx);  // 005AA930 mov [eax], edx
    c.eax = R32(0x921E54u);  // 005AA932 mov eax, [0x00921E54]
    c.edx = R32(c.eax + 0xAB0u);  // 005AA937 mov edx, [eax+0xAB0]
    c.edx = c.edx + 1u;  // 005AA93D inc edx
    Push(c, 0x3F800000u);  // 005AA93E push 0x3F800000
    W32(c.eax + 0xAB0u, c.edx);  // 005AA943 mov [eax+0xAB0], edx
    CallAt(c, 0x0011E4F0, 0x005AA94E);  // 005AA949 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005AA94E add esp, 0x04
    Push(c, 0x82DDA8u);  // 005AA951 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 005AA956 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005AA95F);  // 005AA95A call 0x0011EB50
    Push(c, 0x808270u);  // 005AA95F push 0x808270
    c.ecx = c.esp + 0x10u;  // 005AA964 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0x2u);  // 005AA968 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011EB50, 0x005AA975);  // 005AA970 call 0x0011EB50
    Push(c, 0x0u);  // 005AA975 push 0x00
    Push(c, 0x0u);  // 005AA977 push 0x00
    c.ecx = c.esp + 0x10u;  // 005AA979 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005AA97D push ecx
    Push(c, c.eax);  // 005AA97E push eax
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 005AA97F mov byte ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221D0u), 0x005AA98A);  // 005AA984 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005AA98A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005AA98D lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005AA991 mov esi, eax
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 005AA993 mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D640, 0x005AA99D);  // 005AA998 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005AA99D lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005AA9A1 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005AA9AE);  // 005AA9A9 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005AA9AE mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005AA9B5 jz 0x005AA9BC
        c.edi = c.eax + 0x4u;  // 005AA9B7 lea edi, [eax+0x04]
        goto loc_005AA9BE;  // 005AA9BA jmp 0x005AA9BE
    }
    c.edi = 0u;  // 005AA9BC xor edi, edi
loc_005AA9BE:
    Push(c, c.ecx);  // 005AA9BE push ecx
    c.ecx = c.esp;  // 005AA9BF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005AA9C1 mov [esp+0x10], esp
    Push(c, 0x82DCBCu);  // 005AA9C5 push 0x82DCBC
    CallAt(c, 0x0011EB50, 0x005AA9CF);  // 005AA9CA call 0x0011EB50
    Push(c, c.ecx);  // 005AA9CF push ecx
    c.eax = c.esp;  // 005AA9D0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005AA9D2 mov [esp+0x14], esp
    W8(c.eax, uint8_t(0x0u));  // 005AA9D6 mov byte ptr [eax], 0x00
    Push(c, c.esi);  // 005AA9D9 push esi
    Push(c, c.ecx);  // 005AA9DA push ecx
    c.eax = c.esp;  // 005AA9DB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005AA9DD mov [esp+0x1C], esp
    W32(c.eax, 0x1u);  // 005AA9E1 mov dword ptr [eax], 0x01
    c.edx = R32(c.edi);  // 005AA9E7 mov edx, [edi]
    Push(c, c.ecx);  // 005AA9E9 push ecx
    c.eax = c.esp;  // 005AA9EA mov eax, esp
    W32(c.eax, c.edx);  // 005AA9EC mov [eax], edx
    c.eax = c.esp + 0x1Cu;  // 005AA9EE lea eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.esp);  // 005AA9F2 mov [esp+0x20], esp
    Push(c, c.eax);  // 005AA9F6 push eax
    CallAt(c, 0x005A06C0, 0x005AA9FC);  // 005AA9F7 call 0x005A06C0
    c.esi = R32(0x921E54u);  // 005AA9FC mov esi, [0x00921E54]
    c.edi = R32(c.eax);  // 005AAA02 mov edi, [eax]
    c.eax = R32(c.esi + 0xAE8u);  // 005AAA04 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005AAA0A add esi, 0xAE0
    c.esp = c.esp + 0x18u;  // 005AAA10 add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 005AAA15 jnbe 0x005AAA22
        Push(c, 0x4u);  // 005AAA17 push 0x04
        Push(c, 0x1u);  // 005AAA19 push 0x01
        c.ecx = c.esi;  // 005AAA1B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AAA22);  // 005AAA1D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005AAA22 mov esi, [esi]
    Push(c, c.edi);  // 005AAA24 push edi
    CallAt(c, 0x0011DB20, 0x005AAA2A);  // 005AAA25 call 0x0011DB20
    c.edi = c.eax;  // 005AAA2A mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AAA2C add esp, 0x04
    if (c.edi == 0) {  // 005AAA31 jnz 0x005AAA38
        c.edi = 0x922E94u;  // 005AAA33 mov edi, 0x922E94
    }
    Push(c, 0xAE2893A2u);  // 005AAA38 push 0xAE2893A2
    c.ecx = c.edi;  // 005AAA3D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AAA44);  // 005AAA3F call 0x0011DB70
    if (c.eax == 0) {  // 005AAA46 jnz 0x005AAA55
        Push(c, c.eax);  // 005AAA48 push eax
        Push(c, 0xAE2893A2u);  // 005AAA49 push 0xAE2893A2
        c.ecx = c.edi;  // 005AAA4E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AAA55);  // 005AAA50 call 0x0011EA10
    }
    c.ecx = R32(c.esi);  // 005AAA55 mov ecx, [esi]
    W32(c.eax, c.ecx);  // 005AAA57 mov [eax], ecx
    c.eax = R32(0x921E54u);  // 005AAA59 mov eax, [0x00921E54]
    W32(c.eax + 0xAB0u, R32(c.eax + 0xAB0u) + 1u);  // 005AAA5E inc [eax+0xAB0]
    c.ecx = R32(c.esp + 0x10u);  // 005AAA64 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 005AAA68 pop edi
    W32(c.fs_base, c.ecx);  // 005AAA69 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005AAA70 pop esi
    c.esp = c.esp + 0x14u;  // 005AAA71 add esp, 0x14
    return Ret(c);  // 005AAA74 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00570F20) { decomp::BroLvl_liberator_BombWaterImpact_2_WaitTill_570F20(ctx); }
DECOMP_FUNC(00573600) { decomp::BroLvl_liberator_WaitLoop_573600(ctx); }
DECOMP_FUNC(00574160) { decomp::BroLvl_liberator_WaitLoop_574160(ctx); }
DECOMP_FUNC(00574B70) { decomp::BroLvl_liberator_Clouds_Wait_574B70(ctx); }
DECOMP_FUNC(00574EA0) { decomp::BroLvl_liberator_Wait_574EA0(ctx); }
DECOMP_FUNC(00576B30) { decomp::BroLvl_liberator_CameraShake_Wait_576B30(ctx); }
DECOMP_FUNC(0057ED40) { decomp::BroLvl_liberator_WaitTill_57ED40(ctx); }
DECOMP_FUNC(00581A20) { decomp::BroLvl_liberator_PlayBomberDamageSound_Wait_581A20(ctx); }
DECOMP_FUNC(0058DC70) { decomp::BroLvl_liberator_WaitTillLoop_58DC70(ctx); }
DECOMP_FUNC(005982A0) { decomp::BroLvl_liberator_WaitTill_5982A0(ctx); }
DECOMP_FUNC(00598E80) { decomp::BroLvl_liberator_WaitLoop_598E80(ctx); }
DECOMP_FUNC(0059CDD0) { decomp::BroLvl_liberator_RunOnLoop_59CDD0(ctx); }
DECOMP_FUNC(005AA800) { decomp::BroLvl_liberator_Event4Kill_Wait_5AA800(ctx); }
