// script / LIBEATOR mission section, agent 1 round 69: libeator level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_liberator_SetEntityKeyFields (0056FFA0): copies the entity's keyed script fields into its key table; calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrField_AF656855_IsDefined_LIBEATOR, ScrField_AF656855_LIBEATOR, ScrField_003768B8_IsDefined_LIBEATOR, ScrField_003768B8_LIBEATOR, ScrField_06ED1731_IsDefined_LIBEATOR, ScrField_06ED1731_LIBEATOR, ScrField_06ED1732_IsDefined_LIBEATOR, ScrField_06ED1732_LIBEATOR, ScrField_06ED1733_IsDefined_LIBEATOR, ScrField_06ED1733_LIBEATOR; the script interface's 0x922214, 0x9221A4, 0x922540, 0x9221F4
void BroLvl_liberator_SetEntityKeyFields(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0056FFA0 sub esp, 0x0C
    Push(c, c.ebx);  // 0056FFA3 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0056FFA4 mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 0056FFA8 push ebp
    Push(c, c.esi);  // 0056FFA9 push esi
    Push(c, c.edi);  // 0056FFAA push edi
    Push(c, c.ebx);  // 0056FFAB push ebx
    CallAt(c, R32(0x922214u), 0x0056FFB2);  // 0056FFAC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056FFB2 add esp, 0x04
    if (c.eax != 0) {  // 0056FFB7 jz 0x0057031B
        Push(c, c.ebx);  // 0056FFBD push ebx
        CallAt(c, 0x0011DB20, 0x0056FFC3);  // 0056FFBE call 0x0011DB20
        c.esi = c.eax;  // 0056FFC3 mov esi, eax
        c.edi = 0u;  // 0056FFC5 xor edi, edi
        c.esp = c.esp + 0x4u;  // 0056FFC7 add esp, 0x04
        if (c.esi == c.edi) {  // 0056FFCC jnz 0x0056FFD3
            c.esi = 0x922E94u;  // 0056FFCE mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 0056FFD3 push 0x36B205
        c.ecx = c.esi;  // 0056FFD8 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056FFDF);  // 0056FFDA call 0x0011DB70
        if (c.eax == c.edi) {  // 0056FFE1 jnz 0x0056FFF8
            c.eax = c.esp + 0x18u;  // 0056FFE3 lea eax, [esp+0x18]
            Push(c, c.eax);  // 0056FFE7 push eax
            Push(c, 0x36B205u);  // 0056FFE8 push 0x36B205
            c.ecx = c.esi;  // 0056FFED mov ecx, esi
            W32(c.esp + 0x20u, c.edi);  // 0056FFEF mov [esp+0x20], edi
            CallAt(c, 0x00458E10, 0x0056FFF8);  // 0056FFF3 call 0x00458E10
        }
        c.ecx = R32(c.eax);  // 0056FFF8 mov ecx, [eax]
        Push(c, c.ebx);  // 0056FFFA push ebx
        W32(c.esp + 0x18u, c.ecx);  // 0056FFFB mov [esp+0x18], ecx
        CallAt(c, 0x0011DB20, 0x00570004);  // 0056FFFF call 0x0011DB20
        c.esi = c.eax;  // 00570004 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00570006 add esp, 0x04
        if (c.esi == c.edi) {  // 0057000B jnz 0x00570012
            c.esi = 0x922E94u;  // 0057000D mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 00570012 push 0x6FA29A7
        c.ecx = c.esi;  // 00570017 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057001E);  // 00570019 call 0x0011DB70
        if (c.eax == c.edi) {  // 00570020 jnz 0x00570037
            c.edx = c.esp + 0x18u;  // 00570022 lea edx, [esp+0x18]
            Push(c, c.edx);  // 00570026 push edx
            Push(c, 0x6FA29A7u);  // 00570027 push 0x6FA29A7
            c.ecx = c.esi;  // 0057002C mov ecx, esi
            W32(c.esp + 0x20u, c.edi);  // 0057002E mov [esp+0x20], edi
            CallAt(c, 0x00458E10, 0x00570037);  // 00570032 call 0x00458E10
        }
        c.ebp = R32(c.eax);  // 00570037 mov ebp, [eax]
        Push(c, c.ebx);  // 00570039 push ebx
        CallAt(c, 0x0011DB20, 0x0057003F);  // 0057003A call 0x0011DB20
        c.esi = c.eax;  // 0057003F mov esi, eax
        c.esp = c.esp + 0x4u;  // 00570041 add esp, 0x04
        if (c.esi == c.edi) {  // 00570046 jnz 0x0057004D
            c.esi = 0x922E94u;  // 00570048 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 0057004D push 0x71A29A7
        c.ecx = c.esi;  // 00570052 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00570059);  // 00570054 call 0x0011DB70
        if (c.eax == c.edi) {  // 0057005B jnz 0x00570072
            c.eax = c.esp + 0x18u;  // 0057005D lea eax, [esp+0x18]
            Push(c, c.eax);  // 00570061 push eax
            Push(c, 0x71A29A7u);  // 00570062 push 0x71A29A7
            c.ecx = c.esi;  // 00570067 mov ecx, esi
            W32(c.esp + 0x20u, c.edi);  // 00570069 mov [esp+0x20], edi
            CallAt(c, 0x00458E10, 0x00570072);  // 0057006D call 0x00458E10
        }
        c.edi = R32(c.eax);  // 00570072 mov edi, [eax]
        Push(c, c.ebx);  // 00570074 push ebx
        CallAt(c, 0x0011DB20, 0x0057007A);  // 00570075 call 0x0011DB20
        c.esi = c.eax;  // 0057007A mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057007C add esp, 0x04
        if (c.esi == 0) {  // 00570081 jnz 0x00570088
            c.esi = 0x922E94u;  // 00570083 mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 00570088 push 0x3B894C
        c.ecx = c.esi;  // 0057008D mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00570094);  // 0057008F call 0x0011DB70
        if (c.eax == 0) {  // 00570096 jnz 0x005700AD
            c.ecx = c.esp + 0x18u;  // 00570098 lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0057009C push ecx
            Push(c, 0x3B894Cu);  // 0057009D push 0x3B894C
            c.ecx = c.esi;  // 005700A2 mov ecx, esi
            W32(c.esp + 0x20u, c.eax);  // 005700A4 mov [esp+0x20], eax
            CallAt(c, 0x00458E10, 0x005700AD);  // 005700A8 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 005700AD mov edx, [eax]
        Push(c, c.ecx);  // 005700AF push ecx
        c.eax = c.esp;  // 005700B0 mov eax, esp
        c.esi = c.esp + 0x17u;  // 005700B2 lea esi, [esp+0x17]
        W32(c.esp + 0x1Cu, c.edx);  // 005700B6 mov [esp+0x1C], edx
        W32(c.eax, c.ebx);  // 005700BA mov [eax], ebx
        CallAt(c, 0x0056A7B0, 0x005700C1);  // 005700BC call 0x0056A7B0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005700C1 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 005700C3 add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 005700C8 jz 0x005700EE
            Push(c, 0xB6A4530u);  // 005700CA push 0xB6A4530
            Push(c, c.ebx);  // 005700CF push ebx
            CallAt(c, R32(0x9221A4u), 0x005700D6);  // 005700D0 call [0x009221A4]
            c.esp = c.esp + 0x4u;  // 005700D6 add esp, 0x04
            c.eax = c.esp;  // 005700D9 mov eax, esp
            W32(c.eax, c.ebx);  // 005700DB mov [eax], ebx
            CallAt(c, 0x0056A760, 0x005700E2);  // 005700DD call 0x0056A760
            c.eax = R32(c.eax);  // 005700E2 mov eax, [eax]
            Push(c, c.eax);  // 005700E4 push eax
            CallAt(c, R32(0x922540u), 0x005700EB);  // 005700E5 call [0x00922540]
            c.esp = c.esp + 0x8u;  // 005700EB add esp, 0x08
        }
        Push(c, c.ecx);  // 005700EE push ecx
        c.eax = c.esp;  // 005700EF mov eax, esp
        c.esi = c.esp + 0x17u;  // 005700F1 lea esi, [esp+0x17]
        W32(c.eax, c.ebx);  // 005700F5 mov [eax], ebx
        CallAt(c, 0x0056AE40, 0x005700FC);  // 005700F7 call 0x0056AE40
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005700FC mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 005700FE add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 00570103 jz 0x0057011B
            Push(c, c.ecx);  // 00570105 push ecx
            c.eax = c.esp;  // 00570106 mov eax, esp
            W32(c.eax, c.ebx);  // 00570108 mov [eax], ebx
            CallAt(c, 0x0056AE00, 0x0057010F);  // 0057010A call 0x0056AE00
            c.ecx = R32(c.eax);  // 0057010F mov ecx, [eax]
            Push(c, c.ecx);  // 00570111 push ecx
            CallAt(c, R32(0x9221F4u), 0x00570118);  // 00570112 call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 00570118 add esp, 0x08
        }
        c.edx = R32(c.esp + 0x14u);  // 0057011B mov edx, [esp+0x14]
        Push(c, c.ecx);  // 0057011F push ecx
        c.eax = c.esp;  // 00570120 mov eax, esp
        c.esi = c.esp + 0x17u;  // 00570122 lea esi, [esp+0x17]
        W32(c.eax, c.edx);  // 00570126 mov [eax], edx
        CallAt(c, 0x0056AE40, 0x0057012D);  // 00570128 call 0x0056AE40
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057012D mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 0057012F add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 00570134 jz 0x00570150
            Push(c, c.ecx);  // 00570136 push ecx
            c.ecx = R32(c.esp + 0x18u);  // 00570137 mov ecx, [esp+0x18]
            c.eax = c.esp;  // 0057013B mov eax, esp
            W32(c.eax, c.ecx);  // 0057013D mov [eax], ecx
            CallAt(c, 0x0056AE00, 0x00570144);  // 0057013F call 0x0056AE00
            c.edx = R32(c.eax);  // 00570144 mov edx, [eax]
            Push(c, c.edx);  // 00570146 push edx
            CallAt(c, R32(0x9221F4u), 0x0057014D);  // 00570147 call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 0057014D add esp, 0x08
        }
        Push(c, c.ecx);  // 00570150 push ecx
        c.eax = c.esp;  // 00570151 mov eax, esp
        c.esi = c.esp + 0x17u;  // 00570153 lea esi, [esp+0x17]
        W32(c.eax, c.ebp);  // 00570157 mov [eax], ebp
        CallAt(c, 0x0056AE40, 0x0057015E);  // 00570159 call 0x0056AE40
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057015E mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 00570160 add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 00570165 jz 0x0057017D
            Push(c, c.ecx);  // 00570167 push ecx
            c.eax = c.esp;  // 00570168 mov eax, esp
            W32(c.eax, c.ebp);  // 0057016A mov [eax], ebp
            CallAt(c, 0x0056AE00, 0x00570171);  // 0057016C call 0x0056AE00
            c.eax = R32(c.eax);  // 00570171 mov eax, [eax]
            Push(c, c.eax);  // 00570173 push eax
            CallAt(c, R32(0x9221F4u), 0x0057017A);  // 00570174 call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 0057017A add esp, 0x08
        }
        Push(c, c.ecx);  // 0057017D push ecx
        c.eax = c.esp;  // 0057017E mov eax, esp
        c.esi = c.esp + 0x17u;  // 00570180 lea esi, [esp+0x17]
        W32(c.eax, c.ebp);  // 00570184 mov [eax], ebp
        CallAt(c, 0x0056A9C0, 0x0057018B);  // 00570186 call 0x0056A9C0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057018B mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 0057018D add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 00570192 jz 0x005701AA
            Push(c, c.ecx);  // 00570194 push ecx
            c.eax = c.esp;  // 00570195 mov eax, esp
            W32(c.eax, c.ebp);  // 00570197 mov [eax], ebp
            CallAt(c, 0x0056A980, 0x0057019E);  // 00570199 call 0x0056A980
            c.ecx = R32(c.eax);  // 0057019E mov ecx, [eax]
            Push(c, c.ecx);  // 005701A0 push ecx
            CallAt(c, R32(0x9221F4u), 0x005701A7);  // 005701A1 call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 005701A7 add esp, 0x08
        }
        Push(c, c.ecx);  // 005701AA push ecx
        c.eax = c.esp;  // 005701AB mov eax, esp
        c.esi = c.esp + 0x17u;  // 005701AD lea esi, [esp+0x17]
        W32(c.eax, c.ebp);  // 005701B1 mov [eax], ebp
        CallAt(c, 0x0056AAB0, 0x005701B8);  // 005701B3 call 0x0056AAB0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005701B8 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 005701BA add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 005701BF jz 0x005701D7
            Push(c, c.ecx);  // 005701C1 push ecx
            c.eax = c.esp;  // 005701C2 mov eax, esp
            W32(c.eax, c.ebp);  // 005701C4 mov [eax], ebp
            CallAt(c, 0x0056AA70, 0x005701CB);  // 005701C6 call 0x0056AA70
            c.edx = R32(c.eax);  // 005701CB mov edx, [eax]
            Push(c, c.edx);  // 005701CD push edx
            CallAt(c, R32(0x9221F4u), 0x005701D4);  // 005701CE call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 005701D4 add esp, 0x08
        }
        Push(c, c.ecx);  // 005701D7 push ecx
        c.eax = c.esp;  // 005701D8 mov eax, esp
        c.esi = c.esp + 0x17u;  // 005701DA lea esi, [esp+0x17]
        W32(c.eax, c.ebp);  // 005701DE mov [eax], ebp
        CallAt(c, 0x0056B150, 0x005701E5);  // 005701E0 call 0x0056B150
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005701E5 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 005701E7 add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 005701EC jz 0x00570204
            Push(c, c.ecx);  // 005701EE push ecx
            c.eax = c.esp;  // 005701EF mov eax, esp
            W32(c.eax, c.ebp);  // 005701F1 mov [eax], ebp
            CallAt(c, 0x0056B110, 0x005701F8);  // 005701F3 call 0x0056B110
            c.eax = R32(c.eax);  // 005701F8 mov eax, [eax]
            Push(c, c.eax);  // 005701FA push eax
            CallAt(c, R32(0x9221F4u), 0x00570201);  // 005701FB call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 00570201 add esp, 0x08
        }
        Push(c, c.ecx);  // 00570204 push ecx
        c.eax = c.esp;  // 00570205 mov eax, esp
        c.esi = c.esp + 0x17u;  // 00570207 lea esi, [esp+0x17]
        W32(c.eax, c.edi);  // 0057020B mov [eax], edi
        CallAt(c, 0x0056AE40, 0x00570212);  // 0057020D call 0x0056AE40
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00570212 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 00570214 add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 00570219 jz 0x00570231
            Push(c, c.ecx);  // 0057021B push ecx
            c.eax = c.esp;  // 0057021C mov eax, esp
            W32(c.eax, c.edi);  // 0057021E mov [eax], edi
            CallAt(c, 0x0056AE00, 0x00570225);  // 00570220 call 0x0056AE00
            c.ecx = R32(c.eax);  // 00570225 mov ecx, [eax]
            Push(c, c.ecx);  // 00570227 push ecx
            CallAt(c, R32(0x9221F4u), 0x0057022E);  // 00570228 call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 0057022E add esp, 0x08
        }
        Push(c, c.ecx);  // 00570231 push ecx
        c.eax = c.esp;  // 00570232 mov eax, esp
        c.esi = c.esp + 0x17u;  // 00570234 lea esi, [esp+0x17]
        W32(c.eax, c.edi);  // 00570238 mov [eax], edi
        CallAt(c, 0x0056A9C0, 0x0057023F);  // 0057023A call 0x0056A9C0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057023F mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 00570241 add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 00570246 jz 0x0057025E
            Push(c, c.ecx);  // 00570248 push ecx
            c.eax = c.esp;  // 00570249 mov eax, esp
            W32(c.eax, c.edi);  // 0057024B mov [eax], edi
            CallAt(c, 0x0056A980, 0x00570252);  // 0057024D call 0x0056A980
            c.edx = R32(c.eax);  // 00570252 mov edx, [eax]
            Push(c, c.edx);  // 00570254 push edx
            CallAt(c, R32(0x9221F4u), 0x0057025B);  // 00570255 call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 0057025B add esp, 0x08
        }
        Push(c, c.ecx);  // 0057025E push ecx
        c.eax = c.esp;  // 0057025F mov eax, esp
        c.esi = c.esp + 0x17u;  // 00570261 lea esi, [esp+0x17]
        W32(c.eax, c.edi);  // 00570265 mov [eax], edi
        CallAt(c, 0x0056AAB0, 0x0057026C);  // 00570267 call 0x0056AAB0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057026C mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 0057026E add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 00570273 jz 0x0057028B
            Push(c, c.ecx);  // 00570275 push ecx
            c.eax = c.esp;  // 00570276 mov eax, esp
            W32(c.eax, c.edi);  // 00570278 mov [eax], edi
            CallAt(c, 0x0056AA70, 0x0057027F);  // 0057027A call 0x0056AA70
            c.eax = R32(c.eax);  // 0057027F mov eax, [eax]
            Push(c, c.eax);  // 00570281 push eax
            CallAt(c, R32(0x9221F4u), 0x00570288);  // 00570282 call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 00570288 add esp, 0x08
        }
        Push(c, c.ecx);  // 0057028B push ecx
        c.eax = c.esp;  // 0057028C mov eax, esp
        c.esi = c.esp + 0x17u;  // 0057028E lea esi, [esp+0x17]
        W32(c.eax, c.edi);  // 00570292 mov [eax], edi
        CallAt(c, 0x0056B150, 0x00570299);  // 00570294 call 0x0056B150
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00570299 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 0057029B add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 005702A0 jz 0x005702B8
            Push(c, c.ecx);  // 005702A2 push ecx
            c.eax = c.esp;  // 005702A3 mov eax, esp
            W32(c.eax, c.edi);  // 005702A5 mov [eax], edi
            CallAt(c, 0x0056B110, 0x005702AC);  // 005702A7 call 0x0056B110
            c.ecx = R32(c.eax);  // 005702AC mov ecx, [eax]
            Push(c, c.ecx);  // 005702AE push ecx
            CallAt(c, R32(0x9221F4u), 0x005702B5);  // 005702AF call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 005702B5 add esp, 0x08
        }
        c.edx = R32(c.esp + 0x18u);  // 005702B8 mov edx, [esp+0x18]
        Push(c, c.ecx);  // 005702BC push ecx
        c.eax = c.esp;  // 005702BD mov eax, esp
        c.esi = c.esp + 0x17u;  // 005702BF lea esi, [esp+0x17]
        W32(c.eax, c.edx);  // 005702C3 mov [eax], edx
        CallAt(c, 0x0056AE40, 0x005702CA);  // 005702C5 call 0x0056AE40
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005702CA mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 005702CC add esp, 0x04
        if ((c.ecx & 0xFF) != 0) {  // 005702D1 jz 0x005702ED
            Push(c, c.ecx);  // 005702D3 push ecx
            c.ecx = R32(c.esp + 0x1Cu);  // 005702D4 mov ecx, [esp+0x1C]
            c.eax = c.esp;  // 005702D8 mov eax, esp
            W32(c.eax, c.ecx);  // 005702DA mov [eax], ecx
            CallAt(c, 0x0056AE00, 0x005702E1);  // 005702DC call 0x0056AE00
            c.edx = R32(c.eax);  // 005702E1 mov edx, [eax]
            Push(c, c.edx);  // 005702E3 push edx
            CallAt(c, R32(0x9221F4u), 0x005702EA);  // 005702E4 call [0x009221F4]
            c.esp = c.esp + 0x8u;  // 005702EA add esp, 0x08
        }
        c.eax = R32(c.esp + 0x14u);  // 005702ED mov eax, [esp+0x14]
        Push(c, c.eax);  // 005702F1 push eax
        CallAt(c, R32(0x922540u), 0x005702F8);  // 005702F2 call [0x00922540]
        Push(c, c.ebp);  // 005702F8 push ebp
        CallAt(c, R32(0x922540u), 0x005702FF);  // 005702F9 call [0x00922540]
        Push(c, c.edi);  // 005702FF push edi
        CallAt(c, R32(0x922540u), 0x00570306);  // 00570300 call [0x00922540]
        c.ecx = R32(c.esp + 0x24u);  // 00570306 mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 0057030A push ecx
        CallAt(c, R32(0x922540u), 0x00570311);  // 0057030B call [0x00922540]
        Push(c, c.ebx);  // 00570311 push ebx
        CallAt(c, R32(0x922540u), 0x00570318);  // 00570312 call [0x00922540]
        c.esp = c.esp + 0x14u;  // 00570318 add esp, 0x14
    }
    c.edi = Pop(c);  // 0057031B pop edi
    c.esi = Pop(c);  // 0057031C pop esi
    c.ebp = Pop(c);  // 0057031D pop ebp
    c.ebx = Pop(c);  // 0057031E pop ebx
    c.esp = c.esp + 0xCu;  // 0057031F add esp, 0x0C
    return Ret(c);  // 00570322 ret
}

// BroLvl_liberator_SetupNavalTargets (00582670): the texts HINT_NONE, zerstorer, tanker1, tanker2, enemy_naval; calls ScriptString_FromText, ScriptString_Release, BroLvl_liberator_Call922568_LIBEATOR, DynArray_Resize4_PROLOGUE, DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScriptString_Assign; the script interface's 0x9221A4, 0x922568, 0x9225C0, 0x9225B4, 0x92236C, 0x922928, 0x92216C, 0x92222C; an SEH frame
void BroLvl_liberator_SetupNavalTargets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00582670 push 0xFFFFFFFF
    Push(c, 0x34CAF0u);  // 00582672 push 0x34CAF0
    c.eax = R32(c.fs_base);  // 00582677 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0058267D push eax
    W32(c.fs_base, c.esp);  // 0058267E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00582685 push ecx
    c.eax = R32(0x921E54u);  // 00582686 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 0058268B mov eax, [eax+0xA40]
    Push(c, c.ebx);  // 00582691 push ebx
    Push(c, c.ebp);  // 00582692 push ebp
    Push(c, c.esi);  // 00582693 push esi
    Push(c, c.edi);  // 00582694 push edi
    Push(c, 0x6D65A05u);  // 00582695 push 0x6D65A05
    Push(c, c.eax);  // 0058269A push eax
    CallAt(c, R32(0x9221A4u), 0x005826A1);  // 0058269B call [0x009221A4]
    c.ecx = R32(0x921E54u);  // 005826A1 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA40u);  // 005826A7 mov eax, [ecx+0xA40]
    Push(c, c.eax);  // 005826AD push eax
    CallAt(c, R32(0x922568u), 0x005826B4);  // 005826AE call [0x00922568]
    c.edx = R32(0x921E54u);  // 005826B4 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA40u);  // 005826BA mov eax, [edx+0xA40]
    Push(c, 0x2B53C51Bu);  // 005826C0 push 0x2B53C51B
    Push(c, c.eax);  // 005826C5 push eax
    CallAt(c, R32(0x9225C0u), 0x005826CC);  // 005826C6 call [0x009225C0]
    c.esp = c.esp + 0x14u;  // 005826CC add esp, 0x14
    Push(c, 0x83B134u);  // 005826CF push 0x83B134
    c.ecx = c.esp + 0x14u;  // 005826D4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005826DD);  // 005826D8 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 005826DD mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 005826E2 mov eax, [eax+0xA40]
    c.ecx = c.esp + 0x10u;  // 005826E8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005826EC push ecx
    Push(c, c.eax);  // 005826ED push eax
    W32(c.esp + 0x24u, 0x0u);  // 005826EE mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9225B4u), 0x005826FC);  // 005826F6 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005826FC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005826FF lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00582703 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00582710);  // 0058270B call 0x0011D640
    c.eax = R32(0x921E54u);  // 00582710 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00582717 jz 0x0058271E
        c.ecx = c.eax + 0x4u;  // 00582719 lea ecx, [eax+0x04]
        goto loc_00582720;  // 0058271C jmp 0x00582720
    }
    c.ecx = 0u;  // 0058271E xor ecx, ecx
loc_00582720:
    c.edx = R32(c.ecx);  // 00582720 mov edx, [ecx]
    Push(c, c.ecx);  // 00582722 push ecx
    c.eax = c.esp;  // 00582723 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00582725 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00582729 mov [eax], edx
    CallAt(c, 0x0057F290, 0x00582730);  // 0058272B call 0x0057F290
    c.eax = R32(0x921E54u);  // 00582730 mov eax, [0x00921E54]
    Push(c, 0x0u);  // 00582735 push 0x00
    W8(c.eax + 0xA14u, uint8_t(0x0u));  // 00582737 mov byte ptr [eax+0xA14], 0x00
    CallAt(c, R32(0x92236Cu), 0x00582744);  // 0058273E call [0x0092236C]
    c.eax = R32(0x921E54u);  // 00582744 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00582749 add esp, 0x08
    if (c.eax != 0) {  // 0058274E jz 0x00582755
        c.eax = c.eax + 0x4u;  // 00582750 add eax, 0x04
        goto loc_00582757;  // 00582753 jmp 0x00582757
    }
    c.eax = 0u;  // 00582755 xor eax, eax
loc_00582757:
    c.esi = R32(c.eax);  // 00582757 mov esi, [eax]
    Push(c, 0xCu);  // 00582759 push 0x0C
    CallAt(c, R32(0x922928u), 0x00582761);  // 0058275B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00582761 add esp, 0x04
    if (c.eax != 0) {  // 00582766 jz 0x0058277A
        W32(c.eax, 0x7F5BA0u);  // 00582768 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x578530u);  // 0058276E mov dword ptr [eax+0x04], 0x578530
        W32(c.eax + 0x8u, c.esi);  // 00582775 mov [eax+0x08], esi
        goto loc_0058277C;  // 00582778 jmp 0x0058277C
    }
    c.eax = 0u;  // 0058277A xor eax, eax
loc_0058277C:
    Push(c, 0x0u);  // 0058277C push 0x00
    Push(c, c.eax);  // 0058277E push eax
    Push(c, c.esi);  // 0058277F push esi
    Push(c, 0x0u);  // 00582780 push 0x00
    Push(c, 0x0u);  // 00582782 push 0x00
    Push(c, 0x0u);  // 00582784 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0058278C);  // 00582786 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 0058278C mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 00582791 add esp, 0x18
    if (c.eax != 0) {  // 00582796 jz 0x0058279D
        c.eax = c.eax + 0x4u;  // 00582798 add eax, 0x04
        goto loc_0058279F;  // 0058279B jmp 0x0058279F
    }
    c.eax = 0u;  // 0058279D xor eax, eax
loc_0058279F:
    c.esi = R32(c.eax);  // 0058279F mov esi, [eax]
    Push(c, 0xCu);  // 005827A1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005827A9);  // 005827A3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005827A9 add esp, 0x04
    if (c.eax != 0) {  // 005827AE jz 0x005827C2
        W32(c.eax, 0x7F5BA0u);  // 005827B0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569740u);  // 005827B6 mov dword ptr [eax+0x04], 0x569740
        W32(c.eax + 0x8u, c.esi);  // 005827BD mov [eax+0x08], esi
        goto loc_005827C4;  // 005827C0 jmp 0x005827C4
    }
    c.eax = 0u;  // 005827C2 xor eax, eax
loc_005827C4:
    Push(c, 0x0u);  // 005827C4 push 0x00
    Push(c, c.eax);  // 005827C6 push eax
    Push(c, c.esi);  // 005827C7 push esi
    Push(c, 0x0u);  // 005827C8 push 0x00
    Push(c, 0x0u);  // 005827CA push 0x00
    Push(c, 0x0u);  // 005827CC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005827D4);  // 005827CE call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005827D4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x8F4u);  // 005827DA mov eax, [esi+0x8F4]
    c.esi = c.esi + 0x8ECu;  // 005827E0 add esi, 0x8EC
    c.esp = c.esp + 0x18u;  // 005827E6 add esp, 0x18
    ua = c.eax;
    c.ebx = 0x1u;  // 005827EB mov ebx, 0x01
    if (int32_t(ua) == 0) {  // 005827F0 jnbe 0x005827FC
        Push(c, 0x4u);  // 005827F2 push 0x04
        Push(c, c.ebx);  // 005827F4 push ebx
        c.ecx = c.esi;  // 005827F5 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005827FC);  // 005827F7 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005827FC mov esi, [esi]
    Push(c, 0x3E8u);  // 005827FE push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x00582809);  // 00582803 call [0x0092222C]
    c.eax = c.eax + 0x1C908u;  // 00582809 add eax, 0x1C908
    W32(c.esi, c.eax);  // 0058280E mov [esi], eax
    c.esi = R32(0x921E54u);  // 00582810 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAF4u);  // 00582816 mov eax, [esi+0xAF4]
    c.esi = c.esi + 0xAECu;  // 0058281C add esi, 0xAEC
    c.esp = c.esp + 0x4u;  // 00582822 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 00582827 jnbe 0x00582833
        Push(c, 0x4u);  // 00582829 push 0x04
        Push(c, c.ebx);  // 0058282B push ebx
        c.ecx = c.esi;  // 0058282C mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00582833);  // 0058282E call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00582833 mov esi, [esi]
    Push(c, 0x7D1u);  // 00582835 push 0x7D1
    CallAt(c, R32(0x92222Cu), 0x00582840);  // 0058283A call [0x0092222C]
    c.ecx = 0x3E8u;  // 00582840 mov ecx, 0x3E8
    c.ecx = c.ecx - c.eax;  // 00582845 sub ecx, eax
    W32(c.esi, c.ecx);  // 00582847 mov [esi], ecx
    c.eax = R32(0x921E54u);  // 00582849 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xC08u);  // 0058284E mov ecx, [eax+0xC08]
    c.esi = c.eax + 0xDD8u;  // 00582854 lea esi, [eax+0xDD8]
    c.eax = R32(c.esi + 0x8u);  // 0058285A mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 0058285D add esp, 0x04
    ua = c.eax;
    c.edi = c.ecx + 0x1F4u;  // 00582862 lea edi, [ecx+0x1F4]
    if (int32_t(ua) == 0) {  // 00582868 jnbe 0x00582874
        Push(c, 0x4u);  // 0058286A push 0x04
        Push(c, c.ebx);  // 0058286C push ebx
        c.ecx = c.esi;  // 0058286D mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00582874);  // 0058286F call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00582874 mov esi, [esi]
    W32(c.esi, c.edi);  // 00582876 mov [esi], edi
    c.esi = R32(0x921E54u);  // 00582878 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x8F4u);  // 0058287E mov eax, [esi+0x8F4]
    c.esi = c.esi + 0x8ECu;  // 00582884 add esi, 0x8EC
    ua = c.eax; ub = c.ebx;
    c.ebp = 0x2u;  // 0058288C mov ebp, 0x02
    if (ua <= ub) {  // 00582891 jnbe 0x0058289D
        Push(c, 0x5u);  // 00582893 push 0x05
        Push(c, c.ebp);  // 00582895 push ebp
        c.ecx = c.esi;  // 00582896 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0058289D);  // 00582898 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0058289D mov esi, [esi]
    Push(c, 0x3E8u);  // 0058289F push 0x3E8
    c.esi = c.esi + 0x4u;  // 005828A4 add esi, 0x04
    CallAt(c, R32(0x92222Cu), 0x005828AD);  // 005828A7 call [0x0092222C]
    c.edx = 0x16C88u;  // 005828AD mov edx, 0x16C88
    c.edx = c.edx - c.eax;  // 005828B2 sub edx, eax
    W32(c.esi, c.edx);  // 005828B4 mov [esi], edx
    c.esi = R32(0x921E54u);  // 005828B6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAF4u);  // 005828BC mov eax, [esi+0xAF4]
    c.esi = c.esi + 0xAECu;  // 005828C2 add esi, 0xAEC
    c.esp = c.esp + 0x4u;  // 005828C8 add esp, 0x04
    if (c.eax <= c.ebx) {  // 005828CD jnbe 0x005828D9
        Push(c, 0x5u);  // 005828CF push 0x05
        Push(c, c.ebp);  // 005828D1 push ebp
        c.ecx = c.esi;  // 005828D2 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005828D9);  // 005828D4 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005828D9 mov esi, [esi]
    Push(c, 0x36B1u);  // 005828DB push 0x36B1
    c.esi = c.esi + 0x4u;  // 005828E0 add esi, 0x04
    CallAt(c, R32(0x92222Cu), 0x005828E9);  // 005828E3 call [0x0092222C]
    c.ecx = 0x1B58u;  // 005828E9 mov ecx, 0x1B58
    c.ecx = c.ecx - c.eax;  // 005828EE sub ecx, eax
    W32(c.esi, c.ecx);  // 005828F0 mov [esi], ecx
    c.eax = R32(0x921E54u);  // 005828F2 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xC08u);  // 005828F7 mov ecx, [eax+0xC08]
    c.esi = c.eax + 0xDD8u;  // 005828FD lea esi, [eax+0xDD8]
    c.eax = R32(c.esi + 0x8u);  // 00582903 mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 00582906 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.edi = c.ecx + 0x1F4u;  // 0058290B lea edi, [ecx+0x1F4]
    if (ua <= ub) {  // 00582911 jnbe 0x0058291D
        Push(c, 0x5u);  // 00582913 push 0x05
        Push(c, c.ebp);  // 00582915 push ebp
        c.ecx = c.esi;  // 00582916 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0058291D);  // 00582918 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0058291D mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0058291F add eax, 0x04
    W32(c.eax, c.edi);  // 00582922 mov [eax], edi
    c.esi = R32(0x921E54u);  // 00582924 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x8F4u);  // 0058292A mov eax, [esi+0x8F4]
    c.esi = c.esi + 0x8ECu;  // 00582930 add esi, 0x8EC
    if (c.eax <= c.ebp) {  // 00582938 jnbe 0x00582945
        Push(c, 0x6u);  // 0058293A push 0x06
        Push(c, 0x3u);  // 0058293C push 0x03
        c.ecx = c.esi;  // 0058293E mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00582945);  // 00582940 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00582945 mov esi, [esi]
    Push(c, 0x3E8u);  // 00582947 push 0x3E8
    c.esi = c.esi + 0x8u;  // 0058294C add esi, 0x08
    CallAt(c, R32(0x92222Cu), 0x00582955);  // 0058294F call [0x0092222C]
    c.eax = c.eax + 0x11A6Cu;  // 00582955 add eax, 0x11A6C
    W32(c.esi, c.eax);  // 0058295A mov [esi], eax
    c.esi = R32(0x921E54u);  // 0058295C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAF4u);  // 00582962 mov eax, [esi+0xAF4]
    c.esi = c.esi + 0xAECu;  // 00582968 add esi, 0xAEC
    c.esp = c.esp + 0x4u;  // 0058296E add esp, 0x04
    if (c.eax <= c.ebp) {  // 00582973 jnbe 0x00582980
        Push(c, 0x6u);  // 00582975 push 0x06
        Push(c, 0x3u);  // 00582977 push 0x03
        c.ecx = c.esi;  // 00582979 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00582980);  // 0058297B call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00582980 mov esi, [esi]
    Push(c, 0x4650u);  // 00582982 push 0x4650
    c.esi = c.esi + 0x8u;  // 00582987 add esi, 0x08
    CallAt(c, R32(0x92222Cu), 0x00582990);  // 0058298A call [0x0092222C]
    c.edx = 0x2328u;  // 00582990 mov edx, 0x2328
    c.edx = c.edx - c.eax;  // 00582995 sub edx, eax
    W32(c.esi, c.edx);  // 00582997 mov [esi], edx
    c.eax = R32(0x921E54u);  // 00582999 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xC08u);  // 0058299E mov ecx, [eax+0xC08]
    c.esi = c.eax + 0xDD8u;  // 005829A4 lea esi, [eax+0xDD8]
    c.eax = R32(c.esi + 0x8u);  // 005829AA mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 005829AD add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.edi = c.ecx + 0x1F4u;  // 005829B2 lea edi, [ecx+0x1F4]
    if (ua <= ub) {  // 005829B8 jnbe 0x005829C5
        Push(c, 0x6u);  // 005829BA push 0x06
        Push(c, 0x3u);  // 005829BC push 0x03
        c.ecx = c.esi;  // 005829BE mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005829C5);  // 005829C0 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005829C5 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005829C7 add eax, 0x08
    W32(c.eax, c.edi);  // 005829CA mov [eax], edi
    c.esi = R32(0x921E54u);  // 005829CC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC30u);  // 005829D2 mov eax, [esi+0xC30]
    c.esi = c.esi + 0xC28u;  // 005829D8 add esi, 0xC28
    if (int32_t(c.eax) == 0) {  // 005829E0 jnbe 0x005829EC
        Push(c, 0x4u);  // 005829E2 push 0x04
        Push(c, c.ebx);  // 005829E4 push ebx
        c.ecx = c.esi;  // 005829E5 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005829EC);  // 005829E7 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005829EC mov ecx, [esi]
    Push(c, 0x805628u);  // 005829EE push 0x805628
    CallAt(c, 0x0011DD20, 0x005829F8);  // 005829F3 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005829F8 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC30u);  // 005829FE mov eax, [esi+0xC30]
    c.esi = c.esi + 0xC28u;  // 00582A04 add esi, 0xC28
    if (c.eax <= c.ebx) {  // 00582A0C jnbe 0x00582A18
        Push(c, 0x5u);  // 00582A0E push 0x05
        Push(c, c.ebp);  // 00582A10 push ebp
        c.ecx = c.esi;  // 00582A11 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00582A18);  // 00582A13 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00582A18 mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 00582A1A add ecx, 0x04
    Push(c, 0x80567Cu);  // 00582A1D push 0x80567C
    CallAt(c, 0x0011DD20, 0x00582A27);  // 00582A22 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00582A27 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC30u);  // 00582A2D mov eax, [esi+0xC30]
    c.esi = c.esi + 0xC28u;  // 00582A33 add esi, 0xC28
    if (c.eax <= c.ebp) {  // 00582A3B jnbe 0x00582A48
        Push(c, 0x6u);  // 00582A3D push 0x06
        Push(c, 0x3u);  // 00582A3F push 0x03
        c.ecx = c.esi;  // 00582A41 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00582A48);  // 00582A43 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00582A48 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 00582A4A add ecx, 0x08
    Push(c, 0x805670u);  // 00582A4D push 0x805670
    CallAt(c, 0x0011DD20, 0x00582A57);  // 00582A52 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00582A57 mov ecx, [0x00921E54]
    Push(c, 0x806024u);  // 00582A5D push 0x806024
    c.ecx = c.ecx + 0xD08u;  // 00582A62 add ecx, 0xD08
    CallAt(c, 0x0011DD20, 0x00582A6D);  // 00582A68 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00582A6D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 00582A73 mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 00582A79 add esi, 0xB94
    if (int32_t(c.eax) == 0) {  // 00582A81 jnbe 0x00582A8D
        Push(c, 0x4u);  // 00582A83 push 0x04
        Push(c, c.ebx);  // 00582A85 push ebx
        c.ecx = c.esi;  // 00582A86 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00582A8D);  // 00582A88 call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 00582A8D mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xC3Cu);  // 00582A93 mov eax, [edi+0xC3C]
    c.esi = R32(c.esi);  // 00582A99 mov esi, [esi]
    c.edi = c.edi + 0xC34u;  // 00582A9B add edi, 0xC34
    if (int32_t(c.eax) == 0) {  // 00582AA3 jnbe 0x00582AAF
        Push(c, 0x4u);  // 00582AA5 push 0x04
        Push(c, c.ebx);  // 00582AA7 push ebx
        c.ecx = c.edi;  // 00582AA8 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00582AAF);  // 00582AAA call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00582AAF mov ecx, [edi]
    Push(c, c.esi);  // 00582AB1 push esi
    CallAt(c, 0x0011D600, 0x00582AB7);  // 00582AB2 call 0x0011D600
    c.esi = R32(0x921E54u);  // 00582AB7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 00582ABD mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 00582AC3 add esi, 0xB94
    if (c.eax <= c.ebx) {  // 00582ACB jnbe 0x00582AD7
        Push(c, 0x5u);  // 00582ACD push 0x05
        Push(c, c.ebp);  // 00582ACF push ebp
        c.ecx = c.esi;  // 00582AD0 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00582AD7);  // 00582AD2 call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 00582AD7 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00582ADD mov esi, [esi]
    c.eax = R32(c.edi + 0xC3Cu);  // 00582ADF mov eax, [edi+0xC3C]
    c.edi = c.edi + 0xC34u;  // 00582AE5 add edi, 0xC34
    c.esi = c.esi + 0x4u;  // 00582AEB add esi, 0x04
    if (c.eax <= c.ebx) {  // 00582AF0 jnbe 0x00582AFC
        Push(c, 0x5u);  // 00582AF2 push 0x05
        Push(c, c.ebp);  // 00582AF4 push ebp
        c.ecx = c.edi;  // 00582AF5 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00582AFC);  // 00582AF7 call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00582AFC mov ecx, [edi]
    c.ecx = c.ecx + 0x4u;  // 00582AFE add ecx, 0x04
    Push(c, c.esi);  // 00582B01 push esi
    CallAt(c, 0x0011D600, 0x00582B07);  // 00582B02 call 0x0011D600
    c.esi = R32(0x921E54u);  // 00582B07 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 00582B0D mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 00582B13 add esi, 0xB94
    if (c.eax <= c.ebx) {  // 00582B1B jnbe 0x00582B27
        Push(c, 0x5u);  // 00582B1D push 0x05
        Push(c, c.ebp);  // 00582B1F push ebp
        c.ecx = c.esi;  // 00582B20 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00582B27);  // 00582B22 call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 00582B27 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00582B2D mov esi, [esi]
    c.eax = R32(c.edi + 0xC3Cu);  // 00582B2F mov eax, [edi+0xC3C]
    c.edi = c.edi + 0xC34u;  // 00582B35 add edi, 0xC34
    c.esi = c.esi + 0x4u;  // 00582B3B add esi, 0x04
    if (c.eax <= c.ebp) {  // 00582B40 jnbe 0x00582B4D
        Push(c, 0x6u);  // 00582B42 push 0x06
        Push(c, 0x3u);  // 00582B44 push 0x03
        c.ecx = c.edi;  // 00582B46 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00582B4D);  // 00582B48 call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00582B4D mov ecx, [edi]
    c.ecx = c.ecx + 0x8u;  // 00582B4F add ecx, 0x08
    Push(c, c.esi);  // 00582B52 push esi
    CallAt(c, 0x0011D600, 0x00582B58);  // 00582B53 call 0x0011D600
    c.ecx = R32(c.esp + 0x14u);  // 00582B58 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00582B5C pop edi
    c.esi = Pop(c);  // 00582B5D pop esi
    c.ebp = Pop(c);  // 00582B5E pop ebp
    W32(c.fs_base, c.ecx);  // 00582B5F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00582B66 pop ebx
    c.esp = c.esp + 0x10u;  // 00582B67 add esp, 0x10
    return Ret(c);  // 00582B6A ret
}

// BroLvl_liberator_FighterExplode (00592720): the texts tag_engine_r, tag_engine_l, script_origin, tag_gunLeft, tag_gunRight, Fighter_Explode, fire_trail_fighter_pushed_a_lc; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_libeator_EntFlagD8D2AA25, ScrField_D8D2AA25_LIBEATOR, ScriptString_FromText, ScrIface_GetVec3_61C, ScriptString_Release, ScrVec_Call22B20, Scr_StartThread_ent_i_f_LIBEATOR; the script interface's 0x9221A4, 0x92222C, 0x9222F0, 0x922BA0, 0x922BA4, 0x9224FC, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_FighterExplode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00592720 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00592726 push 0xFFFFFFFF
    Push(c, 0x34CE2Eu);  // 00592728 push 0x34CE2E
    Push(c, c.eax);  // 0059272D push eax
    W32(c.fs_base, c.esp);  // 0059272E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x78u;  // 00592735 sub esp, 0x78
    Push(c, c.ebx);  // 00592738 push ebx
    Push(c, c.ebp);  // 00592739 push ebp
    Push(c, c.esi);  // 0059273A push esi
    Push(c, c.edi);  // 0059273B push edi
    c.edi = R32(c.esp + 0x98u);  // 0059273C mov edi, [esp+0x98]
    Push(c, c.edi);  // 00592743 push edi
    CallAt(c, 0x0011DB20, 0x00592749);  // 00592744 call 0x0011DB20
    c.esi = c.eax;  // 00592749 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059274B add esp, 0x04
    if (c.esi == 0) {  // 00592750 jnz 0x00592757
        c.esi = 0x922E94u;  // 00592752 mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 00592757 push 0xA6289AC2
    c.ecx = c.esi;  // 0059275C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00592763);  // 0059275E call 0x0011DB70
    if (c.eax == 0) {  // 00592765 jnz 0x00592774
        Push(c, c.eax);  // 00592767 push eax
        Push(c, 0xA6289AC2u);  // 00592768 push 0xA6289AC2
        c.ecx = c.esi;  // 0059276D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00592774);  // 0059276F call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 00592774 mov ebx, [eax]
    Push(c, c.ecx);  // 00592776 push ecx
    c.eax = c.esp;  // 00592777 mov eax, esp
    c.esi = c.esp + 0x17u;  // 00592779 lea esi, [esp+0x17]
    W32(c.esp + 0x34u, c.esp);  // 0059277D mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 00592781 mov [eax], edi
    CallAt(c, 0x0056B800, 0x00592788);  // 00592783 call 0x0056B800
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00592788 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0059278A add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0059278F jnz 0x005927A5
        Push(c, c.ecx);  // 00592791 push ecx
        c.eax = c.esp;  // 00592792 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 00592794 mov [esp+0x34], esp
        W32(c.eax, c.edi);  // 00592798 mov [eax], edi
        CallAt(c, 0x0056B7B0, 0x0059279F);  // 0059279A call 0x0056B7B0
        c.esp = c.esp + 0x4u;  // 0059279F add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 005927A2 mov byte ptr [eax], 0x00
    }
    Push(c, c.edi);  // 005927A5 push edi
    CallAt(c, 0x0011DB20, 0x005927AB);  // 005927A6 call 0x0011DB20
    c.esi = c.eax;  // 005927AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 005927AD add esp, 0x04
    if (c.esi == 0) {  // 005927B2 jnz 0x005927B9
        c.esi = 0x922E94u;  // 005927B4 mov esi, 0x922E94
    }
    Push(c, 0xD8D2AA25u);  // 005927B9 push 0xD8D2AA25
    c.ecx = c.esi;  // 005927BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005927C5);  // 005927C0 call 0x0011DB70
    if (c.eax == 0) {  // 005927C7 jnz 0x005927E3
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005927C9 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 005927CE mov byte ptr [esp+0x20], al
        c.ecx = R32(c.esp + 0x20u);  // 005927D2 mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 005927D6 push ecx
        Push(c, 0xD8D2AA25u);  // 005927D7 push 0xD8D2AA25
        c.ecx = c.esi;  // 005927DC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005927E3);  // 005927DE call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x1u) goto loc_00592C47;  // 005927E6 jz 0x00592C47
    Push(c, c.ecx);  // 005927EC push ecx
    c.eax = c.esp;  // 005927ED mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005927EF mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 005927F3 mov [eax], edi
    CallAt(c, 0x0056B7B0, 0x005927FA);  // 005927F5 call 0x0056B7B0
    Push(c, 0xB6A4530u);  // 005927FA push 0xB6A4530
    Push(c, c.ebx);  // 005927FF push ebx
    W8(c.eax, uint8_t(0x1u));  // 00592800 mov byte ptr [eax], 0x01
    CallAt(c, R32(0x9221A4u), 0x00592809);  // 00592803 call [0x009221A4]
    Push(c, 0xD8D2AA25u);  // 00592809 push 0xD8D2AA25
    Push(c, c.ebx);  // 0059280E push ebx
    CallAt(c, R32(0x9221A4u), 0x00592815);  // 0059280F call [0x009221A4]
    LoadSS(c, 0, R32(0x922EB8u));  // 00592815 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 0059281D push edi
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0059281E movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00592824 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0059282A movss [esp+0x54], xmm0
    c.esi = 0u;  // 00592830 xor esi, esi
    CallAt(c, 0x0011DB20, 0x00592837);  // 00592832 call 0x0011DB20
    c.ebx = c.eax;  // 00592837 mov ebx, eax
    c.esp = c.esp + 0x18u;  // 00592839 add esp, 0x18
    if (c.ebx == 0) {  // 0059283E jnz 0x00592845
        c.ebx = 0x922E94u;  // 00592840 mov ebx, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 00592845 push 0xC51BB6D1
    c.ecx = c.ebx;  // 0059284A mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00592851);  // 0059284C call 0x0011DB70
    if (c.eax == 0) {  // 00592853 jnz 0x00592867
        c.eax = R32(0x922EC0u);  // 00592855 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059285A push eax
        Push(c, 0xC51BB6D1u);  // 0059285B push 0xC51BB6D1
        c.ecx = c.ebx;  // 00592860 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00592867);  // 00592862 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00592867 mov eax, [eax]
    if (c.eax > 0x3u) goto loc_00592B0F;  // 0059286C jnbe 0x00592B0F
    switch (R32(c.eax * 4 + 0x592C60u)) {  // 00592872 jmp [eax*4+0x592C60]
    case 0x592879u: goto loc_00592879;
    case 0x592975u: goto loc_00592975;
    case 0x592A06u: goto loc_00592A06;
    case 0x592A94u: goto loc_00592A94;
    default: return Jump(c, R32(c.eax * 4 + 0x592C60u));
    }
loc_00592879:
    Push(c, 0x2u);  // 00592879 push 0x02
    CallAt(c, R32(0x92222Cu), 0x00592881);  // 0059287B call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00592881 add esp, 0x04
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00592884 sub eax, 0x00
    c.ebx = 0xFFFFFFFFu;  // 00592887 mov ebx, 0xFFFFFFFF
    if (ua != ub) {  // 0059288C jz 0x005928DF
        c.eax = c.eax - 1u;  // 0059288E dec eax
        if (c.eax != 0) goto loc_00592936;  // 0059288F jnz 0x00592936
        Push(c, 0x806250u);  // 00592895 push 0x806250
        c.ecx = c.esp + 0x18u;  // 0059289A lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x005928A3);  // 0059289E call 0x0011EB50
        c.edx = c.esp + 0x14u;  // 005928A3 lea edx, [esp+0x14]
        Push(c, c.edx);  // 005928A7 push edx
        c.eax = c.esp + 0x9Cu;  // 005928A8 lea eax, [esp+0x9C]
        Push(c, c.eax);  // 005928AF push eax
        c.ecx = c.esp + 0x54u;  // 005928B0 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 005928B4 push ecx
        W32(c.esp + 0x9Cu, 0x1u);  // 005928B5 mov dword ptr [esp+0x9C], 0x01
        CallAt(c, 0x0011A4A0, 0x005928C5);  // 005928C0 call 0x0011A4A0
        c.edx = R32(c.eax);  // 005928C5 mov edx, [eax]
        W32(c.esp + 0x40u, c.edx);  // 005928C7 mov [esp+0x40], edx
        c.ecx = R32(c.eax + 0x4u);  // 005928CB mov ecx, [eax+0x04]
        W32(c.esp + 0x44u, c.ecx);  // 005928CE mov [esp+0x44], ecx
        c.edx = R32(c.eax + 0x8u);  // 005928D2 mov edx, [eax+0x08]
        W32(c.esp + 0x48u, c.edx);  // 005928D5 mov [esp+0x48], edx
        c.ecx = c.esp + 0x20u;  // 005928D9 lea ecx, [esp+0x20]
        goto loc_00592927;  // 005928DD jmp 0x00592927
    }
    Push(c, 0x806240u);  // 005928DF push 0x806240
    c.ecx = c.esp + 0x1Cu;  // 005928E4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005928ED);  // 005928E8 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 005928ED lea eax, [esp+0x18]
    Push(c, c.eax);  // 005928F1 push eax
    c.ecx = c.esp + 0x9Cu;  // 005928F2 lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 005928F9 push ecx
    c.edx = c.esp + 0x60u;  // 005928FA lea edx, [esp+0x60]
    Push(c, c.edx);  // 005928FE push edx
    W32(c.esp + 0x9Cu, 0x0u);  // 005928FF mov dword ptr [esp+0x9C], 0x00
    CallAt(c, 0x0011A4A0, 0x0059290F);  // 0059290A call 0x0011A4A0
    c.ecx = R32(c.eax);  // 0059290F mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00592911 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00592915 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00592918 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0059291C mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 0059291F mov [esp+0x48], eax
    c.ecx = c.esp + 0x24u;  // 00592923 lea ecx, [esp+0x24]
loc_00592927:
    c.esp = c.esp + 0xCu;  // 00592927 add esp, 0x0C
    W32(c.esp + 0x90u, c.ebx);  // 0059292A mov [esp+0x90], ebx
    CallAt(c, 0x0011D640, 0x00592936);  // 00592931 call 0x0011D640
loc_00592936:
    Push(c, 0x83AB88u);  // 00592936 push 0x83AB88
    c.ecx = c.esp + 0x28u;  // 0059293B lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00592944);  // 0059293F call 0x0011EB50
    Push(c, 0x0u);  // 00592944 push 0x00
    c.ecx = c.esp + 0x38u;  // 00592946 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0059294A push ecx
    Push(c, c.eax);  // 0059294B push eax
    W32(c.esp + 0x9Cu, 0x2u);  // 0059294C mov dword ptr [esp+0x9C], 0x02
    CallAt(c, R32(0x9222F0u), 0x0059295D);  // 00592957 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0059295D add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 00592960 lea ecx, [esp+0x24]
    W32(c.esp + 0x90u, c.ebx);  // 00592964 mov [esp+0x90], ebx
    CallAt(c, 0x0011D640, 0x00592970);  // 0059296B call 0x0011D640
    goto loc_00592C47;  // 00592970 jmp 0x00592C47
loc_00592975:
    Push(c, 0x8057D4u);  // 00592975 push 0x8057D4
    c.ecx = c.esp + 0x20u;  // 0059297A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00592983);  // 0059297E call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 00592983 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00592987 push edx
    c.eax = c.esp + 0x9Cu;  // 00592988 lea eax, [esp+0x9C]
    Push(c, c.eax);  // 0059298F push eax
    c.ecx = c.esp + 0x6Cu;  // 00592990 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00592994 push ecx
    W32(c.esp + 0x9Cu, 0x3u);  // 00592995 mov dword ptr [esp+0x9C], 0x03
    CallAt(c, 0x0011A4A0, 0x005929A5);  // 005929A0 call 0x0011A4A0
    c.edx = R32(c.eax);  // 005929A5 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 005929A7 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 005929AB mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 005929AE mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 005929B2 mov edx, [eax+0x08]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005929B5 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 005929B8 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 005929BB lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.edx);  // 005929BF mov [esp+0x3C], edx
    W32(c.esp + 0x90u, c.ebx);  // 005929C3 mov [esp+0x90], ebx
    CallAt(c, 0x0011D640, 0x005929CF);  // 005929CA call 0x0011D640
    Push(c, 0x83AB88u);  // 005929CF push 0x83AB88
    c.ecx = c.esp + 0x2Cu;  // 005929D4 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x005929DD);  // 005929D8 call 0x0011EB50
    Push(c, 0x0u);  // 005929DD push 0x00
    c.ecx = c.esp + 0x38u;  // 005929DF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005929E3 push ecx
    Push(c, c.eax);  // 005929E4 push eax
    W32(c.esp + 0x9Cu, 0x4u);  // 005929E5 mov dword ptr [esp+0x9C], 0x04
    CallAt(c, R32(0x9222F0u), 0x005929F6);  // 005929F0 call [0x009222F0]
    W32(c.esp + 0x9Cu, c.ebx);  // 005929F6 mov [esp+0x9C], ebx
    c.ecx = c.esp + 0x34u;  // 005929FD lea ecx, [esp+0x34]
    goto loc_00592B05;  // 00592A01 jmp 0x00592B05
loc_00592A06:
    Push(c, 0x8057C4u);  // 00592A06 push 0x8057C4
    c.ecx = c.esp + 0x24u;  // 00592A0B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00592A14);  // 00592A0F call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 00592A14 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00592A18 push edx
    c.eax = c.esp + 0x9Cu;  // 00592A19 lea eax, [esp+0x9C]
    Push(c, c.eax);  // 00592A20 push eax
    c.ecx = c.esp + 0x78u;  // 00592A21 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 00592A25 push ecx
    W32(c.esp + 0x9Cu, 0x5u);  // 00592A26 mov dword ptr [esp+0x9C], 0x05
    CallAt(c, 0x0011A4A0, 0x00592A36);  // 00592A31 call 0x0011A4A0
    c.edx = R32(c.eax);  // 00592A36 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00592A38 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 00592A3C mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00592A3F mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00592A43 mov edx, [eax+0x08]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00592A46 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00592A49 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 00592A4C lea ecx, [esp+0x20]
    W32(c.esp + 0x3Cu, c.edx);  // 00592A50 mov [esp+0x3C], edx
    W32(c.esp + 0x90u, c.ebx);  // 00592A54 mov [esp+0x90], ebx
    CallAt(c, 0x0011D640, 0x00592A60);  // 00592A5B call 0x0011D640
    Push(c, 0x83AB88u);  // 00592A60 push 0x83AB88
    c.ecx = c.esp + 0x30u;  // 00592A65 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00592A6E);  // 00592A69 call 0x0011EB50
    Push(c, 0x0u);  // 00592A6E push 0x00
    c.ecx = c.esp + 0x38u;  // 00592A70 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00592A74 push ecx
    Push(c, c.eax);  // 00592A75 push eax
    W32(c.esp + 0x9Cu, 0x6u);  // 00592A76 mov dword ptr [esp+0x9C], 0x06
    CallAt(c, R32(0x9222F0u), 0x00592A87);  // 00592A81 call [0x009222F0]
    W32(c.esp + 0x9Cu, c.ebx);  // 00592A87 mov [esp+0x9C], ebx
    c.ecx = c.esp + 0x38u;  // 00592A8E lea ecx, [esp+0x38]
    goto loc_00592B05;  // 00592A92 jmp 0x00592B05
loc_00592A94:
    Push(c, 0x83AB88u);  // 00592A94 push 0x83AB88
    c.ecx = c.esp + 0x34u;  // 00592A99 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00592AA2);  // 00592A9D call 0x0011EB50
    c.esi = c.eax;  // 00592AA2 mov esi, eax
    c.edx = c.esp + 0x7Cu;  // 00592AA4 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 00592AA8 push edx
    c.ecx = c.esp + 0x9Cu;  // 00592AA9 lea ecx, [esp+0x9C]
    W32(c.esp + 0x94u, 0x7u);  // 00592AB0 mov dword ptr [esp+0x94], 0x07
    CallAt(c, 0x00119DA0, 0x00592AC0);  // 00592ABB call 0x00119DA0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00592AC0 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00592AC5 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 00592ACA movss xmm2, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC84u);  // 00592ACE subss xmm0, [0x0083EC84]
    Push(c, 0x0u);  // 00592AD6 push 0x00
    c.eax = c.esp + 0x44u;  // 00592AD8 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00592ADC push eax
    Push(c, c.esi);  // 00592ADD push esi
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00592ADE movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00592AE4 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00592AEA movss [esp+0x54], xmm0
    CallAt(c, R32(0x9222F0u), 0x00592AF6);  // 00592AF0 call [0x009222F0]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 00592AF6 mov dword ptr [esp+0x9C], 0xFFFFFFFF
    c.ecx = c.esp + 0x3Cu;  // 00592B01 lea ecx, [esp+0x3C]
loc_00592B05:
    c.esp = c.esp + 0xCu;  // 00592B05 add esp, 0x0C
    c.esi = c.eax;  // 00592B08 mov esi, eax
    CallAt(c, 0x0011D640, 0x00592B0F);  // 00592B0A call 0x0011D640
loc_00592B0F:
    c.ecx = c.esp + 0x7Cu;  // 00592B0F lea ecx, [esp+0x7C]
    Push(c, c.edi);  // 00592B13 push edi
    Push(c, c.ecx);  // 00592B14 push ecx
    CallAt(c, R32(0x922BA0u), 0x00592B1B);  // 00592B15 call [0x00922BA0]
    Push(c, c.ecx);  // 00592B1B push ecx
    c.ecx = R32(c.eax);  // 00592B1C mov ecx, [eax]
    c.edx = c.esp;  // 00592B1E mov edx, esp
    W32(c.edx, c.ecx);  // 00592B20 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00592B22 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00592B25 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00592B28 mov [edx+0x04], ecx
    Push(c, c.esi);  // 00592B2B push esi
    W32(c.edx + 0x8u, c.eax);  // 00592B2C mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00592B35);  // 00592B2F call [0x00922BA4]
    Push(c, c.edi);  // 00592B35 push edi
    Push(c, c.esi);  // 00592B36 push esi
    CallAt(c, R32(0x9224FCu), 0x00592B3D);  // 00592B37 call [0x009224FC]
    c.esp = c.esp + 0x14u;  // 00592B3D add esp, 0x14
    c.ecx = c.esp;  // 00592B40 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00592B42 mov [esp+0x34], esp
    Push(c, 0x805400u);  // 00592B46 push 0x805400
    CallAt(c, 0x0011EB50, 0x00592B50);  // 00592B4B call 0x0011EB50
    Push(c, c.ecx);  // 00592B50 push ecx
    c.eax = c.esp;  // 00592B51 mov eax, esp
    c.ecx = c.esp + 0x38u;  // 00592B53 lea ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.esp);  // 00592B57 mov [esp+0x38], esp
    Push(c, c.ecx);  // 00592B5B push ecx
    W32(c.eax, c.esi);  // 00592B5C mov [eax], esi
    CallAt(c, 0x0056F060, 0x00592B63);  // 00592B5E call 0x0056F060
    c.esp = c.esp + 0x8u;  // 00592B63 add esp, 0x08
    c.ecx = c.esp;  // 00592B66 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00592B68 mov [esp+0x34], esp
    Push(c, 0x8061C8u);  // 00592B6C push 0x8061C8
    CallAt(c, 0x0011EB50, 0x00592B76);  // 00592B71 call 0x0011EB50
    Push(c, c.ecx);  // 00592B76 push ecx
    c.eax = c.esp;  // 00592B77 mov eax, esp
    c.edx = c.esp + 0x34u;  // 00592B79 lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 00592B7D mov [esp+0x38], esp
    Push(c, c.edx);  // 00592B81 push edx
    W32(c.eax, c.esi);  // 00592B82 mov [eax], esi
    CallAt(c, 0x0056F060, 0x00592B89);  // 00592B84 call 0x0056F060
    Push(c, c.edi);  // 00592B89 push edi
    c.ebp = c.eax;  // 00592B8A mov ebp, eax
    CallAt(c, 0x0011DB20, 0x00592B91);  // 00592B8C call 0x0011DB20
    c.ebx = c.eax;  // 00592B91 mov ebx, eax
    c.esp = c.esp + 0x10u;  // 00592B93 add esp, 0x10
    if (c.ebx == 0) {  // 00592B98 jnz 0x00592B9F
        c.ebx = 0x922E94u;  // 00592B9A mov ebx, 0x922E94
    }
    Push(c, 0x3768B8u);  // 00592B9F push 0x3768B8
    c.ecx = c.ebx;  // 00592BA4 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00592BAB);  // 00592BA6 call 0x0011DB70
    if (c.eax == 0) {  // 00592BAD jnz 0x00592BC1
        c.eax = R32(0x922EC0u);  // 00592BAF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00592BB4 push eax
        Push(c, 0x3768B8u);  // 00592BB5 push 0x3768B8
        c.ecx = c.ebx;  // 00592BBA mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00592BC1);  // 00592BBC call 0x0011EA10
    }
    c.ecx = R32(c.ebp);  // 00592BC1 mov ecx, [ebp]
    W32(c.eax, c.ecx);  // 00592BC4 mov [eax], ecx
    c.eax = R32(0x921E54u);  // 00592BC6 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00592BCD jz 0x00592BD4
        c.eax = c.eax + 0x4u;  // 00592BCF add eax, 0x04
        goto loc_00592BD6;  // 00592BD2 jmp 0x00592BD6
    }
    c.eax = 0u;  // 00592BD4 xor eax, eax
loc_00592BD6:
    c.ebx = R32(c.eax);  // 00592BD6 mov ebx, [eax]
    Push(c, 0x14u);  // 00592BD8 push 0x14
    CallAt(c, R32(0x922928u), 0x00592BE0);  // 00592BDA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00592BE0 add esp, 0x04
    if (c.eax != 0) {  // 00592BE5 jz 0x00592BFF
        W32(c.eax, 0x7F4A10u);  // 00592BE7 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x56EC50u);  // 00592BED mov dword ptr [eax+0x04], 0x56EC50
        W32(c.eax + 0x8u, c.ebx);  // 00592BF4 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 00592BF7 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.esi);  // 00592BFA mov [eax+0x10], esi
        goto loc_00592C01;  // 00592BFD jmp 0x00592C01
    }
    c.eax = 0u;  // 00592BFF xor eax, eax
loc_00592C01:
    Push(c, 0x0u);  // 00592C01 push 0x00
    Push(c, c.eax);  // 00592C03 push eax
    Push(c, c.ebx);  // 00592C04 push ebx
    Push(c, 0x0u);  // 00592C05 push 0x00
    Push(c, 0x0u);  // 00592C07 push 0x00
    Push(c, 0x0u);  // 00592C09 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00592C11);  // 00592C0B call [0x0092216C]
    Push(c, 0xCu);  // 00592C11 push 0x0C
    CallAt(c, R32(0x922928u), 0x00592C19);  // 00592C13 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00592C19 add esp, 0x1C
    if (c.eax != 0) {  // 00592C1E jz 0x00592C32
        W32(c.eax, 0x7F5BA0u);  // 00592C20 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x592620u);  // 00592C26 mov dword ptr [eax+0x04], 0x592620
        W32(c.eax + 0x8u, c.edi);  // 00592C2D mov [eax+0x08], edi
        goto loc_00592C34;  // 00592C30 jmp 0x00592C34
    }
    c.eax = 0u;  // 00592C32 xor eax, eax
loc_00592C34:
    Push(c, 0x0u);  // 00592C34 push 0x00
    Push(c, c.eax);  // 00592C36 push eax
    Push(c, c.edi);  // 00592C37 push edi
    Push(c, 0x0u);  // 00592C38 push 0x00
    Push(c, 0x0u);  // 00592C3A push 0x00
    Push(c, 0x0u);  // 00592C3C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00592C44);  // 00592C3E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00592C44 add esp, 0x18
loc_00592C47:
    c.ecx = R32(c.esp + 0x88u);  // 00592C47 mov ecx, [esp+0x88]
    c.edi = Pop(c);  // 00592C4E pop edi
    c.esi = Pop(c);  // 00592C4F pop esi
    c.ebp = Pop(c);  // 00592C50 pop ebp
    W32(c.fs_base, c.ecx);  // 00592C51 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00592C58 pop ebx
    c.esp = c.esp + 0x84u;  // 00592C59 add esp, 0x84
    return Ret(c);  // 00592C5F ret
}

// BroLvl_liberator_ConvoyStart (005AA0F0): the texts targetname, convoy_start_, enemy, enemy_notarget, convoy_; calls ScriptString_FromText, ScrString_AppendInt, DynArray_ReserveIntNeg1_PROLOGUE, ScriptString_Release, BroLvl_liberator_SpawnConvoyPlanes, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrString_FromIntB, ScriptString_Concat, ScriptString_Copy, Scr_Free; the script interface's 0x9221D0, 0x922560, 0x922568, 0x922928, 0x92216C, 0x922B54; a loop; an SEH frame
void BroLvl_liberator_ConvoyStart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005AA0F0 push 0xFFFFFFFF
    Push(c, 0x34DAD3u);  // 005AA0F2 push 0x34DAD3
    c.eax = R32(c.fs_base);  // 005AA0F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005AA0FD push eax
    W32(c.fs_base, c.esp);  // 005AA0FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005AA105 sub esp, 0x34
    Push(c, c.ebx);  // 005AA108 push ebx
    Push(c, c.ebp);  // 005AA109 push ebp
    c.ebx = 0u;  // 005AA10A xor ebx, ebx
    Push(c, c.esi);  // 005AA10C push esi
    Push(c, c.edi);  // 005AA10D push edi
    W32(c.esp + 0x10u, c.ebx);  // 005AA10E mov [esp+0x10], ebx
    W32(c.esp + 0x38u, c.ebx);  // 005AA112 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 005AA116 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 005AA11A mov [esp+0x40], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 005AA11E mov [esp+0x4C], ebx
    c.ebp = 0x1u;  // 005AA122 mov ebp, 0x01
    goto loc_005AA130;  // 005AA127 jmp 0x005AA130
loc_005AA130:
    Push(c, 0x82DDA8u);  // 005AA130 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005AA135 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005AA13E);  // 005AA139 call 0x0011EB50
    Push(c, c.ebp);  // 005AA13E push ebp
    c.eax = c.esp + 0x20u;  // 005AA13F lea eax, [esp+0x20]
    Push(c, 0x80825Cu);  // 005AA143 push 0x80825C
    Push(c, c.eax);  // 005AA148 push eax
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 005AA149 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011A7D0, 0x005AA153);  // 005AA14E call 0x0011A7D0
    Push(c, c.ebx);  // 005AA153 push ebx
    Push(c, c.ebx);  // 005AA154 push ebx
    c.ecx = c.esp + 0x28u;  // 005AA155 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005AA159 push ecx
    Push(c, c.eax);  // 005AA15A push eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005AA15B mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221D0u), 0x005AA166);  // 005AA160 call [0x009221D0]
    c.edi = c.eax;  // 005AA166 mov edi, eax
    c.eax = R32(c.esp + 0x5Cu);  // 005AA168 mov eax, [esp+0x5C]
    c.esp = c.esp + 0x1Cu;  // 005AA16C add esp, 0x1C
    if (c.ebp >= c.eax) {  // 005AA171 jb 0x005AA184
        c.eax = c.ebp + 0x4u;  // 005AA173 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 005AA176 push eax
        c.ecx = c.ebp + 0x1u;  // 005AA177 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 005AA17A push ecx
        c.ecx = c.esp + 0x40u;  // 005AA17B lea ecx, [esp+0x40]
        CallAt(c, 0x0045C4A0, 0x005AA184);  // 005AA17F call 0x0045C4A0
    }
    c.edx = R32(c.esp + 0x38u);  // 005AA184 mov edx, [esp+0x38]
    c.esi = c.edx + c.ebp * 4;  // 005AA188 lea esi, [edx+ebp*4]
    c.eax = c.esi;  // 005AA18B mov eax, esi
    c.ecx = c.esp + 0x1Cu;  // 005AA18D lea ecx, [esp+0x1C]
    W32(c.eax, c.edi);  // 005AA191 mov [eax], edi
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005AA193 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005AA19D);  // 005AA198 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005AA19D lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005AA1A1 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005AA1AA);  // 005AA1A5 call 0x0011D640
    ua = c.ebp; ub = 0xCu;
    c.eax = R32(0x921E54u);  // 005AA1AD mov eax, [0x00921E54]
    if (ua == ub) goto loc_005AA22B;  // 005AA1B2 jz 0x005AA22B
    if (c.eax != c.ebx) {  // 005AA1B6 jz 0x005AA1BD
        c.edi = c.eax + 0x4u;  // 005AA1B8 lea edi, [eax+0x04]
        goto loc_005AA1BF;  // 005AA1BB jmp 0x005AA1BF
    }
    c.edi = 0u;  // 005AA1BD xor edi, edi
loc_005AA1BF:
    Push(c, c.ecx);  // 005AA1BF push ecx
    c.ecx = c.esp;  // 005AA1C0 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005AA1C2 mov [esp+0x2C], esp
    Push(c, 0x82DCBCu);  // 005AA1C6 push 0x82DCBC
    CallAt(c, 0x0011EB50, 0x005AA1D0);  // 005AA1CB call 0x0011EB50
    Push(c, c.ecx);  // 005AA1D0 push ecx
    c.eax = c.esp;  // 005AA1D1 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005AA1D3 mov byte ptr [eax], bl
    ua = c.ebp; ub = R32(c.esp + 0x48u);
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005AA1D9 mov byte ptr [esp+0x54], 0x03
    W32(c.esp + 0x34u, c.esp);  // 005AA1DE mov [esp+0x34], esp
    if (ua >= ub) {  // 005AA1E2 jb 0x005AA1FC
        c.eax = c.ebp + 0x4u;  // 005AA1E4 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 005AA1E7 push eax
        c.ecx = c.ebp + 0x1u;  // 005AA1E8 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 005AA1EB push ecx
        c.ecx = c.esp + 0x48u;  // 005AA1EC lea ecx, [esp+0x48]
        CallAt(c, 0x0045C4A0, 0x005AA1F5);  // 005AA1F0 call 0x0045C4A0
        c.edx = R32(c.esp + 0x40u);  // 005AA1F5 mov edx, [esp+0x40]
        c.esi = c.edx + c.ebp * 4;  // 005AA1F9 lea esi, [edx+ebp*4]
    }
    c.eax = R32(c.esi);  // 005AA1FC mov eax, [esi]
    Push(c, c.eax);  // 005AA1FE push eax
    Push(c, c.ecx);  // 005AA1FF push ecx
    c.eax = c.esp;  // 005AA200 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005AA202 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 005AA206 push ecx
    W32(c.eax, c.ebx);  // 005AA207 mov [eax], ebx
    c.ecx = R32(c.edi);  // 005AA209 mov ecx, [edi]
    c.eax = c.esp;  // 005AA20B mov eax, esp
    c.edx = c.esp + 0x44u;  // 005AA20D lea edx, [esp+0x44]
    W32(c.esp + 0x40u, c.esp);  // 005AA211 mov [esp+0x40], esp
    Push(c, c.edx);  // 005AA215 push edx
    W32(c.eax, c.ecx);  // 005AA216 mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 005AA218 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x005A06C0, 0x005AA221);  // 005AA21C call 0x005A06C0
    c.esi = R32(c.eax);  // 005AA221 mov esi, [eax]
    c.esp = c.esp + 0x18u;  // 005AA223 add esp, 0x18
    goto loc_005AA3CC;  // 005AA226 jmp 0x005AA3CC
loc_005AA22B:
    if (c.eax != c.ebx) {  // 005AA22D jz 0x005AA234
        c.esi = c.eax + 0x4u;  // 005AA22F lea esi, [eax+0x04]
        goto loc_005AA236;  // 005AA232 jmp 0x005AA236
    }
    c.esi = 0u;  // 005AA234 xor esi, esi
loc_005AA236:
    Push(c, c.ecx);  // 005AA236 push ecx
    c.ecx = c.esp;  // 005AA237 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005AA239 mov [esp+0x30], esp
    Push(c, 0x80823Cu);  // 005AA23D push 0x80823C
    CallAt(c, 0x0011EB50, 0x005AA247);  // 005AA242 call 0x0011EB50
    Push(c, c.ecx);  // 005AA247 push ecx
    c.eax = c.esp;  // 005AA248 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005AA24A mov byte ptr [eax], 0x01
    ua = R32(c.esp + 0x48u); ub = 0xCu;
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 005AA252 mov byte ptr [esp+0x54], 0x04
    W32(c.esp + 0x30u, c.esp);  // 005AA257 mov [esp+0x30], esp
    if (ua <= ub) {  // 005AA25B jnbe 0x005AA26A
        Push(c, 0x10u);  // 005AA25D push 0x10
        Push(c, 0xDu);  // 005AA25F push 0x0D
        c.ecx = c.esp + 0x48u;  // 005AA261 lea ecx, [esp+0x48]
        CallAt(c, 0x0045C4A0, 0x005AA26A);  // 005AA265 call 0x0045C4A0
    }
    c.eax = R32(c.esp + 0x40u);  // 005AA26A mov eax, [esp+0x40]
    c.eax = c.eax + 0x30u;  // 005AA26E add eax, 0x30
    c.eax = R32(c.eax);  // 005AA271 mov eax, [eax]
    Push(c, c.eax);  // 005AA273 push eax
    Push(c, c.ecx);  // 005AA274 push ecx
    c.eax = c.esp;  // 005AA275 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005AA277 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 005AA27B push ecx
    W32(c.eax, c.ebx);  // 005AA27C mov [eax], ebx
    c.ecx = R32(c.esi);  // 005AA27E mov ecx, [esi]
    c.eax = c.esp;  // 005AA280 mov eax, esp
    c.edx = c.esp + 0x48u;  // 005AA282 lea edx, [esp+0x48]
    W32(c.esp + 0x40u, c.esp);  // 005AA286 mov [esp+0x40], esp
    Push(c, c.edx);  // 005AA28A push edx
    W32(c.eax, c.ecx);  // 005AA28B mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 005AA28D mov byte ptr [esp+0x64], bl
    CallAt(c, 0x005A06C0, 0x005AA296);  // 005AA291 call 0x005A06C0
    c.esi = R32(c.eax);  // 005AA296 mov esi, [eax]
    Push(c, c.ebx);  // 005AA298 push ebx
    Push(c, c.esi);  // 005AA299 push esi
    CallAt(c, R32(0x922560u), 0x005AA2A0);  // 005AA29A call [0x00922560]
    Push(c, c.esi);  // 005AA2A0 push esi
    CallAt(c, R32(0x922568u), 0x005AA2A7);  // 005AA2A1 call [0x00922568]
    Push(c, c.esi);  // 005AA2A7 push esi
    CallAt(c, 0x0011DB20, 0x005AA2AD);  // 005AA2A8 call 0x0011DB20
    c.edi = c.eax;  // 005AA2AD mov edi, eax
    c.esp = c.esp + 0x28u;  // 005AA2AF add esp, 0x28
    if (c.edi == c.ebx) {  // 005AA2B4 jnz 0x005AA2BB
        c.edi = 0x922E94u;  // 005AA2B6 mov edi, 0x922E94
    }
    Push(c, 0x36B205u);  // 005AA2BB push 0x36B205
    c.ecx = c.edi;  // 005AA2C0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA2C7);  // 005AA2C2 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AA2C9 jnz 0x005AA2D8
        Push(c, c.ebx);  // 005AA2CB push ebx
        Push(c, 0x36B205u);  // 005AA2CC push 0x36B205
        c.ecx = c.edi;  // 005AA2D1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA2D8);  // 005AA2D3 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AA2D8 mov eax, [eax]
    Push(c, c.eax);  // 005AA2DA push eax
    CallAt(c, R32(0x922568u), 0x005AA2E1);  // 005AA2DB call [0x00922568]
    Push(c, c.esi);  // 005AA2E1 push esi
    CallAt(c, 0x0011DB20, 0x005AA2E7);  // 005AA2E2 call 0x0011DB20
    c.edi = c.eax;  // 005AA2E7 mov edi, eax
    c.esp = c.esp + 0x8u;  // 005AA2E9 add esp, 0x08
    if (c.edi == c.ebx) {  // 005AA2EE jnz 0x005AA2F5
        c.edi = 0x922E94u;  // 005AA2F0 mov edi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 005AA2F5 push 0x6FA29A7
    c.ecx = c.edi;  // 005AA2FA mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA301);  // 005AA2FC call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AA303 jnz 0x005AA312
        Push(c, c.ebx);  // 005AA305 push ebx
        Push(c, 0x6FA29A7u);  // 005AA306 push 0x6FA29A7
        c.ecx = c.edi;  // 005AA30B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA312);  // 005AA30D call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AA312 mov eax, [eax]
    Push(c, c.eax);  // 005AA314 push eax
    CallAt(c, R32(0x922568u), 0x005AA31B);  // 005AA315 call [0x00922568]
    Push(c, c.esi);  // 005AA31B push esi
    CallAt(c, 0x0011DB20, 0x005AA321);  // 005AA31C call 0x0011DB20
    c.edi = c.eax;  // 005AA321 mov edi, eax
    c.esp = c.esp + 0x8u;  // 005AA323 add esp, 0x08
    if (c.edi == c.ebx) {  // 005AA328 jnz 0x005AA32F
        c.edi = 0x922E94u;  // 005AA32A mov edi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 005AA32F push 0x71A29A7
    c.ecx = c.edi;  // 005AA334 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA33B);  // 005AA336 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AA33D jnz 0x005AA34C
        Push(c, c.ebx);  // 005AA33F push ebx
        Push(c, 0x71A29A7u);  // 005AA340 push 0x71A29A7
        c.ecx = c.edi;  // 005AA345 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA34C);  // 005AA347 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AA34C mov eax, [eax]
    Push(c, c.eax);  // 005AA34E push eax
    CallAt(c, R32(0x922568u), 0x005AA355);  // 005AA34F call [0x00922568]
    Push(c, c.esi);  // 005AA355 push esi
    CallAt(c, 0x0011DB20, 0x005AA35B);  // 005AA356 call 0x0011DB20
    c.edi = c.eax;  // 005AA35B mov edi, eax
    c.esp = c.esp + 0x8u;  // 005AA35D add esp, 0x08
    if (c.edi == c.ebx) {  // 005AA362 jnz 0x005AA369
        c.edi = 0x922E94u;  // 005AA364 mov edi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 005AA369 push 0x3B894C
    c.ecx = c.edi;  // 005AA36E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA375);  // 005AA370 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AA377 jnz 0x005AA386
        Push(c, c.ebx);  // 005AA379 push ebx
        Push(c, 0x3B894Cu);  // 005AA37A push 0x3B894C
        c.ecx = c.edi;  // 005AA37F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA386);  // 005AA381 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AA386 mov eax, [eax]
    Push(c, c.eax);  // 005AA388 push eax
    CallAt(c, R32(0x922568u), 0x005AA38F);  // 005AA389 call [0x00922568]
    Push(c, c.esi);  // 005AA38F push esi
    CallAt(c, 0x0011DB20, 0x005AA395);  // 005AA390 call 0x0011DB20
    c.edi = c.eax;  // 005AA395 mov edi, eax
    c.esp = c.esp + 0x8u;  // 005AA397 add esp, 0x08
    if (c.edi == c.ebx) {  // 005AA39C jnz 0x005AA3A3
        c.edi = 0x922E94u;  // 005AA39E mov edi, 0x922E94
    }
    Push(c, 0xAF656855u);  // 005AA3A3 push 0xAF656855
    c.ecx = c.edi;  // 005AA3A8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA3AF);  // 005AA3AA call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AA3B1 jnz 0x005AA3C0
        Push(c, c.ebx);  // 005AA3B3 push ebx
        Push(c, 0xAF656855u);  // 005AA3B4 push 0xAF656855
        c.ecx = c.edi;  // 005AA3B9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA3C0);  // 005AA3BB call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AA3C0 mov eax, [eax]
    Push(c, c.eax);  // 005AA3C2 push eax
    CallAt(c, R32(0x922568u), 0x005AA3C9);  // 005AA3C3 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 005AA3C9 add esp, 0x04
loc_005AA3CC:
    c.eax = R32(0x921E54u);  // 005AA3CC mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005AA3D3 jz 0x005AA3DA
        c.eax = c.eax + 0x4u;  // 005AA3D5 add eax, 0x04
        goto loc_005AA3DC;  // 005AA3D8 jmp 0x005AA3DC
    }
    c.eax = 0u;  // 005AA3DA xor eax, eax
loc_005AA3DC:
    c.edi = R32(c.eax);  // 005AA3DC mov edi, [eax]
    Push(c, 0x10u);  // 005AA3DE push 0x10
    CallAt(c, R32(0x922928u), 0x005AA3E6);  // 005AA3E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AA3E6 add esp, 0x04
    if (c.eax != c.ebx) {  // 005AA3EB jz 0x005AA402
        W32(c.eax, 0x7F4A28u);  // 005AA3ED mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x568E60u);  // 005AA3F3 mov dword ptr [eax+0x04], 0x568E60
        W32(c.eax + 0x8u, c.edi);  // 005AA3FA mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005AA3FD mov [eax+0x0C], esi
        goto loc_005AA404;  // 005AA400 jmp 0x005AA404
    }
    c.eax = 0u;  // 005AA402 xor eax, eax
loc_005AA404:
    Push(c, c.ebx);  // 005AA404 push ebx
    Push(c, c.eax);  // 005AA405 push eax
    Push(c, c.edi);  // 005AA406 push edi
    Push(c, c.ebx);  // 005AA407 push ebx
    Push(c, c.ebx);  // 005AA408 push ebx
    Push(c, c.ebx);  // 005AA409 push ebx
    CallAt(c, R32(0x92216Cu), 0x005AA410);  // 005AA40A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005AA410 add esp, 0x18
    Push(c, 0x808254u);  // 005AA413 push 0x808254
    c.ecx = c.esp + 0x1Cu;  // 005AA418 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005AA421);  // 005AA41C call 0x0011EB50
    Push(c, c.ebp);  // 005AA421 push ebp
    c.ecx = c.esp + 0x28u;  // 005AA422 lea ecx, [esp+0x28]
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 005AA426 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011DF90, 0x005AA430);  // 005AA42B call 0x0011DF90
    Push(c, c.eax);  // 005AA430 push eax
    c.eax = c.esp + 0x1Cu;  // 005AA431 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005AA435 push eax
    c.ecx = c.esp + 0x28u;  // 005AA436 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005AA43A push ecx
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 005AA43B mov byte ptr [esp+0x58], 0x06
    CallAt(c, 0x0011E340, 0x005AA445);  // 005AA440 call 0x0011E340
    c.esp = c.esp + 0x8u;  // 005AA445 add esp, 0x08
    c.ecx = c.esp;  // 005AA448 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005AA44A mov [esp+0x30], esp
    Push(c, c.eax);  // 005AA44E push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 005AA44F mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D5E0, 0x005AA459);  // 005AA454 call 0x0011D5E0
    Push(c, c.esi);  // 005AA459 push esi
    CallAt(c, R32(0x922B54u), 0x005AA460);  // 005AA45A call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005AA460 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 005AA463 lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 005AA467 mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D640, 0x005AA471);  // 005AA46C call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 005AA471 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 005AA475 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D640, 0x005AA47F);  // 005AA47A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005AA47F lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005AA483 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005AA48C);  // 005AA487 call 0x0011D640
    if (c.ebp == 0x1u) goto loc_005AA4A4;  // 005AA48F jz 0x005AA4A4
    if (c.ebp == 0x2u) goto loc_005AA4A4;  // 005AA494 jz 0x005AA4A4
    if (c.ebp == 0x5u) goto loc_005AA4A4;  // 005AA499 jz 0x005AA4A4
    if (c.ebp != 0x9u) goto loc_005AA52F;  // 005AA49E jnz 0x005AA52F
loc_005AA4A4:
    Push(c, 0x10u);  // 005AA4A4 push 0x10
    CallAt(c, R32(0x922928u), 0x005AA4AC);  // 005AA4A6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AA4AC add esp, 0x04
    if (c.eax != c.ebx) {  // 005AA4B1 jz 0x005AA4CC
        c.edx = R32(c.esp + 0x10u);  // 005AA4B3 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4A1Cu);  // 005AA4B7 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x568EC0u);  // 005AA4BD mov dword ptr [eax+0x04], 0x568EC0
        W32(c.eax + 0x8u, c.esi);  // 005AA4C4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 005AA4C7 mov [eax+0x0C], edx
        goto loc_005AA4CE;  // 005AA4CA jmp 0x005AA4CE
    }
    c.eax = 0u;  // 005AA4CC xor eax, eax
loc_005AA4CE:
    Push(c, c.ebx);  // 005AA4CE push ebx
    Push(c, c.eax);  // 005AA4CF push eax
    Push(c, c.esi);  // 005AA4D0 push esi
    Push(c, c.ebx);  // 005AA4D1 push ebx
    Push(c, c.ebx);  // 005AA4D2 push ebx
    Push(c, c.ebx);  // 005AA4D3 push ebx
    CallAt(c, R32(0x92216Cu), 0x005AA4DA);  // 005AA4D4 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005AA4DA mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 005AA4DF mov cl, byte ptr [eax+0xB68]
    c.esp = c.esp + 0x18u;  // 005AA4E5 add esp, 0x18
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_005AA52B;  // 005AA4EA jz 0x005AA52B
    c.edi = R32(c.eax + 0x4u);  // 005AA4EC mov edi, [eax+0x04]
    Push(c, 0x14u);  // 005AA4EF push 0x14
    CallAt(c, R32(0x922928u), 0x005AA4F7);  // 005AA4F1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AA4F7 add esp, 0x04
    if (c.eax != c.ebx) {  // 005AA4FC jz 0x005AA51A
        c.ecx = R32(c.esp + 0x10u);  // 005AA4FE mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4AF4u);  // 005AA502 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x568E50u);  // 005AA508 mov dword ptr [eax+0x04], 0x568E50
        W32(c.eax + 0x8u, c.edi);  // 005AA50F mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005AA512 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ecx);  // 005AA515 mov [eax+0x10], ecx
        goto loc_005AA51C;  // 005AA518 jmp 0x005AA51C
    }
    c.eax = 0u;  // 005AA51A xor eax, eax
loc_005AA51C:
    Push(c, c.ebx);  // 005AA51C push ebx
    Push(c, c.eax);  // 005AA51D push eax
    Push(c, c.edi);  // 005AA51E push edi
    Push(c, c.ebx);  // 005AA51F push ebx
    Push(c, c.ebx);  // 005AA520 push ebx
    Push(c, c.ebx);  // 005AA521 push ebx
    CallAt(c, R32(0x92216Cu), 0x005AA528);  // 005AA522 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005AA528 add esp, 0x18
loc_005AA52B:
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 005AA52B inc [esp+0x10]
loc_005AA52F:
    c.ebp = c.ebp + 1u;  // 005AA52F inc ebp
    c.eax = 0u;  // 005AA530 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(0xDu)) ? 1u : 0u);  // 005AA535 setl al
    if (c.eax != c.ebx) goto loc_005AA130;  // 005AA53A jnz 0x005AA130
    c.eax = R32(c.esp + 0x38u);  // 005AA540 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 005AA546 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 005AA54E jz 0x005AA559
        Push(c, c.eax);  // 005AA550 push eax
        CallAt(c, 0x002F5E10, 0x005AA556);  // 005AA551 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005AA556 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 005AA559 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 005AA55D pop edi
    c.esi = Pop(c);  // 005AA55E pop esi
    c.ebp = Pop(c);  // 005AA55F pop ebp
    W32(c.fs_base, c.ecx);  // 005AA560 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005AA567 pop ebx
    c.esp = c.esp + 0x40u;  // 005AA568 add esp, 0x40
    return Ret(c);  // 005AA56B ret
}

// BroLvl_liberator_SetEntityKeyTable (005AB7C0): fills the entity's key table from its script fields; calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, KeyTable_Set, ScrField_7827B39E_LIBEATOR, Scr_AddThreadImport
void BroLvl_liberator_SetEntityKeyTable(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 005AB7C0 sub esp, 0x0C
    Push(c, c.ebx);  // 005AB7C3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 005AB7C4 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 005AB7C8 push ebp
    Push(c, c.esi);  // 005AB7C9 push esi
    Push(c, c.edi);  // 005AB7CA push edi
    Push(c, c.ebx);  // 005AB7CB push ebx
    CallAt(c, 0x0011DB20, 0x005AB7D1);  // 005AB7CC call 0x0011DB20
    c.esi = c.eax;  // 005AB7D1 mov esi, eax
    c.edi = 0u;  // 005AB7D3 xor edi, edi
    c.esp = c.esp + 0x4u;  // 005AB7D5 add esp, 0x04
    if (c.esi == c.edi) {  // 005AB7DA jnz 0x005AB7E1
        c.esi = 0x922E94u;  // 005AB7DC mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 005AB7E1 push 0x36B205
    c.ecx = c.esi;  // 005AB7E6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB7ED);  // 005AB7E8 call 0x0011DB70
    if (c.eax == c.edi) {  // 005AB7EF jnz 0x005AB806
        c.eax = c.esp + 0x20u;  // 005AB7F1 lea eax, [esp+0x20]
        Push(c, c.eax);  // 005AB7F5 push eax
        Push(c, 0x36B205u);  // 005AB7F6 push 0x36B205
        c.ecx = c.esi;  // 005AB7FB mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 005AB7FD mov [esp+0x28], edi
        CallAt(c, 0x00458E10, 0x005AB806);  // 005AB801 call 0x00458E10
    }
    c.ecx = R32(c.eax);  // 005AB806 mov ecx, [eax]
    Push(c, c.ebx);  // 005AB808 push ebx
    W32(c.esp + 0x24u, c.ecx);  // 005AB809 mov [esp+0x24], ecx
    CallAt(c, 0x0011DB20, 0x005AB812);  // 005AB80D call 0x0011DB20
    c.esi = c.eax;  // 005AB812 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AB814 add esp, 0x04
    if (c.esi == c.edi) {  // 005AB819 jnz 0x005AB820
        c.esi = 0x922E94u;  // 005AB81B mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 005AB820 push 0x6FA29A7
    c.ecx = c.esi;  // 005AB825 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB82C);  // 005AB827 call 0x0011DB70
    if (c.eax == c.edi) {  // 005AB82E jnz 0x005AB845
        c.edx = c.esp + 0x14u;  // 005AB830 lea edx, [esp+0x14]
        Push(c, c.edx);  // 005AB834 push edx
        Push(c, 0x6FA29A7u);  // 005AB835 push 0x6FA29A7
        c.ecx = c.esi;  // 005AB83A mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 005AB83C mov [esp+0x1C], edi
        CallAt(c, 0x00458E10, 0x005AB845);  // 005AB840 call 0x00458E10
    }
    c.eax = R32(c.eax);  // 005AB845 mov eax, [eax]
    Push(c, c.ebx);  // 005AB847 push ebx
    W32(c.esp + 0x14u, c.eax);  // 005AB848 mov [esp+0x14], eax
    CallAt(c, 0x0011DB20, 0x005AB851);  // 005AB84C call 0x0011DB20
    c.esi = c.eax;  // 005AB851 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AB853 add esp, 0x04
    if (c.esi == c.edi) {  // 005AB858 jnz 0x005AB85F
        c.esi = 0x922E94u;  // 005AB85A mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 005AB85F push 0x71A29A7
    c.ecx = c.esi;  // 005AB864 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB86B);  // 005AB866 call 0x0011DB70
    if (c.eax == c.edi) {  // 005AB86D jnz 0x005AB884
        c.ecx = c.esp + 0x14u;  // 005AB86F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005AB873 push ecx
        Push(c, 0x71A29A7u);  // 005AB874 push 0x71A29A7
        c.ecx = c.esi;  // 005AB879 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 005AB87B mov [esp+0x1C], edi
        CallAt(c, 0x00458E10, 0x005AB884);  // 005AB87F call 0x00458E10
    }
    c.edx = R32(c.eax);  // 005AB884 mov edx, [eax]
    Push(c, c.ebx);  // 005AB886 push ebx
    W32(c.esp + 0x18u, c.edx);  // 005AB887 mov [esp+0x18], edx
    CallAt(c, 0x0011DB20, 0x005AB890);  // 005AB88B call 0x0011DB20
    c.esi = c.eax;  // 005AB890 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AB892 add esp, 0x04
    if (c.esi == c.edi) {  // 005AB897 jnz 0x005AB89E
        c.esi = 0x922E94u;  // 005AB899 mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 005AB89E push 0x3B894C
    c.ecx = c.esi;  // 005AB8A3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB8AA);  // 005AB8A5 call 0x0011DB70
    if (c.eax == c.edi) {  // 005AB8AC jnz 0x005AB8C3
        c.eax = c.esp + 0x18u;  // 005AB8AE lea eax, [esp+0x18]
        Push(c, c.eax);  // 005AB8B2 push eax
        Push(c, 0x3B894Cu);  // 005AB8B3 push 0x3B894C
        c.ecx = c.esi;  // 005AB8B8 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005AB8BA mov [esp+0x20], edi
        CallAt(c, 0x00458E10, 0x005AB8C3);  // 005AB8BE call 0x00458E10
    }
    c.ecx = R32(c.esp + 0x20u);  // 005AB8C3 mov ecx, [esp+0x20]
    c.ebp = R32(c.eax);  // 005AB8C7 mov ebp, [eax]
    Push(c, c.ecx);  // 005AB8C9 push ecx
    CallAt(c, 0x0011DB20, 0x005AB8CF);  // 005AB8CA call 0x0011DB20
    c.esi = c.eax;  // 005AB8CF mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AB8D1 add esp, 0x04
    if (c.esi == c.edi) {  // 005AB8D6 jnz 0x005AB8DD
        c.esi = 0x922E94u;  // 005AB8D8 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005AB8DD push 0xC51BB6D1
    c.ecx = c.esi;  // 005AB8E2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB8E9);  // 005AB8E4 call 0x0011DB70
    if (c.eax == c.edi) {  // 005AB8EB jnz 0x005AB8FF
        c.eax = R32(0x922EC0u);  // 005AB8ED mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AB8F2 push eax
        Push(c, 0xC51BB6D1u);  // 005AB8F3 push 0xC51BB6D1
        c.ecx = c.esi;  // 005AB8F8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AB8FF);  // 005AB8FA call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 005AB8FF mov edx, [esp+0x10]
    Push(c, c.edx);  // 005AB903 push edx
    W32(c.eax, c.edi);  // 005AB904 mov [eax], edi
    CallAt(c, 0x0011DB20, 0x005AB90B);  // 005AB906 call 0x0011DB20
    c.esi = c.eax;  // 005AB90B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AB90D add esp, 0x04
    if (c.esi == c.edi) {  // 005AB912 jnz 0x005AB919
        c.esi = 0x922E94u;  // 005AB914 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005AB919 push 0xC51BB6D1
    c.ecx = c.esi;  // 005AB91E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB925);  // 005AB920 call 0x0011DB70
    if (c.eax == c.edi) {  // 005AB927 jnz 0x005AB93B
        c.eax = R32(0x922EC0u);  // 005AB929 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AB92E push eax
        Push(c, 0xC51BB6D1u);  // 005AB92F push 0xC51BB6D1
        c.ecx = c.esi;  // 005AB934 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AB93B);  // 005AB936 call 0x0011EA10
    }
    W32(c.eax, 0x1u);  // 005AB93B mov dword ptr [eax], 0x01
    c.eax = R32(c.esp + 0x14u);  // 005AB941 mov eax, [esp+0x14]
    Push(c, c.eax);  // 005AB945 push eax
    CallAt(c, 0x0011DB20, 0x005AB94B);  // 005AB946 call 0x0011DB20
    c.esi = c.eax;  // 005AB94B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AB94D add esp, 0x04
    if (c.esi == c.edi) {  // 005AB952 jnz 0x005AB959
        c.esi = 0x922E94u;  // 005AB954 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005AB959 push 0xC51BB6D1
    c.ecx = c.esi;  // 005AB95E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB965);  // 005AB960 call 0x0011DB70
    if (c.eax == c.edi) {  // 005AB967 jnz 0x005AB97B
        c.eax = R32(0x922EC0u);  // 005AB969 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AB96E push eax
        Push(c, 0xC51BB6D1u);  // 005AB96F push 0xC51BB6D1
        c.ecx = c.esi;  // 005AB974 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AB97B);  // 005AB976 call 0x0011EA10
    }
    Push(c, c.ebp);  // 005AB97B push ebp
    W32(c.eax, 0x2u);  // 005AB97C mov dword ptr [eax], 0x02
    CallAt(c, 0x0011DB20, 0x005AB987);  // 005AB982 call 0x0011DB20
    c.esi = c.eax;  // 005AB987 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AB989 add esp, 0x04
    if (c.esi == c.edi) {  // 005AB98E jnz 0x005AB995
        c.esi = 0x922E94u;  // 005AB990 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005AB995 push 0xC51BB6D1
    c.ecx = c.esi;  // 005AB99A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB9A1);  // 005AB99C call 0x0011DB70
    if (c.eax == c.edi) {  // 005AB9A3 jnz 0x005AB9B7
        c.eax = R32(0x922EC0u);  // 005AB9A5 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AB9AA push eax
        Push(c, 0xC51BB6D1u);  // 005AB9AB push 0xC51BB6D1
        c.ecx = c.esi;  // 005AB9B0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AB9B7);  // 005AB9B2 call 0x0011EA10
    }
    Push(c, c.ebx);  // 005AB9B7 push ebx
    W32(c.eax, 0x3u);  // 005AB9B8 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011DB20, 0x005AB9C3);  // 005AB9BE call 0x0011DB20
    c.esi = c.eax;  // 005AB9C3 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AB9C5 add esp, 0x04
    if (c.esi == c.edi) {  // 005AB9CA jnz 0x005AB9D1
        c.esi = 0x922E94u;  // 005AB9CC mov esi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 005AB9D1 push 0x7827B39E
    c.ecx = c.esi;  // 005AB9D6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB9DD);  // 005AB9D8 call 0x0011DB70
    if (c.eax == c.edi) {  // 005AB9DF jnz 0x005AB9FC
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005AB9E1 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 005AB9E7 mov byte ptr [esp+0x18], cl
        c.edx = R32(c.esp + 0x18u);  // 005AB9EB mov edx, [esp+0x18]
        Push(c, c.edx);  // 005AB9EF push edx
        Push(c, 0x7827B39Eu);  // 005AB9F0 push 0x7827B39E
        c.ecx = c.esi;  // 005AB9F5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AB9FC);  // 005AB9F7 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x1u) {  // 005AB9FF jnz 0x005ABB28
        Push(c, c.ebx);  // 005ABA05 push ebx
        CallAt(c, 0x0011DB20, 0x005ABA0B);  // 005ABA06 call 0x0011DB20
        c.esi = c.eax;  // 005ABA0B mov esi, eax
        c.esp = c.esp + 0x4u;  // 005ABA0D add esp, 0x04
        if (c.esi == c.edi) {  // 005ABA12 jnz 0x005ABA19
            c.esi = 0x922E94u;  // 005ABA14 mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 005ABA19 push 0x36B205
        c.ecx = c.esi;  // 005ABA1E mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005ABA25);  // 005ABA20 call 0x0011DB70
        if (c.eax == c.edi) {  // 005ABA27 jnz 0x005ABA3E
            c.eax = c.esp + 0x18u;  // 005ABA29 lea eax, [esp+0x18]
            Push(c, c.eax);  // 005ABA2D push eax
            Push(c, 0x36B205u);  // 005ABA2E push 0x36B205
            c.ecx = c.esi;  // 005ABA33 mov ecx, esi
            W32(c.esp + 0x20u, c.edi);  // 005ABA35 mov [esp+0x20], edi
            CallAt(c, 0x00458E10, 0x005ABA3E);  // 005ABA39 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 005ABA3E mov edx, [eax]
        Push(c, c.ecx);  // 005ABA40 push ecx
        c.ecx = c.esp;  // 005ABA41 mov ecx, esp
        W32(c.ecx, c.edx);  // 005ABA43 mov [ecx], edx
        CallAt(c, 0x0056A930, 0x005ABA4A);  // 005ABA45 call 0x0056A930
        Push(c, c.ebx);  // 005ABA4A push ebx
        W8(c.eax, uint8_t(0x1u));  // 005ABA4B mov byte ptr [eax], 0x01
        CallAt(c, 0x0011DB20, 0x005ABA53);  // 005ABA4E call 0x0011DB20
        c.esi = c.eax;  // 005ABA53 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005ABA55 add esp, 0x08
        if (c.esi == c.edi) {  // 005ABA5A jnz 0x005ABA61
            c.esi = 0x922E94u;  // 005ABA5C mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 005ABA61 push 0x6FA29A7
        c.ecx = c.esi;  // 005ABA66 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005ABA6D);  // 005ABA68 call 0x0011DB70
        if (c.eax == c.edi) {  // 005ABA6F jnz 0x005ABA86
            c.eax = c.esp + 0x18u;  // 005ABA71 lea eax, [esp+0x18]
            Push(c, c.eax);  // 005ABA75 push eax
            Push(c, 0x6FA29A7u);  // 005ABA76 push 0x6FA29A7
            c.ecx = c.esi;  // 005ABA7B mov ecx, esi
            W32(c.esp + 0x20u, c.edi);  // 005ABA7D mov [esp+0x20], edi
            CallAt(c, 0x00458E10, 0x005ABA86);  // 005ABA81 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 005ABA86 mov edx, [eax]
        Push(c, c.ecx);  // 005ABA88 push ecx
        c.ecx = c.esp;  // 005ABA89 mov ecx, esp
        W32(c.ecx, c.edx);  // 005ABA8B mov [ecx], edx
        CallAt(c, 0x0056A930, 0x005ABA92);  // 005ABA8D call 0x0056A930
        Push(c, c.ebx);  // 005ABA92 push ebx
        W8(c.eax, uint8_t(0x1u));  // 005ABA93 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011DB20, 0x005ABA9B);  // 005ABA96 call 0x0011DB20
        c.esi = c.eax;  // 005ABA9B mov esi, eax
        c.esp = c.esp + 0x8u;  // 005ABA9D add esp, 0x08
        if (c.esi == c.edi) {  // 005ABAA2 jnz 0x005ABAA9
            c.esi = 0x922E94u;  // 005ABAA4 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 005ABAA9 push 0x71A29A7
        c.ecx = c.esi;  // 005ABAAE mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005ABAB5);  // 005ABAB0 call 0x0011DB70
        if (c.eax == c.edi) {  // 005ABAB7 jnz 0x005ABACE
            c.eax = c.esp + 0x18u;  // 005ABAB9 lea eax, [esp+0x18]
            Push(c, c.eax);  // 005ABABD push eax
            Push(c, 0x71A29A7u);  // 005ABABE push 0x71A29A7
            c.ecx = c.esi;  // 005ABAC3 mov ecx, esi
            W32(c.esp + 0x20u, c.edi);  // 005ABAC5 mov [esp+0x20], edi
            CallAt(c, 0x00458E10, 0x005ABACE);  // 005ABAC9 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 005ABACE mov edx, [eax]
        Push(c, c.ecx);  // 005ABAD0 push ecx
        c.ecx = c.esp;  // 005ABAD1 mov ecx, esp
        W32(c.ecx, c.edx);  // 005ABAD3 mov [ecx], edx
        CallAt(c, 0x0056A930, 0x005ABADA);  // 005ABAD5 call 0x0056A930
        Push(c, c.ebx);  // 005ABADA push ebx
        W8(c.eax, uint8_t(0x1u));  // 005ABADB mov byte ptr [eax], 0x01
        CallAt(c, 0x0011DB20, 0x005ABAE3);  // 005ABADE call 0x0011DB20
        c.esi = c.eax;  // 005ABAE3 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005ABAE5 add esp, 0x08
        if (c.esi == c.edi) {  // 005ABAEA jnz 0x005ABAF1
            c.esi = 0x922E94u;  // 005ABAEC mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 005ABAF1 push 0x3B894C
        c.ecx = c.esi;  // 005ABAF6 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005ABAFD);  // 005ABAF8 call 0x0011DB70
        if (c.eax == c.edi) {  // 005ABAFF jnz 0x005ABB16
            c.eax = c.esp + 0x18u;  // 005ABB01 lea eax, [esp+0x18]
            Push(c, c.eax);  // 005ABB05 push eax
            Push(c, 0x3B894Cu);  // 005ABB06 push 0x3B894C
            c.ecx = c.esi;  // 005ABB0B mov ecx, esi
            W32(c.esp + 0x20u, c.edi);  // 005ABB0D mov [esp+0x20], edi
            CallAt(c, 0x00458E10, 0x005ABB16);  // 005ABB11 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 005ABB16 mov edx, [eax]
        Push(c, c.ecx);  // 005ABB18 push ecx
        c.ecx = c.esp;  // 005ABB19 mov ecx, esp
        W32(c.ecx, c.edx);  // 005ABB1B mov [ecx], edx
        CallAt(c, 0x0056A930, 0x005ABB22);  // 005ABB1D call 0x0056A930
        c.esp = c.esp + 0x4u;  // 005ABB22 add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 005ABB25 mov byte ptr [eax], 0x01
    }
    Push(c, c.ecx);  // 005ABB28 push ecx
    c.eax = c.esp;  // 005ABB29 mov eax, esp
    Push(c, 0x573B70u);  // 005ABB2B push 0x573B70
    Push(c, c.edi);  // 005ABB30 push edi
    Push(c, c.edi);  // 005ABB31 push edi
    Push(c, c.edi);  // 005ABB32 push edi
    Push(c, c.edi);  // 005ABB33 push edi
    W32(c.eax, c.ebx);  // 005ABB34 mov [eax], ebx
    CallAt(c, 0x0011A910, 0x005ABB3B);  // 005ABB36 call 0x0011A910
    c.ecx = R32(c.esp + 0x38u);  // 005ABB3B mov ecx, [esp+0x38]
    c.esp = c.esp + 0x14u;  // 005ABB3F add esp, 0x14
    c.eax = c.esp;  // 005ABB42 mov eax, esp
    Push(c, 0x5A92A0u);  // 005ABB44 push 0x5A92A0
    Push(c, c.edi);  // 005ABB49 push edi
    Push(c, c.edi);  // 005ABB4A push edi
    Push(c, c.edi);  // 005ABB4B push edi
    Push(c, c.edi);  // 005ABB4C push edi
    W32(c.eax, c.ecx);  // 005ABB4D mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005ABB54);  // 005ABB4F call 0x0011A910
    c.edx = R32(c.esp + 0x28u);  // 005ABB54 mov edx, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 005ABB58 add esp, 0x14
    c.eax = c.esp;  // 005ABB5B mov eax, esp
    Push(c, 0x5A92A0u);  // 005ABB5D push 0x5A92A0
    Push(c, c.edi);  // 005ABB62 push edi
    Push(c, c.edi);  // 005ABB63 push edi
    Push(c, c.edi);  // 005ABB64 push edi
    Push(c, c.edi);  // 005ABB65 push edi
    W32(c.eax, c.edx);  // 005ABB66 mov [eax], edx
    CallAt(c, 0x0011A910, 0x005ABB6D);  // 005ABB68 call 0x0011A910
    c.ecx = R32(c.esp + 0x2Cu);  // 005ABB6D mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 005ABB71 add esp, 0x14
    c.eax = c.esp;  // 005ABB74 mov eax, esp
    Push(c, 0x5A92A0u);  // 005ABB76 push 0x5A92A0
    Push(c, c.edi);  // 005ABB7B push edi
    Push(c, c.edi);  // 005ABB7C push edi
    Push(c, c.edi);  // 005ABB7D push edi
    Push(c, c.edi);  // 005ABB7E push edi
    W32(c.eax, c.ecx);  // 005ABB7F mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005ABB86);  // 005ABB81 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005ABB86 add esp, 0x14
    c.eax = c.esp;  // 005ABB89 mov eax, esp
    Push(c, 0x5A92A0u);  // 005ABB8B push 0x5A92A0
    Push(c, c.edi);  // 005ABB90 push edi
    Push(c, c.edi);  // 005ABB91 push edi
    Push(c, c.edi);  // 005ABB92 push edi
    Push(c, c.edi);  // 005ABB93 push edi
    W32(c.eax, c.ebp);  // 005ABB94 mov [eax], ebp
    CallAt(c, 0x0011A910, 0x005ABB9B);  // 005ABB96 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005ABB9B add esp, 0x18
    c.edi = Pop(c);  // 005ABB9E pop edi
    c.esi = Pop(c);  // 005ABB9F pop esi
    c.ebp = Pop(c);  // 005ABBA0 pop ebp
    c.ebx = Pop(c);  // 005ABBA1 pop ebx
    c.esp = c.esp + 0xCu;  // 005ABBA2 add esp, 0x0C
    return Ret(c);  // 005ABBA5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0056FFA0) { decomp::BroLvl_liberator_SetEntityKeyFields(ctx); }
DECOMP_FUNC(00582670) { decomp::BroLvl_liberator_SetupNavalTargets(ctx); }
DECOMP_FUNC(00592720) { decomp::BroLvl_liberator_FighterExplode(ctx); }
DECOMP_FUNC(005AA0F0) { decomp::BroLvl_liberator_ConvoyStart(ctx); }
DECOMP_FUNC(005AB7C0) { decomp::BroLvl_liberator_SetEntityKeyTable(ctx); }
