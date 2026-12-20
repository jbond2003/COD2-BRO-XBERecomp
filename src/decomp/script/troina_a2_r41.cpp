// script / TROINA mission section, agent 2 round 41: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_troina_Event4aCollapse (00671070): calls the script interface's ScrEnt_SetAnimname ("bloomfield"), the script interface's G_CreateCodNote ("TroEvt4a"), Scr_WaitTill, the script interface's GScr_SetEntFlag4000000 (2 times), the script interface's G_StartCodNote, Scr_Wait, the script interface's GScr_Spawn ("script_origin") (2 times), the script interface's GScr_PlaySoundWithNotify ("generic_grenadedanger_german_1_01"), Scr_Wait, the script interface's GScr_PlaySound ("grenade_dirt"), the script interface's Ent_PlaySoundWithNotify ("grenade_door_smoke"), Scr_WaitTill, the script interface's GScr_ClearEntFlag4000000 (2 times), Scr_StartThread_ent_str_str_PROLOGUE ("start_collapse", "NickM30"), the script interface's GScr_IsAlive, Scr_StartThread_ent_str_str_PROLOGUE ("start_collapse", "NickM35"); in an SEH frame, its script strings released
void BroLvl_troina_Event4aCollapse(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00671070 push 0xFFFFFFFF
    Push(c, 0x359A08u);  // 00671072 push 0x359A08
    c.eax = R32(c.fs_base);  // 00671077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067107D push eax
    W32(c.fs_base, c.esp);  // 0067107E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00671085 sub esp, 0x2C
    Push(c, c.ebx);  // 00671088 push ebx
    Push(c, c.esi);  // 00671089 push esi
    Push(c, c.edi);  // 0067108A push edi
    Push(c, 0x7F602Cu);  // 0067108B push 0x7F602C
    c.ecx = c.esp + 0x10u;  // 00671090 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00671099);  // 00671094 call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 00671099 mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 0067109F push ecx
    c.eax = c.esp + 0x10u;  // 006710A0 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 006710A4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006710A6 mov [esp+0x14], esp
    Push(c, c.eax);  // 006710AA push eax
    W32(c.esp + 0x48u, 0x0u);  // 006710AB mov dword ptr [esp+0x48], 0x00
    c.esi = c.esi + 0x854u;  // 006710B3 add esi, 0x854
    CallAt(c, 0x0011D5E0, 0x006710BE);  // 006710B9 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 006710BE mov ecx, [esi]
    Push(c, c.ecx);  // 006710C0 push ecx
    CallAt(c, R32(0x922C44u), 0x006710C7);  // 006710C1 call [0x00922C44]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006710C7 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006710CA add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006710CD lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 006710D1 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x006710DA);  // 006710D5 call 0x0011D640
    Push(c, 0x814354u);  // 006710DA push 0x814354
    c.ecx = c.esp + 0x10u;  // 006710DF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006710E8);  // 006710E3 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 006710E8 mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x40u, 0x1u);  // 006710EE mov dword ptr [esp+0x40], 0x01
    if (ua != 0) {  // 006710F6 jz 0x006710FD
        c.eax = c.eax + 0x6u;  // 006710F8 add eax, 0x06
        goto loc_006710FF;  // 006710FB jmp 0x006710FF
    }
    c.eax = 0u;  // 006710FD xor eax, eax
loc_006710FF:
    Push(c, 0x1u);  // 006710FF push 0x01
    Push(c, 0x0u);  // 00671101 push 0x00
    Push(c, 0x0u);  // 00671103 push 0x00
    Push(c, 0x5B1AF321u);  // 00671105 push 0x5B1AF321
    Push(c, c.eax);  // 0067110A push eax
    CallAt(c, R32(0x922A30u), 0x00671111);  // 0067110B call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00671111 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00671114 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00671118 mov edi, eax
    W32(c.esp + 0x40u, c.esi);  // 0067111A mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00671123);  // 0067111E call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00671123 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067112A jz 0x00671131
        c.ecx = c.eax + 0x4u;  // 0067112C lea ecx, [eax+0x04]
        goto loc_00671133;  // 0067112F jmp 0x00671133
    }
    c.ecx = 0u;  // 00671131 xor ecx, ecx
loc_00671133:
    c.edx = R32(c.ecx);  // 00671133 mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 00671135 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0067113A push eax
    Push(c, c.ecx);  // 0067113B push ecx
    c.eax = c.esp;  // 0067113C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0067113E mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00671142 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00671149);  // 00671144 call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 00671149 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 0067114E mov eax, [eax+0x854]
    Push(c, c.eax);  // 00671154 push eax
    CallAt(c, R32(0x922A40u), 0x0067115B);  // 00671155 call [0x00922A40]
    c.ecx = R32(0x921F4Cu);  // 0067115B mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x900u);  // 00671161 mov eax, [ecx+0x900]
    Push(c, c.eax);  // 00671167 push eax
    CallAt(c, R32(0x922A40u), 0x0067116E);  // 00671168 call [0x00922A40]
    Push(c, 0x0u);  // 0067116E push 0x00
    Push(c, 0xA194795Cu);  // 00671170 push 0xA194795C
    Push(c, c.edi);  // 00671175 push edi
    CallAt(c, R32(0x922A34u), 0x0067117C);  // 00671176 call [0x00922A34]
    Push(c, 0x41280000u);  // 0067117C push 0x41280000
    CallAt(c, 0x0011E4F0, 0x00671186);  // 00671181 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 00671186 add esp, 0x20
    Push(c, 0x83AB88u);  // 00671189 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 0067118E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00671197);  // 00671192 call 0x0011EB50
    LoadSS(c, 0, R32(0x814350u));  // 00671197 movss xmm0, dword ptr [0x00814350]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0067119F movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x81434Cu));  // 006711A5 movss xmm0, dword ptr [0x0081434C]
    Push(c, 0x0u);  // 006711AD push 0x00
    c.edx = c.esp + 0x24u;  // 006711AF lea edx, [esp+0x24]
    Push(c, c.edx);  // 006711B3 push edx
    c.eax = c.esp + 0x14u;  // 006711B4 lea eax, [esp+0x14]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006711B8 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x814348u));  // 006711BE movss xmm0, dword ptr [0x00814348]
    Push(c, c.eax);  // 006711C6 push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 006711C7 mov dword ptr [esp+0x4C], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006711CF movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x006711DB);  // 006711D5 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006711DB add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006711DE lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006711E2 mov edi, eax
    W32(c.esp + 0x40u, c.esi);  // 006711E4 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x006711ED);  // 006711E8 call 0x0011D640
    Push(c, 0x83AB88u);  // 006711ED push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 006711F2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006711FB);  // 006711F6 call 0x0011EB50
    LoadSS(c, 0, R32(0x814344u));  // 006711FB movss xmm0, dword ptr [0x00814344]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00671203 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x814340u));  // 00671209 movss xmm0, dword ptr [0x00814340]
    Push(c, 0x0u);  // 00671211 push 0x00
    c.ecx = c.esp + 0x24u;  // 00671213 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00671217 push ecx
    c.edx = c.esp + 0x14u;  // 00671218 lea edx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0067121C movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x803E4Cu));  // 00671222 movss xmm0, dword ptr [0x00803E4C]
    Push(c, c.edx);  // 0067122A push edx
    W32(c.esp + 0x4Cu, 0x3u);  // 0067122B mov dword ptr [esp+0x4C], 0x03
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00671233 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x0067123F);  // 00671239 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0067123F add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00671242 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 00671246 mov ebx, eax
    W32(c.esp + 0x40u, c.esi);  // 00671248 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00671251);  // 0067124C call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 00671251 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 00671254 movss xmm1, dword ptr [0x0083EB20]
    Push(c, 0x81431Cu);  // 0067125C push 0x81431C
    c.ecx = c.esp + 0x10u;  // 00671261 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00671265 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0067126B movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00671271 movss [esp+0x2C], xmm0
    CallAt(c, 0x0011EB50, 0x0067127C);  // 00671277 call 0x0011EB50
    Push(c, 0x0u);  // 0067127C push 0x00
    Push(c, 0x3A873F32u);  // 0067127E push 0x3A873F32
    c.eax = c.esp + 0x14u;  // 00671283 lea eax, [esp+0x14]
    W32(c.esp + 0x48u, 0x4u);  // 00671287 mov dword ptr [esp+0x48], 0x04
    Push(c, c.eax);  // 0067128F push eax
    Push(c, c.edi);  // 00671290 push edi
    CallAt(c, R32(0x92220Cu), 0x00671297);  // 00671291 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00671297 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0067129A lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 0067129E mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x006712A7);  // 006712A2 call 0x0011D640
    Push(c, 0x3FC00000u);  // 006712A7 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006712B1);  // 006712AC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006712B1 add esp, 0x04
    Push(c, 0x81430Cu);  // 006712B4 push 0x81430C
    c.ecx = c.esp + 0x10u;  // 006712B9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006712C2);  // 006712BD call 0x0011EB50
    Push(c, 0x0u);  // 006712C2 push 0x00
    Push(c, 0x0u);  // 006712C4 push 0x00
    Push(c, 0x0u);  // 006712C6 push 0x00
    c.ecx = c.esp + 0x18u;  // 006712C8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006712CC push ecx
    Push(c, c.ebx);  // 006712CD push ebx
    W32(c.esp + 0x54u, 0x5u);  // 006712CE mov dword ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221DCu), 0x006712DC);  // 006712D6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006712DC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006712DF lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 006712E3 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x006712EC);  // 006712E7 call 0x0011D640
    Push(c, 0x8142F8u);  // 006712EC push 0x8142F8
    c.ecx = c.esp + 0x10u;  // 006712F1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006712FA);  // 006712F5 call 0x0011EB50
    c.edx = R32(c.esp + 0x20u);  // 006712FA mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 006712FE mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00671302 mov ecx, [esp+0x28]
    Push(c, 0x0u);  // 00671306 push 0x00
    W32(c.esp + 0x30u, c.edx);  // 00671308 mov [esp+0x30], edx
    Push(c, 0x0u);  // 0067130C push 0x00
    c.edx = c.esp + 0x34u;  // 0067130E lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.eax);  // 00671312 mov [esp+0x38], eax
    Push(c, c.edx);  // 00671316 push edx
    c.eax = c.esp + 0x18u;  // 00671317 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0067131B push eax
    Push(c, c.edi);  // 0067131C push edi
    W32(c.esp + 0x54u, 0x6u);  // 0067131D mov dword ptr [esp+0x54], 0x06
    W32(c.esp + 0x48u, c.ecx);  // 00671325 mov [esp+0x48], ecx
    CallAt(c, R32(0x9221E0u), 0x0067132F);  // 00671329 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0067132F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00671332 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 00671336 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x0067133F);  // 0067133A call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067133F mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00671346 jz 0x0067134D
        c.ecx = c.eax + 0x4u;  // 00671348 lea ecx, [eax+0x04]
        goto loc_0067134F;  // 0067134B jmp 0x0067134F
    }
    c.ecx = 0u;  // 0067134D xor ecx, ecx
loc_0067134F:
    c.eax = 0xA194795Cu;  // 0067134F mov eax, 0xA194795C
    Push(c, c.eax);  // 00671354 push eax
    Push(c, c.ecx);  // 00671355 push ecx
    c.ecx = R32(c.ecx);  // 00671356 mov ecx, [ecx]
    c.eax = c.esp;  // 00671358 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0067135A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0067135E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00671365);  // 00671360 call 0x0011E570
    c.edx = R32(0x921F4Cu);  // 00671365 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0067136B mov eax, [edx+0x854]
    Push(c, c.eax);  // 00671371 push eax
    CallAt(c, R32(0x922A44u), 0x00671378);  // 00671372 call [0x00922A44]
    c.eax = R32(0x921F4Cu);  // 00671378 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0067137D mov eax, [eax+0x900]
    Push(c, c.eax);  // 00671383 push eax
    CallAt(c, R32(0x922A44u), 0x0067138A);  // 00671384 call [0x00922A44]
    c.esp = c.esp + 0x10u;  // 0067138A add esp, 0x10
    Push(c, 0x8142E8u);  // 0067138D push 0x8142E8
    c.ecx = c.esp + 0x14u;  // 00671392 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067139B);  // 00671396 call 0x0011EB50
    c.edi = c.eax;  // 0067139B mov edi, eax
    c.ebx = 0x7u;  // 0067139D mov ebx, 0x07
    Push(c, 0x813B58u);  // 006713A2 push 0x813B58
    c.ecx = c.esp + 0x10u;  // 006713A7 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 006713AB mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x006713B4);  // 006713AF call 0x0011EB50
    Push(c, c.edi);  // 006713B4 push edi
    Push(c, c.eax);  // 006713B5 push eax
    Push(c, c.ecx);  // 006713B6 push ecx
    c.ecx = R32(0x921F4Cu);  // 006713B7 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 006713BD mov edx, [ecx+0x854]
    c.eax = c.esp;  // 006713C3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006713C5 mov [esp+0x28], esp
    Push(c, 0x66CA10u);  // 006713C9 push 0x66CA10
    Push(c, 0x0u);  // 006713CE push 0x00
    Push(c, 0x0u);  // 006713D0 push 0x00
    Push(c, 0x0u);  // 006713D2 push 0x00
    Push(c, 0x0u);  // 006713D4 push 0x00
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 006713D6 mov byte ptr [esp+0x60], 0x08
    W32(c.eax, c.edx);  // 006713DB mov [eax], edx
    CallAt(c, 0x0045AFF0, 0x006713E2);  // 006713DD call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 006713E2 add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 006713E5 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006713E9 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006713F2);  // 006713ED call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006713F2 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.esi);  // 006713F6 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x006713FF);  // 006713FA call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006713FF mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 00671404 mov eax, [eax+0x900]
    Push(c, c.eax);  // 0067140A push eax
    CallAt(c, R32(0x922210u), 0x00671411);  // 0067140B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00671411 add esp, 0x04
    if (c.eax != 0) {  // 00671416 jz 0x0067148A
        Push(c, 0x8142E8u);  // 00671418 push 0x8142E8
        c.ecx = c.esp + 0x1Cu;  // 0067141D lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00671426);  // 00671421 call 0x0011EB50
        c.edi = c.eax;  // 00671426 mov edi, eax
        c.ebx = 0x9u;  // 00671428 mov ebx, 0x09
        Push(c, 0x813B50u);  // 0067142D push 0x813B50
        c.ecx = c.esp + 0x18u;  // 00671432 lea ecx, [esp+0x18]
        W32(c.esp + 0x44u, c.ebx);  // 00671436 mov [esp+0x44], ebx
        CallAt(c, 0x0011EB50, 0x0067143F);  // 0067143A call 0x0011EB50
        Push(c, c.edi);  // 0067143F push edi
        Push(c, c.eax);  // 00671440 push eax
        Push(c, c.ecx);  // 00671441 push ecx
        c.ecx = R32(0x921F4Cu);  // 00671442 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x900u);  // 00671448 mov edx, [ecx+0x900]
        c.eax = c.esp;  // 0067144E mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00671450 mov [esp+0x28], esp
        Push(c, 0x66CA10u);  // 00671454 push 0x66CA10
        Push(c, 0x0u);  // 00671459 push 0x00
        Push(c, 0x0u);  // 0067145B push 0x00
        Push(c, 0x0u);  // 0067145D push 0x00
        Push(c, 0x0u);  // 0067145F push 0x00
        W8(c.esp + 0x60u, uint8_t(0xAu));  // 00671461 mov byte ptr [esp+0x60], 0x0A
        W32(c.eax, c.edx);  // 00671466 mov [eax], edx
        CallAt(c, 0x0045AFF0, 0x0067146D);  // 00671468 call 0x0045AFF0
        c.esp = c.esp + 0x20u;  // 0067146D add esp, 0x20
        c.ecx = c.esp + 0x14u;  // 00671470 lea ecx, [esp+0x14]
        W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00671474 mov byte ptr [esp+0x40], bl
        CallAt(c, 0x0011D640, 0x0067147D);  // 00671478 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 0067147D lea ecx, [esp+0x18]
        W32(c.esp + 0x40u, c.esi);  // 00671481 mov [esp+0x40], esi
        CallAt(c, 0x0011D640, 0x0067148A);  // 00671485 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x38u);  // 0067148A mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0067148E pop edi
    c.esi = Pop(c);  // 0067148F pop esi
    W32(c.fs_base, c.ecx);  // 00671490 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00671497 pop ebx
    c.esp = c.esp + 0x38u;  // 00671498 add esp, 0x38
    return Ret(c);  // 0067149B ret
}

// BroLvl_troina_RubbleCollapse (00677E60): calls Scr_WaitOnObject, the script interface's GScr_GetEntArray ("rubble_end"), the script interface's GScr_PlayLoopSound ("building_explo"), Scr_WaitTill (2 times), ScrWait_NotifyName ("start_collapse"), Mission_StartThread13D650, the script interface's GScr_StopSound, the script interface's GScr_PlaySound ("artillery_concrete"), BroScr_Exploder, BroLvl_troina_Ev5MortarHouse, Scr_HashName ("objective 4 complete"), the script interface's Scr_QueueNotify, Scr_HashName ("delete_mortar_soldiers"), the script interface's Scr_QueueNotify, the script interface's GScr_SaveCheckpoint ("CheckPoint_4"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x25635B90, 0x3FCCCCCD, 0x41000000, 0x892F7A7E); threads of BroLvl_troina_HawkinsAfterCavein; in an SEH frame, its script strings released
void BroLvl_troina_RubbleCollapse(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00677E60 push 0xFFFFFFFF
    Push(c, 0x35A152u);  // 00677E62 push 0x35A152
    c.eax = R32(c.fs_base);  // 00677E67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00677E6D push eax
    W32(c.fs_base, c.esp);  // 00677E6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00677E75 push ecx
    c.eax = R32(0x921F4Cu);  // 00677E76 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x90Cu);  // 00677E7B mov ecx, [eax+0x90C]
    Push(c, c.ebp);  // 00677E81 push ebp
    Push(c, c.esi);  // 00677E82 push esi
    Push(c, c.edi);  // 00677E83 push edi
    Push(c, c.ecx);  // 00677E84 push ecx
    CallAt(c, 0x0011E780, 0x00677E8A);  // 00677E85 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00677E8A add esp, 0x04
    Push(c, 0x813BA4u);  // 00677E8D push 0x813BA4
    c.ecx = c.esp + 0x10u;  // 00677E92 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00677E9B);  // 00677E96 call 0x0011EB50
    Push(c, 0x0u);  // 00677E9B push 0x00
    Push(c, 0x0u);  // 00677E9D push 0x00
    Push(c, 0x0u);  // 00677E9F push 0x00
    c.edx = c.esp + 0x18u;  // 00677EA1 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00677EA5 push 0xD786B4C
    Push(c, c.edx);  // 00677EAA push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 00677EAB mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00677EB9);  // 00677EB3 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00677EB9 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00677EBC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00677EBF lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00677EC3 mov esi, eax
    W32(c.esp + 0x18u, c.ebp);  // 00677EC5 mov [esp+0x18], ebp
    CallAt(c, 0x0011D640, 0x00677ECE);  // 00677EC9 call 0x0011D640
    Push(c, 0x7FD504u);  // 00677ECE push 0x7FD504
    c.ecx = c.esp + 0x10u;  // 00677ED3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00677EDC);  // 00677ED7 call 0x0011EB50
    Push(c, 0x0u);  // 00677EDC push 0x00
    Push(c, 0x0u);  // 00677EDE push 0x00
    Push(c, 0x25635B90u);  // 00677EE0 push 0x25635B90
    c.eax = c.esp + 0x18u;  // 00677EE5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00677EE9 push eax
    Push(c, c.esi);  // 00677EEA push esi
    W32(c.esp + 0x2Cu, 0x1u);  // 00677EEB mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221E4u), 0x00677EF9);  // 00677EF3 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00677EF9 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00677EFC lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00677F00 mov edi, eax
    W32(c.esp + 0x18u, c.ebp);  // 00677F02 mov [esp+0x18], ebp
    CallAt(c, 0x0011D640, 0x00677F0B);  // 00677F06 call 0x0011D640
    c.eax = 0x25635B90u;  // 00677F0B mov eax, 0x25635B90
    Push(c, c.eax);  // 00677F10 push eax
    Push(c, c.ecx);  // 00677F11 push ecx
    c.eax = c.esp;  // 00677F12 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00677F14 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00677F18 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00677F1F);  // 00677F1A call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 00677F1F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00677F24 add esp, 0x08
    if (c.eax != 0) {  // 00677F29 jz 0x00677F30
        c.ecx = c.eax + 0x4u;  // 00677F2B lea ecx, [eax+0x04]
        goto loc_00677F32;  // 00677F2E jmp 0x00677F32
    }
    c.ecx = 0u;  // 00677F30 xor ecx, ecx
loc_00677F32:
    c.eax = 0x62A1800Au;  // 00677F32 mov eax, 0x62A1800A
    Push(c, c.eax);  // 00677F37 push eax
    Push(c, c.ecx);  // 00677F38 push ecx
    c.ecx = R32(c.ecx);  // 00677F39 mov ecx, [ecx]
    c.eax = c.esp;  // 00677F3B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00677F3D mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00677F41 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00677F48);  // 00677F43 call 0x0011E570
    c.ecx = R32(0x921F4Cu);  // 00677F48 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x92Cu);  // 00677F4E mov eax, [ecx+0x92C]
    c.edx = 0u;  // 00677F54 xor edx, edx
    c.esp = c.esp + 0x8u;  // 00677F56 add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00677F5B setnle dl
    c.eax = c.edx;  // 00677F5E mov eax, edx
    if (c.eax != 0) {  // 00677F62 jz 0x00677F7D
        Push(c, 0x8142E8u);  // 00677F64 push 0x8142E8
        Push(c, c.ecx);  // 00677F69 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 00677F6A mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 00677F6D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00677F6F mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 00677F73 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x00677F7A);  // 00677F75 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00677F7A add esp, 0x08
    }
    Push(c, c.ecx);  // 00677F7D push ecx
    c.ecx = c.esp;  // 00677F7E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00677F80 mov [esp+0x10], esp
    Push(c, 0x922E90u);  // 00677F84 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00677F8E);  // 00677F89 call 0x0011D5E0
    Push(c, c.ecx);  // 00677F8E push ecx
    c.eax = c.esp;  // 00677F8F mov eax, esp
    W32(c.eax, 0x1u);  // 00677F91 mov dword ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 00677F97 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00677F9B push ecx
    c.eax = c.esp;  // 00677F9C mov eax, esp
    W32(c.eax, 0x0u);  // 00677F9E mov dword ptr [eax], 0x00
    W32(c.esp + 0x18u, c.esp);  // 00677FA4 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00677FA8 push ecx
    c.eax = c.esp;  // 00677FA9 mov eax, esp
    W32(c.eax, 0x1u);  // 00677FAB mov dword ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 00677FB1 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00677FB5 push ecx
    c.eax = c.esp;  // 00677FB6 mov eax, esp
    W32(c.eax, 0x1u);  // 00677FB8 mov dword ptr [eax], 0x01
    W32(c.esp + 0x20u, c.esp);  // 00677FBE mov [esp+0x20], esp
    Push(c, c.ecx);  // 00677FC2 push ecx
    c.eax = c.esp;  // 00677FC3 mov eax, esp
    W32(c.eax, 0x5u);  // 00677FC5 mov dword ptr [eax], 0x05
    c.edx = R32(0x921F4Cu);  // 00677FCB mov edx, [0x00921F4C]
    W32(c.esp + 0x24u, c.esp);  // 00677FD1 mov [esp+0x24], esp
    Push(c, c.ecx);  // 00677FD5 push ecx
    c.ecx = R32(c.edx + 0x7F8u);  // 00677FD6 mov ecx, [edx+0x7F8]
    c.eax = c.esp;  // 00677FDC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00677FDE mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00677FE2 mov [eax], ecx
    CallAt(c, 0x00145000, 0x00677FE9);  // 00677FE4 call 0x00145000
    Push(c, c.edi);  // 00677FE9 push edi
    CallAt(c, R32(0x9221ECu), 0x00677FF0);  // 00677FEA call [0x009221EC]
    c.esp = c.esp + 0x20u;  // 00677FF0 add esp, 0x20
    Push(c, 0x8149DCu);  // 00677FF3 push 0x8149DC
    c.ecx = c.esp + 0x10u;  // 00677FF8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00678001);  // 00677FFC call 0x0011EB50
    Push(c, 0x0u);  // 00678001 push 0x00
    Push(c, 0x0u);  // 00678003 push 0x00
    Push(c, 0x0u);  // 00678005 push 0x00
    c.edx = c.esp + 0x18u;  // 00678007 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0067800B push edx
    Push(c, c.esi);  // 0067800C push esi
    W32(c.esp + 0x2Cu, 0x2u);  // 0067800D mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221DCu), 0x0067801B);  // 00678015 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0067801B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0067801E lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebp);  // 00678022 mov [esp+0x18], ebp
    CallAt(c, 0x0011D640, 0x0067802B);  // 00678026 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067802B mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00678032 jz 0x00678039
        c.ecx = c.eax + 0x4u;  // 00678034 lea ecx, [eax+0x04]
        goto loc_0067803B;  // 00678037 jmp 0x0067803B
    }
    c.ecx = 0u;  // 00678039 xor ecx, ecx
loc_0067803B:
    Push(c, c.ecx);  // 0067803B push ecx
    c.eax = c.esp;  // 0067803C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0067803E mov [esp+0x10], esp
    Push(c, c.ecx);  // 00678042 push ecx
    W32(c.eax, 0xAu);  // 00678043 mov dword ptr [eax], 0x0A
    c.ecx = R32(c.ecx);  // 00678049 mov ecx, [ecx]
    c.eax = c.esp;  // 0067804B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0067804D mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00678051 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x00678058);  // 00678053 call 0x001A9BF0
    c.eax = R32(0x921F4Cu);  // 00678058 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067805D add esp, 0x08
    if (c.eax != 0) {  // 00678062 jz 0x00678069
        c.ecx = c.eax + 0x4u;  // 00678064 lea ecx, [eax+0x04]
        goto loc_0067806B;  // 00678067 jmp 0x0067806B
    }
    c.ecx = 0u;  // 00678069 xor ecx, ecx
loc_0067806B:
    c.edx = R32(c.ecx);  // 0067806B mov edx, [ecx]
    Push(c, c.ecx);  // 0067806D push ecx
    c.eax = c.esp;  // 0067806E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00678070 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00678074 mov [eax], edx
    CallAt(c, 0x006669A0, 0x0067807B);  // 00678076 call 0x006669A0
    c.eax = R32(0x921F4Cu);  // 0067807B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00678080 add esp, 0x04
    if (c.eax != 0) {  // 00678085 jz 0x0067808C
        c.esi = c.eax + 0x4u;  // 00678087 lea esi, [eax+0x04]
        goto loc_0067808E;  // 0067808A jmp 0x0067808E
    }
    c.esi = 0u;  // 0067808C xor esi, esi
loc_0067808E:
    c.eax = c.esp + 0xCu;  // 0067808E lea eax, [esp+0x0C]
    Push(c, 0x8137BCu);  // 00678092 push 0x8137BC
    Push(c, c.eax);  // 00678097 push eax
    CallAt(c, 0x0011D890, 0x0067809D);  // 00678098 call 0x0011D890
    c.eax = R32(c.eax);  // 0067809D mov eax, [eax]
    c.ecx = R32(c.esi);  // 0067809F mov ecx, [esi]
    Push(c, c.eax);  // 006780A1 push eax
    Push(c, c.ecx);  // 006780A2 push ecx
    CallAt(c, R32(0x9221A4u), 0x006780A9);  // 006780A3 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 006780A9 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 006780AE add esp, 0x10
    if (c.eax != 0) {  // 006780B3 jz 0x006780BA
        c.esi = c.eax + 0x4u;  // 006780B5 lea esi, [eax+0x04]
        goto loc_006780BC;  // 006780B8 jmp 0x006780BC
    }
    c.esi = 0u;  // 006780BA xor esi, esi
loc_006780BC:
    c.ecx = c.esp + 0xCu;  // 006780BC lea ecx, [esp+0x0C]
    Push(c, 0x81486Cu);  // 006780C0 push 0x81486C
    Push(c, c.ecx);  // 006780C5 push ecx
    CallAt(c, 0x0011D890, 0x006780CB);  // 006780C6 call 0x0011D890
    c.eax = R32(c.eax);  // 006780CB mov eax, [eax]
    c.ecx = R32(c.esi);  // 006780CD mov ecx, [esi]
    Push(c, c.eax);  // 006780CF push eax
    Push(c, c.ecx);  // 006780D0 push ecx
    CallAt(c, R32(0x9221A4u), 0x006780D7);  // 006780D1 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006780D7 add esp, 0x10
    Push(c, 0x8149CCu);  // 006780DA push 0x8149CC
    c.ecx = c.esp + 0x10u;  // 006780DF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006780E8);  // 006780E3 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 006780E8 mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x3u);  // 006780EE mov dword ptr [esp+0x18], 0x03
    if (ua != 0) {  // 006780F6 jz 0x006780FD
        c.eax = c.eax + 0x6u;  // 006780F8 add eax, 0x06
        goto loc_006780FF;  // 006780FB jmp 0x006780FF
    }
    c.eax = 0u;  // 006780FD xor eax, eax
loc_006780FF:
    Push(c, c.eax);  // 006780FF push eax
    CallAt(c, R32(0x922320u), 0x00678106);  // 00678100 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00678106 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 00678109 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebp);  // 0067810D mov [esp+0x18], ebp
    CallAt(c, 0x0011D640, 0x00678116);  // 00678111 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00678116 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067811D jz 0x00678124
        c.eax = c.eax + 0x4u;  // 0067811F add eax, 0x04
        goto loc_00678126;  // 00678122 jmp 0x00678126
    }
    c.eax = 0u;  // 00678124 xor eax, eax
loc_00678126:
    c.esi = R32(c.eax);  // 00678126 mov esi, [eax]
    Push(c, 0xCu);  // 00678128 push 0x0C
    CallAt(c, R32(0x922928u), 0x00678130);  // 0067812A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00678130 add esp, 0x04
    if (c.eax != 0) {  // 00678135 jz 0x00678149
        W32(c.eax, 0x7F5BA0u);  // 00678137 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6714A0u);  // 0067813D mov dword ptr [eax+0x04], 0x6714A0
        W32(c.eax + 0x8u, c.esi);  // 00678144 mov [eax+0x08], esi
        goto loc_0067814B;  // 00678147 jmp 0x0067814B
    }
    c.eax = 0u;  // 00678149 xor eax, eax
loc_0067814B:
    Push(c, 0x0u);  // 0067814B push 0x00
    Push(c, c.eax);  // 0067814D push eax
    Push(c, c.esi);  // 0067814E push esi
    Push(c, 0x0u);  // 0067814F push 0x00
    Push(c, 0x0u);  // 00678151 push 0x00
    Push(c, 0x0u);  // 00678153 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067815B);  // 00678155 call [0x0092216C]
    Push(c, 0x3FCCCCCDu);  // 0067815B push 0x3FCCCCCD
    CallAt(c, 0x0011E4F0, 0x00678165);  // 00678160 call 0x0011E4F0
    c.edx = R32(0x921F4Cu);  // 00678165 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 0067816B mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 00678171 push 0x00
    Push(c, c.eax);  // 00678173 push eax
    CallAt(c, R32(0x922820u), 0x0067817A);  // 00678174 call [0x00922820]
    c.ecx = R32(0x921F4Cu);  // 0067817A mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x7F8u);  // 00678180 mov edx, [ecx+0x7F8]
    Push(c, 0x0u);  // 00678186 push 0x00
    Push(c, c.edx);  // 00678188 push edx
    CallAt(c, R32(0x922824u), 0x0067818F);  // 00678189 call [0x00922824]
    Push(c, 0x41000000u);  // 0067818F push 0x41000000
    CallAt(c, 0x0011E4F0, 0x00678199);  // 00678194 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00678199 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x30u;  // 0067819E add esp, 0x30
    if (c.eax != 0) {  // 006781A3 jz 0x006781AA
        c.eax = c.eax + 0x4u;  // 006781A5 add eax, 0x04
        goto loc_006781AC;  // 006781A8 jmp 0x006781AC
    }
    c.eax = 0u;  // 006781AA xor eax, eax
loc_006781AC:
    c.eax = R32(c.eax);  // 006781AC mov eax, [eax]
    Push(c, 0x892F7A7Eu);  // 006781AE push 0x892F7A7E
    Push(c, c.eax);  // 006781B3 push eax
    CallAt(c, R32(0x9221A4u), 0x006781BA);  // 006781B4 call [0x009221A4]
    c.ecx = R32(c.esp + 0x18u);  // 006781BA mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 006781BE add esp, 0x08
    c.edi = Pop(c);  // 006781C1 pop edi
    c.esi = Pop(c);  // 006781C2 pop esi
    W32(c.fs_base, c.ecx);  // 006781C3 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 006781CA pop ebp
    c.esp = c.esp + 0x10u;  // 006781CB add esp, 0x10
    return Ret(c);  // 006781CE ret
}

// BroLvl_troina_EndOn_WaitOnObject_event6_flak88 (006850B0): calls the script interface's Scr_EndOn, Scr_WaitOnObject, the script interface's GScr_GetEntArray ("event6_flak88") (2 times), Scr_WaitFrames, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_troina_FlakGunCrew, the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_SetOrigin, Scr_GetEntArray ("flak_targets"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_EndOn, the script interface's Scr_RandomIntRange, DynArray_Resize, BroLvl_troina_EndOn_EntFlagD4D42A1D, DynArray_Resize, 0x684E20, the script interface's Scr_RandomFloatRange, Scr_Wait, BroLvl_troina_CoverDustFx; in an SEH frame, its script strings released
void BroLvl_troina_EndOn_WaitOnObject_event6_flak88(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006850B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006850B6 push 0xFFFFFFFF
    Push(c, 0x35AC83u);  // 006850B8 push 0x35AC83
    Push(c, c.eax);  // 006850BD push eax
    c.eax = R32(0x921F4Cu);  // 006850BE mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 006850C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006850CA sub esp, 0x24
    Push(c, c.ebx);  // 006850CD push ebx
    Push(c, c.ebp);  // 006850CE push ebp
    c.ebp = 0u;  // 006850CF xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 006850D3 push esi
    Push(c, c.edi);  // 006850D4 push edi
    if (ua != ub) {  // 006850D5 jz 0x006850DC
        c.eax = c.eax + 0x4u;  // 006850D7 add eax, 0x04
        goto loc_006850DE;  // 006850DA jmp 0x006850DE
    }
    c.eax = 0u;  // 006850DC xor eax, eax
loc_006850DE:
    c.eax = R32(c.eax);  // 006850DE mov eax, [eax]
    Push(c, 0x31EEC940u);  // 006850E0 push 0x31EEC940
    Push(c, c.eax);  // 006850E5 push eax
    CallAt(c, R32(0x922188u), 0x006850EC);  // 006850E6 call [0x00922188]
    c.eax = R32(0x921F4Cu);  // 006850EC mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8ECu);  // 006850F1 mov ecx, [eax+0x8EC]
    Push(c, c.ecx);  // 006850F7 push ecx
    CallAt(c, 0x0011E780, 0x006850FD);  // 006850F8 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 006850FD add esp, 0x0C
    Push(c, 0x8154C4u);  // 00685100 push 0x8154C4
    c.ecx = c.esp + 0x18u;  // 00685105 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068510E);  // 00685109 call 0x0011EB50
    Push(c, c.ebp);  // 0068510E push ebp
    Push(c, c.ebp);  // 0068510F push ebp
    Push(c, c.ebp);  // 00685110 push ebp
    c.edx = c.esp + 0x20u;  // 00685111 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00685115 push 0xD786B4C
    Push(c, c.edx);  // 0068511A push edx
    W32(c.esp + 0x50u, c.ebp);  // 0068511B mov [esp+0x50], ebp
    CallAt(c, R32(0x9221C4u), 0x00685125);  // 0068511F call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00685125 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00685128 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0068512B lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0068512F mov esi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 00685131 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0068513A);  // 00685135 call 0x0011D640
    Push(c, c.esi);  // 0068513A push esi
    CallAt(c, R32(0x922214u), 0x00685141);  // 0068513B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00685141 add esp, 0x04
    if (c.eax != 0) goto loc_006851A0;  // 00685146 jnz 0x006851A0
    goto loc_00685150;  // 00685148 jmp 0x00685150
loc_00685150:
    Push(c, 0x8154C4u);  // 00685150 push 0x8154C4
    c.ecx = c.esp + 0x18u;  // 00685155 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068515E);  // 00685159 call 0x0011EB50
    Push(c, c.ebp);  // 0068515E push ebp
    Push(c, c.ebp);  // 0068515F push ebp
    Push(c, c.ebp);  // 00685160 push ebp
    c.eax = c.esp + 0x20u;  // 00685161 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00685165 push 0xD786B4C
    Push(c, c.eax);  // 0068516A push eax
    W32(c.esp + 0x50u, 0x1u);  // 0068516B mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x00685179);  // 00685173 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00685179 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0068517C lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00685180 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 00685182 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0068518B);  // 00685186 call 0x0011D640
    Push(c, 0x1Eu);  // 0068518B push 0x1E
    CallAt(c, 0x0011E540, 0x00685192);  // 0068518D call 0x0011E540
    Push(c, c.esi);  // 00685192 push esi
    CallAt(c, R32(0x922214u), 0x00685199);  // 00685193 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00685199 add esp, 0x08
    if (c.eax == 0) goto loc_00685150;  // 0068519E jz 0x00685150
loc_006851A0:
    c.ecx = R32(0x921F4Cu);  // 006851A0 mov ecx, [0x00921F4C]
    Push(c, 0x3E8u);  // 006851A6 push 0x3E8
    Push(c, c.esi);  // 006851AB push esi
    W32(c.ecx + 0x888u, c.esi);  // 006851AC mov [ecx+0x888], esi
    CallAt(c, R32(0x922B94u), 0x006851B8);  // 006851B2 call [0x00922B94]
    Push(c, c.esi);  // 006851B8 push esi
    CallAt(c, 0x0011DB20, 0x006851BE);  // 006851B9 call 0x0011DB20
    c.edi = c.eax;  // 006851BE mov edi, eax
    c.esp = c.esp + 0xCu;  // 006851C0 add esp, 0x0C
    if (c.edi == c.ebp) {  // 006851C5 jnz 0x006851CC
        c.edi = 0x922E94u;  // 006851C7 mov edi, 0x922E94
    }
    Push(c, 0xD4D42A1Du);  // 006851CC push 0xD4D42A1D
    c.ecx = c.edi;  // 006851D1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006851D8);  // 006851D3 call 0x0011DB70
    if (c.eax == c.ebp) {  // 006851DA jnz 0x006851F7
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006851DC mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 006851E2 mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 006851E6 mov eax, [esp+0x14]
        Push(c, c.eax);  // 006851EA push eax
        Push(c, 0xD4D42A1Du);  // 006851EB push 0xD4D42A1D
        c.ecx = c.edi;  // 006851F0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006851F7);  // 006851F2 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 006851F7 mov byte ptr [eax], 0x00
    c.ecx = R32(0x922E88u);  // 006851FA mov ecx, [0x00922E88]
    Push(c, c.ecx);  // 00685200 push ecx
    Push(c, c.ecx);  // 00685201 push ecx
    c.eax = c.esp;  // 00685202 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00685204 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00685208 mov [eax], esi
    CallAt(c, 0x006841F0, 0x0068520F);  // 0068520A call 0x006841F0
    c.esp = c.esp + 0x8u;  // 0068520F add esp, 0x08
    Push(c, 0x83AB88u);  // 00685212 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00685217 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00685220);  // 0068521B call 0x0011EB50
    LoadSS(c, 0, R32(0x8154C0u));  // 00685220 movss xmm0, dword ptr [0x008154C0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00685228 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8154BCu));  // 0068522E movss xmm0, dword ptr [0x008154BC]
    Push(c, c.ebp);  // 00685236 push ebp
    c.edx = c.esp + 0x2Cu;  // 00685237 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0068523B push edx
    c.eax = c.esp + 0x1Cu;  // 0068523C lea eax, [esp+0x1C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00685240 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FA968u));  // 00685246 movss xmm0, dword ptr [0x007FA968]
    Push(c, c.eax);  // 0068524E push eax
    W32(c.esp + 0x48u, 0x2u);  // 0068524F mov dword ptr [esp+0x48], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00685257 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222F0u), 0x00685263);  // 0068525D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00685263 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00685266 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0068526A mov edi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 0068526C mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00685275);  // 00685270 call 0x0011D640
    LoadSS(c, 0, R32(0x8154C0u));  // 00685275 movss xmm0, dword ptr [0x008154C0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0068527D movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8154BCu));  // 00685283 movss xmm0, dword ptr [0x008154BC]
    c.edx = R32(c.esp + 0x28u);  // 0068528B mov edx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 0068528F sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00685292 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FA968u));  // 00685298 movss xmm0, dword ptr [0x007FA968]
    c.eax = R32(c.esp + 0x38u);  // 006852A0 mov eax, [esp+0x38]
    c.ecx = c.esp;  // 006852A4 mov ecx, esp
    W32(c.ecx, c.edx);  // 006852A6 mov [ecx], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006852A8 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 006852AE mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 006852B2 mov [ecx+0x04], eax
    Push(c, c.edi);  // 006852B5 push edi
    W32(c.ecx + 0x8u, c.edx);  // 006852B6 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x006852BF);  // 006852B9 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 006852BF add esp, 0x10
    W32(c.esp + 0x1Cu, c.ebp);  // 006852C2 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006852C6 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 006852CA mov [esp+0x24], ebp
    c.ebx = 0x3u;  // 006852CE mov ebx, 0x03
    Push(c, 0x8154ACu);  // 006852D3 push 0x8154AC
    c.ecx = c.esp + 0x18u;  // 006852D8 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebx);  // 006852DC mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x006852E5);  // 006852E0 call 0x0011EB50
    Push(c, c.ebp);  // 006852E5 push ebp
    c.ecx = c.esp + 0x20u;  // 006852E6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006852EA push ecx
    c.eax = 0x2D36ED4Eu;  // 006852EB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006852F0 push eax
    c.edx = c.esp + 0x20u;  // 006852F1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006852F5 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 006852F6 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011F5D0, 0x00685300);  // 006852FB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00685300 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00685303 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00685307 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00685310);  // 0068530B call 0x0011D640
    Push(c, 0xCu);  // 00685310 push 0x0C
    CallAt(c, R32(0x922928u), 0x00685318);  // 00685312 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00685318 add esp, 0x04
    if (c.eax != c.ebp) {  // 0068531D jz 0x00685331
        W32(c.eax, 0x7F5BA0u);  // 0068531F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6787F0u);  // 00685325 mov dword ptr [eax+0x04], 0x6787F0
        W32(c.eax + 0x8u, c.esi);  // 0068532C mov [eax+0x08], esi
        goto loc_00685333;  // 0068532F jmp 0x00685333
    }
    c.eax = 0u;  // 00685331 xor eax, eax
loc_00685333:
    Push(c, c.ebp);  // 00685333 push ebp
    Push(c, c.eax);  // 00685334 push eax
    Push(c, c.esi);  // 00685335 push esi
    Push(c, c.ebp);  // 00685336 push ebp
    Push(c, c.ebp);  // 00685337 push ebp
    Push(c, c.ebp);  // 00685338 push ebp
    CallAt(c, R32(0x92216Cu), 0x0068533F);  // 00685339 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068533F mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x888u);  // 00685344 mov eax, [eax+0x888]
    Push(c, 0x6730AE8u);  // 0068534A push 0x6730AE8
    Push(c, c.eax);  // 0068534F push eax
    CallAt(c, R32(0x922188u), 0x00685356);  // 00685350 call [0x00922188]
    c.esp = c.esp + 0x20u;  // 00685356 add esp, 0x20
    c.esp = c.esp;  // 00685359 lea esp, [esp]
loc_00685360:
    c.ecx = R32(c.esp + 0x24u);  // 00685360 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00685364 push ecx
    Push(c, c.ebp);  // 00685365 push ebp
    CallAt(c, R32(0x922234u), 0x0068536C);  // 00685366 call [0x00922234]
    c.edi = c.eax;  // 0068536C mov edi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 0068536E mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00685372 add esp, 0x08
    if (c.edi >= c.eax) {  // 00685377 jb 0x0068538A
        c.eax = c.edi + 0x4u;  // 00685379 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0068537C push eax
        c.ecx = c.edi + 0x1u;  // 0068537D lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00685380 push ecx
        c.ecx = c.esp + 0x24u;  // 00685381 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0068538A);  // 00685385 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0068538A mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0068538E push ecx
    c.eax = c.edx + c.edi * 4;  // 0068538F lea eax, [edx+edi*4]
    c.eax = R32(c.eax);  // 00685392 mov eax, [eax]
    c.ecx = c.esp;  // 00685394 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00685396 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0068539A push ecx
    W32(c.ecx, c.eax);  // 0068539B mov [ecx], eax
    c.eax = c.esp;  // 0068539D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0068539F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006853A3 mov [eax], esi
    CallAt(c, 0x0066DC40, 0x006853AA);  // 006853A5 call 0x0066DC40
    c.eax = R32(c.esp + 0x2Cu);  // 006853AA mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006853AE add esp, 0x08
    if (c.eax <= c.ebp) {  // 006853B3 jnbe 0x006853C2
        Push(c, 0x4u);  // 006853B5 push 0x04
        Push(c, 0x1u);  // 006853B7 push 0x01
        c.ecx = c.esp + 0x24u;  // 006853B9 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006853C2);  // 006853BD call 0x00015A90
    }
    Push(c, c.ecx);  // 006853C2 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006853C3 mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 006853C7 mov edx, [ecx]
    c.eax = c.esp;  // 006853C9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006853CB mov [esp+0x1C], esp
    Push(c, c.ecx);  // 006853CF push ecx
    W32(c.eax, c.edx);  // 006853D0 mov [eax], edx
    c.eax = c.esp;  // 006853D2 mov eax, esp
    W32(c.eax, c.esi);  // 006853D4 mov [eax], esi
    c.eax = c.esp + 0x1Bu;  // 006853D6 lea eax, [esp+0x1B]
    W32(c.esp + 0x20u, c.esp);  // 006853DA mov [esp+0x20], esp
    Push(c, c.eax);  // 006853DE push eax
    CallAt(c, 0x00684E20, 0x006853E4);  // 006853DF call 0x00684E20
    Push(c, 0x41000000u);  // 006853E4 push 0x41000000
    Push(c, 0x40800000u);  // 006853E9 push 0x40800000
    CallAt(c, R32(0x922238u), 0x006853F4);  // 006853EE call [0x00922238]
    FstpF(c, c.esp + 0x28u);  // 006853F4 fstp [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 006853F8 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 006853FC push ecx
    CallAt(c, 0x0011E4F0, 0x00685402);  // 006853FD call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00685402 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00685407 add esp, 0x18
    if (c.eax != c.ebp) {  // 0068540C jz 0x00685413
        c.eax = c.eax + 0x4u;  // 0068540E add eax, 0x04
        goto loc_00685415;  // 00685411 jmp 0x00685415
    }
    c.eax = 0u;  // 00685413 xor eax, eax
loc_00685415:
    c.edx = R32(c.eax);  // 00685415 mov edx, [eax]
    Push(c, c.ecx);  // 00685417 push ecx
    c.ecx = c.esp;  // 00685418 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068541A mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0068541E mov [ecx], edx
    CallAt(c, 0x00674710, 0x00685425);  // 00685420 call 0x00674710
    c.esp = c.esp + 0x4u;  // 00685425 add esp, 0x04
    goto loc_00685360;  // 00685428 jmp 0x00685360
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00671070) { decomp::BroLvl_troina_Event4aCollapse(ctx); }
DECOMP_FUNC(00677E60) { decomp::BroLvl_troina_RubbleCollapse(ctx); }
DECOMP_FUNC(006850B0) { decomp::BroLvl_troina_EndOn_WaitOnObject_event6_flak88(ctx); }
