// script / ORAN mission section, agent 1 round 72: oran level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_WaitTill_4664A0 (004664A0): a piece of FUN_00466420 (+0x80); calls Scr_WaitTill
void BroLvl_oran_WaitTill_4664A0(X86Context& c) {
    c.eax = 0x32304Cu;  // 004664A0 mov eax, 0x32304C
    Push(c, c.eax);  // 004664A5 push eax
    Push(c, c.ecx);  // 004664A6 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004664A7 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004664AB mov eax, esp
    W32(c.eax, c.ecx);  // 004664AD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004664B4);  // 004664AF call 0x0011E570
    c.eax = R32(0x921D04u);  // 004664B4 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8B8u);  // 004664B9 mov ecx, [eax+0x8B8]
    c.esp = c.esp + 0x8u;  // 004664BF add esp, 0x08
    c.ecx = c.ecx + 1u;  // 004664C2 inc ecx
    W32(c.eax + 0x8B8u, c.ecx);  // 004664C3 mov [eax+0x8B8], ecx
    return Ret(c);  // 004664C9 ret
}

// BroLvl_oran_WaitTill_466540 (00466540): calls Scr_WaitTill; the script interface's 0x9224C8
void BroLvl_oran_WaitTill_466540(X86Context& c) {
    Push(c, c.esi);  // 00466540 push esi
    c.esi = R32(c.esp + 0x8u);  // 00466541 mov esi, [esp+0x08]
    c.eax = 0x6730AE8u;  // 00466545 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0046654A push eax
    Push(c, c.ecx);  // 0046654B push ecx
    c.eax = c.esp;  // 0046654C mov eax, esp
    W32(c.eax, c.esi);  // 0046654E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00466555);  // 00466550 call 0x0011E570
    Push(c, c.esi);  // 00466555 push esi
    CallAt(c, R32(0x9224C8u), 0x0046655C);  // 00466556 call [0x009224C8]
    c.esp = c.esp + 0xCu;  // 0046655C add esp, 0x0C
    c.esi = Pop(c);  // 0046655F pop esi
    return Ret(c);  // 00466560 ret
}

// BroLvl_oran_Event2GateExplode_RunOn_471ED0 (00471ED0): a piece of BroLvl_oran_Event2GateExplode (+0x1E0); the texts ORA_E01L20_BLO_WeGotCompa; calls ScriptString_FromText, FUN_00470fe0
void BroLvl_oran_Event2GateExplode_RunOn_471ED0(X86Context& c) {
    Push(c, c.ecx);  // 00471ED0 push ecx
    Push(c, c.ecx);  // 00471ED1 push ecx
    c.ecx = c.esp;  // 00471ED2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00471ED4 mov [esp+0x04], esp
    Push(c, 0x7F98C0u);  // 00471ED8 push 0x7F98C0
    CallAt(c, 0x0011EB50, 0x00471EE2);  // 00471EDD call 0x0011EB50
    Push(c, c.ecx);  // 00471EE2 push ecx
    c.ecx = R32(0x921D04u);  // 00471EE3 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00471EE9 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00471EEF mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00471EF1 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00471EF5 mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00471EFC);  // 00471EF7 call 0x00470FE0
    c.esp = c.esp + 0xCu;  // 00471EFC add esp, 0x0C
    return Ret(c);  // 00471EFF ret
}

// BroLvl_oran_RandomBoneHits_RunOn_4778B0 (004778B0): a piece of BroLvl_oran_RandomBoneHits (+0x300); the texts ORA_E02L10_HAW_AlrightMen; calls ScriptString_FromText, FUN_00474fa0
void BroLvl_oran_RandomBoneHits_RunOn_4778B0(X86Context& c) {
    Push(c, c.ecx);  // 004778B0 push ecx
    Push(c, c.ecx);  // 004778B1 push ecx
    c.ecx = c.esp;  // 004778B2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004778B4 mov [esp+0x04], esp
    Push(c, 0x7F9D24u);  // 004778B8 push 0x7F9D24
    CallAt(c, 0x0011EB50, 0x004778C2);  // 004778BD call 0x0011EB50
    Push(c, c.ecx);  // 004778C2 push ecx
    c.ecx = R32(0x921D04u);  // 004778C3 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 004778C9 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 004778CF mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004778D1 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 004778D5 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x004778DC);  // 004778D7 call 0x00474FA0
    c.esp = c.esp + 0xCu;  // 004778DC add esp, 0x0C
    return Ret(c);  // 004778DF ret
}

// BroLvl_oran_RunOn_47DBE0 (0047DBE0): a piece of FUN_0047db50 (+0x90); calls FUN_00474790
void BroLvl_oran_RunOn_47DBE0(X86Context& c) {
    Push(c, c.ecx);  // 0047DBE0 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0047DBE1 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0xCu);  // 0047DBE9 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0047DBED mov edx, [esp+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 0047DBF1 movss [esp], xmm0
    c.eax = R32(c.esp);  // 0047DBF6 mov eax, [esp]
    Push(c, c.eax);  // 0047DBF9 push eax
    Push(c, c.ecx);  // 0047DBFA push ecx
    Push(c, c.ecx);  // 0047DBFB push ecx
    c.eax = c.esp;  // 0047DBFC mov eax, esp
    W32(c.eax, c.edx);  // 0047DBFE mov [eax], edx
    CallAt(c, 0x00474790, 0x0047DC05);  // 0047DC00 call 0x00474790
    c.esp = c.esp + 0x10u;  // 0047DC05 add esp, 0x10
    return Ret(c);  // 0047DC08 ret
}

// BroLvl_oran_WaitLoop_481F29 (00481F29): a piece of FUN_00481e70 (+0xB9); calls BroLvl_oran_PlaneTurretFire, Scr_Wait; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitLoop_481F29(X86Context& c) {
    c.esp = c.esp;  // 00481F29 lea esp, [esp]
loc_00481F30:
    Push(c, c.ecx);  // 00481F30 push ecx
    c.eax = c.esp;  // 00481F31 mov eax, esp
    W32(c.eax, c.esi);  // 00481F33 mov [eax], esi
    CallAt(c, 0x00467690, 0x00481F3A);  // 00481F35 call 0x00467690
    Push(c, 0x3E19999Au);  // 00481F3A push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x00481F44);  // 00481F3F call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00481F44 add esp, 0x08
    goto loc_00481F30;  // 00481F47 jmp 0x00481F30
}

// BroLvl_oran_RunOn_491360 (00491360): a piece of FUN_00491240 (+0x120); calls sub_0048F680
void BroLvl_oran_RunOn_491360(X86Context& c) {
    Push(c, c.ecx);  // 00491360 push ecx
    c.eax = c.esp;  // 00491361 mov eax, esp
    Push(c, c.ecx);  // 00491363 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00491364 mov ecx, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00491368 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0049136B mov eax, esp
    W32(c.eax, c.ecx);  // 0049136D mov [eax], ecx
    CallAt(c, 0x0048F680, 0x00491374);  // 0049136F call 0x0048F680
    c.esp = c.esp + 0x8u;  // 00491374 add esp, 0x08
    return Ret(c);  // 00491377 ret
}

// BroLvl_oran_WaitFramesLoop_46BC80 (0046BC80): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_oran_WaitFramesLoop_46BC80(X86Context& c) {
loc_0046BC80:
    Push(c, 0x0u);  // 0046BC80 push 0x00
    CallAt(c, 0x0011E540, 0x0046BC87);  // 0046BC82 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0046BC87 add esp, 0x04
    goto loc_0046BC80;  // 0046BC8A jmp 0x0046BC80
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004664A0) { decomp::BroLvl_oran_WaitTill_4664A0(ctx); }
DECOMP_FUNC(00466540) { decomp::BroLvl_oran_WaitTill_466540(ctx); }
DECOMP_FUNC(00471ED0) { decomp::BroLvl_oran_Event2GateExplode_RunOn_471ED0(ctx); }
DECOMP_FUNC(004778B0) { decomp::BroLvl_oran_RandomBoneHits_RunOn_4778B0(ctx); }
DECOMP_FUNC(0047DBE0) { decomp::BroLvl_oran_RunOn_47DBE0(ctx); }
DECOMP_FUNC(00481F29) { decomp::BroLvl_oran_WaitLoop_481F29(ctx); }
DECOMP_FUNC(00491360) { decomp::BroLvl_oran_RunOn_491360(ctx); }
DECOMP_FUNC(0046BC80) { decomp::BroLvl_oran_WaitFramesLoop_46BC80(ctx); }
