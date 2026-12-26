// script / LIBEATOR mission section, agent 2 round 43: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_libeator_WaitTill_003768B8_IsDefined_LIBEATOR (00573B70): calls Scr_WaitTill, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's GScr_Delete, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's GScr_Delete, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's GScr_Delete, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's GScr_Delete, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's GScr_Delete (2 times)
void BroLvl_libeator_WaitTill_003768B8_IsDefined_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 00573B70 push ecx
    Push(c, c.ebx);  // 00573B71 push ebx
    Push(c, c.esi);  // 00573B72 push esi
    Push(c, c.edi);  // 00573B73 push edi
    c.edi = R32(c.esp + 0x14u);  // 00573B74 mov edi, [esp+0x14]
    c.eax = 0x1E6136C8u;  // 00573B78 mov eax, 0x1E6136C8
    Push(c, c.eax);  // 00573B7D push eax
    Push(c, c.ecx);  // 00573B7E push ecx
    c.eax = c.esp;  // 00573B7F mov eax, esp
    W32(c.eax, c.edi);  // 00573B81 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00573B88);  // 00573B83 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00573B88 add esp, 0x04
    c.eax = c.esp;  // 00573B8B mov eax, esp
    c.esi = c.esp + 0x18u;  // 00573B8D lea esi, [esp+0x18]
    W32(c.eax, c.edi);  // 00573B91 mov [eax], edi
    CallAt(c, 0x0056AE40, 0x00573B98);  // 00573B93 call 0x0056AE40
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00573B98 mov al, byte ptr [eax]
    c.ebx = 0u;  // 00573B9A xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00573B9C add esp, 0x04
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 00573BA1 jz 0x00573BE5
        Push(c, c.edi);  // 00573BA3 push edi
        CallAt(c, 0x0011DB20, 0x00573BA9);  // 00573BA4 call 0x0011DB20
        c.esi = c.eax;  // 00573BA9 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00573BAB add esp, 0x04
        if (c.esi == c.ebx) {  // 00573BB0 jnz 0x00573BB7
            c.esi = 0x922E94u;  // 00573BB2 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00573BB7 push 0x3768B8
        c.ecx = c.esi;  // 00573BBC mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00573BC3);  // 00573BBE call 0x0011DB70
        if (c.eax == c.ebx) {  // 00573BC5 jnz 0x00573BD9
            c.eax = R32(0x922EC0u);  // 00573BC7 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00573BCC push eax
            Push(c, 0x3768B8u);  // 00573BCD push 0x3768B8
            c.ecx = c.esi;  // 00573BD2 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00573BD9);  // 00573BD4 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00573BD9 mov eax, [eax]
        Push(c, c.eax);  // 00573BDB push eax
        CallAt(c, R32(0x9221F4u), 0x00573BE2);  // 00573BDC call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00573BE2 add esp, 0x04
    }
    Push(c, c.edi);  // 00573BE5 push edi
    CallAt(c, 0x0011DB20, 0x00573BEB);  // 00573BE6 call 0x0011DB20
    c.esi = c.eax;  // 00573BEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00573BED add esp, 0x04
    if (c.esi == c.ebx) {  // 00573BF2 jnz 0x00573BF9
        c.esi = 0x922E94u;  // 00573BF4 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 00573BF9 push 0x36B205
    c.ecx = c.esi;  // 00573BFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00573C05);  // 00573C00 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00573C07 jnz 0x00573C1E
        c.eax = c.esp + 0xCu;  // 00573C09 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00573C0D push eax
        Push(c, 0x36B205u);  // 00573C0E push 0x36B205
        c.ecx = c.esi;  // 00573C13 mov ecx, esi
        W32(c.esp + 0x14u, c.ebx);  // 00573C15 mov [esp+0x14], ebx
        CallAt(c, 0x00458E10, 0x00573C1E);  // 00573C19 call 0x00458E10
    }
    c.edx = R32(c.eax);  // 00573C1E mov edx, [eax]
    Push(c, c.ecx);  // 00573C20 push ecx
    c.ecx = c.esp;  // 00573C21 mov ecx, esp
    c.esi = c.esp + 0x18u;  // 00573C23 lea esi, [esp+0x18]
    W32(c.ecx, c.edx);  // 00573C27 mov [ecx], edx
    CallAt(c, 0x0056AE40, 0x00573C2E);  // 00573C29 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00573C2E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00573C30 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00573C35 jz 0x00573CB4
        Push(c, c.edi);  // 00573C37 push edi
        CallAt(c, 0x0011DB20, 0x00573C3D);  // 00573C38 call 0x0011DB20
        c.esi = c.eax;  // 00573C3D mov esi, eax
        c.esp = c.esp + 0x4u;  // 00573C3F add esp, 0x04
        if (c.esi == c.ebx) {  // 00573C44 jnz 0x00573C4B
            c.esi = 0x922E94u;  // 00573C46 mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 00573C4B push 0x36B205
        c.ecx = c.esi;  // 00573C50 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00573C57);  // 00573C52 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00573C59 jnz 0x00573C70
            c.eax = c.esp + 0x14u;  // 00573C5B lea eax, [esp+0x14]
            Push(c, c.eax);  // 00573C5F push eax
            Push(c, 0x36B205u);  // 00573C60 push 0x36B205
            c.ecx = c.esi;  // 00573C65 mov ecx, esi
            W32(c.esp + 0x1Cu, c.ebx);  // 00573C67 mov [esp+0x1C], ebx
            CallAt(c, 0x00458E10, 0x00573C70);  // 00573C6B call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00573C70 mov eax, [eax]
        Push(c, c.eax);  // 00573C72 push eax
        CallAt(c, 0x0011DB20, 0x00573C78);  // 00573C73 call 0x0011DB20
        c.esi = c.eax;  // 00573C78 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00573C7A add esp, 0x04
        if (c.esi == c.ebx) {  // 00573C7F jnz 0x00573C86
            c.esi = 0x922E94u;  // 00573C81 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00573C86 push 0x3768B8
        c.ecx = c.esi;  // 00573C8B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00573C92);  // 00573C8D call 0x0011DB70
        if (c.eax == c.ebx) {  // 00573C94 jnz 0x00573CA8
            c.eax = R32(0x922EC0u);  // 00573C96 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00573C9B push eax
            Push(c, 0x3768B8u);  // 00573C9C push 0x3768B8
            c.ecx = c.esi;  // 00573CA1 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00573CA8);  // 00573CA3 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00573CA8 mov eax, [eax]
        Push(c, c.eax);  // 00573CAA push eax
        CallAt(c, R32(0x9221F4u), 0x00573CB1);  // 00573CAB call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00573CB1 add esp, 0x04
    }
    Push(c, c.edi);  // 00573CB4 push edi
    CallAt(c, 0x0011DB20, 0x00573CBA);  // 00573CB5 call 0x0011DB20
    c.esi = c.eax;  // 00573CBA mov esi, eax
    c.esp = c.esp + 0x4u;  // 00573CBC add esp, 0x04
    if (c.esi == c.ebx) {  // 00573CC1 jnz 0x00573CC8
        c.esi = 0x922E94u;  // 00573CC3 mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 00573CC8 push 0x6FA29A7
    c.ecx = c.esi;  // 00573CCD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00573CD4);  // 00573CCF call 0x0011DB70
    if (c.eax == c.ebx) {  // 00573CD6 jnz 0x00573CED
        c.ecx = c.esp + 0xCu;  // 00573CD8 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00573CDC push ecx
        Push(c, 0x6FA29A7u);  // 00573CDD push 0x6FA29A7
        c.ecx = c.esi;  // 00573CE2 mov ecx, esi
        W32(c.esp + 0x14u, c.ebx);  // 00573CE4 mov [esp+0x14], ebx
        CallAt(c, 0x00458E10, 0x00573CED);  // 00573CE8 call 0x00458E10
    }
    c.edx = R32(c.eax);  // 00573CED mov edx, [eax]
    Push(c, c.ecx);  // 00573CEF push ecx
    c.ecx = c.esp;  // 00573CF0 mov ecx, esp
    c.esi = c.esp + 0x18u;  // 00573CF2 lea esi, [esp+0x18]
    W32(c.ecx, c.edx);  // 00573CF6 mov [ecx], edx
    CallAt(c, 0x0056AE40, 0x00573CFD);  // 00573CF8 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00573CFD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00573CFF add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00573D04 jz 0x00573D83
        Push(c, c.edi);  // 00573D06 push edi
        CallAt(c, 0x0011DB20, 0x00573D0C);  // 00573D07 call 0x0011DB20
        c.esi = c.eax;  // 00573D0C mov esi, eax
        c.esp = c.esp + 0x4u;  // 00573D0E add esp, 0x04
        if (c.esi == c.ebx) {  // 00573D13 jnz 0x00573D1A
            c.esi = 0x922E94u;  // 00573D15 mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 00573D1A push 0x6FA29A7
        c.ecx = c.esi;  // 00573D1F mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00573D26);  // 00573D21 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00573D28 jnz 0x00573D3F
            c.eax = c.esp + 0x14u;  // 00573D2A lea eax, [esp+0x14]
            Push(c, c.eax);  // 00573D2E push eax
            Push(c, 0x6FA29A7u);  // 00573D2F push 0x6FA29A7
            c.ecx = c.esi;  // 00573D34 mov ecx, esi
            W32(c.esp + 0x1Cu, c.ebx);  // 00573D36 mov [esp+0x1C], ebx
            CallAt(c, 0x00458E10, 0x00573D3F);  // 00573D3A call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00573D3F mov eax, [eax]
        Push(c, c.eax);  // 00573D41 push eax
        CallAt(c, 0x0011DB20, 0x00573D47);  // 00573D42 call 0x0011DB20
        c.esi = c.eax;  // 00573D47 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00573D49 add esp, 0x04
        if (c.esi == c.ebx) {  // 00573D4E jnz 0x00573D55
            c.esi = 0x922E94u;  // 00573D50 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00573D55 push 0x3768B8
        c.ecx = c.esi;  // 00573D5A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00573D61);  // 00573D5C call 0x0011DB70
        if (c.eax == c.ebx) {  // 00573D63 jnz 0x00573D77
            c.eax = R32(0x922EC0u);  // 00573D65 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00573D6A push eax
            Push(c, 0x3768B8u);  // 00573D6B push 0x3768B8
            c.ecx = c.esi;  // 00573D70 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00573D77);  // 00573D72 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00573D77 mov eax, [eax]
        Push(c, c.eax);  // 00573D79 push eax
        CallAt(c, R32(0x9221F4u), 0x00573D80);  // 00573D7A call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00573D80 add esp, 0x04
    }
    Push(c, c.edi);  // 00573D83 push edi
    CallAt(c, 0x0011DB20, 0x00573D89);  // 00573D84 call 0x0011DB20
    c.esi = c.eax;  // 00573D89 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00573D8B add esp, 0x04
    if (c.esi == c.ebx) {  // 00573D90 jnz 0x00573D97
        c.esi = 0x922E94u;  // 00573D92 mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 00573D97 push 0x71A29A7
    c.ecx = c.esi;  // 00573D9C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00573DA3);  // 00573D9E call 0x0011DB70
    if (c.eax == c.ebx) {  // 00573DA5 jnz 0x00573DBC
        c.ecx = c.esp + 0xCu;  // 00573DA7 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00573DAB push ecx
        Push(c, 0x71A29A7u);  // 00573DAC push 0x71A29A7
        c.ecx = c.esi;  // 00573DB1 mov ecx, esi
        W32(c.esp + 0x14u, c.ebx);  // 00573DB3 mov [esp+0x14], ebx
        CallAt(c, 0x00458E10, 0x00573DBC);  // 00573DB7 call 0x00458E10
    }
    c.edx = R32(c.eax);  // 00573DBC mov edx, [eax]
    Push(c, c.ecx);  // 00573DBE push ecx
    c.ecx = c.esp;  // 00573DBF mov ecx, esp
    c.esi = c.esp + 0x18u;  // 00573DC1 lea esi, [esp+0x18]
    W32(c.ecx, c.edx);  // 00573DC5 mov [ecx], edx
    CallAt(c, 0x0056AE40, 0x00573DCC);  // 00573DC7 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00573DCC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00573DCE add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00573DD3 jz 0x00573E52
        Push(c, c.edi);  // 00573DD5 push edi
        CallAt(c, 0x0011DB20, 0x00573DDB);  // 00573DD6 call 0x0011DB20
        c.esi = c.eax;  // 00573DDB mov esi, eax
        c.esp = c.esp + 0x4u;  // 00573DDD add esp, 0x04
        if (c.esi == c.ebx) {  // 00573DE2 jnz 0x00573DE9
            c.esi = 0x922E94u;  // 00573DE4 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 00573DE9 push 0x71A29A7
        c.ecx = c.esi;  // 00573DEE mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00573DF5);  // 00573DF0 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00573DF7 jnz 0x00573E0E
            c.eax = c.esp + 0x14u;  // 00573DF9 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00573DFD push eax
            Push(c, 0x71A29A7u);  // 00573DFE push 0x71A29A7
            c.ecx = c.esi;  // 00573E03 mov ecx, esi
            W32(c.esp + 0x1Cu, c.ebx);  // 00573E05 mov [esp+0x1C], ebx
            CallAt(c, 0x00458E10, 0x00573E0E);  // 00573E09 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00573E0E mov eax, [eax]
        Push(c, c.eax);  // 00573E10 push eax
        CallAt(c, 0x0011DB20, 0x00573E16);  // 00573E11 call 0x0011DB20
        c.esi = c.eax;  // 00573E16 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00573E18 add esp, 0x04
        if (c.esi == c.ebx) {  // 00573E1D jnz 0x00573E24
            c.esi = 0x922E94u;  // 00573E1F mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00573E24 push 0x3768B8
        c.ecx = c.esi;  // 00573E29 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00573E30);  // 00573E2B call 0x0011DB70
        if (c.eax == c.ebx) {  // 00573E32 jnz 0x00573E46
            c.eax = R32(0x922EC0u);  // 00573E34 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00573E39 push eax
            Push(c, 0x3768B8u);  // 00573E3A push 0x3768B8
            c.ecx = c.esi;  // 00573E3F mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00573E46);  // 00573E41 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00573E46 mov eax, [eax]
        Push(c, c.eax);  // 00573E48 push eax
        CallAt(c, R32(0x9221F4u), 0x00573E4F);  // 00573E49 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00573E4F add esp, 0x04
    }
    Push(c, c.edi);  // 00573E52 push edi
    CallAt(c, 0x0011DB20, 0x00573E58);  // 00573E53 call 0x0011DB20
    c.esi = c.eax;  // 00573E58 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00573E5A add esp, 0x04
    if (c.esi == c.ebx) {  // 00573E5F jnz 0x00573E66
        c.esi = 0x922E94u;  // 00573E61 mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 00573E66 push 0x3B894C
    c.ecx = c.esi;  // 00573E6B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00573E72);  // 00573E6D call 0x0011DB70
    if (c.eax == c.ebx) {  // 00573E74 jnz 0x00573E8B
        c.ecx = c.esp + 0xCu;  // 00573E76 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00573E7A push ecx
        Push(c, 0x3B894Cu);  // 00573E7B push 0x3B894C
        c.ecx = c.esi;  // 00573E80 mov ecx, esi
        W32(c.esp + 0x14u, c.ebx);  // 00573E82 mov [esp+0x14], ebx
        CallAt(c, 0x00458E10, 0x00573E8B);  // 00573E86 call 0x00458E10
    }
    c.edx = R32(c.eax);  // 00573E8B mov edx, [eax]
    Push(c, c.ecx);  // 00573E8D push ecx
    c.ecx = c.esp;  // 00573E8E mov ecx, esp
    c.esi = c.esp + 0x18u;  // 00573E90 lea esi, [esp+0x18]
    W32(c.ecx, c.edx);  // 00573E94 mov [ecx], edx
    CallAt(c, 0x0056AE40, 0x00573E9B);  // 00573E96 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00573E9B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00573E9D add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00573EA2 jz 0x00573F21
        Push(c, c.edi);  // 00573EA4 push edi
        CallAt(c, 0x0011DB20, 0x00573EAA);  // 00573EA5 call 0x0011DB20
        c.esi = c.eax;  // 00573EAA mov esi, eax
        c.esp = c.esp + 0x4u;  // 00573EAC add esp, 0x04
        if (c.esi == c.ebx) {  // 00573EB1 jnz 0x00573EB8
            c.esi = 0x922E94u;  // 00573EB3 mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 00573EB8 push 0x3B894C
        c.ecx = c.esi;  // 00573EBD mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00573EC4);  // 00573EBF call 0x0011DB70
        if (c.eax == c.ebx) {  // 00573EC6 jnz 0x00573EDD
            c.eax = c.esp + 0x14u;  // 00573EC8 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00573ECC push eax
            Push(c, 0x3B894Cu);  // 00573ECD push 0x3B894C
            c.ecx = c.esi;  // 00573ED2 mov ecx, esi
            W32(c.esp + 0x1Cu, c.ebx);  // 00573ED4 mov [esp+0x1C], ebx
            CallAt(c, 0x00458E10, 0x00573EDD);  // 00573ED8 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00573EDD mov eax, [eax]
        Push(c, c.eax);  // 00573EDF push eax
        CallAt(c, 0x0011DB20, 0x00573EE5);  // 00573EE0 call 0x0011DB20
        c.esi = c.eax;  // 00573EE5 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00573EE7 add esp, 0x04
        if (c.esi == c.ebx) {  // 00573EEC jnz 0x00573EF3
            c.esi = 0x922E94u;  // 00573EEE mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00573EF3 push 0x3768B8
        c.ecx = c.esi;  // 00573EF8 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00573EFF);  // 00573EFA call 0x0011DB70
        if (c.eax == c.ebx) {  // 00573F01 jnz 0x00573F15
            c.eax = R32(0x922EC0u);  // 00573F03 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00573F08 push eax
            Push(c, 0x3768B8u);  // 00573F09 push 0x3768B8
            c.ecx = c.esi;  // 00573F0E mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00573F15);  // 00573F10 call 0x0011EA10
        }
        c.ecx = R32(c.eax);  // 00573F15 mov ecx, [eax]
        Push(c, c.ecx);  // 00573F17 push ecx
        CallAt(c, R32(0x9221F4u), 0x00573F1E);  // 00573F18 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00573F1E add esp, 0x04
    }
    Push(c, c.edi);  // 00573F21 push edi
    CallAt(c, 0x0011DB20, 0x00573F27);  // 00573F22 call 0x0011DB20
    c.esi = c.eax;  // 00573F27 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00573F29 add esp, 0x04
    if (c.esi == c.ebx) {  // 00573F2E jnz 0x00573F35
        c.esi = 0x922E94u;  // 00573F30 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 00573F35 push 0x36B205
    c.ecx = c.esi;  // 00573F3A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00573F41);  // 00573F3C call 0x0011DB70
    if (c.eax == c.ebx) {  // 00573F43 jnz 0x00573F5A
        c.edx = c.esp + 0x14u;  // 00573F45 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00573F49 push edx
        Push(c, 0x36B205u);  // 00573F4A push 0x36B205
        c.ecx = c.esi;  // 00573F4F mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 00573F51 mov [esp+0x1C], ebx
        CallAt(c, 0x00458E10, 0x00573F5A);  // 00573F55 call 0x00458E10
    }
    c.eax = R32(c.eax);  // 00573F5A mov eax, [eax]
    Push(c, c.eax);  // 00573F5C push eax
    CallAt(c, R32(0x922540u), 0x00573F63);  // 00573F5D call [0x00922540]
    Push(c, c.edi);  // 00573F63 push edi
    CallAt(c, 0x0011DB20, 0x00573F69);  // 00573F64 call 0x0011DB20
    c.esi = c.eax;  // 00573F69 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00573F6B add esp, 0x08
    if (c.esi == c.ebx) {  // 00573F70 jnz 0x00573F77
        c.esi = 0x922E94u;  // 00573F72 mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 00573F77 push 0x6FA29A7
    c.ecx = c.esi;  // 00573F7C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00573F83);  // 00573F7E call 0x0011DB70
    if (c.eax == c.ebx) {  // 00573F85 jnz 0x00573F9C
        c.ecx = c.esp + 0x14u;  // 00573F87 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00573F8B push ecx
        Push(c, 0x6FA29A7u);  // 00573F8C push 0x6FA29A7
        c.ecx = c.esi;  // 00573F91 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 00573F93 mov [esp+0x1C], ebx
        CallAt(c, 0x00458E10, 0x00573F9C);  // 00573F97 call 0x00458E10
    }
    c.edx = R32(c.eax);  // 00573F9C mov edx, [eax]
    Push(c, c.edx);  // 00573F9E push edx
    CallAt(c, R32(0x922540u), 0x00573FA5);  // 00573F9F call [0x00922540]
    Push(c, c.edi);  // 00573FA5 push edi
    CallAt(c, 0x0011DB20, 0x00573FAB);  // 00573FA6 call 0x0011DB20
    c.esi = c.eax;  // 00573FAB mov esi, eax
    c.esp = c.esp + 0x8u;  // 00573FAD add esp, 0x08
    if (c.esi == c.ebx) {  // 00573FB2 jnz 0x00573FB9
        c.esi = 0x922E94u;  // 00573FB4 mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 00573FB9 push 0x71A29A7
    c.ecx = c.esi;  // 00573FBE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00573FC5);  // 00573FC0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00573FC7 jnz 0x00573FDE
        c.eax = c.esp + 0x14u;  // 00573FC9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00573FCD push eax
        Push(c, 0x71A29A7u);  // 00573FCE push 0x71A29A7
        c.ecx = c.esi;  // 00573FD3 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 00573FD5 mov [esp+0x1C], ebx
        CallAt(c, 0x00458E10, 0x00573FDE);  // 00573FD9 call 0x00458E10
    }
    c.ecx = R32(c.eax);  // 00573FDE mov ecx, [eax]
    Push(c, c.ecx);  // 00573FE0 push ecx
    CallAt(c, R32(0x922540u), 0x00573FE7);  // 00573FE1 call [0x00922540]
    Push(c, c.edi);  // 00573FE7 push edi
    CallAt(c, 0x0011DB20, 0x00573FED);  // 00573FE8 call 0x0011DB20
    c.esi = c.eax;  // 00573FED mov esi, eax
    c.esp = c.esp + 0x8u;  // 00573FEF add esp, 0x08
    if (c.esi == c.ebx) {  // 00573FF4 jnz 0x00573FFB
        c.esi = 0x922E94u;  // 00573FF6 mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 00573FFB push 0x3B894C
    c.ecx = c.esi;  // 00574000 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00574007);  // 00574002 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00574009 jnz 0x00574020
        c.edx = c.esp + 0x14u;  // 0057400B lea edx, [esp+0x14]
        Push(c, c.edx);  // 0057400F push edx
        Push(c, 0x3B894Cu);  // 00574010 push 0x3B894C
        c.ecx = c.esi;  // 00574015 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 00574017 mov [esp+0x1C], ebx
        CallAt(c, 0x00458E10, 0x00574020);  // 0057401B call 0x00458E10
    }
    c.eax = R32(c.eax);  // 00574020 mov eax, [eax]
    Push(c, c.eax);  // 00574022 push eax
    CallAt(c, R32(0x922540u), 0x00574029);  // 00574023 call [0x00922540]
    Push(c, c.edi);  // 00574029 push edi
    CallAt(c, 0x0011DB20, 0x0057402F);  // 0057402A call 0x0011DB20
    c.esi = c.eax;  // 0057402F mov esi, eax
    c.esp = c.esp + 0x8u;  // 00574031 add esp, 0x08
    if (c.esi == c.ebx) {  // 00574036 jnz 0x0057403D
        c.esi = 0x922E94u;  // 00574038 mov esi, 0x922E94
    }
    Push(c, 0xB4730057u);  // 0057403D push 0xB4730057
    c.ecx = c.esi;  // 00574042 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00574049);  // 00574044 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0057404B jnz 0x00574062
        c.ecx = c.esp + 0x14u;  // 0057404D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00574051 push ecx
        Push(c, 0xB4730057u);  // 00574052 push 0xB4730057
        c.ecx = c.esi;  // 00574057 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 00574059 mov [esp+0x1C], ebx
        CallAt(c, 0x00458E10, 0x00574062);  // 0057405D call 0x00458E10
    }
    c.edx = R32(c.eax);  // 00574062 mov edx, [eax]
    Push(c, c.edx);  // 00574064 push edx
    CallAt(c, R32(0x922540u), 0x0057406B);  // 00574065 call [0x00922540]
    Push(c, c.edi);  // 0057406B push edi
    CallAt(c, R32(0x922540u), 0x00574072);  // 0057406C call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00574072 add esp, 0x08
    c.edi = Pop(c);  // 00574075 pop edi
    c.esi = Pop(c);  // 00574076 pop esi
    c.ebx = Pop(c);  // 00574077 pop ebx
    c.ecx = Pop(c);  // 00574078 pop ecx
    return Ret(c);  // 00574079 ret
}

// BroLvl_libeator_RandomFloat_StartThreadFunctor1 (00578B80): calls the script interface's Scr_RandomFloat, Scr_StartThreadFunctor1, the script interface's ScrEnt_GetOrigin (3 times), the script interface's GScr_GetFrameTime, the script interface's Scr_RandomFloat (2 times), the script interface's ScrEnt_SetOrigin, Scr_WaitFrames; sets to 1 the byte +0x8A4 of an object it holds (the level object for a notify)
void BroLvl_libeator_RandomFloat_StartThreadFunctor1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x64u;  // 00578B80 sub esp, 0x64
    Push(c, c.ebp);  // 00578B83 push ebp
    Push(c, c.esi);  // 00578B84 push esi
    Push(c, c.edi);  // 00578B85 push edi
    Push(c, 0x3F800000u);  // 00578B86 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00578B91);  // 00578B8B call [0x00922230]
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00578B91 movss xmm0, dword ptr [0x007BD0C8]
    x87_push(c, double(F(0x83EB24u)));  // 00578B99 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00578B9F fxch st1
    c.esp = c.esp + 0x4u;  // 00578BA1 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00578BA4 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00578BA6 fstp st0
    if (!(da >= db)) {  // 00578BA8 jnb 0x00578BB2
        LoadSS(c, 0, R32(0x83F184u));  // 00578BAA movss xmm0, dword ptr [0x0083F184]
    }
    c.eax = R32(0x921E54u);  // 00578BB2 mov eax, [0x00921E54]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00578BB7 movss [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 00578BBD xorps xmm0, xmm0
    W32(c.eax + 0xD38u, c.xmm[0].u[0]);  // 00578BC0 movss [eax+0xD38], xmm0
    c.ecx = R32(0x921E54u);  // 00578BC8 mov ecx, [0x00921E54]
    Push(c, c.ecx);  // 00578BCE push ecx
    c.eax = c.esp;  // 00578BCF mov eax, esp
    Push(c, 0x5697A0u);  // 00578BD1 push 0x5697A0
    Push(c, 0x0u);  // 00578BD6 push 0x00
    W32(c.ecx + 0xB70u, c.xmm[0].u[0]);  // 00578BD8 movss [ecx+0xB70], xmm0
    c.edx = R32(0x921E54u);  // 00578BE0 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0x4u);  // 00578BE6 mov ecx, [edx+0x04]
    Push(c, 0x0u);  // 00578BE9 push 0x00
    Push(c, 0x0u);  // 00578BEB push 0x00
    Push(c, 0x0u);  // 00578BED push 0x00
    W32(c.eax, c.ecx);  // 00578BEF mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00578BF6);  // 00578BF1 call 0x0011A910
    c.eax = R32(0x921E54u);  // 00578BF6 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC41u)));  // 00578BFB mov cl, byte ptr [eax+0xC41]
    c.esp = c.esp + 0x18u;  // 00578C01 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) goto loc_00579238;  // 00578C06 jz 0x00579238
    c.esp = c.esp;  // 00578C0C lea esp, [esp]
loc_00578C10:
    c.edx = R32(c.eax + 0xA20u);  // 00578C10 mov edx, [eax+0xA20]
    Push(c, c.edx);  // 00578C16 push edx
    c.eax = c.esp + 0x50u;  // 00578C17 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00578C1B push eax
    CallAt(c, R32(0x922B20u), 0x00578C22);  // 00578C1C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00578C22 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00578C24 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00578C27 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 00578C2A mov [esp+0x30], ecx
    c.ecx = R32(0x921E54u);  // 00578C2E mov ecx, [0x00921E54]
    c.edi = uint32_t(sse_cvtt(F(c.esp + 0x30u)));  // 00578C34 cvttss2si edi, [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 00578C3A mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0xA20u);  // 00578C3E mov edx, [ecx+0xA20]
    W32(c.esp + 0x38u, c.eax);  // 00578C44 mov [esp+0x38], eax
    Push(c, c.edx);  // 00578C48 push edx
    c.eax = c.esp + 0x64u;  // 00578C49 lea eax, [esp+0x64]
    Push(c, c.eax);  // 00578C4D push eax
    CallAt(c, R32(0x922B20u), 0x00578C54);  // 00578C4E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00578C54 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00578C56 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00578C59 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 00578C5C mov [esp+0x44], ecx
    c.ecx = R32(0x921E54u);  // 00578C60 mov ecx, [0x00921E54]
    W32(c.esp + 0x48u, c.edx);  // 00578C66 mov [esp+0x48], edx
    c.edx = R32(c.ecx + 0xA20u);  // 00578C6A mov edx, [ecx+0xA20]
    c.esi = uint32_t(sse_cvtt(F(c.esp + 0x48u)));  // 00578C70 cvttss2si esi, [esp+0x48]
    W32(c.esp + 0x4Cu, c.eax);  // 00578C76 mov [esp+0x4C], eax
    Push(c, c.edx);  // 00578C7A push edx
    c.eax = c.esp + 0x78u;  // 00578C7B lea eax, [esp+0x78]
    Push(c, c.eax);  // 00578C7F push eax
    CallAt(c, R32(0x922B20u), 0x00578C86);  // 00578C80 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00578C86 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00578C88 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00578C8B mov eax, [eax+0x08]
    c.esp = c.esp + 0x18u;  // 00578C8E add esp, 0x18
    ua = c.esi; ub = 0xFFFF63C0u;
    W32(c.esp + 0x48u, c.eax);  // 00578C97 mov [esp+0x48], eax
    c.ebp = uint32_t(sse_cvtt(F(c.esp + 0x48u)));  // 00578C9B cvttss2si ebp, [esp+0x48]
    W32(c.esp + 0x40u, c.ecx);  // 00578CA1 mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 00578CA5 mov [esp+0x44], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00578CDD;  // 00578CA9 jnl 0x00578CDD
    c.ecx = R32(0x921E54u);  // 00578CAB mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 00578CB1 mov edx, [ecx+0xD38]
    c.xmm[0] = X86Xmm{};  // 00578CB7 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.edx);  // 00578CBA mov [esp+0x14], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 00578CC3 jbe 0x00578CCC
        c.eax = 0x1u;  // 00578CC5 mov eax, 0x01
        goto loc_00578CCE;  // 00578CCA jmp 0x00578CCE
    }
    c.eax = 0u;  // 00578CCC xor eax, eax
loc_00578CCE:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578CCE cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578CD5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578D24;  // 00578CD9 jnp 0x00578D24
    goto loc_00578D1C;  // 00578CDB jmp 0x00578D1C
loc_00578CDD:
    if (int32_t(c.esi) <= int32_t(0x9C40u)) goto loc_00578D24;  // 00578CE3 jle 0x00578D24
    c.ecx = R32(0x921E54u);  // 00578CE5 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xD38u);  // 00578CEB mov eax, [ecx+0xD38]
    c.xmm[0] = X86Xmm{};  // 00578CF1 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.eax);  // 00578CF4 mov [esp+0x14], eax
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00578CF8 movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00578D01 jbe 0x00578D0A
        c.eax = 0x1u;  // 00578D03 mov eax, 0x01
        goto loc_00578D0C;  // 00578D08 jmp 0x00578D0C
    }
    c.eax = 0u;  // 00578D0A xor eax, eax
loc_00578D0C:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578D0C cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578D13 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578D24;  // 00578D17 jnp 0x00578D24
    c.xmm[0] = X86Xmm{};  // 00578D19 xorps xmm0, xmm0
loc_00578D1C:
    W32(c.ecx + 0xD38u, c.xmm[0].u[0]);  // 00578D1C movss [ecx+0xD38], xmm0
loc_00578D24:
    CallAt(c, R32(0x9223C8u), 0x00578D2A);  // 00578D24 call [0x009223C8]
    { uint32_t ea = (uint32_t)(0x83EE38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00578D2A fmul [0x0083EE38]
    c.ecx = R32(0x921E54u);  // 00578D30 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xB70u);  // 00578D36 mov edx, [ecx+0xB70]
    c.xmm[0] = X86Xmm{};  // 00578D3C xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.edx);  // 00578D3F mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00578D43 movss xmm1, dword ptr [esp+0x14]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    FstpF(c, c.esp + 0xCu);  // 00578D4C fstp [esp+0x0C]
    if (fa > fb) {  // 00578D50 jbe 0x00578D59
        c.eax = 0x1u;  // 00578D52 mov eax, 0x01
        goto loc_00578D5B;  // 00578D57 jmp 0x00578D5B
    }
    c.eax = 0u;  // 00578D59 xor eax, eax
loc_00578D5B:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578D5B cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578D62 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578D9F;  // 00578D66 jnp 0x00578D9F
    LoadSS(c, 1, R32(0x83EB24u));  // 00578D68 movss xmm1, dword ptr [0x0083EB24]
    W32(c.esp + 0x14u, c.edx);  // 00578D70 mov [esp+0x14], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 00578D79 jbe 0x00578D82
        c.eax = 0x1u;  // 00578D7B mov eax, 0x01
        goto loc_00578D84;  // 00578D80 jmp 0x00578D84
    }
    c.eax = 0u;  // 00578D82 xor eax, eax
loc_00578D84:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578D84 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578D8B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578D9F;  // 00578D8F jnp 0x00578D9F
    W32(c.ecx + 0xB70u, c.xmm[0].u[0]);  // 00578D91 movss [ecx+0xB70], xmm0
    c.ecx = R32(0x921E54u);  // 00578D99 mov ecx, [0x00921E54]
loc_00578D9F:
    c.edx = R32(c.ecx + 0xB70u);  // 00578D9F mov edx, [ecx+0xB70]
    W32(c.esp + 0x14u, c.edx);  // 00578DA5 mov [esp+0x14], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 00578DAE jbe 0x00578DB7
        c.eax = 0x1u;  // 00578DB0 mov eax, 0x01
        goto loc_00578DB9;  // 00578DB5 jmp 0x00578DB9
    }
    c.eax = 0u;  // 00578DB7 xor eax, eax
loc_00578DB9:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578DB9 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578DC0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578DFD;  // 00578DC4 jnp 0x00578DFD
    W32(c.esp + 0x14u, c.edx);  // 00578DC6 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00578DCA movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > F(0x83EB28u)) {  // 00578DD7 jbe 0x00578DE0
        c.eax = 0x1u;  // 00578DD9 mov eax, 0x01
        goto loc_00578DE2;  // 00578DDE jmp 0x00578DE2
    }
    c.eax = 0u;  // 00578DE0 xor eax, eax
loc_00578DE2:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578DE2 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578DE9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578DFD;  // 00578DED jnp 0x00578DFD
    W32(c.ecx + 0xB70u, c.xmm[0].u[0]);  // 00578DEF movss [ecx+0xB70], xmm0
    c.ecx = R32(0x921E54u);  // 00578DF7 mov ecx, [0x00921E54]
loc_00578DFD:
    LoadSS(c, 1, R32(c.ecx + 0xD38u));  // 00578DFD movss xmm1, dword ptr [ecx+0xD38]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578E08 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057905D;  // 00578E0C jnp 0x0057905D
    c.edx = R32(c.ecx + 0xD38u);  // 00578E12 mov edx, [ecx+0xD38]
    W32(c.esp + 0x14u, c.edx);  // 00578E18 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00578E1C movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00578E25 jbe 0x00578E2E
        c.eax = 0x1u;  // 00578E27 mov eax, 0x01
        goto loc_00578E30;  // 00578E2C jmp 0x00578E30
    }
    c.eax = 0u;  // 00578E2E xor eax, eax
loc_00578E30:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578E30 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578E37 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578EB9;  // 00578E3B jnp 0x00578EB9
    c.eax = R32(c.ecx + 0xB70u);  // 00578E3D mov eax, [ecx+0xB70]
    W32(c.esp + 0x14u, c.edx);  // 00578E43 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00578E47 movss xmm1, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00578E4D mov [esp+0x18], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x18u)) {  // 00578E56 jbe 0x00578E5F
        c.eax = 0x1u;  // 00578E58 mov eax, 0x01
        goto loc_00578E61;  // 00578E5D jmp 0x00578E61
    }
    c.eax = 0u;  // 00578E5F xor eax, eax
loc_00578E61:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578E61 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578E68 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578EB9;  // 00578E6C jnp 0x00578EB9
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00578E6E movss xmm1, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ecx + 0xB70u));  // 00578E74 addss xmm1, [ecx+0xB70]
    W32(c.ecx + 0xB70u, c.xmm[1].u[0]);  // 00578E7C movss [ecx+0xB70], xmm1
    c.ecx = R32(0x921E54u);  // 00578E84 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 00578E8A mov edx, [ecx+0xD38]
    W32(c.esp + 0x14u, c.edx);  // 00578E90 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0xB70u);  // 00578E94 mov edx, [ecx+0xB70]
    W32(c.esp + 0x18u, c.edx);  // 00578E9A mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00578E9E movss xmm1, dword ptr [esp+0x18]
    if (!(c.xmm[1].f[0] > F(c.esp + 0x14u))) goto loc_0057903F;  // 00578EA9 jbe 0x0057903F
    c.eax = 0x1u;  // 00578EAF mov eax, 0x01
    goto loc_00579041;  // 00578EB4 jmp 0x00579041
loc_00578EB9:
    W32(c.esp + 0x18u, c.edx);  // 00578EB9 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00578EBD movss xmm1, dword ptr [esp+0x18]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00578EC6 jbe 0x00578ECF
        c.eax = 0x1u;  // 00578EC8 mov eax, 0x01
        goto loc_00578ED1;  // 00578ECD jmp 0x00578ED1
    }
    c.eax = 0u;  // 00578ECF xor eax, eax
loc_00578ED1:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578ED1 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578ED8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578F5A;  // 00578EDC jnp 0x00578F5A
    c.eax = R32(c.ecx + 0xB70u);  // 00578EDE mov eax, [ecx+0xB70]
    W32(c.esp + 0x18u, c.eax);  // 00578EE4 mov [esp+0x18], eax
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00578EE8 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.edx);  // 00578EEE mov [esp+0x14], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 00578EF7 jbe 0x00578F00
        c.eax = 0x1u;  // 00578EF9 mov eax, 0x01
        goto loc_00578F02;  // 00578EFE jmp 0x00578F02
    }
    c.eax = 0u;  // 00578F00 xor eax, eax
loc_00578F02:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578F02 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578F09 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578F5A;  // 00578F0D jnp 0x00578F5A
loc_00578F0F:
    LoadSS(c, 1, R32(c.ecx + 0xB70u));  // 00578F0F movss xmm1, dword ptr [ecx+0xB70]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 00578F17 subss xmm1, [esp+0x0C]
    W32(c.ecx + 0xB70u, c.xmm[1].u[0]);  // 00578F1D movss [ecx+0xB70], xmm1
    c.ecx = R32(0x921E54u);  // 00578F25 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 00578F2B mov edx, [ecx+0xD38]
    W32(c.esp + 0x18u, c.edx);  // 00578F31 mov [esp+0x18], edx
    c.edx = R32(c.ecx + 0xB70u);  // 00578F35 mov edx, [ecx+0xB70]
    W32(c.esp + 0x14u, c.edx);  // 00578F3B mov [esp+0x14], edx
loc_00578F3F:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00578F3F movss xmm1, dword ptr [esp+0x18]
    if (!(c.xmm[1].f[0] > F(c.esp + 0x14u))) goto loc_0057903F;  // 00578F4A jbe 0x0057903F
    c.eax = 0x1u;  // 00578F50 mov eax, 0x01
    goto loc_00579041;  // 00578F55 jmp 0x00579041
loc_00578F5A:
    W32(c.esp + 0x18u, c.edx);  // 00578F5A mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 00578F63 jbe 0x00578F6C
        c.eax = 0x1u;  // 00578F65 mov eax, 0x01
        goto loc_00578F6E;  // 00578F6A jmp 0x00578F6E
    }
    c.eax = 0u;  // 00578F6C xor eax, eax
loc_00578F6E:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578F6E cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578F75 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578FB0;  // 00578F79 jnp 0x00578FB0
    c.eax = R32(c.ecx + 0xB70u);  // 00578F7B mov eax, [ecx+0xB70]
    W32(c.esp + 0x18u, c.eax);  // 00578F81 mov [esp+0x18], eax
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00578F85 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.edx);  // 00578F8B mov [esp+0x14], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 00578F94 jbe 0x00578F9D
        c.eax = 0x1u;  // 00578F96 mov eax, 0x01
        goto loc_00578F9F;  // 00578F9B jmp 0x00578F9F
    }
    c.eax = 0u;  // 00578F9D xor eax, eax
loc_00578F9F:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578F9F cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578FA6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00578F0F;  // 00578FAA jp 0x00578F0F
loc_00578FB0:
    W32(c.esp + 0x18u, c.edx);  // 00578FB0 mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 00578FB9 jbe 0x00578FC2
        c.eax = 0x1u;  // 00578FBB mov eax, 0x01
        goto loc_00578FC4;  // 00578FC0 jmp 0x00578FC4
    }
    c.eax = 0u;  // 00578FC2 xor eax, eax
loc_00578FC4:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578FC4 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00578FCB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057913C;  // 00578FCF jnp 0x0057913C
    c.eax = R32(c.ecx + 0xB70u);  // 00578FD5 mov eax, [ecx+0xB70]
    W32(c.esp + 0x18u, c.eax);  // 00578FDB mov [esp+0x18], eax
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00578FDF movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.edx);  // 00578FE5 mov [esp+0x14], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 00578FEE jbe 0x00578FF7
        c.eax = 0x1u;  // 00578FF0 mov eax, 0x01
        goto loc_00578FF9;  // 00578FF5 jmp 0x00578FF9
    }
    c.eax = 0u;  // 00578FF7 xor eax, eax
loc_00578FF9:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00578FF9 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00579000 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057913C;  // 00579004 jnp 0x0057913C
    LoadSS(c, 1, R32(c.ecx + 0xB70u));  // 0057900A movss xmm1, dword ptr [ecx+0xB70]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xCu));  // 00579012 addss xmm1, [esp+0x0C]
    W32(c.ecx + 0xB70u, c.xmm[1].u[0]);  // 00579018 movss [ecx+0xB70], xmm1
    c.ecx = R32(0x921E54u);  // 00579020 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 00579026 mov edx, [ecx+0xD38]
    W32(c.esp + 0x14u, c.edx);  // 0057902C mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0xB70u);  // 00579030 mov edx, [ecx+0xB70]
    W32(c.esp + 0x18u, c.edx);  // 00579036 mov [esp+0x18], edx
    goto loc_00578F3F;  // 0057903A jmp 0x00578F3F
loc_0057903F:
    c.eax = 0u;  // 0057903F xor eax, eax
loc_00579041:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00579041 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00579048 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057913C;  // 0057904C jnp 0x0057913C
    W32(c.ecx + 0xD38u, c.edx);  // 00579052 mov [ecx+0xD38], edx
    goto loc_00579136;  // 00579058 jmp 0x00579136
loc_0057905D:
    c.edx = R32(c.ecx + 0xB70u);  // 0057905D mov edx, [ecx+0xB70]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00579063 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBA8u));  // 00579069 mulss xmm1, [0x0083EBA8]
    W32(c.esp + 0x18u, c.edx);  // 00579071 mov [esp+0x18], edx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00579075 movss xmm2, dword ptr [esp+0x18]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 0057907E jbe 0x00579087
        c.eax = 0x1u;  // 00579080 mov eax, 0x01
        goto loc_00579089;  // 00579085 jmp 0x00579089
    }
    c.eax = 0u;  // 00579087 xor eax, eax
loc_00579089:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00579089 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 00579090 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00579094 jnp 0x005790C8
        LoadSS(c, 2, R32(c.ecx + 0xB70u));  // 00579096 movss xmm2, dword ptr [ecx+0xB70]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0057909E subss xmm2, xmm1
        W32(c.ecx + 0xB70u, c.xmm[2].u[0]);  // 005790A2 movss [ecx+0xB70], xmm2
        c.ecx = R32(0x921E54u);  // 005790AA mov ecx, [0x00921E54]
        c.eax = R32(c.ecx + 0xB70u);  // 005790B0 mov eax, [ecx+0xB70]
        W32(c.esp + 0x18u, c.eax);  // 005790B6 mov [esp+0x18], eax
        if (!(c.xmm[0].f[0] > F(c.esp + 0x18u))) goto loc_0057911F;  // 005790BF jbe 0x0057911F
        c.eax = 0x1u;  // 005790C1 mov eax, 0x01
        goto loc_00579121;  // 005790C6 jmp 0x00579121
    }
    W32(c.esp + 0x18u, c.edx);  // 005790C8 mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 005790D1 jbe 0x005790DA
        c.eax = 0x1u;  // 005790D3 mov eax, 0x01
        goto loc_005790DC;  // 005790D8 jmp 0x005790DC
    }
    c.eax = 0u;  // 005790DA xor eax, eax
loc_005790DC:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 005790DC cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 005790E3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057913C;  // 005790E7 jnp 0x0057913C
    LoadSS(c, 2, R32(c.ecx + 0xB70u));  // 005790E9 movss xmm2, dword ptr [ecx+0xB70]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 005790F1 addss xmm2, xmm1
    W32(c.ecx + 0xB70u, c.xmm[2].u[0]);  // 005790F5 movss [ecx+0xB70], xmm2
    c.ecx = R32(0x921E54u);  // 005790FD mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xB70u);  // 00579103 mov edx, [ecx+0xB70]
    W32(c.esp + 0x18u, c.edx);  // 00579109 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057910D movss xmm1, dword ptr [esp+0x18]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0057911F;  // 00579116 jbe 0x0057911F
    c.eax = 0x1u;  // 00579118 mov eax, 0x01
    goto loc_00579121;  // 0057911D jmp 0x00579121
loc_0057911F:
    c.eax = 0u;  // 0057911F xor eax, eax
loc_00579121:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00579121 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00579128 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057913C;  // 0057912C jnp 0x0057913C
    W32(c.ecx + 0xB70u, c.xmm[0].u[0]);  // 0057912E movss [ecx+0xB70], xmm0
loc_00579136:
    c.ecx = R32(0x921E54u);  // 00579136 mov ecx, [0x00921E54]
loc_0057913C:
    c.eax = uint32_t(sse_cvtt(F(c.ecx + 0xB70u)));  // 0057913C cvttss2si eax, [ecx+0xB70]
    Push(c, 0x3F800000u);  // 00579144 push 0x3F800000
    c.esi = c.esi + c.eax;  // 00579149 add esi, eax
    CallAt(c, R32(0x922230u), 0x00579151);  // 0057914B call [0x00922230]
    x87_push(c, double(F(0x805BE4u)));  // 00579151 fld [0x00805BE4]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00579157 fxch st1
    c.esp = c.esp + 0x4u;  // 00579159 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057915C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057915E fstp st0
    if (da >= db) {  // 00579160 jb 0x00579186
        Push(c, 0x3F19999Au);  // 00579162 push 0x3F19999A
        CallAt(c, R32(0x922230u), 0x0057916D);  // 00579167 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EBA4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057916D fadd [0x0083EBA4]
        x87_push(c, double(F(c.esp + 0x14u)));  // 00579173 fld [esp+0x14]
        c.esp = c.esp + 0x4u;  // 00579177 add esp, 0x04
        { uint32_t ea = (uint32_t)(0x83EB34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057917A fmul [0x0083EB34]
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 00579180 fmulp st1, st0
        FstpF(c, c.esp + 0x10u);  // 00579182 fstp [esp+0x10]
    }
    c.ecx = R32(0x921E54u);  // 00579186 mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(c.ecx + 0xB70u));  // 0057918C movss xmm0, dword ptr [ecx+0xB70]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0057919B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057919F jnp 0x005791A9
        c.edx = uint32_t(sse_cvtt(F(c.esp + 0x10u)));  // 005791A1 cvttss2si edx, [esp+0x10]
        c.esi = c.esi - c.edx;  // 005791A7 sub esi, edx
    }
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 005791A9 cvtsi2ss xmm0, edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005791AD movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 005791B3 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 005791B7 sub esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 005791BA cvtsi2ss xmm0, esi
    c.eax = c.esp;  // 005791BE mov eax, esp
    W32(c.eax, c.edx);  // 005791C0 mov [eax], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005791C2 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 005791C8 mov edx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 005791CC mov [eax+0x04], edx
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 005791CF cvtsi2ss xmm0, ebp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005791D3 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 005791D9 mov edx, [esp+0x30]
    W32(c.eax + 0x8u, c.edx);  // 005791DD mov [eax+0x08], edx
    c.eax = R32(c.ecx + 0xA20u);  // 005791E0 mov eax, [ecx+0xA20]
    Push(c, c.eax);  // 005791E6 push eax
    CallAt(c, R32(0x922B24u), 0x005791ED);  // 005791E7 call [0x00922B24]
    c.ecx = R32(0x921E54u);  // 005791ED mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(c.ecx + 0xB70u));  // 005791F3 movss xmm0, dword ptr [ecx+0xB70]
    c.esp = c.esp + 0x10u;  // 005791FB add esp, 0x10
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00579205 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00579209 jp 0x00579214
        W8(c.ecx + 0x8A4u, uint8_t(0x1u));  // 0057920B mov byte ptr [ecx+0x8A4], 0x01
        goto loc_0057921B;  // 00579212 jmp 0x0057921B
    }
    W8(c.ecx + 0x8A4u, uint8_t(0x0u));  // 00579214 mov byte ptr [ecx+0x8A4], 0x00
loc_0057921B:
    Push(c, 0x0u);  // 0057921B push 0x00
    CallAt(c, 0x0011E540, 0x00579222);  // 0057921D call 0x0011E540
    c.eax = R32(0x921E54u);  // 00579222 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC41u)));  // 00579227 mov cl, byte ptr [eax+0xC41]
    c.esp = c.esp + 0x4u;  // 0057922D add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00578C10;  // 00579232 jnz 0x00578C10
loc_00579238:
    c.edi = Pop(c);  // 00579238 pop edi
    c.esi = Pop(c);  // 00579239 pop esi
    c.ebp = Pop(c);  // 0057923A pop ebp
    c.esp = c.esp + 0x64u;  // 0057923B add esp, 0x64
    return Ret(c);  // 0057923E ret
}

// BroLvl_libeator_Unlink_DynArray_Resize (0057A740): calls the script interface's GScr_Unlink, DynArray_Resize, the script interface's GScr_Unlink, DynArray_Resize, the script interface's GScr_Unlink, DynArray_Resize, the script interface's GScr_LinkTo, DynArray_Resize, the script interface's GScr_LinkTo, the script interface's Scr_RandomFloat, Scr_StartThreadFunctor1, the script interface's ScrEnt_GetOrigin (3 times), the script interface's GScr_GetFrameTime, the script interface's Scr_RandomFloat (2 times), the script interface's ScrEnt_SetOrigin, Scr_WaitFrames; sets to 1 the byte +0x8A4 of an object it holds (the level object for a notify)
void BroLvl_libeator_Unlink_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(0x921E54u);  // 0057A740 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 0057A745 mov ecx, [eax+0xA20]
    c.esp = c.esp - 0x64u;  // 0057A74B sub esp, 0x64
    Push(c, c.ebp);  // 0057A74E push ebp
    Push(c, c.esi);  // 0057A74F push esi
    Push(c, c.edi);  // 0057A750 push edi
    Push(c, c.ecx);  // 0057A751 push ecx
    CallAt(c, R32(0x92250Cu), 0x0057A758);  // 0057A752 call [0x0092250C]
    c.esi = R32(0x921E54u);  // 0057A758 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 0057A75E mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 0057A764 add esi, 0xAE0
    c.esp = c.esp + 0x4u;  // 0057A76A add esp, 0x04
    ua = c.eax; ub = 0x3u;
    c.edi = 0x4u;  // 0057A770 mov edi, 0x04
    if (ua <= ub) {  // 0057A775 jnbe 0x0057A781
        Push(c, 0x7u);  // 0057A777 push 0x07
        Push(c, c.edi);  // 0057A779 push edi
        c.ecx = c.esi;  // 0057A77A mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057A781);  // 0057A77C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057A781 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 0057A783 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 0057A786 add eax, 0x0C
    Push(c, c.edx);  // 0057A789 push edx
    CallAt(c, R32(0x92250Cu), 0x0057A790);  // 0057A78A call [0x0092250C]
    c.esi = R32(0x921E54u);  // 0057A790 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 0057A796 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 0057A79C add esi, 0xAE0
    c.esp = c.esp + 0x4u;  // 0057A7A2 add esp, 0x04
    if (c.eax <= c.edi) {  // 0057A7A7 jnbe 0x0057A7B4
        Push(c, 0x8u);  // 0057A7A9 push 0x08
        Push(c, 0x5u);  // 0057A7AB push 0x05
        c.ecx = c.esi;  // 0057A7AD mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057A7B4);  // 0057A7AF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057A7B4 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 0057A7B6 add eax, 0x10
    c.eax = R32(c.eax);  // 0057A7B9 mov eax, [eax]
    Push(c, c.eax);  // 0057A7BB push eax
    CallAt(c, R32(0x92250Cu), 0x0057A7C2);  // 0057A7BC call [0x0092250C]
    c.esi = R32(0x921E54u);  // 0057A7C2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 0057A7C8 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 0057A7CE add esi, 0xAE0
    c.esp = c.esp + 0x4u;  // 0057A7D4 add esp, 0x04
    if (c.eax <= 0x3u) {  // 0057A7DA jnbe 0x0057A7E6
        Push(c, 0x7u);  // 0057A7DC push 0x07
        Push(c, c.edi);  // 0057A7DE push edi
        c.ecx = c.esi;  // 0057A7DF mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057A7E6);  // 0057A7E1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057A7E6 mov eax, [esi]
    c.ecx = R32(0x921E54u);  // 0057A7E8 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 0057A7EE mov edx, [ecx+0xA20]
    c.eax = c.eax + 0xCu;  // 0057A7F4 add eax, 0x0C
    c.eax = R32(c.eax);  // 0057A7F7 mov eax, [eax]
    Push(c, c.edx);  // 0057A7F9 push edx
    Push(c, c.eax);  // 0057A7FA push eax
    CallAt(c, R32(0x9224FCu), 0x0057A801);  // 0057A7FB call [0x009224FC]
    c.esi = R32(0x921E54u);  // 0057A801 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 0057A807 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 0057A80D add esi, 0xAE0
    c.esp = c.esp + 0x8u;  // 0057A813 add esp, 0x08
    if (c.eax <= c.edi) {  // 0057A818 jnbe 0x0057A825
        Push(c, 0x8u);  // 0057A81A push 0x08
        Push(c, 0x5u);  // 0057A81C push 0x05
        c.ecx = c.esi;  // 0057A81E mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057A825);  // 0057A820 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057A825 mov eax, [esi]
    c.ecx = R32(0x921E54u);  // 0057A827 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 0057A82D mov edx, [ecx+0xA20]
    c.eax = c.eax + 0x10u;  // 0057A833 add eax, 0x10
    c.eax = R32(c.eax);  // 0057A836 mov eax, [eax]
    Push(c, c.edx);  // 0057A838 push edx
    Push(c, c.eax);  // 0057A839 push eax
    CallAt(c, R32(0x9224FCu), 0x0057A840);  // 0057A83A call [0x009224FC]
    Push(c, 0x3F800000u);  // 0057A840 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0057A84B);  // 0057A845 call [0x00922230]
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0057A84B movss xmm0, dword ptr [0x007BD0C8]
    x87_push(c, double(F(0x83EB24u)));  // 0057A853 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0057A859 fxch st1
    c.esp = c.esp + 0xCu;  // 0057A85B add esp, 0x0C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057A85E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057A860 fstp st0
    if (!(da >= db)) {  // 0057A862 jnb 0x0057A86C
        LoadSS(c, 0, R32(0x83F184u));  // 0057A864 movss xmm0, dword ptr [0x0083F184]
    }
    c.ecx = R32(0x921E54u);  // 0057A86C mov ecx, [0x00921E54]
    Push(c, c.ecx);  // 0057A872 push ecx
    c.eax = c.esp;  // 0057A873 mov eax, esp
    Push(c, 0x569E40u);  // 0057A875 push 0x569E40
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0057A87A movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 0057A880 xorps xmm0, xmm0
    W32(c.ecx + 0xD38u, c.xmm[0].u[0]);  // 0057A883 movss [ecx+0xD38], xmm0
    c.edx = R32(0x921E54u);  // 0057A88B mov edx, [0x00921E54]
    Push(c, 0x0u);  // 0057A891 push 0x00
    W32(c.edx + 0xB70u, c.xmm[0].u[0]);  // 0057A893 movss [edx+0xB70], xmm0
    c.ecx = R32(0x921E54u);  // 0057A89B mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x4u);  // 0057A8A1 mov edx, [ecx+0x04]
    Push(c, 0x0u);  // 0057A8A4 push 0x00
    Push(c, 0x0u);  // 0057A8A6 push 0x00
    Push(c, 0x0u);  // 0057A8A8 push 0x00
    W32(c.eax, c.edx);  // 0057A8AA mov [eax], edx
    CallAt(c, 0x0011A910, 0x0057A8B1);  // 0057A8AC call 0x0011A910
    c.eax = R32(0x921E54u);  // 0057A8B1 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC41u)));  // 0057A8B6 mov cl, byte ptr [eax+0xC41]
    c.esp = c.esp + 0x18u;  // 0057A8BC add esp, 0x18
    if ((c.ecx & 0xFF) == 0) goto loc_0057AE37;  // 0057A8C1 jz 0x0057AE37
    goto loc_0057A8D0;  // 0057A8C7 jmp 0x0057A8D0
loc_0057A8D0:
    c.eax = R32(c.eax + 0xA20u);  // 0057A8D0 mov eax, [eax+0xA20]
    Push(c, c.eax);  // 0057A8D6 push eax
    c.ecx = c.esp + 0x50u;  // 0057A8D7 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0057A8DB push ecx
    CallAt(c, R32(0x922B20u), 0x0057A8E2);  // 0057A8DC call [0x00922B20]
    c.edx = R32(c.eax);  // 0057A8E2 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0057A8E4 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0057A8E7 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 0057A8EB mov edx, [eax+0x08]
    c.eax = R32(0x921E54u);  // 0057A8EE mov eax, [0x00921E54]
    c.edi = uint32_t(sse_cvtt(F(c.esp + 0x30u)));  // 0057A8F3 cvttss2si edi, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 0057A8F9 mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0xA20u);  // 0057A8FD mov ecx, [eax+0xA20]
    W32(c.esp + 0x38u, c.edx);  // 0057A903 mov [esp+0x38], edx
    Push(c, c.ecx);  // 0057A907 push ecx
    c.edx = c.esp + 0x64u;  // 0057A908 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0057A90C push edx
    CallAt(c, R32(0x922B20u), 0x0057A913);  // 0057A90D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057A913 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0057A915 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0057A918 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 0057A91B mov [esp+0x44], ecx
    c.ecx = R32(0x921E54u);  // 0057A91F mov ecx, [0x00921E54]
    W32(c.esp + 0x48u, c.edx);  // 0057A925 mov [esp+0x48], edx
    c.edx = R32(c.ecx + 0xA20u);  // 0057A929 mov edx, [ecx+0xA20]
    c.esi = uint32_t(sse_cvtt(F(c.esp + 0x48u)));  // 0057A92F cvttss2si esi, [esp+0x48]
    W32(c.esp + 0x4Cu, c.eax);  // 0057A935 mov [esp+0x4C], eax
    Push(c, c.edx);  // 0057A939 push edx
    c.eax = c.esp + 0x78u;  // 0057A93A lea eax, [esp+0x78]
    Push(c, c.eax);  // 0057A93E push eax
    CallAt(c, R32(0x922B20u), 0x0057A945);  // 0057A93F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057A945 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0057A947 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0057A94A mov eax, [eax+0x08]
    c.esp = c.esp + 0x18u;  // 0057A94D add esp, 0x18
    ua = c.esi; ub = 0xFFFF63C0u;
    W32(c.esp + 0x48u, c.eax);  // 0057A956 mov [esp+0x48], eax
    c.ebp = uint32_t(sse_cvtt(F(c.esp + 0x48u)));  // 0057A95A cvttss2si ebp, [esp+0x48]
    W32(c.esp + 0x40u, c.ecx);  // 0057A960 mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 0057A964 mov [esp+0x44], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0057A99C;  // 0057A968 jnl 0x0057A99C
    c.ecx = R32(0x921E54u);  // 0057A96A mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 0057A970 mov edx, [ecx+0xD38]
    c.xmm[0] = X86Xmm{};  // 0057A976 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.edx);  // 0057A979 mov [esp+0x14], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 0057A982 jbe 0x0057A98B
        c.eax = 0x1u;  // 0057A984 mov eax, 0x01
        goto loc_0057A98D;  // 0057A989 jmp 0x0057A98D
    }
    c.eax = 0u;  // 0057A98B xor eax, eax
loc_0057A98D:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057A98D cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057A994 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057A9E3;  // 0057A998 jnp 0x0057A9E3
    goto loc_0057A9DB;  // 0057A99A jmp 0x0057A9DB
loc_0057A99C:
    if (int32_t(c.esi) <= int32_t(0x9C40u)) goto loc_0057A9E3;  // 0057A9A2 jle 0x0057A9E3
    c.ecx = R32(0x921E54u);  // 0057A9A4 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xD38u);  // 0057A9AA mov eax, [ecx+0xD38]
    c.xmm[0] = X86Xmm{};  // 0057A9B0 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.eax);  // 0057A9B3 mov [esp+0x14], eax
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0057A9B7 movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0057A9C0 jbe 0x0057A9C9
        c.eax = 0x1u;  // 0057A9C2 mov eax, 0x01
        goto loc_0057A9CB;  // 0057A9C7 jmp 0x0057A9CB
    }
    c.eax = 0u;  // 0057A9C9 xor eax, eax
loc_0057A9CB:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057A9CB cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057A9D2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057A9E3;  // 0057A9D6 jnp 0x0057A9E3
    c.xmm[0] = X86Xmm{};  // 0057A9D8 xorps xmm0, xmm0
loc_0057A9DB:
    W32(c.ecx + 0xD38u, c.xmm[0].u[0]);  // 0057A9DB movss [ecx+0xD38], xmm0
loc_0057A9E3:
    CallAt(c, R32(0x9223C8u), 0x0057A9E9);  // 0057A9E3 call [0x009223C8]
    { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057A9E9 fmul [0x0083EF10]
    c.ecx = R32(0x921E54u);  // 0057A9EF mov ecx, [0x00921E54]
    LoadSS(c, 1, R32(c.ecx + 0xD38u));  // 0057A9F5 movss xmm1, dword ptr [ecx+0xD38]
    c.xmm[0] = X86Xmm{};  // 0057A9FD xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AA03 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    FstpF(c, c.esp + 0xCu);  // 0057AA07 fstp [esp+0x0C]
    if (!EvenParity(ua & ub)) goto loc_0057AC5C;  // 0057AA0B jnp 0x0057AC5C
    c.edx = R32(c.ecx + 0xD38u);  // 0057AA11 mov edx, [ecx+0xD38]
    W32(c.esp + 0x14u, c.edx);  // 0057AA17 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0057AA1B movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0057AA24 jbe 0x0057AA2D
        c.eax = 0x1u;  // 0057AA26 mov eax, 0x01
        goto loc_0057AA2F;  // 0057AA2B jmp 0x0057AA2F
    }
    c.eax = 0u;  // 0057AA2D xor eax, eax
loc_0057AA2F:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AA2F cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AA36 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AAB8;  // 0057AA3A jnp 0x0057AAB8
    c.eax = R32(c.ecx + 0xB70u);  // 0057AA3C mov eax, [ecx+0xB70]
    W32(c.esp + 0x14u, c.edx);  // 0057AA42 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0057AA46 movss xmm1, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 0057AA4C mov [esp+0x18], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x18u)) {  // 0057AA55 jbe 0x0057AA5E
        c.eax = 0x1u;  // 0057AA57 mov eax, 0x01
        goto loc_0057AA60;  // 0057AA5C jmp 0x0057AA60
    }
    c.eax = 0u;  // 0057AA5E xor eax, eax
loc_0057AA60:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AA60 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AA67 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AAB8;  // 0057AA6B jnp 0x0057AAB8
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0057AA6D movss xmm1, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ecx + 0xB70u));  // 0057AA73 addss xmm1, [ecx+0xB70]
    W32(c.ecx + 0xB70u, c.xmm[1].u[0]);  // 0057AA7B movss [ecx+0xB70], xmm1
    c.ecx = R32(0x921E54u);  // 0057AA83 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 0057AA89 mov edx, [ecx+0xD38]
    W32(c.esp + 0x14u, c.edx);  // 0057AA8F mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0xB70u);  // 0057AA93 mov edx, [ecx+0xB70]
    W32(c.esp + 0x18u, c.edx);  // 0057AA99 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AA9D movss xmm1, dword ptr [esp+0x18]
    if (!(c.xmm[1].f[0] > F(c.esp + 0x14u))) goto loc_0057AC3E;  // 0057AAA8 jbe 0x0057AC3E
    c.eax = 0x1u;  // 0057AAAE mov eax, 0x01
    goto loc_0057AC40;  // 0057AAB3 jmp 0x0057AC40
loc_0057AAB8:
    W32(c.esp + 0x18u, c.edx);  // 0057AAB8 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AABC movss xmm1, dword ptr [esp+0x18]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0057AAC5 jbe 0x0057AACE
        c.eax = 0x1u;  // 0057AAC7 mov eax, 0x01
        goto loc_0057AAD0;  // 0057AACC jmp 0x0057AAD0
    }
    c.eax = 0u;  // 0057AACE xor eax, eax
loc_0057AAD0:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AAD0 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AAD7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AB59;  // 0057AADB jnp 0x0057AB59
    c.eax = R32(c.ecx + 0xB70u);  // 0057AADD mov eax, [ecx+0xB70]
    W32(c.esp + 0x18u, c.eax);  // 0057AAE3 mov [esp+0x18], eax
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AAE7 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.edx);  // 0057AAED mov [esp+0x14], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 0057AAF6 jbe 0x0057AAFF
        c.eax = 0x1u;  // 0057AAF8 mov eax, 0x01
        goto loc_0057AB01;  // 0057AAFD jmp 0x0057AB01
    }
    c.eax = 0u;  // 0057AAFF xor eax, eax
loc_0057AB01:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AB01 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AB08 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AB59;  // 0057AB0C jnp 0x0057AB59
loc_0057AB0E:
    LoadSS(c, 1, R32(c.ecx + 0xB70u));  // 0057AB0E movss xmm1, dword ptr [ecx+0xB70]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 0057AB16 subss xmm1, [esp+0x0C]
    W32(c.ecx + 0xB70u, c.xmm[1].u[0]);  // 0057AB1C movss [ecx+0xB70], xmm1
    c.ecx = R32(0x921E54u);  // 0057AB24 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 0057AB2A mov edx, [ecx+0xD38]
    W32(c.esp + 0x18u, c.edx);  // 0057AB30 mov [esp+0x18], edx
    c.edx = R32(c.ecx + 0xB70u);  // 0057AB34 mov edx, [ecx+0xB70]
    W32(c.esp + 0x14u, c.edx);  // 0057AB3A mov [esp+0x14], edx
loc_0057AB3E:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AB3E movss xmm1, dword ptr [esp+0x18]
    if (!(c.xmm[1].f[0] > F(c.esp + 0x14u))) goto loc_0057AC3E;  // 0057AB49 jbe 0x0057AC3E
    c.eax = 0x1u;  // 0057AB4F mov eax, 0x01
    goto loc_0057AC40;  // 0057AB54 jmp 0x0057AC40
loc_0057AB59:
    W32(c.esp + 0x18u, c.edx);  // 0057AB59 mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 0057AB62 jbe 0x0057AB6B
        c.eax = 0x1u;  // 0057AB64 mov eax, 0x01
        goto loc_0057AB6D;  // 0057AB69 jmp 0x0057AB6D
    }
    c.eax = 0u;  // 0057AB6B xor eax, eax
loc_0057AB6D:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AB6D cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AB74 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057ABAF;  // 0057AB78 jnp 0x0057ABAF
    c.eax = R32(c.ecx + 0xB70u);  // 0057AB7A mov eax, [ecx+0xB70]
    W32(c.esp + 0x18u, c.eax);  // 0057AB80 mov [esp+0x18], eax
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AB84 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.edx);  // 0057AB8A mov [esp+0x14], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 0057AB93 jbe 0x0057AB9C
        c.eax = 0x1u;  // 0057AB95 mov eax, 0x01
        goto loc_0057AB9E;  // 0057AB9A jmp 0x0057AB9E
    }
    c.eax = 0u;  // 0057AB9C xor eax, eax
loc_0057AB9E:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AB9E cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057ABA5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AB0E;  // 0057ABA9 jp 0x0057AB0E
loc_0057ABAF:
    W32(c.esp + 0x18u, c.edx);  // 0057ABAF mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 0057ABB8 jbe 0x0057ABC1
        c.eax = 0x1u;  // 0057ABBA mov eax, 0x01
        goto loc_0057ABC3;  // 0057ABBF jmp 0x0057ABC3
    }
    c.eax = 0u;  // 0057ABC1 xor eax, eax
loc_0057ABC3:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057ABC3 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057ABCA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AD3B;  // 0057ABCE jnp 0x0057AD3B
    c.eax = R32(c.ecx + 0xB70u);  // 0057ABD4 mov eax, [ecx+0xB70]
    W32(c.esp + 0x18u, c.eax);  // 0057ABDA mov [esp+0x18], eax
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057ABDE movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.edx);  // 0057ABE4 mov [esp+0x14], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 0057ABED jbe 0x0057ABF6
        c.eax = 0x1u;  // 0057ABEF mov eax, 0x01
        goto loc_0057ABF8;  // 0057ABF4 jmp 0x0057ABF8
    }
    c.eax = 0u;  // 0057ABF6 xor eax, eax
loc_0057ABF8:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057ABF8 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057ABFF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AD3B;  // 0057AC03 jnp 0x0057AD3B
    LoadSS(c, 1, R32(c.ecx + 0xB70u));  // 0057AC09 movss xmm1, dword ptr [ecx+0xB70]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xCu));  // 0057AC11 addss xmm1, [esp+0x0C]
    W32(c.ecx + 0xB70u, c.xmm[1].u[0]);  // 0057AC17 movss [ecx+0xB70], xmm1
    c.ecx = R32(0x921E54u);  // 0057AC1F mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 0057AC25 mov edx, [ecx+0xD38]
    W32(c.esp + 0x14u, c.edx);  // 0057AC2B mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0xB70u);  // 0057AC2F mov edx, [ecx+0xB70]
    W32(c.esp + 0x18u, c.edx);  // 0057AC35 mov [esp+0x18], edx
    goto loc_0057AB3E;  // 0057AC39 jmp 0x0057AB3E
loc_0057AC3E:
    c.eax = 0u;  // 0057AC3E xor eax, eax
loc_0057AC40:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AC40 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AC47 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AD3B;  // 0057AC4B jnp 0x0057AD3B
    W32(c.ecx + 0xD38u, c.edx);  // 0057AC51 mov [ecx+0xD38], edx
    goto loc_0057AD35;  // 0057AC57 jmp 0x0057AD35
loc_0057AC5C:
    c.edx = R32(c.ecx + 0xB70u);  // 0057AC5C mov edx, [ecx+0xB70]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0057AC62 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 0057AC68 mulss xmm1, [0x0083EB24]
    W32(c.esp + 0x18u, c.edx);  // 0057AC70 mov [esp+0x18], edx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0057AC74 movss xmm2, dword ptr [esp+0x18]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 0057AC7D jbe 0x0057AC86
        c.eax = 0x1u;  // 0057AC7F mov eax, 0x01
        goto loc_0057AC88;  // 0057AC84 jmp 0x0057AC88
    }
    c.eax = 0u;  // 0057AC86 xor eax, eax
loc_0057AC88:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0057AC88 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0057AC8F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057AC93 jnp 0x0057ACC7
        LoadSS(c, 2, R32(c.ecx + 0xB70u));  // 0057AC95 movss xmm2, dword ptr [ecx+0xB70]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0057AC9D subss xmm2, xmm1
        W32(c.ecx + 0xB70u, c.xmm[2].u[0]);  // 0057ACA1 movss [ecx+0xB70], xmm2
        c.ecx = R32(0x921E54u);  // 0057ACA9 mov ecx, [0x00921E54]
        c.eax = R32(c.ecx + 0xB70u);  // 0057ACAF mov eax, [ecx+0xB70]
        W32(c.esp + 0x18u, c.eax);  // 0057ACB5 mov [esp+0x18], eax
        if (!(c.xmm[0].f[0] > F(c.esp + 0x18u))) goto loc_0057AD1E;  // 0057ACBE jbe 0x0057AD1E
        c.eax = 0x1u;  // 0057ACC0 mov eax, 0x01
        goto loc_0057AD20;  // 0057ACC5 jmp 0x0057AD20
    }
    W32(c.esp + 0x18u, c.edx);  // 0057ACC7 mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 0057ACD0 jbe 0x0057ACD9
        c.eax = 0x1u;  // 0057ACD2 mov eax, 0x01
        goto loc_0057ACDB;  // 0057ACD7 jmp 0x0057ACDB
    }
    c.eax = 0u;  // 0057ACD9 xor eax, eax
loc_0057ACDB:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0057ACDB cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0057ACE2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AD3B;  // 0057ACE6 jnp 0x0057AD3B
    LoadSS(c, 2, R32(c.ecx + 0xB70u));  // 0057ACE8 movss xmm2, dword ptr [ecx+0xB70]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0057ACF0 addss xmm2, xmm1
    W32(c.ecx + 0xB70u, c.xmm[2].u[0]);  // 0057ACF4 movss [ecx+0xB70], xmm2
    c.ecx = R32(0x921E54u);  // 0057ACFC mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xB70u);  // 0057AD02 mov edx, [ecx+0xB70]
    W32(c.esp + 0x18u, c.edx);  // 0057AD08 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AD0C movss xmm1, dword ptr [esp+0x18]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0057AD1E;  // 0057AD15 jbe 0x0057AD1E
    c.eax = 0x1u;  // 0057AD17 mov eax, 0x01
    goto loc_0057AD20;  // 0057AD1C jmp 0x0057AD20
loc_0057AD1E:
    c.eax = 0u;  // 0057AD1E xor eax, eax
loc_0057AD20:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AD20 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AD27 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AD3B;  // 0057AD2B jnp 0x0057AD3B
    W32(c.ecx + 0xB70u, c.xmm[0].u[0]);  // 0057AD2D movss [ecx+0xB70], xmm0
loc_0057AD35:
    c.ecx = R32(0x921E54u);  // 0057AD35 mov ecx, [0x00921E54]
loc_0057AD3B:
    c.eax = uint32_t(sse_cvtt(F(c.ecx + 0xB70u)));  // 0057AD3B cvttss2si eax, [ecx+0xB70]
    Push(c, 0x3F800000u);  // 0057AD43 push 0x3F800000
    c.esi = c.esi + c.eax;  // 0057AD48 add esi, eax
    CallAt(c, R32(0x922230u), 0x0057AD50);  // 0057AD4A call [0x00922230]
    x87_push(c, double(F(0x805BE4u)));  // 0057AD50 fld [0x00805BE4]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0057AD56 fxch st1
    c.esp = c.esp + 0x4u;  // 0057AD58 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057AD5B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057AD5D fstp st0
    if (da >= db) {  // 0057AD5F jb 0x0057AD85
        Push(c, 0x3F19999Au);  // 0057AD61 push 0x3F19999A
        CallAt(c, R32(0x922230u), 0x0057AD6C);  // 0057AD66 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EBA4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057AD6C fadd [0x0083EBA4]
        x87_push(c, double(F(c.esp + 0x14u)));  // 0057AD72 fld [esp+0x14]
        c.esp = c.esp + 0x4u;  // 0057AD76 add esp, 0x04
        { uint32_t ea = (uint32_t)(0x83EB34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057AD79 fmul [0x0083EB34]
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 0057AD7F fmulp st1, st0
        FstpF(c, c.esp + 0x10u);  // 0057AD81 fstp [esp+0x10]
    }
    c.ecx = R32(0x921E54u);  // 0057AD85 mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(c.ecx + 0xB70u));  // 0057AD8B movss xmm0, dword ptr [ecx+0xB70]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0057AD9A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057AD9E jnp 0x0057ADA8
        c.edx = uint32_t(sse_cvtt(F(c.esp + 0x10u)));  // 0057ADA0 cvttss2si edx, [esp+0x10]
        c.esi = c.esi - c.edx;  // 0057ADA6 sub esi, edx
    }
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0057ADA8 cvtsi2ss xmm0, edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0057ADAC movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 0057ADB2 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 0057ADB6 sub esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 0057ADB9 cvtsi2ss xmm0, esi
    c.eax = c.esp;  // 0057ADBD mov eax, esp
    W32(c.eax, c.edx);  // 0057ADBF mov [eax], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0057ADC1 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 0057ADC7 mov edx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 0057ADCB mov [eax+0x04], edx
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0057ADCE cvtsi2ss xmm0, ebp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0057ADD2 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0057ADD8 mov edx, [esp+0x30]
    W32(c.eax + 0x8u, c.edx);  // 0057ADDC mov [eax+0x08], edx
    c.eax = R32(c.ecx + 0xA20u);  // 0057ADDF mov eax, [ecx+0xA20]
    Push(c, c.eax);  // 0057ADE5 push eax
    CallAt(c, R32(0x922B24u), 0x0057ADEC);  // 0057ADE6 call [0x00922B24]
    c.ecx = R32(0x921E54u);  // 0057ADEC mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(c.ecx + 0xB70u));  // 0057ADF2 movss xmm0, dword ptr [ecx+0xB70]
    c.esp = c.esp + 0x10u;  // 0057ADFA add esp, 0x10
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0057AE04 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057AE08 jp 0x0057AE13
        W8(c.ecx + 0x8A4u, uint8_t(0x1u));  // 0057AE0A mov byte ptr [ecx+0x8A4], 0x01
        goto loc_0057AE1A;  // 0057AE11 jmp 0x0057AE1A
    }
    W8(c.ecx + 0x8A4u, uint8_t(0x0u));  // 0057AE13 mov byte ptr [ecx+0x8A4], 0x00
loc_0057AE1A:
    Push(c, 0x0u);  // 0057AE1A push 0x00
    CallAt(c, 0x0011E540, 0x0057AE21);  // 0057AE1C call 0x0011E540
    c.eax = R32(0x921E54u);  // 0057AE21 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC41u)));  // 0057AE26 mov cl, byte ptr [eax+0xC41]
    c.esp = c.esp + 0x4u;  // 0057AE2C add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0057A8D0;  // 0057AE31 jnz 0x0057A8D0
loc_0057AE37:
    c.edi = Pop(c);  // 0057AE37 pop edi
    c.esi = Pop(c);  // 0057AE38 pop esi
    c.ebp = Pop(c);  // 0057AE39 pop ebp
    c.esp = c.esp + 0x64u;  // 0057AE3A add esp, 0x64
    return Ret(c);  // 0057AE3D ret
}

// BroLvl_liberator_BomberPathSpeedThink (0057C1F0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, DynArray_ReserveIntNeg1_PROLOGUE ("speed_0"), ScrCall_ScrVehNode_GetScriptNoteworthy, DynArray_ReserveIntNeg1_PROLOGUE ("speed_90"), ScrCall_ScrVehNode_GetScriptNoteworthy, BroLvl_prologue_DynArrayIntNeg1_At ("speed_180"), ScrCall_ScrVehNode_GetScriptNoteworthy, BroLvl_prologue_DynArrayIntNeg1_At ("speed_max"), ScrCall_ScrVehNode_GetScriptNoteworthy, BroLvl_prologue_DynArrayIntNeg1_At ("kill_bomber"), ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's Scr_QueueNotifyCallback29 ("nearing_endnode"), DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's Scr_QueueNotifyCallback29 ("start_firing"), DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's Scr_QueueNotifyCallback29 ("stop_firing"), DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's Scr_QueueNotifyCallback29 ("kill_bomber2"), BroLvl_prologue_DynArrayIntNeg1_At, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's ScrEvent_QueueString, Scr_Free (notify hashes 0xFFFFFFFF, 0xFD2768EA, 0xAB47D9CA, 0xF5F15F87); sets to 1 the bytes +0x5C, +0x58 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_liberator_BomberPathSpeedThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0057C1F0 push 0xFFFFFFFF
    Push(c, 0x34C9BAu);  // 0057C1F2 push 0x34C9BA
    c.eax = R32(c.fs_base);  // 0057C1F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057C1FD push eax
    W32(c.fs_base, c.esp);  // 0057C1FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0057C205 sub esp, 0x40
    Push(c, c.ebx);  // 0057C208 push ebx
    Push(c, c.ebp);  // 0057C209 push ebp
    c.ebx = 0u;  // 0057C20A xor ebx, ebx
    Push(c, c.esi);  // 0057C20C push esi
    Push(c, c.edi);  // 0057C20D push edi
    W32(c.esp + 0x44u, c.ebx);  // 0057C20E mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 0057C212 mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 0057C216 mov [esp+0x4C], ebx
    c.eax = R32(c.esp + 0x60u);  // 0057C21A mov eax, [esp+0x60]
    Push(c, c.eax);  // 0057C21E push eax
    W32(c.esp + 0x5Cu, c.ebx);  // 0057C21F mov [esp+0x5C], ebx
    CallAt(c, 0x0011DB20, 0x0057C228);  // 0057C223 call 0x0011DB20
    c.esi = c.eax;  // 0057C228 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057C22A add esp, 0x04
    if (c.esi == c.ebx) {  // 0057C22F jnz 0x0057C236
        c.esi = 0x922E94u;  // 0057C231 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0057C236 push 0xFD2768EA
    c.ecx = c.esi;  // 0057C23B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057C242);  // 0057C23D call 0x0011DB70
    if (c.eax == c.ebx) {  // 0057C244 jnz 0x0057C254
        Push(c, 0xFFFFFFFFu);  // 0057C246 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0057C248 push 0xFD2768EA
        c.ecx = c.esi;  // 0057C24D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057C254);  // 0057C24F call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0057C254 mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) goto loc_0057C790;  // 0057C259 jz 0x0057C790
    c.esi = c.eax;  // 0057C25F mov esi, eax
    W32(c.esp + 0x10u, c.esi);  // 0057C261 mov [esp+0x10], esi
    c.ebp = 0u;  // 0057C265 xor ebp, ebp
    c.edi = 0x1u;  // 0057C267 mov edi, 0x01
    goto loc_0057C270;  // 0057C26C jmp 0x0057C270
loc_0057C26E:
    c.ebx = 0u;  // 0057C26E xor ebx, ebx
loc_0057C270:
    c.eax = R32(c.esp + 0x4Cu);  // 0057C270 mov eax, [esp+0x4C]
    c.ecx = c.edi - 0x1u;  // 0057C274 lea ecx, [edi-0x01]
    if (c.ecx < c.eax) {  // 0057C279 jnb 0x0057C284
        c.edx = R32(c.esp + 0x44u);  // 0057C27B mov edx, [esp+0x44]
        c.eax = c.edx + c.ebp * 1;  // 0057C27F lea eax, [edx+ebp*1]
        goto loc_0057C299;  // 0057C282 jmp 0x0057C299
    }
    c.eax = c.edi + 0x3u;  // 0057C284 lea eax, [edi+0x03]
    Push(c, c.eax);  // 0057C287 push eax
    Push(c, c.edi);  // 0057C288 push edi
    c.ecx = c.esp + 0x4Cu;  // 0057C289 lea ecx, [esp+0x4C]
    CallAt(c, 0x0045C4A0, 0x0057C292);  // 0057C28D call 0x0045C4A0
    c.ecx = R32(c.esp + 0x44u);  // 0057C292 mov ecx, [esp+0x44]
    c.eax = c.ecx + c.ebp * 1;  // 0057C296 lea eax, [ecx+ebp*1]
loc_0057C299:
    c.edx = c.esp + 0x18u;  // 0057C299 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0057C29D push edx
    c.ecx = c.esp + 0x14u;  // 0057C29E lea ecx, [esp+0x14]
    W32(c.eax, c.esi);  // 0057C2A2 mov [eax], esi
    c.edi = c.edi + 1u;  // 0057C2A4 inc edi
    c.ebp = c.ebp + 0x4u;  // 0057C2A5 add ebp, 0x04
    CallAt(c, 0x00119BE0, 0x0057C2AD);  // 0057C2A8 call 0x00119BE0
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x18u;  // 0057C2AF lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0057C2B3 setnz bl
    CallAt(c, 0x0011D640, 0x0057C2BB);  // 0057C2B6 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057C2BD jz 0x0057C323
        Push(c, 0x82DDA8u);  // 0057C2BF push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 0057C2C4 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0057C2CD);  // 0057C2C8 call 0x0011EB50
        c.eax = c.esp + 0x1Cu;  // 0057C2CD lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0057C2D1 push eax
        c.ecx = c.esp + 0x14u;  // 0057C2D2 lea ecx, [esp+0x14]
        W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 0057C2D6 mov byte ptr [esp+0x5C], 0x01
        CallAt(c, 0x00119BE0, 0x0057C2E0);  // 0057C2DB call 0x00119BE0
        Push(c, 0x0u);  // 0057C2E0 push 0x00
        Push(c, 0x0u);  // 0057C2E2 push 0x00
        c.ecx = c.esp + 0x1Cu;  // 0057C2E4 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0057C2E8 push ecx
        Push(c, c.eax);  // 0057C2E9 push eax
        W8(c.esp + 0x68u, uint8_t(0x2u));  // 0057C2EA mov byte ptr [esp+0x68], 0x02
        CallAt(c, R32(0x9221D0u), 0x0057C2F5);  // 0057C2EF call [0x009221D0]
        c.esi = c.eax;  // 0057C2F5 mov esi, eax
        c.esp = c.esp + 0x10u;  // 0057C2F7 add esp, 0x10
        c.ecx = c.esp + 0x1Cu;  // 0057C2FA lea ecx, [esp+0x1C]
        W32(c.esp + 0x10u, c.esi);  // 0057C2FE mov [esp+0x10], esi
        W8(c.esp + 0x58u, uint8_t(0x1u));  // 0057C302 mov byte ptr [esp+0x58], 0x01
        CallAt(c, 0x0011D640, 0x0057C30C);  // 0057C307 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 0057C30C lea ecx, [esp+0x14]
        W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C310 mov byte ptr [esp+0x58], 0x00
        CallAt(c, 0x0011D640, 0x0057C31A);  // 0057C315 call 0x0011D640
        if (c.esi != 0xFFFFFFFFu) goto loc_0057C26E;  // 0057C31D jnz 0x0057C26E
    }
    c.edx = R32(c.esp + 0x4Cu);  // 0057C323 mov edx, [esp+0x4C]
    c.eax = 0u;  // 0057C327 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0057C32B setnle al
    if (c.eax == 0) goto loc_0057C777;  // 0057C330 jz 0x0057C777
    c.esi = 0u;  // 0057C336 xor esi, esi
    W32(c.esp + 0x10u, c.esi);  // 0057C338 mov [esp+0x10], esi
    c.edi = 0x1u;  // 0057C33C mov edi, 0x01
    goto loc_0057C347;  // 0057C341 jmp 0x0057C347
loc_0057C343:
    c.esi = R32(c.esp + 0x10u);  // 0057C343 mov esi, [esp+0x10]
loc_0057C347:
    c.eax = R32(c.esp + 0x4Cu);  // 0057C347 mov eax, [esp+0x4C]
    c.ebp = c.edi - 0x1u;  // 0057C34B lea ebp, [edi-0x01]
    if (c.ebp < c.eax) {  // 0057C350 jnb 0x0057C35A
        c.edx = R32(c.esp + 0x44u);  // 0057C352 mov edx, [esp+0x44]
        c.esi = c.esi + c.edx;  // 0057C356 add esi, edx
        goto loc_0057C36E;  // 0057C358 jmp 0x0057C36E
    }
    c.eax = c.edi + 0x3u;  // 0057C35A lea eax, [edi+0x03]
    Push(c, c.eax);  // 0057C35D push eax
    Push(c, c.edi);  // 0057C35E push edi
    c.ecx = c.esp + 0x4Cu;  // 0057C35F lea ecx, [esp+0x4C]
    CallAt(c, 0x0045C4A0, 0x0057C368);  // 0057C363 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x44u);  // 0057C368 mov ecx, [esp+0x44]
    c.esi = c.esi + c.ecx;  // 0057C36C add esi, ecx
loc_0057C36E:
    c.edx = c.esp + 0x1Cu;  // 0057C36E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0057C372 push edx
    c.ecx = c.esi;  // 0057C373 mov ecx, esi
    CallAt(c, 0x00119C90, 0x0057C37A);  // 0057C375 call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 0057C37D lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0057C381 setnz bl
    CallAt(c, 0x0011D640, 0x0057C389);  // 0057C384 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0057C753;  // 0057C38B jz 0x0057C753
    if (c.ebp >= R32(c.esp + 0x4Cu)) {  // 0057C395 jb 0x0057C3B0
        c.eax = c.edi + 0x3u;  // 0057C397 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0057C39A push eax
        Push(c, c.edi);  // 0057C39B push edi
        c.ecx = c.esp + 0x4Cu;  // 0057C39C lea ecx, [esp+0x4C]
        CallAt(c, 0x0045C4A0, 0x0057C3A5);  // 0057C3A0 call 0x0045C4A0
        c.ecx = R32(c.esp + 0x44u);  // 0057C3A5 mov ecx, [esp+0x44]
        c.edx = R32(c.esp + 0x10u);  // 0057C3A9 mov edx, [esp+0x10]
        c.esi = c.edx + c.ecx * 1;  // 0057C3AD lea esi, [edx+ecx*1]
    }
    c.ebp = R32(c.esp + 0x60u);  // 0057C3B0 mov ebp, [esp+0x60]
    Push(c, c.esi);  // 0057C3B4 push esi
    Push(c, c.ebp);  // 0057C3B5 push ebp
    CallAt(c, R32(0x922888u), 0x0057C3BC);  // 0057C3B6 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0057C3BC add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0057C3BF mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0057C3C4 push eax
    Push(c, c.ecx);  // 0057C3C5 push ecx
    c.eax = c.esp;  // 0057C3C6 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0057C3C8 mov [esp+0x48], esp
    W32(c.eax, c.ebp);  // 0057C3CC mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0057C3D3);  // 0057C3CE call 0x0011E570
    c.ecx = R32(c.esp + 0x54u);  // 0057C3D3 mov ecx, [esp+0x54]
    c.eax = c.edi - 0x1u;  // 0057C3D7 lea eax, [edi-0x01]
    c.esp = c.esp + 0x8u;  // 0057C3DA add esp, 0x08
    if (c.eax >= c.ecx) {  // 0057C3DF jb 0x0057C3FA
        c.eax = c.edi + 0x3u;  // 0057C3E1 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0057C3E4 push eax
        Push(c, c.edi);  // 0057C3E5 push edi
        c.ecx = c.esp + 0x4Cu;  // 0057C3E6 lea ecx, [esp+0x4C]
        CallAt(c, 0x0045C4A0, 0x0057C3EF);  // 0057C3EA call 0x0045C4A0
        c.ecx = R32(c.esp + 0x44u);  // 0057C3EF mov ecx, [esp+0x44]
        c.edx = R32(c.esp + 0x10u);  // 0057C3F3 mov edx, [esp+0x10]
        c.esi = c.edx + c.ecx * 1;  // 0057C3F7 lea esi, [edx+ecx*1]
    }
    c.eax = c.esp + 0x18u;  // 0057C3FA lea eax, [esp+0x18]
    Push(c, c.eax);  // 0057C3FE push eax
    c.ecx = c.esi;  // 0057C3FF mov ecx, esi
    CallAt(c, 0x00119C90, 0x0057C406);  // 0057C401 call 0x00119C90
    Push(c, 0x805E08u);  // 0057C406 push 0x805E08
    Push(c, c.eax);  // 0057C40B push eax
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 0057C40C mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011D7C0, 0x0057C416);  // 0057C411 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0057C416 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0057C419 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057C41D mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C41F mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0057C429);  // 0057C424 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057C42B jz 0x0057C434
        Push(c, 0x1u);  // 0057C42D push 0x01
        goto loc_0057C5B7;  // 0057C42F jmp 0x0057C5B7
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 0057C434 mov ecx, [esp+0x4C]
    c.eax = c.edi - 0x1u;  // 0057C438 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0057C43D jb 0x0057C458
        c.ecx = c.edi + 0x3u;  // 0057C43F lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0057C442 push ecx
        Push(c, c.edi);  // 0057C443 push edi
        c.ecx = c.esp + 0x4Cu;  // 0057C444 lea ecx, [esp+0x4C]
        CallAt(c, 0x0045C4A0, 0x0057C44D);  // 0057C448 call 0x0045C4A0
        c.edx = R32(c.esp + 0x44u);  // 0057C44D mov edx, [esp+0x44]
        c.eax = R32(c.esp + 0x10u);  // 0057C451 mov eax, [esp+0x10]
        c.esi = c.eax + c.edx * 1;  // 0057C455 lea esi, [eax+edx*1]
    }
    c.ecx = c.esp + 0x14u;  // 0057C458 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0057C45C push ecx
    c.ecx = c.esi;  // 0057C45D mov ecx, esi
    CallAt(c, 0x00119C90, 0x0057C464);  // 0057C45F call 0x00119C90
    Push(c, 0x805DFCu);  // 0057C464 push 0x805DFC
    Push(c, c.eax);  // 0057C469 push eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 0057C46A mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D7C0, 0x0057C474);  // 0057C46F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0057C474 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0057C477 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057C47B mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C47D mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0057C487);  // 0057C482 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057C489 jz 0x0057C492
        Push(c, 0x2u);  // 0057C48B push 0x02
        goto loc_0057C5B7;  // 0057C48D jmp 0x0057C5B7
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 0057C492 mov ecx, [esp+0x4C]
    c.eax = c.edi - 0x1u;  // 0057C496 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0057C49B jb 0x0057C4B6
        c.edx = c.edi + 0x3u;  // 0057C49D lea edx, [edi+0x03]
        Push(c, c.edx);  // 0057C4A0 push edx
        Push(c, c.edi);  // 0057C4A1 push edi
        c.ecx = c.esp + 0x4Cu;  // 0057C4A2 lea ecx, [esp+0x4C]
        CallAt(c, 0x0045C4A0, 0x0057C4AB);  // 0057C4A6 call 0x0045C4A0
        c.eax = R32(c.esp + 0x44u);  // 0057C4AB mov eax, [esp+0x44]
        c.ecx = R32(c.esp + 0x10u);  // 0057C4AF mov ecx, [esp+0x10]
        c.esi = c.ecx + c.eax * 1;  // 0057C4B3 lea esi, [ecx+eax*1]
    }
    c.edx = c.esp + 0x20u;  // 0057C4B6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0057C4BA push edx
    c.ecx = c.esi;  // 0057C4BB mov ecx, esi
    CallAt(c, 0x00119C90, 0x0057C4C2);  // 0057C4BD call 0x00119C90
    Push(c, 0x805DF0u);  // 0057C4C2 push 0x805DF0
    Push(c, c.eax);  // 0057C4C7 push eax
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 0057C4C8 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011D7C0, 0x0057C4D2);  // 0057C4CD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0057C4D2 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0057C4D5 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057C4D9 mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C4DB mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0057C4E5);  // 0057C4E0 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057C4E7 jz 0x0057C4F0
        Push(c, 0x3u);  // 0057C4E9 push 0x03
        goto loc_0057C5B7;  // 0057C4EB jmp 0x0057C5B7
    }
    c.eax = c.esp + 0x24u;  // 0057C4F0 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0057C4F4 push eax
    c.esi = c.edi - 0x1u;  // 0057C4F5 lea esi, [edi-0x01]
    Push(c, c.esi);  // 0057C4F8 push esi
    c.ecx = c.esp + 0x4Cu;  // 0057C4F9 lea ecx, [esp+0x4C]
    CallAt(c, 0x0045CEE0, 0x0057C502);  // 0057C4FD call 0x0045CEE0
    c.ecx = c.eax;  // 0057C502 mov ecx, eax
    CallAt(c, 0x00119C90, 0x0057C509);  // 0057C504 call 0x00119C90
    Push(c, 0x805DE4u);  // 0057C509 push 0x805DE4
    Push(c, c.eax);  // 0057C50E push eax
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 0057C50F mov byte ptr [esp+0x60], 0x06
    CallAt(c, 0x0011D7C0, 0x0057C519);  // 0057C514 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0057C519 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0057C51C lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057C520 mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C522 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0057C52C);  // 0057C527 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057C52E jz 0x0057C537
        Push(c, 0x4u);  // 0057C530 push 0x04
        goto loc_0057C5B7;  // 0057C532 jmp 0x0057C5B7
    }
    c.ecx = c.esp + 0x28u;  // 0057C537 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0057C53B push ecx
    Push(c, c.esi);  // 0057C53C push esi
    c.ecx = c.esp + 0x4Cu;  // 0057C53D lea ecx, [esp+0x4C]
    CallAt(c, 0x0045CEE0, 0x0057C546);  // 0057C541 call 0x0045CEE0
    c.ecx = c.eax;  // 0057C546 mov ecx, eax
    CallAt(c, 0x00119C90, 0x0057C54D);  // 0057C548 call 0x00119C90
    Push(c, 0x805DD8u);  // 0057C54D push 0x805DD8
    Push(c, c.eax);  // 0057C552 push eax
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 0057C553 mov byte ptr [esp+0x60], 0x07
    CallAt(c, 0x0011D7C0, 0x0057C55D);  // 0057C558 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0057C55D add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0057C560 lea ecx, [esp+0x28]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057C564 mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C566 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0057C570);  // 0057C56B call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057C572 jz 0x0057C578
        Push(c, 0x5u);  // 0057C574 push 0x05
        goto loc_0057C5B7;  // 0057C576 jmp 0x0057C5B7
    }
    c.edx = c.esp + 0x2Cu;  // 0057C578 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0057C57C push edx
    Push(c, c.esi);  // 0057C57D push esi
    c.ecx = c.esp + 0x4Cu;  // 0057C57E lea ecx, [esp+0x4C]
    CallAt(c, 0x0045CEE0, 0x0057C587);  // 0057C582 call 0x0045CEE0
    c.ecx = c.eax;  // 0057C587 mov ecx, eax
    CallAt(c, 0x00119C90, 0x0057C58E);  // 0057C589 call 0x00119C90
    Push(c, 0x805DC8u);  // 0057C58E push 0x805DC8
    Push(c, c.eax);  // 0057C593 push eax
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 0057C594 mov byte ptr [esp+0x60], 0x08
    CallAt(c, 0x0011D7C0, 0x0057C59E);  // 0057C599 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0057C59E add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0057C5A1 lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057C5A5 mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C5A7 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0057C5B1);  // 0057C5AC call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0057C5C6;  // 0057C5B3 jz 0x0057C5C6
    Push(c, 0x6u);  // 0057C5B5 push 0x06
loc_0057C5B7:
    Push(c, 0xAB47D9CAu);  // 0057C5B7 push 0xAB47D9CA
    Push(c, c.ebp);  // 0057C5BC push ebp
    CallAt(c, R32(0x9221B4u), 0x0057C5C3);  // 0057C5BD call [0x009221B4]
    c.esp = c.esp + 0xCu;  // 0057C5C3 add esp, 0x0C
loc_0057C5C6:
    c.ecx = R32(c.esp + 0x4Cu);  // 0057C5C6 mov ecx, [esp+0x4C]
    c.eax = c.edi - 0x1u;  // 0057C5CA lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 0057C5CF jnb 0x0057C5DE
        c.eax = R32(c.esp + 0x10u);  // 0057C5D1 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x44u);  // 0057C5D5 mov ecx, [esp+0x44]
        c.esi = c.eax + c.ecx * 1;  // 0057C5D9 lea esi, [eax+ecx*1]
        goto loc_0057C5F7;  // 0057C5DC jmp 0x0057C5F7
    }
    c.edx = c.edi + 0x3u;  // 0057C5DE lea edx, [edi+0x03]
    Push(c, c.edx);  // 0057C5E1 push edx
    Push(c, c.edi);  // 0057C5E2 push edi
    c.ecx = c.esp + 0x4Cu;  // 0057C5E3 lea ecx, [esp+0x4C]
    CallAt(c, 0x0045C4A0, 0x0057C5EC);  // 0057C5E7 call 0x0045C4A0
    c.eax = R32(c.esp + 0x44u);  // 0057C5EC mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x10u);  // 0057C5F0 mov ecx, [esp+0x10]
    c.esi = c.ecx + c.eax * 1;  // 0057C5F4 lea esi, [ecx+eax*1]
loc_0057C5F7:
    c.edx = c.esp + 0x30u;  // 0057C5F7 lea edx, [esp+0x30]
    c.ecx = c.esi;  // 0057C5FB mov ecx, esi
    Push(c, c.edx);  // 0057C5FD push edx
    CallAt(c, 0x00119C90, 0x0057C603);  // 0057C5FE call 0x00119C90
    Push(c, 0x805DB8u);  // 0057C603 push 0x805DB8
    Push(c, c.eax);  // 0057C608 push eax
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 0057C609 mov byte ptr [esp+0x60], 0x09
    CallAt(c, 0x0011D7C0, 0x0057C613);  // 0057C60E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0057C613 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 0057C616 lea ecx, [esp+0x30]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057C61A mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C61C mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0057C626);  // 0057C621 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057C628 jz 0x0057C640
        Push(c, 0x7u);  // 0057C62A push 0x07
        Push(c, 0xAB47D9CAu);  // 0057C62C push 0xAB47D9CA
        Push(c, c.ebp);  // 0057C631 push ebp
        CallAt(c, R32(0x9221B4u), 0x0057C638);  // 0057C632 call [0x009221B4]
        c.esp = c.esp + 0xCu;  // 0057C638 add esp, 0x0C
        goto loc_0057C753;  // 0057C63B jmp 0x0057C753
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 0057C640 mov ecx, [esp+0x4C]
    c.eax = c.edi - 0x1u;  // 0057C644 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0057C649 jb 0x0057C664
        c.eax = c.edi + 0x3u;  // 0057C64B lea eax, [edi+0x03]
        Push(c, c.eax);  // 0057C64E push eax
        Push(c, c.edi);  // 0057C64F push edi
        c.ecx = c.esp + 0x4Cu;  // 0057C650 lea ecx, [esp+0x4C]
        CallAt(c, 0x0045C4A0, 0x0057C659);  // 0057C654 call 0x0045C4A0
        c.ecx = R32(c.esp + 0x44u);  // 0057C659 mov ecx, [esp+0x44]
        c.edx = R32(c.esp + 0x10u);  // 0057C65D mov edx, [esp+0x10]
        c.esi = c.edx + c.ecx * 1;  // 0057C661 lea esi, [edx+ecx*1]
    }
    c.eax = c.esp + 0x34u;  // 0057C664 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0057C668 push eax
    c.ecx = c.esi;  // 0057C669 mov ecx, esi
    CallAt(c, 0x00119C90, 0x0057C670);  // 0057C66B call 0x00119C90
    Push(c, 0x805DACu);  // 0057C670 push 0x805DAC
    Push(c, c.eax);  // 0057C675 push eax
    W8(c.esp + 0x60u, uint8_t(0xAu));  // 0057C676 mov byte ptr [esp+0x60], 0x0A
    CallAt(c, 0x0011D7C0, 0x0057C680);  // 0057C67B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0057C680 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0057C683 lea ecx, [esp+0x34]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057C687 mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C689 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0057C693);  // 0057C68E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057C695 jz 0x0057C6AD
        Push(c, 0x8u);  // 0057C697 push 0x08
        Push(c, 0xAB47D9CAu);  // 0057C699 push 0xAB47D9CA
        Push(c, c.ebp);  // 0057C69E push ebp
        CallAt(c, R32(0x9221B4u), 0x0057C6A5);  // 0057C69F call [0x009221B4]
        c.esp = c.esp + 0xCu;  // 0057C6A5 add esp, 0x0C
        goto loc_0057C753;  // 0057C6A8 jmp 0x0057C753
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 0057C6AD mov ecx, [esp+0x4C]
    c.eax = c.edi - 0x1u;  // 0057C6B1 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0057C6B6 jb 0x0057C6D1
        c.ecx = c.edi + 0x3u;  // 0057C6B8 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0057C6BB push ecx
        Push(c, c.edi);  // 0057C6BC push edi
        c.ecx = c.esp + 0x4Cu;  // 0057C6BD lea ecx, [esp+0x4C]
        CallAt(c, 0x0045C4A0, 0x0057C6C6);  // 0057C6C1 call 0x0045C4A0
        c.edx = R32(c.esp + 0x44u);  // 0057C6C6 mov edx, [esp+0x44]
        c.eax = R32(c.esp + 0x10u);  // 0057C6CA mov eax, [esp+0x10]
        c.esi = c.eax + c.edx * 1;  // 0057C6CE lea esi, [eax+edx*1]
    }
    c.ecx = c.esp + 0x38u;  // 0057C6D1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0057C6D5 push ecx
    c.ecx = c.esi;  // 0057C6D6 mov ecx, esi
    CallAt(c, 0x00119C90, 0x0057C6DD);  // 0057C6D8 call 0x00119C90
    Push(c, 0x805D9Cu);  // 0057C6DD push 0x805D9C
    Push(c, c.eax);  // 0057C6E2 push eax
    W8(c.esp + 0x60u, uint8_t(0xBu));  // 0057C6E3 mov byte ptr [esp+0x60], 0x0B
    CallAt(c, 0x0011D7C0, 0x0057C6ED);  // 0057C6E8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0057C6ED add esp, 0x08
    c.ecx = c.esp + 0x38u;  // 0057C6F0 lea ecx, [esp+0x38]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057C6F4 mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C6F6 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0057C700);  // 0057C6FB call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057C702 jz 0x0057C717
        Push(c, 0x9u);  // 0057C704 push 0x09
        Push(c, 0xAB47D9CAu);  // 0057C706 push 0xAB47D9CA
        Push(c, c.ebp);  // 0057C70B push ebp
        CallAt(c, R32(0x9221B4u), 0x0057C712);  // 0057C70C call [0x009221B4]
        c.esp = c.esp + 0xCu;  // 0057C712 add esp, 0x0C
        goto loc_0057C753;  // 0057C715 jmp 0x0057C753
    }
    c.edx = c.esp + 0x3Cu;  // 0057C717 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0057C71B push edx
    c.eax = c.edi - 0x1u;  // 0057C71C lea eax, [edi-0x01]
    Push(c, c.eax);  // 0057C71F push eax
    c.ecx = c.esp + 0x4Cu;  // 0057C720 lea ecx, [esp+0x4C]
    CallAt(c, 0x0045CEE0, 0x0057C729);  // 0057C724 call 0x0045CEE0
    c.ecx = c.eax;  // 0057C729 mov ecx, eax
    CallAt(c, 0x00119C90, 0x0057C730);  // 0057C72B call 0x00119C90
    Push(c, c.eax);  // 0057C730 push eax
    Push(c, 0xF5F15F87u);  // 0057C731 push 0xF5F15F87
    Push(c, c.ebp);  // 0057C736 push ebp
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 0057C737 mov byte ptr [esp+0x64], 0x0C
    CallAt(c, R32(0x9221ACu), 0x0057C742);  // 0057C73C call [0x009221AC]
    c.esp = c.esp + 0xCu;  // 0057C742 add esp, 0x0C
    c.ecx = c.esp + 0x3Cu;  // 0057C745 lea ecx, [esp+0x3C]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0057C749 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0057C753);  // 0057C74E call 0x0011D640
loc_0057C753:
    c.esi = R32(c.esp + 0x10u);  // 0057C753 mov esi, [esp+0x10]
    c.edx = R32(c.esp + 0x4Cu);  // 0057C757 mov edx, [esp+0x4C]
    c.edi = c.edi + 1u;  // 0057C75B inc edi
    c.ecx = 0u;  // 0057C75C xor ecx, ecx
    c.esi = c.esi + 0x4u;  // 0057C75E add esi, 0x04
    c.eax = c.edi - 0x1u;  // 0057C761 lea eax, [edi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0057C766 setl cl
    W32(c.esp + 0x10u, c.esi);  // 0057C769 mov [esp+0x10], esi
    c.eax = c.ecx;  // 0057C76D mov eax, ecx
    if (c.eax != 0) goto loc_0057C343;  // 0057C771 jnz 0x0057C343
loc_0057C777:
    c.eax = R32(c.esp + 0x44u);  // 0057C777 mov eax, [esp+0x44]
    ua = c.eax;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0057C77D mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua == 0) goto loc_0057C790;  // 0057C785 jz 0x0057C790
    Push(c, c.eax);  // 0057C787 push eax
    CallAt(c, 0x002F5E10, 0x0057C78D);  // 0057C788 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0057C78D add esp, 0x04
loc_0057C790:
    c.ecx = R32(c.esp + 0x50u);  // 0057C790 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 0057C794 pop edi
    c.esi = Pop(c);  // 0057C795 pop esi
    c.ebp = Pop(c);  // 0057C796 pop ebp
    W32(c.fs_base, c.ecx);  // 0057C797 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057C79E pop ebx
    c.esp = c.esp + 0x4Cu;  // 0057C79F add esp, 0x4C
    return Ret(c);  // 0057C7A2 ret
}

// BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_lib_plane_explode_sec_b (00585F40): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotify (3 times), the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToRight, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, Scr_StartThread_ent_i_f_LIBEATOR ("lib_plane_explode_sec_b"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PhysicsLaunch, the script interface's Scr_RandomFloat (2 times), Scr_Wait, the script interface's Scr_QueueNotify, BroLvl_liberator_PlaneExplode, the script interface's Scr_RandomFloat, the script interface's ScrEnt_GetOrigin (2 times), Scr_StartThread_ent_ent_str_PROLOGUE ("lib_plane_explode_sec_b"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, the script interface's GScr_PhysicsLaunch, the script interface's Scr_RandomFloat (2 times), Scr_Wait, the script interface's Scr_QueueNotify, BroLvl_liberator_PlaneExplode, Scr_StartThread_ent_ent_PROLOGUE (notify hashes 0xFFFFFFFF, 0xA6289AC2, 0xE6F61FF2, 0x3F800000, 0x40C00000, 0x2706291F, 0x40A00000, 0x40800000); in an SEH frame, its script strings released
void BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_lib_plane_explode_sec_b(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00585F40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00585F46 push 0xFFFFFFFF
    Push(c, 0x34CC84u);  // 00585F48 push 0x34CC84
    Push(c, c.eax);  // 00585F4D push eax
    W32(c.fs_base, c.esp);  // 00585F4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 00585F55 sub esp, 0x54
    Push(c, c.ebx);  // 00585F58 push ebx
    c.ebx = R32(c.esp + 0x6Cu);  // 00585F59 mov ebx, [esp+0x6C]
    Push(c, c.esi);  // 00585F5D push esi
    Push(c, c.edi);  // 00585F5E push edi
    Push(c, c.ebx);  // 00585F5F push ebx
    CallAt(c, 0x0011DB20, 0x00585F65);  // 00585F60 call 0x0011DB20
    c.esi = c.eax;  // 00585F65 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00585F67 add esp, 0x04
    if (c.esi == 0) {  // 00585F6C jnz 0x00585F73
        c.esi = 0x922E94u;  // 00585F6E mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 00585F73 push 0xA6289AC2
    c.ecx = c.esi;  // 00585F78 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00585F7F);  // 00585F7A call 0x0011DB70
    if (c.eax == 0) {  // 00585F81 jnz 0x00585F90
        Push(c, c.eax);  // 00585F83 push eax
        Push(c, 0xA6289AC2u);  // 00585F84 push 0xA6289AC2
        c.ecx = c.esi;  // 00585F89 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00585F90);  // 00585F8B call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 00585F90 mov esi, [eax]
    Push(c, 0xE6F61FF2u);  // 00585F92 push 0xE6F61FF2
    Push(c, c.esi);  // 00585F97 push esi
    W32(c.esp + 0x7Cu, c.esi);  // 00585F98 mov [esp+0x7C], esi
    CallAt(c, R32(0x9221A4u), 0x00585FA2);  // 00585F9C call [0x009221A4]
    Push(c, 0xE6F61FF2u);  // 00585FA2 push 0xE6F61FF2
    Push(c, c.ebx);  // 00585FA7 push ebx
    CallAt(c, R32(0x9221A4u), 0x00585FAE);  // 00585FA8 call [0x009221A4]
    Push(c, 0xB6A4530u);  // 00585FAE push 0xB6A4530
    Push(c, c.esi);  // 00585FB3 push esi
    CallAt(c, R32(0x9221A4u), 0x00585FBA);  // 00585FB4 call [0x009221A4]
    LoadSS(c, 0, R32(0x922EB8u));  // 00585FBA movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x54u;  // 00585FC2 lea eax, [esp+0x54]
    Push(c, c.esi);  // 00585FC6 push esi
    Push(c, c.eax);  // 00585FC7 push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585FC8 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00585FCE movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00585FD4 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00585FDA movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00585FE0 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00585FE6 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922BA0u), 0x00585FF2);  // 00585FEC call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00585FF2 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00585FF4 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x68u, c.ecx);  // 00585FFC mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 00586000 mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 00586003 mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 00586007 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x68u;  // 0058600A lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0058600E push ecx
    c.edx = c.esp + 0x54u;  // 0058600F lea edx, [esp+0x54]
    Push(c, c.edx);  // 00586013 push edx
    W32(c.esp + 0x78u, c.eax);  // 00586014 mov [esp+0x78], eax
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00586018 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0058601E movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00586024 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x00586030);  // 0058602A call [0x00922290]
    c.eax = R32(c.esp + 0x58u);  // 00586030 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 00586034 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 00586038 mov edx, [esp+0x60]
    W32(c.esp + 0x70u, c.eax);  // 0058603C mov [esp+0x70], eax
    c.eax = c.esp + 0x7Cu;  // 00586040 lea eax, [esp+0x7C]
    Push(c, c.esi);  // 00586044 push esi
    Push(c, c.eax);  // 00586045 push eax
    W32(c.esp + 0x7Cu, c.ecx);  // 00586046 mov [esp+0x7C], ecx
    W32(c.esp + 0x80u, c.edx);  // 0058604A mov [esp+0x80], edx
    CallAt(c, R32(0x922BA0u), 0x00586057);  // 00586051 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00586057 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00586059 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x60u, c.ecx);  // 00586061 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 00586065 mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 00586068 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 0058606C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 0058606F lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00586073 push ecx
    c.edx = c.esp + 0x70u;  // 00586074 lea edx, [esp+0x70]
    Push(c, c.edx);  // 00586078 push edx
    W32(c.esp + 0x70u, c.eax);  // 00586079 mov [esp+0x70], eax
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0058607D movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00586083 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00586089 movss [esp+0x7C], xmm0
    CallAt(c, R32(0x92228Cu), 0x00586095);  // 0058608F call [0x0092228C]
    c.eax = R32(c.esp + 0x74u);  // 00586095 mov eax, [esp+0x74]
    c.ecx = R32(c.esp + 0x78u);  // 00586099 mov ecx, [esp+0x78]
    c.edx = R32(c.esp + 0x7Cu);  // 0058609D mov edx, [esp+0x7C]
    W32(c.esp + 0x68u, c.eax);  // 005860A1 mov [esp+0x68], eax
    c.eax = c.esp + 0x8Cu;  // 005860A5 lea eax, [esp+0x8C]
    Push(c, c.ebx);  // 005860AC push ebx
    Push(c, c.eax);  // 005860AD push eax
    W32(c.esp + 0x74u, c.ecx);  // 005860AE mov [esp+0x74], ecx
    W32(c.esp + 0x78u, c.edx);  // 005860B2 mov [esp+0x78], edx
    CallAt(c, R32(0x922B20u), 0x005860BC);  // 005860B6 call [0x00922B20]
    c.esp = c.esp + 0x40u;  // 005860BC add esp, 0x40
    Push(c, c.esi);  // 005860BF push esi
    CallAt(c, 0x0011DB20, 0x005860C5);  // 005860C0 call 0x0011DB20
    c.edi = c.eax;  // 005860C5 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005860C7 add esp, 0x04
    if (c.edi == 0) {  // 005860CC jnz 0x005860D3
        c.edi = 0x922E94u;  // 005860CE mov edi, 0x922E94
    }
    Push(c, 0x36B205u);  // 005860D3 push 0x36B205
    c.ecx = c.edi;  // 005860D8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005860DF);  // 005860DA call 0x0011DB70
    if (c.eax == 0) {  // 005860E1 jnz 0x005860F0
        Push(c, c.eax);  // 005860E3 push eax
        Push(c, 0x36B205u);  // 005860E4 push 0x36B205
        c.ecx = c.edi;  // 005860E9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005860F0);  // 005860EB call 0x0011EA10
    }
    Push(c, c.esi);  // 005860F0 push esi
    CallAt(c, 0x0011DB20, 0x005860F6);  // 005860F1 call 0x0011DB20
    c.edi = c.eax;  // 005860F6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005860F8 add esp, 0x04
    if (c.edi == 0) {  // 005860FD jnz 0x00586104
        c.edi = 0x922E94u;  // 005860FF mov edi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 00586104 push 0x6FA29A7
    c.ecx = c.edi;  // 00586109 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00586110);  // 0058610B call 0x0011DB70
    if (c.eax == 0) {  // 00586112 jnz 0x00586121
        Push(c, c.eax);  // 00586114 push eax
        Push(c, 0x6FA29A7u);  // 00586115 push 0x6FA29A7
        c.ecx = c.edi;  // 0058611A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00586121);  // 0058611C call 0x0011EA10
    }
    Push(c, c.esi);  // 00586121 push esi
    CallAt(c, 0x0011DB20, 0x00586127);  // 00586122 call 0x0011DB20
    c.edi = c.eax;  // 00586127 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00586129 add esp, 0x04
    if (c.edi == 0) {  // 0058612E jnz 0x00586135
        c.edi = 0x922E94u;  // 00586130 mov edi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 00586135 push 0x71A29A7
    c.ecx = c.edi;  // 0058613A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00586141);  // 0058613C call 0x0011DB70
    if (c.eax == 0) {  // 00586143 jnz 0x00586152
        Push(c, c.eax);  // 00586145 push eax
        Push(c, 0x71A29A7u);  // 00586146 push 0x71A29A7
        c.ecx = c.edi;  // 0058614B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00586152);  // 0058614D call 0x0011EA10
    }
    Push(c, c.esi);  // 00586152 push esi
    CallAt(c, 0x0011DB20, 0x00586158);  // 00586153 call 0x0011DB20
    c.edi = c.eax;  // 00586158 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0058615A add esp, 0x04
    if (c.edi == 0) {  // 0058615F jnz 0x00586166
        c.edi = 0x922E94u;  // 00586161 mov edi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 00586166 push 0x3B894C
    c.ecx = c.edi;  // 0058616B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00586172);  // 0058616D call 0x0011DB70
    if (c.eax == 0) {  // 00586174 jnz 0x00586183
        Push(c, c.eax);  // 00586176 push eax
        Push(c, 0x3B894Cu);  // 00586177 push 0x3B894C
        c.ecx = c.edi;  // 0058617C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00586183);  // 0058617E call 0x0011EA10
    }
    Push(c, 0x2u);  // 00586183 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0058618B);  // 00586185 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0058618B add esp, 0x04
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0058618E sub eax, 0x00
    if (ua == ub) goto loc_0058637B;  // 00586191 jz 0x0058637B
    c.eax = c.eax - 1u;  // 00586197 dec eax
    if (c.eax != 0) goto loc_00586672;  // 00586198 jnz 0x00586672
    LoadSS(c, 0, R32(0x7C4DA0u));  // 0058619E movss xmm0, dword ptr [0x007C4DA0]
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 005861A6 movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005861AC mulss xmm1, xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 005861B0 movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 005861B6 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005861BC mulss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 005861C0 movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 005861C6 movss xmm1, dword ptr [esp+0x48]
    c.ecx = c.esp + 0x54u;  // 005861CC lea ecx, [esp+0x54]
    Push(c, c.ebx);  // 005861D0 push ebx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005861D1 mulss xmm1, xmm0
    Push(c, c.ecx);  // 005861D5 push ecx
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 005861D6 movss [esp+0x44], xmm1
    CallAt(c, R32(0x922B20u), 0x005861E2);  // 005861DC call [0x00922B20]
    c.edx = R32(c.eax);  // 005861E2 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005861E4 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 005861E7 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 005861EB mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 005861EE movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x44u));  // 005861F4 addss xmm2, [esp+0x44]
    W32(c.esp + 0x54u, c.ecx);  // 005861FA mov [esp+0x54], ecx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 005861FE movss xmm1, dword ptr [esp+0x54]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x18u));  // 00586204 addss xmm1, [esp+0x18]
    W32(c.esp + 0x58u, c.edx);  // 0058620A mov [esp+0x58], edx
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0058620E movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00586214 addss xmm0, [esp+0x14]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0058621A movss [esp+0x58], xmm0
    c.xmm[0] = X86Xmm{};  // 00586220 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x58u);  // 00586223 mov edx, [esp+0x58]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00586227 movss [esp+0x54], xmm1
    c.ecx = R32(c.esp + 0x54u);  // 0058622D mov ecx, [esp+0x54]
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00586231 movss [esp+0x50], xmm2
    c.eax = R32(c.esp + 0x50u);  // 00586237 mov eax, [esp+0x50]
    W32(c.esp + 0x24u, c.ecx);  // 0058623B mov [esp+0x24], ecx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0058623F movss [esp+0x54], xmm0
    c.ecx = R32(c.esp + 0x54u);  // 00586245 mov ecx, [esp+0x54]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00586249 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x83F184u));  // 0058624F movss xmm0, dword ptr [0x0083F184]
    c.esp = c.esp + 0x4u;  // 00586257 add esp, 0x04
    W32(c.esp + 0x1Cu, c.eax);  // 0058625A mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x4Cu);  // 0058625E mov eax, [esp+0x4C]
    W32(c.esp + 0x24u, c.edx);  // 00586262 mov [esp+0x24], edx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00586266 movss [esp+0x54], xmm0
    c.edx = R32(c.esp + 0x54u);  // 0058626C mov edx, [esp+0x54]
    W32(c.esp + 0x2Cu, c.ecx);  // 00586270 mov [esp+0x2C], ecx
    c.ecx = c.esp;  // 00586274 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00586276 mov [esp+0x14], esp
    Push(c, 0x80618Cu);  // 0058627A push 0x80618C
    W32(c.esp + 0x2Cu, c.eax);  // 0058627F mov [esp+0x2C], eax
    W32(c.esp + 0x34u, c.edx);  // 00586283 mov [esp+0x34], edx
    CallAt(c, 0x0011EB50, 0x0058628C);  // 00586287 call 0x0011EB50
    Push(c, c.ecx);  // 0058628C push ecx
    c.eax = c.esp;  // 0058628D mov eax, esp
    W32(c.eax, c.esi);  // 0058628F mov [eax], esi
    c.eax = c.esp + 0x18u;  // 00586291 lea eax, [esp+0x18]
    W32(c.esp + 0x18u, c.esp);  // 00586295 mov [esp+0x18], esp
    Push(c, c.eax);  // 00586299 push eax
    CallAt(c, 0x0056F060, 0x0058629F);  // 0058629A call 0x0056F060
    Push(c, 0xCu);  // 0058629F push 0x0C
    CallAt(c, R32(0x922928u), 0x005862A7);  // 005862A1 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005862A7 add esp, 0x10
    if (c.eax != 0) {  // 005862AC jz 0x005862C0
        W32(c.eax, 0x7F5BA0u);  // 005862AE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57AEB0u);  // 005862B4 mov dword ptr [eax+0x04], 0x57AEB0
        W32(c.eax + 0x8u, c.ebx);  // 005862BB mov [eax+0x08], ebx
        goto loc_005862C2;  // 005862BE jmp 0x005862C2
    }
    c.eax = 0u;  // 005862C0 xor eax, eax
loc_005862C2:
    Push(c, 0x0u);  // 005862C2 push 0x00
    Push(c, c.eax);  // 005862C4 push eax
    Push(c, c.ebx);  // 005862C5 push ebx
    Push(c, 0x0u);  // 005862C6 push 0x00
    Push(c, 0x0u);  // 005862C8 push 0x00
    Push(c, 0x0u);  // 005862CA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005862D2);  // 005862CC call [0x0092216C]
    Push(c, 0x0u);  // 005862D2 push 0x00
    Push(c, 0x3F800000u);  // 005862D4 push 0x3F800000
    c.ecx = c.esp + 0x44u;  // 005862D9 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005862DD push ecx
    c.edx = c.esp + 0x3Cu;  // 005862DE lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005862E2 push edx
    Push(c, c.esi);  // 005862E3 push esi
    CallAt(c, R32(0x9228DCu), 0x005862EA);  // 005862E4 call [0x009228DC]
    Push(c, 0x3F800000u);  // 005862EA push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005862F5);  // 005862EF call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 005862F5 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005862FB fxch st1
    c.esp = c.esp + 0x30u;  // 005862FD add esp, 0x30
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00586300 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00586302 fstp st0
    if (da >= db) {  // 00586304 jb 0x0058634A
        Push(c, 0x40C00000u);  // 00586306 push 0x40C00000
        CallAt(c, R32(0x922230u), 0x00586311);  // 0058630B call [0x00922230]
        FstpF(c, c.esp);  // 00586311 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x00586319);  // 00586314 call 0x0011E4F0
        Push(c, 0x2706291Fu);  // 00586319 push 0x2706291F
        Push(c, c.ebx);  // 0058631E push ebx
        CallAt(c, R32(0x9221A4u), 0x00586325);  // 0058631F call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00586325 add esp, 0x08
        c.eax = c.esp;  // 00586328 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0058632A mov [esp+0x78], esp
        W32(c.eax, c.ebx);  // 0058632E mov [eax], ebx
        CallAt(c, 0x0057B1B0, 0x00586335);  // 00586330 call 0x0057B1B0
        c.esp = c.esp + 0x4u;  // 00586335 add esp, 0x04
        c.ecx = R32(c.esp + 0x60u);  // 00586338 mov ecx, [esp+0x60]
        W32(c.fs_base, c.ecx);  // 0058633C mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00586343 pop edi
        c.esi = Pop(c);  // 00586344 pop esi
        c.ebx = Pop(c);  // 00586345 pop ebx
        c.esp = c.esp + 0x60u;  // 00586346 add esp, 0x60
        return Ret(c);  // 00586349 ret
    }
    c.eax = R32(0x921E54u);  // 0058634A mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00586351 jz 0x00586368
        c.edx = R32(c.eax + 0x4u);  // 00586353 mov edx, [eax+0x04]
        c.ecx = c.esp + 0x74u;  // 00586356 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0058635A push ecx
        c.eax = c.eax + 0x4u;  // 0058635B add eax, 0x04
        Push(c, c.ecx);  // 0058635E push ecx
        c.ecx = c.esp;  // 0058635F mov ecx, esp
        W32(c.ecx, c.edx);  // 00586361 mov [ecx], edx
        goto loc_00586659;  // 00586363 jmp 0x00586659
    }
    c.ecx = c.esp + 0x74u;  // 00586368 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0058636C push ecx
    c.eax = 0u;  // 0058636D xor eax, eax
    c.edx = R32(c.eax);  // 0058636F mov edx, [eax]
    Push(c, c.ecx);  // 00586371 push ecx
    c.ecx = c.esp;  // 00586372 mov ecx, esp
    W32(c.ecx, c.edx);  // 00586374 mov [ecx], edx
    goto loc_00586659;  // 00586376 jmp 0x00586659
loc_0058637B:
    c.xmm[0] = X86Xmm{};  // 0058637B xorps xmm0, xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0058637E movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 00586384 mov eax, [esp+0x48]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00586388 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0058638E movss xmm0, dword ptr [0x0083EB20]
    c.ecx = R32(c.esp + 0x4Cu);  // 00586396 mov ecx, [esp+0x4C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0058639A movss [esp+0x50], xmm0
    c.edx = R32(c.esp + 0x50u);  // 005863A0 mov edx, [esp+0x50]
    Push(c, 0x3F800000u);  // 005863A4 push 0x3F800000
    W32(c.esp + 0x28u, c.eax);  // 005863A9 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.ecx);  // 005863AD mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 005863B1 mov [esp+0x30], edx
    CallAt(c, R32(0x922230u), 0x005863BB);  // 005863B5 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 005863BB fld [0x0083EB24]
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 005863C1 movss xmm1, dword ptr [esp+0x3C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005863C7 fxch st1
    c.esp = c.esp + 0x4u;  // 005863C9 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005863CC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005863CE fstp st0
    Push(c, c.ebx);  // 005863D0 push ebx
    if (da >= db) {  // 005863D1 jb 0x0058647B
        LoadSS(c, 0, R32(0x7C4DA0u));  // 005863D7 movss xmm0, dword ptr [0x007C4DA0]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005863DF mulss xmm1, xmm0
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 005863E3 movss [esp+0x14], xmm1
        LoadSS(c, 1, R32(c.esp + 0x38u));  // 005863E9 movss xmm1, dword ptr [esp+0x38]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005863EF mulss xmm1, xmm0
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 005863F3 movss [esp+0x10], xmm1
        LoadSS(c, 1, R32(c.esp + 0x34u));  // 005863F9 movss xmm1, dword ptr [esp+0x34]
        c.eax = c.esp + 0x58u;  // 005863FF lea eax, [esp+0x58]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00586403 mulss xmm1, xmm0
        Push(c, c.eax);  // 00586407 push eax
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00586408 movss [esp+0x44], xmm1
        CallAt(c, R32(0x922B20u), 0x00586414);  // 0058640E call [0x00922B20]
        c.ecx = R32(c.eax);  // 00586414 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00586416 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00586419 mov eax, [eax+0x08]
        W32(c.esp + 0x50u, c.ecx);  // 0058641C mov [esp+0x50], ecx
        LoadSS(c, 2, R32(c.esp + 0x50u));  // 00586420 movss xmm2, dword ptr [esp+0x50]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x44u));  // 00586426 addss xmm2, [esp+0x44]
        W32(c.esp + 0x54u, c.edx);  // 0058642C mov [esp+0x54], edx
        LoadSS(c, 1, R32(c.esp + 0x54u));  // 00586430 movss xmm1, dword ptr [esp+0x54]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 00586436 addss xmm1, [esp+0x14]
        W32(c.esp + 0x58u, c.eax);  // 0058643C mov [esp+0x58], eax
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 00586440 movss xmm0, dword ptr [esp+0x58]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 00586446 addss xmm0, [esp+0x18]
        W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0058644C movss [esp+0x50], xmm2
        c.ecx = R32(c.esp + 0x50u);  // 00586452 mov ecx, [esp+0x50]
        W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00586456 movss [esp+0x54], xmm1
        c.edx = R32(c.esp + 0x54u);  // 0058645C mov edx, [esp+0x54]
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00586460 movss [esp+0x58], xmm0
        c.eax = R32(c.esp + 0x58u);  // 00586466 mov eax, [esp+0x58]
        W32(c.esp + 0x20u, c.ecx);  // 0058646A mov [esp+0x20], ecx
        W32(c.esp + 0x24u, c.edx);  // 0058646E mov [esp+0x24], edx
        W32(c.esp + 0x28u, c.eax);  // 00586472 mov [esp+0x28], eax
        goto loc_0058651A;  // 00586476 jmp 0x0058651A
    }
    LoadSS(c, 0, R32(0x7F4EE8u));  // 0058647B movss xmm0, dword ptr [0x007F4EE8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00586483 mulss xmm1, xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00586487 movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0058648D movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00586493 mulss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00586497 movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0058649D movss xmm1, dword ptr [esp+0x34]
    c.ecx = c.esp + 0x58u;  // 005864A3 lea ecx, [esp+0x58]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005864A7 mulss xmm1, xmm0
    Push(c, c.ecx);  // 005864AB push ecx
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 005864AC movss [esp+0x44], xmm1
    CallAt(c, R32(0x922B20u), 0x005864B8);  // 005864B2 call [0x00922B20]
    c.edx = R32(c.eax);  // 005864B8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005864BA mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 005864BD mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 005864C1 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 005864C4 movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x44u));  // 005864CA addss xmm2, [esp+0x44]
    W32(c.esp + 0x54u, c.ecx);  // 005864D0 mov [esp+0x54], ecx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 005864D4 movss xmm1, dword ptr [esp+0x54]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 005864DA addss xmm1, [esp+0x14]
    W32(c.esp + 0x58u, c.edx);  // 005864E0 mov [esp+0x58], edx
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 005864E4 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 005864EA addss xmm0, [esp+0x18]
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 005864F0 movss [esp+0x50], xmm2
    c.eax = R32(c.esp + 0x50u);  // 005864F6 mov eax, [esp+0x50]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 005864FA movss [esp+0x54], xmm1
    c.ecx = R32(c.esp + 0x54u);  // 00586500 mov ecx, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00586504 movss [esp+0x58], xmm0
    c.edx = R32(c.esp + 0x58u);  // 0058650A mov edx, [esp+0x58]
    W32(c.esp + 0x20u, c.eax);  // 0058650E mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.ecx);  // 00586512 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 00586516 mov [esp+0x28], edx
loc_0058651A:
    c.eax = R32(0x921E54u);  // 0058651A mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0058651F add esp, 0x08
    if (c.eax != 0) {  // 00586524 jz 0x0058652B
        c.edi = c.eax + 0x4u;  // 00586526 lea edi, [eax+0x04]
        goto loc_0058652D;  // 00586529 jmp 0x0058652D
    }
    c.edi = 0u;  // 0058652B xor edi, edi
loc_0058652D:
    Push(c, 0x80618Cu);  // 0058652D push 0x80618C
    c.ecx = c.esp + 0x18u;  // 00586532 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0058653B);  // 00586536 call 0x0011EB50
    Push(c, c.eax);  // 0058653B push eax
    c.eax = c.esp + 0x78u;  // 0058653C lea eax, [esp+0x78]
    Push(c, c.eax);  // 00586540 push eax
    Push(c, c.ecx);  // 00586541 push ecx
    c.ecx = R32(c.edi);  // 00586542 mov ecx, [edi]
    c.eax = c.esp;  // 00586544 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00586546 mov [esp+0x1C], esp
    Push(c, 0x577580u);  // 0058654A push 0x577580
    Push(c, 0x0u);  // 0058654F push 0x00
    Push(c, 0x0u);  // 00586551 push 0x00
    Push(c, 0x0u);  // 00586553 push 0x00
    Push(c, 0x0u);  // 00586555 push 0x00
    W32(c.esp + 0x88u, 0x0u);  // 00586557 mov dword ptr [esp+0x88], 0x00
    W32(c.eax, c.ecx);  // 00586562 mov [eax], ecx
    CallAt(c, 0x0045B3B0, 0x00586569);  // 00586564 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00586569 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0058656C lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00586570 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0058657D);  // 00586578 call 0x0011D640
    Push(c, 0xCu);  // 0058657D push 0x0C
    CallAt(c, R32(0x922928u), 0x00586585);  // 0058657F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00586585 add esp, 0x04
    if (c.eax != 0) {  // 0058658A jz 0x0058659E
        W32(c.eax, 0x7F5BA0u);  // 0058658C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57AEB0u);  // 00586592 mov dword ptr [eax+0x04], 0x57AEB0
        W32(c.eax + 0x8u, c.ebx);  // 00586599 mov [eax+0x08], ebx
        goto loc_005865A0;  // 0058659C jmp 0x005865A0
    }
    c.eax = 0u;  // 0058659E xor eax, eax
loc_005865A0:
    Push(c, 0x0u);  // 005865A0 push 0x00
    Push(c, c.eax);  // 005865A2 push eax
    Push(c, c.ebx);  // 005865A3 push ebx
    Push(c, 0x0u);  // 005865A4 push 0x00
    Push(c, 0x0u);  // 005865A6 push 0x00
    Push(c, 0x0u);  // 005865A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005865B0);  // 005865AA call [0x0092216C]
    Push(c, 0x40A00000u);  // 005865B0 push 0x40A00000
    CallAt(c, R32(0x922230u), 0x005865BB);  // 005865B5 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005865BB fadd [0x0083EB20]
    Push(c, 0x0u);  // 005865C1 push 0x00
    c.eax = c.esp + 0x44u;  // 005865C3 lea eax, [esp+0x44]
    FstpF(c, c.esp + 0x30u);  // 005865C7 fstp [esp+0x30]
    c.edx = R32(c.esp + 0x30u);  // 005865CB mov edx, [esp+0x30]
    Push(c, c.edx);  // 005865CF push edx
    Push(c, c.eax);  // 005865D0 push eax
    c.ecx = c.esp + 0x40u;  // 005865D1 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005865D5 push ecx
    Push(c, c.esi);  // 005865D6 push esi
    CallAt(c, R32(0x9228DCu), 0x005865DD);  // 005865D7 call [0x009228DC]
    Push(c, 0x3F800000u);  // 005865DD push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005865E8);  // 005865E2 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 005865E8 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005865EE fxch st1
    c.esp = c.esp + 0x34u;  // 005865F0 add esp, 0x34
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005865F3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005865F5 fstp st0
    if (da >= db) {  // 005865F7 jb 0x0058663D
        Push(c, 0x40800000u);  // 005865F9 push 0x40800000
        CallAt(c, R32(0x922230u), 0x00586604);  // 005865FE call [0x00922230]
        FstpF(c, c.esp);  // 00586604 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x0058660C);  // 00586607 call 0x0011E4F0
        Push(c, 0x2706291Fu);  // 0058660C push 0x2706291F
        Push(c, c.ebx);  // 00586611 push ebx
        CallAt(c, R32(0x9221A4u), 0x00586618);  // 00586612 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00586618 add esp, 0x08
        c.eax = c.esp;  // 0058661B mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0058661D mov [esp+0x78], esp
        W32(c.eax, c.ebx);  // 00586621 mov [eax], ebx
        CallAt(c, 0x0057B1B0, 0x00586628);  // 00586623 call 0x0057B1B0
        c.esp = c.esp + 0x4u;  // 00586628 add esp, 0x04
        c.ecx = R32(c.esp + 0x60u);  // 0058662B mov ecx, [esp+0x60]
        W32(c.fs_base, c.ecx);  // 0058662F mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00586636 pop edi
        c.esi = Pop(c);  // 00586637 pop esi
        c.ebx = Pop(c);  // 00586638 pop ebx
        c.esp = c.esp + 0x60u;  // 00586639 add esp, 0x60
        return Ret(c);  // 0058663C ret
    }
    c.eax = R32(0x921E54u);  // 0058663D mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00586644 jz 0x0058664B
        c.eax = c.eax + 0x4u;  // 00586646 add eax, 0x04
        goto loc_0058664D;  // 00586649 jmp 0x0058664D
    }
    c.eax = 0u;  // 0058664B xor eax, eax
loc_0058664D:
    c.eax = R32(c.eax);  // 0058664D mov eax, [eax]
    c.edx = c.esp + 0x74u;  // 0058664F lea edx, [esp+0x74]
    Push(c, c.edx);  // 00586653 push edx
    Push(c, c.ecx);  // 00586654 push ecx
    c.ecx = c.esp;  // 00586655 mov ecx, esp
    W32(c.ecx, c.eax);  // 00586657 mov [ecx], eax
loc_00586659:
    W32(c.esp + 0x18u, c.esp);  // 00586659 mov [esp+0x18], esp
    Push(c, 0x57B060u);  // 0058665D push 0x57B060
    Push(c, 0x0u);  // 00586662 push 0x00
    Push(c, 0x0u);  // 00586664 push 0x00
    Push(c, 0x0u);  // 00586666 push 0x00
    Push(c, 0x0u);  // 00586668 push 0x00
    CallAt(c, 0x0045A6D0, 0x0058666F);  // 0058666A call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0058666F add esp, 0x1C
loc_00586672:
    c.ecx = R32(c.esp + 0x60u);  // 00586672 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 00586676 pop edi
    c.esi = Pop(c);  // 00586677 pop esi
    W32(c.fs_base, c.ecx);  // 00586678 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0058667F pop ebx
    c.esp = c.esp + 0x60u;  // 00586680 add esp, 0x60
    return Ret(c);  // 00586683 ret
}

// BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_forgoing_friendly_fire (00593110): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_EndOn, the script interface's Ent_Set29C, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetGroupname (4 times), BroLvl_liberator_SendMessageD (" forgoing friendly fire"), ScrField_hefb05f93_LIBEATOR_56B940 (2 times), the script interface's ScrEnt_GetMaxhealth (2 times), ScrField_hefb05f93_LIBEATOR_56B940, ScrField_7827B39E_LIBEATOR, BroLvl_liberator_Fw190Attack, ScrField_hefb05f93_LIBEATOR_56B940 (2 times), ScrField_890B89DE_LIBEATOR, Scr_StartThreadFunctor1, ScrField_7827B39E_LIBEATOR, BroLvl_liberator_FighterExplode, ScrField_hefb05f93_LIBEATOR_56B940 (2 times), ScrField_890B89DE_LIBEATOR, the script interface's ScrEnt_GetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940 (2 times), BroLvl_liberator_Call922230, Scr_StartThreadFunctor1, ScrField_890B89DE_LIBEATOR (2 times), ScrField_9EAB50E1_LIBEATOR (2 times), BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_forgoing_friendly_fire(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00593110 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00593116 push 0xFFFFFFFF
    Push(c, 0x34CE58u);  // 00593118 push 0x34CE58
    Push(c, c.eax);  // 0059311D push eax
    W32(c.fs_base, c.esp);  // 0059311E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00593125 sub esp, 0x14
    Push(c, c.ebx);  // 00593128 push ebx
    Push(c, c.ebp);  // 00593129 push ebp
    Push(c, c.esi);  // 0059312A push esi
    c.esi = R32(c.esp + 0x30u);  // 0059312B mov esi, [esp+0x30]
    Push(c, c.edi);  // 0059312F push edi
    Push(c, c.esi);  // 00593130 push esi
    CallAt(c, 0x0011DB20, 0x00593136);  // 00593131 call 0x0011DB20
    c.edi = c.eax;  // 00593136 mov edi, eax
    c.ebx = 0u;  // 00593138 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0059313A add esp, 0x04
    if (c.edi == c.ebx) {  // 0059313F jnz 0x00593146
        c.edi = 0x922E94u;  // 00593141 mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 00593146 push 0xA6289AC2
    c.ecx = c.edi;  // 0059314B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00593152);  // 0059314D call 0x0011DB70
    if (c.eax == c.ebx) {  // 00593154 jnz 0x00593163
        Push(c, c.ebx);  // 00593156 push ebx
        Push(c, 0xA6289AC2u);  // 00593157 push 0xA6289AC2
        c.ecx = c.edi;  // 0059315C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00593163);  // 0059315E call 0x0011EA10
    }
    c.ebp = R32(c.eax);  // 00593163 mov ebp, [eax]
    c.eax = R32(0x922EC0u);  // 00593165 mov eax, [0x00922EC0]
    Push(c, c.esi);  // 0059316A push esi
    W32(c.esp + 0x18u, c.eax);  // 0059316B mov [esp+0x18], eax
    W32(c.esp + 0x14u, c.ebx);  // 0059316F mov [esp+0x14], ebx
    CallAt(c, 0x0011DB20, 0x00593178);  // 00593173 call 0x0011DB20
    c.edi = c.eax;  // 00593178 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059317A add esp, 0x04
    if (c.edi == c.ebx) {  // 0059317F jnz 0x00593186
        c.edi = 0x922E94u;  // 00593181 mov edi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 00593186 push 0x890B89DE
    c.ecx = c.edi;  // 0059318B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00593192);  // 0059318D call 0x0011DB70
    if (c.eax == c.ebx) {  // 00593194 jnz 0x005931A8
        c.eax = R32(0x922EC0u);  // 00593196 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059319B push eax
        Push(c, 0x890B89DEu);  // 0059319C push 0x890B89DE
        c.ecx = c.edi;  // 005931A1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005931A8);  // 005931A3 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 005931A8 mov ecx, [eax]
    Push(c, 0x6730AE8u);  // 005931AA push 0x6730AE8
    Push(c, c.esi);  // 005931AF push esi
    W32(c.esp + 0x28u, c.ecx);  // 005931B0 mov [esp+0x28], ecx
    CallAt(c, R32(0x922188u), 0x005931BA);  // 005931B4 call [0x00922188]
    Push(c, 0x1u);  // 005931BA push 0x01
    Push(c, c.esi);  // 005931BC push esi
    CallAt(c, R32(0x92255Cu), 0x005931C3);  // 005931BD call [0x0092255C]
    c.esp = c.esp + 0x10u;  // 005931C3 add esp, 0x10
    c.edx = c.esp + 0x10u;  // 005931C6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005931CA push edx
    c.ecx = c.esp + 0x18u;  // 005931CB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005931CF push ecx
    c.eax = 0xCE270885u;  // 005931D0 mov eax, 0xCE270885
    Push(c, c.eax);  // 005931D5 push eax
    Push(c, c.ecx);  // 005931D6 push ecx
    c.eax = c.esp;  // 005931D7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005931D9 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005931DD mov [eax], esi
    CallAt(c, 0x0045CF40, 0x005931E4);  // 005931DF call 0x0045CF40
    Push(c, c.ebp);  // 005931E4 push ebp
    CallAt(c, 0x0011DB20, 0x005931EA);  // 005931E5 call 0x0011DB20
    c.edi = c.eax;  // 005931EA mov edi, eax
    c.esp = c.esp + 0x14u;  // 005931EC add esp, 0x14
    if (c.edi == c.ebx) {  // 005931F1 jnz 0x005931F8
        c.edi = 0x922E94u;  // 005931F3 mov edi, 0x922E94
    }
    Push(c, 0x49AA371Au);  // 005931F8 push 0x49AA371A
    c.ecx = c.edi;  // 005931FD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00593204);  // 005931FF call 0x0011DB70
    if (c.eax == c.ebx) {  // 00593206 jnz 0x00593215
        Push(c, c.ebx);  // 00593208 push ebx
        Push(c, 0x49AA371Au);  // 00593209 push 0x49AA371A
        c.ecx = c.edi;  // 0059320E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00593215);  // 00593210 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 00593215 mov edx, [esp+0x10]
    W32(c.eax, c.edx);  // 00593219 mov [eax], edx
    c.eax = c.esp + 0x1Cu;  // 0059321B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0059321F push eax
    c.ecx = c.esp + 0x38u;  // 00593220 lea ecx, [esp+0x38]
    CallAt(c, 0x0011A030, 0x00593229);  // 00593224 call 0x0011A030
    c.edi = c.eax;  // 00593229 mov edi, eax
    c.ecx = c.esp + 0x18u;  // 0059322B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059322F push ecx
    c.ecx = c.esp + 0x14u;  // 00593230 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 00593234 mov [esp+0x30], ebx
    CallAt(c, 0x0011A030, 0x0059323D);  // 00593238 call 0x0011A030
    Push(c, c.edi);  // 0059323D push edi
    Push(c, c.eax);  // 0059323E push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0059323F mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D820, 0x00593249);  // 00593244 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00593249 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0059324C lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00593250 mov bl, al
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00593252 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0059325C);  // 00593257 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0059325C or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 0059325F lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edi);  // 00593263 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0059326C);  // 00593267 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0059326E jz 0x005932D8
        c.edx = c.esp + 0x18u;  // 00593270 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00593274 push edx
        c.ecx = c.esp + 0x38u;  // 00593275 lea ecx, [esp+0x38]
        CallAt(c, 0x0011A030, 0x0059327E);  // 00593279 call 0x0011A030
        c.esi = c.eax;  // 0059327E mov esi, eax
        c.eax = c.esp + 0x1Cu;  // 00593280 lea eax, [esp+0x1C]
        c.ebx = 0x2u;  // 00593284 mov ebx, 0x02
        Push(c, c.eax);  // 00593289 push eax
        c.ecx = c.esp + 0x14u;  // 0059328A lea ecx, [esp+0x14]
        W32(c.esp + 0x30u, c.ebx);  // 0059328E mov [esp+0x30], ebx
        CallAt(c, 0x0011A030, 0x00593297);  // 00593292 call 0x0011A030
        Push(c, 0x806264u);  // 00593297 push 0x806264
        Push(c, c.esi);  // 0059329C push esi
        Push(c, c.eax);  // 0059329D push eax
        W8(c.esp + 0x38u, uint8_t(0x3u));  // 0059329E mov byte ptr [esp+0x38], 0x03
        CallAt(c, 0x005B4960, 0x005932A8);  // 005932A3 call 0x005B4960
        c.esp = c.esp + 0xCu;  // 005932A8 add esp, 0x0C
        c.ecx = c.esp + 0x1Cu;  // 005932AB lea ecx, [esp+0x1C]
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005932AF mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x005932B8);  // 005932B3 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 005932B8 lea ecx, [esp+0x18]
        W32(c.esp + 0x2Cu, c.edi);  // 005932BC mov [esp+0x2C], edi
        CallAt(c, 0x0011D640, 0x005932C5);  // 005932C0 call 0x0011D640
        c.ecx = R32(c.esp + 0x24u);  // 005932C5 mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 005932C9 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 005932D0 pop edi
        c.esi = Pop(c);  // 005932D1 pop esi
        c.ebp = Pop(c);  // 005932D2 pop ebp
        c.ebx = Pop(c);  // 005932D3 pop ebx
        c.esp = c.esp + 0x20u;  // 005932D4 add esp, 0x20
        return Ret(c);  // 005932D7 ret
    }
    Push(c, c.ecx);  // 005932D8 push ecx
    c.eax = c.esp;  // 005932D9 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005932DB mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005932DF mov [eax], esi
    CallAt(c, 0x0056B940, 0x005932E6);  // 005932E1 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 005932E6 movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 005932EA mov eax, esp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005932EC movss [esp+0x38], xmm0
    W32(c.esp + 0x20u, c.esp);  // 005932F2 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005932F6 mov [eax], esi
    CallAt(c, 0x0056B940, 0x005932FD);  // 005932F8 call 0x0056B940
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 005932FD cvtsi2ss xmm1, [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00593303 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00593309 subss xmm0, xmm1
    Push(c, c.esi);  // 0059330D push esi
    W32(c.eax, c.xmm[0].u[0]);  // 0059330E movss [eax], xmm0
    CallAt(c, R32(0x922C30u), 0x00593318);  // 00593312 call [0x00922C30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00593318 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECA4u));  // 0059331C mulss xmm0, [0x0083ECA4]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00593324 movss [esp+0x3C], xmm0
    c.edi = R32(c.esp + 0x3Cu);  // 0059332A mov edi, [esp+0x3C]
    Push(c, c.esi);  // 0059332E push esi
    W32(c.esp + 0x24u, c.edi);  // 0059332F mov [esp+0x24], edi
    CallAt(c, R32(0x922C30u), 0x00593339);  // 00593333 call [0x00922C30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00593339 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC3Cu));  // 0059333D mulss xmm0, [0x0083EC3C]
    c.esp = c.esp + 0x8u;  // 00593345 add esp, 0x08
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00593348 movss [esp+0x38], xmm0
    c.ebx = R32(c.esp + 0x38u);  // 0059334E mov ebx, [esp+0x38]
    c.eax = c.esp;  // 00593352 mov eax, esp
    W32(c.esp + 0x18u, c.ebx);  // 00593354 mov [esp+0x18], ebx
    W32(c.esp + 0x38u, c.esp);  // 00593358 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0059335C mov [eax], esi
    CallAt(c, 0x0056B940, 0x00593363);  // 0059335E call 0x0056B940
    c.ecx = R32(c.eax);  // 00593363 mov ecx, [eax]
    LoadSS(c, 0, R32(0x83EB20u));  // 00593365 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 0059336D add esp, 0x04
    W32(c.esp + 0x34u, c.ecx);  // 00593370 mov [esp+0x34], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x34u)) {  // 00593379 jbe 0x00593382
        c.eax = 0x1u;  // 0059337B mov eax, 0x01
        goto loc_00593384;  // 00593380 jmp 0x00593384
    }
    c.eax = 0u;  // 00593382 xor eax, eax
loc_00593384:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00593384 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0059338F lahf
    Push(c, c.ecx);  // 00593390 push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x38u, c.esp);  // 00593394 mov [esp+0x38], esp
    c.eax = c.esp;  // 00593398 mov eax, esp
    if (EvenParity(ua & ub)) {  // 0059339A jnp 0x005933D4
        W32(c.eax, c.ebp);  // 0059339C mov [eax], ebp
        CallAt(c, 0x0056A930, 0x005933A3);  // 0059339E call 0x0056A930
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005933A3 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 005933A5 add esp, 0x04
        if ((c.ecx & 0xFF) != 0) goto loc_00593671;  // 005933AA jnz 0x00593671
        Push(c, c.ecx);  // 005933B0 push ecx
        c.eax = c.esp;  // 005933B1 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 005933B3 mov [esp+0x38], esp
        W32(c.eax, c.esi);  // 005933B7 mov [eax], esi
        CallAt(c, 0x00590EB0, 0x005933BE);  // 005933B9 call 0x00590EB0
        c.esp = c.esp + 0x4u;  // 005933BE add esp, 0x04
        c.ecx = R32(c.esp + 0x24u);  // 005933C1 mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 005933C5 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 005933CC pop edi
        c.esi = Pop(c);  // 005933CD pop esi
        c.ebp = Pop(c);  // 005933CE pop ebp
        c.ebx = Pop(c);  // 005933CF pop ebx
        c.esp = c.esp + 0x20u;  // 005933D0 add esp, 0x20
        return Ret(c);  // 005933D3 ret
    }
    W32(c.eax, c.esi);  // 005933D4 mov [eax], esi
    CallAt(c, 0x0056B940, 0x005933DB);  // 005933D6 call 0x0056B940
    c.edx = R32(c.eax);  // 005933DB mov edx, [eax]
    W32(c.esp + 0x38u, c.edi);  // 005933DD mov [esp+0x38], edi
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005933E1 movss xmm0, dword ptr [esp+0x38]
    c.esp = c.esp + 0x4u;  // 005933E7 add esp, 0x04
    W32(c.esp + 0x1Cu, c.edx);  // 005933EA mov [esp+0x1C], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 005933F3 jbe 0x005933FC
        c.eax = 0x1u;  // 005933F5 mov eax, 0x01
        goto loc_005933FE;  // 005933FA jmp 0x005933FE
    }
    c.eax = 0u;  // 005933FC xor eax, eax
loc_005933FE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005933FE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00593409 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059348E;  // 0059340D jnp 0x0059348E
    Push(c, c.ecx);  // 0059340F push ecx
    c.eax = c.esp;  // 00593410 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00593412 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00593416 mov [eax], esi
    CallAt(c, 0x0056B940, 0x0059341D);  // 00593418 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 0059341D movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 00593421 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(0x83EB20u))) goto loc_0059348E;  // 0059342B jb 0x0059348E
    Push(c, c.ecx);  // 0059342D push ecx
    c.eax = c.esp;  // 0059342E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00593430 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00593434 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x0059343B);  // 00593436 call 0x0056BAF0
    W32(c.esp + 0x38u, c.esp);  // 0059343B mov [esp+0x38], esp
    W32(c.eax, 0x2u);  // 0059343F mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 00593445 mov eax, esp
    Push(c, 0x570460u);  // 00593447 push 0x570460
    Push(c, 0x0u);  // 0059344C push 0x00
    Push(c, 0x0u);  // 0059344E push 0x00
    Push(c, 0x0u);  // 00593450 push 0x00
    Push(c, 0x0u);  // 00593452 push 0x00
    W32(c.eax, c.esi);  // 00593454 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0059345B);  // 00593456 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 0059345B add esp, 0x14
    c.eax = c.esp;  // 0059345E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00593460 mov [esp+0x38], esp
    W32(c.eax, c.ebp);  // 00593464 mov [eax], ebp
    CallAt(c, 0x0056A930, 0x0059346B);  // 00593466 call 0x0056A930
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0059346B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0059346D add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00593671;  // 00593472 jnz 0x00593671
    Push(c, c.ecx);  // 00593478 push ecx
    c.eax = c.esp;  // 00593479 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0059347B mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0059347F mov [eax], esi
    CallAt(c, 0x00592720, 0x00593486);  // 00593481 call 0x00592720
    c.esp = c.esp + 0x4u;  // 00593486 add esp, 0x04
    goto loc_005935BD;  // 00593489 jmp 0x005935BD
loc_0059348E:
    Push(c, c.ecx);  // 0059348E push ecx
    c.eax = c.esp;  // 0059348F mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00593491 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00593495 mov [eax], esi
    CallAt(c, 0x0056B940, 0x0059349C);  // 00593497 call 0x0056B940
    c.eax = R32(c.eax);  // 0059349C mov eax, [eax]
    W32(c.esp + 0x38u, c.ebx);  // 0059349E mov [esp+0x38], ebx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005934A2 movss xmm0, dword ptr [esp+0x38]
    c.esp = c.esp + 0x4u;  // 005934A8 add esp, 0x04
    W32(c.esp + 0x1Cu, c.eax);  // 005934AB mov [esp+0x1C], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 005934B4 jbe 0x005934BD
        c.eax = 0x1u;  // 005934B6 mov eax, 0x01
        goto loc_005934BF;  // 005934BB jmp 0x005934BF
    }
    c.eax = 0u;  // 005934BD xor eax, eax
loc_005934BF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005934BF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005934CA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00593519;  // 005934CE jnp 0x00593519
    Push(c, c.ecx);  // 005934D0 push ecx
    c.eax = c.esp;  // 005934D1 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005934D3 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005934D7 mov [eax], esi
    CallAt(c, 0x0056B940, 0x005934DE);  // 005934D9 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 005934DE movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 005934E2 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x18u))) goto loc_00593519;  // 005934EA jb 0x00593519
    Push(c, c.ecx);  // 005934EC push ecx
    c.eax = c.esp;  // 005934ED mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005934EF mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005934F3 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x005934FA);  // 005934F5 call 0x0056BAF0
    LoadSS(c, 0, R32(0x83ECA4u));  // 005934FA movss xmm0, dword ptr [0x0083ECA4]
    W32(c.eax, 0x1u);  // 00593502 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 00593508 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0059350A mov [esp+0x38], esp
    c.ecx = c.esp + 0x38u;  // 0059350E lea ecx, [esp+0x38]
    W32(c.eax, c.xmm[0].u[0]);  // 00593512 movss [eax], xmm0
    Push(c, c.ecx);  // 00593516 push ecx
    goto loc_00593591;  // 00593517 jmp 0x00593591
loc_00593519:
    Push(c, c.esi);  // 00593519 push esi
    CallAt(c, R32(0x922C30u), 0x00593520);  // 0059351A call [0x00922C30]
    c.edi = c.eax;  // 00593520 mov edi, eax
    c.eax = c.esp;  // 00593522 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00593524 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00593528 mov [eax], esi
    CallAt(c, 0x0056B940, 0x0059352F);  // 0059352A call 0x0056B940
    c.edx = R32(c.eax);  // 0059352F mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 00593531 add esp, 0x04
    W32(c.esp + 0x34u, c.edx);  // 00593534 mov [esp+0x34], edx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00593538 cvtsi2ss xmm0, edi
    if (c.xmm[0].f[0] > F(c.esp + 0x34u)) {  // 00593541 jbe 0x0059354A
        c.eax = 0x1u;  // 00593543 mov eax, 0x01
        goto loc_0059354C;  // 00593548 jmp 0x0059354C
    }
    c.eax = 0u;  // 0059354A xor eax, eax
loc_0059354C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059354C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00593557 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005935BD;  // 0059355B jnp 0x005935BD
    Push(c, c.ecx);  // 0059355D push ecx
    c.eax = c.esp;  // 0059355E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00593560 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00593564 mov [eax], esi
    CallAt(c, 0x0056B940, 0x0059356B);  // 00593566 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 0059356B movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 0059356F add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x14u))) goto loc_005935BD;  // 00593577 jb 0x005935BD
    LoadSS(c, 0, R32(0x806260u));  // 00593579 movss xmm0, dword ptr [0x00806260]
    Push(c, c.ecx);  // 00593581 push ecx
    c.eax = c.esp;  // 00593582 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00593584 mov [esp+0x38], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00593588 movss [eax], xmm0
    c.eax = c.esp + 0x38u;  // 0059358C lea eax, [esp+0x38]
    Push(c, c.eax);  // 00593590 push eax
loc_00593591:
    CallAt(c, 0x00567150, 0x00593596);  // 00593591 call 0x00567150
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00593596 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00593598 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_005935BD;  // 0059359D jz 0x005935BD
    Push(c, c.ecx);  // 0059359F push ecx
    c.eax = c.esp;  // 005935A0 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005935A2 mov [esp+0x38], esp
    Push(c, 0x570460u);  // 005935A6 push 0x570460
    Push(c, 0x0u);  // 005935AB push 0x00
    Push(c, 0x0u);  // 005935AD push 0x00
    Push(c, 0x0u);  // 005935AF push 0x00
    Push(c, 0x0u);  // 005935B1 push 0x00
    W32(c.eax, c.esi);  // 005935B3 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005935BA);  // 005935B5 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005935BA add esp, 0x18
loc_005935BD:
    Push(c, c.ecx);  // 005935BD push ecx
    c.eax = c.esp;  // 005935BE mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005935C0 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005935C4 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x005935CB);  // 005935C6 call 0x0056BAF0
    c.ecx = R32(c.esp + 0x24u);  // 005935CB mov ecx, [esp+0x24]
    c.edx = R32(c.eax);  // 005935CF mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 005935D1 add esp, 0x04
    if (c.ecx == c.edx) goto loc_0059363B;  // 005935D6 jz 0x0059363B
    Push(c, c.ecx);  // 005935D8 push ecx
    c.eax = c.esp;  // 005935D9 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005935DB mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005935DF mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x005935E6);  // 005935E1 call 0x0056BAF0
    c.eax = R32(c.eax);  // 005935E6 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 005935E8 add esp, 0x04
    c.eax = c.eax - 1u;  // 005935EB dec eax
    if (c.eax != 0) {  // 005935EC jz 0x00593606
        c.eax = c.eax - 1u;  // 005935EE dec eax
        if (c.eax != 0) goto loc_0059363B;  // 005935EF jnz 0x0059363B
        Push(c, c.ecx);  // 005935F1 push ecx
        c.eax = c.esp;  // 005935F2 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 005935F4 mov [esp+0x38], esp
        W32(c.eax, c.esi);  // 005935F8 mov [eax], esi
        CallAt(c, 0x0056B770, 0x005935FF);  // 005935FA call 0x0056B770
        c.eax = R32(c.eax);  // 005935FF mov eax, [eax]
        c.eax = c.eax + 0x8u;  // 00593601 add eax, 0x08
        goto loc_00593619;  // 00593604 jmp 0x00593619
    }
    Push(c, c.ecx);  // 00593606 push ecx
    c.eax = c.esp;  // 00593607 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00593609 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0059360D mov [eax], esi
    CallAt(c, 0x0056B770, 0x00593614);  // 0059360F call 0x0056B770
    c.eax = R32(c.eax);  // 00593614 mov eax, [eax]
    c.eax = c.eax + 0x4u;  // 00593616 add eax, 0x04
loc_00593619:
    c.ecx = R32(0x921E54u);  // 00593619 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0059361F add esp, 0x04
    c.ecx = c.ecx + 0xD28u;  // 00593622 add ecx, 0xD28
    Push(c, c.eax);  // 00593628 push eax
    CallAt(c, 0x0045CDB0, 0x0059362E);  // 00593629 call 0x0045CDB0
    Push(c, 0x0u);  // 0059362E push 0x00
    Push(c, c.eax);  // 00593630 push eax
    Push(c, c.esi);  // 00593631 push esi
    CallAt(c, R32(0x922548u), 0x00593638);  // 00593632 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00593638 add esp, 0x0C
loc_0059363B:
    Push(c, 0xCu);  // 0059363B push 0x0C
    CallAt(c, R32(0x922928u), 0x00593643);  // 0059363D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00593643 add esp, 0x04
    if (c.eax != 0) {  // 00593648 jz 0x0059365C
        W32(c.eax, 0x7F5BA0u);  // 0059364A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x593110u);  // 00593650 mov dword ptr [eax+0x04], 0x593110
        W32(c.eax + 0x8u, c.esi);  // 00593657 mov [eax+0x08], esi
        goto loc_0059365E;  // 0059365A jmp 0x0059365E
    }
    c.eax = 0u;  // 0059365C xor eax, eax
loc_0059365E:
    Push(c, 0x0u);  // 0059365E push 0x00
    Push(c, c.eax);  // 00593660 push eax
    Push(c, c.esi);  // 00593661 push esi
    Push(c, 0x0u);  // 00593662 push 0x00
    Push(c, 0x0u);  // 00593664 push 0x00
    Push(c, 0x0u);  // 00593666 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059366E);  // 00593668 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059366E add esp, 0x18
loc_00593671:
    c.ecx = R32(c.esp + 0x24u);  // 00593671 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00593675 pop edi
    c.esi = Pop(c);  // 00593676 pop esi
    c.ebp = Pop(c);  // 00593677 pop ebp
    W32(c.fs_base, c.ecx);  // 00593678 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0059367F pop ebx
    c.esp = c.esp + 0x20u;  // 00593680 add esp, 0x20
    return Ret(c);  // 00593683 ret
}

// BroLvl_libeator_EndOn_WaitTill_fire_trail_fighter_pushed_a_ (005985D0): calls the script interface's Scr_EndOn, Scr_WaitTill, BroLvl_liberator_CheckNoLock, Scr_WaitFrames, the script interface's Scr_GetTurretTarget (2 times), the script interface's GScr_LinkTo, the script interface's GScr_FreeSound, the script interface's GScr_PlaySound ("fire_trail_fighter_pushed_a_lc"), the script interface's GScr_FreeSound, the script interface's GScr_PlaySound ("fire_trail_fighter_pushed_a_lc"), the script interface's Scr_RandomFloat, BroLvl_liberator_PlayDialogArray_WaitTill_593690, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, the script interface's Scr_RandomInt, DynArray_Resize ("Bomber_Die_3"), ScrField_003768B8_LIBEATOR, the script interface's GScr_PlaySound, DynArray_Resize ("Bomber_Die_2"), ScrField_003768B8_LIBEATOR, the script interface's GScr_PlaySound, DynArray_Resize ("Bomber_Die_1"), ScrField_003768B8_LIBEATOR, the script interface's GScr_PlaySound, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's Scr_RandomInt (9 times), the script interface's ScrEnt_GetAngles (3 times), the script interface's GScr_RotateTo, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySound ("flak_hit"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_ShellShock ("default"), Scr_Wait, the script interface's GScr_MissionFailed; in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_WaitTill_fire_trail_fighter_pushed_a_(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 005985D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005985D6 push 0xFFFFFFFF
    Push(c, 0x34CF14u);  // 005985D8 push 0x34CF14
    Push(c, c.eax);  // 005985DD push eax
    c.eax = R32(0x921E54u);  // 005985DE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005985E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 005985EA sub esp, 0x5C
    ua = c.eax;
    Push(c, c.ebx);  // 005985EF push ebx
    Push(c, c.ebp);  // 005985F0 push ebp
    Push(c, c.esi);  // 005985F1 push esi
    Push(c, c.edi);  // 005985F2 push edi
    if (ua != 0) {  // 005985F3 jz 0x005985FA
        c.eax = c.eax + 0x4u;  // 005985F5 add eax, 0x04
        goto loc_005985FC;  // 005985F8 jmp 0x005985FC
    }
    c.eax = 0u;  // 005985FA xor eax, eax
loc_005985FC:
    c.eax = R32(c.eax);  // 005985FC mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 005985FE push 0x7D1E69ED
    Push(c, c.eax);  // 00598603 push eax
    CallAt(c, R32(0x922188u), 0x0059860A);  // 00598604 call [0x00922188]
    c.eax = R32(0x922EC0u);  // 0059860A mov eax, [0x00922EC0]
    c.esi = c.eax;  // 0059860F mov esi, eax
    c.edi = c.eax;  // 00598611 mov edi, eax
    c.eax = R32(0x921E54u);  // 00598613 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00598618 add esp, 0x08
    if (c.eax != 0) {  // 0059861D jz 0x00598624
        c.ecx = c.eax + 0x4u;  // 0059861F lea ecx, [eax+0x04]
        goto loc_00598626;  // 00598622 jmp 0x00598626
    }
    c.ecx = 0u;  // 00598624 xor ecx, ecx
loc_00598626:
    c.eax = 0xA00E4A02u;  // 00598626 mov eax, 0xA00E4A02
    Push(c, c.eax);  // 0059862B push eax
    Push(c, c.ecx);  // 0059862C push ecx
    c.ecx = R32(c.ecx);  // 0059862D mov ecx, [ecx]
    c.eax = c.esp;  // 0059862F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00598631 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00598635 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0059863C);  // 00598637 call 0x0011E570
    c.edx = R32(0x921E54u);  // 0059863C mov edx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00598642 add esp, 0x04
    c.eax = c.esp;  // 00598645 mov eax, esp
    c.ebx = 0x1u;  // 00598647 mov ebx, 0x01
    W8(c.edx + 0xDB0u, uint8_t((c.ebx & 0xFF)));  // 0059864C mov byte ptr [edx+0xDB0], bl
    W32(c.esp + 0x24u, c.esp);  // 00598652 mov [esp+0x24], esp
    Push(c, c.ecx);  // 00598656 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00598657 mov byte ptr [eax], 0x00
    c.ecx = R32(0x921E68u);  // 0059865A mov ecx, [0x00921E68]
    c.eax = c.esp;  // 00598660 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00598662 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00598666 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x0059866D);  // 00598668 call 0x0056C7F0
    c.edx = R32(0x921E54u);  // 0059866D mov edx, [0x00921E54]
    W32(c.edx + 0x9F8u, 0x5u);  // 00598673 mov dword ptr [edx+0x9F8], 0x05
    c.eax = R32(0x921E54u);  // 0059867D mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA8Cu)));  // 00598682 mov cl, byte ptr [eax+0xA8C]
    c.esp = c.esp + 0x8u;  // 00598688 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_005986A9;  // 0059868D jnz 0x005986A9
loc_00598690:
    Push(c, 0x0u);  // 00598690 push 0x00
    CallAt(c, 0x0011E540, 0x00598697);  // 00598692 call 0x0011E540
    c.eax = R32(0x921E54u);  // 00598697 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA8Cu)));  // 0059869C mov cl, byte ptr [eax+0xA8C]
    c.esp = c.esp + 0x4u;  // 005986A2 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00598690;  // 005986A7 jz 0x00598690
loc_005986A9:
    c.eax = R32(c.eax + 0xD7Cu);  // 005986A9 mov eax, [eax+0xD7C]
    Push(c, c.eax);  // 005986AF push eax
    CallAt(c, R32(0x922588u), 0x005986B6);  // 005986B0 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005986B6 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 005986BC add esp, 0x04
    if (c.eax == c.ecx) goto loc_005986F9;  // 005986C1 jz 0x005986F9
    c.eax = R32(0x921E54u);  // 005986C3 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xBA4u);  // 005986C8 mov eax, [eax+0xBA4]
    Push(c, c.eax);  // 005986CE push eax
    CallAt(c, R32(0x922588u), 0x005986D5);  // 005986CF call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005986D5 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 005986DB add esp, 0x04
    if (c.eax == c.ecx) goto loc_005986F9;  // 005986E0 jz 0x005986F9
    c.edx = R32(0x921E54u);  // 005986E2 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA20u);  // 005986E8 mov eax, [edx+0xA20]
    Push(c, c.eax);  // 005986EE push eax
    Push(c, c.ecx);  // 005986EF push ecx
    CallAt(c, R32(0x9224FCu), 0x005986F6);  // 005986F0 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 005986F6 add esp, 0x08
loc_005986F9:
    if (c.esi != R32(0x922EC0u)) {  // 005986FF jz 0x0059874C
        Push(c, c.esi);  // 00598701 push esi
        CallAt(c, R32(0x9221F4u), 0x00598708);  // 00598702 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00598708 add esp, 0x04
        Push(c, 0x8061C8u);  // 0059870B push 0x8061C8
        c.ecx = c.esp + 0x1Cu;  // 00598710 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00598719);  // 00598714 call 0x0011EB50
        Push(c, 0x0u);  // 00598719 push 0x00
        Push(c, 0x0u);  // 0059871B push 0x00
        Push(c, 0x0u);  // 0059871D push 0x00
        c.eax = c.esp + 0x24u;  // 0059871F lea eax, [esp+0x24]
        Push(c, c.eax);  // 00598723 push eax
        Push(c, 0x0u);  // 00598724 push 0x00
        W32(c.esp + 0x88u, 0x0u);  // 00598726 mov dword ptr [esp+0x88], 0x00
        CallAt(c, R32(0x9221DCu), 0x00598737);  // 00598731 call [0x009221DC]
        c.ebp = c.ebp | 0xFFFFFFFFu;  // 00598737 or ebp, 0xFFFFFFFF
        c.esp = c.esp + 0x14u;  // 0059873A add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 0059873D lea ecx, [esp+0x18]
        W32(c.esp + 0x74u, c.ebp);  // 00598741 mov [esp+0x74], ebp
        CallAt(c, 0x0011D640, 0x0059874A);  // 00598745 call 0x0011D640
        goto loc_0059874F;  // 0059874A jmp 0x0059874F
    }
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0059874C or ebp, 0xFFFFFFFF
loc_0059874F:
    if (c.edi != R32(0x922EC0u)) {  // 00598755 jz 0x00598799
        Push(c, c.edi);  // 00598757 push edi
        CallAt(c, R32(0x9221F4u), 0x0059875E);  // 00598758 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0059875E add esp, 0x04
        Push(c, 0x8061C8u);  // 00598761 push 0x8061C8
        c.ecx = c.esp + 0x1Cu;  // 00598766 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0059876F);  // 0059876A call 0x0011EB50
        Push(c, 0x0u);  // 0059876F push 0x00
        Push(c, 0x0u);  // 00598771 push 0x00
        Push(c, 0x0u);  // 00598773 push 0x00
        c.ecx = c.esp + 0x24u;  // 00598775 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00598779 push ecx
        Push(c, 0x0u);  // 0059877A push 0x00
        W32(c.esp + 0x88u, c.ebx);  // 0059877C mov [esp+0x88], ebx
        CallAt(c, R32(0x9221DCu), 0x00598789);  // 00598783 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00598789 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 0059878C lea ecx, [esp+0x18]
        W32(c.esp + 0x74u, c.ebp);  // 00598790 mov [esp+0x74], ebp
        CallAt(c, 0x0011D640, 0x00598799);  // 00598794 call 0x0011D640
    }
    Push(c, 0x3F800000u);  // 00598799 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005987A4);  // 0059879E call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 005987A4 fld [0x0083EB24]
    c.edx = R32(0x921E68u);  // 005987AA mov edx, [0x00921E68]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005987B0 fxch st1
    c.esp = c.esp + 0x4u;  // 005987B2 add esp, 0x04
    c.ecx = 0x4u;  // 005987B5 mov ecx, 0x04
    Push(c, c.ecx);  // 005987BA push ecx
    c.esi = c.esp;  // 005987BB mov esi, esp
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005987BD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005987BF fstp st0
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 005987C1 mov byte ptr [esi], bl
    c.eax = 0x2Eu;  // 005987C3 mov eax, 0x2E
    if (!(da >= db)) {  // 005987C8 jnb 0x005987CF
        c.eax = 0x2Fu;  // 005987CA mov eax, 0x2F
    }
    Push(c, c.eax);  // 005987CF push eax
    Push(c, c.ecx);  // 005987D0 push ecx
    Push(c, c.ecx);  // 005987D1 push ecx
    c.eax = c.esp;  // 005987D2 mov eax, esp
    W32(c.eax, c.edx);  // 005987D4 mov [eax], edx
    CallAt(c, 0x00593690, 0x005987DB);  // 005987D6 call 0x00593690
    c.esi = R32(0x921E54u);  // 005987DB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005987E1 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005987E7 add esi, 0xCFC
    c.esp = c.esp + 0x10u;  // 005987ED add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 005987F2 jnbe 0x005987FE
        Push(c, 0x4u);  // 005987F4 push 0x04
        Push(c, c.ebx);  // 005987F6 push ebx
        c.ecx = c.esi;  // 005987F7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005987FE);  // 005987F9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005987FE mov esi, [esi]
    c.esi = R32(c.esi);  // 00598800 mov esi, [esi]
    Push(c, c.esi);  // 00598802 push esi
    CallAt(c, 0x0011DB20, 0x00598808);  // 00598803 call 0x0011DB20
    c.esi = c.eax;  // 00598808 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059880A add esp, 0x04
    if (c.esi == 0) {  // 0059880F jnz 0x00598816
        c.esi = 0x922E94u;  // 00598811 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 00598816 push 0x3768B8
    c.ecx = c.esi;  // 0059881B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00598822);  // 0059881D call 0x0011DB70
    if (c.eax == 0) {  // 00598824 jnz 0x00598838
        c.eax = R32(0x922EC0u);  // 00598826 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059882B push eax
        Push(c, 0x3768B8u);  // 0059882C push 0x3768B8
        c.ecx = c.esi;  // 00598831 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00598838);  // 00598833 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00598838 mov eax, [eax]
    Push(c, c.eax);  // 0059883A push eax
    CallAt(c, R32(0x9221F4u), 0x00598841);  // 0059883B call [0x009221F4]
    Push(c, 0x3u);  // 00598841 push 0x03
    CallAt(c, R32(0x92222Cu), 0x00598849);  // 00598843 call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 00598849 add esp, 0x08
    c.eax = c.eax + 1u;  // 0059884C inc eax
    c.eax = c.eax - 1u;  // 0059884D dec eax
    if (c.eax != 0) {  // 0059884E jz 0x00598931
        c.eax = c.eax - 1u;  // 00598854 dec eax
        if (c.eax != 0) {  // 00598855 jz 0x005988C9
            c.eax = c.eax - 1u;  // 00598857 dec eax
            if (c.eax != 0) goto loc_005989A5;  // 00598858 jnz 0x005989A5
            Push(c, 0x805D6Cu);  // 0059885E push 0x805D6C
            c.ecx = c.esp + 0x1Cu;  // 00598863 lea ecx, [esp+0x1C]
            CallAt(c, 0x0011EB50, 0x0059886C);  // 00598867 call 0x0011EB50
            c.esi = R32(0x921E54u);  // 0059886C mov esi, [0x00921E54]
            c.eax = R32(c.esi + 0xD04u);  // 00598872 mov eax, [esi+0xD04]
            c.esi = c.esi + 0xCFCu;  // 00598878 add esi, 0xCFC
            ua = c.eax;
            W32(c.esp + 0x74u, 0x4u);  // 00598880 mov dword ptr [esp+0x74], 0x04
            if (int32_t(ua) == 0) {  // 00598888 jnbe 0x00598894
                Push(c, 0x4u);  // 0059888A push 0x04
                Push(c, c.ebx);  // 0059888C push ebx
                c.ecx = c.esi;  // 0059888D mov ecx, esi
                CallAt(c, 0x00015A90, 0x00598894);  // 0059888F call 0x00015A90
            }
            c.esi = R32(c.esi);  // 00598894 mov esi, [esi]
            c.edx = R32(c.esi);  // 00598896 mov edx, [esi]
            Push(c, c.ecx);  // 00598898 push ecx
            c.eax = c.esp;  // 00598899 mov eax, esp
            W32(c.esp + 0x24u, c.esp);  // 0059889B mov [esp+0x24], esp
            W32(c.eax, c.edx);  // 0059889F mov [eax], edx
            CallAt(c, 0x0056AE00, 0x005988A6);  // 005988A1 call 0x0056AE00
            c.ecx = R32(0x921E68u);  // 005988A6 mov ecx, [0x00921E68]
            Push(c, 0x0u);  // 005988AC push 0x00
            Push(c, 0x0u);  // 005988AE push 0x00
            c.esi = c.eax;  // 005988B0 mov esi, eax
            Push(c, 0x0u);  // 005988B2 push 0x00
            c.eax = c.esp + 0x28u;  // 005988B4 lea eax, [esp+0x28]
            Push(c, c.eax);  // 005988B8 push eax
            Push(c, c.ecx);  // 005988B9 push ecx
            CallAt(c, R32(0x9221DCu), 0x005988C0);  // 005988BA call [0x009221DC]
            c.ecx = c.esp + 0x30u;  // 005988C0 lea ecx, [esp+0x30]
            goto loc_00598997;  // 005988C4 jmp 0x00598997
        }
        Push(c, 0x805D5Cu);  // 005988C9 push 0x805D5C
        c.ecx = c.esp + 0x18u;  // 005988CE lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x005988D7);  // 005988D2 call 0x0011EB50
        c.esi = R32(0x921E54u);  // 005988D7 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xD04u);  // 005988DD mov eax, [esi+0xD04]
        c.esi = c.esi + 0xCFCu;  // 005988E3 add esi, 0xCFC
        ua = c.eax;
        W32(c.esp + 0x74u, 0x3u);  // 005988EB mov dword ptr [esp+0x74], 0x03
        if (int32_t(ua) == 0) {  // 005988F3 jnbe 0x005988FF
            Push(c, 0x4u);  // 005988F5 push 0x04
            Push(c, c.ebx);  // 005988F7 push ebx
            c.ecx = c.esi;  // 005988F8 mov ecx, esi
            CallAt(c, 0x00015A90, 0x005988FF);  // 005988FA call 0x00015A90
        }
        c.esi = R32(c.esi);  // 005988FF mov esi, [esi]
        c.edx = R32(c.esi);  // 00598901 mov edx, [esi]
        Push(c, c.ecx);  // 00598903 push ecx
        c.eax = c.esp;  // 00598904 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00598906 mov [esp+0x24], esp
        W32(c.eax, c.edx);  // 0059890A mov [eax], edx
        CallAt(c, 0x0056AE00, 0x00598911);  // 0059890C call 0x0056AE00
        c.ecx = R32(0x921E68u);  // 00598911 mov ecx, [0x00921E68]
        Push(c, 0x0u);  // 00598917 push 0x00
        Push(c, 0x0u);  // 00598919 push 0x00
        c.esi = c.eax;  // 0059891B mov esi, eax
        Push(c, 0x0u);  // 0059891D push 0x00
        c.eax = c.esp + 0x24u;  // 0059891F lea eax, [esp+0x24]
        Push(c, c.eax);  // 00598923 push eax
        Push(c, c.ecx);  // 00598924 push ecx
        CallAt(c, R32(0x9221DCu), 0x0059892B);  // 00598925 call [0x009221DC]
        c.ecx = c.esp + 0x2Cu;  // 0059892B lea ecx, [esp+0x2C]
        goto loc_00598997;  // 0059892F jmp 0x00598997
    }
    Push(c, 0x805D4Cu);  // 00598931 push 0x805D4C
    c.ecx = c.esp + 0x14u;  // 00598936 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0059893F);  // 0059893A call 0x0011EB50
    c.esi = R32(0x921E54u);  // 0059893F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00598945 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0059894B add esi, 0xCFC
    ua = c.eax;
    W32(c.esp + 0x74u, 0x2u);  // 00598953 mov dword ptr [esp+0x74], 0x02
    if (int32_t(ua) == 0) {  // 0059895B jnbe 0x00598967
        Push(c, 0x4u);  // 0059895D push 0x04
        Push(c, c.ebx);  // 0059895F push ebx
        c.ecx = c.esi;  // 00598960 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00598967);  // 00598962 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00598967 mov esi, [esi]
    c.edx = R32(c.esi);  // 00598969 mov edx, [esi]
    Push(c, c.ecx);  // 0059896B push ecx
    c.eax = c.esp;  // 0059896C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0059896E mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00598972 mov [eax], edx
    CallAt(c, 0x0056AE00, 0x00598979);  // 00598974 call 0x0056AE00
    c.ecx = R32(0x921E68u);  // 00598979 mov ecx, [0x00921E68]
    Push(c, 0x0u);  // 0059897F push 0x00
    Push(c, 0x0u);  // 00598981 push 0x00
    c.esi = c.eax;  // 00598983 mov esi, eax
    Push(c, 0x0u);  // 00598985 push 0x00
    c.eax = c.esp + 0x20u;  // 00598987 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0059898B push eax
    Push(c, c.ecx);  // 0059898C push ecx
    CallAt(c, R32(0x9221DCu), 0x00598993);  // 0059898D call [0x009221DC]
    c.ecx = c.esp + 0x28u;  // 00598993 lea ecx, [esp+0x28]
loc_00598997:
    c.esp = c.esp + 0x18u;  // 00598997 add esp, 0x18
    W32(c.esi, c.eax);  // 0059899A mov [esi], eax
    W32(c.esp + 0x74u, c.ebp);  // 0059899C mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x005989A5);  // 005989A0 call 0x0011D640
loc_005989A5:
    c.edx = R32(0x921E54u);  // 005989A5 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA20u);  // 005989AB mov eax, [edx+0xA20]
    Push(c, c.eax);  // 005989B1 push eax
    c.ecx = c.esp + 0x40u;  // 005989B2 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005989B6 push ecx
    CallAt(c, R32(0x922B20u), 0x005989BD);  // 005989B7 call [0x00922B20]
    c.edx = R32(c.eax);  // 005989BD mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005989BF mov ecx, [eax+0x04]
    LoadSS(c, 1, R32(0x7F6A60u));  // 005989C2 movss xmm1, dword ptr [0x007F6A60]
    W32(c.esp + 0x2Cu, c.edx);  // 005989CA mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 005989CE mov edx, [eax+0x08]
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 005989D1 movss xmm3, dword ptr [esp+0x2C]
    c.eax = R32(0x921E54u);  // 005989D7 mov eax, [0x00921E54]
    Push(c, 0x0u);  // 005989DC push 0x00
    Push(c, 0x413E6666u);  // 005989DE push 0x413E6666
    W32(c.esp + 0x38u, c.ecx);  // 005989E3 mov [esp+0x38], ecx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 005989E7 movss xmm2, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 005989ED mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005989F1 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 005989F7 subss xmm0, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 005989FB subss xmm3, xmm1
    Push(c, 0x41400000u);  // 005989FF push 0x41400000
    c.ecx = c.esp + 0x44u;  // 00598A04 lea ecx, [esp+0x44]
    W32(c.esp + 0x44u, c.xmm[3].u[0]);  // 00598A08 movss [esp+0x44], xmm3
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00598A0E movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00598A14 movss [esp+0x4C], xmm0
    c.eax = R32(c.eax + 0xA20u);  // 00598A1A mov eax, [eax+0xA20]
    Push(c, c.ecx);  // 00598A20 push ecx
    Push(c, c.eax);  // 00598A21 push eax
    CallAt(c, R32(0x922794u), 0x00598A28);  // 00598A22 call [0x00922794]
    LoadSS(c, 0, R32(0x922EACu));  // 00598A28 movss xmm0, dword ptr [0x00922EAC]
    c.esi = R32(0x922EC0u);  // 00598A30 mov esi, [0x00922EC0]
    Push(c, 0x3u);  // 00598A36 push 0x03
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00598A38 movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00598A3E movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00598A44 movss [esp+0x38], xmm0
    c.edi = c.esi;  // 00598A4A mov edi, esi
    CallAt(c, R32(0x92222Cu), 0x00598A52);  // 00598A4C call [0x0092222C]
    Push(c, 0x2u);  // 00598A52 push 0x02
    c.ebp = c.eax;  // 00598A54 mov ebp, eax
    CallAt(c, R32(0x92222Cu), 0x00598A5C);  // 00598A56 call [0x0092222C]
    c.edx = R32(0x921E54u);  // 00598A5C mov edx, [0x00921E54]
    c.ebx = R32(c.edx + 0xA20u);  // 00598A62 mov ebx, [edx+0xA20]
    c.ecx = c.ebp;  // 00598A68 mov ecx, ebp
    c.esp = c.esp + 0x24u;  // 00598A6A add esp, 0x24
    ua = c.ecx; ub = 0x0u;
    c.ecx = c.ecx - 0x0u;  // 00598A6D sub ecx, 0x00
    if (ua != ub) {  // 00598A70 jz 0x00598B2F
        c.ecx = c.ecx - 1u;  // 00598A76 dec ecx
        if (c.ecx != 0) {  // 00598A77 jz 0x00598ADC
            c.ecx = c.ecx - 1u;  // 00598A79 dec ecx
            if (c.ecx != 0) goto loc_00598B76;  // 00598A7A jnz 0x00598B76
            ua = c.eax; ub = 0x0u;
            c.eax = c.eax - 0x0u;  // 00598A80 sub eax, 0x00
            if (ua != ub) {  // 00598A83 jz 0x00598AB6
                c.eax = c.eax - 1u;  // 00598A85 dec eax
                if (c.eax != 0) goto loc_00598B76;  // 00598A86 jnz 0x00598B76
                Push(c, 0x14u);  // 00598A8C push 0x14
                CallAt(c, R32(0x92222Cu), 0x00598A94);  // 00598A8E call [0x0092222C]
                c.esi = c.eax;  // 00598A94 mov esi, eax
                Push(c, 0x32u);  // 00598A96 push 0x32
                c.esi = c.esi + 0x46u;  // 00598A98 add esi, 0x46
                CallAt(c, R32(0x92222Cu), 0x00598AA1);  // 00598A9B call [0x0092222C]
                c.eax = c.eax + 0xBEu;  // 00598AA1 add eax, 0xBE
                c.esp = c.esp + 0x8u;  // 00598AA6 add esp, 0x08
                c.xmm[0].f[0] = float(int32_t(c.eax));  // 00598AA9 cvtsi2ss xmm0, eax
                c.eax = 0u - c.eax;  // 00598AAD neg eax
                c.edi = c.eax;  // 00598AAF mov edi, eax
                goto loc_00598B45;  // 00598AB1 jmp 0x00598B45
            }
            Push(c, 0x14u);  // 00598AB6 push 0x14
            CallAt(c, R32(0x92222Cu), 0x00598ABE);  // 00598AB8 call [0x0092222C]
            c.esi = c.eax;  // 00598ABE mov esi, eax
            Push(c, 0x32u);  // 00598AC0 push 0x32
            c.esi = c.esi + 0x46u;  // 00598AC2 add esi, 0x46
            CallAt(c, R32(0x92222Cu), 0x00598ACB);  // 00598AC5 call [0x0092222C]
            c.edi = c.eax;  // 00598ACB mov edi, eax
            c.esp = c.esp + 0x8u;  // 00598ACD add esp, 0x08
            c.edi = c.edi + 0xBEu;  // 00598AD0 add edi, 0xBE
            c.xmm[0].f[0] = float(int32_t(c.edi));  // 00598AD6 cvtsi2ss xmm0, edi
            goto loc_00598B45;  // 00598ADA jmp 0x00598B45
        }
        ua = c.eax; ub = 0x0u;
        c.eax = c.eax - 0x0u;  // 00598ADC sub eax, 0x00
        if (ua != ub) {  // 00598ADF jz 0x00598B0C
            c.eax = c.eax - 1u;  // 00598AE1 dec eax
            if (c.eax != 0) goto loc_00598B76;  // 00598AE2 jnz 0x00598B76
            Push(c, 0x32u);  // 00598AE8 push 0x32
            c.esi = 0u;  // 00598AEA xor esi, esi
            CallAt(c, R32(0x92222Cu), 0x00598AF2);  // 00598AEC call [0x0092222C]
            LoadSS(c, 1, R32(0x8074B8u));  // 00598AF2 movss xmm1, dword ptr [0x008074B8]
            c.eax = c.eax + 0xBEu;  // 00598AFA add eax, 0xBE
            c.esp = c.esp + 0x4u;  // 00598AFF add esp, 0x04
            c.xmm[0].f[0] = float(int32_t(c.eax));  // 00598B02 cvtsi2ss xmm0, eax
            c.eax = 0u - c.eax;  // 00598B06 neg eax
            c.edi = c.eax;  // 00598B08 mov edi, eax
            goto loc_00598B4D;  // 00598B0A jmp 0x00598B4D
        }
        Push(c, 0x32u);  // 00598B0C push 0x32
        c.esi = 0u;  // 00598B0E xor esi, esi
        CallAt(c, R32(0x92222Cu), 0x00598B16);  // 00598B10 call [0x0092222C]
        LoadSS(c, 1, R32(0x8074B8u));  // 00598B16 movss xmm1, dword ptr [0x008074B8]
        c.edi = c.eax;  // 00598B1E mov edi, eax
        c.esp = c.esp + 0x4u;  // 00598B20 add esp, 0x04
        c.edi = c.edi + 0xBEu;  // 00598B23 add edi, 0xBE
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 00598B29 cvtsi2ss xmm0, edi
        goto loc_00598B4D;  // 00598B2D jmp 0x00598B4D
    }
    Push(c, 0x14u);  // 00598B2F push 0x14
    CallAt(c, R32(0x92222Cu), 0x00598B37);  // 00598B31 call [0x0092222C]
    c.esi = c.eax;  // 00598B37 mov esi, eax
    c.esi = c.esi + 0x46u;  // 00598B39 add esi, 0x46
    c.esp = c.esp + 0x4u;  // 00598B3C add esp, 0x04
    c.edi = 0u;  // 00598B3F xor edi, edi
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00598B41 cvtsi2ss xmm0, esi
loc_00598B45:
    LoadSS(c, 1, R32(0x83EE98u));  // 00598B45 movss xmm1, dword ptr [0x0083EE98]
loc_00598B4D:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00598B4D mulss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 00598B51 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EC24u));  // 00598B54 mulss xmm1, [0x0083EC24]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00598B5C movss [esp+0x14], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 00598B62 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00598B6A movss [esp+0x10], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00598B70 movss [esp+0x18], xmm0
loc_00598B76:
    x87_push(c, double(F(c.esp + 0x14u)));  // 00598B76 fld [esp+0x14]
    c.eax = c.esp + 0x48u;  // 00598B7A lea eax, [esp+0x48]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00598B7E fadd [0x007BD0C8]
    Push(c, c.ebx);  // 00598B84 push ebx
    Push(c, c.eax);  // 00598B85 push eax
    FstpF(c, c.esp + 0x1Cu);  // 00598B86 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00598B8A fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00598B8E fadd [0x007BD0C8]
    FstpF(c, c.esp + 0x18u);  // 00598B94 fstp [esp+0x18]
    CallAt(c, R32(0x922BA0u), 0x00598B9E);  // 00598B98 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00598B9E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00598BA0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00598BA3 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 00598BA6 mov [esp+0x38], ecx
    c.ecx = c.esp + 0x5Cu;  // 00598BAA lea ecx, [esp+0x5C]
    W32(c.esp + 0x40u, c.eax);  // 00598BAE mov [esp+0x40], eax
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00598BB2 cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 00598BB6 addss xmm0, [esp+0x40]
    Push(c, c.ebx);  // 00598BBC push ebx
    Push(c, c.ecx);  // 00598BBD push ecx
    W32(c.esp + 0x44u, c.edx);  // 00598BBE mov [esp+0x44], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00598BC2 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922BA0u), 0x00598BCE);  // 00598BC8 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00598BCE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00598BD0 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00598BD3 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 00598BD7 mov edx, [eax+0x08]
    c.eax = c.esp + 0x70u;  // 00598BDA lea eax, [esp+0x70]
    Push(c, c.ebx);  // 00598BDE push ebx
    Push(c, c.eax);  // 00598BDF push eax
    W32(c.esp + 0x40u, c.ecx);  // 00598BE0 mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 00598BE4 mov [esp+0x44], edx
    CallAt(c, R32(0x922BA0u), 0x00598BEE);  // 00598BE8 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00598BEE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00598BF0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00598BF3 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 00598BF6 mov [esp+0x48], ecx
    c.ecx = R32(c.esp + 0x30u);  // 00598BFA mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00598BFE push ecx
    W32(c.esp + 0x50u, c.edx);  // 00598BFF mov [esp+0x50], edx
    c.edx = R32(c.esp + 0x2Cu);  // 00598C03 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 00598C07 push edx
    W32(c.esp + 0x58u, c.eax);  // 00598C08 mov [esp+0x58], eax
    c.eax = R32(c.esp + 0x34u);  // 00598C0C mov eax, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00598C10 cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x50u));  // 00598C14 addss xmm0, [esp+0x50]
    Push(c, c.eax);  // 00598C1A push eax
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00598C1B movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00598C21 movss xmm0, dword ptr [esp+0x4C]
    c.ecx = c.esp + 0x60u;  // 00598C27 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00598C2B push ecx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00598C2C movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00598C32 movss xmm0, dword ptr [esp+0x48]
    Push(c, c.ebx);  // 00598C38 push ebx
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00598C39 movss [esp+0x70], xmm0
    CallAt(c, R32(0x9227A8u), 0x00598C45);  // 00598C3F call [0x009227A8]
    Push(c, 0x40400000u);  // 00598C45 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00598C4F);  // 00598C4A call 0x0011E4F0
    c.esi = R32(0x921E68u);  // 00598C4F mov esi, [0x00921E68]
    Push(c, 0x14u);  // 00598C55 push 0x14
    CallAt(c, R32(0x922928u), 0x00598C5D);  // 00598C57 call [0x00922928]
    c.esp = c.esp + 0x34u;  // 00598C5D add esp, 0x34
    ua = c.eax;
    c.ebx = 0x7u;  // 00598C62 mov ebx, 0x07
    if (ua != 0) {  // 00598C67 jz 0x00598C85
        W32(c.eax, 0x7FFB9Cu);  // 00598C69 mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x597C00u);  // 00598C6F mov dword ptr [eax+0x04], 0x597C00
        W32(c.eax + 0x8u, c.esi);  // 00598C76 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00598C79 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, 0x10u);  // 00598C7C mov dword ptr [eax+0x10], 0x10
        goto loc_00598C87;  // 00598C83 jmp 0x00598C87
    }
    c.eax = 0u;  // 00598C85 xor eax, eax
loc_00598C87:
    Push(c, 0x0u);  // 00598C87 push 0x00
    Push(c, c.eax);  // 00598C89 push eax
    Push(c, c.esi);  // 00598C8A push esi
    Push(c, 0x0u);  // 00598C8B push 0x00
    Push(c, 0x0u);  // 00598C8D push 0x00
    Push(c, 0x0u);  // 00598C8F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00598C97);  // 00598C91 call [0x0092216C]
    Push(c, 0x40400000u);  // 00598C97 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00598CA1);  // 00598C9C call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00598CA1 add esp, 0x1C
    Push(c, 0x8074ACu);  // 00598CA4 push 0x8074AC
    c.ecx = c.esp + 0x1Cu;  // 00598CA9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00598CB2);  // 00598CAD call 0x0011EB50
    c.eax = R32(0x921E68u);  // 00598CB2 mov eax, [0x00921E68]
    Push(c, 0x0u);  // 00598CB7 push 0x00
    Push(c, 0x0u);  // 00598CB9 push 0x00
    Push(c, 0x0u);  // 00598CBB push 0x00
    c.edx = c.esp + 0x24u;  // 00598CBD lea edx, [esp+0x24]
    Push(c, c.edx);  // 00598CC1 push edx
    Push(c, c.eax);  // 00598CC2 push eax
    W32(c.esp + 0x88u, 0x5u);  // 00598CC3 mov dword ptr [esp+0x88], 0x05
    CallAt(c, R32(0x9221DCu), 0x00598CD4);  // 00598CCE call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00598CD4 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00598CD7 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00598CDA lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.edi);  // 00598CDE mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00598CE7);  // 00598CE2 call 0x0011D640
    c.eax = R32(0x921E54u);  // 00598CE7 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00598CEE jz 0x00598CF5
        c.eax = c.eax + 0x4u;  // 00598CF0 add eax, 0x04
        goto loc_00598CF7;  // 00598CF3 jmp 0x00598CF7
    }
    c.eax = 0u;  // 00598CF5 xor eax, eax
loc_00598CF7:
    c.esi = R32(c.eax);  // 00598CF7 mov esi, [eax]
    Push(c, 0xCu);  // 00598CF9 push 0x0C
    CallAt(c, R32(0x922928u), 0x00598D01);  // 00598CFB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00598D01 add esp, 0x04
    if (c.eax != 0) {  // 00598D06 jz 0x00598D1A
        W32(c.eax, 0x7F5BA0u);  // 00598D08 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x568D90u);  // 00598D0E mov dword ptr [eax+0x04], 0x568D90
        W32(c.eax + 0x8u, c.esi);  // 00598D15 mov [eax+0x08], esi
        goto loc_00598D1C;  // 00598D18 jmp 0x00598D1C
    }
    c.eax = 0u;  // 00598D1A xor eax, eax
loc_00598D1C:
    Push(c, 0x0u);  // 00598D1C push 0x00
    Push(c, c.eax);  // 00598D1E push eax
    Push(c, c.esi);  // 00598D1F push esi
    Push(c, 0x0u);  // 00598D20 push 0x00
    Push(c, 0x0u);  // 00598D22 push 0x00
    Push(c, 0x0u);  // 00598D24 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00598D2C);  // 00598D26 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00598D2C add esp, 0x18
    Push(c, 0x831F70u);  // 00598D2F push 0x831F70
    c.ecx = c.esp + 0x1Cu;  // 00598D34 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00598D3D);  // 00598D38 call 0x0011EB50
    c.edx = R32(0x921E68u);  // 00598D3D mov edx, [0x00921E68]
    Push(c, 0x41400000u);  // 00598D43 push 0x41400000
    c.ecx = c.esp + 0x1Cu;  // 00598D48 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00598D4C push ecx
    Push(c, c.edx);  // 00598D4D push edx
    W32(c.esp + 0x80u, 0x6u);  // 00598D4E mov dword ptr [esp+0x80], 0x06
    CallAt(c, R32(0x922624u), 0x00598D5F);  // 00598D59 call [0x00922624]
    c.esp = c.esp + 0xCu;  // 00598D5F add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00598D62 lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.edi);  // 00598D66 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00598D6F);  // 00598D6A call 0x0011D640
    Push(c, 0x40000000u);  // 00598D6F push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00598D79);  // 00598D74 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00598D79 add esp, 0x04
    Push(c, 0x80748Cu);  // 00598D7C push 0x80748C
    c.ecx = c.esp + 0x20u;  // 00598D81 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00598D8A);  // 00598D85 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00598D8A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00598D8E push eax
    W32(c.esp + 0x78u, c.ebx);  // 00598D8F mov [esp+0x78], ebx
    CallAt(c, R32(0x922438u), 0x00598D99);  // 00598D93 call [0x00922438]
    c.esp = c.esp + 0x4u;  // 00598D99 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 00598D9C lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.edi);  // 00598DA0 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00598DA9);  // 00598DA4 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 00598DA9 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 00598DAD pop edi
    c.esi = Pop(c);  // 00598DAE pop esi
    c.ebp = Pop(c);  // 00598DAF pop ebp
    W32(c.fs_base, c.ecx);  // 00598DB0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00598DB7 pop ebx
    c.esp = c.esp + 0x68u;  // 00598DB8 add esp, 0x68
    return Ret(c);  // 00598DBB ret
}

// BroLvl_liberator_LiberatorsDescend (0059AD50): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_SetCvar ("cl_disable_ads"), the script interface's Player_Call24EBF0, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's GScr_GetVehicleNode ("targetname", "bombing_descent_player"), ScrCall_SendGameMessageBoldCStr_LIBEATOR, the script interface's ScrVehNode_GetOrigin, the script interface's ScrVehNode_GetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SpawnVehicle ("none"), the script interface's GScr_Unlink, the script interface's GScr_LinkTo, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_SetCvarInt ("cl_run"), the script interface's GScr_SetCvarInt ("cl_disable_ads"), the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Unlink, the script interface's GScr_Delete, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, DynArray_Resize, BroLvl_liberator_PlayDialogArray_WaitTill_593690, Scr_Wait (2 times), DynArray_Resize, BroLvl_liberator_PlayDialogArray_WaitTill_593690, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_Wait, DynArray_Resize, BroLvl_liberator_PlayDialogArray_WaitTill_593690, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xC8DE08F3, 0xC8C84A20, 0x40000000, 0x3FC00000, 0x3F000000, 0xDADE08F3); sets to 1 the bytes +0x58, +0xA14 of an object it holds (the level object for a notify); threads of BroLvl_liberator_LiberatorsAscend; in an SEH frame, its script strings released
void BroLvl_liberator_LiberatorsDescend(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0059AD50 push 0xFFFFFFFF
    Push(c, 0x34CFEBu);  // 0059AD52 push 0x34CFEB
    c.eax = R32(c.fs_base);  // 0059AD57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0059AD5D push eax
    W32(c.fs_base, c.esp);  // 0059AD5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0059AD65 sub esp, 0x34
    c.eax = R32(0x921E54u);  // 0059AD68 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xC6Cu);  // 0059AD6D mov ecx, [eax+0xC6C]
    Push(c, c.ebp);  // 0059AD73 push ebp
    c.ebp = 0u;  // 0059AD74 xor ebp, ebp
    W32(c.eax + 0xC6Cu, c.ebp);  // 0059AD76 mov [eax+0xC6C], ebp
    c.eax = R32(0x921E54u);  // 0059AD7C mov eax, [0x00921E54]
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 0059AD83 push esi
    Push(c, c.edi);  // 0059AD84 push edi
    W32(c.esp + 0x18u, c.ecx);  // 0059AD85 mov [esp+0x18], ecx
    if (ua != ub) {  // 0059AD89 jz 0x0059AD90
        c.eax = c.eax + 0x4u;  // 0059AD8B add eax, 0x04
        goto loc_0059AD92;  // 0059AD8E jmp 0x0059AD92
    }
    c.eax = 0u;  // 0059AD90 xor eax, eax
loc_0059AD92:
    c.esi = R32(c.eax);  // 0059AD92 mov esi, [eax]
    Push(c, 0xCu);  // 0059AD94 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059AD9C);  // 0059AD96 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059AD9C add esp, 0x04
    if (c.eax != c.ebp) {  // 0059ADA1 jz 0x0059ADB5
        W32(c.eax, 0x7F5BA0u);  // 0059ADA3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x598E80u);  // 0059ADA9 mov dword ptr [eax+0x04], 0x598E80
        W32(c.eax + 0x8u, c.esi);  // 0059ADB0 mov [eax+0x08], esi
        goto loc_0059ADB7;  // 0059ADB3 jmp 0x0059ADB7
    }
    c.eax = 0u;  // 0059ADB5 xor eax, eax
loc_0059ADB7:
    Push(c, c.ebp);  // 0059ADB7 push ebp
    Push(c, c.eax);  // 0059ADB8 push eax
    Push(c, c.esi);  // 0059ADB9 push esi
    Push(c, c.ebp);  // 0059ADBA push ebp
    Push(c, c.ebp);  // 0059ADBB push ebp
    Push(c, c.ebp);  // 0059ADBC push ebp
    CallAt(c, R32(0x92216Cu), 0x0059ADC3);  // 0059ADBD call [0x0092216C]
    c.eax = R32(0x921E54u);  // 0059ADC3 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059ADC8 add esp, 0x18
    if (c.eax != c.ebp) {  // 0059ADCD jz 0x0059ADD4
        c.ecx = c.eax + 0x4u;  // 0059ADCF lea ecx, [eax+0x04]
        goto loc_0059ADD6;  // 0059ADD2 jmp 0x0059ADD6
    }
    c.ecx = 0u;  // 0059ADD4 xor ecx, ecx
loc_0059ADD6:
    c.edx = R32(c.ecx);  // 0059ADD6 mov edx, [ecx]
    c.eax = 0xB6369017u;  // 0059ADD8 mov eax, 0xB6369017
    Push(c, c.eax);  // 0059ADDD push eax
    Push(c, c.ecx);  // 0059ADDE push ecx
    c.eax = c.esp;  // 0059ADDF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0059ADE1 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0059ADE5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0059ADEC);  // 0059ADE7 call 0x0011E570
    Push(c, 0x82E058u);  // 0059ADEC push 0x82E058
    Push(c, 0x834394u);  // 0059ADF1 push 0x834394
    CallAt(c, R32(0x9222E4u), 0x0059ADFC);  // 0059ADF6 call [0x009222E4]
    LoadSS(c, 0, R32(0x7F5CFCu));  // 0059ADFC movss xmm0, dword ptr [0x007F5CFC]
    c.ecx = R32(0x921E68u);  // 0059AE04 mov ecx, [0x00921E68]
    c.eax = c.esp + 0x44u;  // 0059AE0A lea eax, [esp+0x44]
    Push(c, c.eax);  // 0059AE0E push eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0059AE0F movss [esp+0x48], xmm0
    c.xmm[0] = X86Xmm{};  // 0059AE15 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0059AE18 push ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0059AE19 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0059AE1F movss [esp+0x54], xmm0
    CallAt(c, R32(0x9227FCu), 0x0059AE2B);  // 0059AE25 call [0x009227FC]
    c.eax = R32(0x921E54u);  // 0059AE2B mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059AE30 add esp, 0x18
    if (c.eax != c.ebp) {  // 0059AE35 jz 0x0059AE3C
        c.eax = c.eax + 0x4u;  // 0059AE37 add eax, 0x04
        goto loc_0059AE3E;  // 0059AE3A jmp 0x0059AE3E
    }
    c.eax = 0u;  // 0059AE3C xor eax, eax
loc_0059AE3E:
    c.esi = R32(c.eax);  // 0059AE3E mov esi, [eax]
    Push(c, 0xCu);  // 0059AE40 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059AE48);  // 0059AE42 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059AE48 add esp, 0x04
    if (c.eax != c.ebp) {  // 0059AE4D jz 0x0059AE61
        W32(c.eax, 0x7F5BA0u);  // 0059AE4F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569620u);  // 0059AE55 mov dword ptr [eax+0x04], 0x569620
        W32(c.eax + 0x8u, c.esi);  // 0059AE5C mov [eax+0x08], esi
        goto loc_0059AE63;  // 0059AE5F jmp 0x0059AE63
    }
    c.eax = 0u;  // 0059AE61 xor eax, eax
loc_0059AE63:
    Push(c, c.ebp);  // 0059AE63 push ebp
    Push(c, c.eax);  // 0059AE64 push eax
    Push(c, c.esi);  // 0059AE65 push esi
    Push(c, c.ebp);  // 0059AE66 push ebp
    Push(c, c.ebp);  // 0059AE67 push ebp
    Push(c, c.ebp);  // 0059AE68 push ebp
    CallAt(c, R32(0x922168u), 0x0059AE6F);  // 0059AE69 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0059AE6F add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x0059AE78);  // 0059AE72 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0059AE7A jz 0x0059AE85
        Push(c, c.ebp);  // 0059AE7C push ebp
        CallAt(c, 0x0011E540, 0x0059AE82);  // 0059AE7D call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0059AE82 add esp, 0x04
    }
    c.edx = R32(0x921E54u);  // 0059AE85 mov edx, [0x00921E54]
    W32(c.edx + 0x9F8u, 0x3u);  // 0059AE8B mov dword ptr [edx+0x9F8], 0x03
    LoadSS(c, 0, R32(0x922EB8u));  // 0059AE95 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x82DDA8u);  // 0059AE9D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0059AEA2 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0059AEA6 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0059AEAC movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0059AEB2 movss [esp+0x34], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0059AEB8 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0059AEBE movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0059AEC4 movss [esp+0x28], xmm0
    CallAt(c, 0x0011EB50, 0x0059AECF);  // 0059AECA call 0x0011EB50
    Push(c, 0x807564u);  // 0059AECF push 0x807564
    c.ecx = c.esp + 0x14u;  // 0059AED4 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebp);  // 0059AED8 mov [esp+0x4C], ebp
    CallAt(c, 0x0011EB50, 0x0059AEE1);  // 0059AEDC call 0x0011EB50
    Push(c, c.ebp);  // 0059AEE1 push ebp
    Push(c, c.ebp);  // 0059AEE2 push ebp
    c.eax = c.esp + 0x1Cu;  // 0059AEE3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0059AEE7 push eax
    c.ecx = c.esp + 0x1Cu;  // 0059AEE8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0059AEEC push ecx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0059AEED mov byte ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221D0u), 0x0059AEF8);  // 0059AEF2 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0059AEF8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0059AEFB lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.eax);  // 0059AEFF mov [esp+0x0C], eax
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0059AF03 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0059AF0D);  // 0059AF08 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0059AF0D or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0059AF10 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 0059AF14 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x0059AF1D);  // 0059AF18 call 0x0011D640
    c.eax = R32(c.esp + 0xCu);  // 0059AF1D mov eax, [esp+0x0C]
    if (c.eax == c.edi) {  // 0059AF23 jnz 0x0059AF44
        Push(c, 0x80752Cu);  // 0059AF25 push 0x80752C
        CallAt(c, 0x005B45B0, 0x0059AF2F);  // 0059AF2A call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 0059AF2F add esp, 0x04
        c.ecx = R32(c.esp + 0x40u);  // 0059AF32 mov ecx, [esp+0x40]
        W32(c.fs_base, c.ecx);  // 0059AF36 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0059AF3D pop edi
        c.esi = Pop(c);  // 0059AF3E pop esi
        c.ebp = Pop(c);  // 0059AF3F pop ebp
        c.esp = c.esp + 0x40u;  // 0059AF40 add esp, 0x40
        return Ret(c);  // 0059AF43 ret
    }
    Push(c, c.eax);  // 0059AF44 push eax
    c.edx = c.esp + 0x38u;  // 0059AF45 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0059AF49 push edx
    CallAt(c, R32(0x922AF0u), 0x0059AF50);  // 0059AF4A call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0059AF50 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0059AF52 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059AF56 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 0059AF59 mov ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.edx);  // 0059AF5D mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0059AF61 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0059AF64 push ecx
    c.edx = c.esp + 0x40u;  // 0059AF65 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0059AF69 push edx
    W32(c.esp + 0x40u, c.eax);  // 0059AF6A mov [esp+0x40], eax
    CallAt(c, R32(0x922AF8u), 0x0059AF74);  // 0059AF6E call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0059AF74 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0059AF76 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059AF7A mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0059AF7D mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0059AF81 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 0059AF84 mov [esp+0x34], eax
    c.eax = R32(0x921E54u);  // 0059AF88 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0059AF8D add esp, 0x10
    if (c.eax != c.ebp) {  // 0059AF92 jz 0x0059AF99
        c.eax = c.eax + 0x4u;  // 0059AF94 add eax, 0x04
        goto loc_0059AF9B;  // 0059AF97 jmp 0x0059AF9B
    }
    c.eax = 0u;  // 0059AF99 xor eax, eax
loc_0059AF9B:
    c.esi = R32(c.eax);  // 0059AF9B mov esi, [eax]
    Push(c, 0xCu);  // 0059AF9D push 0x0C
    CallAt(c, R32(0x922928u), 0x0059AFA5);  // 0059AF9F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059AFA5 add esp, 0x04
    if (c.eax != c.ebp) {  // 0059AFAA jz 0x0059AFBE
        W32(c.eax, 0x7F5BA0u);  // 0059AFAC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5691E0u);  // 0059AFB2 mov dword ptr [eax+0x04], 0x5691E0
        W32(c.eax + 0x8u, c.esi);  // 0059AFB9 mov [eax+0x08], esi
        goto loc_0059AFC0;  // 0059AFBC jmp 0x0059AFC0
    }
    c.eax = 0u;  // 0059AFBE xor eax, eax
loc_0059AFC0:
    Push(c, c.ebp);  // 0059AFC0 push ebp
    Push(c, c.eax);  // 0059AFC1 push eax
    Push(c, c.esi);  // 0059AFC2 push esi
    Push(c, c.ebp);  // 0059AFC3 push ebp
    Push(c, c.ebp);  // 0059AFC4 push ebp
    Push(c, c.ebp);  // 0059AFC5 push ebp
    CallAt(c, R32(0x92216Cu), 0x0059AFCC);  // 0059AFC6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059AFCC add esp, 0x18
    Push(c, 0x7FDEB4u);  // 0059AFCF push 0x7FDEB4
    c.ecx = c.esp + 0x14u;  // 0059AFD4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0059AFDD);  // 0059AFD8 call 0x0011EB50
    Push(c, 0x832430u);  // 0059AFDD push 0x832430
    c.ecx = c.esp + 0x18u;  // 0059AFE2 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, 0x2u);  // 0059AFE6 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x0059AFF3);  // 0059AFEE call 0x0011EB50
    c.eax = R32(0x921E54u);  // 0059AFF3 mov eax, [0x00921E54]
    Push(c, c.ebp);  // 0059AFF8 push ebp
    c.ecx = c.esp + 0x20u;  // 0059AFF9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0059AFFD push ecx
    c.edx = c.esp + 0x30u;  // 0059AFFE lea edx, [esp+0x30]
    Push(c, c.edx);  // 0059B002 push edx
    c.ecx = c.esp + 0x1Cu;  // 0059B003 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0059B007 push ecx
    c.edx = c.esp + 0x24u;  // 0059B008 lea edx, [esp+0x24]
    c.eax = c.eax + 0x88Cu;  // 0059B00C add eax, 0x88C
    Push(c, c.edx);  // 0059B011 push edx
    Push(c, c.eax);  // 0059B012 push eax
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 0059B013 mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9222FCu), 0x0059B01E);  // 0059B018 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0059B01E add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0059B021 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0059B025 mov esi, eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0059B027 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x0059B031);  // 0059B02C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0059B031 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 0059B035 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x0059B03E);  // 0059B039 call 0x0011D640
    c.eax = R32(0x921E54u);  // 0059B03E mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA20u);  // 0059B043 mov eax, [eax+0xA20]
    Push(c, c.eax);  // 0059B049 push eax
    CallAt(c, R32(0x92250Cu), 0x0059B050);  // 0059B04A call [0x0092250C]
    c.ecx = R32(0x921E54u);  // 0059B050 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA20u);  // 0059B056 mov eax, [ecx+0xA20]
    Push(c, c.esi);  // 0059B05C push esi
    Push(c, c.eax);  // 0059B05D push eax
    CallAt(c, R32(0x9224FCu), 0x0059B064);  // 0059B05E call [0x009224FC]
    c.edx = c.esp + 0x18u;  // 0059B064 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059B068 push edx
    Push(c, c.esi);  // 0059B069 push esi
    CallAt(c, R32(0x92287Cu), 0x0059B070);  // 0059B06A call [0x0092287C]
    Push(c, c.esi);  // 0059B070 push esi
    CallAt(c, R32(0x922880u), 0x0059B077);  // 0059B071 call [0x00922880]
    c.eax = R32(0x921E54u);  // 0059B077 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059B07C add esp, 0x18
    if (c.eax != c.ebp) {  // 0059B081 jz 0x0059B088
        c.eax = c.eax + 0x4u;  // 0059B083 add eax, 0x04
        goto loc_0059B08A;  // 0059B086 jmp 0x0059B08A
    }
    c.eax = 0u;  // 0059B088 xor eax, eax
loc_0059B08A:
    c.edi = R32(c.eax);  // 0059B08A mov edi, [eax]
    Push(c, 0xCu);  // 0059B08C push 0x0C
    CallAt(c, R32(0x922928u), 0x0059B094);  // 0059B08E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059B094 add esp, 0x04
    if (c.eax != c.ebp) {  // 0059B099 jz 0x0059B0AD
        W32(c.eax, 0x7F5BA0u);  // 0059B09B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x599120u);  // 0059B0A1 mov dword ptr [eax+0x04], 0x599120
        W32(c.eax + 0x8u, c.edi);  // 0059B0A8 mov [eax+0x08], edi
        goto loc_0059B0AF;  // 0059B0AB jmp 0x0059B0AF
    }
    c.eax = 0u;  // 0059B0AD xor eax, eax
loc_0059B0AF:
    Push(c, c.ebp);  // 0059B0AF push ebp
    Push(c, c.eax);  // 0059B0B0 push eax
    Push(c, c.edi);  // 0059B0B1 push edi
    Push(c, c.ebp);  // 0059B0B2 push ebp
    Push(c, c.ebp);  // 0059B0B3 push ebp
    Push(c, c.ebp);  // 0059B0B4 push ebp
    CallAt(c, R32(0x92216Cu), 0x0059B0BB);  // 0059B0B5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059B0BB add esp, 0x18
    c.eax = 0x485DE552u;  // 0059B0BE mov eax, 0x485DE552
    Push(c, c.eax);  // 0059B0C3 push eax
    Push(c, c.ecx);  // 0059B0C4 push ecx
    c.eax = c.esp;  // 0059B0C5 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0059B0C7 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0059B0CB mov [eax], esi
    CallAt(c, 0x0011E570, 0x0059B0D2);  // 0059B0CD call 0x0011E570
    Push(c, c.ebp);  // 0059B0D2 push ebp
    Push(c, 0x82C538u);  // 0059B0D3 push 0x82C538
    CallAt(c, R32(0x9222E8u), 0x0059B0DE);  // 0059B0D8 call [0x009222E8]
    Push(c, 0x2u);  // 0059B0DE push 0x02
    Push(c, 0x834394u);  // 0059B0E0 push 0x834394
    CallAt(c, R32(0x9222E8u), 0x0059B0EB);  // 0059B0E5 call [0x009222E8]
    c.eax = R32(0x921E54u);  // 0059B0EB mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059B0F0 add esp, 0x18
    if (c.eax != c.ebp) {  // 0059B0F5 jz 0x0059B0FC
        c.eax = c.eax + 0x4u;  // 0059B0F7 add eax, 0x04
        goto loc_0059B0FE;  // 0059B0FA jmp 0x0059B0FE
    }
    c.eax = 0u;  // 0059B0FC xor eax, eax
loc_0059B0FE:
    c.eax = R32(c.eax);  // 0059B0FE mov eax, [eax]
    Push(c, 0xC8DE08F3u);  // 0059B100 push 0xC8DE08F3
    Push(c, c.eax);  // 0059B105 push eax
    CallAt(c, R32(0x9221A4u), 0x0059B10C);  // 0059B106 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0059B10C mov eax, [0x00921E54]
    c.ecx = R32(c.esp + 0x20u);  // 0059B111 mov ecx, [esp+0x20]
    W32(c.eax + 0xC6Cu, c.ecx);  // 0059B115 mov [eax+0xC6C], ecx
    c.edx = R32(0x921E54u);  // 0059B11B mov edx, [0x00921E54]
    W32(c.edx + 0x9F8u, 0x2u);  // 0059B121 mov dword ptr [edx+0x9F8], 0x02
    c.eax = R32(0x921E54u);  // 0059B12B mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 0059B130 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 0059B136 push ecx
    c.edx = c.esp + 0x40u;  // 0059B137 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0059B13B push edx
    CallAt(c, R32(0x922B20u), 0x0059B142);  // 0059B13C call [0x00922B20]
    c.ecx = R32(0x921E54u);  // 0059B142 mov ecx, [0x00921E54]
    c.edx = R32(c.eax);  // 0059B148 mov edx, [eax]
    c.ecx = c.ecx + 0x950u;  // 0059B14A add ecx, 0x950
    W32(c.ecx, c.edx);  // 0059B150 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0059B152 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0059B155 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 0059B158 mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 0059B15B mov [ecx+0x08], eax
    c.ecx = R32(0x921E54u);  // 0059B15E mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA20u);  // 0059B164 mov eax, [ecx+0xA20]
    Push(c, c.eax);  // 0059B16A push eax
    CallAt(c, R32(0x92250Cu), 0x0059B171);  // 0059B16B call [0x0092250C]
    Push(c, c.esi);  // 0059B171 push esi
    CallAt(c, R32(0x922540u), 0x0059B178);  // 0059B172 call [0x00922540]
    c.eax = R32(0x921E54u);  // 0059B178 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059B17D add esp, 0x18
    if (c.eax != c.ebp) {  // 0059B182 jz 0x0059B189
        c.eax = c.eax + 0x4u;  // 0059B184 add eax, 0x04
        goto loc_0059B18B;  // 0059B187 jmp 0x0059B18B
    }
    c.eax = 0u;  // 0059B189 xor eax, eax
loc_0059B18B:
    c.eax = R32(c.eax);  // 0059B18B mov eax, [eax]
    Push(c, 0xC8C84A20u);  // 0059B18D push 0xC8C84A20
    Push(c, c.eax);  // 0059B192 push eax
    CallAt(c, R32(0x9221A4u), 0x0059B199);  // 0059B193 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0059B199 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0059B19E add esp, 0x08
    if (c.eax != c.ebp) {  // 0059B1A3 jz 0x0059B1AA
        c.eax = c.eax + 0x4u;  // 0059B1A5 add eax, 0x04
        goto loc_0059B1AC;  // 0059B1A8 jmp 0x0059B1AC
    }
    c.eax = 0u;  // 0059B1AA xor eax, eax
loc_0059B1AC:
    c.esi = R32(c.eax);  // 0059B1AC mov esi, [eax]
    Push(c, 0xCu);  // 0059B1AE push 0x0C
    CallAt(c, R32(0x922928u), 0x0059B1B6);  // 0059B1B0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059B1B6 add esp, 0x04
    if (c.eax != c.ebp) {  // 0059B1BB jz 0x0059B1CF
        W32(c.eax, 0x7F5BA0u);  // 0059B1BD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5699A0u);  // 0059B1C3 mov dword ptr [eax+0x04], 0x5699A0
        W32(c.eax + 0x8u, c.esi);  // 0059B1CA mov [eax+0x08], esi
        goto loc_0059B1D1;  // 0059B1CD jmp 0x0059B1D1
    }
    c.eax = 0u;  // 0059B1CF xor eax, eax
loc_0059B1D1:
    Push(c, c.ebp);  // 0059B1D1 push ebp
    Push(c, c.eax);  // 0059B1D2 push eax
    Push(c, c.esi);  // 0059B1D3 push esi
    Push(c, c.ebp);  // 0059B1D4 push ebp
    Push(c, c.ebp);  // 0059B1D5 push ebp
    Push(c, c.ebp);  // 0059B1D6 push ebp
    CallAt(c, R32(0x92216Cu), 0x0059B1DD);  // 0059B1D7 call [0x0092216C]
    Push(c, 0x40000000u);  // 0059B1DD push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0059B1E7);  // 0059B1E2 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 0059B1E7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059B1ED mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059B1F3 add esi, 0xC94
    c.esp = c.esp + 0x1Cu;  // 0059B1F9 add esp, 0x1C
    ua = c.eax;
    c.edi = 0x7u;  // 0059B1FE mov edi, 0x07
    c.ebp = 0x3u;  // 0059B203 mov ebp, 0x03
    if (int32_t(ua) == 0) {  // 0059B208 jnbe 0x0059B215
        Push(c, 0x4u);  // 0059B20A push 0x04
        Push(c, 0x1u);  // 0059B20C push 0x01
        c.ecx = c.esi;  // 0059B20E mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059B215);  // 0059B210 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059B215 mov esi, [esi]
    c.eax = R32(c.esi);  // 0059B217 mov eax, [esi]
    Push(c, c.ecx);  // 0059B219 push ecx
    c.ecx = c.esp;  // 0059B21A mov ecx, esp
    Push(c, c.edi);  // 0059B21C push edi
    Push(c, c.ebp);  // 0059B21D push ebp
    W8(c.ecx, uint8_t(0x1u));  // 0059B21E mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059B221 push ecx
    c.ecx = c.esp;  // 0059B222 mov ecx, esp
    W32(c.ecx, c.eax);  // 0059B224 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059B22B);  // 0059B226 call 0x00593690
    Push(c, 0x3FC00000u);  // 0059B22B push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0059B235);  // 0059B230 call 0x0011E4F0
    c.edx = R32(0x921E54u);  // 0059B235 mov edx, [0x00921E54]
    Push(c, 0x3F000000u);  // 0059B23B push 0x3F000000
    W8(c.edx + 0xA14u, uint8_t(0x1u));  // 0059B240 mov byte ptr [edx+0xA14], 0x01
    CallAt(c, 0x0011E4F0, 0x0059B24C);  // 0059B247 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 0059B24C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059B252 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059B258 add esi, 0xC94
    c.esp = c.esp + 0x18u;  // 0059B25E add esp, 0x18
    ua = c.eax;
    c.edi = 0xBu;  // 0059B263 mov edi, 0x0B
    c.ebp = 0x3u;  // 0059B268 mov ebp, 0x03
    if (int32_t(ua) == 0) {  // 0059B26D jnbe 0x0059B27A
        Push(c, 0x4u);  // 0059B26F push 0x04
        Push(c, 0x1u);  // 0059B271 push 0x01
        c.ecx = c.esi;  // 0059B273 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059B27A);  // 0059B275 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059B27A mov esi, [esi]
    c.eax = R32(c.esi);  // 0059B27C mov eax, [esi]
    Push(c, c.ecx);  // 0059B27E push ecx
    c.ecx = c.esp;  // 0059B27F mov ecx, esp
    Push(c, c.edi);  // 0059B281 push edi
    Push(c, c.ebp);  // 0059B282 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 0059B283 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059B286 push ecx
    c.ecx = c.esp;  // 0059B287 mov ecx, esp
    W32(c.ecx, c.eax);  // 0059B289 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059B290);  // 0059B28B call 0x00593690
    c.eax = R32(0x921E54u);  // 0059B290 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0059B295 add esp, 0x10
    if (c.eax != 0) {  // 0059B29A jz 0x0059B2A1
        c.eax = c.eax + 0x4u;  // 0059B29C add eax, 0x04
        goto loc_0059B2A3;  // 0059B29F jmp 0x0059B2A3
    }
    c.eax = 0u;  // 0059B2A1 xor eax, eax
loc_0059B2A3:
    c.eax = R32(c.eax);  // 0059B2A3 mov eax, [eax]
    c.ecx = 0xF0CF45DDu;  // 0059B2A5 mov ecx, 0xF0CF45DD
    Push(c, c.ecx);  // 0059B2AA push ecx
    Push(c, c.ecx);  // 0059B2AB push ecx
    c.ecx = c.esp;  // 0059B2AC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0059B2AE mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 0059B2B2 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0059B2B9);  // 0059B2B4 call 0x0011E570
    c.eax = R32(0x921E54u);  // 0059B2B9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0059B2BE add esp, 0x08
    if (c.eax != 0) {  // 0059B2C3 jz 0x0059B2CA
        c.eax = c.eax + 0x4u;  // 0059B2C5 add eax, 0x04
        goto loc_0059B2CC;  // 0059B2C8 jmp 0x0059B2CC
    }
    c.eax = 0u;  // 0059B2CA xor eax, eax
loc_0059B2CC:
    c.eax = R32(c.eax);  // 0059B2CC mov eax, [eax]
    Push(c, 0xDADE08F3u);  // 0059B2CE push 0xDADE08F3
    Push(c, c.eax);  // 0059B2D3 push eax
    CallAt(c, R32(0x9221A4u), 0x0059B2DA);  // 0059B2D4 call [0x009221A4]
    c.ecx = R32(0x921E54u);  // 0059B2DA mov ecx, [0x00921E54]
    Push(c, 0x3FC00000u);  // 0059B2E0 push 0x3FC00000
    W8(c.ecx + 0xC41u, uint8_t(0x0u));  // 0059B2E5 mov byte ptr [ecx+0xC41], 0x00
    CallAt(c, 0x0011E4F0, 0x0059B2F1);  // 0059B2EC call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 0059B2F1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059B2F7 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059B2FD add esi, 0xC94
    c.esp = c.esp + 0xCu;  // 0059B303 add esp, 0x0C
    ua = c.eax;
    c.edi = 0x1u;  // 0059B308 mov edi, 0x01
    c.ebp = 0x4u;  // 0059B30D mov ebp, 0x04
    if (int32_t(ua) == 0) {  // 0059B312 jnbe 0x0059B31D
        Push(c, c.ebp);  // 0059B314 push ebp
        Push(c, c.edi);  // 0059B315 push edi
        c.ecx = c.esi;  // 0059B316 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059B31D);  // 0059B318 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059B31D mov esi, [esi]
    c.eax = R32(c.esi);  // 0059B31F mov eax, [esi]
    Push(c, c.ecx);  // 0059B321 push ecx
    c.ecx = c.esp;  // 0059B322 mov ecx, esp
    Push(c, c.edi);  // 0059B324 push edi
    Push(c, c.ebp);  // 0059B325 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 0059B326 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059B329 push ecx
    c.ecx = c.esp;  // 0059B32A mov ecx, esp
    W32(c.ecx, c.eax);  // 0059B32C mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059B333);  // 0059B32E call 0x00593690
    c.eax = R32(0x921E54u);  // 0059B333 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0059B338 add esp, 0x10
    if (c.eax != 0) {  // 0059B33D jz 0x0059B344
        c.eax = c.eax + 0x4u;  // 0059B33F add eax, 0x04
        goto loc_0059B346;  // 0059B342 jmp 0x0059B346
    }
    c.eax = 0u;  // 0059B344 xor eax, eax
loc_0059B346:
    c.esi = R32(c.eax);  // 0059B346 mov esi, [eax]
    Push(c, 0xCu);  // 0059B348 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059B350);  // 0059B34A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059B350 add esp, 0x04
    if (c.eax != 0) {  // 0059B355 jz 0x0059B369
        W32(c.eax, 0x7F5BA0u);  // 0059B357 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5780F0u);  // 0059B35D mov dword ptr [eax+0x04], 0x5780F0
        W32(c.eax + 0x8u, c.esi);  // 0059B364 mov [eax+0x08], esi
        goto loc_0059B36B;  // 0059B367 jmp 0x0059B36B
    }
    c.eax = 0u;  // 0059B369 xor eax, eax
loc_0059B36B:
    Push(c, 0x0u);  // 0059B36B push 0x00
    Push(c, c.eax);  // 0059B36D push eax
    Push(c, c.esi);  // 0059B36E push esi
    Push(c, 0x0u);  // 0059B36F push 0x00
    Push(c, 0x0u);  // 0059B371 push 0x00
    Push(c, 0x0u);  // 0059B373 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059B37B);  // 0059B375 call [0x0092216C]
    c.ecx = R32(c.esp + 0x58u);  // 0059B37B mov ecx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 0059B37F add esp, 0x18
    c.edi = Pop(c);  // 0059B382 pop edi
    c.esi = Pop(c);  // 0059B383 pop esi
    W32(c.fs_base, c.ecx);  // 0059B384 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0059B38B pop ebp
    c.esp = c.esp + 0x40u;  // 0059B38C add esp, 0x40
    return Ret(c);  // 0059B38F ret
}

// BroLvl_libeator_EndOn_ScrIface_Alloc_ace (005ACEA0): calls the script interface's Scr_EndOn, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_ReserveIntNeg1_PROLOGUE ("ace"), BroLvl_liberator_SpawnConvoyPlanes, ScrCall_SendGameMessageBoldCStr_LIBEATOR, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_AttachPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_StartPath, Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_LIBEATOR, DynArray_ReserveIntNeg1_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_AttachPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_StartPath, Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_LIBEATOR, DynArray_ReserveIntNeg1_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_AttachPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_StartPath; threads of BroLvl_liberator_BomberPathSpeedThink, BroLvl_liberator_FighterFlyby; in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_ScrIface_Alloc_ace(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005ACEA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005ACEA6 push 0xFFFFFFFF
    Push(c, 0x34DC1Eu);  // 005ACEA8 push 0x34DC1E
    Push(c, c.eax);  // 005ACEAD push eax
    c.eax = R32(0x921E54u);  // 005ACEAE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005ACEB3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005ACEBA sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 005ACEBF push ebx
    Push(c, c.esi);  // 005ACEC0 push esi
    Push(c, c.edi);  // 005ACEC1 push edi
    if (ua != 0) {  // 005ACEC2 jz 0x005ACEC9
        c.eax = c.eax + 0x4u;  // 005ACEC4 add eax, 0x04
        goto loc_005ACECB;  // 005ACEC7 jmp 0x005ACECB
    }
    c.eax = 0u;  // 005ACEC9 xor eax, eax
loc_005ACECB:
    c.eax = R32(c.eax);  // 005ACECB mov eax, [eax]
    Push(c, 0xC7309F8u);  // 005ACECD push 0xC7309F8
    Push(c, c.eax);  // 005ACED2 push eax
    CallAt(c, R32(0x922188u), 0x005ACED9);  // 005ACED3 call [0x00922188]
    c.eax = R32(0x921E54u);  // 005ACED9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005ACEDE add esp, 0x08
    if (c.eax != 0) {  // 005ACEE3 jz 0x005ACEEA
        c.eax = c.eax + 0x4u;  // 005ACEE5 add eax, 0x04
        goto loc_005ACEEC;  // 005ACEE8 jmp 0x005ACEEC
    }
    c.eax = 0u;  // 005ACEEA xor eax, eax
loc_005ACEEC:
    c.esi = R32(c.eax);  // 005ACEEC mov esi, [eax]
    Push(c, 0xCu);  // 005ACEEE push 0x0C
    CallAt(c, R32(0x922928u), 0x005ACEF6);  // 005ACEF0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005ACEF6 add esp, 0x04
    if (c.eax != 0) {  // 005ACEFB jz 0x005ACF0F
        W32(c.eax, 0x7F5BA0u);  // 005ACEFD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5AB580u);  // 005ACF03 mov dword ptr [eax+0x04], 0x5AB580
        W32(c.eax + 0x8u, c.esi);  // 005ACF0A mov [eax+0x08], esi
        goto loc_005ACF11;  // 005ACF0D jmp 0x005ACF11
    }
    c.eax = 0u;  // 005ACF0F xor eax, eax
loc_005ACF11:
    Push(c, 0x0u);  // 005ACF11 push 0x00
    Push(c, c.eax);  // 005ACF13 push eax
    Push(c, c.esi);  // 005ACF14 push esi
    Push(c, 0x0u);  // 005ACF15 push 0x00
    Push(c, 0x0u);  // 005ACF17 push 0x00
    Push(c, 0x0u);  // 005ACF19 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005ACF21);  // 005ACF1B call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005ACF21 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005ACF26 add esp, 0x18
    if (c.eax != 0) {  // 005ACF2B jz 0x005ACF32
        c.edi = c.eax + 0x4u;  // 005ACF2D lea edi, [eax+0x04]
        goto loc_005ACF34;  // 005ACF30 jmp 0x005ACF34
    }
    c.edi = 0u;  // 005ACF32 xor edi, edi
loc_005ACF34:
    Push(c, c.ecx);  // 005ACF34 push ecx
    c.ecx = c.esp;  // 005ACF35 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005ACF37 mov [esp+0x10], esp
    Push(c, 0x8083A4u);  // 005ACF3B push 0x8083A4
    CallAt(c, 0x0011EB50, 0x005ACF45);  // 005ACF40 call 0x0011EB50
    Push(c, c.ecx);  // 005ACF45 push ecx
    c.eax = c.esp;  // 005ACF46 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 005ACF48 mov byte ptr [eax], 0x00
    c.esi = R32(0x921E54u);  // 005ACF4B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x89Cu);  // 005ACF51 mov eax, [esi+0x89C]
    c.esi = c.esi + 0x894u;  // 005ACF57 add esi, 0x894
    ua = c.eax;
    W32(c.esp + 0x24u, 0x0u);  // 005ACF5F mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x18u, c.esp);  // 005ACF67 mov [esp+0x18], esp
    if (int32_t(ua) == 0) {  // 005ACF6B jnbe 0x005ACF78
        Push(c, 0x4u);  // 005ACF6D push 0x04
        Push(c, 0x1u);  // 005ACF6F push 0x01
        c.ecx = c.esi;  // 005ACF71 mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x005ACF78);  // 005ACF73 call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 005ACF78 mov esi, [esi]
    c.eax = R32(c.esi);  // 005ACF7A mov eax, [esi]
    Push(c, c.eax);  // 005ACF7C push eax
    Push(c, c.ecx);  // 005ACF7D push ecx
    c.eax = c.esp;  // 005ACF7E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005ACF80 mov [esp+0x20], esp
    Push(c, c.ecx);  // 005ACF84 push ecx
    W32(c.eax, 0x2u);  // 005ACF85 mov dword ptr [eax], 0x02
    c.ecx = R32(c.edi);  // 005ACF8B mov ecx, [edi]
    c.eax = c.esp;  // 005ACF8D mov eax, esp
    c.edx = c.esp + 0x20u;  // 005ACF8F lea edx, [esp+0x20]
    W32(c.esp + 0x24u, c.esp);  // 005ACF93 mov [esp+0x24], esp
    Push(c, c.edx);  // 005ACF97 push edx
    W32(c.eax, c.ecx);  // 005ACF98 mov [eax], ecx
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005ACF9A mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x005A06C0, 0x005ACFA7);  // 005ACFA2 call 0x005A06C0
    c.eax = R32(0x921E54u);  // 005ACFA7 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 005ACFAC mov cl, byte ptr [eax+0xB68]
    c.esp = c.esp + 0x18u;  // 005ACFB2 add esp, 0x18
    if ((c.ecx & 0xFF) != 0) {  // 005ACFB7 jz 0x005ACFC6
        Push(c, 0x808394u);  // 005ACFB9 push 0x808394
        CallAt(c, 0x005B45B0, 0x005ACFC3);  // 005ACFBE call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005ACFC3 add esp, 0x04
    }
    c.esi = R32(0x921E54u);  // 005ACFC6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x89Cu);  // 005ACFCC mov eax, [esi+0x89C]
    c.esi = c.esi + 0x894u;  // 005ACFD2 add esi, 0x894
    if (int32_t(c.eax) == 0) {  // 005ACFDA jnbe 0x005ACFE7
        Push(c, 0x4u);  // 005ACFDC push 0x04
        Push(c, 0x1u);  // 005ACFDE push 0x01
        c.ecx = c.esi;  // 005ACFE0 mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x005ACFE7);  // 005ACFE2 call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 005ACFE7 mov esi, [esi]
    Push(c, c.esi);  // 005ACFE9 push esi
    c.esi = R32(c.esp + 0x10u);  // 005ACFEA mov esi, [esp+0x10]
    Push(c, c.esi);  // 005ACFEE push esi
    CallAt(c, R32(0x92287Cu), 0x005ACFF5);  // 005ACFEF call [0x0092287C]
    Push(c, 0xCu);  // 005ACFF5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005ACFFD);  // 005ACFF7 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005ACFFD add esp, 0x0C
    if (c.eax != 0) {  // 005AD002 jz 0x005AD016
        W32(c.eax, 0x7F5BA0u);  // 005AD004 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57C1F0u);  // 005AD00A mov dword ptr [eax+0x04], 0x57C1F0
        W32(c.eax + 0x8u, c.esi);  // 005AD011 mov [eax+0x08], esi
        goto loc_005AD018;  // 005AD014 jmp 0x005AD018
    }
    c.eax = 0u;  // 005AD016 xor eax, eax
loc_005AD018:
    Push(c, 0x0u);  // 005AD018 push 0x00
    Push(c, c.eax);  // 005AD01A push eax
    Push(c, c.esi);  // 005AD01B push esi
    Push(c, 0x0u);  // 005AD01C push 0x00
    Push(c, 0x0u);  // 005AD01E push 0x00
    Push(c, 0x0u);  // 005AD020 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD028);  // 005AD022 call [0x0092216C]
    Push(c, 0xCu);  // 005AD028 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AD030);  // 005AD02A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005AD030 add esp, 0x1C
    if (c.eax != 0) {  // 005AD035 jz 0x005AD049
        W32(c.eax, 0x7F5BA0u);  // 005AD037 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59CDD0u);  // 005AD03D mov dword ptr [eax+0x04], 0x59CDD0
        W32(c.eax + 0x8u, c.esi);  // 005AD044 mov [eax+0x08], esi
        goto loc_005AD04B;  // 005AD047 jmp 0x005AD04B
    }
    c.eax = 0u;  // 005AD049 xor eax, eax
loc_005AD04B:
    Push(c, 0x0u);  // 005AD04B push 0x00
    Push(c, c.eax);  // 005AD04D push eax
    Push(c, c.esi);  // 005AD04E push esi
    Push(c, 0x0u);  // 005AD04F push 0x00
    Push(c, 0x0u);  // 005AD051 push 0x00
    Push(c, 0x0u);  // 005AD053 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD05B);  // 005AD055 call [0x0092216C]
    Push(c, 0xCu);  // 005AD05B push 0x0C
    CallAt(c, R32(0x922928u), 0x005AD063);  // 005AD05D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005AD063 add esp, 0x1C
    if (c.eax != 0) {  // 005AD068 jz 0x005AD07C
        W32(c.eax, 0x7F5BA0u);  // 005AD06A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x599960u);  // 005AD070 mov dword ptr [eax+0x04], 0x599960
        W32(c.eax + 0x8u, c.esi);  // 005AD077 mov [eax+0x08], esi
        goto loc_005AD07E;  // 005AD07A jmp 0x005AD07E
    }
    c.eax = 0u;  // 005AD07C xor eax, eax
loc_005AD07E:
    Push(c, 0x0u);  // 005AD07E push 0x00
    Push(c, c.eax);  // 005AD080 push eax
    Push(c, c.esi);  // 005AD081 push esi
    Push(c, 0x0u);  // 005AD082 push 0x00
    Push(c, 0x0u);  // 005AD084 push 0x00
    Push(c, 0x0u);  // 005AD086 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD08E);  // 005AD088 call [0x0092216C]
    Push(c, c.esi);  // 005AD08E push esi
    CallAt(c, 0x0011DB20, 0x005AD094);  // 005AD08F call 0x0011DB20
    c.edi = c.eax;  // 005AD094 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 005AD096 add esp, 0x1C
    if (c.edi == 0) {  // 005AD09B jnz 0x005AD0A2
        c.edi = 0x922E94u;  // 005AD09D mov edi, 0x922E94
    }
    Push(c, 0xC44u);  // 005AD0A2 push 0xC44
    c.ecx = c.edi;  // 005AD0A7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AD0AE);  // 005AD0A9 call 0x0011DB70
    if (c.eax == 0) {  // 005AD0B0 jnz 0x005AD0C4
        c.eax = R32(0x922EC0u);  // 005AD0B2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AD0B7 push eax
        Push(c, 0xC44u);  // 005AD0B8 push 0xC44
        c.ecx = c.edi;  // 005AD0BD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AD0C4);  // 005AD0BF call 0x0011EA10
    }
    Push(c, 0xCu);  // 005AD0C4 push 0x0C
    W32(c.eax, 0x6u);  // 005AD0C6 mov dword ptr [eax], 0x06
    CallAt(c, R32(0x922928u), 0x005AD0D2);  // 005AD0CC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AD0D2 add esp, 0x04
    if (c.eax != 0) {  // 005AD0D7 jz 0x005AD0EB
        W32(c.eax, 0x7F5BA0u);  // 005AD0D9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57CC20u);  // 005AD0DF mov dword ptr [eax+0x04], 0x57CC20
        W32(c.eax + 0x8u, c.esi);  // 005AD0E6 mov [eax+0x08], esi
        goto loc_005AD0ED;  // 005AD0E9 jmp 0x005AD0ED
    }
    c.eax = 0u;  // 005AD0EB xor eax, eax
loc_005AD0ED:
    Push(c, 0x0u);  // 005AD0ED push 0x00
    Push(c, c.eax);  // 005AD0EF push eax
    Push(c, c.esi);  // 005AD0F0 push esi
    Push(c, 0x0u);  // 005AD0F1 push 0x00
    Push(c, 0x0u);  // 005AD0F3 push 0x00
    Push(c, 0x0u);  // 005AD0F5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD0FD);  // 005AD0F7 call [0x0092216C]
    Push(c, c.esi);  // 005AD0FD push esi
    CallAt(c, R32(0x922880u), 0x005AD104);  // 005AD0FE call [0x00922880]
    c.esp = c.esp + 0x1Cu;  // 005AD104 add esp, 0x1C
    c.eax = 0x485DE552u;  // 005AD107 mov eax, 0x485DE552
    Push(c, c.eax);  // 005AD10C push eax
    Push(c, c.ecx);  // 005AD10D push ecx
    c.eax = c.esp;  // 005AD10E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005AD110 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005AD114 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005AD11B);  // 005AD116 call 0x0011E570
    c.ecx = R32(0x921E54u);  // 005AD11B mov ecx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xB68u)));  // 005AD121 mov al, byte ptr [ecx+0xB68]
    c.esp = c.esp + 0x8u;  // 005AD127 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 005AD12C jz 0x005AD13B
        Push(c, 0x808384u);  // 005AD12E push 0x808384
        CallAt(c, 0x005B45B0, 0x005AD138);  // 005AD133 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005AD138 add esp, 0x04
    }
    c.edi = R32(0x921E54u);  // 005AD13B mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x89Cu);  // 005AD141 mov eax, [edi+0x89C]
    c.edi = c.edi + 0x894u;  // 005AD147 add edi, 0x894
    if (c.eax <= 0x1u) {  // 005AD150 jnbe 0x005AD15D
        Push(c, 0x5u);  // 005AD152 push 0x05
        Push(c, 0x2u);  // 005AD154 push 0x02
        c.ecx = c.edi;  // 005AD156 mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x005AD15D);  // 005AD158 call 0x0045C4A0
    }
    c.edi = R32(c.edi);  // 005AD15D mov edi, [edi]
    Push(c, c.esi);  // 005AD15F push esi
    c.edi = c.edi + 0x4u;  // 005AD160 add edi, 0x04
    CallAt(c, 0x0011DB20, 0x005AD168);  // 005AD163 call 0x0011DB20
    c.ebx = c.eax;  // 005AD168 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005AD16A add esp, 0x04
    if (c.ebx == 0) {  // 005AD16F jnz 0x005AD176
        c.ebx = 0x922E94u;  // 005AD171 mov ebx, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 005AD176 push 0xFD2768EA
    c.ecx = c.ebx;  // 005AD17B mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005AD182);  // 005AD17D call 0x0011DB70
    if (c.eax == 0) {  // 005AD184 jnz 0x005AD194
        Push(c, 0xFFFFFFFFu);  // 005AD186 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 005AD188 push 0xFD2768EA
        c.ecx = c.ebx;  // 005AD18D mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x005AD194);  // 005AD18F call 0x0011EA10
    }
    c.edx = R32(c.edi);  // 005AD194 mov edx, [edi]
    W32(c.eax, c.edx);  // 005AD196 mov [eax], edx
    c.edi = R32(0x921E54u);  // 005AD198 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x89Cu);  // 005AD19E mov eax, [edi+0x89C]
    c.edi = c.edi + 0x894u;  // 005AD1A4 add edi, 0x894
    if (c.eax <= 0x1u) {  // 005AD1AD jnbe 0x005AD1BA
        Push(c, 0x5u);  // 005AD1AF push 0x05
        Push(c, 0x2u);  // 005AD1B1 push 0x02
        c.ecx = c.edi;  // 005AD1B3 mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x005AD1BA);  // 005AD1B5 call 0x0045C4A0
    }
    c.eax = R32(c.edi);  // 005AD1BA mov eax, [edi]
    c.eax = c.eax + 0x4u;  // 005AD1BC add eax, 0x04
    Push(c, c.eax);  // 005AD1BF push eax
    Push(c, c.esi);  // 005AD1C0 push esi
    CallAt(c, R32(0x92287Cu), 0x005AD1C7);  // 005AD1C1 call [0x0092287C]
    Push(c, 0xCu);  // 005AD1C7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AD1CF);  // 005AD1C9 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005AD1CF add esp, 0x0C
    if (c.eax != 0) {  // 005AD1D4 jz 0x005AD1E8
        W32(c.eax, 0x7F5BA0u);  // 005AD1D6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57C1F0u);  // 005AD1DC mov dword ptr [eax+0x04], 0x57C1F0
        W32(c.eax + 0x8u, c.esi);  // 005AD1E3 mov [eax+0x08], esi
        goto loc_005AD1EA;  // 005AD1E6 jmp 0x005AD1EA
    }
    c.eax = 0u;  // 005AD1E8 xor eax, eax
loc_005AD1EA:
    Push(c, 0x0u);  // 005AD1EA push 0x00
    Push(c, c.eax);  // 005AD1EC push eax
    Push(c, c.esi);  // 005AD1ED push esi
    Push(c, 0x0u);  // 005AD1EE push 0x00
    Push(c, 0x0u);  // 005AD1F0 push 0x00
    Push(c, 0x0u);  // 005AD1F2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD1FA);  // 005AD1F4 call [0x0092216C]
    Push(c, 0xCu);  // 005AD1FA push 0x0C
    CallAt(c, R32(0x922928u), 0x005AD202);  // 005AD1FC call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005AD202 add esp, 0x1C
    if (c.eax != 0) {  // 005AD207 jz 0x005AD21B
        W32(c.eax, 0x7F5BA0u);  // 005AD209 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59CDD0u);  // 005AD20F mov dword ptr [eax+0x04], 0x59CDD0
        W32(c.eax + 0x8u, c.esi);  // 005AD216 mov [eax+0x08], esi
        goto loc_005AD21D;  // 005AD219 jmp 0x005AD21D
    }
    c.eax = 0u;  // 005AD21B xor eax, eax
loc_005AD21D:
    Push(c, 0x0u);  // 005AD21D push 0x00
    Push(c, c.eax);  // 005AD21F push eax
    Push(c, c.esi);  // 005AD220 push esi
    Push(c, 0x0u);  // 005AD221 push 0x00
    Push(c, 0x0u);  // 005AD223 push 0x00
    Push(c, 0x0u);  // 005AD225 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD22D);  // 005AD227 call [0x0092216C]
    Push(c, c.esi);  // 005AD22D push esi
    CallAt(c, 0x0011DB20, 0x005AD233);  // 005AD22E call 0x0011DB20
    c.edi = c.eax;  // 005AD233 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 005AD235 add esp, 0x1C
    if (c.edi == 0) {  // 005AD23A jnz 0x005AD241
        c.edi = 0x922E94u;  // 005AD23C mov edi, 0x922E94
    }
    Push(c, 0xC44u);  // 005AD241 push 0xC44
    c.ecx = c.edi;  // 005AD246 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AD24D);  // 005AD248 call 0x0011DB70
    if (c.eax == 0) {  // 005AD24F jnz 0x005AD263
        c.eax = R32(0x922EC0u);  // 005AD251 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AD256 push eax
        Push(c, 0xC44u);  // 005AD257 push 0xC44
        c.ecx = c.edi;  // 005AD25C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AD263);  // 005AD25E call 0x0011EA10
    }
    Push(c, 0xCu);  // 005AD263 push 0x0C
    W32(c.eax, 0x6u);  // 005AD265 mov dword ptr [eax], 0x06
    CallAt(c, R32(0x922928u), 0x005AD271);  // 005AD26B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AD271 add esp, 0x04
    if (c.eax != 0) {  // 005AD276 jz 0x005AD28A
        W32(c.eax, 0x7F5BA0u);  // 005AD278 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57CC20u);  // 005AD27E mov dword ptr [eax+0x04], 0x57CC20
        W32(c.eax + 0x8u, c.esi);  // 005AD285 mov [eax+0x08], esi
        goto loc_005AD28C;  // 005AD288 jmp 0x005AD28C
    }
    c.eax = 0u;  // 005AD28A xor eax, eax
loc_005AD28C:
    Push(c, 0x0u);  // 005AD28C push 0x00
    Push(c, c.eax);  // 005AD28E push eax
    Push(c, c.esi);  // 005AD28F push esi
    Push(c, 0x0u);  // 005AD290 push 0x00
    Push(c, 0x0u);  // 005AD292 push 0x00
    Push(c, 0x0u);  // 005AD294 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD29C);  // 005AD296 call [0x0092216C]
    Push(c, c.esi);  // 005AD29C push esi
    CallAt(c, R32(0x922880u), 0x005AD2A3);  // 005AD29D call [0x00922880]
    c.esp = c.esp + 0x1Cu;  // 005AD2A3 add esp, 0x1C
    c.eax = 0x485DE552u;  // 005AD2A6 mov eax, 0x485DE552
    Push(c, c.eax);  // 005AD2AB push eax
    Push(c, c.ecx);  // 005AD2AC push ecx
    c.eax = c.esp;  // 005AD2AD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005AD2AF mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005AD2B3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005AD2BA);  // 005AD2B5 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005AD2BA mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 005AD2BF mov cl, byte ptr [eax+0xB68]
    c.esp = c.esp + 0x8u;  // 005AD2C5 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 005AD2CA jz 0x005AD2D9
        Push(c, 0x808374u);  // 005AD2CC push 0x808374
        CallAt(c, 0x005B45B0, 0x005AD2D6);  // 005AD2D1 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005AD2D6 add esp, 0x04
    }
    c.edi = R32(0x921E54u);  // 005AD2D9 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x89Cu);  // 005AD2DF mov eax, [edi+0x89C]
    c.edi = c.edi + 0x894u;  // 005AD2E5 add edi, 0x894
    if (c.eax <= 0x2u) {  // 005AD2EE jnbe 0x005AD2FB
        Push(c, 0x6u);  // 005AD2F0 push 0x06
        Push(c, 0x3u);  // 005AD2F2 push 0x03
        c.ecx = c.edi;  // 005AD2F4 mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x005AD2FB);  // 005AD2F6 call 0x0045C4A0
    }
    c.edi = R32(c.edi);  // 005AD2FB mov edi, [edi]
    Push(c, c.esi);  // 005AD2FD push esi
    c.edi = c.edi + 0x8u;  // 005AD2FE add edi, 0x08
    CallAt(c, 0x0011DB20, 0x005AD306);  // 005AD301 call 0x0011DB20
    c.ebx = c.eax;  // 005AD306 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005AD308 add esp, 0x04
    if (c.ebx == 0) {  // 005AD30D jnz 0x005AD314
        c.ebx = 0x922E94u;  // 005AD30F mov ebx, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 005AD314 push 0xFD2768EA
    c.ecx = c.ebx;  // 005AD319 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005AD320);  // 005AD31B call 0x0011DB70
    if (c.eax == 0) {  // 005AD322 jnz 0x005AD332
        Push(c, 0xFFFFFFFFu);  // 005AD324 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 005AD326 push 0xFD2768EA
        c.ecx = c.ebx;  // 005AD32B mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x005AD332);  // 005AD32D call 0x0011EA10
    }
    c.ecx = R32(c.edi);  // 005AD332 mov ecx, [edi]
    W32(c.eax, c.ecx);  // 005AD334 mov [eax], ecx
    c.edi = R32(0x921E54u);  // 005AD336 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x89Cu);  // 005AD33C mov eax, [edi+0x89C]
    c.edi = c.edi + 0x894u;  // 005AD342 add edi, 0x894
    if (c.eax <= 0x2u) {  // 005AD34B jnbe 0x005AD358
        Push(c, 0x6u);  // 005AD34D push 0x06
        Push(c, 0x3u);  // 005AD34F push 0x03
        c.ecx = c.edi;  // 005AD351 mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x005AD358);  // 005AD353 call 0x0045C4A0
    }
    c.eax = R32(c.edi);  // 005AD358 mov eax, [edi]
    c.eax = c.eax + 0x8u;  // 005AD35A add eax, 0x08
    Push(c, c.eax);  // 005AD35D push eax
    Push(c, c.esi);  // 005AD35E push esi
    CallAt(c, R32(0x92287Cu), 0x005AD365);  // 005AD35F call [0x0092287C]
    Push(c, 0xCu);  // 005AD365 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AD36D);  // 005AD367 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005AD36D add esp, 0x0C
    if (c.eax != 0) {  // 005AD372 jz 0x005AD386
        W32(c.eax, 0x7F5BA0u);  // 005AD374 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57C1F0u);  // 005AD37A mov dword ptr [eax+0x04], 0x57C1F0
        W32(c.eax + 0x8u, c.esi);  // 005AD381 mov [eax+0x08], esi
        goto loc_005AD388;  // 005AD384 jmp 0x005AD388
    }
    c.eax = 0u;  // 005AD386 xor eax, eax
loc_005AD388:
    Push(c, 0x0u);  // 005AD388 push 0x00
    Push(c, c.eax);  // 005AD38A push eax
    Push(c, c.esi);  // 005AD38B push esi
    Push(c, 0x0u);  // 005AD38C push 0x00
    Push(c, 0x0u);  // 005AD38E push 0x00
    Push(c, 0x0u);  // 005AD390 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD398);  // 005AD392 call [0x0092216C]
    Push(c, 0xCu);  // 005AD398 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AD3A0);  // 005AD39A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005AD3A0 add esp, 0x1C
    if (c.eax != 0) {  // 005AD3A5 jz 0x005AD3B9
        W32(c.eax, 0x7F5BA0u);  // 005AD3A7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x572030u);  // 005AD3AD mov dword ptr [eax+0x04], 0x572030
        W32(c.eax + 0x8u, c.esi);  // 005AD3B4 mov [eax+0x08], esi
        goto loc_005AD3BB;  // 005AD3B7 jmp 0x005AD3BB
    }
    c.eax = 0u;  // 005AD3B9 xor eax, eax
loc_005AD3BB:
    Push(c, 0x0u);  // 005AD3BB push 0x00
    Push(c, c.eax);  // 005AD3BD push eax
    Push(c, c.esi);  // 005AD3BE push esi
    Push(c, 0x0u);  // 005AD3BF push 0x00
    Push(c, 0x0u);  // 005AD3C1 push 0x00
    Push(c, 0x0u);  // 005AD3C3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD3CB);  // 005AD3C5 call [0x0092216C]
    Push(c, 0xCu);  // 005AD3CB push 0x0C
    CallAt(c, R32(0x922928u), 0x005AD3D3);  // 005AD3CD call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005AD3D3 add esp, 0x1C
    if (c.eax != 0) {  // 005AD3D8 jz 0x005AD3EC
        W32(c.eax, 0x7F5BA0u);  // 005AD3DA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59CDD0u);  // 005AD3E0 mov dword ptr [eax+0x04], 0x59CDD0
        W32(c.eax + 0x8u, c.esi);  // 005AD3E7 mov [eax+0x08], esi
        goto loc_005AD3EE;  // 005AD3EA jmp 0x005AD3EE
    }
    c.eax = 0u;  // 005AD3EC xor eax, eax
loc_005AD3EE:
    Push(c, 0x0u);  // 005AD3EE push 0x00
    Push(c, c.eax);  // 005AD3F0 push eax
    Push(c, c.esi);  // 005AD3F1 push esi
    Push(c, 0x0u);  // 005AD3F2 push 0x00
    Push(c, 0x0u);  // 005AD3F4 push 0x00
    Push(c, 0x0u);  // 005AD3F6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD3FE);  // 005AD3F8 call [0x0092216C]
    Push(c, c.esi);  // 005AD3FE push esi
    CallAt(c, 0x0011DB20, 0x005AD404);  // 005AD3FF call 0x0011DB20
    c.edi = c.eax;  // 005AD404 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 005AD406 add esp, 0x1C
    if (c.edi == 0) {  // 005AD40B jnz 0x005AD412
        c.edi = 0x922E94u;  // 005AD40D mov edi, 0x922E94
    }
    Push(c, 0xC44u);  // 005AD412 push 0xC44
    c.ecx = c.edi;  // 005AD417 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AD41E);  // 005AD419 call 0x0011DB70
    if (c.eax == 0) {  // 005AD420 jnz 0x005AD434
        c.eax = R32(0x922EC0u);  // 005AD422 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AD427 push eax
        Push(c, 0xC44u);  // 005AD428 push 0xC44
        c.ecx = c.edi;  // 005AD42D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AD434);  // 005AD42F call 0x0011EA10
    }
    Push(c, 0xCu);  // 005AD434 push 0x0C
    W32(c.eax, 0x6u);  // 005AD436 mov dword ptr [eax], 0x06
    CallAt(c, R32(0x922928u), 0x005AD442);  // 005AD43C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AD442 add esp, 0x04
    if (c.eax != 0) {  // 005AD447 jz 0x005AD45B
        W32(c.eax, 0x7F5BA0u);  // 005AD449 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57CC20u);  // 005AD44F mov dword ptr [eax+0x04], 0x57CC20
        W32(c.eax + 0x8u, c.esi);  // 005AD456 mov [eax+0x08], esi
        goto loc_005AD45D;  // 005AD459 jmp 0x005AD45D
    }
    c.eax = 0u;  // 005AD45B xor eax, eax
loc_005AD45D:
    Push(c, 0x0u);  // 005AD45D push 0x00
    Push(c, c.eax);  // 005AD45F push eax
    Push(c, c.esi);  // 005AD460 push esi
    Push(c, 0x0u);  // 005AD461 push 0x00
    Push(c, 0x0u);  // 005AD463 push 0x00
    Push(c, 0x0u);  // 005AD465 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AD46D);  // 005AD467 call [0x0092216C]
    Push(c, c.esi);  // 005AD46D push esi
    CallAt(c, R32(0x922880u), 0x005AD474);  // 005AD46E call [0x00922880]
    c.ecx = R32(c.esp + 0x30u);  // 005AD474 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 005AD478 add esp, 0x1C
    c.edi = Pop(c);  // 005AD47B pop edi
    c.esi = Pop(c);  // 005AD47C pop esi
    W32(c.fs_base, c.ecx);  // 005AD47D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005AD484 pop ebx
    c.esp = c.esp + 0x14u;  // 005AD485 add esp, 0x14
    return Ret(c);  // 005AD488 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00573B70) { decomp::BroLvl_libeator_WaitTill_003768B8_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(00578B80) { decomp::BroLvl_libeator_RandomFloat_StartThreadFunctor1(ctx); }
DECOMP_FUNC(0057A740) { decomp::BroLvl_libeator_Unlink_DynArray_Resize(ctx); }
DECOMP_FUNC(0057C1F0) { decomp::BroLvl_liberator_BomberPathSpeedThink(ctx); }
DECOMP_FUNC(00585F40) { decomp::BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_lib_plane_explode_sec_b(ctx); }
DECOMP_FUNC(00593110) { decomp::BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_forgoing_friendly_fire(ctx); }
DECOMP_FUNC(005985D0) { decomp::BroLvl_libeator_EndOn_WaitTill_fire_trail_fighter_pushed_a_(ctx); }
DECOMP_FUNC(0059AD50) { decomp::BroLvl_liberator_LiberatorsDescend(ctx); }
DECOMP_FUNC(005ACEA0) { decomp::BroLvl_libeator_EndOn_ScrIface_Alloc_ace(ctx); }
