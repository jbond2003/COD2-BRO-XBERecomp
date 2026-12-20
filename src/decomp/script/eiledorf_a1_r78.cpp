// script / EILEDORF mission section, agent 1 round 78: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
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

// BroLvl_eiledorf_FlakvierlingsLeftLine_WaitTill_73DF70 (0073DF70): a piece of BroLvl_eilendorf_FlakvierlingsLeftLine (+0x180); the texts EIL_E01L12_KEL_ThoseScrea, EIL_E01L13_SMI_WeGottaTak, EIL_E01L14_KEL_ThatsOneOf, EIL_E01L15_SMI_HowManyMor, EIL_E01L16_KEL_ItSoundsLi, EIL_E01L17_KEL_IThinkWeGo; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C, 0x9222C4; an SEH frame
void BroLvl_eiledorf_FlakvierlingsLeftLine_WaitTill_73DF70(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0073DF70 mov eax, fs:[0x00000000]
    c.edx = R32(0x922030u);  // 0073DF76 mov edx, [0x00922030]
    Push(c, 0xFFFFFFFFu);  // 0073DF7C push 0xFFFFFFFF
    Push(c, 0x365564u);  // 0073DF7E push 0x365564
    Push(c, c.eax);  // 0073DF83 push eax
    W32(c.fs_base, c.esp);  // 0073DF84 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x88Du)));  // 0073DF8B mov cl, byte ptr [edx+0x88D]
    c.esp = c.esp - 0x8u;  // 0073DF91 sub esp, 0x08
    c.eax = 0u;  // 0073DF94 xor eax, eax
    if ((c.ecx & 0xFF) == 0) {  // 0073DF98 jnz 0x0073DF9F
        c.eax = 0x1u;  // 0073DF9A mov eax, 0x01
    }
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x968u)));  // 0073DF9F mov cl, byte ptr [edx+0x968]
    if ((c.ecx & 0xFF) == 0) {  // 0073DFA7 jnz 0x0073DFAA
        c.eax = c.eax + 1u;  // 0073DFA9 inc eax
    }
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x994u)));  // 0073DFAA mov cl, byte ptr [edx+0x994]
    if ((c.ecx & 0xFF) == 0) {  // 0073DFB2 jnz 0x0073DFB5
        c.eax = c.eax + 1u;  // 0073DFB4 inc eax
    }
    if (c.eax == 0x3u) {  // 0073DFB8 jnz 0x0073E04F
        Push(c, 0x81DFF4u);  // 0073DFBE push 0x81DFF4
        c.ecx = c.esp + 0x4u;  // 0073DFC3 lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0073DFCC);  // 0073DFC7 call 0x0011EB50
        c.eax = R32(0x922030u);  // 0073DFCC mov eax, [0x00922030]
        c.eax = R32(c.eax + 0x848u);  // 0073DFD1 mov eax, [eax+0x848]
        Push(c, 0x0u);  // 0073DFD7 push 0x00
        Push(c, 0xF7458E42u);  // 0073DFD9 push 0xF7458E42
        c.ecx = c.esp + 0x8u;  // 0073DFDE lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0073DFE2 push ecx
        Push(c, c.eax);  // 0073DFE3 push eax
        W32(c.esp + 0x20u, 0x0u);  // 0073DFE4 mov dword ptr [esp+0x20], 0x00
        CallAt(c, R32(0x92220Cu), 0x0073DFF2);  // 0073DFEC call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 0073DFF2 add esp, 0x10
        c.ecx = c.esp;  // 0073DFF5 lea ecx, [esp]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073DFF8 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0073E005);  // 0073E000 call 0x0011D640
        c.edx = R32(0x922030u);  // 0073E005 mov edx, [0x00922030]
        c.eax = 0xF7458E42u;  // 0073E00B mov eax, 0xF7458E42
        Push(c, c.eax);  // 0073E010 push eax
        Push(c, c.ecx);  // 0073E011 push ecx
        c.ecx = R32(c.edx + 0x848u);  // 0073E012 mov ecx, [edx+0x848]
        c.eax = c.esp;  // 0073E018 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0073E01A mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 0073E01E mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0073E025);  // 0073E020 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0073E025 add esp, 0x08
        Push(c, 0x81DFD8u);  // 0073E028 push 0x81DFD8
        c.ecx = c.esp + 0x4u;  // 0073E02D lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0073E036);  // 0073E031 call 0x0011EB50
        c.edx = R32(0x922030u);  // 0073E036 mov edx, [0x00922030]
        c.eax = R32(c.edx + 0x908u);  // 0073E03C mov eax, [edx+0x908]
        W32(c.esp + 0x10u, 0x1u);  // 0073E042 mov dword ptr [esp+0x10], 0x01
        goto loc_0073E135;  // 0073E04A jmp 0x0073E135
    }
    if (c.eax == 0x2u) {  // 0073E052 jnz 0x0073E08D
        Push(c, 0x0u);  // 0073E054 push 0x00
        Push(c, 0x8AF17429u);  // 0073E056 push 0x8AF17429
        Push(c, 0x5u);  // 0073E05B push 0x05
        CallAt(c, R32(0x9222C4u), 0x0073E063);  // 0073E05D call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 0073E063 add esp, 0x0C
        Push(c, 0x81DFBCu);  // 0073E066 push 0x81DFBC
        c.ecx = c.esp + 0x4u;  // 0073E06B lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0073E074);  // 0073E06F call 0x0011EB50
        c.edx = R32(0x922030u);  // 0073E074 mov edx, [0x00922030]
        c.eax = R32(c.edx + 0x908u);  // 0073E07A mov eax, [edx+0x908]
        W32(c.esp + 0x10u, 0x2u);  // 0073E080 mov dword ptr [esp+0x10], 0x02
        goto loc_0073E135;  // 0073E088 jmp 0x0073E135
    }
    if (c.eax != 0x1u) goto loc_0073E14E;  // 0073E090 jnz 0x0073E14E
    Push(c, 0x0u);  // 0073E096 push 0x00
    Push(c, 0x8AF17428u);  // 0073E098 push 0x8AF17428
    Push(c, 0x5u);  // 0073E09D push 0x05
    CallAt(c, R32(0x9222C4u), 0x0073E0A5);  // 0073E09F call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0073E0A5 add esp, 0x0C
    Push(c, 0x81DFA0u);  // 0073E0A8 push 0x81DFA0
    c.ecx = c.esp + 0x4u;  // 0073E0AD lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0073E0B6);  // 0073E0B1 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0073E0B6 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 0073E0BC mov eax, [edx+0x908]
    Push(c, 0x0u);  // 0073E0C2 push 0x00
    Push(c, 0xF7458E42u);  // 0073E0C4 push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 0073E0C9 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073E0CD push ecx
    Push(c, c.eax);  // 0073E0CE push eax
    W32(c.esp + 0x20u, 0x3u);  // 0073E0CF mov dword ptr [esp+0x20], 0x03
    CallAt(c, R32(0x92220Cu), 0x0073E0DD);  // 0073E0D7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073E0DD add esp, 0x10
    c.ecx = c.esp;  // 0073E0E0 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073E0E3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073E0F0);  // 0073E0EB call 0x0011D640
    c.edx = R32(0x922030u);  // 0073E0F0 mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 0073E0F6 mov eax, 0xF7458E42
    Push(c, c.eax);  // 0073E0FB push eax
    Push(c, c.ecx);  // 0073E0FC push ecx
    c.ecx = R32(c.edx + 0x908u);  // 0073E0FD mov ecx, [edx+0x908]
    c.eax = c.esp;  // 0073E103 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0073E105 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0073E109 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073E110);  // 0073E10B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0073E110 add esp, 0x08
    Push(c, 0x81DF84u);  // 0073E113 push 0x81DF84
    c.ecx = c.esp + 0x4u;  // 0073E118 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0073E121);  // 0073E11C call 0x0011EB50
    c.edx = R32(0x922030u);  // 0073E121 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0073E127 mov eax, [edx+0x848]
    W32(c.esp + 0x10u, 0x4u);  // 0073E12D mov dword ptr [esp+0x10], 0x04
loc_0073E135:
    Push(c, 0x0u);  // 0073E135 push 0x00
    Push(c, 0xF7458E42u);  // 0073E137 push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 0073E13C lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073E140 push ecx
    Push(c, c.eax);  // 0073E141 push eax
    CallAt(c, R32(0x92220Cu), 0x0073E148);  // 0073E142 call [0x0092220C]
    c.ecx = c.esp + 0x10u;  // 0073E148 lea ecx, [esp+0x10]
    goto loc_0073E187;  // 0073E14C jmp 0x0073E187
loc_0073E14E:
    Push(c, 0x81DF68u);  // 0073E14E push 0x81DF68
    c.ecx = c.esp + 0x8u;  // 0073E153 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073E15C);  // 0073E157 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0073E15C mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0073E162 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 0073E168 push 0x00
    Push(c, 0xF7458E42u);  // 0073E16A push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 0073E16F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0073E173 push ecx
    Push(c, c.eax);  // 0073E174 push eax
    W32(c.esp + 0x20u, 0x5u);  // 0073E175 mov dword ptr [esp+0x20], 0x05
    CallAt(c, R32(0x92220Cu), 0x0073E183);  // 0073E17D call [0x0092220C]
    c.ecx = c.esp + 0x14u;  // 0073E183 lea ecx, [esp+0x14]
loc_0073E187:
    c.esp = c.esp + 0x10u;  // 0073E187 add esp, 0x10
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073E18A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073E197);  // 0073E192 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073E197 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0073E19B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0073E1A2 add esp, 0x14
    return Ret(c);  // 0073E1A5 ret
}

// BroLvl_eiledorf_SetupNorthTrenchTriggers_WaitOnObject_7411D0 (007411D0): the texts north_trench_trig1, north_trench_trig2, north_trench_trig3, north_trench_trig4, north_trench_trig5, north_trench_trig6, north_trench_trig7; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922540; an SEH frame
void BroLvl_eiledorf_SetupNorthTrenchTriggers_WaitOnObject_7411D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007411D0 push 0xFFFFFFFF
    Push(c, 0x3659DAu);  // 007411D2 push 0x3659DA
    c.eax = R32(c.fs_base);  // 007411D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007411DD push eax
    W32(c.fs_base, c.esp);  // 007411DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007411E5 sub esp, 0x08
    c.eax = R32(0x922030u);  // 007411E8 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x8C8u);  // 007411ED mov ecx, [eax+0x8C8]
    Push(c, c.esi);  // 007411F3 push esi
    Push(c, c.ecx);  // 007411F4 push ecx
    CallAt(c, 0x0011E780, 0x007411FA);  // 007411F5 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 007411FA add esp, 0x04
    Push(c, 0x81E8DCu);  // 007411FD push 0x81E8DC
    c.ecx = c.esp + 0x8u;  // 00741202 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0074120B);  // 00741206 call 0x0011EB50
    Push(c, 0x0u);  // 0074120B push 0x00
    Push(c, 0x0u);  // 0074120D push 0x00
    Push(c, 0x0u);  // 0074120F push 0x00
    c.edx = c.esp + 0x10u;  // 00741211 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741215 push 0xD786B4C
    Push(c, c.edx);  // 0074121A push edx
    W32(c.esp + 0x28u, 0x0u);  // 0074121B mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00741229);  // 00741223 call [0x009221C4]
    Push(c, c.eax);  // 00741229 push eax
    CallAt(c, R32(0x922540u), 0x00741230);  // 0074122A call [0x00922540]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00741230 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00741233 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741236 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0074123A mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741243);  // 0074123E call 0x0011D640
    Push(c, 0x81E8C8u);  // 00741243 push 0x81E8C8
    c.ecx = c.esp + 0x8u;  // 00741248 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741251);  // 0074124C call 0x0011EB50
    Push(c, 0x0u);  // 00741251 push 0x00
    Push(c, 0x0u);  // 00741253 push 0x00
    Push(c, 0x0u);  // 00741255 push 0x00
    c.eax = c.esp + 0x10u;  // 00741257 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0074125B push 0xD786B4C
    Push(c, c.eax);  // 00741260 push eax
    W32(c.esp + 0x28u, 0x1u);  // 00741261 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x0074126F);  // 00741269 call [0x009221C4]
    Push(c, c.eax);  // 0074126F push eax
    CallAt(c, R32(0x922540u), 0x00741276);  // 00741270 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00741276 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741279 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0074127D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741286);  // 00741281 call 0x0011D640
    Push(c, 0x81E8B4u);  // 00741286 push 0x81E8B4
    c.ecx = c.esp + 0x8u;  // 0074128B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741294);  // 0074128F call 0x0011EB50
    Push(c, 0x0u);  // 00741294 push 0x00
    Push(c, 0x0u);  // 00741296 push 0x00
    Push(c, 0x0u);  // 00741298 push 0x00
    c.ecx = c.esp + 0x10u;  // 0074129A lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0074129E push 0xD786B4C
    Push(c, c.ecx);  // 007412A3 push ecx
    W32(c.esp + 0x28u, 0x2u);  // 007412A4 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221C4u), 0x007412B2);  // 007412AC call [0x009221C4]
    Push(c, c.eax);  // 007412B2 push eax
    CallAt(c, R32(0x922540u), 0x007412B9);  // 007412B3 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007412B9 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 007412BC lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 007412C0 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007412C9);  // 007412C4 call 0x0011D640
    Push(c, 0x81E8A0u);  // 007412C9 push 0x81E8A0
    c.ecx = c.esp + 0x8u;  // 007412CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007412D7);  // 007412D2 call 0x0011EB50
    Push(c, 0x0u);  // 007412D7 push 0x00
    Push(c, 0x0u);  // 007412D9 push 0x00
    Push(c, 0x0u);  // 007412DB push 0x00
    c.edx = c.esp + 0x10u;  // 007412DD lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 007412E1 push 0xD786B4C
    Push(c, c.edx);  // 007412E6 push edx
    W32(c.esp + 0x28u, 0x3u);  // 007412E7 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221C4u), 0x007412F5);  // 007412EF call [0x009221C4]
    Push(c, c.eax);  // 007412F5 push eax
    CallAt(c, R32(0x922540u), 0x007412FC);  // 007412F6 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007412FC add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 007412FF lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741303 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0074130C);  // 00741307 call 0x0011D640
    Push(c, 0x81E88Cu);  // 0074130C push 0x81E88C
    c.ecx = c.esp + 0x8u;  // 00741311 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0074131A);  // 00741315 call 0x0011EB50
    Push(c, 0x0u);  // 0074131A push 0x00
    Push(c, 0x0u);  // 0074131C push 0x00
    Push(c, 0x0u);  // 0074131E push 0x00
    c.eax = c.esp + 0x10u;  // 00741320 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741324 push 0xD786B4C
    Push(c, c.eax);  // 00741329 push eax
    W32(c.esp + 0x28u, 0x4u);  // 0074132A mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x9221C4u), 0x00741338);  // 00741332 call [0x009221C4]
    Push(c, c.eax);  // 00741338 push eax
    CallAt(c, R32(0x922540u), 0x0074133F);  // 00741339 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074133F add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741342 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741346 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0074134F);  // 0074134A call 0x0011D640
    Push(c, 0x81E878u);  // 0074134F push 0x81E878
    c.ecx = c.esp + 0x8u;  // 00741354 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0074135D);  // 00741358 call 0x0011EB50
    Push(c, 0x0u);  // 0074135D push 0x00
    Push(c, 0x0u);  // 0074135F push 0x00
    Push(c, 0x0u);  // 00741361 push 0x00
    c.ecx = c.esp + 0x10u;  // 00741363 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741367 push 0xD786B4C
    Push(c, c.ecx);  // 0074136C push ecx
    W32(c.esp + 0x28u, 0x5u);  // 0074136D mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x9221C4u), 0x0074137B);  // 00741375 call [0x009221C4]
    Push(c, c.eax);  // 0074137B push eax
    CallAt(c, R32(0x922540u), 0x00741382);  // 0074137C call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00741382 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741385 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741389 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741392);  // 0074138D call 0x0011D640
    Push(c, 0x81E864u);  // 00741392 push 0x81E864
    c.ecx = c.esp + 0xCu;  // 00741397 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007413A0);  // 0074139B call 0x0011EB50
    Push(c, 0x0u);  // 007413A0 push 0x00
    Push(c, 0x0u);  // 007413A2 push 0x00
    Push(c, 0x0u);  // 007413A4 push 0x00
    c.edx = c.esp + 0x14u;  // 007413A6 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 007413AA push 0xD786B4C
    Push(c, c.edx);  // 007413AF push edx
    W32(c.esp + 0x28u, 0x6u);  // 007413B0 mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x9221C4u), 0x007413BE);  // 007413B8 call [0x009221C4]
    Push(c, c.eax);  // 007413BE push eax
    CallAt(c, R32(0x922540u), 0x007413C5);  // 007413BF call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007413C5 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 007413C8 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 007413CC mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007413D5);  // 007413D0 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 007413D5 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 007413D9 pop esi
    W32(c.fs_base, c.ecx);  // 007413DA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007413E1 add esp, 0x14
    return Ret(c);  // 007413E4 ret
}

// BroLvl_eiledorf_PlayerStartNode_Wait_742610 (00742610): the texts script_origin, targetname, player_start_node; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitTill; the script interface's 0x922B20, 0x9222F0, 0x92250C, 0x9224FC, 0x9221CC, 0x922AB8, 0x922794, 0x922540; an SEH frame
void BroLvl_eiledorf_PlayerStartNode_Wait_742610(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00742610 push 0xFFFFFFFF
    Push(c, 0x365BB0u);  // 00742612 push 0x365BB0
    c.eax = R32(c.fs_base);  // 00742617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074261D push eax
    W32(c.fs_base, c.esp);  // 0074261E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00742625 sub esp, 0x38
    Push(c, c.esi);  // 00742628 push esi
    Push(c, c.edi);  // 00742629 push edi
    Push(c, 0x83AB88u);  // 0074262A push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 0074262F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00742638);  // 00742633 call 0x0011EB50
    c.eax = R32(0x922044u);  // 00742638 mov eax, [0x00922044]
    Push(c, c.eax);  // 0074263D push eax
    c.ecx = c.esp + 0x2Cu;  // 0074263E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00742642 push ecx
    W32(c.esp + 0x50u, 0x0u);  // 00742643 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x922B20u), 0x00742651);  // 0074264B call [0x00922B20]
    c.edx = R32(c.eax);  // 00742651 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 00742653 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 00742657 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 0074265A mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0074265E mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00742661 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00742663 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00742667 push eax
    c.ecx = c.esp + 0x18u;  // 00742668 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074266C push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0074266D mov [esp+0x2C], edx
    CallAt(c, R32(0x9222F0u), 0x00742677);  // 00742671 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00742677 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074267A lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0074267E mov edi, eax
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00742680 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074268D);  // 00742688 call 0x0011D640
    c.edx = R32(0x922030u);  // 0074268D mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x7F8u);  // 00742693 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00742699 push eax
    CallAt(c, R32(0x92250Cu), 0x007426A0);  // 0074269A call [0x0092250C]
    c.eax = R32(0x922030u);  // 007426A0 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x7F8u);  // 007426A5 mov eax, [eax+0x7F8]
    Push(c, c.edi);  // 007426AB push edi
    Push(c, c.eax);  // 007426AC push eax
    CallAt(c, R32(0x9224FCu), 0x007426B3);  // 007426AD call [0x009224FC]
    c.esp = c.esp + 0xCu;  // 007426B3 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 007426B6 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 007426BB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007426C4);  // 007426BF call 0x0011EB50
    Push(c, 0x81EA70u);  // 007426C4 push 0x81EA70
    c.ecx = c.esp + 0xCu;  // 007426C9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0x1u);  // 007426CD mov dword ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x007426DA);  // 007426D5 call 0x0011EB50
    Push(c, 0x0u);  // 007426DA push 0x00
    Push(c, 0x0u);  // 007426DC push 0x00
    c.ecx = c.esp + 0x14u;  // 007426DE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007426E2 push ecx
    c.edx = c.esp + 0x14u;  // 007426E3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007426E7 push edx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 007426E8 mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221CCu), 0x007426F3);  // 007426ED call [0x009221CC]
    c.esi = c.eax;  // 007426F3 mov esi, eax
    c.esp = c.esp + 0x10u;  // 007426F5 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 007426FB jnz 0x007426FF
        c.esi = 0u;  // 007426FD xor esi, esi
    }
    c.ecx = c.esp + 0x8u;  // 007426FF lea ecx, [esp+0x08]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00742703 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0074270D);  // 00742708 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0074270D lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00742711 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074271E);  // 00742719 call 0x0011D640
    c.eax = c.esp + 0x34u;  // 0074271E lea eax, [esp+0x34]
    Push(c, c.esi);  // 00742722 push esi
    Push(c, c.eax);  // 00742723 push eax
    CallAt(c, R32(0x922AB8u), 0x0074272A);  // 00742724 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0074272A mov ecx, [eax]
    Push(c, 0x3E800000u);  // 0074272C push 0x3E800000
    W32(c.esp + 0x28u, c.ecx);  // 00742731 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00742735 mov edx, [eax+0x04]
    Push(c, 0x3E800000u);  // 00742738 push 0x3E800000
    Push(c, 0x40600000u);  // 0074273D push 0x40600000
    c.ecx = c.esp + 0x30u;  // 00742742 lea ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 00742746 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0074274A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0074274D push ecx
    Push(c, c.edi);  // 0074274E push edi
    W32(c.esp + 0x40u, c.eax);  // 0074274F mov [esp+0x40], eax
    CallAt(c, R32(0x922794u), 0x00742759);  // 00742753 call [0x00922794]
    Push(c, 0x40666666u);  // 00742759 push 0x40666666
    CallAt(c, 0x0011E4F0, 0x00742763);  // 0074275E call 0x0011E4F0
    c.eax = R32(0x922030u);  // 00742763 mov eax, [0x00922030]
    c.esp = c.esp + 0x20u;  // 00742768 add esp, 0x20
    if (c.eax != 0) {  // 0074276D jz 0x00742774
        c.ecx = c.eax + 0x4u;  // 0074276F lea ecx, [eax+0x04]
        goto loc_00742776;  // 00742772 jmp 0x00742776
    }
    c.ecx = 0u;  // 00742774 xor ecx, ecx
loc_00742776:
    c.edx = R32(c.ecx);  // 00742776 mov edx, [ecx]
    c.eax = 0xF275E839u;  // 00742778 mov eax, 0xF275E839
    Push(c, c.eax);  // 0074277D push eax
    Push(c, c.ecx);  // 0074277E push ecx
    c.eax = c.esp;  // 0074277F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00742781 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00742785 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0074278C);  // 00742787 call 0x0011E570
    c.eax = R32(0x922030u);  // 0074278C mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x7F8u);  // 00742791 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00742797 push ecx
    CallAt(c, R32(0x92250Cu), 0x0074279E);  // 00742798 call [0x0092250C]
    Push(c, c.edi);  // 0074279E push edi
    CallAt(c, R32(0x922540u), 0x007427A5);  // 0074279F call [0x00922540]
    c.ecx = R32(c.esp + 0x50u);  // 007427A5 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x10u;  // 007427A9 add esp, 0x10
    c.edi = Pop(c);  // 007427AC pop edi
    W32(c.fs_base, c.ecx);  // 007427AD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007427B4 pop esi
    c.esp = c.esp + 0x44u;  // 007427B5 add esp, 0x44
    return Ret(c);  // 007427B8 ret
}

// BroLvl_eiledorf_Wait_7457B0 (007457B0): calls Scr_GetArgStrings, DynArray_Resize, ScrHandle_GetString2B48, ScriptString_Release, Scr_Wait, Scr_Free; the script interface's 0x92222C, 0x9221C4, 0x922B20, 0x922794; an SEH frame
void BroLvl_eiledorf_Wait_7457B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007457B0 push 0xFFFFFFFF
    Push(c, 0x365FAEu);  // 007457B2 push 0x365FAE
    c.eax = R32(c.fs_base);  // 007457B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007457BD push eax
    W32(c.fs_base, c.esp);  // 007457BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 007457C5 sub esp, 0x2C
    Push(c, c.ebx);  // 007457C8 push ebx
    Push(c, c.esi);  // 007457C9 push esi
    Push(c, c.edi);  // 007457CA push edi
    c.ebx = 0u;  // 007457CB xor ebx, ebx
    W32(c.esp + 0x40u, c.ebx);  // 007457CD mov [esp+0x40], ebx
    W32(c.esp + 0x14u, c.ebx);  // 007457D1 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 007457D5 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 007457D9 mov [esp+0x1C], ebx
    Push(c, c.ebx);  // 007457DD push ebx
    c.ecx = c.esp + 0x18u;  // 007457DE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007457E2 push ecx
    c.eax = 0xD786B4Cu;  // 007457E3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 007457E8 push eax
    c.edx = c.esp + 0x58u;  // 007457E9 lea edx, [esp+0x58]
    Push(c, c.edx);  // 007457ED push edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 007457EE mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011F5D0, 0x007457F8);  // 007457F3 call 0x0011F5D0
    c.eax = R32(c.esp + 0x2Cu);  // 007457F8 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 007457FC push eax
    CallAt(c, R32(0x92222Cu), 0x00745803);  // 007457FD call [0x0092222C]
    c.esi = c.eax;  // 00745803 mov esi, eax
    c.eax = R32(c.esp + 0x30u);  // 00745805 mov eax, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 00745809 add esp, 0x14
    if (c.esi >= c.eax) {  // 0074580E jb 0x00745821
        c.edx = c.esi + 0x4u;  // 00745810 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00745813 push edx
        c.eax = c.esi + 0x1u;  // 00745814 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00745817 push eax
        c.ecx = c.esp + 0x1Cu;  // 00745818 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x00745821);  // 0074581C call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x14u);  // 00745821 mov ecx, [esp+0x14]
    c.eax = c.ecx + c.esi * 4;  // 00745825 lea eax, [ecx+esi*4]
    c.esi = R32(c.eax);  // 00745828 mov esi, [eax]
    c.edx = c.esp + 0x10u;  // 0074582A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0074582E push edx
    c.ecx = c.esp + 0x10u;  // 0074582F lea ecx, [esp+0x10]
    W32(c.esp + 0x10u, c.esi);  // 00745833 mov [esp+0x10], esi
    CallAt(c, 0x00119E50, 0x0074583C);  // 00745837 call 0x00119E50
    Push(c, c.ebx);  // 0074583C push ebx
    Push(c, c.ebx);  // 0074583D push ebx
    Push(c, c.ebx);  // 0074583E push ebx
    Push(c, 0xD786B4Cu);  // 0074583F push 0xD786B4C
    Push(c, c.eax);  // 00745844 push eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00745845 mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x00745850);  // 0074584A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00745850 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00745853 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00745857 mov edi, eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00745859 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00745863);  // 0074585E call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 00745863 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 00745867 push esi
    Push(c, c.eax);  // 00745868 push eax
    CallAt(c, R32(0x922B20u), 0x0074586F);  // 00745869 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074586F mov ecx, [eax]
    c.esi = R32(c.esp + 0x50u);  // 00745871 mov esi, [esp+0x50]
    Push(c, c.ebx);  // 00745875 push ebx
    W32(c.esp + 0x2Cu, c.ecx);  // 00745876 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0074587A mov edx, [eax+0x04]
    Push(c, c.ebx);  // 0074587D push ebx
    Push(c, 0x3D4CCCCDu);  // 0074587E push 0x3D4CCCCD
    c.ecx = c.esp + 0x34u;  // 00745883 lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 00745887 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0074588B mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0074588E push ecx
    Push(c, c.esi);  // 0074588F push esi
    W32(c.esp + 0x44u, c.eax);  // 00745890 mov [esp+0x44], eax
    CallAt(c, R32(0x922794u), 0x0074589A);  // 00745894 call [0x00922794]
    Push(c, 0x3DCCCCCDu);  // 0074589A push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x007458A4);  // 0074589F call 0x0011E4F0
    c.edx = c.esp + 0x4Cu;  // 007458A4 lea edx, [esp+0x4C]
    Push(c, c.edi);  // 007458A8 push edi
    Push(c, c.edx);  // 007458A9 push edx
    CallAt(c, R32(0x922B20u), 0x007458B0);  // 007458AA call [0x00922B20]
    c.ecx = R32(c.eax);  // 007458B0 mov ecx, [eax]
    Push(c, c.ebx);  // 007458B2 push ebx
    W32(c.esp + 0x4Cu, c.ecx);  // 007458B3 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 007458B7 mov edx, [eax+0x04]
    Push(c, c.ebx);  // 007458BA push ebx
    Push(c, 0x40800000u);  // 007458BB push 0x40800000
    c.ecx = c.esp + 0x54u;  // 007458C0 lea ecx, [esp+0x54]
    W32(c.esp + 0x58u, c.edx);  // 007458C4 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 007458C8 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 007458CB push ecx
    Push(c, c.esi);  // 007458CC push esi
    W32(c.esp + 0x64u, c.eax);  // 007458CD mov [esp+0x64], eax
    CallAt(c, R32(0x922794u), 0x007458D7);  // 007458D1 call [0x00922794]
    c.eax = R32(c.esp + 0x50u);  // 007458D7 mov eax, [esp+0x50]
    c.esp = c.esp + 0x3Cu;  // 007458DB add esp, 0x3C
    c.edi = Pop(c);  // 007458DE pop edi
    c.esi = Pop(c);  // 007458DF pop esi
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007458E0 mov byte ptr [esp+0x38], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 007458E6 pop ebx
    if (ua != ub) {  // 007458E7 jz 0x007458F2
        Push(c, c.eax);  // 007458E9 push eax
        CallAt(c, 0x002F5E10, 0x007458EF);  // 007458EA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007458EF add esp, 0x04
    }
    c.ecx = c.esp + 0x40u;  // 007458F2 lea ecx, [esp+0x40]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007458F6 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00745903);  // 007458FE call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00745903 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 00745907 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x38u;  // 0074590E add esp, 0x38
    return Ret(c);  // 00745911 ret
}

// BroLvl_eiledorf_WaitTillLoop_746460 (00746460): the texts bridge_sherman3_target; calls Scr_WaitTill, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x922188, 0x9221A4, 0x92222C, 0x922B20, 0x9228C8, 0x9228D4, 0x922238; a loop; an SEH frame
void BroLvl_eiledorf_WaitTillLoop_746460(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00746460 push 0xFFFFFFFF
    Push(c, 0x366056u);  // 00746462 push 0x366056
    c.eax = R32(c.fs_base);  // 00746467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074646D push eax
    W32(c.fs_base, c.esp);  // 0074646E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00746475 sub esp, 0x24
    Push(c, c.ebx);  // 00746478 push ebx
    Push(c, c.ebp);  // 00746479 push ebp
    c.ebx = 0u;  // 0074647A xor ebx, ebx
    Push(c, c.esi);  // 0074647C push esi
    Push(c, c.edi);  // 0074647D push edi
    W32(c.esp + 0x10u, c.ebx);  // 0074647E mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00746482 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00746486 mov [esp+0x18], ebx
    c.esi = R32(c.esp + 0x44u);  // 0074648A mov esi, [esp+0x44]
    Push(c, 0x6730AE8u);  // 0074648E push 0x6730AE8
    Push(c, c.esi);  // 00746493 push esi
    W32(c.esp + 0x44u, c.ebx);  // 00746494 mov [esp+0x44], ebx
    CallAt(c, R32(0x922188u), 0x0074649E);  // 00746498 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0074649E add esp, 0x08
    c.eax = 0x485DE552u;  // 007464A1 mov eax, 0x485DE552
    Push(c, c.eax);  // 007464A6 push eax
    Push(c, c.ecx);  // 007464A7 push ecx
    c.eax = c.esp;  // 007464A8 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007464AA mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 007464AE mov [eax], esi
    CallAt(c, 0x0011E570, 0x007464B5);  // 007464B0 call 0x0011E570
    c.eax = R32(0x922030u);  // 007464B5 mov eax, [0x00922030]
    W8(c.eax + 0x963u, uint8_t(0x1u));  // 007464BA mov byte ptr [eax+0x963], 0x01
    c.eax = R32(0x922030u);  // 007464C1 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 007464C6 add esp, 0x08
    if (c.eax != c.ebx) {  // 007464CB jz 0x007464D2
        c.eax = c.eax + 0x4u;  // 007464CD add eax, 0x04
        goto loc_007464D4;  // 007464D0 jmp 0x007464D4
    }
    c.eax = 0u;  // 007464D2 xor eax, eax
loc_007464D4:
    c.eax = R32(c.eax);  // 007464D4 mov eax, [eax]
    Push(c, 0x45574D94u);  // 007464D6 push 0x45574D94
    Push(c, c.eax);  // 007464DB push eax
    CallAt(c, R32(0x9221A4u), 0x007464E2);  // 007464DC call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007464E2 add esp, 0x08
    Push(c, 0x81EC98u);  // 007464E5 push 0x81EC98
    c.ecx = c.esp + 0x48u;  // 007464EA lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x007464F3);  // 007464EE call 0x0011EB50
    Push(c, c.ebx);  // 007464F3 push ebx
    c.ecx = c.esp + 0x14u;  // 007464F4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007464F8 push ecx
    c.eax = 0xD786B4Cu;  // 007464F9 mov eax, 0xD786B4C
    Push(c, c.eax);  // 007464FE push eax
    c.edx = c.esp + 0x50u;  // 007464FF lea edx, [esp+0x50]
    Push(c, c.edx);  // 00746503 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00746504 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x0074650E);  // 00746509 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0074650E add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 00746511 lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00746515 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0074651E);  // 00746519 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 0074651E mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    c.ebp = c.eax;  // 00746524 mov ebp, eax
    if (ua == ub) goto loc_007465D3;  // 00746526 jz 0x007465D3
    c.ebx = 0x3D70A110u;  // 0074652C mov ebx, 0x3D70A110
loc_00746531:
    Push(c, c.ebp);  // 00746531 push ebp
    CallAt(c, R32(0x92222Cu), 0x00746538);  // 00746532 call [0x0092222C]
    c.edi = c.eax;  // 00746538 mov edi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 0074653A mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0074653E add esp, 0x04
    if (c.edi >= c.eax) {  // 00746543 jb 0x00746556
        c.ecx = c.edi + 0x4u;  // 00746545 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 00746548 push ecx
        c.edx = c.edi + 0x1u;  // 00746549 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0074654C push edx
        c.ecx = c.esp + 0x18u;  // 0074654D lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00746556);  // 00746551 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x10u);  // 00746556 mov eax, [esp+0x10]
    c.ecx = R32(c.eax + c.edi * 4);  // 0074655A mov ecx, [eax+edi*4]
    c.eax = c.eax + c.edi * 4;  // 0074655D lea eax, [eax+edi*4]
    Push(c, c.ecx);  // 00746560 push ecx
    c.edx = c.esp + 0x2Cu;  // 00746561 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00746565 push edx
    CallAt(c, R32(0x922B20u), 0x0074656C);  // 00746566 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074656C mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0074656E mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00746572 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x24u;  // 00746575 lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 00746579 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0074657D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00746580 push ecx
    Push(c, c.esi);  // 00746581 push esi
    W32(c.esp + 0x34u, c.eax);  // 00746582 mov [esp+0x34], eax
    CallAt(c, R32(0x9228C8u), 0x0074658C);  // 00746586 call [0x009228C8]
    c.esp = c.esp + 0x10u;  // 0074658C add esp, 0x10
    Push(c, c.ebx);  // 0074658F push ebx
    Push(c, c.ecx);  // 00746590 push ecx
    c.eax = c.esp;  // 00746591 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00746593 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 00746597 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0074659E);  // 00746599 call 0x0011E570
    Push(c, 0x3F000000u);  // 0074659E push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x007465A8);  // 007465A3 call 0x0011E4F0
    Push(c, c.esi);  // 007465A8 push esi
    CallAt(c, R32(0x9228D4u), 0x007465AF);  // 007465A9 call [0x009228D4]
    Push(c, 0x40800000u);  // 007465AF push 0x40800000
    Push(c, 0x40000000u);  // 007465B4 push 0x40000000
    CallAt(c, R32(0x922238u), 0x007465BF);  // 007465B9 call [0x00922238]
    FstpF(c, c.esp + 0x14u);  // 007465BF fstp [esp+0x14]
    c.esp = c.esp + 0x14u;  // 007465C3 add esp, 0x14
    CallAt(c, 0x0011E4F0, 0x007465CB);  // 007465C6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007465CB add esp, 0x04
    goto loc_00746531;  // 007465CE jmp 0x00746531
loc_007465D3:
    c.eax = R32(c.esp + 0x10u);  // 007465D3 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 007465D9 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 007465E1 jz 0x007465EC
        Push(c, c.eax);  // 007465E3 push eax
        CallAt(c, 0x002F5E10, 0x007465E9);  // 007465E4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007465E9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 007465EC mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 007465F0 pop edi
    c.esi = Pop(c);  // 007465F1 pop esi
    c.ebp = Pop(c);  // 007465F2 pop ebp
    W32(c.fs_base, c.ecx);  // 007465F3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007465FA pop ebx
    c.esp = c.esp + 0x30u;  // 007465FB add esp, 0x30
    return Ret(c);  // 007465FE ret
}

// BroLvl_eiledorf_WaitTillLoop_7473F0 (007473F0): the texts cemetery_mist; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_WaitTill, Scr_Free; the script interface's 0x9221DC, 0x922540; a loop; an SEH frame
void BroLvl_eiledorf_WaitTillLoop_7473F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007473F0 push 0xFFFFFFFF
    Push(c, 0x366182u);  // 007473F2 push 0x366182
    c.eax = R32(c.fs_base);  // 007473F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007473FD push eax
    W32(c.fs_base, c.esp);  // 007473FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00747405 sub esp, 0x14
    Push(c, c.ebx);  // 00747408 push ebx
    c.ebx = 0u;  // 00747409 xor ebx, ebx
    Push(c, c.esi);  // 0074740B push esi
    W32(c.esp + 0x10u, c.ebx);  // 0074740C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00747410 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00747414 mov [esp+0x18], ebx
    Push(c, 0x81ED4Cu);  // 00747418 push 0x81ED4C
    c.ecx = c.esp + 0xCu;  // 0074741D lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 00747421 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0074742A);  // 00747425 call 0x0011EB50
    Push(c, c.ebx);  // 0074742A push ebx
    c.ecx = c.esp + 0x14u;  // 0074742B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0074742F push ecx
    c.eax = 0x2D36ED4Eu;  // 00747430 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00747435 push eax
    c.edx = c.esp + 0x14u;  // 00747436 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0074743A push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0074743B mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x00747445);  // 00747440 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00747445 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00747448 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0074744C mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00747455);  // 00747450 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 00747455 mov edx, [esp+0x18]
    c.eax = 0u;  // 00747459 xor eax, eax
    c.esi = 0u;  // 0074745B xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0074745F setnle al
    if (c.eax == c.ebx) goto loc_007474DB;  // 00747464 jz 0x007474DB
    goto loc_00747470;  // 00747466 jmp 0x00747470
loc_00747470:
    Push(c, 0x81ED4Cu);  // 00747470 push 0x81ED4C
    c.ecx = c.esp + 0xCu;  // 00747475 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074747E);  // 00747479 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 00747482 mov byte ptr [esp+0x24], 0x02
    if (ua < ub) {  // 00747487 jnb 0x00747492
        c.eax = R32(c.esp + 0x10u);  // 00747489 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0074748D lea eax, [eax+esi*4]
        goto loc_007474AA;  // 00747490 jmp 0x007474AA
    }
    c.eax = c.esi + 0x1u;  // 00747492 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00747495 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00747498 push ecx
    Push(c, c.eax);  // 00747499 push eax
    c.ecx = c.esp + 0x18u;  // 0074749A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007474A3);  // 0074749E call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 007474A3 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 007474A7 lea eax, [edx+esi*4]
loc_007474AA:
    c.eax = R32(c.eax);  // 007474AA mov eax, [eax]
    Push(c, c.ebx);  // 007474AC push ebx
    Push(c, c.ebx);  // 007474AD push ebx
    Push(c, c.ebx);  // 007474AE push ebx
    c.ecx = c.esp + 0x14u;  // 007474AF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007474B3 push ecx
    Push(c, c.eax);  // 007474B4 push eax
    CallAt(c, R32(0x9221DCu), 0x007474BB);  // 007474B5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007474BB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 007474BE lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 007474C2 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x007474CB);  // 007474C6 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 007474CB mov edx, [esp+0x18]
    c.esi = c.esi + 1u;  // 007474CF inc esi
    c.eax = 0u;  // 007474D0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 007474D4 setl al
    if (c.eax != c.ebx) goto loc_00747470;  // 007474D9 jnz 0x00747470
loc_007474DB:
    c.eax = R32(0x922030u);  // 007474DB mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 007474E2 jz 0x007474E9
        c.ecx = c.eax + 0x4u;  // 007474E4 lea ecx, [eax+0x04]
        goto loc_007474EB;  // 007474E7 jmp 0x007474EB
    }
    c.ecx = 0u;  // 007474E9 xor ecx, ecx
loc_007474EB:
    c.edx = R32(c.ecx);  // 007474EB mov edx, [ecx]
    c.eax = 0x7AE89998u;  // 007474ED mov eax, 0x7AE89998
    Push(c, c.eax);  // 007474F2 push eax
    Push(c, c.ecx);  // 007474F3 push ecx
    c.eax = c.esp;  // 007474F4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007474F6 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 007474FA mov [eax], edx
    CallAt(c, 0x0011E570, 0x00747501);  // 007474FC call 0x0011E570
    c.ecx = R32(c.esp + 0x20u);  // 00747501 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00747505 xor eax, eax
    c.esp = c.esp + 0x8u;  // 00747507 add esp, 0x08
    c.esi = 0u;  // 0074750A xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0074750E setnle al
    if (c.eax == c.ebx) goto loc_00747556;  // 00747513 jz 0x00747556
loc_00747515:
    if (c.esi < c.ecx) {  // 00747517 jnb 0x00747522
        c.eax = R32(c.esp + 0x10u);  // 00747519 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0074751D lea eax, [eax+esi*4]
        goto loc_0074753A;  // 00747520 jmp 0x0074753A
    }
    c.eax = c.esi + 0x1u;  // 00747522 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00747525 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00747528 push ecx
    Push(c, c.eax);  // 00747529 push eax
    c.ecx = c.esp + 0x18u;  // 0074752A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00747533);  // 0074752E call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00747533 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00747537 lea eax, [edx+esi*4]
loc_0074753A:
    c.eax = R32(c.eax);  // 0074753A mov eax, [eax]
    Push(c, c.eax);  // 0074753C push eax
    CallAt(c, R32(0x922540u), 0x00747543);  // 0074753D call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 00747543 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00747547 add esp, 0x04
    c.esi = c.esi + 1u;  // 0074754A inc esi
    c.eax = 0u;  // 0074754B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0074754F setl al
    if (c.eax != c.ebx) goto loc_00747515;  // 00747554 jnz 0x00747515
loc_00747556:
    c.eax = R32(c.esp + 0x10u);  // 00747556 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0074755C mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 00747564 jz 0x0074756F
        Push(c, c.eax);  // 00747566 push eax
        CallAt(c, 0x002F5E10, 0x0074756C);  // 00747567 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074756C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0074756F mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 00747573 pop esi
    W32(c.fs_base, c.ecx);  // 00747574 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074757B pop ebx
    c.esp = c.esp + 0x20u;  // 0074757C add esp, 0x20
    return Ret(c);  // 0074757F ret
}

// BroLvl_eiledorf_NebelFire_WaitLoop_749D8D (00749D8D): a piece of BroLvl_eilendorf_NebelFire (+0xBD); the texts nebel_fire, nebelwerfer_muzzleflash; calls Scr_Wait, DynArray_Resize, ScriptString_FromText, ScriptString_Release; the script interface's 0x922238, 0x92222C, 0x922214, 0x9221DC, 0x922B20, 0x922444; a loop; no return of its own (runs on or jumps on)
void BroLvl_eiledorf_NebelFire_WaitLoop_749D8D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 00749D8D lea ecx, [ecx]
loc_00749D90:
    Push(c, 0x41000000u);  // 00749D90 push 0x41000000
    Push(c, 0x40A00000u);  // 00749D95 push 0x40A00000
    CallAt(c, R32(0x922238u), 0x00749DA0);  // 00749D9A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 00749DA0 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 00749DA4 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x00749DAC);  // 00749DA7 call 0x0011E4F0
    c.edx = R32(c.esp + 0x18u);  // 00749DAC mov edx, [esp+0x18]
    Push(c, c.edx);  // 00749DB0 push edx
    CallAt(c, R32(0x92222Cu), 0x00749DB7);  // 00749DB1 call [0x0092222C]
    c.esi = c.eax;  // 00749DB7 mov esi, eax
    c.eax = R32(c.esp + 0x28u);  // 00749DB9 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00749DBD add esp, 0x08
    if (c.esi >= c.eax) {  // 00749DC2 jb 0x00749DD5
        c.ecx = c.esi + 0x4u;  // 00749DC4 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00749DC7 push ecx
        c.edx = c.esi + 0x1u;  // 00749DC8 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00749DCB push edx
        c.ecx = c.esp + 0x20u;  // 00749DCC lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00749DD5);  // 00749DD0 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 00749DD5 mov eax, [esp+0x18]
    c.edi = c.esi * 4;  // 00749DD9 lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 00749DE0 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00749DE3 add eax, edi
    Push(c, c.ecx);  // 00749DE5 push ecx
    CallAt(c, R32(0x922214u), 0x00749DEC);  // 00749DE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00749DEC add esp, 0x04
    if (c.eax == 0) goto loc_00749D90;  // 00749DF1 jz 0x00749D90
    Push(c, 0x81EE60u);  // 00749DF3 push 0x81EE60
    c.ecx = c.esp + 0x58u;  // 00749DF8 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x00749E01);  // 00749DFC call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00749E05 mov byte ptr [esp+0x44], 0x02
    if (ua >= ub) {  // 00749E0A jb 0x00749E1D
        c.eax = c.esi + 0x4u;  // 00749E0C lea eax, [esi+0x04]
        Push(c, c.eax);  // 00749E0F push eax
        c.ecx = c.esi + 0x1u;  // 00749E10 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00749E13 push ecx
        c.ecx = c.esp + 0x20u;  // 00749E14 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00749E1D);  // 00749E18 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 00749E1D mov edx, [esp+0x18]
    Push(c, c.ebp);  // 00749E21 push ebp
    Push(c, c.ebp);  // 00749E22 push ebp
    c.eax = c.edi + c.edx * 1;  // 00749E23 lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 00749E26 mov eax, [eax]
    Push(c, c.ebp);  // 00749E28 push ebp
    c.ecx = c.esp + 0x60u;  // 00749E29 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00749E2D push ecx
    Push(c, c.eax);  // 00749E2E push eax
    CallAt(c, R32(0x9221DCu), 0x00749E35);  // 00749E2F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00749E35 add esp, 0x14
    c.ecx = c.esp + 0x54u;  // 00749E38 lea ecx, [esp+0x54]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00749E3C mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00749E45);  // 00749E40 call 0x0011D640
    Push(c, 0x81EE48u);  // 00749E45 push 0x81EE48
    c.ecx = c.esp + 0x14u;  // 00749E4A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00749E53);  // 00749E4E call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 00749E57 mov byte ptr [esp+0x44], 0x03
    if (ua >= ub) {  // 00749E5C jb 0x00749E6F
        c.eax = c.esi + 0x4u;  // 00749E5E lea eax, [esi+0x04]
        Push(c, c.eax);  // 00749E61 push eax
        c.ecx = c.esi + 0x1u;  // 00749E62 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00749E65 push ecx
        c.ecx = c.esp + 0x20u;  // 00749E66 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00749E6F);  // 00749E6A call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 00749E6F mov edx, [esp+0x18]
    Push(c, c.ebp);  // 00749E73 push ebp
    Push(c, c.ebp);  // 00749E74 push ebp
    c.eax = c.edi + c.edx * 1;  // 00749E75 lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 00749E78 mov eax, [eax]
    Push(c, 0xBD1FE198u);  // 00749E7A push 0xBD1FE198
    c.ecx = c.esp + 0x1Cu;  // 00749E7F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00749E83 push ecx
    Push(c, c.eax);  // 00749E84 push eax
    CallAt(c, R32(0x9221DCu), 0x00749E8B);  // 00749E85 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00749E8B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00749E8E lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00749E92 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00749E9B);  // 00749E96 call 0x0011D640
    if (c.esi < R32(c.esp + 0x20u)) {  // 00749E9F jnb 0x00749EAA
        c.edx = R32(c.esp + 0x18u);  // 00749EA1 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 00749EA5 lea eax, [edi+edx*1]
        goto loc_00749EC0;  // 00749EA8 jmp 0x00749EC0
    }
    c.eax = c.esi + 0x4u;  // 00749EAA lea eax, [esi+0x04]
    Push(c, c.eax);  // 00749EAD push eax
    c.esi = c.esi + 1u;  // 00749EAE inc esi
    Push(c, c.esi);  // 00749EAF push esi
    c.ecx = c.esp + 0x20u;  // 00749EB0 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00749EB9);  // 00749EB4 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 00749EB9 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 00749EBD lea eax, [edi+ecx*1]
loc_00749EC0:
    c.edx = R32(c.eax);  // 00749EC0 mov edx, [eax]
    Push(c, c.edx);  // 00749EC2 push edx
    c.eax = c.esp + 0x34u;  // 00749EC3 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00749EC7 push eax
    CallAt(c, R32(0x922B20u), 0x00749ECE);  // 00749EC8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00749ECE mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00749ED0 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00749ED4 mov edx, [eax+0x04]
    Push(c, 0x44800000u);  // 00749ED7 push 0x44800000
    c.ecx = c.esp + 0x30u;  // 00749EDC lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00749EE0 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00749EE1 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00749EE5 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00749EE8 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 00749EED push 0x3ECCCCCD
    W32(c.esp + 0x44u, c.eax);  // 00749EF2 mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x00749EFC);  // 00749EF6 call [0x00922444]
    c.esp = c.esp + 0x18u;  // 00749EFC add esp, 0x18
    goto loc_00749D90;  // 00749EFF jmp 0x00749D90
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073DF70) { decomp::BroLvl_eiledorf_FlakvierlingsLeftLine_WaitTill_73DF70(ctx); }
DECOMP_FUNC(007411D0) { decomp::BroLvl_eiledorf_SetupNorthTrenchTriggers_WaitOnObject_7411D0(ctx); }
DECOMP_FUNC(00742610) { decomp::BroLvl_eiledorf_PlayerStartNode_Wait_742610(ctx); }
DECOMP_FUNC(007457B0) { decomp::BroLvl_eiledorf_Wait_7457B0(ctx); }
DECOMP_FUNC(00746460) { decomp::BroLvl_eiledorf_WaitTillLoop_746460(ctx); }
DECOMP_FUNC(007473F0) { decomp::BroLvl_eiledorf_WaitTillLoop_7473F0(ctx); }
DECOMP_FUNC(00749D8D) { decomp::BroLvl_eiledorf_NebelFire_WaitLoop_749D8D(ctx); }
