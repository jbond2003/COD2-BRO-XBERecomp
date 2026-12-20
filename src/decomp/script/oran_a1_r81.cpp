// script / ORAN mission section, agent 1 round 81: oran level script functions (one per code shape; the functions of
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

// BroLvl_oran_Event4HangarDoors_WaitTill_46DED0 (0046DED0): the texts ev4door, event4_hanger4_opening_door_sound, ORA_Hangar_Doors_open, event4_hanger4_door_1, event4_hanger4_door_2, event4_soldier, targetname, event4_hanger4_open_door, event4_hanger4_open_door_end; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, CRT_ftol2, ScrHandle_GetString2C40, ScriptString_Copy, BroLvl_oran_Ent_SetSightFlags_SetGoalPosFromNode; the script interface's 0x922A30, 0x9221C4, 0x9221E4, 0x922DF0, 0x922DF4, 0x922E0C, 0x922C44, 0x9221CC, 0x922B20, 0x9221EC, 0x922A34, 0x922574, 0x9221A4, 0x92255C; an SEH frame
void BroLvl_oran_Event4HangarDoors_WaitTill_46DED0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0046DED0 push 0xFFFFFFFF
    Push(c, 0x33F891u);  // 0046DED2 push 0x33F891
    c.eax = R32(c.fs_base);  // 0046DED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046DEDD push eax
    W32(c.fs_base, c.esp);  // 0046DEDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0046DEE5 sub esp, 0x20
    Push(c, c.ebx);  // 0046DEE8 push ebx
    Push(c, c.ebp);  // 0046DEE9 push ebp
    Push(c, c.esi);  // 0046DEEA push esi
    Push(c, c.edi);  // 0046DEEB push edi
    Push(c, 0x7F94F0u);  // 0046DEEC push 0x7F94F0
    c.ecx = c.esp + 0x14u;  // 0046DEF1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046DEFA);  // 0046DEF5 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0046DEFA mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x38u, 0x0u);  // 0046DF00 mov dword ptr [esp+0x38], 0x00
    if (ua != 0) {  // 0046DF08 jz 0x0046DF0F
        c.eax = c.eax + 0x6u;  // 0046DF0A add eax, 0x06
        goto loc_0046DF11;  // 0046DF0D jmp 0x0046DF11
    }
    c.eax = 0u;  // 0046DF0F xor eax, eax
loc_0046DF11:
    Push(c, 0x0u);  // 0046DF11 push 0x00
    Push(c, 0x0u);  // 0046DF13 push 0x00
    Push(c, 0x0u);  // 0046DF15 push 0x00
    Push(c, 0x5EFED48Eu);  // 0046DF17 push 0x5EFED48E
    Push(c, c.eax);  // 0046DF1C push eax
    CallAt(c, R32(0x922A30u), 0x0046DF23);  // 0046DF1D call [0x00922A30]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0046DF23 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0046DF26 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046DF29 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 0046DF2D mov [esp+0x1C], eax
    W32(c.esp + 0x38u, c.ebp);  // 0046DF31 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0046DF3A);  // 0046DF35 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0046DF3A mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046DF41 jz 0x0046DF48
        c.ecx = c.eax + 0x4u;  // 0046DF43 lea ecx, [eax+0x04]
        goto loc_0046DF4A;  // 0046DF46 jmp 0x0046DF4A
    }
    c.ecx = 0u;  // 0046DF48 xor ecx, ecx
loc_0046DF4A:
    c.eax = 0x5EFED48Eu;  // 0046DF4A mov eax, 0x5EFED48E
    Push(c, c.eax);  // 0046DF4F push eax
    Push(c, c.ecx);  // 0046DF50 push ecx
    c.ecx = R32(c.ecx);  // 0046DF51 mov ecx, [ecx]
    c.eax = c.esp;  // 0046DF53 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0046DF55 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0046DF59 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0046DF60);  // 0046DF5B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046DF60 add esp, 0x08
    Push(c, 0x7F94CCu);  // 0046DF63 push 0x7F94CC
    c.ecx = c.esp + 0x14u;  // 0046DF68 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046DF71);  // 0046DF6C call 0x0011EB50
    Push(c, 0x0u);  // 0046DF71 push 0x00
    Push(c, 0x0u);  // 0046DF73 push 0x00
    Push(c, 0x0u);  // 0046DF75 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0046DF77 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0046DF7B push 0xD786B4C
    Push(c, c.edx);  // 0046DF80 push edx
    W32(c.esp + 0x4Cu, 0x1u);  // 0046DF81 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0046DF8F);  // 0046DF89 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046DF8F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046DF92 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0046DF96 mov esi, eax
    W32(c.esp + 0x38u, c.ebp);  // 0046DF98 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0046DFA1);  // 0046DF9C call 0x0011D640
    Push(c, 0x7F94B4u);  // 0046DFA1 push 0x7F94B4
    c.ecx = c.esp + 0x14u;  // 0046DFA6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046DFAF);  // 0046DFAA call 0x0011EB50
    Push(c, 0x0u);  // 0046DFAF push 0x00
    Push(c, 0x0u);  // 0046DFB1 push 0x00
    Push(c, 0x25635B90u);  // 0046DFB3 push 0x25635B90
    c.eax = c.esp + 0x1Cu;  // 0046DFB8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0046DFBC push eax
    Push(c, c.esi);  // 0046DFBD push esi
    W32(c.esp + 0x4Cu, 0x2u);  // 0046DFBE mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221E4u), 0x0046DFCC);  // 0046DFC6 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0046DFCC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046DFCF lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0046DFD3 mov ebx, eax
    W32(c.esp + 0x38u, c.ebp);  // 0046DFD5 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0046DFDE);  // 0046DFD9 call 0x0011D640
    c.eax = 0x25635B90u;  // 0046DFDE mov eax, 0x25635B90
    Push(c, c.eax);  // 0046DFE3 push eax
    Push(c, c.ecx);  // 0046DFE4 push ecx
    c.eax = c.esp;  // 0046DFE5 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0046DFE7 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0046DFEB mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046DFF2);  // 0046DFED call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046DFF2 add esp, 0x08
    Push(c, 0x7F90A8u);  // 0046DFF5 push 0x7F90A8
    c.ecx = c.esp + 0x14u;  // 0046DFFA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046E003);  // 0046DFFE call 0x0011EB50
    Push(c, 0x0u);  // 0046E003 push 0x00
    Push(c, 0x0u);  // 0046E005 push 0x00
    Push(c, 0x0u);  // 0046E007 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0046E009 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0046E00D push 0xD786B4C
    Push(c, c.ecx);  // 0046E012 push ecx
    W32(c.esp + 0x4Cu, 0x3u);  // 0046E013 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0046E021);  // 0046E01B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046E021 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046E024 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0046E028 mov edi, eax
    W32(c.esp + 0x38u, c.ebp);  // 0046E02A mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0046E033);  // 0046E02E call 0x0011D640
    Push(c, 0x7F9090u);  // 0046E033 push 0x7F9090
    c.ecx = c.esp + 0x14u;  // 0046E038 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046E041);  // 0046E03C call 0x0011EB50
    Push(c, 0x0u);  // 0046E041 push 0x00
    Push(c, 0x0u);  // 0046E043 push 0x00
    Push(c, 0x0u);  // 0046E045 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0046E047 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0046E04B push 0xD786B4C
    Push(c, c.edx);  // 0046E050 push edx
    W32(c.esp + 0x4Cu, 0x4u);  // 0046E051 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9221C4u), 0x0046E05F);  // 0046E059 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046E05F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046E062 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0046E066 mov ebp, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0046E068 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046E075);  // 0046E070 call 0x0011D640
    c.esi = R32(c.esp + 0x44u);  // 0046E075 mov esi, [esp+0x44]
    Push(c, c.esi);  // 0046E079 push esi
    CallAt(c, R32(0x922DF0u), 0x0046E080);  // 0046E07A call [0x00922DF0]
    CallAt(c, 0x001F0BF4, 0x0046E085);  // 0046E080 call 0x001F0BF4
    Push(c, 0x40800000u);  // 0046E085 push 0x40800000
    Push(c, c.esi);  // 0046E08A push esi
    W32(c.esp + 0x2Cu, c.eax);  // 0046E08B mov [esp+0x2C], eax
    CallAt(c, R32(0x922DF4u), 0x0046E095);  // 0046E08F call [0x00922DF4]
    Push(c, 0x1u);  // 0046E095 push 0x01
    Push(c, c.esi);  // 0046E097 push esi
    CallAt(c, R32(0x922E0Cu), 0x0046E09E);  // 0046E098 call [0x00922E0C]
    c.esp = c.esp + 0x14u;  // 0046E09E add esp, 0x14
    c.eax = c.esp + 0x18u;  // 0046E0A1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0046E0A5 push eax
    c.ecx = c.esp + 0x48u;  // 0046E0A6 lea ecx, [esp+0x48]
    CallAt(c, 0x0011A170, 0x0046E0AF);  // 0046E0AA call 0x0011A170
    Push(c, 0x7F94A4u);  // 0046E0AF push 0x7F94A4
    c.ecx = c.esp + 0x48u;  // 0046E0B4 lea ecx, [esp+0x48]
    W32(c.esp + 0x3Cu, 0x5u);  // 0046E0B8 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011EB50, 0x0046E0C5);  // 0046E0C0 call 0x0011EB50
    Push(c, c.ecx);  // 0046E0C5 push ecx
    c.edx = c.esp + 0x48u;  // 0046E0C6 lea edx, [esp+0x48]
    c.ecx = c.esp;  // 0046E0CA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0046E0CC mov [esp+0x18], esp
    Push(c, c.edx);  // 0046E0D0 push edx
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 0046E0D1 mov byte ptr [esp+0x40], 0x06
    CallAt(c, 0x0011D5E0, 0x0046E0DB);  // 0046E0D6 call 0x0011D5E0
    Push(c, c.esi);  // 0046E0DB push esi
    CallAt(c, R32(0x922C44u), 0x0046E0E2);  // 0046E0DC call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0046E0E2 add esp, 0x08
    c.ecx = c.esp + 0x44u;  // 0046E0E5 lea ecx, [esp+0x44]
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 0046E0E9 mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011D640, 0x0046E0F3);  // 0046E0EE call 0x0011D640
    Push(c, 0x82DDA8u);  // 0046E0F3 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0046E0F8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046E101);  // 0046E0FC call 0x0011EB50
    Push(c, 0x7F9488u);  // 0046E101 push 0x7F9488
    c.ecx = c.esp + 0x48u;  // 0046E106 lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 0046E10A mov byte ptr [esp+0x3C], 0x07
    CallAt(c, 0x0011EB50, 0x0046E114);  // 0046E10F call 0x0011EB50
    Push(c, 0x0u);  // 0046E114 push 0x00
    Push(c, 0x0u);  // 0046E116 push 0x00
    c.eax = c.esp + 0x18u;  // 0046E118 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0046E11C push eax
    c.ecx = c.esp + 0x50u;  // 0046E11D lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0046E121 push ecx
    W8(c.esp + 0x48u, uint8_t(0x8u));  // 0046E122 mov byte ptr [esp+0x48], 0x08
    CallAt(c, R32(0x9221CCu), 0x0046E12D);  // 0046E127 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0046E12D add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0046E133 jnz 0x0046E137
        c.eax = 0u;  // 0046E135 xor eax, eax
    }
    Push(c, c.eax);  // 0046E137 push eax
    Push(c, c.ecx);  // 0046E138 push ecx
    c.eax = c.esp;  // 0046E139 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0046E13B mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0046E13F mov [eax], esi
    CallAt(c, 0x0046ACF0, 0x0046E146);  // 0046E141 call 0x0046ACF0
    c.esp = c.esp + 0x8u;  // 0046E146 add esp, 0x08
    c.ecx = c.esp + 0x44u;  // 0046E149 lea ecx, [esp+0x44]
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 0046E14D mov byte ptr [esp+0x38], 0x07
    CallAt(c, 0x0011D640, 0x0046E157);  // 0046E152 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0046E157 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 0046E15B mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011D640, 0x0046E165);  // 0046E160 call 0x0011D640
    c.edx = c.esp + 0x24u;  // 0046E165 lea edx, [esp+0x24]
    Push(c, c.edi);  // 0046E169 push edi
    Push(c, c.edx);  // 0046E16A push edx
    CallAt(c, R32(0x922B20u), 0x0046E171);  // 0046E16B call [0x00922B20]
    c.ecx = R32(0x921D04u);  // 0046E171 mov ecx, [0x00921D04]
    c.edx = R32(c.eax);  // 0046E177 mov edx, [eax]
    c.ecx = c.ecx + 0x964u;  // 0046E179 add ecx, 0x964
    W32(c.ecx, c.edx);  // 0046E17F mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0046E181 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0046E184 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 0046E187 mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 0046E18A mov [ecx+0x08], eax
    c.ecx = c.esp + 0x2Cu;  // 0046E18D lea ecx, [esp+0x2C]
    Push(c, c.ebp);  // 0046E191 push ebp
    Push(c, c.ecx);  // 0046E192 push ecx
    CallAt(c, R32(0x922B20u), 0x0046E199);  // 0046E193 call [0x00922B20]
    c.edx = R32(0x921D04u);  // 0046E199 mov edx, [0x00921D04]
    c.ecx = R32(c.eax);  // 0046E19F mov ecx, [eax]
    c.edx = c.edx + 0x924u;  // 0046E1A1 add edx, 0x924
    W32(c.edx, c.ecx);  // 0046E1A7 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0046E1A9 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0046E1AC mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 0046E1AF mov eax, [eax+0x08]
    Push(c, c.ebx);  // 0046E1B2 push ebx
    W32(c.edx + 0x8u, c.eax);  // 0046E1B3 mov [edx+0x08], eax
    CallAt(c, R32(0x9221ECu), 0x0046E1BC);  // 0046E1B6 call [0x009221EC]
    c.ecx = R32(c.esp + 0x30u);  // 0046E1BC mov ecx, [esp+0x30]
    Push(c, 0x0u);  // 0046E1C0 push 0x00
    Push(c, 0x48D578BCu);  // 0046E1C2 push 0x48D578BC
    Push(c, c.ecx);  // 0046E1C7 push ecx
    CallAt(c, R32(0x922A34u), 0x0046E1CE);  // 0046E1C8 call [0x00922A34]
    c.eax = R32(0x921D04u);  // 0046E1CE mov eax, [0x00921D04]
    c.esp = c.esp + 0x20u;  // 0046E1D3 add esp, 0x20
    if (c.eax != 0) {  // 0046E1D8 jz 0x0046E1DF
        c.ecx = c.eax + 0x4u;  // 0046E1DA lea ecx, [eax+0x04]
        goto loc_0046E1E1;  // 0046E1DD jmp 0x0046E1E1
    }
    c.ecx = 0u;  // 0046E1DF xor ecx, ecx
loc_0046E1E1:
    c.edx = R32(c.ecx);  // 0046E1E1 mov edx, [ecx]
    c.eax = 0x48D578BCu;  // 0046E1E3 mov eax, 0x48D578BC
    Push(c, c.eax);  // 0046E1E8 push eax
    Push(c, c.ecx);  // 0046E1E9 push ecx
    c.eax = c.esp;  // 0046E1EA mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0046E1EC mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 0046E1F0 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0046E1F7);  // 0046E1F2 call 0x0011E570
    Push(c, c.edi);  // 0046E1F7 push edi
    CallAt(c, R32(0x922574u), 0x0046E1FE);  // 0046E1F8 call [0x00922574]
    Push(c, c.ebp);  // 0046E1FE push ebp
    CallAt(c, R32(0x922574u), 0x0046E205);  // 0046E1FF call [0x00922574]
    c.esp = c.esp + 0x10u;  // 0046E205 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0046E208 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0046E20D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0046E216);  // 0046E211 call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 0046E216 mov bl, 0x09
    Push(c, 0x7F9468u);  // 0046E218 push 0x7F9468
    c.ecx = c.esp + 0x48u;  // 0046E21D lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0046E221 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x0046E22A);  // 0046E225 call 0x0011EB50
    Push(c, 0x0u);  // 0046E22A push 0x00
    Push(c, 0x0u);  // 0046E22C push 0x00
    c.eax = c.esp + 0x1Cu;  // 0046E22E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0046E232 push eax
    c.ecx = c.esp + 0x50u;  // 0046E233 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0046E237 push ecx
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 0046E238 mov byte ptr [esp+0x48], 0x0A
    CallAt(c, R32(0x9221CCu), 0x0046E243);  // 0046E23D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0046E243 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0046E249 jnz 0x0046E24D
        c.eax = 0u;  // 0046E24B xor eax, eax
    }
    Push(c, c.eax);  // 0046E24D push eax
    Push(c, c.ecx);  // 0046E24E push ecx
    c.eax = c.esp;  // 0046E24F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0046E251 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0046E255 mov [eax], esi
    CallAt(c, 0x0046ACF0, 0x0046E25C);  // 0046E257 call 0x0046ACF0
    c.esp = c.esp + 0x8u;  // 0046E25C add esp, 0x08
    c.ecx = c.esp + 0x44u;  // 0046E25F lea ecx, [esp+0x44]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0046E263 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0046E26C);  // 0046E267 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0046E26C lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 0046E270 mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011D640, 0x0046E27A);  // 0046E275 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0046E27A mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046E281 jz 0x0046E288
        c.eax = c.eax + 0x4u;  // 0046E283 add eax, 0x04
        goto loc_0046E28A;  // 0046E286 jmp 0x0046E28A
    }
    c.eax = 0u;  // 0046E288 xor eax, eax
loc_0046E28A:
    c.eax = R32(c.eax);  // 0046E28A mov eax, [eax]
    Push(c, 0x55D4C9A7u);  // 0046E28C push 0x55D4C9A7
    Push(c, c.eax);  // 0046E291 push eax
    CallAt(c, R32(0x9221A4u), 0x0046E298);  // 0046E292 call [0x009221A4]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0046E298 fild [esp+0x28]
    FstpF(c, c.esp + 0x28u);  // 0046E29C fstp [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 0046E2A0 mov edx, [esp+0x28]
    Push(c, c.edx);  // 0046E2A4 push edx
    Push(c, c.esi);  // 0046E2A5 push esi
    CallAt(c, R32(0x922DF4u), 0x0046E2AC);  // 0046E2A6 call [0x00922DF4]
    c.esp = c.esp + 0xCu;  // 0046E2AC add esp, 0x0C
    c.eax = c.esp + 0x1Cu;  // 0046E2AF lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0046E2B3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0046E2B5 mov [esp+0x24], esp
    Push(c, c.eax);  // 0046E2B9 push eax
    CallAt(c, 0x0011D5E0, 0x0046E2BF);  // 0046E2BA call 0x0011D5E0
    Push(c, c.esi);  // 0046E2BF push esi
    CallAt(c, R32(0x922C44u), 0x0046E2C6);  // 0046E2C0 call [0x00922C44]
    c.ecx = R32(0x921D04u);  // 0046E2C6 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x84Cu);  // 0046E2CC mov eax, [ecx+0x84C]
    c.esp = c.esp + 0x8u;  // 0046E2D2 add esp, 0x08
    if (c.esi != c.eax) {  // 0046E2D7 jz 0x0046E2E5
        Push(c, 0x1u);  // 0046E2D9 push 0x01
        Push(c, c.esi);  // 0046E2DB push esi
        CallAt(c, R32(0x92255Cu), 0x0046E2E2);  // 0046E2DC call [0x0092255C]
        c.esp = c.esp + 0x8u;  // 0046E2E2 add esp, 0x08
    }
    Push(c, 0x0u);  // 0046E2E5 push 0x00
    Push(c, c.esi);  // 0046E2E7 push esi
    CallAt(c, R32(0x922E0Cu), 0x0046E2EE);  // 0046E2E8 call [0x00922E0C]
    c.esp = c.esp + 0x8u;  // 0046E2EE add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0046E2F1 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0046E2F5 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046E302);  // 0046E2FD call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0046E302 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0046E306 pop edi
    c.esi = Pop(c);  // 0046E307 pop esi
    c.ebp = Pop(c);  // 0046E308 pop ebp
    W32(c.fs_base, c.ecx);  // 0046E309 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0046E310 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0046E311 add esp, 0x2C
    return Ret(c);  // 0046E314 ret
}

// BroLvl_oran_Event4Supply_WaitTill_46E320 (0046E320): the texts trigger_event4_ai_at_supply, trigger_event4_player_at_supply, event4_hanger4_door_1, event4_hanger4_door_2, oran_zone08d, oran_hangars, oran_tower, oran_zone11; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, Scr_WaitOnObjectNoFlag, Scr_WaitOnObject; the script interface's 0x9221C4, 0x922B20, 0x922794, 0x922570, 0x922494, 0x9224A4, 0x9224A8; an SEH frame
void BroLvl_oran_Event4Supply_WaitTill_46E320(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046E320 push 0xFFFFFFFF
    Push(c, 0x33F90Bu);  // 0046E322 push 0x33F90B
    c.eax = R32(c.fs_base);  // 0046E327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046E32D push eax
    W32(c.fs_base, c.esp);  // 0046E32E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0046E335 sub esp, 0x24
    Push(c, c.ebx);  // 0046E338 push ebx
    Push(c, c.esi);  // 0046E339 push esi
    Push(c, c.edi);  // 0046E33A push edi
    Push(c, 0x7F9550u);  // 0046E33B push 0x7F9550
    c.ecx = c.esp + 0x10u;  // 0046E340 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E349);  // 0046E344 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0046E349 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0046E34E push eax
    Push(c, c.ecx);  // 0046E34F push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0046E350 mov [esp+0x1C], esp
    c.esi = c.esp;  // 0046E354 mov esi, esp
    Push(c, 0x0u);  // 0046E356 push 0x00
    Push(c, 0x0u);  // 0046E358 push 0x00
    Push(c, 0x0u);  // 0046E35A push 0x00
    c.eax = c.esp + 0x20u;  // 0046E35C lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0046E360 push 0xD786B4C
    Push(c, c.eax);  // 0046E365 push eax
    W32(c.esp + 0x54u, 0x0u);  // 0046E366 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046E374);  // 0046E36E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046E374 add esp, 0x14
    W32(c.esi, c.eax);  // 0046E377 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0046E37E);  // 0046E379 call 0x0011E570
    c.edi = c.edi | 0xFFFFFFFFu;  // 0046E37E or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0046E381 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046E384 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0046E388 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E391);  // 0046E38C call 0x0011D640
    Push(c, 0x7F9530u);  // 0046E391 push 0x7F9530
    c.ecx = c.esp + 0x10u;  // 0046E396 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E39F);  // 0046E39A call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0046E39F mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0046E3A4 push eax
    Push(c, c.ecx);  // 0046E3A5 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0046E3A6 mov [esp+0x1C], esp
    c.esi = c.esp;  // 0046E3AA mov esi, esp
    Push(c, 0x0u);  // 0046E3AC push 0x00
    Push(c, 0x0u);  // 0046E3AE push 0x00
    Push(c, 0x0u);  // 0046E3B0 push 0x00
    c.ecx = c.esp + 0x20u;  // 0046E3B2 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0046E3B6 push 0xD786B4C
    Push(c, c.ecx);  // 0046E3BB push ecx
    W32(c.esp + 0x54u, 0x1u);  // 0046E3BC mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221C4u), 0x0046E3CA);  // 0046E3C4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046E3CA add esp, 0x14
    W32(c.esi, c.eax);  // 0046E3CD mov [esi], eax
    CallAt(c, 0x0011E570, 0x0046E3D4);  // 0046E3CF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046E3D4 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046E3D7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0046E3DB mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E3E4);  // 0046E3DF call 0x0011D640
    Push(c, 0x7F90A8u);  // 0046E3E4 push 0x7F90A8
    c.ecx = c.esp + 0x10u;  // 0046E3E9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E3F2);  // 0046E3ED call 0x0011EB50
    Push(c, 0x0u);  // 0046E3F2 push 0x00
    Push(c, 0x0u);  // 0046E3F4 push 0x00
    Push(c, 0x0u);  // 0046E3F6 push 0x00
    c.edx = c.esp + 0x18u;  // 0046E3F8 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0046E3FC push 0xD786B4C
    Push(c, c.edx);  // 0046E401 push edx
    W32(c.esp + 0x4Cu, 0x2u);  // 0046E402 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0046E410);  // 0046E40A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046E410 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046E413 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0046E417 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 0046E419 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E422);  // 0046E41D call 0x0011D640
    Push(c, 0x7F9090u);  // 0046E422 push 0x7F9090
    c.ecx = c.esp + 0x10u;  // 0046E427 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E430);  // 0046E42B call 0x0011EB50
    Push(c, 0x0u);  // 0046E430 push 0x00
    Push(c, 0x0u);  // 0046E432 push 0x00
    Push(c, 0x0u);  // 0046E434 push 0x00
    c.eax = c.esp + 0x18u;  // 0046E436 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0046E43A push 0xD786B4C
    Push(c, c.eax);  // 0046E43F push eax
    W32(c.esp + 0x4Cu, 0x3u);  // 0046E440 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0046E44E);  // 0046E448 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046E44E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046E451 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 0046E455 mov ebx, eax
    W32(c.esp + 0x38u, c.edi);  // 0046E457 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E460);  // 0046E45B call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0046E460 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 0046E464 push esi
    Push(c, c.ecx);  // 0046E465 push ecx
    CallAt(c, R32(0x922B20u), 0x0046E46C);  // 0046E466 call [0x00922B20]
    c.edx = R32(c.eax);  // 0046E46C mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0046E46E mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0046E472 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 0046E475 push 0x00
    W32(c.esp + 0x28u, c.ecx);  // 0046E477 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0046E47B mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 0046E47E mov eax, [0x00921D04]
    Push(c, 0x0u);  // 0046E483 push 0x00
    Push(c, 0x40400000u);  // 0046E485 push 0x40400000
    c.ecx = c.esp + 0x2Cu;  // 0046E48A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0046E48E push ecx
    W32(c.esp + 0x38u, c.edx);  // 0046E48F mov [esp+0x38], edx
    LoadSS(c, 0, R32(c.eax + 0x924u));  // 0046E493 movss xmm0, dword ptr [eax+0x924]
    Push(c, c.esi);  // 0046E49B push esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0046E49C movss [esp+0x34], xmm0
    CallAt(c, R32(0x922794u), 0x0046E4A8);  // 0046E4A2 call [0x00922794]
    c.eax = R32(0x921D04u);  // 0046E4A8 mov eax, [0x00921D04]
    Push(c, 0x0u);  // 0046E4AD push 0x00
    Push(c, 0x0u);  // 0046E4AF push 0x00
    c.eax = c.eax + 0x924u;  // 0046E4B1 add eax, 0x924
    Push(c, 0x40400000u);  // 0046E4B6 push 0x40400000
    Push(c, c.eax);  // 0046E4BB push eax
    Push(c, c.ebx);  // 0046E4BC push ebx
    CallAt(c, R32(0x922794u), 0x0046E4C3);  // 0046E4BD call [0x00922794]
    c.esp = c.esp + 0x30u;  // 0046E4C3 add esp, 0x30
    c.eax = 0x2A63B2D6u;  // 0046E4C6 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0046E4CB push eax
    Push(c, c.ecx);  // 0046E4CC push ecx
    c.eax = c.esp;  // 0046E4CD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0046E4CF mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0046E4D3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046E4DA);  // 0046E4D5 call 0x0011E570
    c.eax = R32(0x921D04u);  // 0046E4DA mov eax, [0x00921D04]
    Push(c, 0x0u);  // 0046E4DF push 0x00
    Push(c, 0x0u);  // 0046E4E1 push 0x00
    c.eax = c.eax + 0x964u;  // 0046E4E3 add eax, 0x964
    Push(c, 0x40400000u);  // 0046E4E8 push 0x40400000
    Push(c, c.eax);  // 0046E4ED push eax
    Push(c, c.esi);  // 0046E4EE push esi
    CallAt(c, R32(0x922794u), 0x0046E4F5);  // 0046E4EF call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 0046E4F5 add esp, 0x1C
    c.eax = 0x2A63B2D6u;  // 0046E4F8 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0046E4FD push eax
    Push(c, c.ecx);  // 0046E4FE push ecx
    c.eax = c.esp;  // 0046E4FF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0046E501 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0046E505 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046E50C);  // 0046E507 call 0x0011E570
    Push(c, c.esi);  // 0046E50C push esi
    CallAt(c, R32(0x922570u), 0x0046E513);  // 0046E50D call [0x00922570]
    Push(c, c.ebx);  // 0046E513 push ebx
    CallAt(c, R32(0x922570u), 0x0046E51A);  // 0046E514 call [0x00922570]
    c.esp = c.esp + 0x10u;  // 0046E51A add esp, 0x10
    Push(c, 0x7F9520u);  // 0046E51D push 0x7F9520
    c.ecx = c.esp + 0x10u;  // 0046E522 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E52B);  // 0046E526 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046E52B lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046E52F push edx
    W32(c.esp + 0x3Cu, 0x4u);  // 0046E530 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x922494u), 0x0046E53E);  // 0046E538 call [0x00922494]
    Push(c, 0xBF800000u);  // 0046E53E push 0xBF800000
    Push(c, c.eax);  // 0046E543 push eax
    CallAt(c, R32(0x9224A4u), 0x0046E54A);  // 0046E544 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046E54A add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046E54D lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0046E551 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E55A);  // 0046E555 call 0x0011D640
    Push(c, 0x7F9520u);  // 0046E55A push 0x7F9520
    c.ecx = c.esp + 0x10u;  // 0046E55F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E568);  // 0046E563 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046E568 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046E56C push eax
    W32(c.esp + 0x3Cu, 0x5u);  // 0046E56D mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x922494u), 0x0046E57B);  // 0046E575 call [0x00922494]
    Push(c, c.eax);  // 0046E57B push eax
    CallAt(c, 0x0011E7C0, 0x0046E581);  // 0046E57C call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 0046E581 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046E584 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0046E588 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E591);  // 0046E58C call 0x0011D640
    Push(c, 0x7F9510u);  // 0046E591 push 0x7F9510
    c.ecx = c.esp + 0x10u;  // 0046E596 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E59F);  // 0046E59A call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046E59F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046E5A3 push ecx
    W32(c.esp + 0x3Cu, 0x6u);  // 0046E5A4 mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x922494u), 0x0046E5B2);  // 0046E5AC call [0x00922494]
    Push(c, 0xBF800000u);  // 0046E5B2 push 0xBF800000
    Push(c, c.eax);  // 0046E5B7 push eax
    CallAt(c, R32(0x9224A4u), 0x0046E5BE);  // 0046E5B8 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046E5BE add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046E5C1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0046E5C5 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E5CE);  // 0046E5C9 call 0x0011D640
    Push(c, 0x7F9510u);  // 0046E5CE push 0x7F9510
    c.ecx = c.esp + 0x10u;  // 0046E5D3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E5DC);  // 0046E5D7 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046E5DC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046E5E0 push edx
    W32(c.esp + 0x3Cu, 0x7u);  // 0046E5E1 mov dword ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x922494u), 0x0046E5EF);  // 0046E5E9 call [0x00922494]
    Push(c, c.eax);  // 0046E5EF push eax
    CallAt(c, 0x0011E7C0, 0x0046E5F5);  // 0046E5F0 call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 0046E5F5 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046E5F8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0046E5FC mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E605);  // 0046E600 call 0x0011D640
    Push(c, 0x7F9504u);  // 0046E605 push 0x7F9504
    c.ecx = c.esp + 0x10u;  // 0046E60A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E613);  // 0046E60E call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046E613 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046E617 push eax
    W32(c.esp + 0x3Cu, 0x8u);  // 0046E618 mov dword ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x922494u), 0x0046E626);  // 0046E620 call [0x00922494]
    Push(c, 0x0u);  // 0046E626 push 0x00
    Push(c, c.eax);  // 0046E628 push eax
    CallAt(c, R32(0x9224A4u), 0x0046E62F);  // 0046E629 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046E62F add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046E632 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0046E636 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E63F);  // 0046E63A call 0x0011D640
    Push(c, 0x7F94F8u);  // 0046E63F push 0x7F94F8
    c.ecx = c.esp + 0x10u;  // 0046E644 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E64D);  // 0046E648 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046E64D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046E651 push ecx
    W32(c.esp + 0x3Cu, 0x9u);  // 0046E652 mov dword ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x922494u), 0x0046E660);  // 0046E65A call [0x00922494]
    Push(c, 0x0u);  // 0046E660 push 0x00
    Push(c, c.eax);  // 0046E662 push eax
    CallAt(c, R32(0x9224A4u), 0x0046E669);  // 0046E663 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046E669 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046E66C lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0046E670 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E679);  // 0046E674 call 0x0011D640
    Push(c, 0x7F94F8u);  // 0046E679 push 0x7F94F8
    c.ecx = c.esp + 0x10u;  // 0046E67E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E687);  // 0046E682 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046E687 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046E68B push edx
    W32(c.esp + 0x3Cu, 0xAu);  // 0046E68C mov dword ptr [esp+0x3C], 0x0A
    CallAt(c, R32(0x922494u), 0x0046E69A);  // 0046E694 call [0x00922494]
    Push(c, c.eax);  // 0046E69A push eax
    CallAt(c, 0x0011E780, 0x0046E6A0);  // 0046E69B call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0046E6A0 add esp, 0x08
    W32(c.esp + 0x38u, c.edi);  // 0046E6A3 mov [esp+0x38], edi
    c.ecx = c.esp + 0xCu;  // 0046E6A7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x0046E6B0);  // 0046E6AB call 0x0011D640
    Push(c, 0x7F9520u);  // 0046E6B0 push 0x7F9520
    c.ecx = c.esp + 0x10u;  // 0046E6B5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E6BE);  // 0046E6B9 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046E6BE lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046E6C2 push eax
    W32(c.esp + 0x3Cu, 0xBu);  // 0046E6C3 mov dword ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x922494u), 0x0046E6D1);  // 0046E6CB call [0x00922494]
    Push(c, c.eax);  // 0046E6D1 push eax
    CallAt(c, R32(0x9224A8u), 0x0046E6D8);  // 0046E6D2 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0046E6D8 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046E6DB lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0046E6DF mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E6E8);  // 0046E6E3 call 0x0011D640
    Push(c, 0x7F9510u);  // 0046E6E8 push 0x7F9510
    c.ecx = c.esp + 0x10u;  // 0046E6ED lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046E6F6);  // 0046E6F1 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046E6F6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046E6FA push ecx
    W32(c.esp + 0x3Cu, 0xCu);  // 0046E6FB mov dword ptr [esp+0x3C], 0x0C
    CallAt(c, R32(0x922494u), 0x0046E709);  // 0046E703 call [0x00922494]
    Push(c, c.eax);  // 0046E709 push eax
    CallAt(c, R32(0x9224A8u), 0x0046E710);  // 0046E70A call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0046E710 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046E713 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0046E717 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E720);  // 0046E71B call 0x0011D640
    Push(c, 0x7F9504u);  // 0046E720 push 0x7F9504
    c.ecx = c.esp + 0x14u;  // 0046E725 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046E72E);  // 0046E729 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0046E72E lea edx, [esp+0x10]
    Push(c, c.edx);  // 0046E732 push edx
    W32(c.esp + 0x3Cu, 0xDu);  // 0046E733 mov dword ptr [esp+0x3C], 0x0D
    CallAt(c, R32(0x922494u), 0x0046E741);  // 0046E73B call [0x00922494]
    Push(c, c.eax);  // 0046E741 push eax
    CallAt(c, R32(0x9224A8u), 0x0046E748);  // 0046E742 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0046E748 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0046E74B lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 0046E74F mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0046E758);  // 0046E753 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0046E758 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0046E75C pop edi
    c.esi = Pop(c);  // 0046E75D pop esi
    W32(c.fs_base, c.ecx);  // 0046E75E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0046E765 pop ebx
    c.esp = c.esp + 0x30u;  // 0046E766 add esp, 0x30
    return Ret(c);  // 0046E769 ret
}

// BroLvl_oran_Event3MgOffice_WaitNotifyLoop_477A40 (00477A40): the texts event3_mg_office_guy, finished spawning, targetname, node_mg_office, event3_window_shooters; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, DynArray_Resize, Scr_GetArgStrings, ScrHandle_GetString2B48, Scr_Free; the script interface's 0x9221C4, 0x922520, 0x922928, 0x92216C, 0x9221CC, 0x922D24, 0x922688; a loop; an SEH frame
void BroLvl_oran_Event3MgOffice_WaitNotifyLoop_477A40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00477A40 push 0xFFFFFFFF
    Push(c, 0x3403B6u);  // 00477A42 push 0x3403B6
    c.eax = R32(c.fs_base);  // 00477A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00477A4D push eax
    W32(c.fs_base, c.esp);  // 00477A4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00477A55 sub esp, 0x20
    Push(c, c.ebx);  // 00477A58 push ebx
    Push(c, c.ebp);  // 00477A59 push ebp
    Push(c, c.esi);  // 00477A5A push esi
    Push(c, c.edi);  // 00477A5B push edi
    Push(c, 0x7F9DD4u);  // 00477A5C push 0x7F9DD4
    c.ecx = c.esp + 0x14u;  // 00477A61 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00477A6A);  // 00477A65 call 0x0011EB50
    c.ebp = 0u;  // 00477A6A xor ebp, ebp
    Push(c, c.ebp);  // 00477A6C push ebp
    Push(c, c.ebp);  // 00477A6D push ebp
    Push(c, c.ebp);  // 00477A6E push ebp
    c.eax = c.esp + 0x1Cu;  // 00477A6F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00477A73 push 0xD786B4C
    Push(c, c.eax);  // 00477A78 push eax
    W32(c.esp + 0x4Cu, c.ebp);  // 00477A79 mov [esp+0x4C], ebp
    CallAt(c, R32(0x9221C4u), 0x00477A83);  // 00477A7D call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00477A83 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00477A86 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00477A89 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00477A8D mov esi, eax
    W32(c.esp + 0x38u, c.ebx);  // 00477A8F mov [esp+0x38], ebx
    CallAt(c, 0x0011D640, 0x00477A98);  // 00477A93 call 0x0011D640
    Push(c, c.ebp);  // 00477A98 push ebp
    Push(c, c.esi);  // 00477A99 push esi
    CallAt(c, R32(0x922520u), 0x00477AA0);  // 00477A9A call [0x00922520]
    c.ecx = R32(0x921D04u);  // 00477AA0 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00477AA6 add esp, 0x08
    W32(c.ecx + 0x88Cu, c.eax);  // 00477AA9 mov [ecx+0x88C], eax
    c.edx = R32(0x921D04u);  // 00477AAF mov edx, [0x00921D04]
    Push(c, 0x7F6000u);  // 00477AB5 push 0x7F6000
    Push(c, c.ecx);  // 00477ABA push ecx
    c.ecx = R32(c.edx + 0x88Cu);  // 00477ABB mov ecx, [edx+0x88C]
    c.eax = c.esp;  // 00477AC1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00477AC3 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00477AC7 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00477ACE);  // 00477AC9 call 0x0011E750
    c.edx = R32(0x921D04u);  // 00477ACE mov edx, [0x00921D04]
    c.esi = R32(c.edx + 0x88Cu);  // 00477AD4 mov esi, [edx+0x88C]
    Push(c, 0xCu);  // 00477ADA push 0x0C
    CallAt(c, R32(0x922928u), 0x00477AE2);  // 00477ADC call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00477AE2 add esp, 0x0C
    if (c.eax != c.ebp) {  // 00477AE7 jz 0x00477AFB
        W32(c.eax, 0x7F5BA0u);  // 00477AE9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00477AEF mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 00477AF6 mov [eax+0x08], esi
        goto loc_00477AFD;  // 00477AF9 jmp 0x00477AFD
    }
    c.eax = 0u;  // 00477AFB xor eax, eax
loc_00477AFD:
    Push(c, c.ebp);  // 00477AFD push ebp
    Push(c, c.eax);  // 00477AFE push eax
    Push(c, c.esi);  // 00477AFF push esi
    Push(c, c.ebp);  // 00477B00 push ebp
    Push(c, c.ebp);  // 00477B01 push ebp
    Push(c, c.ebp);  // 00477B02 push ebp
    CallAt(c, R32(0x92216Cu), 0x00477B09);  // 00477B03 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00477B09 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00477B0C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00477B11 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00477B1A);  // 00477B15 call 0x0011EB50
    Push(c, 0x7F9DC4u);  // 00477B1A push 0x7F9DC4
    c.ecx = c.esp + 0x14u;  // 00477B1F lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, 0x1u);  // 00477B23 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x00477B30);  // 00477B2B call 0x0011EB50
    Push(c, c.ebp);  // 00477B30 push ebp
    Push(c, c.ebp);  // 00477B31 push ebp
    c.eax = c.esp + 0x1Cu;  // 00477B32 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00477B36 push eax
    c.ecx = c.esp + 0x1Cu;  // 00477B37 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00477B3B push ecx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 00477B3C mov byte ptr [esp+0x48], 0x02
    CallAt(c, R32(0x9221CCu), 0x00477B47);  // 00477B41 call [0x009221CC]
    c.edx = R32(0x921D04u);  // 00477B47 mov edx, [0x00921D04]
    c.edi = R32(c.edx + 0x88Cu);  // 00477B4D mov edi, [edx+0x88C]
    c.esi = c.eax;  // 00477B53 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00477B55 add esp, 0x10
    Push(c, 0x10u);  // 00477B5A push 0x10
    if (c.esi == c.ebx) c.esi = c.ebp;  // 00477B5C cmovz esi, ebp (flags of 00477B58 cmp esi, ebx)
    CallAt(c, R32(0x922928u), 0x00477B65);  // 00477B5F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00477B65 add esp, 0x04
    if (c.eax != c.ebp) {  // 00477B6A jz 0x00477B81
        W32(c.eax, 0x7F4AACu);  // 00477B6C mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x470DC0u);  // 00477B72 mov dword ptr [eax+0x04], 0x470DC0
        W32(c.eax + 0x8u, c.edi);  // 00477B79 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00477B7C mov [eax+0x0C], esi
        goto loc_00477B83;  // 00477B7F jmp 0x00477B83
    }
    c.eax = 0u;  // 00477B81 xor eax, eax
loc_00477B83:
    Push(c, c.ebp);  // 00477B83 push ebp
    Push(c, c.eax);  // 00477B84 push eax
    Push(c, c.edi);  // 00477B85 push edi
    Push(c, c.ebp);  // 00477B86 push ebp
    Push(c, c.ebp);  // 00477B87 push ebp
    Push(c, c.ebp);  // 00477B88 push ebp
    CallAt(c, R32(0x92216Cu), 0x00477B8F);  // 00477B89 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00477B8F add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00477B92 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00477B96 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x00477BA0);  // 00477B9B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00477BA0 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.ebx);  // 00477BA4 mov [esp+0x38], ebx
    CallAt(c, 0x0011D640, 0x00477BAD);  // 00477BA8 call 0x0011D640
    c.eax = R32(0x921D04u);  // 00477BAD mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 00477BB2 mov ecx, [eax+0x8D0]
    c.edx = 0u;  // 00477BB8 xor edx, edx
    c.esi = 0u;  // 00477BBA xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00477BBE setnle dl
    c.ecx = c.edx;  // 00477BC1 mov ecx, edx
    if (c.ecx == c.ebp) goto loc_00477C1D;  // 00477BC5 jz 0x00477C1D
    goto loc_00477BD0;  // 00477BC7 jmp 0x00477BD0
loc_00477BD0:
    c.edi = c.eax + 0x8C8u;  // 00477BD0 lea edi, [eax+0x8C8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00477BD9 jnb 0x00477BE2
        c.eax = R32(c.edi);  // 00477BDB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00477BDD lea eax, [eax+esi*4]
        goto loc_00477BF6;  // 00477BE0 jmp 0x00477BF6
    }
    c.eax = c.esi + 0x1u;  // 00477BE2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00477BE5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00477BE8 push ecx
    Push(c, c.eax);  // 00477BE9 push eax
    c.ecx = c.edi;  // 00477BEA mov ecx, edi
    CallAt(c, 0x00015A90, 0x00477BF1);  // 00477BEC call 0x00015A90
    c.edx = R32(c.edi);  // 00477BF1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00477BF3 lea eax, [edx+esi*4]
loc_00477BF6:
    c.eax = R32(c.eax);  // 00477BF6 mov eax, [eax]
    Push(c, 0x2u);  // 00477BF8 push 0x02
    Push(c, c.eax);  // 00477BFA push eax
    CallAt(c, R32(0x922D24u), 0x00477C01);  // 00477BFB call [0x00922D24]
    c.eax = R32(0x921D04u);  // 00477C01 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 00477C06 mov ecx, [eax+0x8D0]
    c.esp = c.esp + 0x8u;  // 00477C0C add esp, 0x08
    c.edx = 0u;  // 00477C0F xor edx, edx
    c.esi = c.esi + 1u;  // 00477C11 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00477C14 setl dl
    c.ecx = c.edx;  // 00477C17 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_00477BD0;  // 00477C1B jnz 0x00477BD0
loc_00477C1D:
    W32(c.esp + 0x24u, c.ebp);  // 00477C1D mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00477C21 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00477C25 mov [esp+0x2C], ebp
    Push(c, 0x7F9DACu);  // 00477C29 push 0x7F9DAC
    c.ecx = c.esp + 0x18u;  // 00477C2E lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, 0x3u);  // 00477C32 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011EB50, 0x00477C3F);  // 00477C3A call 0x0011EB50
    Push(c, c.ebp);  // 00477C3F push ebp
    c.ecx = c.esp + 0x28u;  // 00477C40 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00477C44 push ecx
    c.eax = 0xD786B4Cu;  // 00477C45 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00477C4A push eax
    c.edx = c.esp + 0x20u;  // 00477C4B lea edx, [esp+0x20]
    Push(c, c.edx);  // 00477C4F push edx
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 00477C50 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F5D0, 0x00477C5A);  // 00477C55 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00477C5A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00477C5D lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00477C61 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x00477C6B);  // 00477C66 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00477C6B mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00477C6F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00477C73 setnle al
    if (c.eax == c.ebp) goto loc_00477D83;  // 00477C78 jz 0x00477D83
    c.esi = 0x1u;  // 00477C7E mov esi, 0x01
loc_00477C83:
    c.ebx = c.esi - 0x1u;  // 00477C83 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00477C88 jnb 0x00477C92
        c.eax = R32(c.esp + 0x24u);  // 00477C8A mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 00477C8E add eax, ebp
        goto loc_00477CA7;  // 00477C90 jmp 0x00477CA7
    }
    c.ecx = c.esi + 0x3u;  // 00477C92 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00477C95 push ecx
    Push(c, c.esi);  // 00477C96 push esi
    c.ecx = c.esp + 0x2Cu;  // 00477C97 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00477CA0);  // 00477C9B call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00477CA0 mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 00477CA4 lea eax, [edx+ebp*1]
loc_00477CA7:
    c.eax = R32(c.eax);  // 00477CA7 mov eax, [eax]
    Push(c, 0x0u);  // 00477CA9 push 0x00
    Push(c, c.eax);  // 00477CAB push eax
    CallAt(c, R32(0x922520u), 0x00477CB2);  // 00477CAC call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00477CB2 add esp, 0x08
    Push(c, 0x7F6000u);  // 00477CB5 push 0x7F6000
    Push(c, c.ecx);  // 00477CBA push ecx
    c.edi = c.eax;  // 00477CBB mov edi, eax
    c.eax = c.esp;  // 00477CBD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00477CBF mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00477CC3 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00477CCA);  // 00477CC5 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00477CCA add esp, 0x08
    Push(c, 0x82DDA8u);  // 00477CCD push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00477CD2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00477CDB);  // 00477CD6 call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 00477CDF mov byte ptr [esp+0x38], 0x05
    if (ua < ub) {  // 00477CE4 jnb 0x00477CEF
        c.eax = R32(c.esp + 0x24u);  // 00477CE6 mov eax, [esp+0x24]
        c.ecx = c.eax + c.ebp * 1;  // 00477CEA lea ecx, [eax+ebp*1]
        goto loc_00477D04;  // 00477CED jmp 0x00477D04
    }
    c.ecx = c.esi + 0x3u;  // 00477CEF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00477CF2 push ecx
    Push(c, c.esi);  // 00477CF3 push esi
    c.ecx = c.esp + 0x2Cu;  // 00477CF4 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00477CFD);  // 00477CF8 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00477CFD mov edx, [esp+0x24]
    c.ecx = c.edx + c.ebp * 1;  // 00477D01 lea ecx, [edx+ebp*1]
loc_00477D04:
    c.eax = c.esp + 0x20u;  // 00477D04 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00477D08 push eax
    CallAt(c, 0x00119E50, 0x00477D0E);  // 00477D09 call 0x00119E50
    Push(c, 0x0u);  // 00477D0E push 0x00
    Push(c, 0x0u);  // 00477D10 push 0x00
    c.ecx = c.esp + 0x24u;  // 00477D12 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00477D16 push ecx
    Push(c, c.eax);  // 00477D17 push eax
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 00477D18 mov byte ptr [esp+0x48], 0x06
    CallAt(c, R32(0x9221CCu), 0x00477D23);  // 00477D1D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00477D23 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00477D29 mov [esp+0x18], eax
    if (ua == ub) {  // 00477D2D jnz 0x00477D37
        W32(c.esp + 0x18u, 0x0u);  // 00477D2F mov dword ptr [esp+0x18], 0x00
    }
    c.edx = c.esp + 0x18u;  // 00477D37 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00477D3B push edx
    Push(c, c.edi);  // 00477D3C push edi
    CallAt(c, R32(0x922688u), 0x00477D43);  // 00477D3D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00477D43 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00477D46 lea ecx, [esp+0x20]
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 00477D4A mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011D640, 0x00477D54);  // 00477D4F call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00477D54 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00477D58 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x00477D62);  // 00477D5D call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00477D62 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00477D66 inc esi
    c.edx = 0u;  // 00477D67 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00477D69 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00477D6C add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00477D71 setl dl
    c.eax = c.edx;  // 00477D74 mov eax, edx
    if (c.eax != 0) goto loc_00477C83;  // 00477D78 jnz 0x00477C83
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00477D7E or ebx, 0xFFFFFFFF
    c.ebp = 0u;  // 00477D81 xor ebp, ebp
loc_00477D83:
    c.eax = R32(c.esp + 0x24u);  // 00477D83 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, c.ebx);  // 00477D89 mov [esp+0x38], ebx
    if (ua != ub) {  // 00477D8D jz 0x00477D98
        Push(c, c.eax);  // 00477D8F push eax
        CallAt(c, 0x002F5E10, 0x00477D95);  // 00477D90 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00477D95 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00477D98 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00477D9C pop edi
    c.esi = Pop(c);  // 00477D9D pop esi
    c.ebp = Pop(c);  // 00477D9E pop ebp
    W32(c.fs_base, c.ecx);  // 00477D9F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00477DA6 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00477DA7 add esp, 0x2C
    return Ret(c);  // 00477DAA ret
}

// BroLvl_oran_Event4ConvoyLeaveHangarFlak_WaitTillLoop_480F10 (00480F10): the texts trigger_event4_convoy_leave_hanger_flak, convoy3, flakvierling_1, default, ORA_E04L13_HAW_Damn, event6_friendly_fighters; calls ScriptString_FromText, ScriptString_Release, BroLvl_oran_FindVehicleByTargetname, Scr_WaitTillOutputEnt_ORAN, ScrField_Default_E29137E5, BroScr_FindLevelVehicleByTargetname, ScrField_SetLevelNameAndD60FB3D, ScrField_Default_185DADCA_12FD50, ScrIface_Jump9E8, KeyTable_Set, Scr_WaitTill, BroLvl_oran_Call_474FA0, ScrField_SetString_46861906; the script interface's 0x9221C4, 0x922B94, 0x922B20, 0x922428, 0x92226C, 0x922624, 0x9221A4; a loop; an SEH frame
void BroLvl_oran_Event4ConvoyLeaveHangarFlak_WaitTillLoop_480F10(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00480F10 push 0xFFFFFFFF
    Push(c, 0x340C12u);  // 00480F12 push 0x340C12
    c.eax = R32(c.fs_base);  // 00480F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00480F1D push eax
    W32(c.fs_base, c.esp);  // 00480F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00480F25 sub esp, 0x3C
    Push(c, c.ebp);  // 00480F28 push ebp
    Push(c, c.esi);  // 00480F29 push esi
    Push(c, c.edi);  // 00480F2A push edi
    Push(c, 0x7FA644u);  // 00480F2B push 0x7FA644
    c.ecx = c.esp + 0x10u;  // 00480F30 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00480F39);  // 00480F34 call 0x0011EB50
    c.esi = 0u;  // 00480F39 xor esi, esi
    Push(c, c.esi);  // 00480F3B push esi
    Push(c, c.esi);  // 00480F3C push esi
    Push(c, c.esi);  // 00480F3D push esi
    c.eax = c.esp + 0x18u;  // 00480F3E lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00480F42 push 0xD786B4C
    Push(c, c.eax);  // 00480F47 push eax
    W32(c.esp + 0x64u, c.esi);  // 00480F48 mov [esp+0x64], esi
    CallAt(c, R32(0x9221C4u), 0x00480F52);  // 00480F4C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00480F52 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00480F55 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00480F59 mov edi, eax
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00480F5B mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00480F68);  // 00480F63 call 0x0011D640
    Push(c, c.ecx);  // 00480F68 push ecx
    c.ecx = c.esp;  // 00480F69 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00480F6B mov [esp+0x18], esp
    Push(c, 0x7FA63Cu);  // 00480F6F push 0x7FA63C
    CallAt(c, 0x0011EB50, 0x00480F79);  // 00480F74 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00480F79 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00480F7D push ecx
    CallAt(c, 0x0047CCC0, 0x00480F83);  // 00480F7E call 0x0047CCC0
    W32(c.esp + 0x14u, c.esi);  // 00480F83 mov [esp+0x14], esi
    c.esi = R32(c.esp + 0x1Cu);  // 00480F87 mov esi, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 00480F8B add esp, 0x08
    c.ebp = 0xE2A210CFu;  // 00480F8E mov ebp, 0xE2A210CF
loc_00480F93:
    c.edx = c.esp + 0xCu;  // 00480F93 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00480F97 push edx
    Push(c, c.ebp);  // 00480F98 push ebp
    Push(c, c.ecx);  // 00480F99 push ecx
    c.eax = c.esp;  // 00480F9A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00480F9C mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00480FA0 mov [eax], edi
    CallAt(c, 0x004B1590, 0x00480FA7);  // 00480FA2 call 0x004B1590
    c.eax = R32(c.esp + 0x18u);  // 00480FA7 mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 00480FAB add esp, 0x0C
    if (c.eax != c.esi) goto loc_00480F93;  // 00480FB0 jnz 0x00480F93
    Push(c, 0xC8u);  // 00480FB2 push 0xC8
    Push(c, c.esi);  // 00480FB7 push esi
    CallAt(c, R32(0x922B94u), 0x00480FBE);  // 00480FB8 call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00480FBE add esp, 0x04
    c.eax = c.esp;  // 00480FC1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00480FC3 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00480FC7 mov [eax], esi
    CallAt(c, 0x0012EF10, 0x00480FCE);  // 00480FC9 call 0x0012EF10
    W32(c.esp + 0x18u, c.esp);  // 00480FCE mov [esp+0x18], esp
    W8(c.eax, uint8_t(0x1u));  // 00480FD2 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 00480FD5 mov eax, esp
    Push(c, c.ecx);  // 00480FD7 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00480FD8 mov [esp+0x1C], esp
    c.edi = c.esp;  // 00480FDC mov edi, esp
    Push(c, c.ecx);  // 00480FDE push ecx
    c.ecx = c.esp;  // 00480FDF mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00480FE1 mov [esp+0x20], esp
    Push(c, 0x7F8CB8u);  // 00480FE5 push 0x7F8CB8
    W32(c.eax, c.esi);  // 00480FEA mov [eax], esi
    CallAt(c, 0x0011EB50, 0x00480FF1);  // 00480FEC call 0x0011EB50
    Push(c, c.edi);  // 00480FF1 push edi
    CallAt(c, 0x001366B0, 0x00480FF7);  // 00480FF2 call 0x001366B0
    c.esp = c.esp + 0x8u;  // 00480FF7 add esp, 0x08
    CallAt(c, 0x0012FA00, 0x00480FFF);  // 00480FFA call 0x0012FA00
    c.esp = c.esp + 0x4u;  // 00480FFF add esp, 0x04
    W32(c.esp + 0x18u, c.esp);  // 00481002 mov [esp+0x18], esp
    c.eax = c.esp;  // 00481006 mov eax, esp
    Push(c, c.ecx);  // 00481008 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00481009 mov [esp+0x1C], esp
    c.edi = c.esp;  // 0048100D mov edi, esp
    Push(c, c.ecx);  // 0048100F push ecx
    c.ecx = c.esp;  // 00481010 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00481012 mov [esp+0x20], esp
    Push(c, 0x7F8CB8u);  // 00481016 push 0x7F8CB8
    W8(c.eax, uint8_t(0x1u));  // 0048101B mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00481023);  // 0048101E call 0x0011EB50
    Push(c, c.edi);  // 00481023 push edi
    CallAt(c, 0x001366B0, 0x00481029);  // 00481024 call 0x001366B0
    c.esp = c.esp + 0x8u;  // 00481029 add esp, 0x08
    CallAt(c, 0x0012FD50, 0x00481031);  // 0048102C call 0x0012FD50
    c.esp = c.esp + 0x8u;  // 00481031 add esp, 0x08
    Push(c, 0x7F8CB8u);  // 00481034 push 0x7F8CB8
    c.ecx = c.esp + 0x10u;  // 00481039 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00481042);  // 0048103D call 0x0011EB50
    Push(c, 0x0u);  // 00481042 push 0x00
    Push(c, 0x0u);  // 00481044 push 0x00
    Push(c, 0x0u);  // 00481046 push 0x00
    c.eax = c.esp + 0x18u;  // 00481048 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0048104C push 0xD786B4C
    Push(c, c.eax);  // 00481051 push eax
    W32(c.esp + 0x64u, 0x1u);  // 00481052 mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x00481060);  // 0048105A call [0x009221C4]
    Push(c, c.eax);  // 00481060 push eax
    CallAt(c, 0x0011DB20, 0x00481066);  // 00481061 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 00481066 add esp, 0x18
    if (c.eax == 0) {  // 0048106B jnz 0x00481072
        c.eax = 0x922E94u;  // 0048106D mov eax, 0x922E94
    }
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00481072 mov byte ptr [esp+0x14], 0x01
    c.ecx = R32(c.esp + 0x14u);  // 00481077 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0048107B push ecx
    Push(c, 0xD8E13E71u);  // 0048107C push 0xD8E13E71
    c.ecx = c.eax;  // 00481081 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x00481088);  // 00481083 call 0x0011EA10
    c.edi = c.edi | 0xFFFFFFFFu;  // 00481088 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 0048108B lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.edi);  // 0048108F mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00481098);  // 00481093 call 0x0011D640
    c.eax = 0x6730AE8u;  // 00481098 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0048109D push eax
    Push(c, c.ecx);  // 0048109E push ecx
    c.eax = c.esp;  // 0048109F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004810A1 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004810A5 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004810AC);  // 004810A7 call 0x0011E570
    c.edx = c.esp + 0x2Cu;  // 004810AC lea edx, [esp+0x2C]
    Push(c, c.esi);  // 004810B0 push esi
    Push(c, c.edx);  // 004810B1 push edx
    CallAt(c, R32(0x922B20u), 0x004810B8);  // 004810B2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004810B8 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004810BA mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004810BE mov edx, [eax+0x04]
    Push(c, 0x42C80000u);  // 004810C1 push 0x42C80000
    Push(c, 0x447A0000u);  // 004810C6 push 0x447A0000
    W32(c.esp + 0x34u, c.edx);  // 004810CB mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 004810CF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 004810D2 lea ecx, [esp+0x30]
    Push(c, 0x43C00000u);  // 004810D6 push 0x43C00000
    Push(c, c.ecx);  // 004810DB push ecx
    W32(c.esp + 0x40u, c.eax);  // 004810DC mov [esp+0x40], eax
    CallAt(c, R32(0x922428u), 0x004810E6);  // 004810E0 call [0x00922428]
    c.edx = c.esp + 0x50u;  // 004810E6 lea edx, [esp+0x50]
    Push(c, c.esi);  // 004810EA push esi
    Push(c, c.edx);  // 004810EB push edx
    CallAt(c, R32(0x922B20u), 0x004810F2);  // 004810EC call [0x00922B20]
    c.ecx = R32(c.eax);  // 004810F2 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 004810F4 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 004810F8 mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 004810FB mov ecx, [0x00921D04]
    W32(c.esp + 0x44u, c.edx);  // 00481101 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00481105 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 00481108 mov [esp+0x48], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 0048110C mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 00481112 push edx
    c.eax = c.esp + 0x68u;  // 00481113 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00481117 push eax
    CallAt(c, R32(0x922B20u), 0x0048111E);  // 00481118 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0048111E mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00481120 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 00481124 mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 00481127 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0048112B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 0048112E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00481132 push ecx
    c.edx = c.esp + 0x58u;  // 00481133 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00481137 push edx
    W32(c.esp + 0x64u, c.eax);  // 00481138 mov [esp+0x64], eax
    CallAt(c, R32(0x92226Cu), 0x00481142);  // 0048113C call [0x0092226C]
    x87_push(c, double(F(0x83F224u)));  // 00481142 fld [0x0083F224]
    c.esp = c.esp + 0x38u;  // 00481148 add esp, 0x38
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0048114B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0048114D fstp st0
    if (da > db) {  // 0048114F jbe 0x00481193
        Push(c, 0x831F70u);  // 00481151 push 0x831F70
        c.ecx = c.esp + 0x10u;  // 00481156 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0048115F);  // 0048115A call 0x0011EB50
        c.eax = R32(0x921D04u);  // 0048115F mov eax, [0x00921D04]
        c.eax = R32(c.eax + 0x7F8u);  // 00481164 mov eax, [eax+0x7F8]
        Push(c, 0x3FC00000u);  // 0048116A push 0x3FC00000
        c.ecx = c.esp + 0x10u;  // 0048116F lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00481173 push ecx
        Push(c, c.eax);  // 00481174 push eax
        W32(c.esp + 0x5Cu, 0x2u);  // 00481175 mov dword ptr [esp+0x5C], 0x02
        CallAt(c, R32(0x922624u), 0x00481183);  // 0048117D call [0x00922624]
        c.esp = c.esp + 0xCu;  // 00481183 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 00481186 lea ecx, [esp+0x0C]
        W32(c.esp + 0x50u, c.edi);  // 0048118A mov [esp+0x50], edi
        CallAt(c, 0x0011D640, 0x00481193);  // 0048118E call 0x0011D640
    }
    Push(c, 0x7F8CB8u);  // 00481193 push 0x7F8CB8
    c.ecx = c.esp + 0x14u;  // 00481198 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004811A1);  // 0048119C call 0x0011EB50
    Push(c, 0x0u);  // 004811A1 push 0x00
    Push(c, 0x0u);  // 004811A3 push 0x00
    Push(c, 0x0u);  // 004811A5 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004811A7 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004811AB push 0xD786B4C
    Push(c, c.edx);  // 004811B0 push edx
    W32(c.esp + 0x64u, 0x3u);  // 004811B1 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x004811BF);  // 004811B9 call [0x009221C4]
    Push(c, c.eax);  // 004811BF push eax
    CallAt(c, 0x0011DB20, 0x004811C5);  // 004811C0 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 004811C5 add esp, 0x18
    if (c.eax == 0) {  // 004811CA jnz 0x004811D1
        c.eax = 0x922E94u;  // 004811CC mov eax, 0x922E94
    }
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004811D1 mov byte ptr [esp+0x14], 0x00
    c.ecx = R32(c.esp + 0x14u);  // 004811D6 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 004811DA push ecx
    Push(c, 0xD8E13E71u);  // 004811DB push 0xD8E13E71
    c.ecx = c.eax;  // 004811E0 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x004811E7);  // 004811E2 call 0x0011EA10
    c.ecx = c.esp + 0x10u;  // 004811E7 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 004811EB mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004811F4);  // 004811EF call 0x0011D640
    Push(c, c.ecx);  // 004811F4 push ecx
    c.ecx = c.esp;  // 004811F5 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004811F7 mov [esp+0x18], esp
    Push(c, 0x7FA628u);  // 004811FB push 0x7FA628
    CallAt(c, 0x0011EB50, 0x00481205);  // 00481200 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 00481205 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0048120B push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0048120C mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 00481212 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00481214 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00481218 mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x0048121F);  // 0048121A call 0x00474FA0
    c.esp = c.esp + 0x4u;  // 0048121F add esp, 0x04
    c.ecx = c.esp;  // 00481222 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00481224 mov [esp+0x18], esp
    Push(c, 0x7F9704u);  // 00481228 push 0x7F9704
    CallAt(c, 0x0011EB50, 0x00481232);  // 0048122D call 0x0011EB50
    Push(c, c.ecx);  // 00481232 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00481233 mov [esp+0x14], esp
    c.esi = c.esp;  // 00481237 mov esi, esp
    Push(c, c.ecx);  // 00481239 push ecx
    c.ecx = c.esp;  // 0048123A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048123C mov [esp+0x18], esp
    Push(c, 0x7F8CB8u);  // 00481240 push 0x7F8CB8
    W32(c.esp + 0x60u, 0x4u);  // 00481245 mov dword ptr [esp+0x60], 0x04
    CallAt(c, 0x0011EB50, 0x00481252);  // 0048124D call 0x0011EB50
    Push(c, c.esi);  // 00481252 push esi
    CallAt(c, 0x001366B0, 0x00481258);  // 00481253 call 0x001366B0
    c.esp = c.esp + 0x8u;  // 00481258 add esp, 0x08
    W32(c.esp + 0x58u, c.edi);  // 0048125B mov [esp+0x58], edi
    CallAt(c, 0x0012F990, 0x00481264);  // 0048125F call 0x0012F990
    c.esp = c.esp + 0x4u;  // 00481264 add esp, 0x04
    W32(c.esp + 0x18u, c.esp);  // 00481267 mov [esp+0x18], esp
    c.eax = c.esp;  // 0048126B mov eax, esp
    Push(c, c.ecx);  // 0048126D push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0048126E mov [esp+0x1C], esp
    c.esi = c.esp;  // 00481272 mov esi, esp
    Push(c, c.ecx);  // 00481274 push ecx
    c.ecx = c.esp;  // 00481275 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00481277 mov [esp+0x20], esp
    Push(c, 0x7F8CB8u);  // 0048127B push 0x7F8CB8
    W8(c.eax, uint8_t(0x0u));  // 00481280 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x00481288);  // 00481283 call 0x0011EB50
    Push(c, c.esi);  // 00481288 push esi
    CallAt(c, 0x001366B0, 0x0048128E);  // 00481289 call 0x001366B0
    c.esp = c.esp + 0x8u;  // 0048128E add esp, 0x08
    CallAt(c, 0x0012FD50, 0x00481296);  // 00481291 call 0x0012FD50
    c.eax = R32(0x921D04u);  // 00481296 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0048129B add esp, 0x08
    if (c.eax != 0) {  // 004812A0 jz 0x004812A7
        c.eax = c.eax + 0x4u;  // 004812A2 add eax, 0x04
        goto loc_004812A9;  // 004812A5 jmp 0x004812A9
    }
    c.eax = 0u;  // 004812A7 xor eax, eax
loc_004812A9:
    c.edx = R32(c.eax);  // 004812A9 mov edx, [eax]
    Push(c, 0x4B719C50u);  // 004812AB push 0x4B719C50
    Push(c, c.edx);  // 004812B0 push edx
    CallAt(c, R32(0x9221A4u), 0x004812B7);  // 004812B1 call [0x009221A4]
    c.ecx = R32(c.esp + 0x50u);  // 004812B7 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x8u;  // 004812BB add esp, 0x08
    c.edi = Pop(c);  // 004812BE pop edi
    c.esi = Pop(c);  // 004812BF pop esi
    W32(c.fs_base, c.ecx);  // 004812C0 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004812C7 pop ebp
    c.esp = c.esp + 0x48u;  // 004812C8 add esp, 0x48
    return Ret(c);  // 004812CB ret
}

// BroLvl_oran_FlakGunners_WaitTill_481520 (00481520): the texts flak_gunner_0, flak_gunner_1, flakvierling_0, flakvierling_1, flakvierling; calls BroLvl_oran_Skip5Checkpoint, Scr_StartThread_ent_pathnode_ORAN, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221A4, 0x9221C4, 0x922928, 0x92216C, 0x922320; an SEH frame
void BroLvl_oran_FlakGunners_WaitTill_481520(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00481520 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00481526 push 0xFFFFFFFF
    Push(c, 0x340C6Eu);  // 00481528 push 0x340C6E
    Push(c, c.eax);  // 0048152D push eax
    W32(c.fs_base, c.esp);  // 0048152E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00481535 sub esp, 0x08
    Push(c, c.ebx);  // 00481538 push ebx
    Push(c, c.esi);  // 00481539 push esi
    Push(c, c.edi);  // 0048153A push edi
    CallAt(c, 0x004759E0, 0x00481540);  // 0048153B call 0x004759E0
    c.eax = R32(0x921D04u);  // 00481540 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00481547 jz 0x0048154E
        c.eax = c.eax + 0x4u;  // 00481549 add eax, 0x04
        goto loc_00481550;  // 0048154C jmp 0x00481550
    }
    c.eax = 0u;  // 0048154E xor eax, eax
loc_00481550:
    c.eax = R32(c.eax);  // 00481550 mov eax, [eax]
    Push(c, 0xB12702B8u);  // 00481552 push 0xB12702B8
    Push(c, c.eax);  // 00481557 push eax
    CallAt(c, R32(0x9221A4u), 0x0048155E);  // 00481558 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0048155E add esp, 0x08
    CallAt(c, 0x0047A150, 0x00481566);  // 00481561 call 0x0047A150
    Push(c, 0x7FA6C8u);  // 00481566 push 0x7FA6C8
    c.ecx = c.esp + 0x10u;  // 0048156B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00481574);  // 0048156F call 0x0011EB50
    c.eax = R32(0x921D04u);  // 00481574 mov eax, [0x00921D04]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x0u);  // 0048157B mov dword ptr [esp+0x1C], 0x00
    if (ua != 0) {  // 00481583 jz 0x0048158A
        c.esi = c.eax + 0x4u;  // 00481585 lea esi, [eax+0x04]
        goto loc_0048158C;  // 00481588 jmp 0x0048158C
    }
    c.esi = 0u;  // 0048158A xor esi, esi
loc_0048158C:
    Push(c, 0x0u);  // 0048158C push 0x00
    Push(c, 0x0u);  // 0048158E push 0x00
    Push(c, 0x0u);  // 00481590 push 0x00
    c.eax = c.esp + 0x18u;  // 00481592 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00481596 push 0xD786B4C
    Push(c, c.eax);  // 0048159B push eax
    CallAt(c, R32(0x9221C4u), 0x004815A2);  // 0048159C call [0x009221C4]
    c.esi = R32(c.esi);  // 004815A2 mov esi, [esi]
    Push(c, 0x14u);  // 004815A4 push 0x14
    c.edi = c.eax;  // 004815A6 mov edi, eax
    CallAt(c, R32(0x922928u), 0x004815AE);  // 004815A8 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 004815AE add esp, 0x18
    ua = c.eax;
    c.ebx = 0x474080u;  // 004815B3 mov ebx, 0x474080
    if (ua != 0) {  // 004815B8 jz 0x004815D2
        W32(c.eax, 0x7F4AF4u);  // 004815BA mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebx);  // 004815C0 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 004815C3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004815C6 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x0u);  // 004815C9 mov dword ptr [eax+0x10], 0x00
        goto loc_004815D4;  // 004815D0 jmp 0x004815D4
    }
    c.eax = 0u;  // 004815D2 xor eax, eax
loc_004815D4:
    Push(c, 0x0u);  // 004815D4 push 0x00
    Push(c, c.eax);  // 004815D6 push eax
    Push(c, c.esi);  // 004815D7 push esi
    Push(c, 0x0u);  // 004815D8 push 0x00
    Push(c, 0x0u);  // 004815DA push 0x00
    Push(c, 0x0u);  // 004815DC push 0x00
    CallAt(c, R32(0x92216Cu), 0x004815E4);  // 004815DE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004815E4 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 004815E7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004815EB mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004815F8);  // 004815F3 call 0x0011D640
    Push(c, 0x7FA6B8u);  // 004815F8 push 0x7FA6B8
    c.ecx = c.esp + 0x10u;  // 004815FD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00481606);  // 00481601 call 0x0011EB50
    c.eax = R32(0x921D04u);  // 00481606 mov eax, [0x00921D04]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x1u);  // 0048160D mov dword ptr [esp+0x1C], 0x01
    if (ua != 0) {  // 00481615 jz 0x0048161C
        c.esi = c.eax + 0x4u;  // 00481617 lea esi, [eax+0x04]
        goto loc_0048161E;  // 0048161A jmp 0x0048161E
    }
    c.esi = 0u;  // 0048161C xor esi, esi
loc_0048161E:
    Push(c, 0x0u);  // 0048161E push 0x00
    Push(c, 0x0u);  // 00481620 push 0x00
    Push(c, 0x0u);  // 00481622 push 0x00
    c.ecx = c.esp + 0x18u;  // 00481624 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00481628 push 0xD786B4C
    Push(c, c.ecx);  // 0048162D push ecx
    CallAt(c, R32(0x9221C4u), 0x00481634);  // 0048162E call [0x009221C4]
    c.esi = R32(c.esi);  // 00481634 mov esi, [esi]
    Push(c, 0x14u);  // 00481636 push 0x14
    c.edi = c.eax;  // 00481638 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00481640);  // 0048163A call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00481640 add esp, 0x18
    if (c.eax != 0) {  // 00481645 jz 0x0048165F
        W32(c.eax, 0x7F4AF4u);  // 00481647 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebx);  // 0048164D mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 00481650 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00481653 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x1u);  // 00481656 mov dword ptr [eax+0x10], 0x01
        goto loc_00481661;  // 0048165D jmp 0x00481661
    }
    c.eax = 0u;  // 0048165F xor eax, eax
loc_00481661:
    Push(c, 0x0u);  // 00481661 push 0x00
    Push(c, c.eax);  // 00481663 push eax
    Push(c, c.esi);  // 00481664 push esi
    Push(c, 0x0u);  // 00481665 push 0x00
    Push(c, 0x0u);  // 00481667 push 0x00
    Push(c, 0x0u);  // 00481669 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00481671);  // 0048166B call [0x0092216C]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00481671 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00481674 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00481677 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0048167B mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x00481684);  // 0048167F call 0x0011D640
    c.eax = R32(0x921D04u);  // 00481684 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0048168B jz 0x00481692
        c.eax = c.eax + 0x4u;  // 0048168D add eax, 0x04
        goto loc_00481694;  // 00481690 jmp 0x00481694
    }
    c.eax = 0u;  // 00481692 xor eax, eax
loc_00481694:
    c.esi = R32(c.eax);  // 00481694 mov esi, [eax]
    Push(c, 0xCu);  // 00481696 push 0x0C
    CallAt(c, R32(0x922928u), 0x0048169E);  // 00481698 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0048169E add esp, 0x04
    if (c.eax != 0) {  // 004816A3 jz 0x004816B7
        W32(c.eax, 0x7F5BA0u);  // 004816A5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x47A250u);  // 004816AB mov dword ptr [eax+0x04], 0x47A250
        W32(c.eax + 0x8u, c.esi);  // 004816B2 mov [eax+0x08], esi
        goto loc_004816B9;  // 004816B5 jmp 0x004816B9
    }
    c.eax = 0u;  // 004816B7 xor eax, eax
loc_004816B9:
    Push(c, 0x0u);  // 004816B9 push 0x00
    Push(c, c.eax);  // 004816BB push eax
    Push(c, c.esi);  // 004816BC push esi
    Push(c, 0x0u);  // 004816BD push 0x00
    Push(c, 0x0u);  // 004816BF push 0x00
    Push(c, 0x0u);  // 004816C1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004816C9);  // 004816C3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004816C9 add esp, 0x18
    Push(c, 0x7F90CCu);  // 004816CC push 0x7F90CC
    c.ecx = c.esp + 0x10u;  // 004816D1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004816DA);  // 004816D5 call 0x0011EB50
    Push(c, 0x0u);  // 004816DA push 0x00
    Push(c, 0x0u);  // 004816DC push 0x00
    Push(c, 0x0u);  // 004816DE push 0x00
    c.edx = c.esp + 0x18u;  // 004816E0 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004816E4 push 0xD786B4C
    Push(c, c.edx);  // 004816E9 push edx
    W32(c.esp + 0x30u, 0x2u);  // 004816EA mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221C4u), 0x004816F8);  // 004816F2 call [0x009221C4]
    Push(c, 0x10u);  // 004816F8 push 0x10
    c.esi = c.eax;  // 004816FA mov esi, eax
    CallAt(c, R32(0x922928u), 0x00481702);  // 004816FC call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00481702 add esp, 0x18
    ua = c.eax;
    c.edi = 0x47A0F0u;  // 00481707 mov edi, 0x47A0F0
    if (ua != 0) {  // 0048170C jz 0x00481723
        W32(c.eax, 0x7F4A1Cu);  // 0048170E mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00481714 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00481717 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 0048171A mov dword ptr [eax+0x0C], 0x00
        goto loc_00481725;  // 00481721 jmp 0x00481725
    }
    c.eax = 0u;  // 00481723 xor eax, eax
loc_00481725:
    Push(c, 0x0u);  // 00481725 push 0x00
    Push(c, c.eax);  // 00481727 push eax
    Push(c, c.esi);  // 00481728 push esi
    Push(c, 0x0u);  // 00481729 push 0x00
    Push(c, 0x0u);  // 0048172B push 0x00
    Push(c, 0x0u);  // 0048172D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00481735);  // 0048172F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00481735 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00481738 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0048173C mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x00481745);  // 00481740 call 0x0011D640
    Push(c, 0x7F8CB8u);  // 00481745 push 0x7F8CB8
    c.ecx = c.esp + 0x10u;  // 0048174A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00481753);  // 0048174E call 0x0011EB50
    Push(c, 0x0u);  // 00481753 push 0x00
    Push(c, 0x0u);  // 00481755 push 0x00
    Push(c, 0x0u);  // 00481757 push 0x00
    c.eax = c.esp + 0x18u;  // 00481759 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0048175D push 0xD786B4C
    Push(c, c.eax);  // 00481762 push eax
    W32(c.esp + 0x30u, 0x3u);  // 00481763 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221C4u), 0x00481771);  // 0048176B call [0x009221C4]
    Push(c, 0x10u);  // 00481771 push 0x10
    c.esi = c.eax;  // 00481773 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0048177B);  // 00481775 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0048177B add esp, 0x18
    if (c.eax != 0) {  // 00481780 jz 0x00481797
        W32(c.eax, 0x7F4A1Cu);  // 00481782 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00481788 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0048178B mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 0048178E mov dword ptr [eax+0x0C], 0x01
        goto loc_00481799;  // 00481795 jmp 0x00481799
    }
    c.eax = 0u;  // 00481797 xor eax, eax
loc_00481799:
    Push(c, 0x0u);  // 00481799 push 0x00
    Push(c, c.eax);  // 0048179B push eax
    Push(c, c.esi);  // 0048179C push esi
    Push(c, 0x0u);  // 0048179D push 0x00
    Push(c, 0x0u);  // 0048179F push 0x00
    Push(c, 0x0u);  // 004817A1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004817A9);  // 004817A3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004817A9 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 004817AC lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 004817B0 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x004817B9);  // 004817B4 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004817B9 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004817C0 jz 0x004817C7
        c.ecx = c.eax + 0x4u;  // 004817C2 lea ecx, [eax+0x04]
        goto loc_004817C9;  // 004817C5 jmp 0x004817C9
    }
    c.ecx = 0u;  // 004817C7 xor ecx, ecx
loc_004817C9:
    c.eax = 0xE8021F8u;  // 004817C9 mov eax, 0xE8021F8
    Push(c, c.eax);  // 004817CE push eax
    Push(c, c.ecx);  // 004817CF push ecx
    c.ecx = R32(c.ecx);  // 004817D0 mov ecx, [ecx]
    c.eax = c.esp;  // 004817D2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004817D4 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004817D8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004817DF);  // 004817DA call 0x0011E570
    c.eax = R32(0x921D04u);  // 004817DF mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004817E4 add esp, 0x08
    if (c.eax != 0) {  // 004817E9 jz 0x004817F0
        c.eax = c.eax + 0x4u;  // 004817EB add eax, 0x04
        goto loc_004817F2;  // 004817EE jmp 0x004817F2
    }
    c.eax = 0u;  // 004817F0 xor eax, eax
loc_004817F2:
    c.eax = R32(c.eax);  // 004817F2 mov eax, [eax]
    Push(c, 0xB12702B8u);  // 004817F4 push 0xB12702B8
    Push(c, c.eax);  // 004817F9 push eax
    CallAt(c, R32(0x9221A4u), 0x00481800);  // 004817FA call [0x009221A4]
    c.eax = R32(0x921D04u);  // 00481800 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00481805 add esp, 0x08
    if (c.eax != 0) {  // 0048180A jz 0x00481811
        c.eax = c.eax + 0x4u;  // 0048180C add eax, 0x04
        goto loc_00481813;  // 0048180F jmp 0x00481813
    }
    c.eax = 0u;  // 00481811 xor eax, eax
loc_00481813:
    c.eax = R32(c.eax);  // 00481813 mov eax, [eax]
    Push(c, 0xB5355FFu);  // 00481815 push 0xB5355FF
    Push(c, c.eax);  // 0048181A push eax
    CallAt(c, R32(0x9221A4u), 0x00481821);  // 0048181B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00481821 add esp, 0x08
    Push(c, 0x7F49C4u);  // 00481824 push 0x7F49C4
    c.ecx = c.esp + 0x14u;  // 00481829 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00481832);  // 0048182D call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00481832 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x4u);  // 00481838 mov dword ptr [esp+0x1C], 0x04
    if (ua != 0) {  // 00481840 jz 0x00481847
        c.eax = c.eax + 0x6u;  // 00481842 add eax, 0x06
        goto loc_00481849;  // 00481845 jmp 0x00481849
    }
    c.eax = 0u;  // 00481847 xor eax, eax
loc_00481849:
    Push(c, c.eax);  // 00481849 push eax
    CallAt(c, R32(0x922320u), 0x00481850);  // 0048184A call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00481850 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00481853 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebx);  // 00481857 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x00481860);  // 0048185B call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00481860 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00481864 pop edi
    c.esi = Pop(c);  // 00481865 pop esi
    W32(c.fs_base, c.ecx);  // 00481866 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048186D pop ebx
    c.esp = c.esp + 0x14u;  // 0048186E add esp, 0x14
    return Ret(c);  // 00481871 ret
}

// BroLvl_oran_Event3OfficeSecond_WaitLoop_49B98A (0049B98A): a piece of BroLvl_oran_Event3OfficeSecond (+0x72A); the texts ORA_E03L25_BLO_TaDaJustLi, targetname, event3_armory_chat_bloomfield; calls ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, BroLvl_oran_WaitOpenDoor_WaitTillLoop_478310, ScriptString_FromText, BroLvl_oran_Call_474FA0, Scr_Wait; the script interface's 0x922BA0, 0x922B20, 0x9224C0, 0x9221CC, 0x922688, 0x9221A4, 0x9223A0; a loop
void BroLvl_oran_Event3OfficeSecond_WaitLoop_49B98A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0049B98A lea ebx, [ebx]
loc_0049B990:
    c.edx = c.esp + 0x1Cu;  // 0049B990 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049B994 push edx
    c.ecx = c.esp + 0x7Cu;  // 0049B995 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A170, 0x0049B99E);  // 0049B999 call 0x0011A170
    Push(c, c.eax);  // 0049B99E push eax
    c.eax = c.esp + 0x24u;  // 0049B99F lea eax, [esp+0x24]
    Push(c, c.eax);  // 0049B9A3 push eax
    W32(c.esp + 0x78u, 0x1u);  // 0049B9A4 mov dword ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D8B0, 0x0049B9B1);  // 0049B9AC call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049B9B1 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049B9B7 add esp, 0x08
    Push(c, c.eax);  // 0049B9BA push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049B9BB add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049B9C6);  // 0049B9C1 call 0x004641E0
    c.ecx = c.esp + 0x80u;  // 0049B9C6 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0049B9CD push ecx
    c.edi = c.eax;  // 0049B9CE mov edi, eax
    c.edx = c.esp + 0x80u;  // 0049B9D0 lea edx, [esp+0x80]
    Push(c, c.edx);  // 0049B9D7 push edx
    c.ecx = c.edi;  // 0049B9D8 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049B9DF);  // 0049B9DA call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049B9DF mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x7Cu);  // 0049B9E2 mov eax, [esp+0x7C]
    if (c.eax == c.ecx) {  // 0049B9E8 jnz 0x0049BA11
        c.eax = c.esp + 0x24u;  // 0049B9EA lea eax, [esp+0x24]
        Push(c, c.eax);  // 0049B9EE push eax
        c.ecx = c.esp + 0x30u;  // 0049B9EF lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0049B9F3 push ecx
        c.ecx = c.edi;  // 0049B9F4 mov ecx, edi
        W32(c.esp + 0x2Cu, 0x13C7DEF0u);  // 0049B9F6 mov dword ptr [esp+0x2C], 0x13C7DEF0
        W32(c.esp + 0x30u, 0x0u);  // 0049B9FE mov dword ptr [esp+0x30], 0x00
        CallAt(c, 0x004608A0, 0x0049BA0B);  // 0049BA06 call 0x004608A0
        c.eax = R32(c.eax);  // 0049BA0B mov eax, [eax]
        W32(c.esp + 0x7Cu, c.eax);  // 0049BA0D mov [esp+0x7C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0049BA11 mov edi, [eax+0x0C]
    c.edx = c.esp + 0x50u;  // 0049BA14 lea edx, [esp+0x50]
    Push(c, c.esi);  // 0049BA18 push esi
    Push(c, c.edx);  // 0049BA19 push edx
    CallAt(c, R32(0x922BA0u), 0x0049BA20);  // 0049BA1A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0049BA20 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0049BA22 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049BA26 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0049BA29 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0049BA2D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x64u;  // 0049BA30 lea ecx, [esp+0x64]
    Push(c, c.esi);  // 0049BA34 push esi
    Push(c, c.ecx);  // 0049BA35 push ecx
    W32(c.esp + 0x50u, c.eax);  // 0049BA36 mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x0049BA40);  // 0049BA3A call [0x00922B20]
    c.edx = R32(c.eax);  // 0049BA40 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0049BA42 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049BA46 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0049BA49 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049BA4D mov edx, [eax+0x08]
    Push(c, c.edi);  // 0049BA50 push edi
    c.eax = c.esp + 0x4Cu;  // 0049BA51 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0049BA55 push eax
    c.ecx = c.esp + 0x5Cu;  // 0049BA56 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0049BA5A push ecx
    Push(c, 0x54E3B2B6u);  // 0049BA5B push 0x54E3B2B6
    Push(c, c.esi);  // 0049BA60 push esi
    W32(c.esp + 0x70u, c.edx);  // 0049BA61 mov [esp+0x70], edx
    CallAt(c, R32(0x9224C0u), 0x0049BA6B);  // 0049BA65 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049BA6B add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0049BA6E lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 0049BA72 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049BA7F);  // 0049BA7A call 0x0011D640
    Push(c, c.ecx);  // 0049BA7F push ecx
    c.eax = c.esp;  // 0049BA80 mov eax, esp
    W32(c.eax, c.ebp);  // 0049BA82 mov [eax], ebp
    W32(c.esp + 0x14u, c.esp);  // 0049BA84 mov [esp+0x14], esp
    c.eax = 0x54E3B2B6u;  // 0049BA88 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049BA8D push eax
    Push(c, c.ecx);  // 0049BA8E push ecx
    c.eax = c.esp;  // 0049BA8F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049BA91 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0049BA95 mov [eax], esi
    CallAt(c, 0x00478310, 0x0049BA9C);  // 0049BA97 call 0x00478310
    c.esp = c.esp + 0xCu;  // 0049BA9C add esp, 0x0C
    c.ebx = c.ebx + 1u;  // 0049BA9F inc ebx
    c.eax = 0u;  // 0049BAA0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x2u)) ? 1u : 0u);  // 0049BAA5 setl al
    if (c.eax != 0) goto loc_0049B990;  // 0049BAAA jnz 0x0049B990
    Push(c, c.ecx);  // 0049BAB0 push ecx
    c.ecx = c.esp;  // 0049BAB1 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0049BAB3 mov [esp+0x24], esp
    Push(c, 0x7FB720u);  // 0049BAB7 push 0x7FB720
    CallAt(c, 0x0011EB50, 0x0049BAC1);  // 0049BABC call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0049BAC1 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0049BAC7 push ecx
    c.ecx = R32(c.edx + 0x850u);  // 0049BAC8 mov ecx, [edx+0x850]
    c.eax = c.esp;  // 0049BACE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0049BAD0 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0049BAD4 mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x0049BADB);  // 0049BAD6 call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 0049BADB add esp, 0x08
    c.edx = c.esp + 0x1Cu;  // 0049BADE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049BAE2 push edx
    c.ecx = c.esp + 0x7Cu;  // 0049BAE3 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A170, 0x0049BAEC);  // 0049BAE7 call 0x0011A170
    Push(c, c.eax);  // 0049BAEC push eax
    c.eax = c.esp + 0x24u;  // 0049BAED lea eax, [esp+0x24]
    c.ebx = 0x13C3DEC5u;  // 0049BAF1 mov ebx, 0x13C3DEC5
    Push(c, c.eax);  // 0049BAF6 push eax
    W32(c.esp + 0x78u, 0x2u);  // 0049BAF7 mov dword ptr [esp+0x78], 0x02
    W32(c.esp + 0x80u, c.ebx);  // 0049BAFF mov [esp+0x80], ebx
    CallAt(c, 0x0011D8B0, 0x0049BB0B);  // 0049BB06 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049BB0B mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049BB11 add esp, 0x08
    Push(c, c.eax);  // 0049BB14 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049BB15 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049BB20);  // 0049BB1B call 0x004641E0
    c.ecx = c.esp + 0x78u;  // 0049BB20 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0049BB24 push ecx
    c.edi = c.eax;  // 0049BB25 mov edi, eax
    c.edx = c.esp + 0x80u;  // 0049BB27 lea edx, [esp+0x80]
    Push(c, c.edx);  // 0049BB2E push edx
    c.ecx = c.edi;  // 0049BB2F mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049BB36);  // 0049BB31 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049BB36 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x7Cu);  // 0049BB39 mov eax, [esp+0x7C]
    if (c.eax == c.ecx) {  // 0049BB3F jnz 0x0049BB60
        c.eax = c.esp + 0x24u;  // 0049BB41 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0049BB45 push eax
        c.ecx = c.esp + 0x30u;  // 0049BB46 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0049BB4A push ecx
        c.ecx = c.edi;  // 0049BB4B mov ecx, edi
        W32(c.esp + 0x2Cu, c.ebx);  // 0049BB4D mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, 0x0u);  // 0049BB51 mov dword ptr [esp+0x30], 0x00
        CallAt(c, 0x004608A0, 0x0049BB5E);  // 0049BB59 call 0x004608A0
        c.eax = R32(c.eax);  // 0049BB5E mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 0049BB60 mov edi, [eax+0x0C]
    c.edx = c.esp + 0x5Cu;  // 0049BB63 lea edx, [esp+0x5C]
    Push(c, c.esi);  // 0049BB67 push esi
    Push(c, c.edx);  // 0049BB68 push edx
    CallAt(c, R32(0x922BA0u), 0x0049BB6F);  // 0049BB69 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0049BB6F mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0049BB71 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049BB75 mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0049BB78 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0049BB7C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 0049BB7F lea ecx, [esp+0x58]
    Push(c, c.esi);  // 0049BB83 push esi
    Push(c, c.ecx);  // 0049BB84 push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 0049BB85 mov [esp+0x5C], eax
    CallAt(c, R32(0x922B20u), 0x0049BB8F);  // 0049BB89 call [0x00922B20]
    c.edx = R32(c.eax);  // 0049BB8F mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0049BB91 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049BB95 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0049BB98 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049BB9C mov edx, [eax+0x08]
    Push(c, c.edi);  // 0049BB9F push edi
    c.eax = c.esp + 0x58u;  // 0049BBA0 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0049BBA4 push eax
    c.ecx = c.esp + 0x50u;  // 0049BBA5 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0049BBA9 push ecx
    Push(c, 0x54E3B2B6u);  // 0049BBAA push 0x54E3B2B6
    Push(c, c.esi);  // 0049BBAF push esi
    W32(c.esp + 0x64u, c.edx);  // 0049BBB0 mov [esp+0x64], edx
    CallAt(c, R32(0x9224C0u), 0x0049BBBA);  // 0049BBB4 call [0x009224C0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0049BBBA or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x24u;  // 0049BBBD add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0049BBC0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0049BBC4 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0049BBCD);  // 0049BBC8 call 0x0011D640
    Push(c, c.ecx);  // 0049BBCD push ecx
    c.eax = c.esp;  // 0049BBCE mov eax, esp
    W32(c.eax, c.ebp);  // 0049BBD0 mov [eax], ebp
    W32(c.esp + 0x24u, c.esp);  // 0049BBD2 mov [esp+0x24], esp
    c.eax = 0x54E3B2B6u;  // 0049BBD6 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049BBDB push eax
    Push(c, c.ecx);  // 0049BBDC push ecx
    c.eax = c.esp;  // 0049BBDD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049BBDF mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0049BBE3 mov [eax], esi
    CallAt(c, 0x00478310, 0x0049BBEA);  // 0049BBE5 call 0x00478310
    c.esp = c.esp + 0xCu;  // 0049BBEA add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0049BBED push 0x82DDA8
    c.ecx = c.esp + 0x84u;  // 0049BBF2 lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x0049BBFE);  // 0049BBF9 call 0x0011EB50
    c.ebx = 0x3u;  // 0049BBFE mov ebx, 0x03
    Push(c, 0x7FB700u);  // 0049BC03 push 0x7FB700
    c.ecx = c.esp + 0x80u;  // 0049BC08 lea ecx, [esp+0x80]
    W32(c.esp + 0x74u, c.ebx);  // 0049BC0F mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x0049BC18);  // 0049BC13 call 0x0011EB50
    Push(c, 0x0u);  // 0049BC18 push 0x00
    Push(c, 0x0u);  // 0049BC1A push 0x00
    c.edx = c.esp + 0x88u;  // 0049BC1C lea edx, [esp+0x88]
    Push(c, c.edx);  // 0049BC23 push edx
    c.eax = c.esp + 0x88u;  // 0049BC24 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0049BC2B push eax
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 0049BC2C mov byte ptr [esp+0x80], 0x04
    CallAt(c, R32(0x9221CCu), 0x0049BC3A);  // 0049BC34 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0049BC3A add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x78u, c.eax);  // 0049BC3F mov [esp+0x78], eax
    if (ua == ub) {  // 0049BC43 jnz 0x0049BC4D
        W32(c.esp + 0x78u, 0x0u);  // 0049BC45 mov dword ptr [esp+0x78], 0x00
    }
    c.ecx = c.esp + 0x78u;  // 0049BC4D lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0049BC51 push ecx
    Push(c, c.esi);  // 0049BC52 push esi
    CallAt(c, R32(0x922688u), 0x0049BC59);  // 0049BC53 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0049BC59 add esp, 0x08
    c.ecx = c.esp + 0x7Cu;  // 0049BC5C lea ecx, [esp+0x7C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0049BC60 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0049BC69);  // 0049BC64 call 0x0011D640
    c.ecx = c.esp + 0x80u;  // 0049BC69 lea ecx, [esp+0x80]
    W32(c.esp + 0x70u, c.edi);  // 0049BC70 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0049BC79);  // 0049BC74 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0049BC79 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0049BC80 jz 0x0049BC87
        c.eax = c.eax + 0x4u;  // 0049BC82 add eax, 0x04
        goto loc_0049BC89;  // 0049BC85 jmp 0x0049BC89
    }
    c.eax = 0u;  // 0049BC87 xor eax, eax
loc_0049BC89:
    c.edx = R32(c.eax);  // 0049BC89 mov edx, [eax]
    Push(c, 0xE92ADFF1u);  // 0049BC8B push 0xE92ADFF1
    Push(c, c.edx);  // 0049BC90 push edx
    CallAt(c, R32(0x9221A4u), 0x0049BC97);  // 0049BC91 call [0x009221A4]
    Push(c, 0x3F000000u);  // 0049BC97 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0049BCA1);  // 0049BC9C call 0x0011E4F0
    Push(c, 0x0u);  // 0049BCA1 push 0x00
    Push(c, 0x0u);  // 0049BCA3 push 0x00
    Push(c, 0x0u);  // 0049BCA5 push 0x00
    Push(c, c.esi);  // 0049BCA7 push esi
    CallAt(c, R32(0x9223A0u), 0x0049BCAE);  // 0049BCA8 call [0x009223A0]
    c.ecx = R32(c.esp + 0x84u);  // 0049BCAE mov ecx, [esp+0x84]
    c.esp = c.esp + 0x1Cu;  // 0049BCB5 add esp, 0x1C
    c.edi = Pop(c);  // 0049BCB8 pop edi
    c.esi = Pop(c);  // 0049BCB9 pop esi
    c.ebp = Pop(c);  // 0049BCBA pop ebp
    W32(c.fs_base, c.ecx);  // 0049BCBB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0049BCC2 pop ebx
    c.esp = c.esp + 0x64u;  // 0049BCC3 add esp, 0x64
    return Ret(c);  // 0049BCC6 ret
}

// BroLvl_oran_SpawnConvoy_RunOnLoop_4A9390 (004A9390): the texts convoy, _path, targetname, v_m3a1_halftrack_troop_desert, v_m3a1_halftrack_75mm; calls ScriptString_FromRep, ScrString_AppendInt, ScriptString_Assign, ScriptString_Release, ScriptString_ConcatText, ScriptString_FromText, ScriptString_Copy, BroLvl_oran_SpawnConvoyVehicle, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_oran_AttachHalftrackCrew; the script interface's 0x9221D0, 0x922AF0, 0x92287C, 0x922880, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_oran_SpawnConvoy_RunOnLoop_4A9390(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004A9390 push 0xFFFFFFFF
    Push(c, 0x342ABFu);  // 004A9392 push 0x342ABF
    c.eax = R32(c.fs_base);  // 004A9397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A939D push eax
    W32(c.fs_base, c.esp);  // 004A939E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x74u;  // 004A93A5 sub esp, 0x74
    Push(c, c.ebx);  // 004A93A8 push ebx
    Push(c, c.ebp);  // 004A93A9 push ebp
    Push(c, c.esi);  // 004A93AA push esi
    Push(c, c.edi);  // 004A93AB push edi
    c.ebp = 0u;  // 004A93AC xor ebp, ebp
    Push(c, c.ebp);  // 004A93AE push ebp
    c.ecx = c.esp + 0x18u;  // 004A93AF lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004A93B3 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D5D0, 0x004A93C0);  // 004A93BB call 0x0011D5D0
    Push(c, c.ebp);  // 004A93C0 push ebp
    c.ecx = c.esp + 0x1Cu;  // 004A93C1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x90u, c.ebp);  // 004A93C5 mov [esp+0x90], ebp
    CallAt(c, 0x0011D5D0, 0x004A93D1);  // 004A93CC call 0x0011D5D0
    c.ebx = 0x1u;  // 004A93D1 mov ebx, 0x01
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 004A93D6 mov byte ptr [esp+0x8C], bl
    c.ecx = c.ecx;  // 004A93DD lea ecx, [ecx]
loc_004A93E0:
    Push(c, c.ebp);  // 004A93E0 push ebp
    c.eax = c.esp + 0x24u;  // 004A93E1 lea eax, [esp+0x24]
    Push(c, 0x7FAA1Cu);  // 004A93E5 push 0x7FAA1C
    Push(c, c.eax);  // 004A93EA push eax
    CallAt(c, 0x0011A7D0, 0x004A93F0);  // 004A93EB call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004A93F0 add esp, 0x0C
    Push(c, c.eax);  // 004A93F3 push eax
    c.ecx = c.esp + 0x18u;  // 004A93F4 lea ecx, [esp+0x18]
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 004A93F8 mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D600, 0x004A9405);  // 004A9400 call 0x0011D600
    c.ecx = c.esp + 0x20u;  // 004A9405 lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 004A9409 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x004A9415);  // 004A9410 call 0x0011D640
    Push(c, 0x7FC7C0u);  // 004A9415 push 0x7FC7C0
    c.ecx = c.esp + 0x18u;  // 004A941A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A941E push ecx
    c.edx = c.esp + 0x2Cu;  // 004A941F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004A9423 push edx
    CallAt(c, 0x0011EEC0, 0x004A9429);  // 004A9424 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 004A9429 add esp, 0x0C
    Push(c, c.eax);  // 004A942C push eax
    c.ecx = c.esp + 0x1Cu;  // 004A942D lea ecx, [esp+0x1C]
    W8(c.esp + 0x90u, uint8_t(0x3u));  // 004A9431 mov byte ptr [esp+0x90], 0x03
    CallAt(c, 0x0011D600, 0x004A943E);  // 004A9439 call 0x0011D600
    c.ecx = c.esp + 0x24u;  // 004A943E lea ecx, [esp+0x24]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 004A9442 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x004A944E);  // 004A9449 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004A944E push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004A9453 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004A945C);  // 004A9457 call 0x0011EB50
    Push(c, 0x0u);  // 004A945C push 0x00
    Push(c, 0x0u);  // 004A945E push 0x00
    c.eax = c.esp + 0x24u;  // 004A9460 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004A9464 push eax
    c.ecx = c.esp + 0x24u;  // 004A9465 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004A9469 push ecx
    W8(c.esp + 0x9Cu, uint8_t(0x4u));  // 004A946A mov byte ptr [esp+0x9C], 0x04
    CallAt(c, R32(0x9221D0u), 0x004A9478);  // 004A9472 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004A9478 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 004A947B lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 004A947F mov [esp+0x10], eax
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 004A9483 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x004A948F);  // 004A948A call 0x0011D640
    if (c.ebp == 0) goto loc_004A95C0;  // 004A9491 jz 0x004A95C0
    if (c.ebp == 0x4u) goto loc_004A95C0;  // 004A949A jz 0x004A95C0
    ua = c.ebp; ub = c.ebx;
    c.xmm[0] = X86Xmm{};  // 004A94A2 xorps xmm0, xmm0
    Push(c, c.ecx);  // 004A94A5 push ecx
    c.eax = c.esp;  // 004A94A6 mov eax, esp
    if (ua == ub) {  // 004A94A8 jnz 0x004A9536
        W32(c.esp + 0x2Cu, c.esp);  // 004A94AE mov [esp+0x2C], esp
        W8(c.eax, uint8_t(0x0u));  // 004A94B2 mov byte ptr [eax], 0x00
        c.esp = c.esp - 0xCu;  // 004A94B5 sub esp, 0x0C
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004A94B8 movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 004A94BE mov eax, [esp+0x4C]
        c.edx = c.esp;  // 004A94C2 mov edx, esp
        W32(c.edx, c.eax);  // 004A94C4 mov [edx], eax
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004A94C6 movss [esp+0x50], xmm0
        c.ecx = R32(c.esp + 0x50u);  // 004A94CC mov ecx, [esp+0x50]
        W32(c.edx + 0x4u, c.ecx);  // 004A94D0 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x20u);  // 004A94D3 mov ecx, [esp+0x20]
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004A94D7 movss [esp+0x54], xmm0
        c.eax = R32(c.esp + 0x54u);  // 004A94DD mov eax, [esp+0x54]
        W32(c.edx + 0x8u, c.eax);  // 004A94E1 mov [edx+0x08], eax
        Push(c, c.ecx);  // 004A94E4 push ecx
        c.edx = c.esp + 0x74u;  // 004A94E5 lea edx, [esp+0x74]
        Push(c, c.edx);  // 004A94E9 push edx
        CallAt(c, R32(0x922AF0u), 0x004A94F0);  // 004A94EA call [0x00922AF0]
        c.edx = R32(c.eax);  // 004A94F0 mov edx, [eax]
        Push(c, c.ecx);  // 004A94F2 push ecx
        c.ecx = c.esp;  // 004A94F3 mov ecx, esp
        W32(c.ecx, c.edx);  // 004A94F5 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 004A94F7 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004A94FA mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 004A94FD mov [ecx+0x04], edx
        Push(c, c.ecx);  // 004A9500 push ecx
        W32(c.ecx + 0x8u, c.eax);  // 004A9501 mov [ecx+0x08], eax
        c.edx = c.esp + 0x34u;  // 004A9504 lea edx, [esp+0x34]
        c.ecx = c.esp;  // 004A9508 mov ecx, esp
        W32(c.esp + 0x48u, c.esp);  // 004A950A mov [esp+0x48], esp
        Push(c, c.edx);  // 004A950E push edx
        CallAt(c, 0x0011D5E0, 0x004A9514);  // 004A950F call 0x0011D5E0
        Push(c, c.ecx);  // 004A9514 push ecx
        c.ecx = c.esp;  // 004A9515 mov ecx, esp
        W32(c.esp + 0x50u, c.esp);  // 004A9517 mov [esp+0x50], esp
        Push(c, 0x7FA2C4u);  // 004A951B push 0x7FA2C4
        W8(c.esp + 0xB4u, uint8_t(0x6u));  // 004A9520 mov byte ptr [esp+0xB4], 0x06
        CallAt(c, 0x0011EB50, 0x004A952D);  // 004A9528 call 0x0011EB50
        c.eax = c.esp + 0x54u;  // 004A952D lea eax, [esp+0x54]
        goto loc_004A964B;  // 004A9531 jmp 0x004A964B
    }
    W32(c.esp + 0x30u, c.esp);  // 004A9536 mov [esp+0x30], esp
    c.esp = c.esp - 0xCu;  // 004A953A sub esp, 0x0C
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004A953D movss [esp+0x58], xmm0
    c.edx = R32(c.esp + 0x58u);  // 004A9543 mov edx, [esp+0x58]
    c.ecx = c.esp;  // 004A9547 mov ecx, esp
    W32(c.ecx, c.edx);  // 004A9549 mov [ecx], edx
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A954B mov byte ptr [eax], bl
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004A954D movss [esp+0x5C], xmm0
    c.eax = R32(c.esp + 0x5Cu);  // 004A9553 mov eax, [esp+0x5C]
    W32(c.ecx + 0x4u, c.eax);  // 004A9557 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004A955A mov eax, [esp+0x20]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004A955E movss [esp+0x60], xmm0
    c.edx = R32(c.esp + 0x60u);  // 004A9564 mov edx, [esp+0x60]
    W32(c.ecx + 0x8u, c.edx);  // 004A9568 mov [ecx+0x08], edx
    Push(c, c.eax);  // 004A956B push eax
    c.ecx = c.esp + 0x80u;  // 004A956C lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 004A9573 push ecx
    CallAt(c, R32(0x922AF0u), 0x004A957A);  // 004A9574 call [0x00922AF0]
    Push(c, c.ecx);  // 004A957A push ecx
    c.ecx = R32(c.eax);  // 004A957B mov ecx, [eax]
    c.edx = c.esp;  // 004A957D mov edx, esp
    W32(c.edx, c.ecx);  // 004A957F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A9581 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A9584 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004A9587 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 004A958A push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A958B mov [edx+0x08], eax
    c.edx = c.esp + 0x34u;  // 004A958E lea edx, [esp+0x34]
    c.ecx = c.esp;  // 004A9592 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004A9594 mov [esp+0x4C], esp
    Push(c, c.edx);  // 004A9598 push edx
    CallAt(c, 0x0011D5E0, 0x004A959E);  // 004A9599 call 0x0011D5E0
    Push(c, c.ecx);  // 004A959E push ecx
    c.ecx = c.esp;  // 004A959F mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004A95A1 mov [esp+0x4C], esp
    Push(c, 0x7FA2C4u);  // 004A95A5 push 0x7FA2C4
    W8(c.esp + 0xB4u, uint8_t(0x7u));  // 004A95AA mov byte ptr [esp+0xB4], 0x07
    CallAt(c, 0x0011EB50, 0x004A95B7);  // 004A95B2 call 0x0011EB50
    c.eax = c.esp + 0x58u;  // 004A95B7 lea eax, [esp+0x58]
    goto loc_004A964B;  // 004A95BB jmp 0x004A964B
loc_004A95C0:
    c.xmm[0] = X86Xmm{};  // 004A95C0 xorps xmm0, xmm0
    Push(c, c.ecx);  // 004A95C3 push ecx
    c.eax = c.esp;  // 004A95C4 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004A95C6 mov [esp+0x30], esp
    c.esp = c.esp - 0xCu;  // 004A95CA sub esp, 0x0C
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004A95CD movss [esp+0x64], xmm0
    c.edx = R32(c.esp + 0x64u);  // 004A95D3 mov edx, [esp+0x64]
    c.ecx = c.esp;  // 004A95D7 mov ecx, esp
    W32(c.ecx, c.edx);  // 004A95D9 mov [ecx], edx
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A95DB mov byte ptr [eax], bl
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004A95DD movss [esp+0x68], xmm0
    c.eax = R32(c.esp + 0x68u);  // 004A95E3 mov eax, [esp+0x68]
    W32(c.ecx + 0x4u, c.eax);  // 004A95E7 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004A95EA mov eax, [esp+0x20]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004A95EE movss [esp+0x6C], xmm0
    c.edx = R32(c.esp + 0x6Cu);  // 004A95F4 mov edx, [esp+0x6C]
    W32(c.ecx + 0x8u, c.edx);  // 004A95F8 mov [ecx+0x08], edx
    Push(c, c.eax);  // 004A95FB push eax
    c.ecx = c.esp + 0x8Cu;  // 004A95FC lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 004A9603 push ecx
    CallAt(c, R32(0x922AF0u), 0x004A960A);  // 004A9604 call [0x00922AF0]
    Push(c, c.ecx);  // 004A960A push ecx
    c.ecx = R32(c.eax);  // 004A960B mov ecx, [eax]
    c.edx = c.esp;  // 004A960D mov edx, esp
    W32(c.edx, c.ecx);  // 004A960F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A9611 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A9614 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004A9617 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 004A961A push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A961B mov [edx+0x08], eax
    c.edx = c.esp + 0x34u;  // 004A961E lea edx, [esp+0x34]
    c.ecx = c.esp;  // 004A9622 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004A9624 mov [esp+0x4C], esp
    Push(c, c.edx);  // 004A9628 push edx
    CallAt(c, 0x0011D5E0, 0x004A962E);  // 004A9629 call 0x0011D5E0
    Push(c, c.ecx);  // 004A962E push ecx
    c.ecx = c.esp;  // 004A962F mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004A9631 mov [esp+0x4C], esp
    Push(c, 0x7FA288u);  // 004A9635 push 0x7FA288
    W8(c.esp + 0xB4u, uint8_t(0x5u));  // 004A963A mov byte ptr [esp+0xB4], 0x05
    CallAt(c, 0x0011EB50, 0x004A9647);  // 004A9642 call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 004A9647 lea eax, [esp+0x5C]
loc_004A964B:
    Push(c, c.eax);  // 004A964B push eax
    W8(c.esp + 0xB4u, uint8_t((c.ebx & 0xFF)));  // 004A964C mov byte ptr [esp+0xB4], bl
    CallAt(c, 0x00489910, 0x004A9658);  // 004A9653 call 0x00489910
    c.esi = R32(c.eax);  // 004A9658 mov esi, [eax]
    c.esp = c.esp + 0x28u;  // 004A965A add esp, 0x28
    Push(c, c.esi);  // 004A965D push esi
    CallAt(c, 0x0011DB20, 0x004A9663);  // 004A965E call 0x0011DB20
    c.edi = c.eax;  // 004A9663 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004A9665 add esp, 0x04
    if (c.edi == 0) {  // 004A966A jnz 0x004A9671
        c.edi = 0x922E94u;  // 004A966C mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004A9671 push 0xFD2768EA
    c.ecx = c.edi;  // 004A9676 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004A967D);  // 004A9678 call 0x0011DB70
    if (c.eax == 0) {  // 004A967F jnz 0x004A968F
        Push(c, 0xFFFFFFFFu);  // 004A9681 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 004A9683 push 0xFD2768EA
        c.ecx = c.edi;  // 004A9688 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004A968F);  // 004A968A call 0x0011EA10
    }
    ua = c.ebp;
    c.ecx = R32(c.esp + 0x10u);  // 004A9691 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A9695 push ecx
    W32(c.eax, c.ecx);  // 004A9696 mov [eax], ecx
    W32(c.esp + 0x30u, c.esp);  // 004A9698 mov [esp+0x30], esp
    c.eax = c.esp;  // 004A969C mov eax, esp
    Push(c, c.ecx);  // 004A969E push ecx
    W32(c.esp + 0x34u, c.esp);  // 004A969F mov [esp+0x34], esp
    if (ua == 0) {  // 004A96A3 jnz 0x004A96B7
        W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A96A5 mov byte ptr [eax], bl
        c.eax = c.esp;  // 004A96A7 mov eax, esp
        W32(c.eax, 0x2u);  // 004A96A9 mov dword ptr [eax], 0x02
        Push(c, c.ecx);  // 004A96AF push ecx
        c.eax = c.esp;  // 004A96B0 mov eax, esp
        W8(c.eax, uint8_t(0x0u));  // 004A96B2 mov byte ptr [eax], 0x00
        goto loc_004A96E2;  // 004A96B5 jmp 0x004A96E2
    }
    if (c.ebp != 0x4u) {  // 004A96BA jz 0x004A96C0
        if (c.ebp != c.ebx) goto loc_004A96D3;  // 004A96BE jnz 0x004A96D3
    }
    W8(c.eax, uint8_t(0x0u));  // 004A96C0 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 004A96C3 mov eax, esp
    W32(c.eax, 0x0u);  // 004A96C5 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 004A96CB push ecx
    c.eax = c.esp;  // 004A96CC mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004A96CE mov byte ptr [eax], 0x00
    goto loc_004A96E2;  // 004A96D1 jmp 0x004A96E2
loc_004A96D3:
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A96D3 mov byte ptr [eax], bl
    c.eax = c.esp;  // 004A96D5 mov eax, esp
    W32(c.eax, 0x5u);  // 004A96D7 mov dword ptr [eax], 0x05
    Push(c, c.ecx);  // 004A96DD push ecx
    c.eax = c.esp;  // 004A96DE mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A96E0 mov byte ptr [eax], bl
loc_004A96E2:
    W32(c.esp + 0x38u, c.esp);  // 004A96E2 mov [esp+0x38], esp
    Push(c, c.ecx);  // 004A96E6 push ecx
    c.eax = c.esp;  // 004A96E7 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004A96E9 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 004A96ED push ecx
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A96EE mov byte ptr [eax], bl
    c.eax = c.esp;  // 004A96F0 mov eax, esp
    W32(c.eax, c.esi);  // 004A96F2 mov [eax], esi
    W32(c.esp + 0x40u, c.esp);  // 004A96F4 mov [esp+0x40], esp
    CallAt(c, 0x004A6060, 0x004A96FD);  // 004A96F8 call 0x004A6060
    c.esp = c.esp + 0x14u;  // 004A96FD add esp, 0x14
    c.edx = c.esp + 0x10u;  // 004A9700 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A9704 push edx
    Push(c, c.esi);  // 004A9705 push esi
    CallAt(c, R32(0x92287Cu), 0x004A970C);  // 004A9706 call [0x0092287C]
    Push(c, c.esi);  // 004A970C push esi
    CallAt(c, R32(0x922880u), 0x004A9713);  // 004A970D call [0x00922880]
    Push(c, 0x10u);  // 004A9713 push 0x10
    CallAt(c, R32(0x922928u), 0x004A971B);  // 004A9715 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 004A971B add esp, 0x10
    if (c.eax != 0) {  // 004A9720 jz 0x004A9737
        W32(c.eax, 0x7F4ADCu);  // 004A9722 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x48F680u);  // 004A9728 mov dword ptr [eax+0x04], 0x48F680
        W32(c.eax + 0x8u, c.esi);  // 004A972F mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 004A9732 mov byte ptr [eax+0x0C], bl
        goto loc_004A9739;  // 004A9735 jmp 0x004A9739
    }
    c.eax = 0u;  // 004A9737 xor eax, eax
loc_004A9739:
    Push(c, 0x0u);  // 004A9739 push 0x00
    Push(c, c.eax);  // 004A973B push eax
    Push(c, c.esi);  // 004A973C push esi
    Push(c, 0x0u);  // 004A973D push 0x00
    Push(c, 0x0u);  // 004A973F push 0x00
    Push(c, 0x0u);  // 004A9741 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A9749);  // 004A9743 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A9749 add esp, 0x18
    c.ebp = c.ebp + 1u;  // 004A974C inc ebp
    c.eax = 0u;  // 004A974D xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(0x5u)) ? 1u : 0u);  // 004A9752 setl al
    if (c.eax != 0) goto loc_004A93E0;  // 004A9757 jnz 0x004A93E0
    c.ecx = c.esp + 0x18u;  // 004A975D lea ecx, [esp+0x18]
    W8(c.esp + 0x8Cu, uint8_t((c.eax & 0xFF)));  // 004A9761 mov byte ptr [esp+0x8C], al
    CallAt(c, 0x0011D640, 0x004A976D);  // 004A9768 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A976D lea ecx, [esp+0x14]
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 004A9771 mov dword ptr [esp+0x8C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A9781);  // 004A977C call 0x0011D640
    c.ecx = R32(c.esp + 0x84u);  // 004A9781 mov ecx, [esp+0x84]
    c.edi = Pop(c);  // 004A9788 pop edi
    c.esi = Pop(c);  // 004A9789 pop esi
    c.ebp = Pop(c);  // 004A978A pop ebp
    W32(c.fs_base, c.ecx);  // 004A978B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A9792 pop ebx
    c.esp = c.esp + 0x80u;  // 004A9793 add esp, 0x80
    return Ret(c);  // 004A9799 ret
}

// BroLvl_oran_IntroConvoyDrones_WaitFrames_4A97A0 (004A97A0): the texts convoy1, passenger; calls ScriptString_FromText, BroLvl_oran_FindVehicleByTargetname, BroLvl_oran_AttachVehicleDrones, BroLvl_oran_RunOn_4A5ED0, Scr_WaitFrames; the script interface's 0x922928, 0x92216C, 0x922828, 0x92282C, 0x922830, 0x922A40, 0x922B20, 0x922284, 0x9227FC
void BroLvl_oran_IntroConvoyDrones_WaitFrames_4A97A0(X86Context& c) {
    c.esp = c.esp - 0x44u;  // 004A97A0 sub esp, 0x44
    Push(c, c.esi);  // 004A97A3 push esi
    Push(c, c.ecx);  // 004A97A4 push ecx
    c.ecx = c.esp;  // 004A97A5 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004A97A7 mov [esp+0x0C], esp
    Push(c, 0x7FA470u);  // 004A97AB push 0x7FA470
    CallAt(c, 0x0011EB50, 0x004A97B5);  // 004A97B0 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 004A97B5 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004A97B9 push eax
    CallAt(c, 0x0047CCC0, 0x004A97BF);  // 004A97BA call 0x0047CCC0
    LoadSS(c, 0, R32(0x83ECA0u));  // 004A97BF movss xmm0, dword ptr [0x0083ECA0]
    Push(c, 0x10u);  // 004A97C7 push 0x10
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004A97C9 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x004A97D5);  // 004A97CF call [0x00922928]
    c.esi = R32(c.esp + 0x10u);  // 004A97D5 mov esi, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 004A97D9 add esp, 0x0C
    if (c.eax != 0) {  // 004A97DE jz 0x004A97F9
        c.ecx = R32(c.esp + 0x8u);  // 004A97E0 mov ecx, [esp+0x08]
        W32(c.eax, 0x7F4A70u);  // 004A97E4 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x46C0C0u);  // 004A97EA mov dword ptr [eax+0x04], 0x46C0C0
        W32(c.eax + 0x8u, c.esi);  // 004A97F1 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 004A97F4 mov [eax+0x0C], ecx
        goto loc_004A97FB;  // 004A97F7 jmp 0x004A97FB
    }
    c.eax = 0u;  // 004A97F9 xor eax, eax
loc_004A97FB:
    Push(c, 0x0u);  // 004A97FB push 0x00
    Push(c, c.eax);  // 004A97FD push eax
    Push(c, c.esi);  // 004A97FE push esi
    Push(c, 0x0u);  // 004A97FF push 0x00
    Push(c, 0x0u);  // 004A9801 push 0x00
    Push(c, 0x0u);  // 004A9803 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A980B);  // 004A9805 call [0x0092216C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004A980B movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0xCu;  // 004A9813 add esp, 0x0C
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004A9816 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 004A981C mov eax, [esp+0x18]
    c.edx = c.esp;  // 004A9820 mov edx, esp
    W32(c.edx, c.eax);  // 004A9822 mov [edx], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004A9824 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 004A982A mov ecx, [esp+0x1C]
    W32(c.edx + 0x4u, c.ecx);  // 004A982E mov [edx+0x04], ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004A9831 movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 004A9837 mov eax, [esp+0x20]
    c.xmm[0] = X86Xmm{};  // 004A983B xorps xmm0, xmm0
    W32(c.edx + 0x8u, c.eax);  // 004A983E mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 004A9841 sub esp, 0x0C
    c.ecx = c.esp;  // 004A9844 mov ecx, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004A9846 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 004A984C mov edx, [esp+0x24]
    W32(c.ecx, c.edx);  // 004A9850 mov [ecx], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004A9852 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 004A9858 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x83F0D8u));  // 004A985C movss xmm0, dword ptr [0x0083F0D8]
    W32(c.ecx + 0x4u, c.eax);  // 004A9864 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 004A9867 push ecx
    W32(c.esp + 0x24u, c.esp);  // 004A9868 mov [esp+0x24], esp
    c.eax = c.esp;  // 004A986C mov eax, esp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A986E movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 004A9874 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 004A9878 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 004A9879 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 004A987C mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004A987E mov [esp+0x28], esp
    Push(c, 0x7FB8B4u);  // 004A9882 push 0x7FB8B4
    W32(c.eax, 0x2u);  // 004A9887 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x004A9892);  // 004A988D call 0x0011EB50
    Push(c, c.ecx);  // 004A9892 push ecx
    c.eax = c.esp;  // 004A9893 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A9895 mov byte ptr [eax], 0x01
    W32(c.esp + 0x2Cu, c.esp);  // 004A9898 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 004A989C push ecx
    c.ecx = R32(0x921D04u);  // 004A989D mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x7F8u);  // 004A98A3 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 004A98A9 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004A98AB mov [esp+0x30], esp
    Push(c, c.ecx);  // 004A98AF push ecx
    W32(c.eax, c.edx);  // 004A98B0 mov [eax], edx
    c.eax = c.esp;  // 004A98B2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004A98B4 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004A98B8 mov [eax], esi
    CallAt(c, 0x004A25D0, 0x004A98BF);  // 004A98BA call 0x004A25D0
    c.eax = R32(0x921D04u);  // 004A98BF mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 004A98C4 mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 004A98CA push 0x00
    Push(c, c.eax);  // 004A98CC push eax
    CallAt(c, R32(0x922828u), 0x004A98D3);  // 004A98CD call [0x00922828]
    c.ecx = R32(0x921D04u);  // 004A98D3 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x7F8u);  // 004A98D9 mov eax, [ecx+0x7F8]
    Push(c, 0x0u);  // 004A98DF push 0x00
    Push(c, c.eax);  // 004A98E1 push eax
    CallAt(c, R32(0x92282Cu), 0x004A98E8);  // 004A98E2 call [0x0092282C]
    c.edx = R32(0x921D04u);  // 004A98E8 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 004A98EE mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 004A98F4 push 0x00
    Push(c, c.eax);  // 004A98F6 push eax
    CallAt(c, R32(0x922830u), 0x004A98FD);  // 004A98F7 call [0x00922830]
    c.eax = R32(0x921D04u);  // 004A98FD mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x85Cu);  // 004A9902 mov eax, [eax+0x85C]
    c.esp = c.esp + 0x44u;  // 004A9908 add esp, 0x44
    Push(c, c.eax);  // 004A990B push eax
    CallAt(c, R32(0x922A40u), 0x004A9912);  // 004A990C call [0x00922A40]
    c.eax = c.esp;  // 004A9912 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004A9914 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 004A9918 push ecx
    W32(c.eax, 0x5u);  // 004A9919 mov dword ptr [eax], 0x05
    c.ecx = c.esp;  // 004A991F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004A9921 mov [esp+0x10], esp
    Push(c, 0x7FB8B4u);  // 004A9925 push 0x7FB8B4
    CallAt(c, 0x0011EB50, 0x004A992F);  // 004A992A call 0x0011EB50
    Push(c, c.ecx);  // 004A992F push ecx
    c.eax = c.esp;  // 004A9930 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A9932 mov byte ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 004A9935 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004A9939 push ecx
    c.ecx = R32(0x921D04u);  // 004A993A mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 004A9940 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 004A9946 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A9948 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004A994C push ecx
    W32(c.eax, c.edx);  // 004A994D mov [eax], edx
    c.eax = c.esp;  // 004A994F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A9951 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A9955 mov [eax], esi
    CallAt(c, 0x004A5ED0, 0x004A995C);  // 004A9957 call 0x004A5ED0
    c.eax = R32(0x921D04u);  // 004A995C mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x850u);  // 004A9961 mov eax, [eax+0x850]
    Push(c, c.eax);  // 004A9967 push eax
    CallAt(c, R32(0x922A40u), 0x004A996E);  // 004A9968 call [0x00922A40]
    c.esp = c.esp + 0x14u;  // 004A996E add esp, 0x14
    W32(c.esp + 0xCu, c.esp);  // 004A9971 mov [esp+0x0C], esp
    c.eax = c.esp;  // 004A9975 mov eax, esp
    Push(c, c.ecx);  // 004A9977 push ecx
    c.ecx = c.esp;  // 004A9978 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004A997A mov [esp+0x10], esp
    Push(c, 0x7FB8B4u);  // 004A997E push 0x7FB8B4
    W32(c.eax, 0x3u);  // 004A9983 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x004A998E);  // 004A9989 call 0x0011EB50
    Push(c, c.ecx);  // 004A998E push ecx
    c.eax = c.esp;  // 004A998F mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A9991 mov byte ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 004A9994 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004A9998 push ecx
    c.ecx = R32(0x921D04u);  // 004A9999 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 004A999F mov edx, [ecx+0x850]
    c.eax = c.esp;  // 004A99A5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A99A7 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004A99AB push ecx
    W32(c.eax, c.edx);  // 004A99AC mov [eax], edx
    c.eax = c.esp;  // 004A99AE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A99B0 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A99B4 mov [eax], esi
    CallAt(c, 0x004A5ED0, 0x004A99BB);  // 004A99B6 call 0x004A5ED0
    c.eax = R32(0x921D04u);  // 004A99BB mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x84Cu);  // 004A99C0 mov eax, [eax+0x84C]
    Push(c, c.eax);  // 004A99C6 push eax
    CallAt(c, R32(0x922A40u), 0x004A99CD);  // 004A99C7 call [0x00922A40]
    c.esp = c.esp + 0x14u;  // 004A99CD add esp, 0x14
    W32(c.esp + 0xCu, c.esp);  // 004A99D0 mov [esp+0x0C], esp
    c.eax = c.esp;  // 004A99D4 mov eax, esp
    Push(c, c.ecx);  // 004A99D6 push ecx
    c.ecx = c.esp;  // 004A99D7 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004A99D9 mov [esp+0x10], esp
    Push(c, 0x7FB8B4u);  // 004A99DD push 0x7FB8B4
    W32(c.eax, 0x1u);  // 004A99E2 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004A99ED);  // 004A99E8 call 0x0011EB50
    Push(c, c.ecx);  // 004A99ED push ecx
    c.eax = c.esp;  // 004A99EE mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A99F0 mov byte ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 004A99F3 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004A99F7 push ecx
    c.ecx = R32(0x921D04u);  // 004A99F8 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x84Cu);  // 004A99FE mov edx, [ecx+0x84C]
    c.eax = c.esp;  // 004A9A04 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A9A06 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004A9A0A push ecx
    W32(c.eax, c.edx);  // 004A9A0B mov [eax], edx
    c.eax = c.esp;  // 004A9A0D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A9A0F mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A9A13 mov [eax], esi
    CallAt(c, 0x004A5ED0, 0x004A9A1A);  // 004A9A15 call 0x004A5ED0
    c.eax = R32(0x921D04u);  // 004A9A1A mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x948u);  // 004A9A1F mov eax, [eax+0x948]
    Push(c, c.eax);  // 004A9A25 push eax
    CallAt(c, R32(0x922A40u), 0x004A9A2C);  // 004A9A26 call [0x00922A40]
    c.esp = c.esp + 0x14u;  // 004A9A2C add esp, 0x14
    W32(c.esp + 0xCu, c.esp);  // 004A9A2F mov [esp+0x0C], esp
    c.eax = c.esp;  // 004A9A33 mov eax, esp
    Push(c, c.ecx);  // 004A9A35 push ecx
    c.ecx = c.esp;  // 004A9A36 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004A9A38 mov [esp+0x10], esp
    Push(c, 0x7FB8B4u);  // 004A9A3C push 0x7FB8B4
    W32(c.eax, 0x4u);  // 004A9A41 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x004A9A4C);  // 004A9A47 call 0x0011EB50
    Push(c, c.ecx);  // 004A9A4C push ecx
    c.eax = c.esp;  // 004A9A4D mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A9A4F mov byte ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 004A9A52 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004A9A56 push ecx
    c.ecx = R32(0x921D04u);  // 004A9A57 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x948u);  // 004A9A5D mov edx, [ecx+0x948]
    c.eax = c.esp;  // 004A9A63 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A9A65 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004A9A69 push ecx
    W32(c.eax, c.edx);  // 004A9A6A mov [eax], edx
    c.eax = c.esp;  // 004A9A6C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A9A6E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A9A72 mov [eax], esi
    CallAt(c, 0x004A5ED0, 0x004A9A79);  // 004A9A74 call 0x004A5ED0
    Push(c, 0x0u);  // 004A9A79 push 0x00
    CallAt(c, 0x0011E540, 0x004A9A80);  // 004A9A7B call 0x0011E540
    c.eax = R32(0x921D04u);  // 004A9A80 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x7F8u);  // 004A9A85 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 004A9A8B push ecx
    c.edx = c.esp + 0x4Cu;  // 004A9A8C lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004A9A90 push edx
    CallAt(c, R32(0x922B20u), 0x004A9A97);  // 004A9A91 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004A9A97 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004A9A99 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A9A9C mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 004A9A9F mov [esp+0x38], ecx
    c.ecx = R32(0x921D04u);  // 004A9AA3 mov ecx, [0x00921D04]
    W32(c.esp + 0x3Cu, c.edx);  // 004A9AA9 mov [esp+0x3C], edx
    c.edx = R32(c.ecx + 0x948u);  // 004A9AAD mov edx, [ecx+0x948]
    W32(c.esp + 0x40u, c.eax);  // 004A9AB3 mov [esp+0x40], eax
    Push(c, c.edx);  // 004A9AB7 push edx
    c.eax = c.esp + 0x60u;  // 004A9AB8 lea eax, [esp+0x60]
    Push(c, c.eax);  // 004A9ABC push eax
    CallAt(c, R32(0x922B20u), 0x004A9AC3);  // 004A9ABD call [0x00922B20]
    c.ecx = R32(c.eax);  // 004A9AC3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004A9AC5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A9AC8 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 004A9ACB mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 004A9ACF movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 004A9AD5 subss xmm0, [esp+0x40]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004A9ADB movss [esp+0x4C], xmm0
    W32(c.esp + 0x38u, c.edx);  // 004A9AE1 mov [esp+0x38], edx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 004A9AE5 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 004A9AEB subss xmm0, [esp+0x44]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004A9AF1 movss [esp+0x50], xmm0
    c.xmm[0] = X86Xmm{};  // 004A9AF7 xorps xmm0, xmm0
    c.ecx = c.esp + 0x4Cu;  // 004A9AFA lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 004A9AFE push ecx
    c.edx = c.esp + 0x38u;  // 004A9AFF lea edx, [esp+0x38]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004A9B03 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004A9B09 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.eax);  // 004A9B11 mov [esp+0x40], eax
    Push(c, c.edx);  // 004A9B15 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004A9B16 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004A9B1C movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004A9B22 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922284u), 0x004A9B2E);  // 004A9B28 call [0x00922284]
    c.eax = R32(c.esp + 0x3Cu);  // 004A9B2E mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 004A9B32 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004A9B36 mov edx, [esp+0x44]
    W32(c.esp + 0x48u, c.eax);  // 004A9B3A mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 004A9B3E mov [esp+0x4C], ecx
    c.ecx = R32(0x921D04u);  // 004A9B42 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x48u;  // 004A9B48 lea eax, [esp+0x48]
    W32(c.esp + 0x50u, c.edx);  // 004A9B4C mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 004A9B50 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 004A9B56 push eax
    Push(c, c.edx);  // 004A9B57 push edx
    CallAt(c, R32(0x9227FCu), 0x004A9B5E);  // 004A9B58 call [0x009227FC]
    c.eax = R32(0x921D04u);  // 004A9B5E mov eax, [0x00921D04]
    c.esp = c.esp + 0x38u;  // 004A9B63 add esp, 0x38
    if (c.eax != 0) {  // 004A9B68 jz 0x004A9B6F
        c.eax = c.eax + 0x4u;  // 004A9B6A add eax, 0x04
        goto loc_004A9B71;  // 004A9B6D jmp 0x004A9B71
    }
    c.eax = 0u;  // 004A9B6F xor eax, eax
loc_004A9B71:
    c.esi = R32(c.eax);  // 004A9B71 mov esi, [eax]
    Push(c, 0xCu);  // 004A9B73 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A9B7B);  // 004A9B75 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A9B7B add esp, 0x04
    if (c.eax != 0) {  // 004A9B80 jz 0x004A9B94
        W32(c.eax, 0x7F5BA0u);  // 004A9B82 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x47E050u);  // 004A9B88 mov dword ptr [eax+0x04], 0x47E050
        W32(c.eax + 0x8u, c.esi);  // 004A9B8F mov [eax+0x08], esi
        goto loc_004A9B96;  // 004A9B92 jmp 0x004A9B96
    }
    c.eax = 0u;  // 004A9B94 xor eax, eax
loc_004A9B96:
    Push(c, 0x0u);  // 004A9B96 push 0x00
    Push(c, c.eax);  // 004A9B98 push eax
    Push(c, c.esi);  // 004A9B99 push esi
    Push(c, 0x0u);  // 004A9B9A push 0x00
    Push(c, 0x0u);  // 004A9B9C push 0x00
    Push(c, 0x0u);  // 004A9B9E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A9BA6);  // 004A9BA0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A9BA6 add esp, 0x18
    c.esi = Pop(c);  // 004A9BA9 pop esi
    c.esp = c.esp + 0x44u;  // 004A9BAA add esp, 0x44
    return Ret(c);  // 004A9BAD ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0046DED0) { decomp::BroLvl_oran_Event4HangarDoors_WaitTill_46DED0(ctx); }
DECOMP_FUNC(0046E320) { decomp::BroLvl_oran_Event4Supply_WaitTill_46E320(ctx); }
DECOMP_FUNC(00477A40) { decomp::BroLvl_oran_Event3MgOffice_WaitNotifyLoop_477A40(ctx); }
DECOMP_FUNC(00480F10) { decomp::BroLvl_oran_Event4ConvoyLeaveHangarFlak_WaitTillLoop_480F10(ctx); }
DECOMP_FUNC(00481520) { decomp::BroLvl_oran_FlakGunners_WaitTill_481520(ctx); }
DECOMP_FUNC(0049B98A) { decomp::BroLvl_oran_Event3OfficeSecond_WaitLoop_49B98A(ctx); }
DECOMP_FUNC(004A9390) { decomp::BroLvl_oran_SpawnConvoy_RunOnLoop_4A9390(ctx); }
DECOMP_FUNC(004A97A0) { decomp::BroLvl_oran_IntroConvoyDrones_WaitFrames_4A97A0(ctx); }
