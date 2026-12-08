// The front end's menu setup functions (FE_Setup*Menu): each finds the pictures and texts of its panel by name and
// keeps them in its menu object, and makes the copies of text items it needs (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses (the
// element methods are called through their vtables, as the game does), and the branches are the game's.
// Callees: Panel_FindPicture 0x321650 and Panel_FindText 0x3215C0 (a name in ebx or on the stack), Heap_AllocAligned
// 0x42C10, UIText_Construct 0x320690 (a copy of a text item), Panel_SetLayer 0x310070, sprintf 0x1EE901.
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

// FE_SetupChapterMenu: the chapter select menu (stack argument; its panel in eax, kept at +0x34, nothing done without one): the background, each chapter's pictures (chapter%i, chapter%iD, lock%i) and texts (chaptername%i, title%i, quote%i), names made with sprintf, and a copy of the Helpbar text (0x98 bytes, UIText_Construct)
void FE_SetupChapterMenu(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 00324F70 sub esp, 0x1C
    Push(c, c.ebp);  // 00324F73 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 00324F74 mov ebp, [esp+0x24]
    Push(c, c.edi);  // 00324F78 push edi
    c.edi = c.eax;  // 00324F79 mov edi, eax
    ua = c.edi;
    W32(c.ebp + 0x34u, c.edi);  // 00324F7D mov [ebp+0x34], edi
    if (ua == 0) goto loc_003251FB;  // 00324F80 jz 0x003251FB
    Push(c, c.esi);  // 00324F86 push esi
    Push(c, 0x2u);  // 00324F87 push 0x02
    CallAt(c, 0x00310070, 0x00324F8E);  // 00324F89 call 0x00310070
    c.eax = R32(c.ebp + 0x34u);  // 00324F8E mov eax, [ebp+0x34]
    Push(c, 0x82AB54u);  // 00324F91 push 0x82AB54
    CallAt(c, 0x00321650, 0x00324F9B);  // 00324F96 call 0x00321650
    W32(c.ebp + 0x18Cu, c.eax);  // 00324F9B mov [ebp+0x18C], eax
    c.eax = 0xFFFFFEE4u;  // 00324FA1 mov eax, 0xFFFFFEE4
    c.eax = c.eax - c.ebp;  // 00324FA6 sub eax, ebp
    W32(c.esp + 0x2Cu, 0x0u);  // 00324FA8 mov dword ptr [esp+0x2C], 0x00
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 00324FB0 mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 00324FB5 mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 00324FBA mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 00324FBF mov byte ptr [esp+0x0F], 0xFF
    c.esi = c.ebp + 0x11Cu;  // 00324FC4 lea esi, [ebp+0x11C]
    W32(c.esp + 0x10u, c.eax);  // 00324FCA mov [esp+0x10], eax
    Push(c, c.ebx);  // 00324FCE push ebx
loc_00324FD0:
    c.edi = R32(c.esp + 0x30u);  // 00324FD0 mov edi, [esp+0x30]
    c.edi = c.edi + 1u;  // 00324FD4 inc edi
    Push(c, c.edi);  // 00324FD5 push edi
    c.eax = c.esp + 0x1Cu;  // 00324FD6 lea eax, [esp+0x1C]
    Push(c, 0x82AB4Cu);  // 00324FDA push 0x82AB4C
    Push(c, c.eax);  // 00324FDF push eax
    CallAt(c, 0x001EE901, 0x00324FE5);  // 00324FE0 call 0x001EE901
    c.eax = R32(c.ebp + 0x34u);  // 00324FE5 mov eax, [ebp+0x34]
    c.esp = c.esp + 0xCu;  // 00324FE8 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00324FEB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00324FEF push ecx
    CallAt(c, 0x00321650, 0x00324FF5);  // 00324FF0 call 0x00321650
    W32(c.esi - 0xE0u, c.eax);  // 00324FF5 mov [esi-0xE0], eax
    c.edx = R32(c.eax);  // 00324FFB mov edx, [eax]
    Push(c, 0x0u);  // 00324FFD push 0x00
    c.ecx = c.eax;  // 00324FFF mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x00325004);  // 00325001 call [edx+0x7C]
    Push(c, c.edi);  // 00325004 push edi
    c.eax = c.esp + 0x1Cu;  // 00325005 lea eax, [esp+0x1C]
    Push(c, 0x82AB40u);  // 00325009 push 0x82AB40
    Push(c, c.eax);  // 0032500E push eax
    CallAt(c, 0x001EE901, 0x00325014);  // 0032500F call 0x001EE901
    c.eax = R32(c.ebp + 0x34u);  // 00325014 mov eax, [ebp+0x34]
    c.esp = c.esp + 0xCu;  // 00325017 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0032501A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0032501E push ecx
    CallAt(c, 0x00321650, 0x00325024);  // 0032501F call 0x00321650
    Push(c, c.edi);  // 00325024 push edi
    c.edx = c.esp + 0x1Cu;  // 00325025 lea edx, [esp+0x1C]
    Push(c, 0x82AB34u);  // 00325029 push 0x82AB34
    Push(c, c.edx);  // 0032502E push edx
    W32(c.esi - 0xA8u, c.eax);  // 0032502F mov [esi-0xA8], eax
    CallAt(c, 0x001EE901, 0x0032503A);  // 00325035 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0032503A add esp, 0x0C
    c.eax = c.esp + 0x18u;  // 0032503D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00325041 push eax
    c.eax = R32(c.ebp + 0x34u);  // 00325042 mov eax, [ebp+0x34]
    CallAt(c, 0x00321650, 0x0032504A);  // 00325045 call 0x00321650
    W32(c.esi - 0x70u, c.eax);  // 0032504A mov [esi-0x70], eax
    c.edx = R32(c.eax);  // 0032504D mov edx, [eax]
    Push(c, 0x0u);  // 0032504F push 0x00
    c.ecx = c.eax;  // 00325051 mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x00325056);  // 00325053 call [edx+0x7C]
    Push(c, c.edi);  // 00325056 push edi
    c.eax = c.esp + 0x1Cu;  // 00325057 lea eax, [esp+0x1C]
    Push(c, 0x82AB24u);  // 0032505B push 0x82AB24
    Push(c, c.eax);  // 00325060 push eax
    CallAt(c, 0x001EE901, 0x00325066);  // 00325061 call 0x001EE901
    c.ecx = R32(c.ebp + 0x34u);  // 00325066 mov ecx, [ebp+0x34]
    c.esp = c.esp + 0xCu;  // 00325069 add esp, 0x0C
    Push(c, c.ecx);  // 0032506C push ecx
    c.ebx = c.esp + 0x1Cu;  // 0032506D lea ebx, [esp+0x1C]
    CallAt(c, 0x003215C0, 0x00325076);  // 00325071 call 0x003215C0
    Push(c, c.edi);  // 00325076 push edi
    c.edx = c.ebx;  // 00325077 mov edx, ebx
    Push(c, 0x82AB1Cu);  // 00325079 push 0x82AB1C
    Push(c, c.edx);  // 0032507E push edx
    W32(c.esi - 0x38u, c.eax);  // 0032507F mov [esi-0x38], eax
    CallAt(c, 0x001EE901, 0x00325087);  // 00325082 call 0x001EE901
    c.eax = R32(c.ebp + 0x34u);  // 00325087 mov eax, [ebp+0x34]
    c.esp = c.esp + 0xCu;  // 0032508A add esp, 0x0C
    Push(c, c.eax);  // 0032508D push eax
    CallAt(c, 0x003215C0, 0x00325093);  // 0032508E call 0x003215C0
    Push(c, c.edi);  // 00325093 push edi
    c.ecx = c.ebx;  // 00325094 mov ecx, ebx
    Push(c, 0x82AB14u);  // 00325096 push 0x82AB14
    Push(c, c.ecx);  // 0032509B push ecx
    W32(c.esi, c.eax);  // 0032509C mov [esi], eax
    CallAt(c, 0x001EE901, 0x003250A3);  // 0032509E call 0x001EE901
    c.edx = R32(c.ebp + 0x34u);  // 003250A3 mov edx, [ebp+0x34]
    c.esp = c.esp + 0xCu;  // 003250A6 add esp, 0x0C
    Push(c, c.edx);  // 003250A9 push edx
    CallAt(c, 0x003215C0, 0x003250AF);  // 003250AA call 0x003215C0
    c.ecx = R32(c.esi - 0x38u);  // 003250AF mov ecx, [esi-0x38]
    c.edx = R32(c.esp + 0x30u);  // 003250B2 mov edx, [esp+0x30]
    Push(c, 0x0u);  // 003250B6 push 0x00
    Push(c, c.ecx);  // 003250B8 push ecx
    W32(c.esi + 0x38u, c.eax);  // 003250B9 mov [esi+0x38], eax
    c.eax = R32(c.ebp);  // 003250BC mov eax, [ebp]
    Push(c, c.edx);  // 003250BF push edx
    c.ecx = c.ebp;  // 003250C0 mov ecx, ebp
    CallAt(c, R32(c.eax + 0x4u), 0x003250C5);  // 003250C2 call [eax+0x04]
    Push(c, c.edi);  // 003250C5 push edi
    c.eax = c.ebx;  // 003250C6 mov eax, ebx
    Push(c, 0x82AB74u);  // 003250C8 push 0x82AB74
    Push(c, c.eax);  // 003250CD push eax
    CallAt(c, 0x001EE901, 0x003250D3);  // 003250CE call 0x001EE901
    c.ecx = R32(c.esp + 0x20u);  // 003250D3 mov ecx, [esp+0x20]
    c.edx = R32(c.ebp + 0x4u);  // 003250D7 mov edx, [ebp+0x04]
    c.ebx = c.ecx + c.esi * 1;  // 003250DA lea ebx, [ecx+esi*1]
    c.ecx = R32(c.ebx + c.edx * 1);  // 003250DD mov ecx, [ebx+edx*1]
    c.eax = R32(c.ecx);  // 003250E0 mov eax, [ecx]
    c.esp = c.esp + 0xCu;  // 003250E2 add esp, 0x0C
    c.edx = c.esp + 0x18u;  // 003250E5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 003250E9 push edx
    CallAt(c, R32(c.eax + 0x30u), 0x003250ED);  // 003250EA call [eax+0x30]
    c.eax = R32(c.esp + 0x30u);  // 003250ED mov eax, [esp+0x30]
    Push(c, c.eax);  // 003250F1 push eax
    c.ecx = c.esp + 0x1Cu;  // 003250F2 lea ecx, [esp+0x1C]
    Push(c, 0x82AB60u);  // 003250F6 push 0x82AB60
    Push(c, c.ecx);  // 003250FB push ecx
    CallAt(c, 0x001EE901, 0x00325101);  // 003250FC call 0x001EE901
    c.ecx = R32(c.esi);  // 00325101 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 00325103 mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 00325105 add esp, 0x0C
    c.eax = c.esp + 0x18u;  // 00325108 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0032510C push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00325110);  // 0032510D call [edx+0x6C]
    c.ecx = R32(c.esi);  // 00325110 mov ecx, [esi]
    c.eax = R32(c.esp + 0x10u);  // 00325112 mov eax, [esp+0x10]
    c.edx = R32(c.ecx);  // 00325116 mov edx, [ecx]
    Push(c, c.eax);  // 00325118 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0032511F);  // 00325119 call [edx+0x90]
    c.ecx = R32(c.esi + 0x38u);  // 0032511F mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 00325122 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 00325124 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x0032512C);  // 00325129 call [edx+0x78]
    c.eax = R32(c.esp + 0x30u);  // 0032512C mov eax, [esp+0x30]
    if (c.eax != 0xDu) {  // 00325133 jz 0x00325142
        c.edx = R32(c.ebp + 0x4u);  // 00325135 mov edx, [ebp+0x04]
        c.edx = R32(c.ebx + c.edx * 1);  // 00325138 mov edx, [ebx+edx*1]
        c.ecx = c.eax + 0x1u;  // 0032513B lea ecx, [eax+0x01]
        W16(c.edx + 0xEu, uint16_t((c.ecx & 0xFFFF)));  // 0032513E mov word ptr [edx+0x0E], cx
    }
    if (c.eax != 0) {  // 00325144 jz 0x00325151
        c.ecx = R32(c.ebp + 0x4u);  // 00325146 mov ecx, [ebp+0x04]
        c.edx = R32(c.ebx + c.ecx * 1);  // 00325149 mov edx, [ebx+ecx*1]
        c.eax = c.eax - 1u;  // 0032514C dec eax
        W16(c.edx + 0xCu, uint16_t((c.eax & 0xFFFF)));  // 0032514D mov word ptr [edx+0x0C], ax
    }
    c.esi = c.esi + 0x4u;  // 00325151 add esi, 0x04
    ua = c.edi; ub = 0xEu;
    W32(c.esp + 0x30u, c.edi);  // 00325157 mov [esp+0x30], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00324FD0;  // 0032515B jl 0x00324FD0
    c.eax = R32(c.ebp + 0x34u);  // 00325161 mov eax, [ebp+0x34]
    Push(c, c.eax);  // 00325164 push eax
    c.ebx = 0x82CBD0u;  // 00325165 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x0032516F);  // 0032516A call 0x003215C0
    Push(c, 0x98u);  // 0032516F push 0x98
    c.esi = c.eax;  // 00325174 mov esi, eax
    CallAt(c, 0x00042C10, 0x0032517B);  // 00325176 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032517B add esp, 0x04
    c.edi = c.eax;  // 0032517E mov edi, eax
    ua = c.edi;
    c.ebx = Pop(c);  // 00325182 pop ebx
    if (ua != 0) {  // 00325183 jz 0x003251DC
        c.edx = R32(c.esi);  // 00325185 mov edx, [esi]
        c.eax = c.esp + 0x2Cu;  // 00325187 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0032518B push eax
        c.ecx = c.esi;  // 0032518C mov ecx, esi
        CallAt(c, R32(c.edx + 0xB4u), 0x00325194);  // 0032518E call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00325194 mov ecx, [eax]
        c.edx = R32(c.esi);  // 00325196 mov edx, [esi]
        Push(c, c.ecx);  // 00325198 push ecx
        c.ecx = c.esi;  // 00325199 mov ecx, esi
        CallAt(c, R32(c.edx + 0xA4u), 0x003251A1);  // 0032519B call [edx+0xA4]
        c.eax = R32(c.esi);  // 003251A1 mov eax, [esi]
        Push(c, c.ecx);  // 003251A3 push ecx
        FstpF(c, c.esp);  // 003251A4 fstp [esp]
        Push(c, 0x0u);  // 003251A7 push 0x00
        Push(c, 0x0u);  // 003251A9 push 0x00
        c.ecx = c.esi;  // 003251AB mov ecx, esi
        CallAt(c, R32(c.eax + 0xCCu), 0x003251B3);  // 003251AD call [eax+0xCC]
        c.edx = R32(c.esi);  // 003251B3 mov edx, [esi]
        Push(c, c.ecx);  // 003251B5 push ecx
        c.ecx = c.esi;  // 003251B6 mov ecx, esi
        FstpF(c, c.esp);  // 003251B8 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x003251C1);  // 003251BB call [edx+0xC8]
        c.eax = R32(c.esi);  // 003251C1 mov eax, [esi]
        Push(c, c.ecx);  // 003251C3 push ecx
        c.ecx = c.esi;  // 003251C4 mov ecx, esi
        FstpF(c, c.esp);  // 003251C6 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x003251CF);  // 003251C9 call [eax+0xB0]
        Push(c, c.eax);  // 003251CF push eax
        Push(c, c.edi);  // 003251D0 push edi
        c.ecx = 0u;  // 003251D1 xor ecx, ecx
        c.edx = 0u;  // 003251D3 xor edx, edx
        CallAt(c, 0x00320690, 0x003251DA);  // 003251D5 call 0x00320690
        goto loc_003251DE;  // 003251DA jmp 0x003251DE
    }
    c.eax = 0u;  // 003251DC xor eax, eax
loc_003251DE:
    W32(c.ebp + 0x38u, c.eax);  // 003251DE mov [ebp+0x38], eax
    c.edx = R32(c.eax);  // 003251E1 mov edx, [eax]
    Push(c, 0x1u);  // 003251E3 push 0x01
    c.ecx = c.eax;  // 003251E5 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003251ED);  // 003251E7 call [edx+0x13C]
    c.ecx = R32(c.ebp + 0x38u);  // 003251ED mov ecx, [ebp+0x38]
    c.eax = R32(c.ecx);  // 003251F0 mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 003251F2 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x003251FA);  // 003251F7 call [eax+0x6C]
    c.esi = Pop(c);  // 003251FA pop esi
loc_003251FB:
    c.edi = Pop(c);  // 003251FB pop edi
    c.ebp = Pop(c);  // 003251FC pop ebp
    c.esp = c.esp + 0x1Cu;  // 003251FD add esp, 0x1C
    return Ret(c, 0x4);  // 00325200 ret 0x04
}

// FE_SetupAutosaveMenu: the profile slot menu (esi; its panel in eax, kept at +0x3C): the texts Profile1 to Profile4 put in its slots 0 to 3 through its vtable (+4), and a copy of the Helpbar text
void FE_SetupAutosaveMenu(X86Context& c) {
    Push(c, c.ecx);  // 00325210 push ecx
    Push(c, c.ebx);  // 00325211 push ebx
    Push(c, c.edi);  // 00325212 push edi
    c.edi = c.eax;  // 00325213 mov edi, eax
    Push(c, 0x2u);  // 00325215 push 0x02
    W32(c.esi + 0x3Cu, c.edi);  // 00325217 mov [esi+0x3C], edi
    CallAt(c, 0x00310070, 0x0032521F);  // 0032521A call 0x00310070
    c.eax = R32(c.esi + 0x3Cu);  // 0032521F mov eax, [esi+0x3C]
    c.edi = R32(c.esi);  // 00325222 mov edi, [esi]
    Push(c, 0x0u);  // 00325224 push 0x00
    Push(c, c.eax);  // 00325226 push eax
    c.ebx = 0x82AEB4u;  // 00325227 mov ebx, 0x82AEB4
    CallAt(c, 0x003215C0, 0x00325231);  // 0032522C call 0x003215C0
    Push(c, c.eax);  // 00325231 push eax
    Push(c, 0x0u);  // 00325232 push 0x00
    c.ecx = c.esi;  // 00325234 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00325239);  // 00325236 call [edi+0x04]
    c.ecx = R32(c.esi + 0x3Cu);  // 00325239 mov ecx, [esi+0x3C]
    c.edi = R32(c.esi);  // 0032523C mov edi, [esi]
    Push(c, 0x0u);  // 0032523E push 0x00
    Push(c, c.ecx);  // 00325240 push ecx
    c.ebx = 0x82AEA8u;  // 00325241 mov ebx, 0x82AEA8
    CallAt(c, 0x003215C0, 0x0032524B);  // 00325246 call 0x003215C0
    Push(c, c.eax);  // 0032524B push eax
    Push(c, 0x1u);  // 0032524C push 0x01
    c.ecx = c.esi;  // 0032524E mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00325253);  // 00325250 call [edi+0x04]
    c.edx = R32(c.esi + 0x3Cu);  // 00325253 mov edx, [esi+0x3C]
    c.edi = R32(c.esi);  // 00325256 mov edi, [esi]
    Push(c, 0x0u);  // 00325258 push 0x00
    Push(c, c.edx);  // 0032525A push edx
    c.ebx = 0x82AE9Cu;  // 0032525B mov ebx, 0x82AE9C
    CallAt(c, 0x003215C0, 0x00325265);  // 00325260 call 0x003215C0
    Push(c, c.eax);  // 00325265 push eax
    Push(c, 0x2u);  // 00325266 push 0x02
    c.ecx = c.esi;  // 00325268 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032526D);  // 0032526A call [edi+0x04]
    c.eax = R32(c.esi + 0x3Cu);  // 0032526D mov eax, [esi+0x3C]
    c.edi = R32(c.esi);  // 00325270 mov edi, [esi]
    Push(c, 0x0u);  // 00325272 push 0x00
    Push(c, c.eax);  // 00325274 push eax
    c.ebx = 0x82AE90u;  // 00325275 mov ebx, 0x82AE90
    CallAt(c, 0x003215C0, 0x0032527F);  // 0032527A call 0x003215C0
    Push(c, c.eax);  // 0032527F push eax
    Push(c, 0x3u);  // 00325280 push 0x03
    c.ecx = c.esi;  // 00325282 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00325287);  // 00325284 call [edi+0x04]
    c.ecx = R32(c.esi + 0x3Cu);  // 00325287 mov ecx, [esi+0x3C]
    Push(c, c.ecx);  // 0032528A push ecx
    c.ebx = 0x82CBD0u;  // 0032528B mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x00325295);  // 00325290 call 0x003215C0
    Push(c, 0x98u);  // 00325295 push 0x98
    c.edi = c.eax;  // 0032529A mov edi, eax
    CallAt(c, 0x00042C10, 0x003252A1);  // 0032529C call 0x00042C10
    c.ebx = c.eax;  // 003252A1 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 003252A3 add esp, 0x04
    if (c.ebx == 0) return Jump(c, 0x00325301);  // 003252A8 jz 0x00325301
    c.edx = R32(c.edi);  // 003252AA mov edx, [edi]
    c.eax = c.esp + 0x8u;  // 003252AC lea eax, [esp+0x08]
    Push(c, c.eax);  // 003252B0 push eax
    c.ecx = c.edi;  // 003252B1 mov ecx, edi
    CallAt(c, R32(c.edx + 0xB4u), 0x003252B9);  // 003252B3 call [edx+0xB4]
    c.ecx = R32(c.eax);  // 003252B9 mov ecx, [eax]
    c.edx = R32(c.edi);  // 003252BB mov edx, [edi]
    Push(c, c.ecx);  // 003252BD push ecx
    c.ecx = c.edi;  // 003252BE mov ecx, edi
    CallAt(c, R32(c.edx + 0xA4u), 0x003252C6);  // 003252C0 call [edx+0xA4]
    c.eax = R32(c.edi);  // 003252C6 mov eax, [edi]
    Push(c, c.ecx);  // 003252C8 push ecx
    FstpF(c, c.esp);  // 003252C9 fstp [esp]
    Push(c, 0x0u);  // 003252CC push 0x00
    Push(c, 0x0u);  // 003252CE push 0x00
    c.ecx = c.edi;  // 003252D0 mov ecx, edi
    CallAt(c, R32(c.eax + 0xCCu), 0x003252D8);  // 003252D2 call [eax+0xCC]
    c.edx = R32(c.edi);  // 003252D8 mov edx, [edi]
    Push(c, c.ecx);  // 003252DA push ecx
    c.ecx = c.edi;  // 003252DB mov ecx, edi
    FstpF(c, c.esp);  // 003252DD fstp [esp]
    CallAt(c, R32(c.edx + 0xC8u), 0x003252E6);  // 003252E0 call [edx+0xC8]
    c.eax = R32(c.edi);  // 003252E6 mov eax, [edi]
    Push(c, c.ecx);  // 003252E8 push ecx
    c.ecx = c.edi;  // 003252E9 mov ecx, edi
    FstpF(c, c.esp);  // 003252EB fstp [esp]
    CallAt(c, R32(c.eax + 0xB0u), 0x003252F4);  // 003252EE call [eax+0xB0]
    Push(c, c.eax);  // 003252F4 push eax
    Push(c, c.ebx);  // 003252F5 push ebx
    c.ecx = 0u;  // 003252F6 xor ecx, ecx
    c.edx = 0u;  // 003252F8 xor edx, edx
    CallAt(c, 0x00320690, 0x003252FF);  // 003252FA call 0x00320690
    goto loc_00325303;  // 003252FF jmp 0x00325303
loc_00325303:
    W32(c.esi + 0x40u, c.eax);  // 00325303 mov [esi+0x40], eax
    c.edx = R32(c.eax);  // 00325306 mov edx, [eax]
    Push(c, 0x1u);  // 00325308 push 0x01
    c.ecx = c.eax;  // 0032530A mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00325312);  // 0032530C call [edx+0x13C]
    c.ecx = R32(c.esi + 0x40u);  // 00325312 mov ecx, [esi+0x40]
    c.eax = R32(c.ecx);  // 00325315 mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00325317 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x0032531F);  // 0032531C call [eax+0x6C]
    c.ecx = R32(c.esi + 0x4u);  // 0032531F mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00325322 mov edx, [ecx]
    W16(c.edx + 0xAu, uint16_t(0x1u));  // 00325324 mov word ptr [edx+0x0A], 0x01
    c.eax = R32(c.esi + 0x4u);  // 0032532A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0032532D mov ecx, [eax+0x04]
    c.eax = 0x2u;  // 00325330 mov eax, 0x02
    W16(c.ecx + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 00325335 mov word ptr [ecx+0x0A], ax
    c.edx = R32(c.esi + 0x4u);  // 00325339 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + 0x8u);  // 0032533C mov ecx, [edx+0x08]
    W16(c.ecx + 0xAu, uint16_t(0x3u));  // 0032533F mov word ptr [ecx+0x0A], 0x03
    c.edx = R32(c.esi + 0x4u);  // 00325345 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + 0xCu);  // 00325348 mov ecx, [edx+0x0C]
    W16(c.ecx + 0x8u, uint16_t((c.eax & 0xFFFF)));  // 0032534B mov word ptr [ecx+0x08], ax
    c.edx = R32(c.esi + 0x4u);  // 0032534F mov edx, [esi+0x04]
    c.eax = R32(c.edx + 0x8u);  // 00325352 mov eax, [edx+0x08]
    W16(c.eax + 0x8u, uint16_t(0x1u));  // 00325355 mov word ptr [eax+0x08], 0x01
    c.ecx = R32(c.esi + 0x4u);  // 0032535B mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + 0x4u);  // 0032535E mov edx, [ecx+0x04]
    c.edi = Pop(c);  // 00325361 pop edi
    W16(c.edx + 0x8u, uint16_t(0x0u));  // 00325362 mov word ptr [edx+0x08], 0x00
    c.ebx = Pop(c);  // 00325368 pop ebx
    c.ecx = Pop(c);  // 00325369 pop ecx
    return Ret(c);  // 0032536A ret
}

// FE_SetupMissionSuccessFailMenu: the mission success / failure menu: the whitelines picture, the texts savecontinue, continuewithoutsaving, quit, MissionFailed, FailedReason and BonusUnlocked, and copies of the Helpbar and savecontinue texts (three 0x98-byte allocations)
void FE_SetupMissionSuccessFailMenu(X86Context& c) {
    Push(c, c.ebx);  // 00325370 push ebx
    Push(c, c.ebp);  // 00325371 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00325372 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00325376 push esi
    Push(c, c.edi);  // 00325377 push edi
    c.edi = c.eax;  // 00325378 mov edi, eax
    Push(c, 0x2u);  // 0032537A push 0x02
    W32(c.ebp + 0x34u, c.edi);  // 0032537C mov [ebp+0x34], edi
    CallAt(c, 0x00310070, 0x00325384);  // 0032537F call 0x00310070
    c.eax = R32(c.ebp + 0x34u);  // 00325384 mov eax, [ebp+0x34]
    c.esi = R32(c.ebp);  // 00325387 mov esi, [ebp]
    Push(c, 0x0u);  // 0032538A push 0x00
    Push(c, c.eax);  // 0032538C push eax
    c.ebx = 0x82AC58u;  // 0032538D mov ebx, 0x82AC58
    CallAt(c, 0x003215C0, 0x00325397);  // 00325392 call 0x003215C0
    Push(c, c.eax);  // 00325397 push eax
    Push(c, 0x0u);  // 00325398 push 0x00
    c.ecx = c.ebp;  // 0032539A mov ecx, ebp
    CallAt(c, R32(c.esi + 0x4u), 0x0032539F);  // 0032539C call [esi+0x04]
    c.ecx = R32(c.ebp + 0x34u);  // 0032539F mov ecx, [ebp+0x34]
    c.esi = R32(c.ebp);  // 003253A2 mov esi, [ebp]
    Push(c, 0x0u);  // 003253A5 push 0x00
    Push(c, c.ecx);  // 003253A7 push ecx
    c.ebx = 0x82AC40u;  // 003253A8 mov ebx, 0x82AC40
    CallAt(c, 0x003215C0, 0x003253B2);  // 003253AD call 0x003215C0
    Push(c, c.eax);  // 003253B2 push eax
    Push(c, 0x1u);  // 003253B3 push 0x01
    c.ecx = c.ebp;  // 003253B5 mov ecx, ebp
    CallAt(c, R32(c.esi + 0x4u), 0x003253BA);  // 003253B7 call [esi+0x04]
    c.edx = R32(c.ebp + 0x34u);  // 003253BA mov edx, [ebp+0x34]
    c.esi = R32(c.ebp);  // 003253BD mov esi, [ebp]
    Push(c, 0x0u);  // 003253C0 push 0x00
    Push(c, c.edx);  // 003253C2 push edx
    c.ebx = 0x82AC38u;  // 003253C3 mov ebx, 0x82AC38
    CallAt(c, 0x003215C0, 0x003253CD);  // 003253C8 call 0x003215C0
    Push(c, c.eax);  // 003253CD push eax
    Push(c, 0x2u);  // 003253CE push 0x02
    c.ecx = c.ebp;  // 003253D0 mov ecx, ebp
    CallAt(c, R32(c.esi + 0x4u), 0x003253D5);  // 003253D2 call [esi+0x04]
    c.eax = R32(c.ebp + 0x34u);  // 003253D5 mov eax, [ebp+0x34]
    Push(c, c.eax);  // 003253D8 push eax
    c.ebx = 0x82AC28u;  // 003253D9 mov ebx, 0x82AC28
    CallAt(c, 0x003215C0, 0x003253E3);  // 003253DE call 0x003215C0
    c.ecx = R32(c.ebp + 0x34u);  // 003253E3 mov ecx, [ebp+0x34]
    Push(c, c.ecx);  // 003253E6 push ecx
    c.ebx = 0x82AC18u;  // 003253E7 mov ebx, 0x82AC18
    W32(c.ebp + 0x40u, c.eax);  // 003253EC mov [ebp+0x40], eax
    CallAt(c, 0x003215C0, 0x003253F4);  // 003253EF call 0x003215C0
    c.edx = R32(c.ebp + 0x34u);  // 003253F4 mov edx, [ebp+0x34]
    Push(c, c.edx);  // 003253F7 push edx
    c.ebx = 0x82AC08u;  // 003253F8 mov ebx, 0x82AC08
    W32(c.ebp + 0x44u, c.eax);  // 003253FD mov [ebp+0x44], eax
    CallAt(c, 0x003215C0, 0x00325405);  // 00325400 call 0x003215C0
    c.ecx = R32(c.ebp + 0x40u);  // 00325405 mov ecx, [ebp+0x40]
    SetLow8(c.ebx, 0xB4u);  // 00325408 mov bl, 0xB4
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 0032540A mov byte ptr [esp+0x14], bl
    W8(c.esp + 0x15u, uint8_t((c.ebx & 0xFF)));  // 0032540E mov byte ptr [esp+0x15], bl
    W8(c.esp + 0x16u, uint8_t((c.ebx & 0xFF)));  // 00325412 mov byte ptr [esp+0x16], bl
    W8(c.esp + 0x17u, uint8_t(0xFFu));  // 00325416 mov byte ptr [esp+0x17], 0xFF
    c.edx = R32(c.esp + 0x14u);  // 0032541B mov edx, [esp+0x14]
    W32(c.ebp + 0x48u, c.eax);  // 0032541F mov [ebp+0x48], eax
    c.eax = R32(c.ecx);  // 00325422 mov eax, [ecx]
    Push(c, c.edx);  // 00325424 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x0032542B);  // 00325425 call [eax+0x90]
    c.ecx = R32(c.ebp + 0x44u);  // 0032542B mov ecx, [ebp+0x44]
    c.eax = R32(c.ecx);  // 0032542E mov eax, [ecx]
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 00325430 mov byte ptr [esp+0x14], bl
    W8(c.esp + 0x15u, uint8_t((c.ebx & 0xFF)));  // 00325434 mov byte ptr [esp+0x15], bl
    W8(c.esp + 0x16u, uint8_t((c.ebx & 0xFF)));  // 00325438 mov byte ptr [esp+0x16], bl
    W8(c.esp + 0x17u, uint8_t(0xFFu));  // 0032543C mov byte ptr [esp+0x17], 0xFF
    c.edx = R32(c.esp + 0x14u);  // 00325441 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00325445 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x0032544C);  // 00325446 call [eax+0x90]
    c.ecx = R32(c.ebp + 0x48u);  // 0032544C mov ecx, [ebp+0x48]
    c.eax = R32(c.ecx);  // 0032544F mov eax, [ecx]
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 00325451 mov byte ptr [esp+0x14], bl
    W8(c.esp + 0x15u, uint8_t((c.ebx & 0xFF)));  // 00325455 mov byte ptr [esp+0x15], bl
    W8(c.esp + 0x16u, uint8_t((c.ebx & 0xFF)));  // 00325459 mov byte ptr [esp+0x16], bl
    W8(c.esp + 0x17u, uint8_t(0xFFu));  // 0032545D mov byte ptr [esp+0x17], 0xFF
    c.edx = R32(c.esp + 0x14u);  // 00325462 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00325466 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x0032546D);  // 00325467 call [eax+0x90]
    c.eax = R32(c.ebp + 0x34u);  // 0032546D mov eax, [ebp+0x34]
    Push(c, 0x82C8DCu);  // 00325470 push 0x82C8DC
    CallAt(c, 0x00321650, 0x0032547A);  // 00325475 call 0x00321650
    W32(c.ebp + 0x50u, c.eax);  // 0032547A mov [ebp+0x50], eax
    c.edx = R32(c.eax);  // 0032547D mov edx, [eax]
    Push(c, 0x0u);  // 0032547F push 0x00
    c.ecx = c.eax;  // 00325481 mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x00325486);  // 00325483 call [edx+0x7C]
    c.eax = R32(c.ebp + 0x34u);  // 00325486 mov eax, [ebp+0x34]
    Push(c, c.eax);  // 00325489 push eax
    c.ebx = 0x82CBD0u;  // 0032548A mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x00325494);  // 0032548F call 0x003215C0
    Push(c, 0x98u);  // 00325494 push 0x98
    c.esi = c.eax;  // 00325499 mov esi, eax
    CallAt(c, 0x00042C10, 0x003254A0);  // 0032549B call 0x00042C10
    c.ebx = c.eax;  // 003254A0 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 003254A2 add esp, 0x04
    if (c.ebx != 0) {  // 003254A7 jz 0x00325500
        c.edx = R32(c.esi);  // 003254A9 mov edx, [esi]
        c.eax = c.esp + 0x14u;  // 003254AB lea eax, [esp+0x14]
        Push(c, c.eax);  // 003254AF push eax
        c.ecx = c.esi;  // 003254B0 mov ecx, esi
        CallAt(c, R32(c.edx + 0xB4u), 0x003254B8);  // 003254B2 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 003254B8 mov ecx, [eax]
        c.edx = R32(c.esi);  // 003254BA mov edx, [esi]
        Push(c, c.ecx);  // 003254BC push ecx
        c.ecx = c.esi;  // 003254BD mov ecx, esi
        CallAt(c, R32(c.edx + 0xA4u), 0x003254C5);  // 003254BF call [edx+0xA4]
        c.eax = R32(c.esi);  // 003254C5 mov eax, [esi]
        Push(c, c.ecx);  // 003254C7 push ecx
        FstpF(c, c.esp);  // 003254C8 fstp [esp]
        Push(c, 0x0u);  // 003254CB push 0x00
        Push(c, 0x0u);  // 003254CD push 0x00
        c.ecx = c.esi;  // 003254CF mov ecx, esi
        CallAt(c, R32(c.eax + 0xCCu), 0x003254D7);  // 003254D1 call [eax+0xCC]
        c.edx = R32(c.esi);  // 003254D7 mov edx, [esi]
        Push(c, c.ecx);  // 003254D9 push ecx
        c.ecx = c.esi;  // 003254DA mov ecx, esi
        FstpF(c, c.esp);  // 003254DC fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x003254E5);  // 003254DF call [edx+0xC8]
        c.eax = R32(c.esi);  // 003254E5 mov eax, [esi]
        Push(c, c.ecx);  // 003254E7 push ecx
        c.ecx = c.esi;  // 003254E8 mov ecx, esi
        FstpF(c, c.esp);  // 003254EA fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x003254F3);  // 003254ED call [eax+0xB0]
        Push(c, c.eax);  // 003254F3 push eax
        Push(c, c.ebx);  // 003254F4 push ebx
        c.ecx = 0u;  // 003254F5 xor ecx, ecx
        c.edx = 0u;  // 003254F7 xor edx, edx
        CallAt(c, 0x00320690, 0x003254FE);  // 003254F9 call 0x00320690
        goto loc_00325502;  // 003254FE jmp 0x00325502
    }
    c.eax = 0u;  // 00325500 xor eax, eax
loc_00325502:
    W32(c.ebp + 0x38u, c.eax);  // 00325502 mov [ebp+0x38], eax
    c.edx = R32(c.eax);  // 00325505 mov edx, [eax]
    Push(c, 0x1u);  // 00325507 push 0x01
    c.ecx = c.eax;  // 00325509 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00325511);  // 0032550B call [edx+0x13C]
    c.eax = R32(c.ebp + 0x34u);  // 00325511 mov eax, [ebp+0x34]
    Push(c, c.eax);  // 00325514 push eax
    c.ebx = 0x82AC58u;  // 00325515 mov ebx, 0x82AC58
    CallAt(c, 0x003215C0, 0x0032551F);  // 0032551A call 0x003215C0
    Push(c, 0x98u);  // 0032551F push 0x98
    c.esi = c.eax;  // 00325524 mov esi, eax
    CallAt(c, 0x00042C10, 0x0032552B);  // 00325526 call 0x00042C10
    c.edi = c.eax;  // 0032552B mov edi, eax
    c.ebx = 0u;  // 0032552D xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0032552F add esp, 0x04
    if (c.edi != c.ebx) {  // 00325534 jz 0x0032558B
        c.edx = R32(c.esi);  // 00325536 mov edx, [esi]
        c.eax = c.esp + 0x14u;  // 00325538 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0032553C push eax
        c.ecx = c.esi;  // 0032553D mov ecx, esi
        CallAt(c, R32(c.edx + 0xB4u), 0x00325545);  // 0032553F call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00325545 mov ecx, [eax]
        c.edx = R32(c.esi);  // 00325547 mov edx, [esi]
        Push(c, c.ecx);  // 00325549 push ecx
        c.ecx = c.esi;  // 0032554A mov ecx, esi
        CallAt(c, R32(c.edx + 0xA4u), 0x00325552);  // 0032554C call [edx+0xA4]
        c.eax = R32(c.esi);  // 00325552 mov eax, [esi]
        Push(c, c.ecx);  // 00325554 push ecx
        FstpF(c, c.esp);  // 00325555 fstp [esp]
        Push(c, c.ebx);  // 00325558 push ebx
        Push(c, c.ebx);  // 00325559 push ebx
        c.ecx = c.esi;  // 0032555A mov ecx, esi
        CallAt(c, R32(c.eax + 0xCCu), 0x00325562);  // 0032555C call [eax+0xCC]
        c.edx = R32(c.esi);  // 00325562 mov edx, [esi]
        Push(c, c.ecx);  // 00325564 push ecx
        c.ecx = c.esi;  // 00325565 mov ecx, esi
        FstpF(c, c.esp);  // 00325567 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00325570);  // 0032556A call [edx+0xC8]
        c.eax = R32(c.esi);  // 00325570 mov eax, [esi]
        Push(c, c.ecx);  // 00325572 push ecx
        c.ecx = c.esi;  // 00325573 mov ecx, esi
        FstpF(c, c.esp);  // 00325575 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x0032557E);  // 00325578 call [eax+0xB0]
        Push(c, c.eax);  // 0032557E push eax
        Push(c, c.edi);  // 0032557F push edi
        c.ecx = 0u;  // 00325580 xor ecx, ecx
        c.edx = 0u;  // 00325582 xor edx, edx
        CallAt(c, 0x00320690, 0x00325589);  // 00325584 call 0x00320690
        goto loc_0032558D;  // 00325589 jmp 0x0032558D
    }
    c.eax = 0u;  // 0032558B xor eax, eax
loc_0032558D:
    W32(c.ebp + 0x3Cu, c.eax);  // 0032558D mov [ebp+0x3C], eax
    c.edx = R32(c.eax);  // 00325590 mov edx, [eax]
    c.esi = 0x1u;  // 00325592 mov esi, 0x01
    Push(c, c.esi);  // 00325597 push esi
    c.ecx = c.eax;  // 00325598 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003255A0);  // 0032559A call [edx+0x13C]
    c.ecx = R32(c.ebp + 0x3Cu);  // 003255A0 mov ecx, [ebp+0x3C]
    c.eax = R32(c.ecx);  // 003255A3 mov eax, [ecx]
    Push(c, 0x82BCD4u);  // 003255A5 push 0x82BCD4
    CallAt(c, R32(c.eax + 0x6Cu), 0x003255AD);  // 003255AA call [eax+0x6C]
    c.ecx = R32(c.ebp + 0x4u);  // 003255AD mov ecx, [ebp+0x04]
    c.edx = R32(c.ecx);  // 003255B0 mov edx, [ecx]
    W16(c.edx + 0xAu, uint16_t((c.esi & 0xFFFF)));  // 003255B2 mov word ptr [edx+0x0A], si
    c.eax = R32(c.ebp + 0x4u);  // 003255B6 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 003255B9 mov ecx, [eax+0x04]
    W16(c.ecx + 0xAu, uint16_t(0x2u));  // 003255BC mov word ptr [ecx+0x0A], 0x02
    c.edx = R32(c.ebp + 0x4u);  // 003255C2 mov edx, [ebp+0x04]
    c.eax = R32(c.edx + 0x4u);  // 003255C5 mov eax, [edx+0x04]
    W16(c.eax + 0x8u, uint16_t((c.ebx & 0xFFFF)));  // 003255C8 mov word ptr [eax+0x08], bx
    c.ecx = R32(c.ebp + 0x4u);  // 003255CC mov ecx, [ebp+0x04]
    c.edx = R32(c.ecx + 0x8u);  // 003255CF mov edx, [ecx+0x08]
    Push(c, 0x60u);  // 003255D2 push 0x60
    W16(c.edx + 0x8u, uint16_t((c.esi & 0xFFFF)));  // 003255D4 mov word ptr [edx+0x08], si
    CallAt(c, 0x00042C10, 0x003255DD);  // 003255D8 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 003255DD add esp, 0x04
    if (c.eax != c.ebx) {  // 003255E2 jz 0x0032561C
        W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 003255E4 mov byte ptr [esp+0x14], bl
        W8(c.esp + 0x15u, uint8_t((c.ebx & 0xFF)));  // 003255E8 mov byte ptr [esp+0x15], bl
        W8(c.esp + 0x16u, uint8_t((c.ebx & 0xFF)));  // 003255EC mov byte ptr [esp+0x16], bl
        W8(c.esp + 0x17u, uint8_t((c.ebx & 0xFF)));  // 003255F0 mov byte ptr [esp+0x17], bl
        c.ecx = R32(c.esp + 0x14u);  // 003255F4 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 003255F8 push ecx
        Push(c, c.ebx);  // 003255F9 push ebx
        Push(c, c.ebx);  // 003255FA push ebx
        Push(c, 0x3F800000u);  // 003255FB push 0x3F800000
        Push(c, 0x2u);  // 00325600 push 0x02
        Push(c, c.ebx);  // 00325602 push ebx
        Push(c, 0x437D0000u);  // 00325603 push 0x437D0000
        Push(c, 0x43A00000u);  // 00325608 push 0x43A00000
        Push(c, 0x82DFEBu);  // 0032560D push 0x82DFEB
        Push(c, c.ebx);  // 00325612 push ebx
        c.esi = c.eax;  // 00325613 mov esi, eax
        CallAt(c, 0x00315B10, 0x0032561A);  // 00325615 call 0x00315B10
        goto loc_0032561E;  // 0032561A jmp 0x0032561E
    }
    c.eax = 0u;  // 0032561C xor eax, eax
loc_0032561E:
    SetLow8(c.ecx, 0xB4u);  // 0032561E mov cl, 0xB4
    W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 00325620 mov byte ptr [esp+0x14], cl
    W8(c.esp + 0x15u, uint8_t((c.ecx & 0xFF)));  // 00325624 mov byte ptr [esp+0x15], cl
    W8(c.esp + 0x16u, uint8_t((c.ecx & 0xFF)));  // 00325628 mov byte ptr [esp+0x16], cl
    W8(c.esp + 0x17u, uint8_t(0xFFu));  // 0032562C mov byte ptr [esp+0x17], 0xFF
    c.ecx = R32(c.esp + 0x14u);  // 00325631 mov ecx, [esp+0x14]
    W32(c.ebp + 0x4Cu, c.eax);  // 00325635 mov [ebp+0x4C], eax
    c.edx = R32(c.eax);  // 00325638 mov edx, [eax]
    Push(c, c.ecx);  // 0032563A push ecx
    c.ecx = c.eax;  // 0032563B mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x00325643);  // 0032563D call [edx+0x90]
    c.edx = R32(c.ebp + 0x4u);  // 00325643 mov edx, [ebp+0x04]
    c.ecx = R32(c.edx);  // 00325646 mov ecx, [edx]
    c.eax = R32(c.ebp + 0x4Cu);  // 00325648 mov eax, [ebp+0x4C]
    c.edx = R32(c.ecx);  // 0032564B mov edx, [ecx]
    c.esi = R32(c.eax);  // 0032564D mov esi, [eax]
    CallAt(c, R32(c.edx + 0x78u), 0x00325652);  // 0032564F call [edx+0x78]
    Push(c, c.ecx);  // 00325652 push ecx
    c.ecx = R32(c.ebp + 0x4Cu);  // 00325653 mov ecx, [ebp+0x4C]
    FstpF(c, c.esp);  // 00325656 fstp [esp]
    CallAt(c, R32(c.esi + 0x60u), 0x0032565C);  // 00325659 call [esi+0x60]
    c.edi = Pop(c);  // 0032565C pop edi
    c.esi = Pop(c);  // 0032565D pop esi
    c.ebp = Pop(c);  // 0032565E pop ebp
    c.ebx = Pop(c);  // 0032565F pop ebx
    return Ret(c, 0x4);  // 00325660 ret 0x04
}

// FE_SetupProfileMenu: the load profile menu (esi): the profile picture, the texts Profile1 to Profile4 and LoadProfileMenu (its title set to FEMENU_LOAD_PROFILE), and a copy of the Helpbar text
void FE_SetupProfileMenu(X86Context& c) {
    Push(c, c.ecx);  // 003256B0 push ecx
    Push(c, c.ebx);  // 003256B1 push ebx
    Push(c, c.edi);  // 003256B2 push edi
    c.edi = c.eax;  // 003256B3 mov edi, eax
    Push(c, 0x2u);  // 003256B5 push 0x02
    W32(c.esi + 0x3Cu, c.edi);  // 003256B7 mov [esi+0x3C], edi
    CallAt(c, 0x00310070, 0x003256BF);  // 003256BA call 0x00310070
    c.eax = R32(c.esi + 0x3Cu);  // 003256BF mov eax, [esi+0x3C]
    c.edi = R32(c.esi);  // 003256C2 mov edi, [esi]
    Push(c, 0x0u);  // 003256C4 push 0x00
    Push(c, c.eax);  // 003256C6 push eax
    c.ebx = 0x82AEB4u;  // 003256C7 mov ebx, 0x82AEB4
    CallAt(c, 0x003215C0, 0x003256D1);  // 003256CC call 0x003215C0
    Push(c, c.eax);  // 003256D1 push eax
    Push(c, 0x0u);  // 003256D2 push 0x00
    c.ecx = c.esi;  // 003256D4 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003256D9);  // 003256D6 call [edi+0x04]
    c.ecx = R32(c.esi + 0x3Cu);  // 003256D9 mov ecx, [esi+0x3C]
    c.edi = R32(c.esi);  // 003256DC mov edi, [esi]
    Push(c, 0x0u);  // 003256DE push 0x00
    Push(c, c.ecx);  // 003256E0 push ecx
    c.ebx = 0x82AEA8u;  // 003256E1 mov ebx, 0x82AEA8
    CallAt(c, 0x003215C0, 0x003256EB);  // 003256E6 call 0x003215C0
    Push(c, c.eax);  // 003256EB push eax
    Push(c, 0x1u);  // 003256EC push 0x01
    c.ecx = c.esi;  // 003256EE mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003256F3);  // 003256F0 call [edi+0x04]
    c.edx = R32(c.esi + 0x3Cu);  // 003256F3 mov edx, [esi+0x3C]
    c.edi = R32(c.esi);  // 003256F6 mov edi, [esi]
    Push(c, 0x0u);  // 003256F8 push 0x00
    Push(c, c.edx);  // 003256FA push edx
    c.ebx = 0x82AE9Cu;  // 003256FB mov ebx, 0x82AE9C
    CallAt(c, 0x003215C0, 0x00325705);  // 00325700 call 0x003215C0
    Push(c, c.eax);  // 00325705 push eax
    Push(c, 0x2u);  // 00325706 push 0x02
    c.ecx = c.esi;  // 00325708 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032570D);  // 0032570A call [edi+0x04]
    c.eax = R32(c.esi + 0x3Cu);  // 0032570D mov eax, [esi+0x3C]
    c.edi = R32(c.esi);  // 00325710 mov edi, [esi]
    Push(c, 0x0u);  // 00325712 push 0x00
    Push(c, c.eax);  // 00325714 push eax
    c.ebx = 0x82AE90u;  // 00325715 mov ebx, 0x82AE90
    CallAt(c, 0x003215C0, 0x0032571F);  // 0032571A call 0x003215C0
    Push(c, c.eax);  // 0032571F push eax
    Push(c, 0x3u);  // 00325720 push 0x03
    c.ecx = c.esi;  // 00325722 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00325727);  // 00325724 call [edi+0x04]
    c.ecx = R32(c.esi + 0x3Cu);  // 00325727 mov ecx, [esi+0x3C]
    Push(c, c.ecx);  // 0032572A push ecx
    c.ebx = 0x82B13Cu;  // 0032572B mov ebx, 0x82B13C
    CallAt(c, 0x003215C0, 0x00325735);  // 00325730 call 0x003215C0
    c.edx = R32(c.eax);  // 00325735 mov edx, [eax]
    Push(c, 0x82B128u);  // 00325737 push 0x82B128
    c.ecx = c.eax;  // 0032573C mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00325741);  // 0032573E call [edx+0x6C]
    c.eax = R32(c.esi + 0x3Cu);  // 00325741 mov eax, [esi+0x3C]
    Push(c, c.eax);  // 00325744 push eax
    CallAt(c, 0x003215C0, 0x0032574A);  // 00325745 call 0x003215C0
    c.edx = R32(c.eax);  // 0032574A mov edx, [eax]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 0032574C mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 00325751 mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 00325756 mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 0032575B mov byte ptr [esp+0x0B], 0xFF
    c.ecx = R32(c.esp + 0x8u);  // 00325760 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00325764 push ecx
    c.ecx = c.eax;  // 00325765 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x0032576D);  // 00325767 call [edx+0x90]
    c.edx = R32(c.esi + 0x3Cu);  // 0032576D mov edx, [esi+0x3C]
    Push(c, c.edx);  // 00325770 push edx
    c.ebx = 0x82CBD0u;  // 00325771 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x0032577B);  // 00325776 call 0x003215C0
    Push(c, 0x98u);  // 0032577B push 0x98
    c.edi = c.eax;  // 00325780 mov edi, eax
    CallAt(c, 0x00042C10, 0x00325787);  // 00325782 call 0x00042C10
    c.ebx = c.eax;  // 00325787 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00325789 add esp, 0x04
    if (c.ebx != 0) {  // 0032578E jz 0x003257E7
        c.eax = R32(c.edi);  // 00325790 mov eax, [edi]
        c.ecx = c.esp + 0x8u;  // 00325792 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00325796 push ecx
        c.ecx = c.edi;  // 00325797 mov ecx, edi
        CallAt(c, R32(c.eax + 0xB4u), 0x0032579F);  // 00325799 call [eax+0xB4]
        c.edx = R32(c.eax);  // 0032579F mov edx, [eax]
        c.eax = R32(c.edi);  // 003257A1 mov eax, [edi]
        Push(c, c.edx);  // 003257A3 push edx
        c.ecx = c.edi;  // 003257A4 mov ecx, edi
        CallAt(c, R32(c.eax + 0xA4u), 0x003257AC);  // 003257A6 call [eax+0xA4]
        c.edx = R32(c.edi);  // 003257AC mov edx, [edi]
        Push(c, c.ecx);  // 003257AE push ecx
        FstpF(c, c.esp);  // 003257AF fstp [esp]
        Push(c, 0x0u);  // 003257B2 push 0x00
        Push(c, 0x0u);  // 003257B4 push 0x00
        c.ecx = c.edi;  // 003257B6 mov ecx, edi
        CallAt(c, R32(c.edx + 0xCCu), 0x003257BE);  // 003257B8 call [edx+0xCC]
        c.eax = R32(c.edi);  // 003257BE mov eax, [edi]
        Push(c, c.ecx);  // 003257C0 push ecx
        c.ecx = c.edi;  // 003257C1 mov ecx, edi
        FstpF(c, c.esp);  // 003257C3 fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x003257CC);  // 003257C6 call [eax+0xC8]
        c.edx = R32(c.edi);  // 003257CC mov edx, [edi]
        Push(c, c.ecx);  // 003257CE push ecx
        c.ecx = c.edi;  // 003257CF mov ecx, edi
        FstpF(c, c.esp);  // 003257D1 fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x003257DA);  // 003257D4 call [edx+0xB0]
        Push(c, c.eax);  // 003257DA push eax
        Push(c, c.ebx);  // 003257DB push ebx
        c.ecx = 0u;  // 003257DC xor ecx, ecx
        c.edx = 0u;  // 003257DE xor edx, edx
        CallAt(c, 0x00320690, 0x003257E5);  // 003257E0 call 0x00320690
        goto loc_003257E9;  // 003257E5 jmp 0x003257E9
    }
    c.eax = 0u;  // 003257E7 xor eax, eax
loc_003257E9:
    W32(c.esi + 0x40u, c.eax);  // 003257E9 mov [esi+0x40], eax
    c.edx = R32(c.eax);  // 003257EC mov edx, [eax]
    Push(c, 0x1u);  // 003257EE push 0x01
    c.ecx = c.eax;  // 003257F0 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003257F8);  // 003257F2 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x40u);  // 003257F8 mov ecx, [esi+0x40]
    c.eax = R32(c.ecx);  // 003257FB mov eax, [ecx]
    Push(c, 0x82B10Cu);  // 003257FD push 0x82B10C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00325805);  // 00325802 call [eax+0x6C]
    c.eax = R32(c.esi + 0x3Cu);  // 00325805 mov eax, [esi+0x3C]
    Push(c, 0x82AE88u);  // 00325808 push 0x82AE88
    CallAt(c, 0x00321650, 0x00325812);  // 0032580D call 0x00321650
    c.ecx = R32(c.esi + 0x4u);  // 00325812 mov ecx, [esi+0x04]
    W32(c.esi + 0x58u, c.eax);  // 00325815 mov [esi+0x58], eax
    c.edx = R32(c.ecx);  // 00325818 mov edx, [ecx]
    W16(c.edx + 0xAu, uint16_t(0x1u));  // 0032581A mov word ptr [edx+0x0A], 0x01
    c.eax = R32(c.esi + 0x4u);  // 00325820 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 00325823 mov ecx, [eax+0x04]
    c.eax = 0x2u;  // 00325826 mov eax, 0x02
    W16(c.ecx + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 0032582B mov word ptr [ecx+0x0A], ax
    c.edx = R32(c.esi + 0x4u);  // 0032582F mov edx, [esi+0x04]
    c.ecx = R32(c.edx + 0x8u);  // 00325832 mov ecx, [edx+0x08]
    W16(c.ecx + 0xAu, uint16_t(0x3u));  // 00325835 mov word ptr [ecx+0x0A], 0x03
    c.edx = R32(c.esi + 0x4u);  // 0032583B mov edx, [esi+0x04]
    c.ecx = R32(c.edx + 0xCu);  // 0032583E mov ecx, [edx+0x0C]
    W16(c.ecx + 0x8u, uint16_t((c.eax & 0xFFFF)));  // 00325841 mov word ptr [ecx+0x08], ax
    c.edx = R32(c.esi + 0x4u);  // 00325845 mov edx, [esi+0x04]
    c.eax = R32(c.edx + 0x8u);  // 00325848 mov eax, [edx+0x08]
    W16(c.eax + 0x8u, uint16_t(0x1u));  // 0032584B mov word ptr [eax+0x08], 0x01
    c.ecx = R32(c.esi + 0x4u);  // 00325851 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + 0x4u);  // 00325854 mov edx, [ecx+0x04]
    c.edi = Pop(c);  // 00325857 pop edi
    W16(c.edx + 0x8u, uint16_t(0x0u));  // 00325858 mov word ptr [edx+0x08], 0x00
    c.ebx = Pop(c);  // 0032585E pop ebx
    c.ecx = Pop(c);  // 0032585F pop ecx
    return Ret(c);  // 00325860 ret
}

// FE_SetupCreateProfileMenu: the create profile menu (esi): the keyboard's text%i and shadow%i items, the shiftD, backspaceD, spaceD and doneD keys, the CreateProfile title (FEMENU_TITLE_CREATE_PROFILE), profileName, and a copy of the Helpbar text
void FE_SetupCreateProfileMenu(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x18u;  // 00325AC0 sub esp, 0x18
    Push(c, c.edi);  // 00325AC3 push edi
    c.edi = c.eax;  // 00325AC4 mov edi, eax
    ua = c.edi;
    W32(c.esi + 0x38u, c.edi);  // 00325AC8 mov [esi+0x38], edi
    if (ua == 0) goto loc_00325C89;  // 00325ACB jz 0x00325C89
    Push(c, c.ebx);  // 00325AD1 push ebx
    Push(c, c.ebp);  // 00325AD2 push ebp
    Push(c, 0x2u);  // 00325AD3 push 0x02
    CallAt(c, 0x00310070, 0x00325ADA);  // 00325AD5 call 0x00310070
    c.ebp = 0x1u;  // 00325ADA mov ebp, 0x01
    c.edi = c.esi + 0x44u;  // 00325ADF lea edi, [esi+0x44]
    W32(c.esp + 0xCu, 0x28u);  // 00325AE2 mov dword ptr [esp+0x0C], 0x28
    c.ebx = c.ebx;  // 00325AEA lea ebx, [ebx]
loc_00325AF0:
    Push(c, c.ebp);  // 00325AF0 push ebp
    c.eax = c.esp + 0x14u;  // 00325AF1 lea eax, [esp+0x14]
    Push(c, 0x82B1A8u);  // 00325AF5 push 0x82B1A8
    Push(c, c.eax);  // 00325AFA push eax
    CallAt(c, 0x001EE901, 0x00325B00);  // 00325AFB call 0x001EE901
    c.ecx = R32(c.esi + 0x38u);  // 00325B00 mov ecx, [esi+0x38]
    c.esp = c.esp + 0xCu;  // 00325B03 add esp, 0x0C
    Push(c, c.ecx);  // 00325B06 push ecx
    c.ebx = c.esp + 0x14u;  // 00325B07 lea ebx, [esp+0x14]
    CallAt(c, 0x003215C0, 0x00325B10);  // 00325B0B call 0x003215C0
    Push(c, c.ebp);  // 00325B10 push ebp
    c.edx = c.ebx;  // 00325B11 mov edx, ebx
    Push(c, 0x82B19Cu);  // 00325B13 push 0x82B19C
    Push(c, c.edx);  // 00325B18 push edx
    W32(c.edi + 0xA0u, c.eax);  // 00325B19 mov [edi+0xA0], eax
    CallAt(c, 0x001EE901, 0x00325B24);  // 00325B1F call 0x001EE901
    c.esp = c.esp + 0xCu;  // 00325B24 add esp, 0x0C
    c.eax = c.ebx;  // 00325B27 mov eax, ebx
    Push(c, c.eax);  // 00325B29 push eax
    c.eax = R32(c.esi + 0x38u);  // 00325B2A mov eax, [esi+0x38]
    CallAt(c, 0x00321650, 0x00325B32);  // 00325B2D call 0x00321650
    W32(c.edi, c.eax);  // 00325B32 mov [edi], eax
    c.eax = R32(c.esp + 0xCu);  // 00325B34 mov eax, [esp+0x0C]
    c.edi = c.edi + 0x4u;  // 00325B38 add edi, 0x04
    c.ebp = c.ebp + 1u;  // 00325B3B inc ebp
    c.eax = c.eax - 1u;  // 00325B3C dec eax
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 00325B3D mov [esp+0x0C], eax
    if (ua != 0) goto loc_00325AF0;  // 00325B41 jnz 0x00325AF0
    c.eax = R32(c.esi + 0x38u);  // 00325B43 mov eax, [esi+0x38]
    Push(c, 0x82B194u);  // 00325B46 push 0x82B194
    CallAt(c, 0x00321650, 0x00325B50);  // 00325B4B call 0x00321650
    W32(c.esi + 0x184u, c.eax);  // 00325B50 mov [esi+0x184], eax
    c.eax = R32(c.esi + 0x38u);  // 00325B56 mov eax, [esi+0x38]
    Push(c, 0x82B188u);  // 00325B59 push 0x82B188
    CallAt(c, 0x00321650, 0x00325B63);  // 00325B5E call 0x00321650
    W32(c.esi + 0x188u, c.eax);  // 00325B63 mov [esi+0x188], eax
    c.eax = R32(c.esi + 0x38u);  // 00325B69 mov eax, [esi+0x38]
    Push(c, 0x82B180u);  // 00325B6C push 0x82B180
    CallAt(c, 0x00321650, 0x00325B76);  // 00325B71 call 0x00321650
    W32(c.esi + 0x18Cu, c.eax);  // 00325B76 mov [esi+0x18C], eax
    c.eax = R32(c.esi + 0x38u);  // 00325B7C mov eax, [esi+0x38]
    Push(c, 0x82B178u);  // 00325B7F push 0x82B178
    CallAt(c, 0x00321650, 0x00325B89);  // 00325B84 call 0x00321650
    c.ecx = R32(c.esi + 0x38u);  // 00325B89 mov ecx, [esi+0x38]
    Push(c, c.ecx);  // 00325B8C push ecx
    c.ebx = 0x82CBD0u;  // 00325B8D mov ebx, 0x82CBD0
    W32(c.esi + 0x190u, c.eax);  // 00325B92 mov [esi+0x190], eax
    CallAt(c, 0x003215C0, 0x00325B9D);  // 00325B98 call 0x003215C0
    Push(c, 0x98u);  // 00325B9D push 0x98
    c.edi = c.eax;  // 00325BA2 mov edi, eax
    CallAt(c, 0x00042C10, 0x00325BA9);  // 00325BA4 call 0x00042C10
    c.ebx = c.eax;  // 00325BA9 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00325BAB add esp, 0x04
    if (c.ebx != 0) {  // 00325BB0 jz 0x00325C09
        c.edx = R32(c.edi);  // 00325BB2 mov edx, [edi]
        c.eax = c.esp + 0xCu;  // 00325BB4 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00325BB8 push eax
        c.ecx = c.edi;  // 00325BB9 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00325BC1);  // 00325BBB call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00325BC1 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00325BC3 mov edx, [edi]
        Push(c, c.ecx);  // 00325BC5 push ecx
        c.ecx = c.edi;  // 00325BC6 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00325BCE);  // 00325BC8 call [edx+0xA4]
        c.eax = R32(c.edi);  // 00325BCE mov eax, [edi]
        Push(c, c.ecx);  // 00325BD0 push ecx
        FstpF(c, c.esp);  // 00325BD1 fstp [esp]
        Push(c, 0x0u);  // 00325BD4 push 0x00
        Push(c, 0x0u);  // 00325BD6 push 0x00
        c.ecx = c.edi;  // 00325BD8 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00325BE0);  // 00325BDA call [eax+0xCC]
        c.edx = R32(c.edi);  // 00325BE0 mov edx, [edi]
        Push(c, c.ecx);  // 00325BE2 push ecx
        c.ecx = c.edi;  // 00325BE3 mov ecx, edi
        FstpF(c, c.esp);  // 00325BE5 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00325BEE);  // 00325BE8 call [edx+0xC8]
        c.eax = R32(c.edi);  // 00325BEE mov eax, [edi]
        Push(c, c.ecx);  // 00325BF0 push ecx
        c.ecx = c.edi;  // 00325BF1 mov ecx, edi
        FstpF(c, c.esp);  // 00325BF3 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00325BFC);  // 00325BF6 call [eax+0xB0]
        Push(c, c.eax);  // 00325BFC push eax
        Push(c, c.ebx);  // 00325BFD push ebx
        c.ecx = 0u;  // 00325BFE xor ecx, ecx
        c.edx = 0u;  // 00325C00 xor edx, edx
        CallAt(c, 0x00320690, 0x00325C07);  // 00325C02 call 0x00320690
        goto loc_00325C0B;  // 00325C07 jmp 0x00325C0B
    }
    c.eax = 0u;  // 00325C09 xor eax, eax
loc_00325C0B:
    W32(c.esi + 0x3Cu, c.eax);  // 00325C0B mov [esi+0x3C], eax
    c.edx = R32(c.eax);  // 00325C0E mov edx, [eax]
    Push(c, 0x1u);  // 00325C10 push 0x01
    c.ecx = c.eax;  // 00325C12 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00325C1A);  // 00325C14 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x3Cu);  // 00325C1A mov ecx, [esi+0x3C]
    c.eax = R32(c.ecx);  // 00325C1D mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00325C1F push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00325C27);  // 00325C24 call [eax+0x6C]
    c.ecx = R32(c.esi + 0x38u);  // 00325C27 mov ecx, [esi+0x38]
    Push(c, c.ecx);  // 00325C2A push ecx
    c.ebx = 0x82B168u;  // 00325C2B mov ebx, 0x82B168
    CallAt(c, 0x003215C0, 0x00325C35);  // 00325C30 call 0x003215C0
    c.edx = R32(c.eax);  // 00325C35 mov edx, [eax]
    Push(c, 0x82B14Cu);  // 00325C37 push 0x82B14C
    c.ecx = c.eax;  // 00325C3C mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00325C41);  // 00325C3E call [edx+0x6C]
    c.eax = R32(c.esi + 0x38u);  // 00325C41 mov eax, [esi+0x38]
    Push(c, c.eax);  // 00325C44 push eax
    CallAt(c, 0x003215C0, 0x00325C4A);  // 00325C45 call 0x003215C0
    c.edx = R32(c.eax);  // 00325C4A mov edx, [eax]
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 00325C4C mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 00325C51 mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 00325C56 mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 00325C5B mov byte ptr [esp+0x0F], 0xFF
    c.ecx = R32(c.esp + 0xCu);  // 00325C60 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00325C64 push ecx
    c.ecx = c.eax;  // 00325C65 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x00325C6D);  // 00325C67 call [edx+0x90]
    c.edx = R32(c.esi + 0x38u);  // 00325C6D mov edx, [esi+0x38]
    Push(c, c.edx);  // 00325C70 push edx
    c.ebx = 0x82B1BCu;  // 00325C71 mov ebx, 0x82B1BC
    CallAt(c, 0x003215C0, 0x00325C7B);  // 00325C76 call 0x003215C0
    c.edx = R32(c.eax);  // 00325C7B mov edx, [eax]
    Push(c, 0x82B1B8u);  // 00325C7D push 0x82B1B8
    c.ecx = c.eax;  // 00325C82 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00325C87);  // 00325C84 call [edx+0x6C]
    c.ebp = Pop(c);  // 00325C87 pop ebp
    c.ebx = Pop(c);  // 00325C88 pop ebx
loc_00325C89:
    c.edi = Pop(c);  // 00325C89 pop edi
    c.esp = c.esp + 0x18u;  // 00325C8A add esp, 0x18
    return Ret(c);  // 00325C8D ret
}

// FE_SetupControllerDisconnected: the controller disconnected message (edi; its panel in eax, kept at +0x34): a copy of the Resume text kept at +0x38, set up through its vtable (white, 0x14)
void FE_SetupControllerDisconnected(X86Context& c) {
    Push(c, c.ecx);  // 00325C90 push ecx
    Push(c, c.ebx);  // 00325C91 push ebx
    Push(c, c.esi);  // 00325C92 push esi
    Push(c, c.eax);  // 00325C93 push eax
    c.ebx = 0x82C9A0u;  // 00325C94 mov ebx, 0x82C9A0
    W32(c.edi + 0x34u, c.eax);  // 00325C99 mov [edi+0x34], eax
    CallAt(c, 0x003215C0, 0x00325CA1);  // 00325C9C call 0x003215C0
    Push(c, 0x98u);  // 00325CA1 push 0x98
    c.esi = c.eax;  // 00325CA6 mov esi, eax
    CallAt(c, 0x00042C10, 0x00325CAD);  // 00325CA8 call 0x00042C10
    c.ebx = c.eax;  // 00325CAD mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00325CAF add esp, 0x04
    if (c.ebx != 0) {  // 00325CB4 jz 0x00325D0D
        c.eax = R32(c.esi);  // 00325CB6 mov eax, [esi]
        c.ecx = c.esp + 0x8u;  // 00325CB8 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00325CBC push ecx
        c.ecx = c.esi;  // 00325CBD mov ecx, esi
        CallAt(c, R32(c.eax + 0xB4u), 0x00325CC5);  // 00325CBF call [eax+0xB4]
        c.edx = R32(c.eax);  // 00325CC5 mov edx, [eax]
        c.eax = R32(c.esi);  // 00325CC7 mov eax, [esi]
        Push(c, c.edx);  // 00325CC9 push edx
        c.ecx = c.esi;  // 00325CCA mov ecx, esi
        CallAt(c, R32(c.eax + 0xA4u), 0x00325CD2);  // 00325CCC call [eax+0xA4]
        c.edx = R32(c.esi);  // 00325CD2 mov edx, [esi]
        Push(c, c.ecx);  // 00325CD4 push ecx
        FstpF(c, c.esp);  // 00325CD5 fstp [esp]
        Push(c, 0x0u);  // 00325CD8 push 0x00
        Push(c, 0x0u);  // 00325CDA push 0x00
        c.ecx = c.esi;  // 00325CDC mov ecx, esi
        CallAt(c, R32(c.edx + 0xCCu), 0x00325CE4);  // 00325CDE call [edx+0xCC]
        c.eax = R32(c.esi);  // 00325CE4 mov eax, [esi]
        Push(c, c.ecx);  // 00325CE6 push ecx
        c.ecx = c.esi;  // 00325CE7 mov ecx, esi
        FstpF(c, c.esp);  // 00325CE9 fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x00325CF2);  // 00325CEC call [eax+0xC8]
        c.edx = R32(c.esi);  // 00325CF2 mov edx, [esi]
        Push(c, c.ecx);  // 00325CF4 push ecx
        c.ecx = c.esi;  // 00325CF5 mov ecx, esi
        FstpF(c, c.esp);  // 00325CF7 fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x00325D00);  // 00325CFA call [edx+0xB0]
        Push(c, c.eax);  // 00325D00 push eax
        Push(c, c.ebx);  // 00325D01 push ebx
        c.ecx = 0u;  // 00325D02 xor ecx, ecx
        c.edx = 0u;  // 00325D04 xor edx, edx
        CallAt(c, 0x00320690, 0x00325D0B);  // 00325D06 call 0x00320690
        goto loc_00325D0F;  // 00325D0B jmp 0x00325D0F
    }
    c.eax = 0u;  // 00325D0D xor eax, eax
loc_00325D0F:
    W32(c.edi + 0x38u, c.eax);  // 00325D0F mov [edi+0x38], eax
    c.edx = R32(c.eax);  // 00325D12 mov edx, [eax]
    Push(c, 0x8u);  // 00325D14 push 0x08
    c.ecx = c.eax;  // 00325D16 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00325D1E);  // 00325D18 call [edx+0x13C]
    c.ecx = R32(c.edi + 0x38u);  // 00325D1E mov ecx, [edi+0x38]
    SetLow8(c.eax, 0xFFu);  // 00325D21 mov al, 0xFF
    W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 00325D23 mov byte ptr [esp+0x08], al
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));  // 00325D27 mov byte ptr [esp+0x09], al
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));  // 00325D2B mov byte ptr [esp+0x0A], al
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00325D2F mov byte ptr [esp+0x0B], al
    c.edx = R32(c.esp + 0x8u);  // 00325D33 mov edx, [esp+0x08]
    c.eax = R32(c.ecx);  // 00325D37 mov eax, [ecx]
    Push(c, c.edx);  // 00325D39 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x00325D40);  // 00325D3A call [eax+0x90]
    c.ecx = R32(c.edi + 0x38u);  // 00325D40 mov ecx, [edi+0x38]
    c.eax = R32(c.ecx);  // 00325D43 mov eax, [ecx]
    Push(c, 0x14u);  // 00325D45 push 0x14
    CallAt(c, R32(c.eax + 0xE4u), 0x00325D4D);  // 00325D47 call [eax+0xE4]
    c.esi = Pop(c);  // 00325D4D pop esi
    c.ebx = Pop(c);  // 00325D4E pop ebx
    c.ecx = Pop(c);  // 00325D4F pop ecx
    return Ret(c);  // 00325D50 ret
}

// FE_SetupDifficultyMenu: the difficulty menu (esi): the difficulty%i pictures, the easy, medium and hard texts, the arrow_lft and arrow_rht pictures, and a copy of the Helpbar text
void FE_SetupDifficultyMenu(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00325E60 sub esp, 0x10
    Push(c, c.ebx);  // 00325E63 push ebx
    Push(c, c.edi);  // 00325E64 push edi
    c.edi = c.eax;  // 00325E65 mov edi, eax
    Push(c, 0x2u);  // 00325E67 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 00325E69 mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x00325E71);  // 00325E6C call 0x00310070
    c.ebx = 0u;  // 00325E71 xor ebx, ebx
loc_00325E73:
    Push(c, c.ebx);  // 00325E73 push ebx
    c.eax = c.esp + 0x10u;  // 00325E74 lea eax, [esp+0x10]
    Push(c, 0x82B24Cu);  // 00325E78 push 0x82B24C
    Push(c, c.eax);  // 00325E7D push eax
    CallAt(c, 0x001EE901, 0x00325E83);  // 00325E7E call 0x001EE901
    c.edi = R32(c.esi + 0x34u);  // 00325E83 mov edi, [esi+0x34]
    c.esp = c.esp + 0xCu;  // 00325E86 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00325E89 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00325E8D push ecx
    c.eax = c.edi;  // 00325E8E mov eax, edi
    CallAt(c, 0x00321650, 0x00325E95);  // 00325E90 call 0x00321650
    c.edx = R32(c.edi);  // 00325E95 mov edx, [edi]
    c.edi = R32(c.edi + 0x8u);  // 00325E97 mov edi, [edi+0x08]
    c.ecx = c.edx;  // 00325E9A mov ecx, edx
    c.edi = c.edx + c.edi * 4;  // 00325E9C lea edi, [edx+edi*4]
    if (c.ecx == c.edi) goto loc_00325EB2;  // 00325EA1 jz 0x00325EB2
loc_00325EA3:
    if (c.eax == R32(c.ecx)) goto loc_00325FAD;  // 00325EA5 jz 0x00325FAD
    c.ecx = c.ecx + 0x4u;  // 00325EAB add ecx, 0x04
    if (c.ecx != c.edi) goto loc_00325EA3;  // 00325EB0 jnz 0x00325EA3
loc_00325EB2:
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00325EB2 or ecx, 0xFFFFFFFF
loc_00325EB5:
    c.ecx = R32(c.edx + c.ecx * 4);  // 00325EB5 mov ecx, [edx+ecx*4]
    c.edx = R32(c.ecx);  // 00325EB8 mov edx, [ecx]
    Push(c, 0x0u);  // 00325EBA push 0x00
    CallAt(c, R32(c.edx + 0x34u), 0x00325EBF);  // 00325EBC call [edx+0x34]
    c.ebx = c.ebx + 1u;  // 00325EBF inc ebx
    if (int32_t(c.ebx) < int32_t(0x3u)) goto loc_00325E73;  // 00325EC3 jl 0x00325E73
    c.eax = R32(c.esi + 0x34u);  // 00325EC5 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00325EC8 mov edi, [esi]
    Push(c, 0x0u);  // 00325ECA push 0x00
    Push(c, c.eax);  // 00325ECC push eax
    c.ebx = 0x82B244u;  // 00325ECD mov ebx, 0x82B244
    CallAt(c, 0x003215C0, 0x00325ED7);  // 00325ED2 call 0x003215C0
    Push(c, c.eax);  // 00325ED7 push eax
    Push(c, 0x0u);  // 00325ED8 push 0x00
    c.ecx = c.esi;  // 00325EDA mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00325EDF);  // 00325EDC call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00325EDF mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00325EE2 mov edi, [esi]
    Push(c, 0x0u);  // 00325EE4 push 0x00
    Push(c, c.ecx);  // 00325EE6 push ecx
    c.ebx = 0x82B23Cu;  // 00325EE7 mov ebx, 0x82B23C
    CallAt(c, 0x003215C0, 0x00325EF1);  // 00325EEC call 0x003215C0
    Push(c, c.eax);  // 00325EF1 push eax
    Push(c, 0x1u);  // 00325EF2 push 0x01
    c.ecx = c.esi;  // 00325EF4 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00325EF9);  // 00325EF6 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00325EF9 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00325EFC mov edi, [esi]
    Push(c, 0x0u);  // 00325EFE push 0x00
    Push(c, c.edx);  // 00325F00 push edx
    c.ebx = 0x82B234u;  // 00325F01 mov ebx, 0x82B234
    CallAt(c, 0x003215C0, 0x00325F0B);  // 00325F06 call 0x003215C0
    Push(c, c.eax);  // 00325F0B push eax
    Push(c, 0x2u);  // 00325F0C push 0x02
    c.ecx = c.esi;  // 00325F0E mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00325F13);  // 00325F10 call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00325F13 mov eax, [esi+0x34]
    Push(c, 0x82B228u);  // 00325F16 push 0x82B228
    CallAt(c, 0x00321650, 0x00325F20);  // 00325F1B call 0x00321650
    W32(c.esi + 0x3Cu, c.eax);  // 00325F20 mov [esi+0x3C], eax
    c.eax = R32(c.esi + 0x34u);  // 00325F23 mov eax, [esi+0x34]
    Push(c, 0x82B21Cu);  // 00325F26 push 0x82B21C
    CallAt(c, 0x00321650, 0x00325F30);  // 00325F2B call 0x00321650
    W32(c.esi + 0x40u, c.eax);  // 00325F30 mov [esi+0x40], eax
    c.eax = R32(c.esi + 0x34u);  // 00325F33 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00325F36 push eax
    c.ebx = 0x82CBD0u;  // 00325F37 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x00325F41);  // 00325F3C call 0x003215C0
    Push(c, 0x98u);  // 00325F41 push 0x98
    c.edi = c.eax;  // 00325F46 mov edi, eax
    CallAt(c, 0x00042C10, 0x00325F4D);  // 00325F48 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00325F4D add esp, 0x04
    c.ebx = c.eax;  // 00325F50 mov ebx, eax
    if (c.ebx == 0) goto loc_00325FB7;  // 00325F54 jz 0x00325FB7
    c.edx = R32(c.edi);  // 00325F56 mov edx, [edi]
    c.eax = c.esp + 0x8u;  // 00325F58 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00325F5C push eax
    c.ecx = c.edi;  // 00325F5D mov ecx, edi
    CallAt(c, R32(c.edx + 0xB4u), 0x00325F65);  // 00325F5F call [edx+0xB4]
    c.ecx = R32(c.eax);  // 00325F65 mov ecx, [eax]
    c.edx = R32(c.edi);  // 00325F67 mov edx, [edi]
    Push(c, c.ecx);  // 00325F69 push ecx
    c.ecx = c.edi;  // 00325F6A mov ecx, edi
    CallAt(c, R32(c.edx + 0xA4u), 0x00325F72);  // 00325F6C call [edx+0xA4]
    c.eax = R32(c.edi);  // 00325F72 mov eax, [edi]
    Push(c, c.ecx);  // 00325F74 push ecx
    FstpF(c, c.esp);  // 00325F75 fstp [esp]
    Push(c, 0x0u);  // 00325F78 push 0x00
    Push(c, 0x0u);  // 00325F7A push 0x00
    c.ecx = c.edi;  // 00325F7C mov ecx, edi
    CallAt(c, R32(c.eax + 0xCCu), 0x00325F84);  // 00325F7E call [eax+0xCC]
    c.edx = R32(c.edi);  // 00325F84 mov edx, [edi]
    Push(c, c.ecx);  // 00325F86 push ecx
    c.ecx = c.edi;  // 00325F87 mov ecx, edi
    FstpF(c, c.esp);  // 00325F89 fstp [esp]
    CallAt(c, R32(c.edx + 0xC8u), 0x00325F92);  // 00325F8C call [edx+0xC8]
    c.eax = R32(c.edi);  // 00325F92 mov eax, [edi]
    Push(c, c.ecx);  // 00325F94 push ecx
    c.ecx = c.edi;  // 00325F95 mov ecx, edi
    FstpF(c, c.esp);  // 00325F97 fstp [esp]
    CallAt(c, R32(c.eax + 0xB0u), 0x00325FA0);  // 00325F9A call [eax+0xB0]
    Push(c, c.eax);  // 00325FA0 push eax
    Push(c, c.ebx);  // 00325FA1 push ebx
    c.ecx = 0u;  // 00325FA2 xor ecx, ecx
    c.edx = 0u;  // 00325FA4 xor edx, edx
    CallAt(c, 0x00320690, 0x00325FAB);  // 00325FA6 call 0x00320690
    goto loc_00325FB9;  // 00325FAB jmp 0x00325FB9
loc_00325FAD:
    c.ecx = c.ecx - c.edx;  // 00325FAD sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 00325FAF sar ecx, 0x02
    goto loc_00325EB5;  // 00325FB2 jmp 0x00325EB5
loc_00325FB7:
    c.eax = 0u;  // 00325FB7 xor eax, eax
loc_00325FB9:
    W32(c.esi + 0x38u, c.eax);  // 00325FB9 mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 00325FBC mov edx, [eax]
    Push(c, 0x1u);  // 00325FBE push 0x01
    c.ecx = c.eax;  // 00325FC0 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00325FC8);  // 00325FC2 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 00325FC8 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00325FCB mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00325FCD push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00325FD5);  // 00325FD2 call [eax+0x6C]
    c.ecx = R32(c.esi + 0x4u);  // 00325FD5 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00325FD8 mov edx, [ecx]
    W16(c.edx + 0xEu, uint16_t(0x1u));  // 00325FDA mov word ptr [edx+0x0E], 0x01
    c.eax = R32(c.esi + 0x4u);  // 00325FE0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 00325FE3 mov ecx, [eax+0x04]
    W16(c.ecx + 0xEu, uint16_t(0x2u));  // 00325FE6 mov word ptr [ecx+0x0E], 0x02
    c.edx = R32(c.esi + 0x4u);  // 00325FEC mov edx, [esi+0x04]
    c.eax = R32(c.edx + 0x4u);  // 00325FEF mov eax, [edx+0x04]
    W16(c.eax + 0xCu, uint16_t(0x0u));  // 00325FF2 mov word ptr [eax+0x0C], 0x00
    c.ecx = R32(c.esi + 0x4u);  // 00325FF8 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + 0x8u);  // 00325FFB mov edx, [ecx+0x08]
    c.edi = Pop(c);  // 00325FFE pop edi
    W16(c.edx + 0xCu, uint16_t(0x1u));  // 00325FFF mov word ptr [edx+0x0C], 0x01
    c.ebx = Pop(c);  // 00326005 pop ebx
    c.esp = c.esp + 0x10u;  // 00326006 add esp, 0x10
    return Ret(c);  // 00326009 ret
}

// FE_SetupLoadMaubeugeMenu: the Maubeuge mission select (esi): the pictures maubeuge3, maubeuge2, maubeuge1 and Back, the LoadingMenu text, and a copy of the Helpbar text (size 1.3)
void FE_SetupLoadMaubeugeMenu(X86Context& c) {
    Push(c, c.ecx);  // 003278B0 push ecx
    Push(c, c.ebx);  // 003278B1 push ebx
    Push(c, c.edi);  // 003278B2 push edi
    Push(c, 0x82BC14u);  // 003278B3 push 0x82BC14
    W32(c.esi + 0x34u, c.eax);  // 003278B8 mov [esi+0x34], eax
    CallAt(c, 0x00321650, 0x003278C0);  // 003278BB call 0x00321650
    W32(c.esi + 0x44u, c.eax);  // 003278C0 mov [esi+0x44], eax
    c.eax = R32(c.esi + 0x34u);  // 003278C3 mov eax, [esi+0x34]
    Push(c, 0x82BC08u);  // 003278C6 push 0x82BC08
    CallAt(c, 0x00321650, 0x003278D0);  // 003278CB call 0x00321650
    W32(c.esi + 0x48u, c.eax);  // 003278D0 mov [esi+0x48], eax
    c.eax = R32(c.esi + 0x34u);  // 003278D3 mov eax, [esi+0x34]
    Push(c, 0x82BBFCu);  // 003278D6 push 0x82BBFC
    CallAt(c, 0x00321650, 0x003278E0);  // 003278DB call 0x00321650
    W32(c.esi + 0x4Cu, c.eax);  // 003278E0 mov [esi+0x4C], eax
    c.eax = R32(c.esi + 0x34u);  // 003278E3 mov eax, [esi+0x34]
    Push(c, 0x82C7C8u);  // 003278E6 push 0x82C7C8
    CallAt(c, 0x00321650, 0x003278F0);  // 003278EB call 0x00321650
    W32(c.esi + 0x50u, c.eax);  // 003278F0 mov [esi+0x50], eax
    c.eax = R32(c.esi + 0x34u);  // 003278F3 mov eax, [esi+0x34]
    Push(c, c.eax);  // 003278F6 push eax
    c.ebx = 0x82BC84u;  // 003278F7 mov ebx, 0x82BC84
    CallAt(c, 0x003215C0, 0x00327901);  // 003278FC call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 00327901 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00327904 push ecx
    c.ebx = 0x82CBD0u;  // 00327905 mov ebx, 0x82CBD0
    W32(c.esi + 0x54u, c.eax);  // 0032790A mov [esi+0x54], eax
    CallAt(c, 0x003215C0, 0x00327912);  // 0032790D call 0x003215C0
    Push(c, 0x98u);  // 00327912 push 0x98
    c.edi = c.eax;  // 00327917 mov edi, eax
    CallAt(c, 0x00042C10, 0x0032791E);  // 00327919 call 0x00042C10
    c.ebx = c.eax;  // 0032791E mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00327920 add esp, 0x04
    if (c.ebx != 0) {  // 00327925 jz 0x00327981
        c.edx = R32(c.edi);  // 00327927 mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 00327929 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0032792D push eax
        c.ecx = c.edi;  // 0032792E mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00327936);  // 00327930 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00327936 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00327938 mov edx, [edi]
        Push(c, c.ecx);  // 0032793A push ecx
        c.ecx = c.edi;  // 0032793B mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00327943);  // 0032793D call [edx+0xA4]
        c.eax = R32(c.edi);  // 00327943 mov eax, [edi]
        Push(c, c.ecx);  // 00327945 push ecx
        FstpF(c, c.esp);  // 00327946 fstp [esp]
        Push(c, 0x0u);  // 00327949 push 0x00
        Push(c, 0x0u);  // 0032794B push 0x00
        c.ecx = c.edi;  // 0032794D mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00327955);  // 0032794F call [eax+0xCC]
        c.edx = R32(c.edi);  // 00327955 mov edx, [edi]
        Push(c, c.ecx);  // 00327957 push ecx
        c.ecx = c.edi;  // 00327958 mov ecx, edi
        FstpF(c, c.esp);  // 0032795A fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00327963);  // 0032795D call [edx+0xC8]
        c.eax = R32(c.edi);  // 00327963 mov eax, [edi]
        Push(c, c.ecx);  // 00327965 push ecx
        c.ecx = c.edi;  // 00327966 mov ecx, edi
        FstpF(c, c.esp);  // 00327968 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00327971);  // 0032796B call [eax+0xB0]
        Push(c, c.eax);  // 00327971 push eax
        Push(c, c.ebx);  // 00327972 push ebx
        c.ecx = 0x40u;  // 00327973 mov ecx, 0x40
        c.edx = 0u;  // 00327978 xor edx, edx
        CallAt(c, 0x00320690, 0x0032797F);  // 0032797A call 0x00320690
        goto loc_00327983;  // 0032797F jmp 0x00327983
    }
    c.eax = 0u;  // 00327981 xor eax, eax
loc_00327983:
    W32(c.esi + 0x58u, c.eax);  // 00327983 mov [esi+0x58], eax
    c.edx = R32(c.eax);  // 00327986 mov edx, [eax]
    Push(c, 0x1u);  // 00327988 push 0x01
    c.ecx = c.eax;  // 0032798A mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00327992);  // 0032798C call [edx+0x13C]
    c.ecx = R32(c.esi + 0x58u);  // 00327992 mov ecx, [esi+0x58]
    c.eax = R32(c.ecx);  // 00327995 mov eax, [ecx]
    Push(c, 0x3FA66666u);  // 00327997 push 0x3FA66666
    CallAt(c, R32(c.eax + 0x60u), 0x0032799F);  // 0032799C call [eax+0x60]
    c.edi = Pop(c);  // 0032799F pop edi
    c.ebx = Pop(c);  // 003279A0 pop ebx
    c.ecx = Pop(c);  // 003279A1 pop ecx
    return Ret(c);  // 003279A2 ret
}

// FE_SetupLoadSicilyMenu: the Sicily mission select (esi): the dot%i pictures, the gela, piano_lupo, troina and Back pictures, the LoadingMenu text, and a copy of the Helpbar text
void FE_SetupLoadSicilyMenu(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 003279B0 sub esp, 0x10
    Push(c, c.ebx);  // 003279B3 push ebx
    W32(c.esi + 0x34u, c.eax);  // 003279B4 mov [esi+0x34], eax
    Push(c, c.edi);  // 003279B7 push edi
    c.eax = 0u;  // 003279B8 xor eax, eax
    c.ebx = c.esi + 0x48u;  // 003279BA lea ebx, [esi+0x48]
    c.ecx = c.ecx;  // 003279BD lea ecx, [ecx]
loc_003279C0:
    c.edi = c.eax + 0x1u;  // 003279C0 lea edi, [eax+0x01]
    Push(c, c.edi);  // 003279C3 push edi
    c.ecx = c.esp + 0x10u;  // 003279C4 lea ecx, [esp+0x10]
    Push(c, 0x82BCCCu);  // 003279C8 push 0x82BCCC
    Push(c, c.ecx);  // 003279CD push ecx
    CallAt(c, 0x001EE901, 0x003279D3);  // 003279CE call 0x001EE901
    c.eax = R32(c.esi + 0x34u);  // 003279D3 mov eax, [esi+0x34]
    c.esp = c.esp + 0xCu;  // 003279D6 add esp, 0x0C
    c.edx = c.esp + 0xCu;  // 003279D9 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 003279DD push edx
    CallAt(c, 0x00321650, 0x003279E3);  // 003279DE call 0x00321650
    W32(c.ebx, c.eax);  // 003279E3 mov [ebx], eax
    c.eax = c.edi;  // 003279E5 mov eax, edi
    c.ebx = c.ebx + 0x4u;  // 003279E7 add ebx, 0x04
    if (int32_t(c.eax) < int32_t(0x13u)) goto loc_003279C0;  // 003279ED jl 0x003279C0
    c.eax = R32(c.esi + 0x34u);  // 003279EF mov eax, [esi+0x34]
    Push(c, 0x82BC34u);  // 003279F2 push 0x82BC34
    CallAt(c, 0x00321650, 0x003279FC);  // 003279F7 call 0x00321650
    W32(c.esi + 0x98u, c.eax);  // 003279FC mov [esi+0x98], eax
    c.eax = R32(c.esi + 0x34u);  // 00327A02 mov eax, [esi+0x34]
    Push(c, 0x82BC28u);  // 00327A05 push 0x82BC28
    CallAt(c, 0x00321650, 0x00327A0F);  // 00327A0A call 0x00321650
    W32(c.esi + 0x9Cu, c.eax);  // 00327A0F mov [esi+0x9C], eax
    c.eax = R32(c.esi + 0x34u);  // 00327A15 mov eax, [esi+0x34]
    Push(c, 0x82BC20u);  // 00327A18 push 0x82BC20
    CallAt(c, 0x00321650, 0x00327A22);  // 00327A1D call 0x00321650
    W32(c.esi + 0xA0u, c.eax);  // 00327A22 mov [esi+0xA0], eax
    c.eax = R32(c.esi + 0x34u);  // 00327A28 mov eax, [esi+0x34]
    Push(c, 0x82C7C8u);  // 00327A2B push 0x82C7C8
    CallAt(c, 0x00321650, 0x00327A35);  // 00327A30 call 0x00321650
    W32(c.esi + 0x94u, c.eax);  // 00327A35 mov [esi+0x94], eax
    c.eax = R32(c.esi + 0x34u);  // 00327A3B mov eax, [esi+0x34]
    Push(c, c.eax);  // 00327A3E push eax
    c.ebx = 0x82BC84u;  // 00327A3F mov ebx, 0x82BC84
    CallAt(c, 0x003215C0, 0x00327A49);  // 00327A44 call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 00327A49 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00327A4C push ecx
    c.ebx = 0x82CBD0u;  // 00327A4D mov ebx, 0x82CBD0
    W32(c.esi + 0xA4u, c.eax);  // 00327A52 mov [esi+0xA4], eax
    CallAt(c, 0x003215C0, 0x00327A5D);  // 00327A58 call 0x003215C0
    Push(c, 0x98u);  // 00327A5D push 0x98
    c.edi = c.eax;  // 00327A62 mov edi, eax
    CallAt(c, 0x00042C10, 0x00327A69);  // 00327A64 call 0x00042C10
    c.ebx = c.eax;  // 00327A69 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00327A6B add esp, 0x04
    if (c.ebx != 0) {  // 00327A70 jz 0x00327ACC
        c.edx = R32(c.edi);  // 00327A72 mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 00327A74 lea eax, [esp+0x08]
        Push(c, c.eax);  // 00327A78 push eax
        c.ecx = c.edi;  // 00327A79 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00327A81);  // 00327A7B call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00327A81 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00327A83 mov edx, [edi]
        Push(c, c.ecx);  // 00327A85 push ecx
        c.ecx = c.edi;  // 00327A86 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00327A8E);  // 00327A88 call [edx+0xA4]
        c.eax = R32(c.edi);  // 00327A8E mov eax, [edi]
        Push(c, c.ecx);  // 00327A90 push ecx
        FstpF(c, c.esp);  // 00327A91 fstp [esp]
        Push(c, 0x0u);  // 00327A94 push 0x00
        Push(c, 0x0u);  // 00327A96 push 0x00
        c.ecx = c.edi;  // 00327A98 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00327AA0);  // 00327A9A call [eax+0xCC]
        c.edx = R32(c.edi);  // 00327AA0 mov edx, [edi]
        Push(c, c.ecx);  // 00327AA2 push ecx
        c.ecx = c.edi;  // 00327AA3 mov ecx, edi
        FstpF(c, c.esp);  // 00327AA5 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00327AAE);  // 00327AA8 call [edx+0xC8]
        c.eax = R32(c.edi);  // 00327AAE mov eax, [edi]
        Push(c, c.ecx);  // 00327AB0 push ecx
        c.ecx = c.edi;  // 00327AB1 mov ecx, edi
        FstpF(c, c.esp);  // 00327AB3 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00327ABC);  // 00327AB6 call [eax+0xB0]
        Push(c, c.eax);  // 00327ABC push eax
        Push(c, c.ebx);  // 00327ABD push ebx
        c.ecx = 0x40u;  // 00327ABE mov ecx, 0x40
        c.edx = 0u;  // 00327AC3 xor edx, edx
        CallAt(c, 0x00320690, 0x00327ACA);  // 00327AC5 call 0x00320690
        goto loc_00327ACE;  // 00327ACA jmp 0x00327ACE
    }
    c.eax = 0u;  // 00327ACC xor eax, eax
loc_00327ACE:
    W32(c.esi + 0xA8u, c.eax);  // 00327ACE mov [esi+0xA8], eax
    c.edx = R32(c.eax);  // 00327AD4 mov edx, [eax]
    Push(c, 0x1u);  // 00327AD6 push 0x01
    c.ecx = c.eax;  // 00327AD8 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00327AE0);  // 00327ADA call [edx+0x13C]
    c.ecx = R32(c.esi + 0xA8u);  // 00327AE0 mov ecx, [esi+0xA8]
    c.eax = R32(c.ecx);  // 00327AE6 mov eax, [ecx]
    Push(c, 0x3FA66666u);  // 00327AE8 push 0x3FA66666
    CallAt(c, R32(c.eax + 0x60u), 0x00327AF0);  // 00327AED call [eax+0x60]
    c.edi = Pop(c);  // 00327AF0 pop edi
    c.ebx = Pop(c);  // 00327AF1 pop ebx
    c.esp = c.esp + 0x10u;  // 00327AF2 add esp, 0x10
    return Ret(c);  // 00327AF5 ret
}

// FE_SetupLoadAfricaMenu: the Africa mission select (esi): the dot%i pictures, the oran, tunisia, kasserine_pass, kasserine, liberator and Back pictures, the LoadingMenu text, and a copy of the Helpbar text
void FE_SetupLoadAfricaMenu(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00327B00 sub esp, 0x10
    Push(c, c.ebx);  // 00327B03 push ebx
    Push(c, c.edi);  // 00327B04 push edi
    W32(c.esi + 0x34u, c.eax);  // 00327B05 mov [esi+0x34], eax
    c.edi = 0u;  // 00327B08 xor edi, edi
    c.ebx = c.esi + 0x48u;  // 00327B0A lea ebx, [esi+0x48]
    c.ecx = c.ecx;  // 00327B0D lea ecx, [ecx]
loc_00327B10:
    c.ecx = c.edi + 0x17u;  // 00327B10 lea ecx, [edi+0x17]
    Push(c, c.ecx);  // 00327B13 push ecx
    c.edx = c.esp + 0x10u;  // 00327B14 lea edx, [esp+0x10]
    Push(c, 0x82BCCCu);  // 00327B18 push 0x82BCCC
    Push(c, c.edx);  // 00327B1D push edx
    CallAt(c, 0x001EE901, 0x00327B23);  // 00327B1E call 0x001EE901
    c.esp = c.esp + 0xCu;  // 00327B23 add esp, 0x0C
    c.eax = c.esp + 0xCu;  // 00327B26 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00327B2A push eax
    c.eax = R32(c.esi + 0x34u);  // 00327B2B mov eax, [esi+0x34]
    CallAt(c, 0x00321650, 0x00327B33);  // 00327B2E call 0x00321650
    W32(c.ebx, c.eax);  // 00327B33 mov [ebx], eax
    c.edi = c.edi + 1u;  // 00327B35 inc edi
    c.ebx = c.ebx + 0x4u;  // 00327B36 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(0x30u)) goto loc_00327B10;  // 00327B3C jl 0x00327B10
    c.eax = R32(c.esi + 0x34u);  // 00327B3E mov eax, [esi+0x34]
    Push(c, 0x82BC60u);  // 00327B41 push 0x82BC60
    CallAt(c, 0x00321650, 0x00327B4B);  // 00327B46 call 0x00321650
    W32(c.esi + 0x10Cu, c.eax);  // 00327B4B mov [esi+0x10C], eax
    c.eax = R32(c.esi + 0x34u);  // 00327B51 mov eax, [esi+0x34]
    Push(c, 0x82BC58u);  // 00327B54 push 0x82BC58
    CallAt(c, 0x00321650, 0x00327B5E);  // 00327B59 call 0x00321650
    W32(c.esi + 0x110u, c.eax);  // 00327B5E mov [esi+0x110], eax
    c.eax = R32(c.esi + 0x34u);  // 00327B64 mov eax, [esi+0x34]
    Push(c, 0x82BC48u);  // 00327B67 push 0x82BC48
    CallAt(c, 0x00321650, 0x00327B71);  // 00327B6C call 0x00321650
    W32(c.esi + 0x114u, c.eax);  // 00327B71 mov [esi+0x114], eax
    c.eax = R32(c.esi + 0x34u);  // 00327B77 mov eax, [esi+0x34]
    Push(c, 0x82BC3Cu);  // 00327B7A push 0x82BC3C
    CallAt(c, 0x00321650, 0x00327B84);  // 00327B7F call 0x00321650
    W32(c.esi + 0x118u, c.eax);  // 00327B84 mov [esi+0x118], eax
    c.eax = R32(c.esi + 0x34u);  // 00327B8A mov eax, [esi+0x34]
    Push(c, 0x82CC0Cu);  // 00327B8D push 0x82CC0C
    CallAt(c, 0x00321650, 0x00327B97);  // 00327B92 call 0x00321650
    W32(c.esi + 0x11Cu, c.eax);  // 00327B97 mov [esi+0x11C], eax
    c.eax = R32(c.esi + 0x34u);  // 00327B9D mov eax, [esi+0x34]
    Push(c, 0x82C7C8u);  // 00327BA0 push 0x82C7C8
    CallAt(c, 0x00321650, 0x00327BAA);  // 00327BA5 call 0x00321650
    c.ecx = R32(c.esi + 0x34u);  // 00327BAA mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00327BAD push ecx
    c.ebx = 0x82BC84u;  // 00327BAE mov ebx, 0x82BC84
    W32(c.esi + 0x108u, c.eax);  // 00327BB3 mov [esi+0x108], eax
    CallAt(c, 0x003215C0, 0x00327BBE);  // 00327BB9 call 0x003215C0
    c.edx = R32(c.esi + 0x34u);  // 00327BBE mov edx, [esi+0x34]
    Push(c, c.edx);  // 00327BC1 push edx
    c.ebx = 0x82CBD0u;  // 00327BC2 mov ebx, 0x82CBD0
    W32(c.esi + 0x120u, c.eax);  // 00327BC7 mov [esi+0x120], eax
    CallAt(c, 0x003215C0, 0x00327BD2);  // 00327BCD call 0x003215C0
    Push(c, 0x98u);  // 00327BD2 push 0x98
    c.edi = c.eax;  // 00327BD7 mov edi, eax
    CallAt(c, 0x00042C10, 0x00327BDE);  // 00327BD9 call 0x00042C10
    c.ebx = c.eax;  // 00327BDE mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00327BE0 add esp, 0x04
    if (c.ebx != 0) {  // 00327BE5 jz 0x00327C41
        c.eax = R32(c.edi);  // 00327BE7 mov eax, [edi]
        c.ecx = c.esp + 0x8u;  // 00327BE9 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00327BED push ecx
        c.ecx = c.edi;  // 00327BEE mov ecx, edi
        CallAt(c, R32(c.eax + 0xB4u), 0x00327BF6);  // 00327BF0 call [eax+0xB4]
        c.edx = R32(c.eax);  // 00327BF6 mov edx, [eax]
        c.eax = R32(c.edi);  // 00327BF8 mov eax, [edi]
        Push(c, c.edx);  // 00327BFA push edx
        c.ecx = c.edi;  // 00327BFB mov ecx, edi
        CallAt(c, R32(c.eax + 0xA4u), 0x00327C03);  // 00327BFD call [eax+0xA4]
        c.edx = R32(c.edi);  // 00327C03 mov edx, [edi]
        Push(c, c.ecx);  // 00327C05 push ecx
        FstpF(c, c.esp);  // 00327C06 fstp [esp]
        Push(c, 0x0u);  // 00327C09 push 0x00
        Push(c, 0x0u);  // 00327C0B push 0x00
        c.ecx = c.edi;  // 00327C0D mov ecx, edi
        CallAt(c, R32(c.edx + 0xCCu), 0x00327C15);  // 00327C0F call [edx+0xCC]
        c.eax = R32(c.edi);  // 00327C15 mov eax, [edi]
        Push(c, c.ecx);  // 00327C17 push ecx
        c.ecx = c.edi;  // 00327C18 mov ecx, edi
        FstpF(c, c.esp);  // 00327C1A fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x00327C23);  // 00327C1D call [eax+0xC8]
        c.edx = R32(c.edi);  // 00327C23 mov edx, [edi]
        Push(c, c.ecx);  // 00327C25 push ecx
        c.ecx = c.edi;  // 00327C26 mov ecx, edi
        FstpF(c, c.esp);  // 00327C28 fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x00327C31);  // 00327C2B call [edx+0xB0]
        Push(c, c.eax);  // 00327C31 push eax
        Push(c, c.ebx);  // 00327C32 push ebx
        c.ecx = 0x40u;  // 00327C33 mov ecx, 0x40
        c.edx = 0u;  // 00327C38 xor edx, edx
        CallAt(c, 0x00320690, 0x00327C3F);  // 00327C3A call 0x00320690
        goto loc_00327C43;  // 00327C3F jmp 0x00327C43
    }
    c.eax = 0u;  // 00327C41 xor eax, eax
loc_00327C43:
    W32(c.esi + 0x124u, c.eax);  // 00327C43 mov [esi+0x124], eax
    c.edx = R32(c.eax);  // 00327C49 mov edx, [eax]
    Push(c, 0x1u);  // 00327C4B push 0x01
    c.ecx = c.eax;  // 00327C4D mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00327C55);  // 00327C4F call [edx+0x13C]
    c.ecx = R32(c.esi + 0x124u);  // 00327C55 mov ecx, [esi+0x124]
    c.eax = R32(c.ecx);  // 00327C5B mov eax, [ecx]
    Push(c, 0x3FA66666u);  // 00327C5D push 0x3FA66666
    CallAt(c, R32(c.eax + 0x60u), 0x00327C65);  // 00327C62 call [eax+0x60]
    c.edi = Pop(c);  // 00327C65 pop edi
    c.ebx = Pop(c);  // 00327C66 pop ebx
    c.esp = c.esp + 0x10u;  // 00327C67 add esp, 0x10
    return Ret(c);  // 00327C6A ret
}

// FE_SetupLoadingMenu: the Europe mission select (esi): the dot%i pictures, the omaha_beach, mons1, eilendorf, buchholz, dragons_teeth and Back pictures, the LoadingMenu text, and a copy of the Helpbar text
void FE_SetupLoadingMenu(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00327C70 sub esp, 0x10
    Push(c, c.ebx);  // 00327C73 push ebx
    W32(c.esi + 0x34u, c.eax);  // 00327C74 mov [esi+0x34], eax
    Push(c, c.edi);  // 00327C77 push edi
    c.eax = 0u;  // 00327C78 xor eax, eax
    c.ebx = c.esi + 0x48u;  // 00327C7A lea ebx, [esi+0x48]
    c.ecx = c.ecx;  // 00327C7D lea ecx, [ecx]
loc_00327C80:
    c.edi = c.eax + 0x1u;  // 00327C80 lea edi, [eax+0x01]
    Push(c, c.edi);  // 00327C83 push edi
    c.ecx = c.esp + 0x10u;  // 00327C84 lea ecx, [esp+0x10]
    Push(c, 0x82BCCCu);  // 00327C88 push 0x82BCCC
    Push(c, c.ecx);  // 00327C8D push ecx
    CallAt(c, 0x001EE901, 0x00327C93);  // 00327C8E call 0x001EE901
    c.eax = R32(c.esi + 0x34u);  // 00327C93 mov eax, [esi+0x34]
    c.esp = c.esp + 0xCu;  // 00327C96 add esp, 0x0C
    c.edx = c.esp + 0xCu;  // 00327C99 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00327C9D push edx
    CallAt(c, 0x00321650, 0x00327CA3);  // 00327C9E call 0x00321650
    W32(c.ebx, c.eax);  // 00327CA3 mov [ebx], eax
    c.eax = c.edi;  // 00327CA5 mov eax, edi
    c.ebx = c.ebx + 0x4u;  // 00327CA7 add ebx, 0x04
    if (int32_t(c.eax) < int32_t(0x2Au)) goto loc_00327C80;  // 00327CAD jl 0x00327C80
    c.eax = R32(c.esi + 0x34u);  // 00327CAF mov eax, [esi+0x34]
    Push(c, 0x82BCC0u);  // 00327CB2 push 0x82BCC0
    CallAt(c, 0x00321650, 0x00327CBC);  // 00327CB7 call 0x00321650
    W32(c.esi + 0xF4u, c.eax);  // 00327CBC mov [esi+0xF4], eax
    c.eax = R32(c.esi + 0x34u);  // 00327CC2 mov eax, [esi+0x34]
    Push(c, 0x82BCB8u);  // 00327CC5 push 0x82BCB8
    CallAt(c, 0x00321650, 0x00327CCF);  // 00327CCA call 0x00321650
    W32(c.esi + 0xF8u, c.eax);  // 00327CCF mov [esi+0xF8], eax
    c.eax = R32(c.esi + 0x34u);  // 00327CD5 mov eax, [esi+0x34]
    Push(c, 0x82BCACu);  // 00327CD8 push 0x82BCAC
    CallAt(c, 0x00321650, 0x00327CE2);  // 00327CDD call 0x00321650
    W32(c.esi + 0xFCu, c.eax);  // 00327CE2 mov [esi+0xFC], eax
    c.eax = R32(c.esi + 0x34u);  // 00327CE8 mov eax, [esi+0x34]
    Push(c, 0x82BCA0u);  // 00327CEB push 0x82BCA0
    CallAt(c, 0x00321650, 0x00327CF5);  // 00327CF0 call 0x00321650
    W32(c.esi + 0x100u, c.eax);  // 00327CF5 mov [esi+0x100], eax
    c.eax = R32(c.esi + 0x34u);  // 00327CFB mov eax, [esi+0x34]
    Push(c, 0x82BC90u);  // 00327CFE push 0x82BC90
    CallAt(c, 0x00321650, 0x00327D08);  // 00327D03 call 0x00321650
    W32(c.esi + 0x104u, c.eax);  // 00327D08 mov [esi+0x104], eax
    c.eax = R32(c.esi + 0x34u);  // 00327D0E mov eax, [esi+0x34]
    Push(c, 0x82C7C8u);  // 00327D11 push 0x82C7C8
    CallAt(c, 0x00321650, 0x00327D1B);  // 00327D16 call 0x00321650
    W32(c.esi + 0xF0u, c.eax);  // 00327D1B mov [esi+0xF0], eax
    c.eax = R32(c.esi + 0x34u);  // 00327D21 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00327D24 push eax
    c.ebx = 0x82BC84u;  // 00327D25 mov ebx, 0x82BC84
    CallAt(c, 0x003215C0, 0x00327D2F);  // 00327D2A call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 00327D2F mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00327D32 push ecx
    c.ebx = 0x82CBD0u;  // 00327D33 mov ebx, 0x82CBD0
    W32(c.esi + 0x108u, c.eax);  // 00327D38 mov [esi+0x108], eax
    CallAt(c, 0x003215C0, 0x00327D43);  // 00327D3E call 0x003215C0
    Push(c, 0x98u);  // 00327D43 push 0x98
    c.edi = c.eax;  // 00327D48 mov edi, eax
    CallAt(c, 0x00042C10, 0x00327D4F);  // 00327D4A call 0x00042C10
    c.ebx = c.eax;  // 00327D4F mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00327D51 add esp, 0x04
    if (c.ebx != 0) {  // 00327D56 jz 0x00327DB2
        c.edx = R32(c.edi);  // 00327D58 mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 00327D5A lea eax, [esp+0x08]
        Push(c, c.eax);  // 00327D5E push eax
        c.ecx = c.edi;  // 00327D5F mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00327D67);  // 00327D61 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00327D67 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00327D69 mov edx, [edi]
        Push(c, c.ecx);  // 00327D6B push ecx
        c.ecx = c.edi;  // 00327D6C mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00327D74);  // 00327D6E call [edx+0xA4]
        c.eax = R32(c.edi);  // 00327D74 mov eax, [edi]
        Push(c, c.ecx);  // 00327D76 push ecx
        FstpF(c, c.esp);  // 00327D77 fstp [esp]
        Push(c, 0x0u);  // 00327D7A push 0x00
        Push(c, 0x0u);  // 00327D7C push 0x00
        c.ecx = c.edi;  // 00327D7E mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00327D86);  // 00327D80 call [eax+0xCC]
        c.edx = R32(c.edi);  // 00327D86 mov edx, [edi]
        Push(c, c.ecx);  // 00327D88 push ecx
        c.ecx = c.edi;  // 00327D89 mov ecx, edi
        FstpF(c, c.esp);  // 00327D8B fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00327D94);  // 00327D8E call [edx+0xC8]
        c.eax = R32(c.edi);  // 00327D94 mov eax, [edi]
        Push(c, c.ecx);  // 00327D96 push ecx
        c.ecx = c.edi;  // 00327D97 mov ecx, edi
        FstpF(c, c.esp);  // 00327D99 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00327DA2);  // 00327D9C call [eax+0xB0]
        Push(c, c.eax);  // 00327DA2 push eax
        Push(c, c.ebx);  // 00327DA3 push ebx
        c.ecx = 0x40u;  // 00327DA4 mov ecx, 0x40
        c.edx = 0u;  // 00327DA9 xor edx, edx
        CallAt(c, 0x00320690, 0x00327DB0);  // 00327DAB call 0x00320690
        goto loc_00327DB4;  // 00327DB0 jmp 0x00327DB4
    }
    c.eax = 0u;  // 00327DB2 xor eax, eax
loc_00327DB4:
    W32(c.esi + 0x10Cu, c.eax);  // 00327DB4 mov [esi+0x10C], eax
    c.edx = R32(c.eax);  // 00327DBA mov edx, [eax]
    Push(c, 0x1u);  // 00327DBC push 0x01
    c.ecx = c.eax;  // 00327DBE mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00327DC6);  // 00327DC0 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x10Cu);  // 00327DC6 mov ecx, [esi+0x10C]
    c.eax = R32(c.ecx);  // 00327DCC mov eax, [ecx]
    Push(c, 0x3FA66666u);  // 00327DCE push 0x3FA66666
    CallAt(c, R32(c.eax + 0x60u), 0x00327DD6);  // 00327DD3 call [eax+0x60]
    c.edi = Pop(c);  // 00327DD6 pop edi
    c.ebx = Pop(c);  // 00327DD7 pop ebx
    c.esp = c.esp + 0x10u;  // 00327DD8 add esp, 0x10
    return Ret(c);  // 00327DDB ret
}

// FE_SetupSoundMenu: the sound options menu (ecx): the arrows and the MusicVolumeProgbar01 bar, the mp_menu and mp_back pictures, the MusicVolume, ResetToDefault and SaveAndExit texts, the SoundMenu title (FEMENU_OP_SOUND), and a copy of the Helpbar text
void FE_SetupSoundMenu(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00327DE0 push ecx
    Push(c, c.ebx);  // 00327DE1 push ebx
    Push(c, c.esi);  // 00327DE2 push esi
    Push(c, c.edi);  // 00327DE3 push edi
    c.edi = c.eax;  // 00327DE4 mov edi, eax
    c.esi = c.ecx;  // 00327DE6 mov esi, ecx
    Push(c, 0x2u);  // 00327DE8 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 00327DEA mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x00327DF2);  // 00327DED call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 00327DF2 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00327DF5 mov edi, [esi]
    Push(c, 0x0u);  // 00327DF7 push 0x00
    Push(c, c.eax);  // 00327DF9 push eax
    c.ebx = 0x82BD28u;  // 00327DFA mov ebx, 0x82BD28
    CallAt(c, 0x003215C0, 0x00327E04);  // 00327DFF call 0x003215C0
    Push(c, c.eax);  // 00327E04 push eax
    Push(c, 0x0u);  // 00327E05 push 0x00
    c.ecx = c.esi;  // 00327E07 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00327E0C);  // 00327E09 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00327E0C mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00327E0F mov edi, [esi]
    Push(c, 0x0u);  // 00327E11 push 0x00
    Push(c, c.ecx);  // 00327E13 push ecx
    c.ebx = 0x82C2DCu;  // 00327E14 mov ebx, 0x82C2DC
    CallAt(c, 0x003215C0, 0x00327E1E);  // 00327E19 call 0x003215C0
    Push(c, c.eax);  // 00327E1E push eax
    Push(c, 0x1u);  // 00327E1F push 0x01
    c.ecx = c.esi;  // 00327E21 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00327E26);  // 00327E23 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00327E26 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00327E29 mov edi, [esi]
    Push(c, 0x0u);  // 00327E2B push 0x00
    Push(c, c.edx);  // 00327E2D push edx
    c.ebx = 0x82C2D0u;  // 00327E2E mov ebx, 0x82C2D0
    CallAt(c, 0x003215C0, 0x00327E38);  // 00327E33 call 0x003215C0
    Push(c, c.eax);  // 00327E38 push eax
    Push(c, 0x2u);  // 00327E39 push 0x02
    c.ecx = c.esi;  // 00327E3B mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00327E40);  // 00327E3D call [edi+0x04]
    c.eax = R32(c.esi + 0x4u);  // 00327E40 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 00327E43 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 00327E45 mov edx, [ecx]
    Push(c, 0x82C720u);  // 00327E47 push 0x82C720
    CallAt(c, R32(c.edx + 0x30u), 0x00327E4F);  // 00327E4C call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00327E4F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 00327E52 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 00327E55 mov edx, [ecx]
    Push(c, 0x82C2B0u);  // 00327E57 push 0x82C2B0
    CallAt(c, R32(c.edx + 0x30u), 0x00327E5F);  // 00327E5C call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00327E5F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00327E62 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 00327E65 mov edx, [ecx]
    Push(c, 0x82C294u);  // 00327E67 push 0x82C294
    CallAt(c, R32(c.edx + 0x30u), 0x00327E6F);  // 00327E6C call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00327E6F mov eax, [esi+0x34]
    Push(c, c.eax);  // 00327E72 push eax
    c.ebx = 0x82BD1Cu;  // 00327E73 mov ebx, 0x82BD1C
    CallAt(c, 0x003215C0, 0x00327E7D);  // 00327E78 call 0x003215C0
    c.edx = R32(c.eax);  // 00327E7D mov edx, [eax]
    Push(c, 0x82C324u);  // 00327E7F push 0x82C324
    c.ecx = c.eax;  // 00327E84 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00327E89);  // 00327E86 call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 00327E89 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00327E8C push eax
    CallAt(c, 0x003215C0, 0x00327E92);  // 00327E8D call 0x003215C0
    c.edx = R32(c.eax);  // 00327E92 mov edx, [eax]
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 00327E94 mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 00327E99 mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 00327E9E mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 00327EA3 mov byte ptr [esp+0x0F], 0xFF
    c.ecx = R32(c.esp + 0xCu);  // 00327EA8 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00327EAC push ecx
    c.ecx = c.eax;  // 00327EAD mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x00327EB5);  // 00327EAF call [edx+0x90]
    c.eax = R32(c.esi + 0x34u);  // 00327EB5 mov eax, [esi+0x34]
    Push(c, 0x82BD64u);  // 00327EB8 push 0x82BD64
    CallAt(c, 0x00321650, 0x00327EC2);  // 00327EBD call 0x00321650
    c.edx = R32(c.eax);  // 00327EC2 mov edx, [eax]
    Push(c, 0x0u);  // 00327EC4 push 0x00
    c.ecx = c.eax;  // 00327EC6 mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x00327ECB);  // 00327EC8 call [edx+0x7C]
    Push(c, 0x82BD54u);  // 00327ECB push 0x82BD54
    c.eax = R32(c.esi + 0x34u);  // 00327ED0 mov eax, [esi+0x34]
    CallAt(c, 0x00321650, 0x00327ED8);  // 00327ED3 call 0x00321650
    c.edx = R32(c.eax);  // 00327ED8 mov edx, [eax]
    Push(c, 0x0u);  // 00327EDA push 0x00
    c.ecx = c.eax;  // 00327EDC mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x00327EE1);  // 00327EDE call [edx+0x7C]
    c.eax = R32(c.esi + 0x34u);  // 00327EE1 mov eax, [esi+0x34]
    Push(c, 0x82BD04u);  // 00327EE4 push 0x82BD04
    CallAt(c, 0x00321650, 0x00327EEE);  // 00327EE9 call 0x00321650
    W32(c.esi + 0x3Cu, c.eax);  // 00327EEE mov [esi+0x3C], eax
    c.eax = R32(c.esi + 0x34u);  // 00327EF1 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00327EF4 push eax
    c.ebx = 0x82CBD0u;  // 00327EF5 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x00327EFF);  // 00327EFA call 0x003215C0
    Push(c, 0x98u);  // 00327EFF push 0x98
    c.edi = c.eax;  // 00327F04 mov edi, eax
    CallAt(c, 0x00042C10, 0x00327F0B);  // 00327F06 call 0x00042C10
    c.ebx = c.eax;  // 00327F0B mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00327F0D add esp, 0x04
    if (c.ebx != 0) {  // 00327F12 jz 0x00327F6B
        c.edx = R32(c.edi);  // 00327F14 mov edx, [edi]
        c.eax = c.esp + 0xCu;  // 00327F16 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00327F1A push eax
        c.ecx = c.edi;  // 00327F1B mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00327F23);  // 00327F1D call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00327F23 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00327F25 mov edx, [edi]
        Push(c, c.ecx);  // 00327F27 push ecx
        c.ecx = c.edi;  // 00327F28 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00327F30);  // 00327F2A call [edx+0xA4]
        c.eax = R32(c.edi);  // 00327F30 mov eax, [edi]
        Push(c, c.ecx);  // 00327F32 push ecx
        FstpF(c, c.esp);  // 00327F33 fstp [esp]
        Push(c, 0x0u);  // 00327F36 push 0x00
        Push(c, 0x0u);  // 00327F38 push 0x00
        c.ecx = c.edi;  // 00327F3A mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00327F42);  // 00327F3C call [eax+0xCC]
        c.edx = R32(c.edi);  // 00327F42 mov edx, [edi]
        Push(c, c.ecx);  // 00327F44 push ecx
        c.ecx = c.edi;  // 00327F45 mov ecx, edi
        FstpF(c, c.esp);  // 00327F47 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00327F50);  // 00327F4A call [edx+0xC8]
        c.eax = R32(c.edi);  // 00327F50 mov eax, [edi]
        Push(c, c.ecx);  // 00327F52 push ecx
        c.ecx = c.edi;  // 00327F53 mov ecx, edi
        FstpF(c, c.esp);  // 00327F55 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00327F5E);  // 00327F58 call [eax+0xB0]
        Push(c, c.eax);  // 00327F5E push eax
        Push(c, c.ebx);  // 00327F5F push ebx
        c.ecx = 0u;  // 00327F60 xor ecx, ecx
        c.edx = 0u;  // 00327F62 xor edx, edx
        CallAt(c, 0x00320690, 0x00327F69);  // 00327F64 call 0x00320690
        goto loc_00327F6D;  // 00327F69 jmp 0x00327F6D
    }
    c.eax = 0u;  // 00327F6B xor eax, eax
loc_00327F6D:
    W32(c.esi + 0x38u, c.eax);  // 00327F6D mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 00327F70 mov edx, [eax]
    Push(c, 0x1u);  // 00327F72 push 0x01
    c.ecx = c.eax;  // 00327F74 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00327F7C);  // 00327F76 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 00327F7C mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00327F7F mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00327F81 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00327F89);  // 00327F86 call [eax+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 00327F89 mov eax, [esi+0x34]
    Push(c, 0x82C31Cu);  // 00327F8C push 0x82C31C
    CallAt(c, 0x00321650, 0x00327F96);  // 00327F91 call 0x00321650
    c.edi = c.eax;  // 00327F96 mov edi, eax
    c.eax = R32(c.esi + 0x34u);  // 00327F98 mov eax, [esi+0x34]
    Push(c, 0x82C314u);  // 00327F9B push 0x82C314
    CallAt(c, 0x00321650, 0x00327FA5);  // 00327FA0 call 0x00321650
    ua = c.edi;
    c.esi = c.eax;  // 00327FA7 mov esi, eax
    if (ua != 0) {  // 00327FA9 jz 0x00327FB4
        c.edx = R32(c.edi);  // 00327FAB mov edx, [edi]
        Push(c, 0x0u);  // 00327FAD push 0x00
        c.ecx = c.edi;  // 00327FAF mov ecx, edi
        CallAt(c, R32(c.edx + 0x7Cu), 0x00327FB4);  // 00327FB1 call [edx+0x7C]
    }
    if (c.esi != 0) {  // 00327FB6 jz 0x00327FC1
        c.eax = R32(c.esi);  // 00327FB8 mov eax, [esi]
        Push(c, 0x0u);  // 00327FBA push 0x00
        c.ecx = c.esi;  // 00327FBC mov ecx, esi
        CallAt(c, R32(c.eax + 0x7Cu), 0x00327FC1);  // 00327FBE call [eax+0x7C]
    }
    c.edi = Pop(c);  // 00327FC1 pop edi
    c.esi = Pop(c);  // 00327FC2 pop esi
    c.ebx = Pop(c);  // 00327FC3 pop ebx
    c.ecx = Pop(c);  // 00327FC4 pop ecx
    return Ret(c);  // 00327FC5 ret
}

// FE_SetupScreenMenu: the screen options menu (esi): the arrows, the mp_menu and mp_back pictures, the ScreenSize, ResetToDefaults, SaveAndExit and ScreenSizeSelection texts, the ScreenMenu title (FEMENU_OP_SCREEN), and a copy of the Helpbar text
void FE_SetupScreenMenu(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00327FD0 push ecx
    Push(c, c.ebx);  // 00327FD1 push ebx
    Push(c, c.edi);  // 00327FD2 push edi
    c.edi = c.eax;  // 00327FD3 mov edi, eax
    Push(c, 0x2u);  // 00327FD5 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 00327FD7 mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x00327FDF);  // 00327FDA call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 00327FDF mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00327FE2 mov edi, [esi]
    Push(c, 0x0u);  // 00327FE4 push 0x00
    Push(c, c.eax);  // 00327FE6 push eax
    c.ebx = 0x82BDCCu;  // 00327FE7 mov ebx, 0x82BDCC
    CallAt(c, 0x003215C0, 0x00327FF1);  // 00327FEC call 0x003215C0
    Push(c, c.eax);  // 00327FF1 push eax
    Push(c, 0x0u);  // 00327FF2 push 0x00
    c.ecx = c.esi;  // 00327FF4 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00327FF9);  // 00327FF6 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00327FF9 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00327FFC mov edi, [esi]
    Push(c, 0x0u);  // 00327FFE push 0x00
    Push(c, c.ecx);  // 00328000 push ecx
    c.ebx = 0x82BDBCu;  // 00328001 mov ebx, 0x82BDBC
    CallAt(c, 0x003215C0, 0x0032800B);  // 00328006 call 0x003215C0
    Push(c, c.eax);  // 0032800B push eax
    Push(c, 0x1u);  // 0032800C push 0x01
    c.ecx = c.esi;  // 0032800E mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328013);  // 00328010 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00328013 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00328016 mov edi, [esi]
    Push(c, 0x0u);  // 00328018 push 0x00
    Push(c, c.edx);  // 0032801A push edx
    c.ebx = 0x82C2D0u;  // 0032801B mov ebx, 0x82C2D0
    CallAt(c, 0x003215C0, 0x00328025);  // 00328020 call 0x003215C0
    Push(c, c.eax);  // 00328025 push eax
    Push(c, 0x2u);  // 00328026 push 0x02
    c.ecx = c.esi;  // 00328028 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032802D);  // 0032802A call [edi+0x04]
    c.eax = R32(c.esi + 0x4u);  // 0032802D mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 00328030 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 00328032 mov edx, [ecx]
    Push(c, 0x82BDA4u);  // 00328034 push 0x82BDA4
    CallAt(c, R32(c.edx + 0x30u), 0x0032803C);  // 00328039 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0032803C mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0032803F mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 00328042 mov edx, [ecx]
    Push(c, 0x82C2B0u);  // 00328044 push 0x82C2B0
    CallAt(c, R32(c.edx + 0x30u), 0x0032804C);  // 00328049 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0032804C mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0032804F mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 00328052 mov edx, [ecx]
    Push(c, 0x82C294u);  // 00328054 push 0x82C294
    CallAt(c, R32(c.edx + 0x30u), 0x0032805C);  // 00328059 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 0032805C mov eax, [esi+0x34]
    Push(c, c.eax);  // 0032805F push eax
    c.ebx = 0x82BD90u;  // 00328060 mov ebx, 0x82BD90
    CallAt(c, 0x003215C0, 0x0032806A);  // 00328065 call 0x003215C0
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x50u)));  // 0032806A mov cl, byte ptr [esi+0x50]
    ua = (c.ecx & 0xFF);
    W32(c.esi + 0x3Cu, c.eax);  // 0032806F mov [esi+0x3C], eax
    c.ecx = 0x82BD44u;  // 00328072 mov ecx, 0x82BD44
    if (ua == 0) {  // 00328077 jnz 0x0032807E
        c.ecx = 0x82BD34u;  // 00328079 mov ecx, 0x82BD34
    }
    c.edx = R32(c.eax);  // 0032807E mov edx, [eax]
    Push(c, c.ecx);  // 00328080 push ecx
    c.ecx = c.eax;  // 00328081 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00328086);  // 00328083 call [edx+0x6C]
    c.eax = R32(c.esi + 0x4u);  // 00328086 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 00328089 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0032808B mov edx, [ecx]
    c.eax = c.esp + 0x8u;  // 0032808D lea eax, [esp+0x08]
    Push(c, c.eax);  // 00328091 push eax
    CallAt(c, R32(c.edx + 0x84u), 0x00328098);  // 00328092 call [edx+0x84]
    c.ecx = R32(c.esi + 0x3Cu);  // 00328098 mov ecx, [esi+0x3C]
    c.eax = R32(c.eax);  // 0032809B mov eax, [eax]
    c.edx = R32(c.ecx);  // 0032809D mov edx, [ecx]
    Push(c, c.eax);  // 0032809F push eax
    CallAt(c, R32(c.edx + 0x90u), 0x003280A6);  // 003280A0 call [edx+0x90]
    c.ecx = R32(c.esi + 0x34u);  // 003280A6 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003280A9 push ecx
    c.ebx = 0x82BD84u;  // 003280AA mov ebx, 0x82BD84
    CallAt(c, 0x003215C0, 0x003280B4);  // 003280AF call 0x003215C0
    c.edx = R32(c.eax);  // 003280B4 mov edx, [eax]
    Push(c, 0x82BD70u);  // 003280B6 push 0x82BD70
    c.ecx = c.eax;  // 003280BB mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003280C0);  // 003280BD call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 003280C0 mov eax, [esi+0x34]
    Push(c, c.eax);  // 003280C3 push eax
    CallAt(c, 0x003215C0, 0x003280C9);  // 003280C4 call 0x003215C0
    c.edx = R32(c.eax);  // 003280C9 mov edx, [eax]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 003280CB mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 003280D0 mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 003280D5 mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 003280DA mov byte ptr [esp+0x0B], 0xFF
    c.ecx = R32(c.esp + 0x8u);  // 003280DF mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 003280E3 push ecx
    c.ecx = c.eax;  // 003280E4 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x003280EC);  // 003280E6 call [edx+0x90]
    c.eax = R32(c.esi + 0x34u);  // 003280EC mov eax, [esi+0x34]
    Push(c, 0x82BD64u);  // 003280EF push 0x82BD64
    CallAt(c, 0x00321650, 0x003280F9);  // 003280F4 call 0x00321650
    W32(c.esi + 0x44u, c.eax);  // 003280F9 mov [esi+0x44], eax
    c.eax = R32(c.esi + 0x34u);  // 003280FC mov eax, [esi+0x34]
    Push(c, 0x82BD54u);  // 003280FF push 0x82BD54
    CallAt(c, 0x00321650, 0x00328109);  // 00328104 call 0x00321650
    c.ecx = R32(c.esi + 0x44u);  // 00328109 mov ecx, [esi+0x44]
    W32(c.esi + 0x48u, c.eax);  // 0032810C mov [esi+0x48], eax
    c.edx = R32(c.ecx);  // 0032810F mov edx, [ecx]
    c.eax = c.esp + 0x8u;  // 00328111 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00328115 push eax
    CallAt(c, R32(c.edx + 0xACu), 0x0032811C);  // 00328116 call [edx+0xAC]
    c.ecx = R32(c.eax);  // 0032811C mov ecx, [eax]
    W32(c.esi + 0x4Cu, c.ecx);  // 0032811E mov [esi+0x4C], ecx
    c.edx = R32(c.esi + 0x34u);  // 00328121 mov edx, [esi+0x34]
    Push(c, c.edx);  // 00328124 push edx
    c.ebx = 0x82CBD0u;  // 00328125 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x0032812F);  // 0032812A call 0x003215C0
    Push(c, 0x98u);  // 0032812F push 0x98
    c.edi = c.eax;  // 00328134 mov edi, eax
    CallAt(c, 0x00042C10, 0x0032813B);  // 00328136 call 0x00042C10
    c.ebx = c.eax;  // 0032813B mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0032813D add esp, 0x04
    if (c.ebx != 0) {  // 00328142 jz 0x0032819B
        c.eax = R32(c.edi);  // 00328144 mov eax, [edi]
        c.ecx = c.esp + 0x8u;  // 00328146 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0032814A push ecx
        c.ecx = c.edi;  // 0032814B mov ecx, edi
        CallAt(c, R32(c.eax + 0xB4u), 0x00328153);  // 0032814D call [eax+0xB4]
        c.edx = R32(c.eax);  // 00328153 mov edx, [eax]
        c.eax = R32(c.edi);  // 00328155 mov eax, [edi]
        Push(c, c.edx);  // 00328157 push edx
        c.ecx = c.edi;  // 00328158 mov ecx, edi
        CallAt(c, R32(c.eax + 0xA4u), 0x00328160);  // 0032815A call [eax+0xA4]
        c.edx = R32(c.edi);  // 00328160 mov edx, [edi]
        Push(c, c.ecx);  // 00328162 push ecx
        FstpF(c, c.esp);  // 00328163 fstp [esp]
        Push(c, 0x0u);  // 00328166 push 0x00
        Push(c, 0x0u);  // 00328168 push 0x00
        c.ecx = c.edi;  // 0032816A mov ecx, edi
        CallAt(c, R32(c.edx + 0xCCu), 0x00328172);  // 0032816C call [edx+0xCC]
        c.eax = R32(c.edi);  // 00328172 mov eax, [edi]
        Push(c, c.ecx);  // 00328174 push ecx
        c.ecx = c.edi;  // 00328175 mov ecx, edi
        FstpF(c, c.esp);  // 00328177 fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x00328180);  // 0032817A call [eax+0xC8]
        c.edx = R32(c.edi);  // 00328180 mov edx, [edi]
        Push(c, c.ecx);  // 00328182 push ecx
        c.ecx = c.edi;  // 00328183 mov ecx, edi
        FstpF(c, c.esp);  // 00328185 fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x0032818E);  // 00328188 call [edx+0xB0]
        Push(c, c.eax);  // 0032818E push eax
        Push(c, c.ebx);  // 0032818F push ebx
        c.ecx = 0u;  // 00328190 xor ecx, ecx
        c.edx = 0u;  // 00328192 xor edx, edx
        CallAt(c, 0x00320690, 0x00328199);  // 00328194 call 0x00320690
        goto loc_0032819D;  // 00328199 jmp 0x0032819D
    }
    c.eax = 0u;  // 0032819B xor eax, eax
loc_0032819D:
    W32(c.esi + 0x38u, c.eax);  // 0032819D mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 003281A0 mov edx, [eax]
    Push(c, 0x1u);  // 003281A2 push 0x01
    c.ecx = c.eax;  // 003281A4 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003281AC);  // 003281A6 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 003281AC mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 003281AF mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 003281B1 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x003281B9);  // 003281B6 call [eax+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 003281B9 mov eax, [esi+0x34]
    Push(c, 0x82C31Cu);  // 003281BC push 0x82C31C
    CallAt(c, 0x00321650, 0x003281C6);  // 003281C1 call 0x00321650
    c.edi = c.eax;  // 003281C6 mov edi, eax
    c.eax = R32(c.esi + 0x34u);  // 003281C8 mov eax, [esi+0x34]
    Push(c, 0x82C314u);  // 003281CB push 0x82C314
    CallAt(c, 0x00321650, 0x003281D5);  // 003281D0 call 0x00321650
    ua = c.edi;
    c.ebx = c.eax;  // 003281D7 mov ebx, eax
    if (ua != 0) {  // 003281D9 jz 0x003281E4
        c.edx = R32(c.edi);  // 003281DB mov edx, [edi]
        Push(c, 0x0u);  // 003281DD push 0x00
        c.ecx = c.edi;  // 003281DF mov ecx, edi
        CallAt(c, R32(c.edx + 0x7Cu), 0x003281E4);  // 003281E1 call [edx+0x7C]
    }
    if (c.ebx != 0) {  // 003281E6 jz 0x003281F1
        c.eax = R32(c.ebx);  // 003281E8 mov eax, [ebx]
        Push(c, 0x0u);  // 003281EA push 0x00
        c.ecx = c.ebx;  // 003281EC mov ecx, ebx
        CallAt(c, R32(c.eax + 0x7Cu), 0x003281F1);  // 003281EE call [eax+0x7C]
    }
    c.ecx = R32(c.esi + 0x4u);  // 003281F1 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx);  // 003281F4 mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 003281F6 mov edx, [ecx]
    Push(c, 0x1u);  // 003281F8 push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x003281FD);  // 003281FA call [edx+0x20]
    c.edi = Pop(c);  // 003281FD pop edi
    c.ebx = Pop(c);  // 003281FE pop ebx
    c.ecx = Pop(c);  // 003281FF pop ecx
    return Ret(c);  // 00328200 ret
}

// FE_SetupOptionsMenu: the options menu (esi): the Gameplay, Controller and Sound texts, the mp_menu and mp_back pictures, and a copy of the Helpbar text
void FE_SetupOptionsMenu(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00328AF0 sub esp, 0x08
    Push(c, c.ebx);  // 00328AF3 push ebx
    Push(c, c.esi);  // 00328AF4 push esi
    Push(c, c.edi);  // 00328AF5 push edi
    c.edi = c.eax;  // 00328AF6 mov edi, eax
    c.esi = c.ecx;  // 00328AF8 mov esi, ecx
    Push(c, 0x2u);  // 00328AFA push 0x02
    W32(c.esi + 0x34u, c.edi);  // 00328AFC mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x00328B04);  // 00328AFF call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 00328B04 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00328B07 mov edi, [esi]
    Push(c, 0x0u);  // 00328B09 push 0x00
    Push(c, c.eax);  // 00328B0B push eax
    c.ebx = 0x82C370u;  // 00328B0C mov ebx, 0x82C370
    CallAt(c, 0x003215C0, 0x00328B16);  // 00328B11 call 0x003215C0
    Push(c, c.eax);  // 00328B16 push eax
    Push(c, 0x0u);  // 00328B17 push 0x00
    c.ecx = c.esi;  // 00328B19 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328B1E);  // 00328B1B call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00328B1E mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00328B21 mov edi, [esi]
    Push(c, 0x0u);  // 00328B23 push 0x00
    Push(c, c.ecx);  // 00328B25 push ecx
    c.ebx = 0x82C364u;  // 00328B26 mov ebx, 0x82C364
    CallAt(c, 0x003215C0, 0x00328B30);  // 00328B2B call 0x003215C0
    Push(c, c.eax);  // 00328B30 push eax
    Push(c, 0x1u);  // 00328B31 push 0x01
    c.ecx = c.esi;  // 00328B33 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328B38);  // 00328B35 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00328B38 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00328B3B mov edi, [esi]
    Push(c, 0x0u);  // 00328B3D push 0x00
    Push(c, c.edx);  // 00328B3F push edx
    c.ebx = 0x82C35Cu;  // 00328B40 mov ebx, 0x82C35C
    CallAt(c, 0x003215C0, 0x00328B4A);  // 00328B45 call 0x003215C0
    Push(c, c.eax);  // 00328B4A push eax
    Push(c, 0x2u);  // 00328B4B push 0x02
    c.ecx = c.esi;  // 00328B4D mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328B52);  // 00328B4F call [edi+0x04]
    c.eax = R32(c.esi + 0x4u);  // 00328B52 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 00328B55 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 00328B57 mov edx, [ecx]
    Push(c, 0x82C348u);  // 00328B59 push 0x82C348
    CallAt(c, R32(c.edx + 0x30u), 0x00328B61);  // 00328B5E call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328B61 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 00328B64 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 00328B67 mov edx, [ecx]
    Push(c, 0x82C334u);  // 00328B69 push 0x82C334
    CallAt(c, R32(c.edx + 0x30u), 0x00328B71);  // 00328B6E call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328B71 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00328B74 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 00328B77 mov edx, [ecx]
    Push(c, 0x82C324u);  // 00328B79 push 0x82C324
    CallAt(c, R32(c.edx + 0x30u), 0x00328B81);  // 00328B7E call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328B81 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 00328B84 mov ecx, [eax+0x04]
    c.edx = c.eax;  // 00328B87 mov edx, eax
    c.eax = R32(c.ecx);  // 00328B89 mov eax, [ecx]
    c.edi = R32(c.edx);  // 00328B8B mov edi, [edx]
    CallAt(c, R32(c.eax + 0x70u), 0x00328B90);  // 00328B8D call [eax+0x70]
    FstpF(c, c.esp + 0xCu);  // 00328B90 fstp [esp+0x0C]
    c.edx = R32(c.edi);  // 00328B94 mov edx, [edi]
    c.ecx = c.edi;  // 00328B96 mov ecx, edi
    CallAt(c, R32(c.edx + 0x70u), 0x00328B9B);  // 00328B98 call [edx+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 00328B9B fsubr [esp+0x0C]
    c.eax = R32(c.esi + 0x4u);  // 00328B9F mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 00328BA2 mov ecx, [eax]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00328BA4 fmul [0x0083ECB0]
    c.edx = c.eax;  // 00328BAA mov edx, eax
    c.edi = R32(c.edx);  // 00328BAC mov edi, [edx]
    c.edx = R32(c.ecx);  // 00328BAE mov edx, [ecx]
    c.eax = c.ecx;  // 00328BB0 mov eax, ecx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00328BB2 fstp [esp+0x0C]
    c.ebx = R32(c.eax);  // 00328BB6 mov ebx, [eax]
    CallAt(c, R32(c.edx + 0x70u), 0x00328BBB);  // 00328BB8 call [edx+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00328BBB fadd [esp+0x0C]
    c.eax = R32(c.edi);  // 00328BBF mov eax, [edi]
    Push(c, c.ecx);  // 00328BC1 push ecx
    c.ecx = c.edi;  // 00328BC2 mov ecx, edi
    FstpF(c, c.esp);  // 00328BC4 fstp [esp]
    CallAt(c, R32(c.eax + 0x6Cu), 0x00328BCA);  // 00328BC7 call [eax+0x6C]
    Push(c, c.ecx);  // 00328BCA push ecx
    c.ecx = R32(c.esi + 0x4u);  // 00328BCB mov ecx, [esi+0x04]
    FstpF(c, c.esp);  // 00328BCE fstp [esp]
    c.ecx = R32(c.ecx);  // 00328BD1 mov ecx, [ecx]
    CallAt(c, R32(c.ebx + 0x2Cu), 0x00328BD6);  // 00328BD3 call [ebx+0x2C]
    c.eax = R32(c.esi + 0x4u);  // 00328BD6 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 00328BD9 mov ecx, [eax+0x04]
    c.edx = c.eax;  // 00328BDC mov edx, eax
    c.edi = R32(c.edx + 0x4u);  // 00328BDE mov edi, [edx+0x04]
    c.edx = R32(c.ecx);  // 00328BE1 mov edx, [ecx]
    c.eax = c.ecx;  // 00328BE3 mov eax, ecx
    c.ebx = R32(c.eax);  // 00328BE5 mov ebx, [eax]
    CallAt(c, R32(c.edx + 0x70u), 0x00328BEA);  // 00328BE7 call [edx+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00328BEA fadd [esp+0x0C]
    c.eax = R32(c.edi);  // 00328BEE mov eax, [edi]
    Push(c, c.ecx);  // 00328BF0 push ecx
    c.ecx = c.edi;  // 00328BF1 mov ecx, edi
    FstpF(c, c.esp);  // 00328BF3 fstp [esp]
    CallAt(c, R32(c.eax + 0x6Cu), 0x00328BF9);  // 00328BF6 call [eax+0x6C]
    Push(c, c.ecx);  // 00328BF9 push ecx
    c.ecx = R32(c.esi + 0x4u);  // 00328BFA mov ecx, [esi+0x04]
    FstpF(c, c.esp);  // 00328BFD fstp [esp]
    c.ecx = R32(c.ecx + 0x4u);  // 00328C00 mov ecx, [ecx+0x04]
    CallAt(c, R32(c.ebx + 0x2Cu), 0x00328C06);  // 00328C03 call [ebx+0x2C]
    c.eax = R32(c.esi + 0x4u);  // 00328C06 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00328C09 mov ecx, [eax+0x08]
    c.edx = c.eax;  // 00328C0C mov edx, eax
    c.edi = R32(c.edx + 0x8u);  // 00328C0E mov edi, [edx+0x08]
    c.edx = R32(c.ecx);  // 00328C11 mov edx, [ecx]
    c.eax = c.ecx;  // 00328C13 mov eax, ecx
    c.ebx = R32(c.eax);  // 00328C15 mov ebx, [eax]
    CallAt(c, R32(c.edx + 0x70u), 0x00328C1A);  // 00328C17 call [edx+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00328C1A fsub [esp+0x0C]
    c.eax = R32(c.edi);  // 00328C1E mov eax, [edi]
    Push(c, c.ecx);  // 00328C20 push ecx
    c.ecx = c.edi;  // 00328C21 mov ecx, edi
    FstpF(c, c.esp);  // 00328C23 fstp [esp]
    CallAt(c, R32(c.eax + 0x6Cu), 0x00328C29);  // 00328C26 call [eax+0x6C]
    Push(c, c.ecx);  // 00328C29 push ecx
    c.ecx = R32(c.esi + 0x4u);  // 00328C2A mov ecx, [esi+0x04]
    FstpF(c, c.esp);  // 00328C2D fstp [esp]
    c.ecx = R32(c.ecx + 0x8u);  // 00328C30 mov ecx, [ecx+0x08]
    CallAt(c, R32(c.ebx + 0x2Cu), 0x00328C36);  // 00328C33 call [ebx+0x2C]
    c.edx = R32(c.esi + 0x34u);  // 00328C36 mov edx, [esi+0x34]
    Push(c, c.edx);  // 00328C39 push edx
    c.ebx = 0x82CBD0u;  // 00328C3A mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x00328C44);  // 00328C3F call 0x003215C0
    Push(c, 0x98u);  // 00328C44 push 0x98
    c.edi = c.eax;  // 00328C49 mov edi, eax
    CallAt(c, 0x00042C10, 0x00328C50);  // 00328C4B call 0x00042C10
    c.ebx = c.eax;  // 00328C50 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00328C52 add esp, 0x04
    if (c.ebx != 0) {  // 00328C57 jz 0x00328CB0
        c.eax = R32(c.edi);  // 00328C59 mov eax, [edi]
        c.ecx = c.esp + 0xCu;  // 00328C5B lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00328C5F push ecx
        c.ecx = c.edi;  // 00328C60 mov ecx, edi
        CallAt(c, R32(c.eax + 0xB4u), 0x00328C68);  // 00328C62 call [eax+0xB4]
        c.edx = R32(c.eax);  // 00328C68 mov edx, [eax]
        c.eax = R32(c.edi);  // 00328C6A mov eax, [edi]
        Push(c, c.edx);  // 00328C6C push edx
        c.ecx = c.edi;  // 00328C6D mov ecx, edi
        CallAt(c, R32(c.eax + 0xA4u), 0x00328C75);  // 00328C6F call [eax+0xA4]
        c.edx = R32(c.edi);  // 00328C75 mov edx, [edi]
        Push(c, c.ecx);  // 00328C77 push ecx
        FstpF(c, c.esp);  // 00328C78 fstp [esp]
        Push(c, 0x0u);  // 00328C7B push 0x00
        Push(c, 0x0u);  // 00328C7D push 0x00
        c.ecx = c.edi;  // 00328C7F mov ecx, edi
        CallAt(c, R32(c.edx + 0xCCu), 0x00328C87);  // 00328C81 call [edx+0xCC]
        c.eax = R32(c.edi);  // 00328C87 mov eax, [edi]
        Push(c, c.ecx);  // 00328C89 push ecx
        c.ecx = c.edi;  // 00328C8A mov ecx, edi
        FstpF(c, c.esp);  // 00328C8C fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x00328C95);  // 00328C8F call [eax+0xC8]
        c.edx = R32(c.edi);  // 00328C95 mov edx, [edi]
        Push(c, c.ecx);  // 00328C97 push ecx
        c.ecx = c.edi;  // 00328C98 mov ecx, edi
        FstpF(c, c.esp);  // 00328C9A fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x00328CA3);  // 00328C9D call [edx+0xB0]
        Push(c, c.eax);  // 00328CA3 push eax
        Push(c, c.ebx);  // 00328CA4 push ebx
        c.ecx = 0u;  // 00328CA5 xor ecx, ecx
        c.edx = 0u;  // 00328CA7 xor edx, edx
        CallAt(c, 0x00320690, 0x00328CAE);  // 00328CA9 call 0x00320690
        goto loc_00328CB2;  // 00328CAE jmp 0x00328CB2
    }
    c.eax = 0u;  // 00328CB0 xor eax, eax
loc_00328CB2:
    W32(c.esi + 0x38u, c.eax);  // 00328CB2 mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 00328CB5 mov edx, [eax]
    Push(c, 0x1u);  // 00328CB7 push 0x01
    c.ecx = c.eax;  // 00328CB9 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00328CC1);  // 00328CBB call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 00328CC1 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00328CC4 mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00328CC6 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00328CCE);  // 00328CCB call [eax+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 00328CCE mov eax, [esi+0x34]
    Push(c, 0x82C31Cu);  // 00328CD1 push 0x82C31C
    CallAt(c, 0x00321650, 0x00328CDB);  // 00328CD6 call 0x00321650
    c.edi = c.eax;  // 00328CDB mov edi, eax
    c.eax = R32(c.esi + 0x34u);  // 00328CDD mov eax, [esi+0x34]
    Push(c, 0x82C314u);  // 00328CE0 push 0x82C314
    CallAt(c, 0x00321650, 0x00328CEA);  // 00328CE5 call 0x00321650
    ua = c.edi;
    c.esi = c.eax;  // 00328CEC mov esi, eax
    if (ua != 0) {  // 00328CEE jz 0x00328CF9
        c.edx = R32(c.edi);  // 00328CF0 mov edx, [edi]
        Push(c, 0x0u);  // 00328CF2 push 0x00
        c.ecx = c.edi;  // 00328CF4 mov ecx, edi
        CallAt(c, R32(c.edx + 0x7Cu), 0x00328CF9);  // 00328CF6 call [edx+0x7C]
    }
    if (c.esi != 0) {  // 00328CFB jz 0x00328D06
        c.eax = R32(c.esi);  // 00328CFD mov eax, [esi]
        Push(c, 0x0u);  // 00328CFF push 0x00
        c.ecx = c.esi;  // 00328D01 mov ecx, esi
        CallAt(c, R32(c.eax + 0x7Cu), 0x00328D06);  // 00328D03 call [eax+0x7C]
    }
    c.edi = Pop(c);  // 00328D06 pop edi
    c.esi = Pop(c);  // 00328D07 pop esi
    c.ebx = Pop(c);  // 00328D08 pop ebx
    c.esp = c.esp + 0x8u;  // 00328D09 add esp, 0x08
    return Ret(c);  // 00328D0C ret
}

// FE_SetupSinglePlayerMenu: the single player menu (esi): the continue, newgame, chapterselect, saveprofile and switchprofile texts, and a copy of the Helpbar text
void FE_SetupSinglePlayerMenu(X86Context& c) {
    Push(c, c.ecx);  // 00328D10 push ecx
    Push(c, c.ebx);  // 00328D11 push ebx
    Push(c, c.edi);  // 00328D12 push edi
    c.edi = c.eax;  // 00328D13 mov edi, eax
    Push(c, 0x2u);  // 00328D15 push 0x02
    W32(c.esi + 0x38u, c.edi);  // 00328D17 mov [esi+0x38], edi
    CallAt(c, 0x00310070, 0x00328D1F);  // 00328D1A call 0x00310070
    c.eax = R32(c.esi + 0x38u);  // 00328D1F mov eax, [esi+0x38]
    c.edi = R32(c.esi);  // 00328D22 mov edi, [esi]
    Push(c, 0x0u);  // 00328D24 push 0x00
    Push(c, c.eax);  // 00328D26 push eax
    c.ebx = 0x82C420u;  // 00328D27 mov ebx, 0x82C420
    CallAt(c, 0x003215C0, 0x00328D31);  // 00328D2C call 0x003215C0
    Push(c, c.eax);  // 00328D31 push eax
    Push(c, 0x0u);  // 00328D32 push 0x00
    c.ecx = c.esi;  // 00328D34 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328D39);  // 00328D36 call [edi+0x04]
    c.ecx = R32(c.esi + 0x38u);  // 00328D39 mov ecx, [esi+0x38]
    c.edi = R32(c.esi);  // 00328D3C mov edi, [esi]
    Push(c, 0x0u);  // 00328D3E push 0x00
    Push(c, c.ecx);  // 00328D40 push ecx
    c.ebx = 0x82C418u;  // 00328D41 mov ebx, 0x82C418
    CallAt(c, 0x003215C0, 0x00328D4B);  // 00328D46 call 0x003215C0
    Push(c, c.eax);  // 00328D4B push eax
    Push(c, 0x1u);  // 00328D4C push 0x01
    c.ecx = c.esi;  // 00328D4E mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328D53);  // 00328D50 call [edi+0x04]
    c.edx = R32(c.esi + 0x38u);  // 00328D53 mov edx, [esi+0x38]
    c.edi = R32(c.esi);  // 00328D56 mov edi, [esi]
    Push(c, 0x0u);  // 00328D58 push 0x00
    Push(c, c.edx);  // 00328D5A push edx
    c.ebx = 0x82C408u;  // 00328D5B mov ebx, 0x82C408
    CallAt(c, 0x003215C0, 0x00328D65);  // 00328D60 call 0x003215C0
    Push(c, c.eax);  // 00328D65 push eax
    Push(c, 0x2u);  // 00328D66 push 0x02
    c.ecx = c.esi;  // 00328D68 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328D6D);  // 00328D6A call [edi+0x04]
    c.eax = R32(c.esi + 0x38u);  // 00328D6D mov eax, [esi+0x38]
    c.edi = R32(c.esi);  // 00328D70 mov edi, [esi]
    Push(c, 0x0u);  // 00328D72 push 0x00
    Push(c, c.eax);  // 00328D74 push eax
    c.ebx = 0x82C3FCu;  // 00328D75 mov ebx, 0x82C3FC
    CallAt(c, 0x003215C0, 0x00328D7F);  // 00328D7A call 0x003215C0
    Push(c, c.eax);  // 00328D7F push eax
    Push(c, 0x3u);  // 00328D80 push 0x03
    c.ecx = c.esi;  // 00328D82 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328D87);  // 00328D84 call [edi+0x04]
    c.ecx = R32(c.esi + 0x38u);  // 00328D87 mov ecx, [esi+0x38]
    c.edi = R32(c.esi);  // 00328D8A mov edi, [esi]
    Push(c, 0x0u);  // 00328D8C push 0x00
    Push(c, c.ecx);  // 00328D8E push ecx
    c.ebx = 0x82C3ECu;  // 00328D8F mov ebx, 0x82C3EC
    CallAt(c, 0x003215C0, 0x00328D99);  // 00328D94 call 0x003215C0
    Push(c, c.eax);  // 00328D99 push eax
    Push(c, 0x4u);  // 00328D9A push 0x04
    c.ecx = c.esi;  // 00328D9C mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328DA1);  // 00328D9E call [edi+0x04]
    c.edx = R32(c.esi + 0x4u);  // 00328DA1 mov edx, [esi+0x04]
    c.ecx = R32(c.edx);  // 00328DA4 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 00328DA6 mov eax, [ecx]
    Push(c, 0x82C3DCu);  // 00328DA8 push 0x82C3DC
    CallAt(c, R32(c.eax + 0x30u), 0x00328DB0);  // 00328DAD call [eax+0x30]
    c.ecx = R32(c.esi + 0x4u);  // 00328DB0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 00328DB3 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 00328DB6 mov edx, [ecx]
    Push(c, 0x82C3CCu);  // 00328DB8 push 0x82C3CC
    CallAt(c, R32(c.edx + 0x30u), 0x00328DC0);  // 00328DBD call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328DC0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00328DC3 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 00328DC6 mov edx, [ecx]
    Push(c, 0x82C3BCu);  // 00328DC8 push 0x82C3BC
    CallAt(c, R32(c.edx + 0x30u), 0x00328DD0);  // 00328DCD call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328DD0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 00328DD3 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 00328DD6 mov edx, [ecx]
    Push(c, 0x82C3A8u);  // 00328DD8 push 0x82C3A8
    CallAt(c, R32(c.edx + 0x30u), 0x00328DE0);  // 00328DDD call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328DE0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 00328DE3 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 00328DE6 mov edx, [ecx]
    Push(c, 0x82C390u);  // 00328DE8 push 0x82C390
    CallAt(c, R32(c.edx + 0x30u), 0x00328DF0);  // 00328DED call [edx+0x30]
    c.eax = R32(c.esi + 0x38u);  // 00328DF0 mov eax, [esi+0x38]
    Push(c, c.eax);  // 00328DF3 push eax
    c.ebx = 0x82CBD0u;  // 00328DF4 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x00328DFE);  // 00328DF9 call 0x003215C0
    Push(c, 0x98u);  // 00328DFE push 0x98
    c.edi = c.eax;  // 00328E03 mov edi, eax
    CallAt(c, 0x00042C10, 0x00328E0A);  // 00328E05 call 0x00042C10
    c.ebx = c.eax;  // 00328E0A mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00328E0C add esp, 0x04
    if (c.ebx != 0) {  // 00328E11 jz 0x00328E6A
        c.edx = R32(c.edi);  // 00328E13 mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 00328E15 lea eax, [esp+0x08]
        Push(c, c.eax);  // 00328E19 push eax
        c.ecx = c.edi;  // 00328E1A mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00328E22);  // 00328E1C call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00328E22 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00328E24 mov edx, [edi]
        Push(c, c.ecx);  // 00328E26 push ecx
        c.ecx = c.edi;  // 00328E27 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00328E2F);  // 00328E29 call [edx+0xA4]
        c.eax = R32(c.edi);  // 00328E2F mov eax, [edi]
        Push(c, c.ecx);  // 00328E31 push ecx
        FstpF(c, c.esp);  // 00328E32 fstp [esp]
        Push(c, 0x0u);  // 00328E35 push 0x00
        Push(c, 0x0u);  // 00328E37 push 0x00
        c.ecx = c.edi;  // 00328E39 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00328E41);  // 00328E3B call [eax+0xCC]
        c.edx = R32(c.edi);  // 00328E41 mov edx, [edi]
        Push(c, c.ecx);  // 00328E43 push ecx
        c.ecx = c.edi;  // 00328E44 mov ecx, edi
        FstpF(c, c.esp);  // 00328E46 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00328E4F);  // 00328E49 call [edx+0xC8]
        c.eax = R32(c.edi);  // 00328E4F mov eax, [edi]
        Push(c, c.ecx);  // 00328E51 push ecx
        c.ecx = c.edi;  // 00328E52 mov ecx, edi
        FstpF(c, c.esp);  // 00328E54 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00328E5D);  // 00328E57 call [eax+0xB0]
        Push(c, c.eax);  // 00328E5D push eax
        Push(c, c.ebx);  // 00328E5E push ebx
        c.ecx = 0u;  // 00328E5F xor ecx, ecx
        c.edx = 0u;  // 00328E61 xor edx, edx
        CallAt(c, 0x00320690, 0x00328E68);  // 00328E63 call 0x00320690
        goto loc_00328E6C;  // 00328E68 jmp 0x00328E6C
    }
    c.eax = 0u;  // 00328E6A xor eax, eax
loc_00328E6C:
    W32(c.esi + 0x34u, c.eax);  // 00328E6C mov [esi+0x34], eax
    c.edx = R32(c.eax);  // 00328E6F mov edx, [eax]
    Push(c, 0x1u);  // 00328E71 push 0x01
    c.ecx = c.eax;  // 00328E73 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00328E7B);  // 00328E75 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x34u);  // 00328E7B mov ecx, [esi+0x34]
    c.eax = R32(c.ecx);  // 00328E7E mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00328E80 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00328E88);  // 00328E85 call [eax+0x6C]
    c.edi = Pop(c);  // 00328E88 pop edi
    c.ebx = Pop(c);  // 00328E89 pop ebx
    c.ecx = Pop(c);  // 00328E8A pop ecx
    return Ret(c);  // 00328E8B ret
}

// FE_SetupMainMenu: the main menu (esi): the singleplayerselect, multiplayerselect, optionsselect, extrasselect and specialedselect texts, the check0%i pictures, and a copy of the Helpbar text
void FE_SetupMainMenu(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 00328F70 sub esp, 0x10
    Push(c, c.ebx);  // 00328F73 push ebx
    Push(c, c.ebp);  // 00328F74 push ebp
    Push(c, c.edi);  // 00328F75 push edi
    c.edi = c.eax;  // 00328F76 mov edi, eax
    Push(c, 0x2u);  // 00328F78 push 0x02
    W32(c.esi + 0x38u, c.edi);  // 00328F7A mov [esi+0x38], edi
    CallAt(c, 0x00310070, 0x00328F82);  // 00328F7D call 0x00310070
    c.eax = R32(c.esi + 0x38u);  // 00328F82 mov eax, [esi+0x38]
    c.edi = R32(c.esi);  // 00328F85 mov edi, [esi]
    Push(c, 0x0u);  // 00328F87 push 0x00
    Push(c, c.eax);  // 00328F89 push eax
    c.ebx = 0x82C508u;  // 00328F8A mov ebx, 0x82C508
    CallAt(c, 0x003215C0, 0x00328F94);  // 00328F8F call 0x003215C0
    Push(c, c.eax);  // 00328F94 push eax
    Push(c, 0x0u);  // 00328F95 push 0x00
    c.ecx = c.esi;  // 00328F97 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328F9C);  // 00328F99 call [edi+0x04]
    c.ecx = R32(c.esi + 0x38u);  // 00328F9C mov ecx, [esi+0x38]
    c.edi = R32(c.esi);  // 00328F9F mov edi, [esi]
    Push(c, 0x0u);  // 00328FA1 push 0x00
    Push(c, c.ecx);  // 00328FA3 push ecx
    c.ebx = 0x82C4F4u;  // 00328FA4 mov ebx, 0x82C4F4
    CallAt(c, 0x003215C0, 0x00328FAE);  // 00328FA9 call 0x003215C0
    Push(c, c.eax);  // 00328FAE push eax
    Push(c, 0x1u);  // 00328FAF push 0x01
    c.ecx = c.esi;  // 00328FB1 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328FB6);  // 00328FB3 call [edi+0x04]
    c.edx = R32(c.esi + 0x38u);  // 00328FB6 mov edx, [esi+0x38]
    c.edi = R32(c.esi);  // 00328FB9 mov edi, [esi]
    Push(c, 0x0u);  // 00328FBB push 0x00
    Push(c, c.edx);  // 00328FBD push edx
    c.ebx = 0x82C4E4u;  // 00328FBE mov ebx, 0x82C4E4
    CallAt(c, 0x003215C0, 0x00328FC8);  // 00328FC3 call 0x003215C0
    Push(c, c.eax);  // 00328FC8 push eax
    Push(c, 0x2u);  // 00328FC9 push 0x02
    c.ecx = c.esi;  // 00328FCB mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328FD0);  // 00328FCD call [edi+0x04]
    c.eax = R32(c.esi + 0x38u);  // 00328FD0 mov eax, [esi+0x38]
    c.edi = R32(c.esi);  // 00328FD3 mov edi, [esi]
    Push(c, 0x0u);  // 00328FD5 push 0x00
    Push(c, c.eax);  // 00328FD7 push eax
    c.ebx = 0x82C4D4u;  // 00328FD8 mov ebx, 0x82C4D4
    CallAt(c, 0x003215C0, 0x00328FE2);  // 00328FDD call 0x003215C0
    Push(c, c.eax);  // 00328FE2 push eax
    Push(c, 0x3u);  // 00328FE3 push 0x03
    c.ecx = c.esi;  // 00328FE5 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328FEA);  // 00328FE7 call [edi+0x04]
    SetLow8(c.eax, uint32_t(R8(0x95E7F8u)));  // 00328FEA mov al, byte ptr [0x0095E7F8]
    if ((c.eax & 0xFF) != 0) {  // 00328FF1 jz 0x0032900F
        c.ecx = R32(c.esi + 0x38u);  // 00328FF3 mov ecx, [esi+0x38]
        c.edi = R32(c.esi);  // 00328FF6 mov edi, [esi]
        Push(c, 0x0u);  // 00328FF8 push 0x00
        Push(c, c.ecx);  // 00328FFA push ecx
        c.ebx = 0x82C4C4u;  // 00328FFB mov ebx, 0x82C4C4
        CallAt(c, 0x003215C0, 0x00329005);  // 00329000 call 0x003215C0
        Push(c, c.eax);  // 00329005 push eax
        Push(c, 0x4u);  // 00329006 push 0x04
        c.ecx = c.esi;  // 00329008 mov ecx, esi
        CallAt(c, R32(c.edi + 0x4u), 0x0032900D);  // 0032900A call [edi+0x04]
        goto loc_0032902A;  // 0032900D jmp 0x0032902A
    }
    c.edx = R32(c.esi);  // 0032900F mov edx, [esi]
    Push(c, 0x82C4B8u);  // 00329011 push 0x82C4B8
    Push(c, 0x4u);  // 00329016 push 0x04
    c.ecx = c.esi;  // 00329018 mov ecx, esi
    CallAt(c, R32(c.edx + 0x8u), 0x0032901D);  // 0032901A call [edx+0x08]
    c.eax = R32(c.esi + 0x4u);  // 0032901D mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 00329020 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 00329023 mov edx, [ecx]
    Push(c, 0x1u);  // 00329025 push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x0032902A);  // 00329027 call [edx+0x20]
loc_0032902A:
    c.eax = R32(c.esi + 0x4u);  // 0032902A mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0032902D mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0032902F mov edx, [ecx]
    Push(c, 0x82C4A0u);  // 00329031 push 0x82C4A0
    CallAt(c, R32(c.edx + 0x30u), 0x00329039);  // 00329036 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329039 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0032903C mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0032903F mov edx, [ecx]
    Push(c, 0x82C490u);  // 00329041 push 0x82C490
    CallAt(c, R32(c.edx + 0x30u), 0x00329049);  // 00329046 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329049 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0032904C mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0032904F mov edx, [ecx]
    Push(c, 0x82C96Cu);  // 00329051 push 0x82C96C
    CallAt(c, R32(c.edx + 0x30u), 0x00329059);  // 00329056 call [edx+0x30]
    SetLow8(c.eax, uint32_t(R8(0x95E7F8u)));  // 00329059 mov al, byte ptr [0x0095E7F8]
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esi + 0x4u);  // 00329060 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 00329063 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 00329066 mov edx, [ecx]
    if (ua != 0) {  // 00329068 jz 0x00329081
        Push(c, 0x82C478u);  // 0032906A push 0x82C478
        CallAt(c, R32(c.edx + 0x30u), 0x00329072);  // 0032906F call [edx+0x30]
        c.eax = R32(c.esi + 0x4u);  // 00329072 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x10u);  // 00329075 mov ecx, [eax+0x10]
        c.edx = R32(c.ecx);  // 00329078 mov edx, [ecx]
        Push(c, 0x82C464u);  // 0032907A push 0x82C464
        goto loc_00329086;  // 0032907F jmp 0x00329086
    }
    Push(c, 0x82C450u);  // 00329081 push 0x82C450
loc_00329086:
    CallAt(c, R32(c.edx + 0x30u), 0x00329089);  // 00329086 call [edx+0x30]
    c.eax = R32(c.esi + 0x38u);  // 00329089 mov eax, [esi+0x38]
    Push(c, c.eax);  // 0032908C push eax
    c.ebx = 0x82CBD0u;  // 0032908D mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x00329097);  // 00329092 call 0x003215C0
    Push(c, 0x98u);  // 00329097 push 0x98
    c.edi = c.eax;  // 0032909C mov edi, eax
    CallAt(c, 0x00042C10, 0x003290A3);  // 0032909E call 0x00042C10
    c.ebx = c.eax;  // 003290A3 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 003290A5 add esp, 0x04
    if (c.ebx != 0) {  // 003290AA jz 0x00329103
        c.edx = R32(c.edi);  // 003290AC mov edx, [edi]
        c.eax = c.esp + 0xCu;  // 003290AE lea eax, [esp+0x0C]
        Push(c, c.eax);  // 003290B2 push eax
        c.ecx = c.edi;  // 003290B3 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x003290BB);  // 003290B5 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 003290BB mov ecx, [eax]
        c.edx = R32(c.edi);  // 003290BD mov edx, [edi]
        Push(c, c.ecx);  // 003290BF push ecx
        c.ecx = c.edi;  // 003290C0 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x003290C8);  // 003290C2 call [edx+0xA4]
        c.eax = R32(c.edi);  // 003290C8 mov eax, [edi]
        Push(c, c.ecx);  // 003290CA push ecx
        FstpF(c, c.esp);  // 003290CB fstp [esp]
        Push(c, 0x0u);  // 003290CE push 0x00
        Push(c, 0x0u);  // 003290D0 push 0x00
        c.ecx = c.edi;  // 003290D2 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x003290DA);  // 003290D4 call [eax+0xCC]
        c.edx = R32(c.edi);  // 003290DA mov edx, [edi]
        Push(c, c.ecx);  // 003290DC push ecx
        c.ecx = c.edi;  // 003290DD mov ecx, edi
        FstpF(c, c.esp);  // 003290DF fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x003290E8);  // 003290E2 call [edx+0xC8]
        c.eax = R32(c.edi);  // 003290E8 mov eax, [edi]
        Push(c, c.ecx);  // 003290EA push ecx
        c.ecx = c.edi;  // 003290EB mov ecx, edi
        FstpF(c, c.esp);  // 003290ED fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x003290F6);  // 003290F0 call [eax+0xB0]
        Push(c, c.eax);  // 003290F6 push eax
        Push(c, c.ebx);  // 003290F7 push ebx
        c.ecx = 0u;  // 003290F8 xor ecx, ecx
        c.edx = 0u;  // 003290FA xor edx, edx
        CallAt(c, 0x00320690, 0x00329101);  // 003290FC call 0x00320690
        goto loc_00329105;  // 00329101 jmp 0x00329105
    }
    c.eax = 0u;  // 00329103 xor eax, eax
loc_00329105:
    W32(c.esi + 0x34u, c.eax);  // 00329105 mov [esi+0x34], eax
    c.edx = R32(c.eax);  // 00329108 mov edx, [eax]
    Push(c, 0x1u);  // 0032910A push 0x01
    c.ecx = c.eax;  // 0032910C mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00329114);  // 0032910E call [edx+0x13C]
    c.ecx = R32(c.esi + 0x34u);  // 00329114 mov ecx, [esi+0x34]
    c.eax = R32(c.ecx);  // 00329117 mov eax, [ecx]
    Push(c, 0x82C438u);  // 00329119 push 0x82C438
    CallAt(c, R32(c.eax + 0x6Cu), 0x00329121);  // 0032911E call [eax+0x6C]
    SetLow8(c.ebx, uint32_t(R8(0x95E7F8u)));  // 00329121 mov bl, byte ptr [0x0095E7F8]
    c.ecx = 0u;  // 00329127 xor ecx, ecx
    SetLow8(c.ecx, ((c.ebx & 0xFF) != 0) ? 1u : 0u);  // 0032912B setnz cl
    c.eax = 0u;  // 0032912E xor eax, eax
    c.ecx = c.ecx + 0x4u;  // 00329130 add ecx, 0x04
    c.ebp = c.ecx;  // 00329133 mov ebp, ecx
    if (int32_t(c.ebp) <= 0) goto loc_00329191;  // 00329137 jle 0x00329191
    c.esp = c.esp;  // 00329139 lea esp, [esp]
loc_00329140:
    c.ebx = c.eax + 0x1u;  // 00329140 lea ebx, [eax+0x01]
    Push(c, c.ebx);  // 00329143 push ebx
    c.edx = c.esp + 0x14u;  // 00329144 lea edx, [esp+0x14]
    Push(c, 0x82C42Cu);  // 00329148 push 0x82C42C
    Push(c, c.edx);  // 0032914D push edx
    CallAt(c, 0x001EE901, 0x00329153);  // 0032914E call 0x001EE901
    c.edi = R32(c.esi + 0x38u);  // 00329153 mov edi, [esi+0x38]
    c.esp = c.esp + 0xCu;  // 00329156 add esp, 0x0C
    c.eax = c.esp + 0x10u;  // 00329159 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0032915D push eax
    c.eax = c.edi;  // 0032915E mov eax, edi
    CallAt(c, 0x00321650, 0x00329165);  // 00329160 call 0x00321650
    c.edx = R32(c.edi);  // 00329165 mov edx, [edi]
    c.edi = R32(c.edi + 0x8u);  // 00329167 mov edi, [edi+0x08]
    c.ecx = c.edx;  // 0032916A mov ecx, edx
    c.edi = c.edx + c.edi * 4;  // 0032916C lea edi, [edx+edi*4]
    if (c.ecx == c.edi) goto loc_0032917E;  // 00329171 jz 0x0032917E
loc_00329173:
    if (c.eax == R32(c.ecx)) goto loc_00329198;  // 00329175 jz 0x00329198
    c.ecx = c.ecx + 0x4u;  // 00329177 add ecx, 0x04
    if (c.ecx != c.edi) goto loc_00329173;  // 0032917C jnz 0x00329173
loc_0032917E:
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 0032917E or ecx, 0xFFFFFFFF
loc_00329181:
    c.ecx = R32(c.edx + c.ecx * 4);  // 00329181 mov ecx, [edx+ecx*4]
    c.edx = R32(c.ecx);  // 00329184 mov edx, [ecx]
    Push(c, 0x0u);  // 00329186 push 0x00
    CallAt(c, R32(c.edx + 0x34u), 0x0032918B);  // 00329188 call [edx+0x34]
    c.eax = c.ebx;  // 0032918B mov eax, ebx
    if (int32_t(c.eax) < int32_t(c.ebp)) goto loc_00329140;  // 0032918F jl 0x00329140
loc_00329191:
    c.edi = Pop(c);  // 00329191 pop edi
    c.ebp = Pop(c);  // 00329192 pop ebp
    c.ebx = Pop(c);  // 00329193 pop ebx
    c.esp = c.esp + 0x10u;  // 00329194 add esp, 0x10
    return Ret(c);  // 00329197 ret
loc_00329198:
    c.ecx = c.ecx - c.edx;  // 00329198 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0032919A sar ecx, 0x02
    goto loc_00329181;  // 0032919D jmp 0x00329181
}

// FE_SetupPauseMenu: the pause menu (esi): the PauseBackground and whitelines pictures, the GamePaused, Resume, Options, Restart, Quit and XBoxLive texts, and copies of the Helpbar1 and Helpbar2 texts
void FE_SetupPauseMenu(X86Context& c) {
    Push(c, c.ecx);  // 00329C80 push ecx
    Push(c, c.ebx);  // 00329C81 push ebx
    Push(c, c.edi);  // 00329C82 push edi
    c.edi = c.eax;  // 00329C83 mov edi, eax
    Push(c, 0x2u);  // 00329C85 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 00329C87 mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x00329C8F);  // 00329C8A call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 00329C8F mov eax, [esi+0x34]
    Push(c, c.eax);  // 00329C92 push eax
    c.ebx = 0x82C9B8u;  // 00329C93 mov ebx, 0x82C9B8
    CallAt(c, 0x003215C0, 0x00329C9D);  // 00329C98 call 0x003215C0
    c.edx = R32(c.eax);  // 00329C9D mov edx, [eax]
    Push(c, 0x82C9A8u);  // 00329C9F push 0x82C9A8
    c.ecx = c.eax;  // 00329CA4 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00329CA9);  // 00329CA6 call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 00329CA9 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00329CAC mov edi, [esi]
    Push(c, 0x0u);  // 00329CAE push 0x00
    Push(c, c.eax);  // 00329CB0 push eax
    c.ebx = 0x82C9A0u;  // 00329CB1 mov ebx, 0x82C9A0
    CallAt(c, 0x003215C0, 0x00329CBB);  // 00329CB6 call 0x003215C0
    Push(c, c.eax);  // 00329CBB push eax
    Push(c, 0x0u);  // 00329CBC push 0x00
    c.ecx = c.esi;  // 00329CBE mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00329CC3);  // 00329CC0 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00329CC3 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00329CC6 mov edi, [esi]
    Push(c, 0x0u);  // 00329CC8 push 0x00
    Push(c, c.ecx);  // 00329CCA push ecx
    c.ebx = 0x82C998u;  // 00329CCB mov ebx, 0x82C998
    CallAt(c, 0x003215C0, 0x00329CD5);  // 00329CD0 call 0x003215C0
    Push(c, c.eax);  // 00329CD5 push eax
    Push(c, 0x1u);  // 00329CD6 push 0x01
    c.ecx = c.esi;  // 00329CD8 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00329CDD);  // 00329CDA call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00329CDD mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00329CE0 mov edi, [esi]
    Push(c, 0x0u);  // 00329CE2 push 0x00
    Push(c, c.edx);  // 00329CE4 push edx
    c.ebx = 0x82C990u;  // 00329CE5 mov ebx, 0x82C990
    CallAt(c, 0x003215C0, 0x00329CEF);  // 00329CEA call 0x003215C0
    Push(c, c.eax);  // 00329CEF push eax
    Push(c, 0x2u);  // 00329CF0 push 0x02
    c.ecx = c.esi;  // 00329CF2 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00329CF7);  // 00329CF4 call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00329CF7 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00329CFA mov edi, [esi]
    Push(c, 0x0u);  // 00329CFC push 0x00
    Push(c, c.eax);  // 00329CFE push eax
    c.ebx = 0x82C988u;  // 00329CFF mov ebx, 0x82C988
    CallAt(c, 0x003215C0, 0x00329D09);  // 00329D04 call 0x003215C0
    Push(c, c.eax);  // 00329D09 push eax
    Push(c, 0x3u);  // 00329D0A push 0x03
    c.ecx = c.esi;  // 00329D0C mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00329D11);  // 00329D0E call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00329D11 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00329D14 mov edi, [esi]
    Push(c, 0x0u);  // 00329D16 push 0x00
    Push(c, c.ecx);  // 00329D18 push ecx
    c.ebx = 0x82C97Cu;  // 00329D19 mov ebx, 0x82C97C
    CallAt(c, 0x003215C0, 0x00329D23);  // 00329D1E call 0x003215C0
    Push(c, c.eax);  // 00329D23 push eax
    Push(c, 0x4u);  // 00329D24 push 0x04
    c.ecx = c.esi;  // 00329D26 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00329D2B);  // 00329D28 call [edi+0x04]
    c.edx = R32(c.esi + 0x4u);  // 00329D2B mov edx, [esi+0x04]
    c.ecx = R32(c.edx + 0x4u);  // 00329D2E mov ecx, [edx+0x04]
    c.eax = R32(c.ecx);  // 00329D31 mov eax, [ecx]
    Push(c, 0x82C96Cu);  // 00329D33 push 0x82C96C
    CallAt(c, R32(c.eax + 0x30u), 0x00329D3B);  // 00329D38 call [eax+0x30]
    c.ecx = R32(c.esi + 0x4u);  // 00329D3B mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 00329D3E mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx);  // 00329D41 mov edx, [ecx]
    Push(c, 0x82C954u);  // 00329D43 push 0x82C954
    CallAt(c, R32(c.edx + 0x30u), 0x00329D4B);  // 00329D48 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329D4B mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 00329D4E mov ecx, [eax]
    c.edx = R32(c.ecx);  // 00329D50 mov edx, [ecx]
    Push(c, 0x82C940u);  // 00329D52 push 0x82C940
    CallAt(c, R32(c.edx + 0x30u), 0x00329D5A);  // 00329D57 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329D5A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 00329D5D mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 00329D60 mov edx, [ecx]
    Push(c, 0x82C92Cu);  // 00329D62 push 0x82C92C
    CallAt(c, R32(c.edx + 0x30u), 0x00329D6A);  // 00329D67 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329D6A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 00329D6D mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 00329D70 mov edx, [ecx]
    Push(c, 0x82C91Cu);  // 00329D72 push 0x82C91C
    CallAt(c, R32(c.edx + 0x30u), 0x00329D7A);  // 00329D77 call [edx+0x30]
    c.edi = 0u;  // 00329D7A xor edi, edi
    c.esp = c.esp;  // 00329D7C lea esp, [esp]
loc_00329D80:
    c.eax = R32(c.esi + 0x4u);  // 00329D80 mov eax, [esi+0x04]
    c.ecx = R32(c.edi + c.eax * 1);  // 00329D83 mov ecx, [edi+eax*1]
    c.edx = R32(c.ecx);  // 00329D86 mov edx, [ecx]
    Push(c, 0x3F333333u);  // 00329D88 push 0x3F333333
    CallAt(c, R32(c.edx + 0x5Cu), 0x00329D90);  // 00329D8D call [edx+0x5C]
    c.edi = c.edi + 0x4u;  // 00329D90 add edi, 0x04
    if (int32_t(c.edi) < int32_t(0x14u)) goto loc_00329D80;  // 00329D96 jl 0x00329D80
    c.eax = R32(c.esi + 0x34u);  // 00329D98 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00329D9B push eax
    c.ebx = 0x82C910u;  // 00329D9C mov ebx, 0x82C910
    CallAt(c, 0x003215C0, 0x00329DA6);  // 00329DA1 call 0x003215C0
    Push(c, 0x98u);  // 00329DA6 push 0x98
    c.edi = c.eax;  // 00329DAB mov edi, eax
    CallAt(c, 0x00042C10, 0x00329DB2);  // 00329DAD call 0x00042C10
    c.ebx = c.eax;  // 00329DB2 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00329DB4 add esp, 0x04
    if (c.ebx != 0) {  // 00329DB9 jz 0x00329E12
        c.edx = R32(c.edi);  // 00329DBB mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 00329DBD lea eax, [esp+0x08]
        Push(c, c.eax);  // 00329DC1 push eax
        c.ecx = c.edi;  // 00329DC2 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00329DCA);  // 00329DC4 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00329DCA mov ecx, [eax]
        c.edx = R32(c.edi);  // 00329DCC mov edx, [edi]
        Push(c, c.ecx);  // 00329DCE push ecx
        c.ecx = c.edi;  // 00329DCF mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00329DD7);  // 00329DD1 call [edx+0xA4]
        c.eax = R32(c.edi);  // 00329DD7 mov eax, [edi]
        Push(c, c.ecx);  // 00329DD9 push ecx
        FstpF(c, c.esp);  // 00329DDA fstp [esp]
        Push(c, 0x0u);  // 00329DDD push 0x00
        Push(c, 0x0u);  // 00329DDF push 0x00
        c.ecx = c.edi;  // 00329DE1 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00329DE9);  // 00329DE3 call [eax+0xCC]
        c.edx = R32(c.edi);  // 00329DE9 mov edx, [edi]
        Push(c, c.ecx);  // 00329DEB push ecx
        c.ecx = c.edi;  // 00329DEC mov ecx, edi
        FstpF(c, c.esp);  // 00329DEE fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00329DF7);  // 00329DF1 call [edx+0xC8]
        c.eax = R32(c.edi);  // 00329DF7 mov eax, [edi]
        Push(c, c.ecx);  // 00329DF9 push ecx
        c.ecx = c.edi;  // 00329DFA mov ecx, edi
        FstpF(c, c.esp);  // 00329DFC fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00329E05);  // 00329DFF call [eax+0xB0]
        Push(c, c.eax);  // 00329E05 push eax
        Push(c, c.ebx);  // 00329E06 push ebx
        c.ecx = 0u;  // 00329E07 xor ecx, ecx
        c.edx = 0u;  // 00329E09 xor edx, edx
        CallAt(c, 0x00320690, 0x00329E10);  // 00329E0B call 0x00320690
        goto loc_00329E14;  // 00329E10 jmp 0x00329E14
    }
    c.eax = 0u;  // 00329E12 xor eax, eax
loc_00329E14:
    W32(c.esi + 0x38u, c.eax);  // 00329E14 mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 00329E17 mov edx, [eax]
    Push(c, 0x1u);  // 00329E19 push 0x01
    c.ecx = c.eax;  // 00329E1B mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00329E23);  // 00329E1D call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 00329E23 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00329E26 mov eax, [ecx]
    Push(c, 0x82C8F4u);  // 00329E28 push 0x82C8F4
    CallAt(c, R32(c.eax + 0x6Cu), 0x00329E30);  // 00329E2D call [eax+0x6C]
    c.ecx = R32(c.esi + 0x34u);  // 00329E30 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00329E33 push ecx
    c.ebx = 0x82C8E8u;  // 00329E34 mov ebx, 0x82C8E8
    CallAt(c, 0x003215C0, 0x00329E3E);  // 00329E39 call 0x003215C0
    Push(c, 0x98u);  // 00329E3E push 0x98
    c.edi = c.eax;  // 00329E43 mov edi, eax
    CallAt(c, 0x00042C10, 0x00329E4A);  // 00329E45 call 0x00042C10
    c.ebx = c.eax;  // 00329E4A mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00329E4C add esp, 0x04
    if (c.ebx != 0) {  // 00329E51 jz 0x00329EAA
        c.edx = R32(c.edi);  // 00329E53 mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 00329E55 lea eax, [esp+0x08]
        Push(c, c.eax);  // 00329E59 push eax
        c.ecx = c.edi;  // 00329E5A mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00329E62);  // 00329E5C call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00329E62 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00329E64 mov edx, [edi]
        Push(c, c.ecx);  // 00329E66 push ecx
        c.ecx = c.edi;  // 00329E67 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00329E6F);  // 00329E69 call [edx+0xA4]
        c.eax = R32(c.edi);  // 00329E6F mov eax, [edi]
        Push(c, c.ecx);  // 00329E71 push ecx
        FstpF(c, c.esp);  // 00329E72 fstp [esp]
        Push(c, 0x0u);  // 00329E75 push 0x00
        Push(c, 0x0u);  // 00329E77 push 0x00
        c.ecx = c.edi;  // 00329E79 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00329E81);  // 00329E7B call [eax+0xCC]
        c.edx = R32(c.edi);  // 00329E81 mov edx, [edi]
        Push(c, c.ecx);  // 00329E83 push ecx
        c.ecx = c.edi;  // 00329E84 mov ecx, edi
        FstpF(c, c.esp);  // 00329E86 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00329E8F);  // 00329E89 call [edx+0xC8]
        c.eax = R32(c.edi);  // 00329E8F mov eax, [edi]
        Push(c, c.ecx);  // 00329E91 push ecx
        c.ecx = c.edi;  // 00329E92 mov ecx, edi
        FstpF(c, c.esp);  // 00329E94 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00329E9D);  // 00329E97 call [eax+0xB0]
        Push(c, c.eax);  // 00329E9D push eax
        Push(c, c.ebx);  // 00329E9E push ebx
        c.ecx = 0u;  // 00329E9F xor ecx, ecx
        c.edx = 0u;  // 00329EA1 xor edx, edx
        CallAt(c, 0x00320690, 0x00329EA8);  // 00329EA3 call 0x00320690
        goto loc_00329EAC;  // 00329EA8 jmp 0x00329EAC
    }
    c.eax = 0u;  // 00329EAA xor eax, eax
loc_00329EAC:
    W32(c.esi + 0x3Cu, c.eax);  // 00329EAC mov [esi+0x3C], eax
    c.edx = R32(c.eax);  // 00329EAF mov edx, [eax]
    Push(c, 0x1u);  // 00329EB1 push 0x01
    c.ecx = c.eax;  // 00329EB3 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00329EBB);  // 00329EB5 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x3Cu);  // 00329EBB mov ecx, [esi+0x3C]
    c.eax = R32(c.ecx);  // 00329EBE mov eax, [ecx]
    Push(c, 0x82CA0Cu);  // 00329EC0 push 0x82CA0C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00329EC8);  // 00329EC5 call [eax+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 00329EC8 mov eax, [esi+0x34]
    Push(c, 0x82CA44u);  // 00329ECB push 0x82CA44
    CallAt(c, 0x00321650, 0x00329ED5);  // 00329ED0 call 0x00321650
    c.edi = c.eax;  // 00329ED5 mov edi, eax
    if (c.edi != 0) {  // 00329ED9 jz 0x00329F05
        c.ebx = R32(c.edi);  // 00329EDB mov ebx, [edi]
        c.ecx = c.edi;  // 00329EDD mov ecx, edi
        CallAt(c, R32(c.ebx + 0xA0u), 0x00329EE5);  // 00329EDF call [ebx+0xA0]
        { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00329EE5 fadd [0x0083EB98]
        c.edx = R32(c.edi);  // 00329EEB mov edx, [edi]
        Push(c, c.ecx);  // 00329EED push ecx
        c.ecx = c.edi;  // 00329EEE mov ecx, edi
        FstpF(c, c.esp);  // 00329EF0 fstp [esp]
        CallAt(c, R32(c.edx + 0x9Cu), 0x00329EF9);  // 00329EF3 call [edx+0x9C]
        Push(c, c.ecx);  // 00329EF9 push ecx
        c.ecx = c.edi;  // 00329EFA mov ecx, edi
        FstpF(c, c.esp);  // 00329EFC fstp [esp]
        CallAt(c, R32(c.ebx + 0x8Cu), 0x00329F05);  // 00329EFF call [ebx+0x8C]
    }
    c.eax = R32(c.esi + 0x34u);  // 00329F05 mov eax, [esi+0x34]
    Push(c, 0x82C8DCu);  // 00329F08 push 0x82C8DC
    CallAt(c, 0x00321650, 0x00329F12);  // 00329F0D call 0x00321650
    c.edi = c.eax;  // 00329F12 mov edi, eax
    if (c.edi != 0) {  // 00329F16 jz 0x00329F42
        c.ebx = R32(c.edi);  // 00329F18 mov ebx, [edi]
        c.ecx = c.edi;  // 00329F1A mov ecx, edi
        CallAt(c, R32(c.ebx + 0xA0u), 0x00329F22);  // 00329F1C call [ebx+0xA0]
        { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00329F22 fadd [0x0083EB98]
        c.eax = R32(c.edi);  // 00329F28 mov eax, [edi]
        Push(c, c.ecx);  // 00329F2A push ecx
        c.ecx = c.edi;  // 00329F2B mov ecx, edi
        FstpF(c, c.esp);  // 00329F2D fstp [esp]
        CallAt(c, R32(c.eax + 0x9Cu), 0x00329F36);  // 00329F30 call [eax+0x9C]
        Push(c, c.ecx);  // 00329F36 push ecx
        c.ecx = c.edi;  // 00329F37 mov ecx, edi
        FstpF(c, c.esp);  // 00329F39 fstp [esp]
        CallAt(c, R32(c.ebx + 0x8Cu), 0x00329F42);  // 00329F3C call [ebx+0x8C]
    }
    c.eax = R32(c.esi + 0x38u);  // 00329F42 mov eax, [esi+0x38]
    c.ebx = R32(c.eax);  // 00329F45 mov ebx, [eax]
    c.edi = c.eax;  // 00329F47 mov edi, eax
    c.ecx = c.eax;  // 00329F49 mov ecx, eax
    CallAt(c, R32(c.ebx + 0xCCu), 0x00329F51);  // 00329F4B call [ebx+0xCC]
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00329F51 fadd [0x0083EB98]
    c.edx = R32(c.edi);  // 00329F57 mov edx, [edi]
    Push(c, c.ecx);  // 00329F59 push ecx
    c.ecx = c.edi;  // 00329F5A mov ecx, edi
    FstpF(c, c.esp);  // 00329F5C fstp [esp]
    CallAt(c, R32(c.edx + 0xC8u), 0x00329F65);  // 00329F5F call [edx+0xC8]
    Push(c, c.ecx);  // 00329F65 push ecx
    c.ecx = R32(c.esi + 0x38u);  // 00329F66 mov ecx, [esi+0x38]
    FstpF(c, c.esp);  // 00329F69 fstp [esp]
    CallAt(c, R32(c.ebx + 0x7Cu), 0x00329F6F);  // 00329F6C call [ebx+0x7C]
    c.eax = R32(c.esi + 0x3Cu);  // 00329F6F mov eax, [esi+0x3C]
    c.ebx = R32(c.eax);  // 00329F72 mov ebx, [eax]
    c.edi = c.eax;  // 00329F74 mov edi, eax
    c.ecx = c.eax;  // 00329F76 mov ecx, eax
    CallAt(c, R32(c.ebx + 0xCCu), 0x00329F7E);  // 00329F78 call [ebx+0xCC]
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00329F7E fadd [0x0083EB98]
    c.eax = R32(c.edi);  // 00329F84 mov eax, [edi]
    Push(c, c.ecx);  // 00329F86 push ecx
    c.ecx = c.edi;  // 00329F87 mov ecx, edi
    FstpF(c, c.esp);  // 00329F89 fstp [esp]
    CallAt(c, R32(c.eax + 0xC8u), 0x00329F92);  // 00329F8C call [eax+0xC8]
    Push(c, c.ecx);  // 00329F92 push ecx
    c.ecx = R32(c.esi + 0x3Cu);  // 00329F93 mov ecx, [esi+0x3C]
    FstpF(c, c.esp);  // 00329F96 fstp [esp]
    CallAt(c, R32(c.ebx + 0x7Cu), 0x00329F9C);  // 00329F99 call [ebx+0x7C]
    c.edi = Pop(c);  // 00329F9C pop edi
    c.ebx = Pop(c);  // 00329F9D pop ebx
    c.ecx = Pop(c);  // 00329F9E pop ecx
    return Ret(c);  // 00329F9F ret
}

// FE_SetupMemcardMenu: the memory card menu (esi): the back01, PauseBackground, letterboxx, Switchteam and lines pictures, and a copy of the Helpbar text (the old copy deleted first)
void FE_SetupMemcardMenu(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00329FE0 push ecx
    Push(c, c.ebx);  // 00329FE1 push ebx
    Push(c, c.edi);  // 00329FE2 push edi
    Push(c, 0x82CA54u);  // 00329FE3 push 0x82CA54
    W32(c.esi + 0x30u, c.eax);  // 00329FE8 mov [esi+0x30], eax
    CallAt(c, 0x00321650, 0x00329FF0);  // 00329FEB call 0x00321650
    W32(c.esi + 0x10u, c.eax);  // 00329FF0 mov [esi+0x10], eax
    c.eax = R32(c.esi + 0x30u);  // 00329FF3 mov eax, [esi+0x30]
    Push(c, 0x82CA44u);  // 00329FF6 push 0x82CA44
    CallAt(c, 0x00321650, 0x0032A000);  // 00329FFB call 0x00321650
    W32(c.esi + 0x14u, c.eax);  // 0032A000 mov [esi+0x14], eax
    c.eax = R32(c.esi + 0x30u);  // 0032A003 mov eax, [esi+0x30]
    Push(c, 0x82CA38u);  // 0032A006 push 0x82CA38
    CallAt(c, 0x00321650, 0x0032A010);  // 0032A00B call 0x00321650
    W32(c.esi + 0x18u, c.eax);  // 0032A010 mov [esi+0x18], eax
    c.eax = R32(c.esi + 0x30u);  // 0032A013 mov eax, [esi+0x30]
    Push(c, 0x82CA2Cu);  // 0032A016 push 0x82CA2C
    CallAt(c, 0x00321650, 0x0032A020);  // 0032A01B call 0x00321650
    W32(c.esi + 0x1Cu, c.eax);  // 0032A020 mov [esi+0x1C], eax
    c.eax = R32(c.esi + 0x30u);  // 0032A023 mov eax, [esi+0x30]
    Push(c, 0x82CA24u);  // 0032A026 push 0x82CA24
    CallAt(c, 0x00321650, 0x0032A030);  // 0032A02B call 0x00321650
    W32(c.esi + 0x20u, c.eax);  // 0032A030 mov [esi+0x20], eax
    c.eax = R32(c.esi + 0x30u);  // 0032A033 mov eax, [esi+0x30]
    Push(c, c.eax);  // 0032A036 push eax
    c.ebx = 0x82CBD0u;  // 0032A037 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x0032A041);  // 0032A03C call 0x003215C0
    c.ecx = R32(c.esi + 0x24u);  // 0032A041 mov ecx, [esi+0x24]
    ua = c.ecx;
    c.edi = c.eax;  // 0032A046 mov edi, eax
    if (ua != 0) {  // 0032A048 jz 0x0032A050
        c.edx = R32(c.ecx);  // 0032A04A mov edx, [ecx]
        Push(c, 0x1u);  // 0032A04C push 0x01
        CallAt(c, R32(c.edx), 0x0032A050);  // 0032A04E call [edx]
    }
    Push(c, 0x98u);  // 0032A050 push 0x98
    CallAt(c, 0x00042C10, 0x0032A05A);  // 0032A055 call 0x00042C10
    c.ebx = c.eax;  // 0032A05A mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0032A05C add esp, 0x04
    if (c.ebx != 0) {  // 0032A061 jz 0x0032A0BA
        c.eax = R32(c.edi);  // 0032A063 mov eax, [edi]
        c.ecx = c.esp + 0x8u;  // 0032A065 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0032A069 push ecx
        c.ecx = c.edi;  // 0032A06A mov ecx, edi
        CallAt(c, R32(c.eax + 0xB4u), 0x0032A072);  // 0032A06C call [eax+0xB4]
        c.edx = R32(c.eax);  // 0032A072 mov edx, [eax]
        c.eax = R32(c.edi);  // 0032A074 mov eax, [edi]
        Push(c, c.edx);  // 0032A076 push edx
        c.ecx = c.edi;  // 0032A077 mov ecx, edi
        CallAt(c, R32(c.eax + 0xA4u), 0x0032A07F);  // 0032A079 call [eax+0xA4]
        c.edx = R32(c.edi);  // 0032A07F mov edx, [edi]
        Push(c, c.ecx);  // 0032A081 push ecx
        FstpF(c, c.esp);  // 0032A082 fstp [esp]
        Push(c, 0x0u);  // 0032A085 push 0x00
        Push(c, 0x0u);  // 0032A087 push 0x00
        c.ecx = c.edi;  // 0032A089 mov ecx, edi
        CallAt(c, R32(c.edx + 0xCCu), 0x0032A091);  // 0032A08B call [edx+0xCC]
        c.eax = R32(c.edi);  // 0032A091 mov eax, [edi]
        Push(c, c.ecx);  // 0032A093 push ecx
        c.ecx = c.edi;  // 0032A094 mov ecx, edi
        FstpF(c, c.esp);  // 0032A096 fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x0032A09F);  // 0032A099 call [eax+0xC8]
        c.edx = R32(c.edi);  // 0032A09F mov edx, [edi]
        Push(c, c.ecx);  // 0032A0A1 push ecx
        c.ecx = c.edi;  // 0032A0A2 mov ecx, edi
        FstpF(c, c.esp);  // 0032A0A4 fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x0032A0AD);  // 0032A0A7 call [edx+0xB0]
        Push(c, c.eax);  // 0032A0AD push eax
        Push(c, c.ebx);  // 0032A0AE push ebx
        c.ecx = 0u;  // 0032A0AF xor ecx, ecx
        c.edx = 0u;  // 0032A0B1 xor edx, edx
        CallAt(c, 0x00320690, 0x0032A0B8);  // 0032A0B3 call 0x00320690
        goto loc_0032A0BC;  // 0032A0B8 jmp 0x0032A0BC
    }
    c.eax = 0u;  // 0032A0BA xor eax, eax
loc_0032A0BC:
    W32(c.esi + 0x24u, c.eax);  // 0032A0BC mov [esi+0x24], eax
    c.edx = R32(c.eax);  // 0032A0BF mov edx, [eax]
    Push(c, 0x1u);  // 0032A0C1 push 0x01
    c.ecx = c.eax;  // 0032A0C3 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x0032A0CB);  // 0032A0C5 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x24u);  // 0032A0CB mov ecx, [esi+0x24]
    c.eax = R32(c.ecx);  // 0032A0CE mov eax, [ecx]
    Push(c, 0x82CA0Cu);  // 0032A0D0 push 0x82CA0C
    CallAt(c, R32(c.eax + 0x6Cu), 0x0032A0D8);  // 0032A0D5 call [eax+0x6C]
    c.edi = Pop(c);  // 0032A0D8 pop edi
    c.ebx = Pop(c);  // 0032A0D9 pop ebx
    c.ecx = Pop(c);  // 0032A0DA pop ecx
    return Ret(c);  // 0032A0DB ret
}

// FE_SetupLoginStatus: the Xbox Live sign-in status (stack argument; its panel in eax, nothing done without one): the login_text text set to FEMENU_NOT_SIGNED_IN, and a copy of the ybutton text kept at +0x1C
void FE_SetupLoginStatus(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.ebp);  // 0032A662 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0032A663 mov ebp, [esp+0x08]
    W32(0x95F47Cu, c.eax);  // 0032A667 mov [0x0095F47C], eax
    if (ua == 0) goto loc_0032A760;  // 0032A66C jz 0x0032A760
    Push(c, c.ebx);  // 0032A672 push ebx
    Push(c, c.esi);  // 0032A673 push esi
    Push(c, c.edi);  // 0032A674 push edi
    Push(c, c.eax);  // 0032A675 push eax
    c.ebx = 0x82CAC0u;  // 0032A676 mov ebx, 0x82CAC0
    CallAt(c, 0x003215C0, 0x0032A680);  // 0032A67B call 0x003215C0
    c.edx = R32(c.eax);  // 0032A680 mov edx, [eax]
    Push(c, 0x82CB98u);  // 0032A682 push 0x82CB98
    c.ecx = c.eax;  // 0032A687 mov ecx, eax
    W32(0x95F478u, c.eax);  // 0032A689 mov [0x0095F478], eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0032A691);  // 0032A68E call [edx+0x6C]
    c.ecx = R32(0x95F478u);  // 0032A691 mov ecx, [0x0095F478]
    SetLow8(c.eax, 0u);  // 0032A697 xor al, al
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0032A699 mov byte ptr [esp+0x14], al
    W8(c.esp + 0x15u, uint8_t((c.eax & 0xFF)));  // 0032A69D mov byte ptr [esp+0x15], al
    W8(c.esp + 0x16u, uint8_t((c.eax & 0xFF)));  // 0032A6A1 mov byte ptr [esp+0x16], al
    c.eax = R32(c.ecx);  // 0032A6A5 mov eax, [ecx]
    W8(c.esp + 0x17u, uint8_t(0xFFu));  // 0032A6A7 mov byte ptr [esp+0x17], 0xFF
    c.edx = R32(c.esp + 0x14u);  // 0032A6AC mov edx, [esp+0x14]
    Push(c, c.edx);  // 0032A6B0 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x0032A6B7);  // 0032A6B1 call [eax+0x90]
    c.eax = R32(0x95F47Cu);  // 0032A6B7 mov eax, [0x0095F47C]
    Push(c, c.eax);  // 0032A6BC push eax
    c.ebx = 0x82CAB8u;  // 0032A6BD mov ebx, 0x82CAB8
    CallAt(c, 0x003215C0, 0x0032A6C7);  // 0032A6C2 call 0x003215C0
    Push(c, 0x98u);  // 0032A6C7 push 0x98
    c.esi = c.eax;  // 0032A6CC mov esi, eax
    CallAt(c, 0x00042C10, 0x0032A6D3);  // 0032A6CE call 0x00042C10
    c.edi = c.eax;  // 0032A6D3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0032A6D5 add esp, 0x04
    if (c.edi != 0) {  // 0032A6DA jz 0x0032A73B
        c.edx = R32(c.esi);  // 0032A6DC mov edx, [esi]
        SetLow8(c.eax, 0xFFu);  // 0032A6DE mov al, 0xFF
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0032A6E0 mov byte ptr [esp+0x14], al
        W8(c.esp + 0x15u, uint8_t((c.eax & 0xFF)));  // 0032A6E4 mov byte ptr [esp+0x15], al
        W8(c.esp + 0x16u, uint8_t((c.eax & 0xFF)));  // 0032A6E8 mov byte ptr [esp+0x16], al
        W8(c.esp + 0x17u, uint8_t((c.eax & 0xFF)));  // 0032A6EC mov byte ptr [esp+0x17], al
        c.ecx = R32(c.esp + 0x14u);  // 0032A6F0 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0032A6F4 push ecx
        c.ecx = c.esi;  // 0032A6F5 mov ecx, esi
        CallAt(c, R32(c.edx + 0xA4u), 0x0032A6FD);  // 0032A6F7 call [edx+0xA4]
        c.eax = R32(c.esi);  // 0032A6FD mov eax, [esi]
        Push(c, c.ecx);  // 0032A6FF push ecx
        FstpF(c, c.esp);  // 0032A700 fstp [esp]
        Push(c, 0x0u);  // 0032A703 push 0x00
        Push(c, 0x0u);  // 0032A705 push 0x00
        c.ecx = c.esi;  // 0032A707 mov ecx, esi
        CallAt(c, R32(c.eax + 0xCCu), 0x0032A70F);  // 0032A709 call [eax+0xCC]
        c.edx = R32(c.esi);  // 0032A70F mov edx, [esi]
        Push(c, c.ecx);  // 0032A711 push ecx
        c.ecx = c.esi;  // 0032A712 mov ecx, esi
        FstpF(c, c.esp);  // 0032A714 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x0032A71D);  // 0032A717 call [edx+0xC8]
        c.eax = R32(c.esi);  // 0032A71D mov eax, [esi]
        Push(c, c.ecx);  // 0032A71F push ecx
        c.ecx = c.esi;  // 0032A720 mov ecx, esi
        FstpF(c, c.esp);  // 0032A722 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x0032A72B);  // 0032A725 call [eax+0xB0]
        Push(c, c.eax);  // 0032A72B push eax
        Push(c, c.edi);  // 0032A72C push edi
        c.ecx = 0u;  // 0032A72D xor ecx, ecx
        c.edx = 0x20u;  // 0032A72F mov edx, 0x20
        CallAt(c, 0x00320690, 0x0032A739);  // 0032A734 call 0x00320690
        goto loc_0032A73D;  // 0032A739 jmp 0x0032A73D
    }
    c.eax = 0u;  // 0032A73B xor eax, eax
loc_0032A73D:
    W32(c.ebp + 0x1Cu, c.eax);  // 0032A73D mov [ebp+0x1C], eax
    c.edx = R32(c.eax);  // 0032A740 mov edx, [eax]
    Push(c, 0x1u);  // 0032A742 push 0x01
    c.ecx = c.eax;  // 0032A744 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x0032A74C);  // 0032A746 call [edx+0x13C]
    c.ecx = R32(c.ebp + 0x1Cu);  // 0032A74C mov ecx, [ebp+0x1C]
    c.eax = R32(c.ecx);  // 0032A74F mov eax, [ecx]
    c.edi = Pop(c);  // 0032A751 pop edi
    c.esi = Pop(c);  // 0032A752 pop esi
    c.ebx = Pop(c);  // 0032A753 pop ebx
    c.ebp = Pop(c);  // 0032A754 pop ebp
    W32(c.esp + 0x4u, 0x82CAA4u);  // 0032A755 mov dword ptr [esp+0x04], 0x82CAA4
    return Jump(c, R32(c.eax + 0x6Cu));  // 0032A75D jmp [eax+0x6C]
loc_0032A760:
    c.ebp = Pop(c);  // 0032A760 pop ebp
    return Ret(c, 0x4);  // 0032A761 ret 0x04
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00324F70) { FE_SetupChapterMenu(ctx); }
DECOMP_FUNC(00325210) { FE_SetupAutosaveMenu(ctx); }
DECOMP_FUNC(00325370) { FE_SetupMissionSuccessFailMenu(ctx); }
DECOMP_FUNC(003256B0) { FE_SetupProfileMenu(ctx); }
DECOMP_FUNC(00325AC0) { FE_SetupCreateProfileMenu(ctx); }
DECOMP_FUNC(00325C90) { FE_SetupControllerDisconnected(ctx); }
DECOMP_FUNC(00325E60) { FE_SetupDifficultyMenu(ctx); }
DECOMP_FUNC(003278B0) { FE_SetupLoadMaubeugeMenu(ctx); }
DECOMP_FUNC(003279B0) { FE_SetupLoadSicilyMenu(ctx); }
DECOMP_FUNC(00327B00) { FE_SetupLoadAfricaMenu(ctx); }
DECOMP_FUNC(00327C70) { FE_SetupLoadingMenu(ctx); }
DECOMP_FUNC(00327DE0) { FE_SetupSoundMenu(ctx); }
DECOMP_FUNC(00327FD0) { FE_SetupScreenMenu(ctx); }
DECOMP_FUNC(00328AF0) { FE_SetupOptionsMenu(ctx); }
DECOMP_FUNC(00328D10) { FE_SetupSinglePlayerMenu(ctx); }
DECOMP_FUNC(00328F70) { FE_SetupMainMenu(ctx); }
DECOMP_FUNC(00329C80) { FE_SetupPauseMenu(ctx); }
DECOMP_FUNC(00329FE0) { FE_SetupMemcardMenu(ctx); }
DECOMP_FUNC(0032A660) { FE_SetupLoginStatus(ctx); }
