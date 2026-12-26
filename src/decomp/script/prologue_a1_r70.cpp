// script / PROLOGUE mission section, agent 1 round 70: prologue level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_Event3HilltopShermans (00442B60): the texts targetname, event3_sheman2_top_path1, ShermanTank, event3_hilltop_sherman1, v_sherman, no_turret, event3_sheman1_top_targets1, event3_sheman2_top_path2, event3_hilltop_sherman2, event3_sheman2_top_targets1, event3_sheman3_top_path1, event3_hilltop_sherman3, event3_sheman3_top_targets1; calls ScriptString_FromText, ScriptString_Release, ScrField_vehicletype, ScriptString_SetText, Scr_StartThread_ent_str_PROLOGUE, Scr_GetArgStrings, PtrVector_Assign_PROLOGUE_45C270, BroLvl_prologue_AddToKeyArray, Scr_Free; the script interface's 0x9221D0, 0x9222FC, 0x922B94, 0x92287C, 0x922928, 0x92216C; an SEH frame
void BroLvl_prologue_Event3HilltopShermans(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00442B60 push 0xFFFFFFFF
    Push(c, 0x33CC25u);  // 00442B62 push 0x33CC25
    c.eax = R32(c.fs_base);  // 00442B67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00442B6D push eax
    W32(c.fs_base, c.esp);  // 00442B6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00442B75 sub esp, 0x3C
    Push(c, c.ebx);  // 00442B78 push ebx
    c.ebx = 0u;  // 00442B79 xor ebx, ebx
    Push(c, c.esi);  // 00442B7B push esi
    W32(c.esp + 0x20u, c.ebx);  // 00442B7C mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00442B80 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00442B84 mov [esp+0x28], ebx
    Push(c, 0x82DDA8u);  // 00442B88 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00442B8D lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 00442B91 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x00442B9A);  // 00442B95 call 0x0011EB50
    Push(c, 0x7F793Cu);  // 00442B9A push 0x7F793C
    c.ecx = c.esp + 0xCu;  // 00442B9F lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00442BA3 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011EB50, 0x00442BAD);  // 00442BA8 call 0x0011EB50
    Push(c, c.ebx);  // 00442BAD push ebx
    Push(c, c.ebx);  // 00442BAE push ebx
    c.eax = c.esp + 0x14u;  // 00442BAF lea eax, [esp+0x14]
    Push(c, c.eax);  // 00442BB3 push eax
    c.ecx = c.esp + 0x14u;  // 00442BB4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00442BB8 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 00442BB9 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221D0u), 0x00442BC4);  // 00442BBE call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00442BC4 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00442BC7 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.eax);  // 00442BCB mov [esp+0x14], eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00442BCF mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x00442BD9);  // 00442BD4 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00442BD9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00442BDD mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00442BE6);  // 00442BE1 call 0x0011D640
    Push(c, 0x7F7930u);  // 00442BE6 push 0x7F7930
    c.ecx = c.esp + 0x14u;  // 00442BEB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00442BF4);  // 00442BEF call 0x0011EB50
    Push(c, 0x7F7918u);  // 00442BF4 push 0x7F7918
    c.ecx = c.esp + 0xCu;  // 00442BF9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00442BFD mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011EB50, 0x00442C07);  // 00442C02 call 0x0011EB50
    Push(c, 0x7F790Cu);  // 00442C07 push 0x7F790C
    c.ecx = c.esp + 0x10u;  // 00442C0C lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 00442C10 mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x00442C1A);  // 00442C15 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00442C1A xorps xmm0, xmm0
    Push(c, c.ebx);  // 00442C1D push ebx
    c.edx = c.esp + 0x30u;  // 00442C1E lea edx, [esp+0x30]
    Push(c, c.edx);  // 00442C22 push edx
    c.eax = c.esp + 0x40u;  // 00442C23 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00442C27 push eax
    c.ecx = c.esp + 0x1Cu;  // 00442C28 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00442C2C push ecx
    c.edx = c.esp + 0x18u;  // 00442C2D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00442C31 push edx
    c.eax = c.esp + 0x20u;  // 00442C32 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00442C36 push eax
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 00442C37 mov byte ptr [esp+0x64], 0x05
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00442C3C movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00442C42 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00442C48 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00442C4E movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00442C54 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00442C5A movss [esp+0x58], xmm0
    CallAt(c, R32(0x9222FCu), 0x00442C66);  // 00442C60 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00442C66 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00442C69 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00442C6D mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00442C6F mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x00442C79);  // 00442C74 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00442C79 lea ecx, [esp+0x08]
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 00442C7D mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011D640, 0x00442C87);  // 00442C82 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00442C87 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00442C8B mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00442C94);  // 00442C8F call 0x0011D640
    Push(c, 0x7F7930u);  // 00442C94 push 0x7F7930
    Push(c, c.ecx);  // 00442C99 push ecx
    W32(c.esp + 0x18u, c.esp);  // 00442C9A mov [esp+0x18], esp
    c.eax = c.esp;  // 00442C9E mov eax, esp
    W32(c.eax, c.esi);  // 00442CA0 mov [eax], esi
    CallAt(c, 0x0018EC80, 0x00442CA7);  // 00442CA2 call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 00442CA7 add esp, 0x04
    c.ecx = c.eax;  // 00442CAA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00442CB1);  // 00442CAC call 0x0011DD20
    Push(c, 0xBB8u);  // 00442CB1 push 0xBB8
    Push(c, c.esi);  // 00442CB6 push esi
    CallAt(c, R32(0x922B94u), 0x00442CBD);  // 00442CB7 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00442CBD add esp, 0x08
    Push(c, 0x7F7820u);  // 00442CC0 push 0x7F7820
    c.ecx = c.esp + 0x14u;  // 00442CC5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00442CCE);  // 00442CC9 call 0x0011EB50
    Push(c, c.eax);  // 00442CCE push eax
    Push(c, c.ecx);  // 00442CCF push ecx
    c.eax = c.esp;  // 00442CD0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00442CD2 mov [esp+0x14], esp
    Push(c, 0x1673C0u);  // 00442CD6 push 0x1673C0
    Push(c, c.ebx);  // 00442CDB push ebx
    Push(c, c.ebx);  // 00442CDC push ebx
    Push(c, c.ebx);  // 00442CDD push ebx
    Push(c, c.ebx);  // 00442CDE push ebx
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 00442CDF mov byte ptr [esp+0x68], 0x06
    W32(c.eax, c.esi);  // 00442CE4 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00442CEB);  // 00442CE6 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00442CEB add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00442CEE lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00442CF2 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00442CFB);  // 00442CF6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00442CFB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00442CFF push ecx
    Push(c, c.esi);  // 00442D00 push esi
    CallAt(c, R32(0x92287Cu), 0x00442D07);  // 00442D01 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 00442D07 add esp, 0x08
    Push(c, 0x7F78F0u);  // 00442D0A push 0x7F78F0
    c.ecx = c.esp + 0x14u;  // 00442D0F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00442D18);  // 00442D13 call 0x0011EB50
    Push(c, c.ebx);  // 00442D18 push ebx
    c.edx = c.esp + 0x24u;  // 00442D19 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00442D1D push edx
    c.eax = 0xD786B4Cu;  // 00442D1E mov eax, 0xD786B4C
    Push(c, c.eax);  // 00442D23 push eax
    c.eax = c.esp + 0x1Cu;  // 00442D24 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00442D28 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 00442D29 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011F5D0, 0x00442D33);  // 00442D2E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00442D33 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00442D36 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00442D3A mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00442D43);  // 00442D3E call 0x0011D640
    c.esp = c.esp - 0xCu;  // 00442D43 sub esp, 0x0C
    c.ecx = c.esp;  // 00442D46 mov ecx, esp
    c.edx = c.esp + 0x2Cu;  // 00442D48 lea edx, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.esp);  // 00442D4C mov [esp+0x1C], esp
    Push(c, c.edx);  // 00442D50 push edx
    W32(c.ecx, c.ebx);  // 00442D51 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00442D53 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00442D56 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00442D5E);  // 00442D59 call 0x0045C270
    Push(c, c.ecx);  // 00442D5E push ecx
    c.eax = c.esp;  // 00442D5F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00442D61 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00442D65 mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x00442D6C);  // 00442D67 call 0x0043FBD0
    LoadSS(c, 0, R32(0x83EF10u));  // 00442D6C movss xmm0, dword ptr [0x0083EF10]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00442D74 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EEF8u));  // 00442D7A movss xmm0, dword ptr [0x0083EEF8]
    Push(c, 0x14u);  // 00442D82 push 0x14
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00442D84 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x00442D90);  // 00442D8A call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00442D90 add esp, 0x14
    if (c.eax != c.ebx) {  // 00442D95 jz 0x00442DB7
        c.ecx = R32(c.esp + 0x10u);  // 00442D97 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0xCu);  // 00442D9B mov edx, [esp+0x0C]
        W32(c.eax, 0x7F4A64u);  // 00442D9F mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 00442DA5 mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00442DAC mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00442DAF mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00442DB2 mov [eax+0x10], edx
        goto loc_00442DB9;  // 00442DB5 jmp 0x00442DB9
    }
    c.eax = 0u;  // 00442DB7 xor eax, eax
loc_00442DB9:
    Push(c, c.ebx);  // 00442DB9 push ebx
    Push(c, c.eax);  // 00442DBA push eax
    Push(c, c.esi);  // 00442DBB push esi
    Push(c, c.ebx);  // 00442DBC push ebx
    Push(c, c.ebx);  // 00442DBD push ebx
    Push(c, c.ebx);  // 00442DBE push ebx
    CallAt(c, R32(0x92216Cu), 0x00442DC5);  // 00442DBF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00442DC5 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00442DC8 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00442DCD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00442DD6);  // 00442DD1 call 0x0011EB50
    Push(c, 0x7F78D4u);  // 00442DD6 push 0x7F78D4
    c.ecx = c.esp + 0x14u;  // 00442DDB lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00442DDF mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011EB50, 0x00442DE9);  // 00442DE4 call 0x0011EB50
    Push(c, c.ebx);  // 00442DE9 push ebx
    Push(c, c.ebx);  // 00442DEA push ebx
    c.eax = c.esp + 0x14u;  // 00442DEB lea eax, [esp+0x14]
    Push(c, c.eax);  // 00442DEF push eax
    c.ecx = c.esp + 0x1Cu;  // 00442DF0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00442DF4 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 00442DF5 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x9221D0u), 0x00442E00);  // 00442DFA call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00442E00 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00442E03 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00442E07 mov [esp+0x18], eax
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 00442E0B mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x00442E15);  // 00442E10 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00442E15 lea ecx, [esp+0x0C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00442E19 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00442E22);  // 00442E1D call 0x0011D640
    Push(c, 0x7F7930u);  // 00442E22 push 0x7F7930
    c.ecx = c.esp + 0xCu;  // 00442E27 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00442E30);  // 00442E2B call 0x0011EB50
    Push(c, 0x7F78BCu);  // 00442E30 push 0x7F78BC
    c.ecx = c.esp + 0x10u;  // 00442E35 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 00442E39 mov byte ptr [esp+0x50], 0x0A
    CallAt(c, 0x0011EB50, 0x00442E43);  // 00442E3E call 0x0011EB50
    Push(c, 0x7F790Cu);  // 00442E43 push 0x7F790C
    c.ecx = c.esp + 0x14u;  // 00442E48 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 00442E4C mov byte ptr [esp+0x50], 0x0B
    CallAt(c, 0x0011EB50, 0x00442E56);  // 00442E51 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00442E56 xorps xmm0, xmm0
    Push(c, c.ebx);  // 00442E59 push ebx
    c.edx = c.esp + 0x3Cu;  // 00442E5A lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00442E5E push edx
    c.eax = c.esp + 0x34u;  // 00442E5F lea eax, [esp+0x34]
    Push(c, c.eax);  // 00442E63 push eax
    c.ecx = c.esp + 0x14u;  // 00442E64 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00442E68 push ecx
    c.edx = c.esp + 0x1Cu;  // 00442E69 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00442E6D push edx
    c.eax = c.esp + 0x24u;  // 00442E6E lea eax, [esp+0x24]
    Push(c, c.eax);  // 00442E72 push eax
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 00442E73 mov byte ptr [esp+0x64], 0x0C
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00442E78 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00442E7E movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00442E84 movss [esp+0x58], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00442E8A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00442E90 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00442E96 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222FCu), 0x00442EA2);  // 00442E9C call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00442EA2 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00442EA5 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00442EA9 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0xBu));  // 00442EAB mov byte ptr [esp+0x4C], 0x0B
    CallAt(c, 0x0011D640, 0x00442EB5);  // 00442EB0 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00442EB5 lea ecx, [esp+0x0C]
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 00442EB9 mov byte ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011D640, 0x00442EC3);  // 00442EBE call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00442EC3 lea ecx, [esp+0x08]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00442EC7 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00442ED0);  // 00442ECB call 0x0011D640
    Push(c, 0x7F7930u);  // 00442ED0 push 0x7F7930
    Push(c, c.ecx);  // 00442ED5 push ecx
    W32(c.esp + 0x18u, c.esp);  // 00442ED6 mov [esp+0x18], esp
    c.eax = c.esp;  // 00442EDA mov eax, esp
    W32(c.eax, c.esi);  // 00442EDC mov [eax], esi
    CallAt(c, 0x0018EC80, 0x00442EE3);  // 00442EDE call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 00442EE3 add esp, 0x04
    c.ecx = c.eax;  // 00442EE6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00442EED);  // 00442EE8 call 0x0011DD20
    Push(c, 0xBB8u);  // 00442EED push 0xBB8
    Push(c, c.esi);  // 00442EF2 push esi
    CallAt(c, R32(0x922B94u), 0x00442EF9);  // 00442EF3 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00442EF9 add esp, 0x08
    Push(c, 0x7F7820u);  // 00442EFC push 0x7F7820
    c.ecx = c.esp + 0x14u;  // 00442F01 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00442F0A);  // 00442F05 call 0x0011EB50
    Push(c, c.eax);  // 00442F0A push eax
    Push(c, c.ecx);  // 00442F0B push ecx
    c.eax = c.esp;  // 00442F0C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00442F0E mov [esp+0x14], esp
    Push(c, 0x1673C0u);  // 00442F12 push 0x1673C0
    Push(c, c.ebx);  // 00442F17 push ebx
    Push(c, c.ebx);  // 00442F18 push ebx
    Push(c, c.ebx);  // 00442F19 push ebx
    Push(c, c.ebx);  // 00442F1A push ebx
    W8(c.esp + 0x68u, uint8_t(0xDu));  // 00442F1B mov byte ptr [esp+0x68], 0x0D
    W32(c.eax, c.esi);  // 00442F20 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00442F27);  // 00442F22 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00442F27 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00442F2A lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00442F2E mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00442F37);  // 00442F32 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00442F37 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00442F3B push ecx
    Push(c, c.esi);  // 00442F3C push esi
    CallAt(c, R32(0x92287Cu), 0x00442F43);  // 00442F3D call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 00442F43 add esp, 0x08
    Push(c, 0x7F78A0u);  // 00442F46 push 0x7F78A0
    c.ecx = c.esp + 0x14u;  // 00442F4B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00442F54);  // 00442F4F call 0x0011EB50
    Push(c, c.ebx);  // 00442F54 push ebx
    c.edx = c.esp + 0x24u;  // 00442F55 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00442F59 push edx
    c.eax = 0xD786B4Cu;  // 00442F5A mov eax, 0xD786B4C
    Push(c, c.eax);  // 00442F5F push eax
    c.eax = c.esp + 0x1Cu;  // 00442F60 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00442F64 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xEu));  // 00442F65 mov byte ptr [esp+0x5C], 0x0E
    CallAt(c, 0x0011F5D0, 0x00442F6F);  // 00442F6A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00442F6F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00442F72 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00442F76 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00442F7F);  // 00442F7A call 0x0011D640
    c.esp = c.esp - 0xCu;  // 00442F7F sub esp, 0x0C
    c.ecx = c.esp;  // 00442F82 mov ecx, esp
    c.edx = c.esp + 0x2Cu;  // 00442F84 lea edx, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.esp);  // 00442F88 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00442F8C push edx
    W32(c.ecx, c.ebx);  // 00442F8D mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00442F8F mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00442F92 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00442F9A);  // 00442F95 call 0x0045C270
    Push(c, c.ecx);  // 00442F9A push ecx
    c.eax = c.esp;  // 00442F9B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00442F9D mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00442FA1 mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x00442FA8);  // 00442FA3 call 0x0043FBD0
    LoadSS(c, 0, R32(0x83EF10u));  // 00442FA8 movss xmm0, dword ptr [0x0083EF10]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00442FB0 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EEF8u));  // 00442FB6 movss xmm0, dword ptr [0x0083EEF8]
    Push(c, 0x14u);  // 00442FBE push 0x14
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00442FC0 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x00442FCC);  // 00442FC6 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00442FCC add esp, 0x14
    if (c.eax != c.ebx) {  // 00442FD1 jz 0x00442FF3
        c.ecx = R32(c.esp + 0x10u);  // 00442FD3 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0xCu);  // 00442FD7 mov edx, [esp+0x0C]
        W32(c.eax, 0x7F4A64u);  // 00442FDB mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 00442FE1 mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00442FE8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00442FEB mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00442FEE mov [eax+0x10], edx
        goto loc_00442FF5;  // 00442FF1 jmp 0x00442FF5
    }
    c.eax = 0u;  // 00442FF3 xor eax, eax
loc_00442FF5:
    Push(c, c.ebx);  // 00442FF5 push ebx
    Push(c, c.eax);  // 00442FF6 push eax
    Push(c, c.esi);  // 00442FF7 push esi
    Push(c, c.ebx);  // 00442FF8 push ebx
    Push(c, c.ebx);  // 00442FF9 push ebx
    Push(c, c.ebx);  // 00442FFA push ebx
    CallAt(c, R32(0x92216Cu), 0x00443001);  // 00442FFB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00443001 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00443004 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00443009 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00443012);  // 0044300D call 0x0011EB50
    Push(c, 0x7F7884u);  // 00443012 push 0x7F7884
    c.ecx = c.esp + 0x14u;  // 00443017 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0xFu));  // 0044301B mov byte ptr [esp+0x50], 0x0F
    CallAt(c, 0x0011EB50, 0x00443025);  // 00443020 call 0x0011EB50
    Push(c, c.ebx);  // 00443025 push ebx
    Push(c, c.ebx);  // 00443026 push ebx
    c.eax = c.esp + 0x14u;  // 00443027 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0044302B push eax
    c.ecx = c.esp + 0x1Cu;  // 0044302C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00443030 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x10u));  // 00443031 mov byte ptr [esp+0x5C], 0x10
    CallAt(c, R32(0x9221D0u), 0x0044303C);  // 00443036 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0044303C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0044303F lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 00443043 mov [esp+0x1C], eax
    W8(c.esp + 0x4Cu, uint8_t(0xFu));  // 00443047 mov byte ptr [esp+0x4C], 0x0F
    CallAt(c, 0x0011D640, 0x00443051);  // 0044304C call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00443051 lea ecx, [esp+0x0C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00443055 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0044305E);  // 00443059 call 0x0011D640
    Push(c, 0x7F7930u);  // 0044305E push 0x7F7930
    c.ecx = c.esp + 0xCu;  // 00443063 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0044306C);  // 00443067 call 0x0011EB50
    Push(c, 0x7F786Cu);  // 0044306C push 0x7F786C
    c.ecx = c.esp + 0x10u;  // 00443071 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x11u));  // 00443075 mov byte ptr [esp+0x50], 0x11
    CallAt(c, 0x0011EB50, 0x0044307F);  // 0044307A call 0x0011EB50
    Push(c, 0x7F790Cu);  // 0044307F push 0x7F790C
    c.ecx = c.esp + 0x14u;  // 00443084 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x12u));  // 00443088 mov byte ptr [esp+0x50], 0x12
    CallAt(c, 0x0011EB50, 0x00443092);  // 0044308D call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00443092 xorps xmm0, xmm0
    Push(c, c.ebx);  // 00443095 push ebx
    c.edx = c.esp + 0x3Cu;  // 00443096 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0044309A push edx
    c.eax = c.esp + 0x34u;  // 0044309B lea eax, [esp+0x34]
    Push(c, c.eax);  // 0044309F push eax
    c.ecx = c.esp + 0x14u;  // 004430A0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004430A4 push ecx
    c.edx = c.esp + 0x1Cu;  // 004430A5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004430A9 push edx
    c.eax = c.esp + 0x24u;  // 004430AA lea eax, [esp+0x24]
    Push(c, c.eax);  // 004430AE push eax
    W8(c.esp + 0x64u, uint8_t(0x13u));  // 004430AF mov byte ptr [esp+0x64], 0x13
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004430B4 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004430BA movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004430C0 movss [esp+0x58], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004430C6 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004430CC movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004430D2 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222FCu), 0x004430DE);  // 004430D8 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 004430DE add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 004430E1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004430E5 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0x12u));  // 004430E7 mov byte ptr [esp+0x4C], 0x12
    CallAt(c, 0x0011D640, 0x004430F1);  // 004430EC call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004430F1 lea ecx, [esp+0x0C]
    W8(c.esp + 0x4Cu, uint8_t(0x11u));  // 004430F5 mov byte ptr [esp+0x4C], 0x11
    CallAt(c, 0x0011D640, 0x004430FF);  // 004430FA call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004430FF lea ecx, [esp+0x08]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00443103 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0044310C);  // 00443107 call 0x0011D640
    Push(c, 0x7F7930u);  // 0044310C push 0x7F7930
    Push(c, c.ecx);  // 00443111 push ecx
    W32(c.esp + 0x18u, c.esp);  // 00443112 mov [esp+0x18], esp
    c.eax = c.esp;  // 00443116 mov eax, esp
    W32(c.eax, c.esi);  // 00443118 mov [eax], esi
    CallAt(c, 0x0018EC80, 0x0044311F);  // 0044311A call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 0044311F add esp, 0x04
    c.ecx = c.eax;  // 00443122 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00443129);  // 00443124 call 0x0011DD20
    Push(c, 0x2710u);  // 00443129 push 0x2710
    Push(c, c.esi);  // 0044312E push esi
    CallAt(c, R32(0x922B94u), 0x00443135);  // 0044312F call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00443135 add esp, 0x08
    Push(c, 0x7F7820u);  // 00443138 push 0x7F7820
    c.ecx = c.esp + 0x14u;  // 0044313D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00443146);  // 00443141 call 0x0011EB50
    Push(c, c.eax);  // 00443146 push eax
    Push(c, c.ecx);  // 00443147 push ecx
    c.eax = c.esp;  // 00443148 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0044314A mov [esp+0x14], esp
    Push(c, 0x1673C0u);  // 0044314E push 0x1673C0
    Push(c, c.ebx);  // 00443153 push ebx
    Push(c, c.ebx);  // 00443154 push ebx
    Push(c, c.ebx);  // 00443155 push ebx
    Push(c, c.ebx);  // 00443156 push ebx
    W8(c.esp + 0x68u, uint8_t(0x14u));  // 00443157 mov byte ptr [esp+0x68], 0x14
    W32(c.eax, c.esi);  // 0044315C mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00443163);  // 0044315E call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00443163 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00443166 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0044316A mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00443173);  // 0044316E call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00443173 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00443177 push ecx
    Push(c, c.esi);  // 00443178 push esi
    CallAt(c, R32(0x92287Cu), 0x0044317F);  // 00443179 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 0044317F add esp, 0x08
    Push(c, 0x7F7850u);  // 00443182 push 0x7F7850
    c.ecx = c.esp + 0x14u;  // 00443187 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00443190);  // 0044318B call 0x0011EB50
    Push(c, c.ebx);  // 00443190 push ebx
    c.edx = c.esp + 0x24u;  // 00443191 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00443195 push edx
    c.eax = 0xD786B4Cu;  // 00443196 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044319B push eax
    c.eax = c.esp + 0x1Cu;  // 0044319C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004431A0 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x15u));  // 004431A1 mov byte ptr [esp+0x5C], 0x15
    CallAt(c, 0x0011F5D0, 0x004431AB);  // 004431A6 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004431AB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004431AE lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004431B2 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004431BB);  // 004431B6 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 004431BB sub esp, 0x0C
    c.ecx = c.esp;  // 004431BE mov ecx, esp
    c.edx = c.esp + 0x2Cu;  // 004431C0 lea edx, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.esp);  // 004431C4 mov [esp+0x1C], esp
    Push(c, c.edx);  // 004431C8 push edx
    W32(c.ecx, c.ebx);  // 004431C9 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004431CB mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004431CE mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004431D6);  // 004431D1 call 0x0045C270
    Push(c, c.ecx);  // 004431D6 push ecx
    c.eax = c.esp;  // 004431D7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004431D9 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004431DD mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x004431E4);  // 004431DF call 0x0043FBD0
    LoadSS(c, 0, R32(0x83EF10u));  // 004431E4 movss xmm0, dword ptr [0x0083EF10]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004431EC movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EEF8u));  // 004431F2 movss xmm0, dword ptr [0x0083EEF8]
    Push(c, 0x14u);  // 004431FA push 0x14
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004431FC movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x00443208);  // 00443202 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00443208 add esp, 0x14
    if (c.eax != c.ebx) {  // 0044320D jz 0x0044322F
        c.ecx = R32(c.esp + 0x10u);  // 0044320F mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0xCu);  // 00443213 mov edx, [esp+0x0C]
        W32(c.eax, 0x7F4A64u);  // 00443217 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 0044321D mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00443224 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00443227 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 0044322A mov [eax+0x10], edx
        goto loc_00443231;  // 0044322D jmp 0x00443231
    }
    c.eax = 0u;  // 0044322F xor eax, eax
loc_00443231:
    Push(c, c.ebx);  // 00443231 push ebx
    Push(c, c.eax);  // 00443232 push eax
    Push(c, c.esi);  // 00443233 push esi
    Push(c, c.ebx);  // 00443234 push ebx
    Push(c, c.ebx);  // 00443235 push ebx
    Push(c, c.ebx);  // 00443236 push ebx
    CallAt(c, R32(0x92216Cu), 0x0044323D);  // 00443237 call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 0044323D mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00443241 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00443246 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 0044324E jz 0x00443259
        Push(c, c.eax);  // 00443250 push eax
        CallAt(c, 0x002F5E10, 0x00443256);  // 00443251 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00443256 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 00443259 mov ecx, [esp+0x44]
    c.esi = Pop(c);  // 0044325D pop esi
    W32(c.fs_base, c.ecx);  // 0044325E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00443265 pop ebx
    c.esp = c.esp + 0x48u;  // 00443266 add esp, 0x48
    return Ret(c);  // 00443269 ret
}

}  // namespace
}  // namespace decomp

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// LevelScript_prologue_AnimHandles_generic_human (0041B020): the animation handle for a hash (a search tree of compares)
static void LevelScript_prologue_AnimHandles_generic_human(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.eax <= 0x6E0099E9u) {  // 0041B025 jnbe 0x0041B351
        if (c.eax != 0x6E0099E9u) {  // 0041B02B jz 0x0041B336
            if (c.eax <= 0x42E56607u) {  // 0041B036 jnbe 0x0041B1C9
                if (c.eax != 0x42E56607u) {  // 0041B03C jz 0x0041B1AF
                    if (c.eax <= 0x13A1C784u) {  // 0041B047 jnbe 0x0041B11F
                        if (c.eax != 0x13A1C784u) {  // 0041B04D jz 0x0041B104
                            if (c.eax <= 0xC7B4F47u) {  // 0041B058 jnbe 0x0041B0BD
                                if (c.eax != 0xC7B4F47u) {  // 0041B05A jz 0x0041B0A3
                                    if (c.eax != 0x75EB9D4u) {  // 0041B061 jz 0x0041B088
                                        if (c.eax != 0xA7B20FCu) goto loc_0041B632;  // 0041B068 jnz 0x0041B632
                                        if (c.ecx != 0) {  // 0041B070 jz 0x0041B07F
                                            c.eax = R32(0x8C5AA0u);  // 0041B072 mov eax, [0x008C5AA0]
                                            W32(c.ecx, c.eax);  // 0041B077 mov [ecx], eax
                                            c.eax = R32(0x8C5AA0u);  // 0041B079 mov eax, [0x008C5AA0]
                                            return Ret(c);  // 0041B07E ret
                                        }
                                        W32(0x8C5AA0u, c.edx);  // 0041B07F mov [0x008C5AA0], edx
                                        c.eax = c.edx;  // 0041B085 mov eax, edx
                                        return Ret(c);  // 0041B087 ret
                                    }
                                    if (c.ecx != 0) {  // 0041B08A jz 0x0041B09A
                                        c.edx = R32(0x8C5A64u);  // 0041B08C mov edx, [0x008C5A64]
                                        W32(c.ecx, c.edx);  // 0041B092 mov [ecx], edx
                                        c.eax = R32(0x8C5A64u);  // 0041B094 mov eax, [0x008C5A64]
                                        return Ret(c);  // 0041B099 ret
                                    }
                                    W32(0x8C5A64u, c.edx);  // 0041B09A mov [0x008C5A64], edx
                                    c.eax = c.edx;  // 0041B0A0 mov eax, edx
                                    return Ret(c);  // 0041B0A2 ret
                                }
                                if (c.ecx != 0) {  // 0041B0A5 jz 0x0041B0B4
                                    c.eax = R32(0x8C5A58u);  // 0041B0A7 mov eax, [0x008C5A58]
                                    W32(c.ecx, c.eax);  // 0041B0AC mov [ecx], eax
                                    c.eax = R32(0x8C5A58u);  // 0041B0AE mov eax, [0x008C5A58]
                                    return Ret(c);  // 0041B0B3 ret
                                }
                                W32(0x8C5A58u, c.edx);  // 0041B0B4 mov [0x008C5A58], edx
                                c.eax = c.edx;  // 0041B0BA mov eax, edx
                                return Ret(c);  // 0041B0BC ret
                            }
                            if (c.eax != 0x11466966u) {  // 0041B0C2 jz 0x0041B0EA
                                if (c.eax != 0x1379BE13u) goto loc_0041B632;  // 0041B0C9 jnz 0x0041B632
                                if (c.ecx != 0) {  // 0041B0D1 jz 0x0041B0E1
                                    c.edx = R32(0x8C5A94u);  // 0041B0D3 mov edx, [0x008C5A94]
                                    W32(c.ecx, c.edx);  // 0041B0D9 mov [ecx], edx
                                    c.eax = R32(0x8C5A94u);  // 0041B0DB mov eax, [0x008C5A94]
                                    return Ret(c);  // 0041B0E0 ret
                                }
                                W32(0x8C5A94u, c.edx);  // 0041B0E1 mov [0x008C5A94], edx
                                c.eax = c.edx;  // 0041B0E7 mov eax, edx
                                return Ret(c);  // 0041B0E9 ret
                            }
                            if (c.ecx != 0) {  // 0041B0EC jz 0x0041B0FB
                                c.eax = R32(0x8C58E4u);  // 0041B0EE mov eax, [0x008C58E4]
                                W32(c.ecx, c.eax);  // 0041B0F3 mov [ecx], eax
                                c.eax = R32(0x8C58E4u);  // 0041B0F5 mov eax, [0x008C58E4]
                                return Ret(c);  // 0041B0FA ret
                            }
                            W32(0x8C58E4u, c.edx);  // 0041B0FB mov [0x008C58E4], edx
                            c.eax = c.edx;  // 0041B101 mov eax, edx
                            return Ret(c);  // 0041B103 ret
                        }
                        if (c.ecx != 0) {  // 0041B106 jz 0x0041B116
                            c.edx = R32(0x8C5A34u);  // 0041B108 mov edx, [0x008C5A34]
                            W32(c.ecx, c.edx);  // 0041B10E mov [ecx], edx
                            c.eax = R32(0x8C5A34u);  // 0041B110 mov eax, [0x008C5A34]
                            return Ret(c);  // 0041B115 ret
                        }
                        W32(0x8C5A34u, c.edx);  // 0041B116 mov [0x008C5A34], edx
                        c.eax = c.edx;  // 0041B11C mov eax, edx
                        return Ret(c);  // 0041B11E ret
                    }
                    if (c.eax <= 0x2F3544BFu) {  // 0041B124 jnbe 0x0041B189
                        if (c.eax != 0x2F3544BFu) {  // 0041B126 jz 0x0041B16F
                            if (c.eax != 0x13A1C785u) {  // 0041B12D jz 0x0041B154
                                if (c.eax != 0x28C077A5u) goto loc_0041B632;  // 0041B134 jnz 0x0041B632
                                if (c.ecx != 0) {  // 0041B13C jz 0x0041B14B
                                    c.eax = R32(0x8C59F8u);  // 0041B13E mov eax, [0x008C59F8]
                                    W32(c.ecx, c.eax);  // 0041B143 mov [ecx], eax
                                    c.eax = R32(0x8C59F8u);  // 0041B145 mov eax, [0x008C59F8]
                                    return Ret(c);  // 0041B14A ret
                                }
                                W32(0x8C59F8u, c.edx);  // 0041B14B mov [0x008C59F8], edx
                                c.eax = c.edx;  // 0041B151 mov eax, edx
                                return Ret(c);  // 0041B153 ret
                            }
                            if (c.ecx != 0) {  // 0041B156 jz 0x0041B166
                                c.edx = R32(0x8C5A40u);  // 0041B158 mov edx, [0x008C5A40]
                                W32(c.ecx, c.edx);  // 0041B15E mov [ecx], edx
                                c.eax = R32(0x8C5A40u);  // 0041B160 mov eax, [0x008C5A40]
                                return Ret(c);  // 0041B165 ret
                            }
                            W32(0x8C5A40u, c.edx);  // 0041B166 mov [0x008C5A40], edx
                            c.eax = c.edx;  // 0041B16C mov eax, edx
                            return Ret(c);  // 0041B16E ret
                        }
                        if (c.ecx != 0) {  // 0041B171 jz 0x0041B180
                            c.eax = R32(0x8C58F0u);  // 0041B173 mov eax, [0x008C58F0]
                            W32(c.ecx, c.eax);  // 0041B178 mov [ecx], eax
                            c.eax = R32(0x8C58F0u);  // 0041B17A mov eax, [0x008C58F0]
                            return Ret(c);  // 0041B17F ret
                        }
                        W32(0x8C58F0u, c.edx);  // 0041B180 mov [0x008C58F0], edx
                        c.eax = c.edx;  // 0041B186 mov eax, edx
                        return Ret(c);  // 0041B188 ret
                    }
                    if (c.eax != 0x30ABD3EDu) goto loc_0041B632;  // 0041B18E jnz 0x0041B632
                    if (c.ecx != 0) {  // 0041B196 jz 0x0041B1A6
                        c.edx = R32(0x8C5974u);  // 0041B198 mov edx, [0x008C5974]
                        W32(c.ecx, c.edx);  // 0041B19E mov [ecx], edx
                        c.eax = R32(0x8C5974u);  // 0041B1A0 mov eax, [0x008C5974]
                        return Ret(c);  // 0041B1A5 ret
                    }
                    W32(0x8C5974u, c.edx);  // 0041B1A6 mov [0x008C5974], edx
                    c.eax = c.edx;  // 0041B1AC mov eax, edx
                    return Ret(c);  // 0041B1AE ret
                }
                if (c.ecx != 0) {  // 0041B1B1 jz 0x0041B1C0
                    c.eax = R32(0x8C598Cu);  // 0041B1B3 mov eax, [0x008C598C]
                    W32(c.ecx, c.eax);  // 0041B1B8 mov [ecx], eax
                    c.eax = R32(0x8C598Cu);  // 0041B1BA mov eax, [0x008C598C]
                    return Ret(c);  // 0041B1BF ret
                }
                W32(0x8C598Cu, c.edx);  // 0041B1C0 mov [0x008C598C], edx
                c.eax = c.edx;  // 0041B1C6 mov eax, edx
                return Ret(c);  // 0041B1C8 ret
            }
            if (c.eax <= 0x6342660Cu) {  // 0041B1CE jnbe 0x0041B2A6
                if (c.eax != 0x6342660Cu) {  // 0041B1D4 jz 0x0041B28C
                    if (c.eax <= 0x4B3810C9u) {  // 0041B1DF jnbe 0x0041B245
                        if (c.eax != 0x4B3810C9u) {  // 0041B1E1 jz 0x0041B22A
                            if (c.eax != 0x48873823u) {  // 0041B1E8 jz 0x0041B210
                                if (c.eax != 0x49FE1344u) goto loc_0041B632;  // 0041B1EF jnz 0x0041B632
                                if (c.ecx != 0) {  // 0041B1F7 jz 0x0041B207
                                    c.edx = R32(0x8C5AACu);  // 0041B1F9 mov edx, [0x008C5AAC]
                                    W32(c.ecx, c.edx);  // 0041B1FF mov [ecx], edx
                                    c.eax = R32(0x8C5AACu);  // 0041B201 mov eax, [0x008C5AAC]
                                    return Ret(c);  // 0041B206 ret
                                }
                                W32(0x8C5AACu, c.edx);  // 0041B207 mov [0x008C5AAC], edx
                                c.eax = c.edx;  // 0041B20D mov eax, edx
                                return Ret(c);  // 0041B20F ret
                            }
                            if (c.ecx != 0) {  // 0041B212 jz 0x0041B221
                                c.eax = R32(0x8C59E0u);  // 0041B214 mov eax, [0x008C59E0]
                                W32(c.ecx, c.eax);  // 0041B219 mov [ecx], eax
                                c.eax = R32(0x8C59E0u);  // 0041B21B mov eax, [0x008C59E0]
                                return Ret(c);  // 0041B220 ret
                            }
                            W32(0x8C59E0u, c.edx);  // 0041B221 mov [0x008C59E0], edx
                            c.eax = c.edx;  // 0041B227 mov eax, edx
                            return Ret(c);  // 0041B229 ret
                        }
                        if (c.ecx != 0) {  // 0041B22C jz 0x0041B23C
                            c.edx = R32(0x8C5A7Cu);  // 0041B22E mov edx, [0x008C5A7C]
                            W32(c.ecx, c.edx);  // 0041B234 mov [ecx], edx
                            c.eax = R32(0x8C5A7Cu);  // 0041B236 mov eax, [0x008C5A7C]
                            return Ret(c);  // 0041B23B ret
                        }
                        W32(0x8C5A7Cu, c.edx);  // 0041B23C mov [0x008C5A7C], edx
                        c.eax = c.edx;  // 0041B242 mov eax, edx
                        return Ret(c);  // 0041B244 ret
                    }
                    if (c.eax != 0x51799F67u) {  // 0041B24A jz 0x0041B271
                        if (c.eax != 0x5D7BF155u) goto loc_0041B632;  // 0041B251 jnz 0x0041B632
                        if (c.ecx != 0) {  // 0041B259 jz 0x0041B268
                            c.eax = R32(0x8C5908u);  // 0041B25B mov eax, [0x008C5908]
                            W32(c.ecx, c.eax);  // 0041B260 mov [ecx], eax
                            c.eax = R32(0x8C5908u);  // 0041B262 mov eax, [0x008C5908]
                            return Ret(c);  // 0041B267 ret
                        }
                        W32(0x8C5908u, c.edx);  // 0041B268 mov [0x008C5908], edx
                        c.eax = c.edx;  // 0041B26E mov eax, edx
                        return Ret(c);  // 0041B270 ret
                    }
                    if (c.ecx != 0) {  // 0041B273 jz 0x0041B283
                        c.edx = R32(0x8C58D8u);  // 0041B275 mov edx, [0x008C58D8]
                        W32(c.ecx, c.edx);  // 0041B27B mov [ecx], edx
                        c.eax = R32(0x8C58D8u);  // 0041B27D mov eax, [0x008C58D8]
                        return Ret(c);  // 0041B282 ret
                    }
                    W32(0x8C58D8u, c.edx);  // 0041B283 mov [0x008C58D8], edx
                    c.eax = c.edx;  // 0041B289 mov eax, edx
                    return Ret(c);  // 0041B28B ret
                }
                if (c.ecx != 0) {  // 0041B28E jz 0x0041B29D
                    c.eax = R32(0x8C59D4u);  // 0041B290 mov eax, [0x008C59D4]
                    W32(c.ecx, c.eax);  // 0041B295 mov [ecx], eax
                    c.eax = R32(0x8C59D4u);  // 0041B297 mov eax, [0x008C59D4]
                    return Ret(c);  // 0041B29C ret
                }
                W32(0x8C59D4u, c.edx);  // 0041B29D mov [0x008C59D4], edx
                c.eax = c.edx;  // 0041B2A3 mov eax, edx
                return Ret(c);  // 0041B2A5 ret
            }
            if (c.eax <= 0x66E41EDDu) {  // 0041B2AB jnbe 0x0041B311
                if (c.eax != 0x66E41EDDu) {  // 0041B2AD jz 0x0041B2F6
                    if (c.eax != 0x634D660Cu) {  // 0041B2B4 jz 0x0041B2DC
                        if (c.eax != 0x66022405u) goto loc_0041B632;  // 0041B2BB jnz 0x0041B632
                        if (c.ecx != 0) {  // 0041B2C3 jz 0x0041B2D3
                            c.edx = R32(0x8C5968u);  // 0041B2C5 mov edx, [0x008C5968]
                            W32(c.ecx, c.edx);  // 0041B2CB mov [ecx], edx
                            c.eax = R32(0x8C5968u);  // 0041B2CD mov eax, [0x008C5968]
                            return Ret(c);  // 0041B2D2 ret
                        }
                        W32(0x8C5968u, c.edx);  // 0041B2D3 mov [0x008C5968], edx
                        c.eax = c.edx;  // 0041B2D9 mov eax, edx
                        return Ret(c);  // 0041B2DB ret
                    }
                    if (c.ecx != 0) {  // 0041B2DE jz 0x0041B2ED
                        c.eax = R32(0x8C59B0u);  // 0041B2E0 mov eax, [0x008C59B0]
                        W32(c.ecx, c.eax);  // 0041B2E5 mov [ecx], eax
                        c.eax = R32(0x8C59B0u);  // 0041B2E7 mov eax, [0x008C59B0]
                        return Ret(c);  // 0041B2EC ret
                    }
                    W32(0x8C59B0u, c.edx);  // 0041B2ED mov [0x008C59B0], edx
                    c.eax = c.edx;  // 0041B2F3 mov eax, edx
                    return Ret(c);  // 0041B2F5 ret
                }
                if (c.ecx != 0) {  // 0041B2F8 jz 0x0041B308
                    c.edx = R32(0x8C5A88u);  // 0041B2FA mov edx, [0x008C5A88]
                    W32(c.ecx, c.edx);  // 0041B300 mov [ecx], edx
                    c.eax = R32(0x8C5A88u);  // 0041B302 mov eax, [0x008C5A88]
                    return Ret(c);  // 0041B307 ret
                }
                W32(0x8C5A88u, c.edx);  // 0041B308 mov [0x008C5A88], edx
                c.eax = c.edx;  // 0041B30E mov eax, edx
                return Ret(c);  // 0041B310 ret
            }
            if (c.eax != 0x671D0A9Bu) goto loc_0041B632;  // 0041B316 jnz 0x0041B632
            if (c.ecx != 0) {  // 0041B31E jz 0x0041B32D
                c.eax = R32(0x8C58FCu);  // 0041B320 mov eax, [0x008C58FC]
                W32(c.ecx, c.eax);  // 0041B325 mov [ecx], eax
                c.eax = R32(0x8C58FCu);  // 0041B327 mov eax, [0x008C58FC]
                return Ret(c);  // 0041B32C ret
            }
            W32(0x8C58FCu, c.edx);  // 0041B32D mov [0x008C58FC], edx
            c.eax = c.edx;  // 0041B333 mov eax, edx
            return Ret(c);  // 0041B335 ret
        }
        if (c.ecx != 0) {  // 0041B338 jz 0x0041B348
            c.edx = R32(0x8C5AB8u);  // 0041B33A mov edx, [0x008C5AB8]
            W32(c.ecx, c.edx);  // 0041B340 mov [ecx], edx
            c.eax = R32(0x8C5AB8u);  // 0041B342 mov eax, [0x008C5AB8]
            return Ret(c);  // 0041B347 ret
        }
        W32(0x8C5AB8u, c.edx);  // 0041B348 mov [0x008C5AB8], edx
        c.eax = c.edx;  // 0041B34E mov eax, edx
        return Ret(c);  // 0041B350 ret
    }
    if (c.eax <= 0xA9B0C699u) {  // 0041B356 jnbe 0x0041B4E7
        if (c.eax != 0xA9B0C699u) {  // 0041B35C jz 0x0041B4CD
            if (c.eax <= 0x909F8C4Fu) {  // 0041B367 jnbe 0x0041B43D
                if (c.eax != 0x909F8C4Fu) {  // 0041B36D jz 0x0041B422
                    if (c.eax <= 0x7D372122u) {  // 0041B378 jnbe 0x0041B3DB
                        if (c.eax != 0x7D372122u) {  // 0041B37A jz 0x0041B3C1
                            ua = c.eax; ub = 0x7438F080u;
                            c.eax = c.eax - 0x7438F080u;  // 0041B37C sub eax, 0x7438F080
                            if (ua != ub) {  // 0041B381 jz 0x0041B3A6
                                ua = c.eax; ub = 0x3u;
                                c.eax = c.eax - 0x3u;  // 0041B383 sub eax, 0x03
                                if (ua != ub) goto loc_0041B632;  // 0041B386 jnz 0x0041B632
                                if (c.ecx != 0) {  // 0041B38E jz 0x0041B39D
                                    c.eax = R32(0x8C5A1Cu);  // 0041B390 mov eax, [0x008C5A1C]
                                    W32(c.ecx, c.eax);  // 0041B395 mov [ecx], eax
                                    c.eax = R32(0x8C5A1Cu);  // 0041B397 mov eax, [0x008C5A1C]
                                    return Ret(c);  // 0041B39C ret
                                }
                                W32(0x8C5A1Cu, c.edx);  // 0041B39D mov [0x008C5A1C], edx
                                c.eax = c.edx;  // 0041B3A3 mov eax, edx
                                return Ret(c);  // 0041B3A5 ret
                            }
                            if (c.ecx != 0) {  // 0041B3A8 jz 0x0041B3B8
                                c.edx = R32(0x8C5A28u);  // 0041B3AA mov edx, [0x008C5A28]
                                W32(c.ecx, c.edx);  // 0041B3B0 mov [ecx], edx
                                c.eax = R32(0x8C5A28u);  // 0041B3B2 mov eax, [0x008C5A28]
                                return Ret(c);  // 0041B3B7 ret
                            }
                            W32(0x8C5A28u, c.edx);  // 0041B3B8 mov [0x008C5A28], edx
                            c.eax = c.edx;  // 0041B3BE mov eax, edx
                            return Ret(c);  // 0041B3C0 ret
                        }
                        if (c.ecx != 0) {  // 0041B3C3 jz 0x0041B3D2
                            c.eax = R32(0x8C5938u);  // 0041B3C5 mov eax, [0x008C5938]
                            W32(c.ecx, c.eax);  // 0041B3CA mov [ecx], eax
                            c.eax = R32(0x8C5938u);  // 0041B3CC mov eax, [0x008C5938]
                            return Ret(c);  // 0041B3D1 ret
                        }
                        W32(0x8C5938u, c.edx);  // 0041B3D2 mov [0x008C5938], edx
                        c.eax = c.edx;  // 0041B3D8 mov eax, edx
                        return Ret(c);  // 0041B3DA ret
                    }
                    if (c.eax != 0x7D37213Cu) {  // 0041B3E0 jz 0x0041B408
                        if (c.eax != 0x90908C4Fu) goto loc_0041B632;  // 0041B3E7 jnz 0x0041B632
                        if (c.ecx != 0) {  // 0041B3EF jz 0x0041B3FF
                            c.edx = R32(0x8C5950u);  // 0041B3F1 mov edx, [0x008C5950]
                            W32(c.ecx, c.edx);  // 0041B3F7 mov [ecx], edx
                            c.eax = R32(0x8C5950u);  // 0041B3F9 mov eax, [0x008C5950]
                            return Ret(c);  // 0041B3FE ret
                        }
                        W32(0x8C5950u, c.edx);  // 0041B3FF mov [0x008C5950], edx
                        c.eax = c.edx;  // 0041B405 mov eax, edx
                        return Ret(c);  // 0041B407 ret
                    }
                    if (c.ecx != 0) {  // 0041B40A jz 0x0041B419
                        c.eax = R32(0x8C5914u);  // 0041B40C mov eax, [0x008C5914]
                        W32(c.ecx, c.eax);  // 0041B411 mov [ecx], eax
                        c.eax = R32(0x8C5914u);  // 0041B413 mov eax, [0x008C5914]
                        return Ret(c);  // 0041B418 ret
                    }
                    W32(0x8C5914u, c.edx);  // 0041B419 mov [0x008C5914], edx
                    c.eax = c.edx;  // 0041B41F mov eax, edx
                    return Ret(c);  // 0041B421 ret
                }
                if (c.ecx != 0) {  // 0041B424 jz 0x0041B434
                    c.edx = R32(0x8C592Cu);  // 0041B426 mov edx, [0x008C592C]
                    W32(c.ecx, c.edx);  // 0041B42C mov [ecx], edx
                    c.eax = R32(0x8C592Cu);  // 0041B42E mov eax, [0x008C592C]
                    return Ret(c);  // 0041B433 ret
                }
                W32(0x8C592Cu, c.edx);  // 0041B434 mov [0x008C592C], edx
                c.eax = c.edx;  // 0041B43A mov eax, edx
                return Ret(c);  // 0041B43C ret
            }
            if (c.eax <= 0x9D24AFBAu) {  // 0041B442 jnbe 0x0041B4A7
                if (c.eax != 0x9D24AFBAu) {  // 0041B444 jz 0x0041B48D
                    if (c.eax != 0x94CFE0D8u) {  // 0041B44B jz 0x0041B472
                        if (c.eax != 0x96C156F6u) goto loc_0041B632;  // 0041B452 jnz 0x0041B632
                        if (c.ecx != 0) {  // 0041B45A jz 0x0041B469
                            c.eax = R32(0x8C5A4Cu);  // 0041B45C mov eax, [0x008C5A4C]
                            W32(c.ecx, c.eax);  // 0041B461 mov [ecx], eax
                            c.eax = R32(0x8C5A4Cu);  // 0041B463 mov eax, [0x008C5A4C]
                            return Ret(c);  // 0041B468 ret
                        }
                        W32(0x8C5A4Cu, c.edx);  // 0041B469 mov [0x008C5A4C], edx
                        c.eax = c.edx;  // 0041B46F mov eax, edx
                        return Ret(c);  // 0041B471 ret
                    }
                    if (c.ecx != 0) {  // 0041B474 jz 0x0041B484
                        c.edx = R32(0x8C5980u);  // 0041B476 mov edx, [0x008C5980]
                        W32(c.ecx, c.edx);  // 0041B47C mov [ecx], edx
                        c.eax = R32(0x8C5980u);  // 0041B47E mov eax, [0x008C5980]
                        return Ret(c);  // 0041B483 ret
                    }
                    W32(0x8C5980u, c.edx);  // 0041B484 mov [0x008C5980], edx
                    c.eax = c.edx;  // 0041B48A mov eax, edx
                    return Ret(c);  // 0041B48C ret
                }
                if (c.ecx != 0) {  // 0041B48F jz 0x0041B49E
                    c.eax = R32(0x8C5A70u);  // 0041B491 mov eax, [0x008C5A70]
                    W32(c.ecx, c.eax);  // 0041B496 mov [ecx], eax
                    c.eax = R32(0x8C5A70u);  // 0041B498 mov eax, [0x008C5A70]
                    return Ret(c);  // 0041B49D ret
                }
                W32(0x8C5A70u, c.edx);  // 0041B49E mov [0x008C5A70], edx
                c.eax = c.edx;  // 0041B4A4 mov eax, edx
                return Ret(c);  // 0041B4A6 ret
            }
            if (c.eax != 0xA9B0C687u) goto loc_0041B632;  // 0041B4AC jnz 0x0041B632
            if (c.ecx != 0) {  // 0041B4B4 jz 0x0041B4C4
                c.edx = R32(0x8C59BCu);  // 0041B4B6 mov edx, [0x008C59BC]
                W32(c.ecx, c.edx);  // 0041B4BC mov [ecx], edx
                c.eax = R32(0x8C59BCu);  // 0041B4BE mov eax, [0x008C59BC]
                return Ret(c);  // 0041B4C3 ret
            }
            W32(0x8C59BCu, c.edx);  // 0041B4C4 mov [0x008C59BC], edx
            c.eax = c.edx;  // 0041B4CA mov eax, edx
            return Ret(c);  // 0041B4CC ret
        }
        if (c.ecx != 0) {  // 0041B4CF jz 0x0041B4DE
            c.eax = R32(0x8C5998u);  // 0041B4D1 mov eax, [0x008C5998]
            W32(c.ecx, c.eax);  // 0041B4D6 mov [ecx], eax
            c.eax = R32(0x8C5998u);  // 0041B4D8 mov eax, [0x008C5998]
            return Ret(c);  // 0041B4DD ret
        }
        W32(0x8C5998u, c.edx);  // 0041B4DE mov [0x008C5998], edx
        c.eax = c.edx;  // 0041B4E4 mov eax, edx
        return Ret(c);  // 0041B4E6 ret
    }
    if (c.eax <= 0xDCAE40D5u) {  // 0041B4EC jnbe 0x0041B5C4
        if (c.eax != 0xDCAE40D5u) {  // 0041B4F2 jz 0x0041B5AA
            if (c.eax <= 0xC9C85B0Cu) {  // 0041B4FD jnbe 0x0041B563
                if (c.eax != 0xC9C85B0Cu) {  // 0041B4FF jz 0x0041B548
                    if (c.eax != 0xC31A13E8u) {  // 0041B506 jz 0x0041B52E
                        if (c.eax != 0xC31A6BE8u) goto loc_0041B632;  // 0041B50D jnz 0x0041B632
                        if (c.ecx != 0) {  // 0041B515 jz 0x0041B525
                            c.edx = R32(0x8C59A4u);  // 0041B517 mov edx, [0x008C59A4]
                            W32(c.ecx, c.edx);  // 0041B51D mov [ecx], edx
                            c.eax = R32(0x8C59A4u);  // 0041B51F mov eax, [0x008C59A4]
                            return Ret(c);  // 0041B524 ret
                        }
                        W32(0x8C59A4u, c.edx);  // 0041B525 mov [0x008C59A4], edx
                        c.eax = c.edx;  // 0041B52B mov eax, edx
                        return Ret(c);  // 0041B52D ret
                    }
                    if (c.ecx != 0) {  // 0041B530 jz 0x0041B53F
                        c.eax = R32(0x8C59C8u);  // 0041B532 mov eax, [0x008C59C8]
                        W32(c.ecx, c.eax);  // 0041B537 mov [ecx], eax
                        c.eax = R32(0x8C59C8u);  // 0041B539 mov eax, [0x008C59C8]
                        return Ret(c);  // 0041B53E ret
                    }
                    W32(0x8C59C8u, c.edx);  // 0041B53F mov [0x008C59C8], edx
                    c.eax = c.edx;  // 0041B545 mov eax, edx
                    return Ret(c);  // 0041B547 ret
                }
                if (c.ecx != 0) {  // 0041B54A jz 0x0041B55A
                    c.edx = R32(0x8C58CCu);  // 0041B54C mov edx, [0x008C58CC]
                    W32(c.ecx, c.edx);  // 0041B552 mov [ecx], edx
                    c.eax = R32(0x8C58CCu);  // 0041B554 mov eax, [0x008C58CC]
                    return Ret(c);  // 0041B559 ret
                }
                W32(0x8C58CCu, c.edx);  // 0041B55A mov [0x008C58CC], edx
                c.eax = c.edx;  // 0041B560 mov eax, edx
                return Ret(c);  // 0041B562 ret
            }
            if (c.eax != 0xDC8484BAu) {  // 0041B568 jz 0x0041B58F
                if (c.eax != 0xDC84FCBAu) goto loc_0041B632;  // 0041B56F jnz 0x0041B632
                if (c.ecx != 0) {  // 0041B577 jz 0x0041B586
                    c.eax = R32(0x8C5920u);  // 0041B579 mov eax, [0x008C5920]
                    W32(c.ecx, c.eax);  // 0041B57E mov [ecx], eax
                    c.eax = R32(0x8C5920u);  // 0041B580 mov eax, [0x008C5920]
                    return Ret(c);  // 0041B585 ret
                }
                W32(0x8C5920u, c.edx);  // 0041B586 mov [0x008C5920], edx
                c.eax = c.edx;  // 0041B58C mov eax, edx
                return Ret(c);  // 0041B58E ret
            }
            if (c.ecx != 0) {  // 0041B591 jz 0x0041B5A1
                c.edx = R32(0x8C5944u);  // 0041B593 mov edx, [0x008C5944]
                W32(c.ecx, c.edx);  // 0041B599 mov [ecx], edx
                c.eax = R32(0x8C5944u);  // 0041B59B mov eax, [0x008C5944]
                return Ret(c);  // 0041B5A0 ret
            }
            W32(0x8C5944u, c.edx);  // 0041B5A1 mov [0x008C5944], edx
            c.eax = c.edx;  // 0041B5A7 mov eax, edx
            return Ret(c);  // 0041B5A9 ret
        }
        if (c.ecx != 0) {  // 0041B5AC jz 0x0041B5BB
            c.eax = R32(0x8C5A10u);  // 0041B5AE mov eax, [0x008C5A10]
            W32(c.ecx, c.eax);  // 0041B5B3 mov [ecx], eax
            c.eax = R32(0x8C5A10u);  // 0041B5B5 mov eax, [0x008C5A10]
            return Ret(c);  // 0041B5BA ret
        }
        W32(0x8C5A10u, c.edx);  // 0041B5BB mov [0x008C5A10], edx
        c.eax = c.edx;  // 0041B5C1 mov eax, edx
        return Ret(c);  // 0041B5C3 ret
    }
    if (c.eax <= 0xE999D389u) {  // 0041B5C9 jnbe 0x0041B62B
        if (c.eax != 0xE999D389u) {  // 0041B5CB jz 0x0041B610
            if (c.eax != 0xDCAE40D6u) {  // 0041B5D2 jz 0x0041B5F6
                if (c.eax != 0xDF3DBDCBu) goto loc_0041B632;  // 0041B5D9 jnz 0x0041B632
                if (c.ecx != 0) {  // 0041B5DD jz 0x0041B5ED
                    c.edx = R32(0x8C595Cu);  // 0041B5DF mov edx, [0x008C595C]
                    W32(c.ecx, c.edx);  // 0041B5E5 mov [ecx], edx
                    c.eax = R32(0x8C595Cu);  // 0041B5E7 mov eax, [0x008C595C]
                    return Ret(c);  // 0041B5EC ret
                }
                W32(0x8C595Cu, c.edx);  // 0041B5ED mov [0x008C595C], edx
                c.eax = c.edx;  // 0041B5F3 mov eax, edx
                return Ret(c);  // 0041B5F5 ret
            }
            if (c.ecx != 0) {  // 0041B5F8 jz 0x0041B607
                c.eax = R32(0x8C5A04u);  // 0041B5FA mov eax, [0x008C5A04]
                W32(c.ecx, c.eax);  // 0041B5FF mov [ecx], eax
                c.eax = R32(0x8C5A04u);  // 0041B601 mov eax, [0x008C5A04]
                return Ret(c);  // 0041B606 ret
            }
            W32(0x8C5A04u, c.edx);  // 0041B607 mov [0x008C5A04], edx
            c.eax = c.edx;  // 0041B60D mov eax, edx
            return Ret(c);  // 0041B60F ret
        }
        if (c.ecx != 0) {  // 0041B612 jz 0x0041B622
            c.edx = R32(0x8C59ECu);  // 0041B614 mov edx, [0x008C59EC]
            W32(c.ecx, c.edx);  // 0041B61A mov [ecx], edx
            c.eax = R32(0x8C59ECu);  // 0041B61C mov eax, [0x008C59EC]
            return Ret(c);  // 0041B621 ret
        }
        W32(0x8C59ECu, c.edx);  // 0041B622 mov [0x008C59EC], edx
        c.eax = c.edx;  // 0041B628 mov eax, edx
        return Ret(c);  // 0041B62A ret
    }
    if (c.eax == 0xF4DB7C8Bu) goto loc_0041B635;  // 0041B630 jz 0x0041B635
loc_0041B632:
    c.eax = 0u;  // 0041B632 xor eax, eax
    return Ret(c);  // 0041B634 ret
loc_0041B635:
    if (c.ecx != 0) {  // 0041B637 jz 0x0041B646
        c.eax = R32(0x8C58C0u);  // 0041B639 mov eax, [0x008C58C0]
        W32(c.ecx, c.eax);  // 0041B63E mov [ecx], eax
        c.eax = R32(0x8C58C0u);  // 0041B640 mov eax, [0x008C58C0]
        return Ret(c);  // 0041B645 ret
    }
    W32(0x8C58C0u, c.edx);  // 0041B646 mov [0x008C58C0], edx
    c.eax = c.edx;  // 0041B64C mov eax, edx
    return Ret(c);  // 0041B64E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0041B020) { decomp::exact::LevelScript_prologue_AnimHandles_generic_human(ctx); }
DECOMP_FUNC(00442B60) { decomp::BroLvl_prologue_Event3HilltopShermans(ctx); }
