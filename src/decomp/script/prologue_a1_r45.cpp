// script / PROLOGUE mission section, agent 1 round 45: prologue level script functions that call the engine through the
// script interface's slots (0x922xxx), drafted by tools/decomp/draft.py and reviewed line by line against the game's
// listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses
// as the game. The level's start (LevelScript_prologue_Main), thread bodies, player and dvar set-up and name lookups.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_InitDvarDefaults (0041BA60): for five names (the texts at 0x7F4CCC, 0x7F4CC4, 0x7F4CB0, 0x7F4CA4, 0x7F4C94): when its value (ScrValue_GetString22D8) equals the text at 0x82DFEB (0x11D7C0), the script interface's 0x9222E4 (name, the text at 0x82E098); in an SEH frame
void BroLvl_prologue_InitDvarDefaults(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0041BA60 push 0xFFFFFFFF
    Push(c, 0x33B0BAu);  // 0041BA62 push 0x33B0BA
    c.eax = R32(c.fs_base);  // 0041BA67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041BA6D push eax
    W32(c.fs_base, c.esp);  // 0041BA6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0041BA75 sub esp, 0x08
    Push(c, c.ebx);  // 0041BA78 push ebx
    Push(c, c.esi);  // 0041BA79 push esi
    c.eax = c.esp + 0x8u;  // 0041BA7A lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0041BA7E push 0x7F4CCC
    Push(c, c.eax);  // 0041BA83 push eax
    CallAt(c, 0x0011A6B0, 0x0041BA89);  // 0041BA84 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 0041BA89 push 0x82DFEB
    Push(c, c.eax);  // 0041BA8E push eax
    W32(c.esp + 0x28u, 0x0u);  // 0041BA8F mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D7C0, 0x0041BA9C);  // 0041BA97 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0041BA9C or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0041BA9F add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0041BAA2 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0041BAA6 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 0041BAA8 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0041BAB1);  // 0041BAAC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0041BAB3 jz 0x0041BAC8
        Push(c, 0x82E098u);  // 0041BAB5 push 0x82E098
        Push(c, 0x7F4CCCu);  // 0041BABA push 0x7F4CCC
        CallAt(c, R32(0x9222E4u), 0x0041BAC5);  // 0041BABF call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 0041BAC5 add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 0041BAC8 lea ecx, [esp+0x08]
    Push(c, 0x7F4CC4u);  // 0041BACC push 0x7F4CC4
    Push(c, c.ecx);  // 0041BAD1 push ecx
    CallAt(c, 0x0011A6B0, 0x0041BAD7);  // 0041BAD2 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 0041BAD7 push 0x82DFEB
    Push(c, c.eax);  // 0041BADC push eax
    W32(c.esp + 0x28u, 0x1u);  // 0041BADD mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D7C0, 0x0041BAEA);  // 0041BAE5 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0041BAEA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0041BAED lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0041BAF1 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 0041BAF3 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0041BAFC);  // 0041BAF7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0041BAFE jz 0x0041BB13
        Push(c, 0x82E098u);  // 0041BB00 push 0x82E098
        Push(c, 0x7F4CC4u);  // 0041BB05 push 0x7F4CC4
        CallAt(c, R32(0x9222E4u), 0x0041BB10);  // 0041BB0A call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 0041BB10 add esp, 0x08
    }
    c.edx = c.esp + 0x8u;  // 0041BB13 lea edx, [esp+0x08]
    Push(c, 0x7F4CB0u);  // 0041BB17 push 0x7F4CB0
    Push(c, c.edx);  // 0041BB1C push edx
    CallAt(c, 0x0011A6B0, 0x0041BB22);  // 0041BB1D call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 0041BB22 push 0x82DFEB
    Push(c, c.eax);  // 0041BB27 push eax
    W32(c.esp + 0x28u, 0x2u);  // 0041BB28 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D7C0, 0x0041BB35);  // 0041BB30 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0041BB35 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0041BB38 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0041BB3C mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 0041BB3E mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0041BB47);  // 0041BB42 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0041BB49 jz 0x0041BB5E
        Push(c, 0x82E098u);  // 0041BB4B push 0x82E098
        Push(c, 0x7F4CB0u);  // 0041BB50 push 0x7F4CB0
        CallAt(c, R32(0x9222E4u), 0x0041BB5B);  // 0041BB55 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 0041BB5B add esp, 0x08
    }
    c.eax = c.esp + 0x8u;  // 0041BB5E lea eax, [esp+0x08]
    Push(c, 0x7F4CA4u);  // 0041BB62 push 0x7F4CA4
    Push(c, c.eax);  // 0041BB67 push eax
    CallAt(c, 0x0011A6B0, 0x0041BB6D);  // 0041BB68 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 0041BB6D push 0x82DFEB
    Push(c, c.eax);  // 0041BB72 push eax
    W32(c.esp + 0x28u, 0x3u);  // 0041BB73 mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D7C0, 0x0041BB80);  // 0041BB7B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0041BB80 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0041BB83 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0041BB87 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 0041BB89 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0041BB92);  // 0041BB8D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0041BB94 jz 0x0041BBA9
        Push(c, 0x82E098u);  // 0041BB96 push 0x82E098
        Push(c, 0x7F4CA4u);  // 0041BB9B push 0x7F4CA4
        CallAt(c, R32(0x9222E4u), 0x0041BBA6);  // 0041BBA0 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 0041BBA6 add esp, 0x08
    }
    c.ecx = c.esp + 0xCu;  // 0041BBA9 lea ecx, [esp+0x0C]
    Push(c, 0x7F4C94u);  // 0041BBAD push 0x7F4C94
    Push(c, c.ecx);  // 0041BBB2 push ecx
    CallAt(c, 0x0011A6B0, 0x0041BBB8);  // 0041BBB3 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 0041BBB8 push 0x82DFEB
    Push(c, c.eax);  // 0041BBBD push eax
    W32(c.esp + 0x28u, 0x4u);  // 0041BBBE mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D7C0, 0x0041BBCB);  // 0041BBC6 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0041BBCB add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0041BBCE lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0041BBD2 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 0041BBD4 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0041BBDD);  // 0041BBD8 call 0x0011D640
    c.esi = Pop(c);  // 0041BBDD pop esi
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 0041BBE0 pop ebx
    if (ua != 0) {  // 0041BBE1 jz 0x0041BBF6
        Push(c, 0x82E098u);  // 0041BBE3 push 0x82E098
        Push(c, 0x7F4C94u);  // 0041BBE8 push 0x7F4C94
        CallAt(c, R32(0x9222E4u), 0x0041BBF3);  // 0041BBED call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 0041BBF3 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x8u);  // 0041BBF6 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0041BBFA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0041BC01 add esp, 0x14
    return Ret(c);  // 0041BC04 ret
}

// BroLvl_prologue_ThreadBody41CD70 (0041CD70): a thread body (ent): the script interface's 0x922548 (ent, the text at 0x7F4E50, 0), 0x9228D0 (ent), 0x922444 (0.25, 3.0, the entity's origin from 0x922B20, 1050.0) and 0x9221DC (ent, the text at 0x7F4E40, 0, 0, 0); when the entity's field 0x2F68C7A5 is set (ScrField_IsSet_2F68C7A5) the entity in it deleted (0x922540); in an SEH frame
void BroLvl_prologue_ThreadBody41CD70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041CD70 push 0xFFFFFFFF
    Push(c, 0x33B208u);  // 0041CD72 push 0x33B208
    c.eax = R32(c.fs_base);  // 0041CD77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041CD7D push eax
    W32(c.fs_base, c.esp);  // 0041CD7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0041CD85 sub esp, 0x1C
    Push(c, c.esi);  // 0041CD88 push esi
    Push(c, 0x7F4E50u);  // 0041CD89 push 0x7F4E50
    c.ecx = c.esp + 0x8u;  // 0041CD8E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0041CD97);  // 0041CD92 call 0x0011EB50
    c.esi = R32(c.esp + 0x30u);  // 0041CD97 mov esi, [esp+0x30]
    Push(c, 0x0u);  // 0041CD9B push 0x00
    c.eax = c.esp + 0x8u;  // 0041CD9D lea eax, [esp+0x08]
    Push(c, c.eax);  // 0041CDA1 push eax
    Push(c, c.esi);  // 0041CDA2 push esi
    W32(c.esp + 0x34u, 0x0u);  // 0041CDA3 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922548u), 0x0041CDB1);  // 0041CDAB call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0041CDB1 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0041CDB4 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0041CDB8 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041CDC5);  // 0041CDC0 call 0x0011D640
    Push(c, c.esi);  // 0041CDC5 push esi
    CallAt(c, R32(0x9228D0u), 0x0041CDCC);  // 0041CDC6 call [0x009228D0]
    c.ecx = c.esp + 0x18u;  // 0041CDCC lea ecx, [esp+0x18]
    Push(c, c.esi);  // 0041CDD0 push esi
    Push(c, c.ecx);  // 0041CDD1 push ecx
    CallAt(c, R32(0x922B20u), 0x0041CDD8);  // 0041CDD2 call [0x00922B20]
    c.edx = R32(c.eax);  // 0041CDD8 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 0041CDDA mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 0041CDDE mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 0041CDE1 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 0041CDE5 mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 0041CDE8 push 0x44834000
    c.eax = c.esp + 0x18u;  // 0041CDED lea eax, [esp+0x18]
    Push(c, c.eax);  // 0041CDF1 push eax
    Push(c, 0x40400000u);  // 0041CDF2 push 0x40400000
    Push(c, 0x3E800000u);  // 0041CDF7 push 0x3E800000
    W32(c.esp + 0x2Cu, c.edx);  // 0041CDFC mov [esp+0x2C], edx
    CallAt(c, R32(0x922444u), 0x0041CE06);  // 0041CE00 call [0x00922444]
    c.esp = c.esp + 0x1Cu;  // 0041CE06 add esp, 0x1C
    Push(c, 0x7F4E40u);  // 0041CE09 push 0x7F4E40
    c.ecx = c.esp + 0x8u;  // 0041CE0E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0041CE17);  // 0041CE12 call 0x0011EB50
    Push(c, 0x0u);  // 0041CE17 push 0x00
    Push(c, 0x0u);  // 0041CE19 push 0x00
    Push(c, 0x0u);  // 0041CE1B push 0x00
    c.ecx = c.esp + 0x10u;  // 0041CE1D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0041CE21 push ecx
    Push(c, c.esi);  // 0041CE22 push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 0041CE23 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x0041CE31);  // 0041CE2B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041CE31 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0041CE34 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0041CE38 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041CE45);  // 0041CE40 call 0x0011D640
    Push(c, c.ecx);  // 0041CE45 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0041CE46 mov [esp+0x34], esp
    c.eax = c.esp;  // 0041CE4A mov eax, esp
    c.edx = c.esp + 0x34u;  // 0041CE4C lea edx, [esp+0x34]
    Push(c, c.edx);  // 0041CE50 push edx
    W32(c.eax, c.esi);  // 0041CE51 mov [eax], esi
    CallAt(c, 0x0012D900, 0x0041CE58);  // 0041CE53 call 0x0012D900
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0041CE58 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0041CE5A add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0041CE5F jz 0x0041CE7B
        Push(c, c.ecx);  // 0041CE61 push ecx
        c.eax = c.esp;  // 0041CE62 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0041CE64 mov [esp+0x08], esp
        W32(c.eax, c.esi);  // 0041CE68 mov [eax], esi
        CallAt(c, 0x0012D8B0, 0x0041CE6F);  // 0041CE6A call 0x0012D8B0
        c.eax = R32(c.eax);  // 0041CE6F mov eax, [eax]
        Push(c, c.eax);  // 0041CE71 push eax
        CallAt(c, R32(0x922540u), 0x0041CE78);  // 0041CE72 call [0x00922540]
        c.esp = c.esp + 0x8u;  // 0041CE78 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x20u);  // 0041CE7B mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 0041CE7F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041CE86 pop esi
    c.esp = c.esp + 0x28u;  // 0041CE87 add esp, 0x28
    return Ret(c);  // 0041CE8A ret
}

// BroLvl_prologue_PlayerAllowByMode (0041F1A0): (?, mode) when mode is not the word at 0x922EB4: the player's (0x921CD0) script interface settings 0x922828, 0x922824 and 0x922820 each set with 1, then by mode: 0x70B89A4 sets 0x922828 and 0x922824 back to 0, 0xC1165808 sets 0x922828 and 0x922820 to 0, 0x738B1A5 sets 0x922824 and 0x922820 to 0, 0xC0D4BA61 sets 0x922828 to 0 (the last call a tail jump)
void BroLvl_prologue_PlayerAllowByMode(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 0041F1A0 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 0041F1A5 push esi
    c.esi = R32(c.esp + 0xCu);  // 0041F1A6 mov esi, [esp+0x0C]
    if (c.esi == c.eax) goto loc_0041F298;  // 0041F1AC jz 0x0041F298
    c.eax = R32(0x921CD0u);  // 0041F1B2 mov eax, [0x00921CD0]
    Push(c, 0x1u);  // 0041F1B7 push 0x01
    Push(c, c.eax);  // 0041F1B9 push eax
    CallAt(c, R32(0x922828u), 0x0041F1C0);  // 0041F1BA call [0x00922828]
    c.ecx = R32(0x921CD0u);  // 0041F1C0 mov ecx, [0x00921CD0]
    Push(c, 0x1u);  // 0041F1C6 push 0x01
    Push(c, c.ecx);  // 0041F1C8 push ecx
    CallAt(c, R32(0x922824u), 0x0041F1CF);  // 0041F1C9 call [0x00922824]
    c.edx = R32(0x921CD0u);  // 0041F1CF mov edx, [0x00921CD0]
    Push(c, 0x1u);  // 0041F1D5 push 0x01
    Push(c, c.edx);  // 0041F1D7 push edx
    CallAt(c, R32(0x922820u), 0x0041F1DE);  // 0041F1D8 call [0x00922820]
    c.esp = c.esp + 0x18u;  // 0041F1DE add esp, 0x18
    if (c.esi == 0x70B89A4u) {  // 0041F1E7 jnz 0x0041F213
        c.eax = R32(0x921CD0u);  // 0041F1E9 mov eax, [0x00921CD0]
        Push(c, 0x0u);  // 0041F1EE push 0x00
        Push(c, c.eax);  // 0041F1F0 push eax
        CallAt(c, R32(0x922828u), 0x0041F1F7);  // 0041F1F1 call [0x00922828]
        c.esp = c.esp + 0x8u;  // 0041F1F7 add esp, 0x08
        c.esi = Pop(c);  // 0041F1FA pop esi
        W32(c.esp + 0x8u, 0x0u);  // 0041F1FB mov dword ptr [esp+0x08], 0x00
        c.ecx = R32(0x921CD0u);  // 0041F203 mov ecx, [0x00921CD0]
        W32(c.esp + 0x4u, c.ecx);  // 0041F209 mov [esp+0x04], ecx
        return Jump(c, R32(0x922824u));  // 0041F20D jmp [0x00922824]
    }
    if (c.esi == 0xC1165808u) {  // 0041F219 jnz 0x0041F245
        c.edx = R32(0x921CD0u);  // 0041F21B mov edx, [0x00921CD0]
        Push(c, 0x0u);  // 0041F221 push 0x00
        Push(c, c.edx);  // 0041F223 push edx
        CallAt(c, R32(0x922828u), 0x0041F22A);  // 0041F224 call [0x00922828]
        c.esp = c.esp + 0x8u;  // 0041F22A add esp, 0x08
        c.esi = Pop(c);  // 0041F22D pop esi
        W32(c.esp + 0x8u, 0x0u);  // 0041F22E mov dword ptr [esp+0x08], 0x00
        c.eax = R32(0x921CD0u);  // 0041F236 mov eax, [0x00921CD0]
        W32(c.esp + 0x4u, c.eax);  // 0041F23B mov [esp+0x04], eax
        return Jump(c, R32(0x922820u));  // 0041F23F jmp [0x00922820]
    }
    if (c.esi == 0x738B1A5u) {  // 0041F24B jnz 0x0041F278
        c.ecx = R32(0x921CD0u);  // 0041F24D mov ecx, [0x00921CD0]
        Push(c, 0x0u);  // 0041F253 push 0x00
        Push(c, c.ecx);  // 0041F255 push ecx
        CallAt(c, R32(0x922824u), 0x0041F25C);  // 0041F256 call [0x00922824]
        c.esp = c.esp + 0x8u;  // 0041F25C add esp, 0x08
        c.esi = Pop(c);  // 0041F25F pop esi
        W32(c.esp + 0x8u, 0x0u);  // 0041F260 mov dword ptr [esp+0x08], 0x00
        c.edx = R32(0x921CD0u);  // 0041F268 mov edx, [0x00921CD0]
        W32(c.esp + 0x4u, c.edx);  // 0041F26E mov [esp+0x04], edx
        return Jump(c, R32(0x922820u));  // 0041F272 jmp [0x00922820]
    }
    if (c.esi != 0xC0D4BA61u) goto loc_0041F298;  // 0041F27E jnz 0x0041F298
    c.esi = Pop(c);  // 0041F280 pop esi
    W32(c.esp + 0x8u, 0x0u);  // 0041F281 mov dword ptr [esp+0x08], 0x00
    c.eax = R32(0x921CD0u);  // 0041F289 mov eax, [0x00921CD0]
    W32(c.esp + 0x4u, c.eax);  // 0041F28E mov [esp+0x04], eax
    return Jump(c, R32(0x922828u));  // 0041F292 jmp [0x00922828]
loc_0041F298:
    c.esi = Pop(c);  // 0041F298 pop esi
    return Ret(c);  // 0041F299 ret
}

// BroLvl_prologue_StageNotReached (0041FCB0): (out*, name string) *out = 1, except when the level object's stage word (+0x844) is not the word at 0x922EB4 and the stage of the entity the name finds (0x9221C4 under 0xD786B4C, its string hashed) is the same or later in the order 0x4E43DFD6, 0x3DE9E600, 0x3DE9E603: then 0; in an SEH frame
void BroLvl_prologue_StageNotReached(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0041FCB0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x922EB4u);  // 0041FCB6 mov ecx, [0x00922EB4]
    Push(c, 0xFFFFFFFFu);  // 0041FCBC push 0xFFFFFFFF
    Push(c, 0x33B4DAu);  // 0041FCBE push 0x33B4DA
    Push(c, c.eax);  // 0041FCC3 push eax
    c.eax = R32(0x921CBCu);  // 0041FCC4 mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0041FCC9 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x844u);  // 0041FCD0 mov eax, [eax+0x844]
    c.esp = c.esp - 0x10u;  // 0041FCD6 sub esp, 0x10
    if (c.eax == c.ecx) goto loc_0041FDB6;  // 0041FCDB jz 0x0041FDB6
    c.ecx = c.esp + 0x4u;  // 0041FCE1 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0041FCE5 push ecx
    c.ecx = c.esp + 0x28u;  // 0041FCE6 lea ecx, [esp+0x28]
    CallAt(c, 0x00119E50, 0x0041FCEF);  // 0041FCEA call 0x00119E50
    Push(c, 0x0u);  // 0041FCEF push 0x00
    Push(c, 0x0u);  // 0041FCF1 push 0x00
    Push(c, 0x0u);  // 0041FCF3 push 0x00
    Push(c, 0xD786B4Cu);  // 0041FCF5 push 0xD786B4C
    Push(c, c.eax);  // 0041FCFA push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0041FCFB mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0041FD09);  // 0041FD03 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0041FD09 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0041FD0C lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, c.eax);  // 0041FD10 mov [esp+0x08], eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0041FD14 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041FD21);  // 0041FD1C call 0x0011D640
    c.edx = c.esp + 0xCu;  // 0041FD21 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0041FD25 push edx
    c.ecx = c.esp + 0xCu;  // 0041FD26 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011A0D0, 0x0041FD2F);  // 0041FD2A call 0x0011A0D0
    Push(c, c.eax);  // 0041FD2F push eax
    c.eax = c.esp + 0x4u;  // 0041FD30 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0041FD34 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0041FD35 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D8B0, 0x0041FD42);  // 0041FD3D call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0041FD42 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0041FD45 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0041FD49 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041FD56);  // 0041FD51 call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 0041FD56 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x844u);  // 0041FD5C mov eax, [ecx+0x844]
    if (c.eax == 0x4E43DFD6u) {  // 0041FD67 jnz 0x0041FD7C
        c.eax = R32(c.esp);  // 0041FD69 mov eax, [esp]
        if (c.eax == 0x4E43DFD6u) goto loc_0041FDA0;  // 0041FD71 jz 0x0041FDA0
        if (c.eax == 0x3DE9E600u) goto loc_0041FDA0;  // 0041FD78 jz 0x0041FDA0
        goto loc_0041FD99;  // 0041FD7A jmp 0x0041FD99
    }
    if (c.eax == 0x3DE9E600u) {  // 0041FD81 jnz 0x0041FD8F
        c.eax = R32(c.esp);  // 0041FD83 mov eax, [esp]
        if (c.eax == 0x3DE9E600u) goto loc_0041FDA0;  // 0041FD8B jz 0x0041FDA0
        goto loc_0041FD99;  // 0041FD8D jmp 0x0041FD99
    }
    if (c.eax != 0x3DE9E603u) goto loc_0041FDB6;  // 0041FD94 jnz 0x0041FDB6
    c.eax = R32(c.esp);  // 0041FD96 mov eax, [esp]
loc_0041FD99:
    if (c.eax != 0x3DE9E603u) goto loc_0041FDB6;  // 0041FD9E jnz 0x0041FDB6
loc_0041FDA0:
    c.eax = R32(c.esp + 0x20u);  // 0041FDA0 mov eax, [esp+0x20]
    W8(c.eax, uint8_t(0x0u));  // 0041FDA4 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x10u);  // 0041FDA7 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0041FDAB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0041FDB2 add esp, 0x1C
    return Ret(c);  // 0041FDB5 ret
loc_0041FDB6:
    c.eax = R32(c.esp + 0x20u);  // 0041FDB6 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 0041FDBA mov ecx, [esp+0x10]
    W8(c.eax, uint8_t(0x1u));  // 0041FDBE mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 0041FDC1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0041FDC8 add esp, 0x1C
    return Ret(c);  // 0041FDCB ret
}

// BroLvl_prologue_DeleteNamedPair (004214A0): (?, a) the script interface's 0x922A28 (a) made a string (ScriptString_FromText); the entity it names under 0x93C97595 (0x9221C4) and, when that one is valid (0x922214), the entity its string names under 0xEE2890D4; each of the two still valid deleted (0x922540); the strings released, in an SEH frame
void BroLvl_prologue_DeleteNamedPair(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004214A0 push 0xFFFFFFFF
    Push(c, 0x33B60Cu);  // 004214A2 push 0x33B60C
    c.eax = R32(c.fs_base);  // 004214A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004214AD push eax
    W32(c.fs_base, c.esp);  // 004214AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004214B5 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 004214B8 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 004214BC push esi
    Push(c, c.edi);  // 004214BD push edi
    Push(c, c.eax);  // 004214BE push eax
    CallAt(c, R32(0x922A28u), 0x004214C5);  // 004214BF call [0x00922A28]
    c.esp = c.esp + 0x4u;  // 004214C5 add esp, 0x04
    Push(c, c.eax);  // 004214C8 push eax
    c.ecx = c.esp + 0x28u;  // 004214C9 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004214D2);  // 004214CD call 0x0011EB50
    Push(c, 0x0u);  // 004214D2 push 0x00
    Push(c, 0x0u);  // 004214D4 push 0x00
    Push(c, 0x0u);  // 004214D6 push 0x00
    c.ecx = c.esp + 0x30u;  // 004214D8 lea ecx, [esp+0x30]
    Push(c, 0x93C97595u);  // 004214DC push 0x93C97595
    Push(c, c.ecx);  // 004214E1 push ecx
    W32(c.esp + 0x2Cu, 0x0u);  // 004214E2 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004214F0);  // 004214EA call [0x009221C4]
    c.edi = c.eax;  // 004214F0 mov edi, eax
    Push(c, c.edi);  // 004214F2 push edi
    W32(c.esp + 0x20u, c.edi);  // 004214F3 mov [esp+0x20], edi
    c.esi = 0u;  // 004214F7 xor esi, esi
    CallAt(c, R32(0x922214u), 0x004214FF);  // 004214F9 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004214FF add esp, 0x18
    if (c.eax != 0) {  // 00421504 jz 0x0042153B
        c.edx = c.esp + 0xCu;  // 00421506 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0042150A push edx
        c.ecx = c.esp + 0xCu;  // 0042150B lea ecx, [esp+0x0C]
        CallAt(c, 0x00119EF0, 0x00421514);  // 0042150F call 0x00119EF0
        Push(c, c.esi);  // 00421514 push esi
        Push(c, c.esi);  // 00421515 push esi
        Push(c, c.esi);  // 00421516 push esi
        Push(c, 0xEE2890D4u);  // 00421517 push 0xEE2890D4
        Push(c, c.eax);  // 0042151C push eax
        W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0042151D mov byte ptr [esp+0x2C], 0x01
        CallAt(c, R32(0x9221C4u), 0x00421528);  // 00421522 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00421528 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0042152B lea ecx, [esp+0x0C]
        c.esi = c.eax;  // 0042152F mov esi, eax
        W8(c.esp + 0x18u, uint8_t(0x0u));  // 00421531 mov byte ptr [esp+0x18], 0x00
        CallAt(c, 0x0011D640, 0x0042153B);  // 00421536 call 0x0011D640
    }
    Push(c, c.esi);  // 0042153B push esi
    CallAt(c, R32(0x922214u), 0x00421542);  // 0042153C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00421542 add esp, 0x04
    if (c.eax != 0) {  // 00421547 jz 0x00421553
        Push(c, c.esi);  // 00421549 push esi
        CallAt(c, R32(0x922540u), 0x00421550);  // 0042154A call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00421550 add esp, 0x04
    }
    Push(c, c.edi);  // 00421553 push edi
    CallAt(c, R32(0x922214u), 0x0042155A);  // 00421554 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0042155A add esp, 0x04
    if (c.eax != 0) {  // 0042155F jz 0x0042156B
        Push(c, c.edi);  // 00421561 push edi
        CallAt(c, R32(0x922540u), 0x00421568);  // 00421562 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00421568 add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 0042156B lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0042156F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042157C);  // 00421577 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0042157C mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00421580 pop edi
    c.esi = Pop(c);  // 00421581 pop esi
    W32(c.fs_base, c.ecx);  // 00421582 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00421589 add esp, 0x14
    return Ret(c);  // 0042158C ret
}

// BroLvl_prologue_PlaySoundByName (004230E0): (ent, name string by value) the script interface's 0x9225F0 (ent, the text at 0x7F498C) and 0x922188 (ent, 0xF9ED2681); the name compared (0x11D7C0) with six texts (0x7F5C08 to 0x7F5BB8) to pick the word at 0x8C5800, 0x8C580C, 0x8C5818, 0x8C5824, 0x8C5830 or 0x8C583C (else 0), then 0x9225C8 (ent, that word, the word at 0x8C58B4, 1.0, 0.2, 1.0, 0); the name released, in an SEH frame
void BroLvl_prologue_PlaySoundByName(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004230E0 push 0xFFFFFFFF
    Push(c, 0x33B684u);  // 004230E2 push 0x33B684
    c.eax = R32(c.fs_base);  // 004230E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004230ED push eax
    W32(c.fs_base, c.esp);  // 004230EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004230F5 push ecx
    Push(c, c.esi);  // 004230F6 push esi
    Push(c, c.edi);  // 004230F7 push edi
    Push(c, 0x7F498Cu);  // 004230F8 push 0x7F498C
    c.ecx = c.esp + 0xCu;  // 004230FD lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0x0u);  // 00423101 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x0042310E);  // 00423109 call 0x0011EB50
    c.edi = R32(c.esp + 0x1Cu);  // 0042310E mov edi, [esp+0x1C]
    c.eax = c.esp + 0x8u;  // 00423112 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00423116 push eax
    Push(c, c.edi);  // 00423117 push edi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00423118 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x9225F0u), 0x00423123);  // 0042311D call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00423123 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00423126 lea ecx, [esp+0x08]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0042312A mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00423134);  // 0042312F call 0x0011D640
    Push(c, 0xF9ED2681u);  // 00423134 push 0xF9ED2681
    Push(c, c.edi);  // 00423139 push edi
    CallAt(c, R32(0x922188u), 0x00423140);  // 0042313A call [0x00922188]
    c.ecx = c.esp + 0x28u;  // 00423140 lea ecx, [esp+0x28]
    Push(c, 0x7F5C08u);  // 00423144 push 0x7F5C08
    Push(c, c.ecx);  // 00423149 push ecx
    c.esi = 0u;  // 0042314A xor esi, esi
    CallAt(c, 0x0011D7C0, 0x00423151);  // 0042314C call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00423151 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00423156 jz 0x00423163
        c.esi = R32(0x8C5800u);  // 00423158 mov esi, [0x008C5800]
        goto loc_004231F7;  // 0042315E jmp 0x004231F7
    }
    c.edx = c.esp + 0x20u;  // 00423163 lea edx, [esp+0x20]
    Push(c, 0x7F5BF8u);  // 00423167 push 0x7F5BF8
    Push(c, c.edx);  // 0042316C push edx
    CallAt(c, 0x0011D7C0, 0x00423172);  // 0042316D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00423172 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00423177 jz 0x00423181
        c.esi = R32(0x8C580Cu);  // 00423179 mov esi, [0x008C580C]
        goto loc_004231F7;  // 0042317F jmp 0x004231F7
    }
    c.eax = c.esp + 0x20u;  // 00423181 lea eax, [esp+0x20]
    Push(c, 0x7F5BE8u);  // 00423185 push 0x7F5BE8
    Push(c, c.eax);  // 0042318A push eax
    CallAt(c, 0x0011D7C0, 0x00423190);  // 0042318B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00423190 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00423195 jz 0x0042319F
        c.esi = R32(0x8C5818u);  // 00423197 mov esi, [0x008C5818]
        goto loc_004231F7;  // 0042319D jmp 0x004231F7
    }
    c.ecx = c.esp + 0x20u;  // 0042319F lea ecx, [esp+0x20]
    Push(c, 0x7F5BD8u);  // 004231A3 push 0x7F5BD8
    Push(c, c.ecx);  // 004231A8 push ecx
    CallAt(c, 0x0011D7C0, 0x004231AE);  // 004231A9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004231AE add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004231B3 jz 0x004231BD
        c.esi = R32(0x8C5824u);  // 004231B5 mov esi, [0x008C5824]
        goto loc_004231F7;  // 004231BB jmp 0x004231F7
    }
    c.edx = c.esp + 0x20u;  // 004231BD lea edx, [esp+0x20]
    Push(c, 0x7F5BC8u);  // 004231C1 push 0x7F5BC8
    Push(c, c.edx);  // 004231C6 push edx
    CallAt(c, 0x0011D7C0, 0x004231CC);  // 004231C7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004231CC add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004231D1 jz 0x004231DB
        c.esi = R32(0x8C5830u);  // 004231D3 mov esi, [0x008C5830]
        goto loc_004231F7;  // 004231D9 jmp 0x004231F7
    }
    c.eax = c.esp + 0x20u;  // 004231DB lea eax, [esp+0x20]
    Push(c, 0x7F5BB8u);  // 004231DF push 0x7F5BB8
    Push(c, c.eax);  // 004231E4 push eax
    CallAt(c, 0x0011D7C0, 0x004231EA);  // 004231E5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004231EA add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004231F7;  // 004231EF jz 0x004231F7
    c.esi = R32(0x8C583Cu);  // 004231F1 mov esi, [0x008C583C]
loc_004231F7:
    c.ecx = R32(0x8C58B4u);  // 004231F7 mov ecx, [0x008C58B4]
    Push(c, 0x0u);  // 004231FD push 0x00
    Push(c, 0x3F800000u);  // 004231FF push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00423204 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00423209 push 0x3F800000
    Push(c, c.ecx);  // 0042320E push ecx
    Push(c, c.esi);  // 0042320F push esi
    Push(c, c.edi);  // 00423210 push edi
    CallAt(c, R32(0x9225C8u), 0x00423217);  // 00423211 call [0x009225C8]
    c.esp = c.esp + 0x1Cu;  // 00423217 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 0042321A lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0042321E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042322B);  // 00423226 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0042322B mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0042322F pop edi
    W32(c.fs_base, c.ecx);  // 00423230 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00423237 pop esi
    c.esp = c.esp + 0x10u;  // 00423238 add esp, 0x10
    return Ret(c);  // 0042323B ret
}

// BroLvl_prologue_ThreadBody4268C0 (004268C0): a thread body (ent): when the entity's int field is set (ScrField_IsIntSet) the script interface's 0x9221F4 on its value; 0x9221C0 (ent, 0x6730AE8, the text at 0x7F5148); a thread on the level entity started (Scr_StartThread_ent_vec_f_f_PROLOGUE: body 0x4256B0, the entity's origin from 0x922B20 and the floats at 0x83EBA8 and 0x83EBEC) and a thread 0x41A800 on ent (Scr_AddThreadImport)
void BroLvl_prologue_ThreadBody4268C0(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 004268C0 sub esp, 0x1C
    Push(c, c.esi);  // 004268C3 push esi
    c.esi = R32(c.esp + 0x24u);  // 004268C4 mov esi, [esp+0x24]
    Push(c, c.edi);  // 004268C8 push edi
    Push(c, c.ecx);  // 004268C9 push ecx
    c.eax = c.esp;  // 004268CA mov eax, esp
    W32(c.eax, c.esi);  // 004268CC mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 004268CE lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004268D2 push eax
    CallAt(c, 0x00193E70, 0x004268D8);  // 004268D3 call 0x00193E70
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004268D8 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004268DA add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004268DF jz 0x004268F7
        Push(c, c.ecx);  // 004268E1 push ecx
        c.eax = c.esp;  // 004268E2 mov eax, esp
        W32(c.eax, c.esi);  // 004268E4 mov [eax], esi
        CallAt(c, 0x00193E30, 0x004268EB);  // 004268E6 call 0x00193E30
        c.eax = R32(c.eax);  // 004268EB mov eax, [eax]
        Push(c, c.eax);  // 004268ED push eax
        CallAt(c, R32(0x9221F4u), 0x004268F4);  // 004268EE call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 004268F4 add esp, 0x08
    }
    c.ecx = c.esp + 0x28u;  // 004268F7 lea ecx, [esp+0x28]
    Push(c, 0x7F5148u);  // 004268FB push 0x7F5148
    Push(c, c.ecx);  // 00426900 push ecx
    CallAt(c, 0x0011D890, 0x00426906);  // 00426901 call 0x0011D890
    c.eax = R32(c.eax);  // 00426906 mov eax, [eax]
    Push(c, c.eax);  // 00426908 push eax
    Push(c, 0x6730AE8u);  // 00426909 push 0x6730AE8
    Push(c, c.esi);  // 0042690E push esi
    CallAt(c, R32(0x9221C0u), 0x00426915);  // 0042690F call [0x009221C0]
    c.eax = R32(0x921CBCu);  // 00426915 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x14u;  // 0042691A add esp, 0x14
    if (c.eax != 0) {  // 0042691F jz 0x00426926
        c.edi = c.eax + 0x4u;  // 00426921 lea edi, [eax+0x04]
        goto loc_00426928;  // 00426924 jmp 0x00426928
    }
    c.edi = 0u;  // 00426926 xor edi, edi
loc_00426928:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00426928 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x18u;  // 00426930 lea edx, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00426934 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EBECu));  // 0042693A movss xmm0, dword ptr [0x0083EBEC]
    Push(c, c.esi);  // 00426942 push esi
    Push(c, c.edx);  // 00426943 push edx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00426944 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922B20u), 0x00426950);  // 0042694A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00426950 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00426952 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00426955 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00426958 add esp, 0x08
    W32(c.esp + 0xCu, c.ecx);  // 0042695B mov [esp+0x0C], ecx
    c.ecx = c.esp + 0x28u;  // 0042695F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00426963 push ecx
    W32(c.esp + 0x14u, c.edx);  // 00426964 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 00426968 mov [esp+0x18], eax
    c.edx = c.esp + 0xCu;  // 0042696C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00426970 push edx
    c.eax = c.esp + 0x14u;  // 00426971 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00426975 push eax
    Push(c, c.ecx);  // 00426976 push ecx
    c.ecx = R32(c.edi);  // 00426977 mov ecx, [edi]
    c.eax = c.esp;  // 00426979 mov eax, esp
    Push(c, 0x4256B0u);  // 0042697B push 0x4256B0
    Push(c, 0x0u);  // 00426980 push 0x00
    Push(c, 0x0u);  // 00426982 push 0x00
    Push(c, 0x0u);  // 00426984 push 0x00
    Push(c, 0x0u);  // 00426986 push 0x00
    W32(c.eax, c.ecx);  // 00426988 mov [eax], ecx
    CallAt(c, 0x0045B440, 0x0042698F);  // 0042698A call 0x0045B440
    c.esp = c.esp + 0x20u;  // 0042698F add esp, 0x20
    c.eax = c.esp;  // 00426992 mov eax, esp
    Push(c, 0x41A800u);  // 00426994 push 0x41A800
    Push(c, 0x0u);  // 00426999 push 0x00
    Push(c, 0x0u);  // 0042699B push 0x00
    Push(c, 0x0u);  // 0042699D push 0x00
    Push(c, 0x0u);  // 0042699F push 0x00
    W32(c.eax, c.esi);  // 004269A1 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004269A8);  // 004269A3 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004269A8 add esp, 0x18
    c.edi = Pop(c);  // 004269AB pop edi
    c.esi = Pop(c);  // 004269AC pop esi
    c.esp = c.esp + 0x1Cu;  // 004269AD add esp, 0x1C
    return Ret(c);  // 004269B0 ret
}

// BroLvl_prologue_StartListThread43D4F0 (00444270): (?, name string by value, ent) the name and the text at 0x7F7A7C joined (ScriptString_ConcatText), the list under that name read (Scr_GetArgStrings, 0xD786B4C) and given to 0x43FBD0 with ent; then a thread functor (vtable 0x7F4A64, body 0x43D4F0, holding ent and the floats at 0x83ECE8 and 0x83EBA8) made with the interface's new (0x922928) and started (0x92216C); the vector freed and the strings released, in an SEH frame
void BroLvl_prologue_StartListThread43D4F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00444270 push 0xFFFFFFFF
    Push(c, 0x33CD35u);  // 00444272 push 0x33CD35
    c.eax = R32(c.fs_base);  // 00444277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044427D push eax
    W32(c.fs_base, c.esp);  // 0044427E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00444285 sub esp, 0x14
    Push(c, c.ebx);  // 00444288 push ebx
    Push(c, c.esi);  // 00444289 push esi
    c.ebx = 0u;  // 0044428A xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 0044428C mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00444290 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00444294 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00444298 mov [esp+0x18], ebx
    Push(c, 0x7F7A7Cu);  // 0044429C push 0x7F7A7C
    c.eax = c.esp + 0x34u;  // 004442A1 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004442A5 push eax
    c.ecx = c.esp + 0x10u;  // 004442A6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004442AA push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004442AB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EEC0, 0x004442B5);  // 004442B0 call 0x0011EEC0
    Push(c, c.ebx);  // 004442B5 push ebx
    c.edx = c.esp + 0x20u;  // 004442B6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004442BA push edx
    c.eax = 0xD786B4Cu;  // 004442BB mov eax, 0xD786B4C
    Push(c, c.eax);  // 004442C0 push eax
    c.eax = c.esp + 0x20u;  // 004442C1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004442C5 push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 004442C6 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011F5D0, 0x004442D0);  // 004442CB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004442D0 add esp, 0x10
    c.ecx = c.esp;  // 004442D3 mov ecx, esp
    c.edx = c.esp + 0x1Cu;  // 004442D5 lea edx, [esp+0x1C]
    W32(c.esp + 0x18u, c.esp);  // 004442D9 mov [esp+0x18], esp
    Push(c, c.edx);  // 004442DD push edx
    W32(c.ecx, c.ebx);  // 004442DE mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004442E0 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004442E3 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004442EB);  // 004442E6 call 0x0045C270
    c.esi = R32(c.esp + 0x38u);  // 004442EB mov esi, [esp+0x38]
    Push(c, c.ecx);  // 004442EF push ecx
    c.eax = c.esp;  // 004442F0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004442F2 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004442F6 mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x004442FD);  // 004442F8 call 0x0043FBD0
    LoadSS(c, 0, R32(0x83ECE8u));  // 004442FD movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00444305 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 0044430B movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 00444313 push 0x14
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00444315 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922928u), 0x00444321);  // 0044431B call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00444321 add esp, 0x14
    if (c.eax != c.ebx) {  // 00444326 jz 0x00444348
        c.ecx = R32(c.esp + 0x2Cu);  // 00444328 mov ecx, [esp+0x2C]
        c.edx = R32(c.esp + 0xCu);  // 0044432C mov edx, [esp+0x0C]
        W32(c.eax, 0x7F4A64u);  // 00444330 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 00444336 mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 0044433D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00444340 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00444343 mov [eax+0x10], edx
        goto loc_0044434A;  // 00444346 jmp 0x0044434A
    }
    c.eax = 0u;  // 00444348 xor eax, eax
loc_0044434A:
    Push(c, c.ebx);  // 0044434A push ebx
    Push(c, c.eax);  // 0044434B push eax
    Push(c, c.esi);  // 0044434C push esi
    Push(c, c.ebx);  // 0044434D push ebx
    Push(c, c.ebx);  // 0044434E push ebx
    Push(c, c.ebx);  // 0044434F push ebx
    CallAt(c, R32(0x92216Cu), 0x00444356);  // 00444350 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00444356 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00444359 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0044435D mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D640, 0x00444367);  // 00444362 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 00444367 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0044436D mov byte ptr [esp+0x24], bl
    if (ua != ub) {  // 00444371 jz 0x0044437C
        Push(c, c.eax);  // 00444373 push eax
        CallAt(c, 0x002F5E10, 0x00444379);  // 00444374 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00444379 add esp, 0x04
    }
    c.ecx = c.esp + 0x30u;  // 0044437C lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00444380 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0044438D);  // 00444388 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0044438D mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 00444391 pop esi
    W32(c.fs_base, c.ecx);  // 00444392 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00444399 pop ebx
    c.esp = c.esp + 0x20u;  // 0044439A add esp, 0x20
    return Ret(c);  // 0044439D ret
}

// BroLvl_prologue_StartSectionThreads (004557E0): a thread body (ent): the script interface's 0x9221C0 (ent, 0xE2A210CF, the text at 0x7F89E8) and 0x9221A4 (the level entity, 0xC9FE433D); on the level entity a thread 0x41BE80 with the float at 0x7F4D90 (Scr_StartThread_ent_f_PROLOGUE) and the threads 0x424A00, 0x435C30 and 0x452B90 (Scr_AddThreadImport) started
void BroLvl_prologue_StartSectionThreads(X86Context& c) {
    Push(c, c.ecx);  // 004557E0 push ecx
    c.eax = c.esp;  // 004557E1 lea eax, [esp]
    Push(c, 0x7F89E8u);  // 004557E4 push 0x7F89E8
    Push(c, c.eax);  // 004557E9 push eax
    CallAt(c, 0x0011D890, 0x004557EF);  // 004557EA call 0x0011D890
    c.eax = R32(c.eax);  // 004557EF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004557F1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004557F5 push eax
    Push(c, 0xE2A210CFu);  // 004557F6 push 0xE2A210CF
    Push(c, c.ecx);  // 004557FB push ecx
    CallAt(c, R32(0x9221C0u), 0x00455802);  // 004557FC call [0x009221C0]
    c.eax = R32(0x921CBCu);  // 00455802 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x14u;  // 00455807 add esp, 0x14
    if (c.eax != 0) {  // 0045580C jz 0x00455813
        c.eax = c.eax + 0x4u;  // 0045580E add eax, 0x04
        goto loc_00455815;  // 00455811 jmp 0x00455815
    }
    c.eax = 0u;  // 00455813 xor eax, eax
loc_00455815:
    c.eax = R32(c.eax);  // 00455815 mov eax, [eax]
    Push(c, 0xC9FE433Du);  // 00455817 push 0xC9FE433D
    Push(c, c.eax);  // 0045581C push eax
    CallAt(c, R32(0x9221A4u), 0x00455823);  // 0045581D call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 00455823 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00455828 add esp, 0x08
    if (c.eax != 0) {  // 0045582D jz 0x00455834
        c.ecx = c.eax + 0x4u;  // 0045582F lea ecx, [eax+0x04]
        goto loc_00455836;  // 00455832 jmp 0x00455836
    }
    c.ecx = 0u;  // 00455834 xor ecx, ecx
loc_00455836:
    LoadSS(c, 0, R32(0x7F4D90u));  // 00455836 movss xmm0, dword ptr [0x007F4D90]
    c.edx = c.esp;  // 0045583E lea edx, [esp]
    Push(c, c.edx);  // 00455841 push edx
    Push(c, c.ecx);  // 00455842 push ecx
    c.ecx = R32(c.ecx);  // 00455843 mov ecx, [ecx]
    c.eax = c.esp;  // 00455845 mov eax, esp
    Push(c, 0x41BE80u);  // 00455847 push 0x41BE80
    Push(c, 0x0u);  // 0045584C push 0x00
    Push(c, 0x0u);  // 0045584E push 0x00
    Push(c, 0x0u);  // 00455850 push 0x00
    Push(c, 0x0u);  // 00455852 push 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00455854 movss [esp+0x1C], xmm0
    W32(c.eax, c.ecx);  // 0045585A mov [eax], ecx
    CallAt(c, 0x0045A920, 0x00455861);  // 0045585C call 0x0045A920
    c.eax = R32(0x921CBCu);  // 00455861 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 00455866 add esp, 0x1C
    if (c.eax != 0) {  // 0045586B jz 0x00455872
        c.ecx = c.eax + 0x4u;  // 0045586D lea ecx, [eax+0x04]
        goto loc_00455874;  // 00455870 jmp 0x00455874
    }
    c.ecx = 0u;  // 00455872 xor ecx, ecx
loc_00455874:
    c.edx = R32(c.ecx);  // 00455874 mov edx, [ecx]
    Push(c, c.ecx);  // 00455876 push ecx
    c.eax = c.esp;  // 00455877 mov eax, esp
    Push(c, 0x424A00u);  // 00455879 push 0x424A00
    Push(c, 0x0u);  // 0045587E push 0x00
    Push(c, 0x0u);  // 00455880 push 0x00
    Push(c, 0x0u);  // 00455882 push 0x00
    Push(c, 0x0u);  // 00455884 push 0x00
    W32(c.eax, c.edx);  // 00455886 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0045588D);  // 00455888 call 0x0011A910
    c.eax = R32(0x921CBCu);  // 0045588D mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00455892 add esp, 0x18
    if (c.eax != 0) {  // 00455897 jz 0x0045589E
        c.ecx = c.eax + 0x4u;  // 00455899 lea ecx, [eax+0x04]
        goto loc_004558A0;  // 0045589C jmp 0x004558A0
    }
    c.ecx = 0u;  // 0045589E xor ecx, ecx
loc_004558A0:
    Push(c, c.ecx);  // 004558A0 push ecx
    c.ecx = R32(c.ecx);  // 004558A1 mov ecx, [ecx]
    c.eax = c.esp;  // 004558A3 mov eax, esp
    Push(c, 0x435C30u);  // 004558A5 push 0x435C30
    Push(c, 0x0u);  // 004558AA push 0x00
    Push(c, 0x0u);  // 004558AC push 0x00
    Push(c, 0x0u);  // 004558AE push 0x00
    Push(c, 0x0u);  // 004558B0 push 0x00
    W32(c.eax, c.ecx);  // 004558B2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004558B9);  // 004558B4 call 0x0011A910
    c.eax = R32(0x921CBCu);  // 004558B9 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004558BE add esp, 0x18
    if (c.eax != 0) {  // 004558C3 jz 0x004558CA
        c.eax = c.eax + 0x4u;  // 004558C5 add eax, 0x04
        goto loc_004558CC;  // 004558C8 jmp 0x004558CC
    }
    c.eax = 0u;  // 004558CA xor eax, eax
loc_004558CC:
    c.edx = R32(c.eax);  // 004558CC mov edx, [eax]
    Push(c, c.ecx);  // 004558CE push ecx
    c.ecx = c.esp;  // 004558CF mov ecx, esp
    Push(c, 0x452B90u);  // 004558D1 push 0x452B90
    Push(c, 0x0u);  // 004558D6 push 0x00
    Push(c, 0x0u);  // 004558D8 push 0x00
    Push(c, 0x0u);  // 004558DA push 0x00
    Push(c, 0x0u);  // 004558DC push 0x00
    W32(c.ecx, c.edx);  // 004558DE mov [ecx], edx
    CallAt(c, 0x0011A910, 0x004558E5);  // 004558E0 call 0x0011A910
    c.esp = c.esp + 0x1Cu;  // 004558E5 add esp, 0x1C
    return Ret(c);  // 004558E8 ret
}

// LevelScript_prologue_Main (00458790): the prologue level start: the 0x8C8-byte level object made (0x2FB3D0, BroLvl_prologue_LevelObject_Ctor) and stored at 0x921CC4, 0x921CBC, 0x922EF8 and 0x922EE0; a 0x19C-byte object (0x45D710, vtable 0x7F76A0) stored at 0x921CC8, 0x921CC0, 0x922EFC and 0x922EE4; the level object's +4 from the script interface's 0x9229EC and the player (0x9229F0) stored at 0x922EEC, 0x9236DC and 0x921CD0; then a thread functor (vtable 0x7F5BA0, body 0x458780, the level entity) started through 0x92216C (0x7F8B0C, 0, 0x7F8B1C, the level entity, functor, 1) and its answer stored at 0x9229D8; in an SEH frame
void LevelScript_prologue_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00458790 push 0xFFFFFFFF
    Push(c, 0x33DD0Au);  // 00458792 push 0x33DD0A
    c.eax = R32(c.fs_base);  // 00458797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045879D push eax
    W32(c.fs_base, c.esp);  // 0045879E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004587A5 push ecx
    Push(c, 0x4u);  // 004587A6 push 0x04
    Push(c, 0x8C8u);  // 004587A8 push 0x8C8
    CallAt(c, 0x002FB3D0, 0x004587B2);  // 004587AD call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 004587B2 add esp, 0x08
    W32(c.esp, c.eax);  // 004587B5 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004587BA mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004587C2 jz 0x004587CD
        c.ecx = c.eax;  // 004587C4 mov ecx, eax
        CallAt(c, 0x00466240, 0x004587CB);  // 004587C6 call 0x00466240
        goto loc_004587CF;  // 004587CB jmp 0x004587CF
    }
    c.eax = 0u;  // 004587CD xor eax, eax
loc_004587CF:
    Push(c, c.esi);  // 004587CF push esi
    Push(c, 0x4u);  // 004587D0 push 0x04
    Push(c, 0x19Cu);  // 004587D2 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004587D7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921CC4u, c.eax);  // 004587DF mov [0x00921CC4], eax
    W32(0x921CBCu, c.eax);  // 004587E4 mov [0x00921CBC], eax
    W32(0x922EF8u, c.eax);  // 004587E9 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 004587EE mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x004587F8);  // 004587F3 call 0x002FB3D0
    c.esi = c.eax;  // 004587F8 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004587FA add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 004587FD mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 00458803 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0045880B jz 0x0045881E
        c.ecx = c.esi;  // 0045880D mov ecx, esi
        CallAt(c, 0x0045D710, 0x00458814);  // 0045880F call 0x0045D710
        W32(c.esi, 0x7F76A0u);  // 00458814 mov dword ptr [esi], 0x7F76A0
        c.eax = c.esi;  // 0045881A mov eax, esi
        goto loc_00458820;  // 0045881C jmp 0x00458820
    }
    c.eax = 0u;  // 0045881E xor eax, eax
loc_00458820:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00458820 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921CC8u, c.eax);  // 00458828 mov [0x00921CC8], eax
    W32(0x921CC0u, c.eax);  // 0045882D mov [0x00921CC0], eax
    W32(0x922EFCu, c.eax);  // 00458832 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 00458837 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x00458842);  // 0045883C call [0x009229EC]
    c.ecx = R32(0x921CC4u);  // 00458842 mov ecx, [0x00921CC4]
    W32(c.ecx + 0x4u, c.eax);  // 00458848 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x00458851);  // 0045884B call [0x009229F0]
    Push(c, 0xCu);  // 00458851 push 0x0C
    W32(0x922EECu, c.eax);  // 00458853 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 00458858 mov [0x009236DC], eax
    W32(0x921CD0u, c.eax);  // 0045885D mov [0x00921CD0], eax
    CallAt(c, R32(0x922928u), 0x00458868);  // 00458862 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00458868 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 0045886D pop esi
    if (ua == 0) goto loc_00458895;  // 0045886E jz 0x00458895
    c.ecx = R32(0x921CC4u);  // 00458870 mov ecx, [0x00921CC4]
    if (c.ecx != 0) {  // 00458878 jz 0x0045887F
        c.ecx = c.ecx + 0x4u;  // 0045887A add ecx, 0x04
        goto loc_00458881;  // 0045887D jmp 0x00458881
    }
    c.ecx = 0u;  // 0045887F xor ecx, ecx
loc_00458881:
    W32(c.eax, 0x7F5BA0u);  // 00458881 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x458780u);  // 00458887 mov dword ptr [eax+0x04], 0x458780
    c.edx = R32(c.ecx);  // 0045888E mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 00458890 mov [eax+0x08], edx
    goto loc_00458897;  // 00458893 jmp 0x00458897
loc_00458895:
    c.eax = 0u;  // 00458895 xor eax, eax
loc_00458897:
    c.ecx = R32(0x921CC4u);  // 00458897 mov ecx, [0x00921CC4]
    c.ecx = R32(c.ecx + 0x4u);  // 0045889D mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 004588A0 push 0x01
    Push(c, c.eax);  // 004588A2 push eax
    Push(c, c.ecx);  // 004588A3 push ecx
    Push(c, 0x7F8B1Cu);  // 004588A4 push 0x7F8B1C
    Push(c, 0x0u);  // 004588A9 push 0x00
    Push(c, 0x7F8B0Cu);  // 004588AB push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x004588B6);  // 004588B0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004588B6 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 004588BA mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 004588BF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004588C6 add esp, 0x28
    return Ret(c);  // 004588C9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041BA60) { decomp::BroLvl_prologue_InitDvarDefaults(ctx); }
DECOMP_FUNC(0041CD70) { decomp::BroLvl_prologue_ThreadBody41CD70(ctx); }
DECOMP_FUNC(0041F1A0) { decomp::BroLvl_prologue_PlayerAllowByMode(ctx); }
DECOMP_FUNC(0041FCB0) { decomp::BroLvl_prologue_StageNotReached(ctx); }
DECOMP_FUNC(004214A0) { decomp::BroLvl_prologue_DeleteNamedPair(ctx); }
DECOMP_FUNC(004230E0) { decomp::BroLvl_prologue_PlaySoundByName(ctx); }
DECOMP_FUNC(004268C0) { decomp::BroLvl_prologue_ThreadBody4268C0(ctx); }
DECOMP_FUNC(00444270) { decomp::BroLvl_prologue_StartListThread43D4F0(ctx); }
DECOMP_FUNC(004557E0) { decomp::BroLvl_prologue_StartSectionThreads(ctx); }
DECOMP_FUNC(00458790) { decomp::LevelScript_prologue_Main(ctx); }
