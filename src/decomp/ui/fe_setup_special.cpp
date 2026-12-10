// ui / fe_setup_special: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/regs.h"

// ---- from fe_setup.cpp ----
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
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00325370) { FE_SetupMissionSuccessFailMenu(ctx); }
