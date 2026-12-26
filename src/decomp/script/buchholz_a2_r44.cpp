// script / BUCHHOLZ mission section, agent 2 round 44: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_buchholz_Ev2Barn1Clear (0076FFE0): calls the script interface's Scr_EndOn (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrActor_SetFloat_7a4, BroLvl_buchholz_SetSightFlagsAndFloat18, the script interface's ScrSentient_SetFloat_18, BroLvl_buchholz_KickDoor, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_WaitTill, the script interface's Scr_QueueNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroScr_PathNodeHasScriptDelay, ScrPathNodeField_script_delay, Scr_Wait, ScrObj_GetString_A98, Scr_Wait ("ev2_barn1_clear"), ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's Ent_SetSightFlags, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's GScr_SetGoalPosFromNode, ScrObj_GetString_AB0 (2 times), the script interface's ScrIface_Alloc ("kick_door"), the script interface's Scr_CreateThread, Scr_WaitTill, ScrObj_GetString_AB0 (2 times), the script interface's Scr_QueueNotify ("kick_door"), BroLvl_buchholz_SoldierKickDoor, ScrObj_GetString_AB0, BroLvl_buchholz_1AA449DD_IsDefined_BUCHHOLZ_ScrIface_Jump9E8 ("sync"), BroScr_NodeHasScriptWaittill, ScrPathNodeField_script_waittill, ScrWait_NotifyName, Scr_Wait, BroScr_PathNodeHasScriptDelay, ScrPathNodeField_script_delay, Scr_Wait, ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's Ent_SetSightFlags, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_HashScriptString ("_area_cleared"), the script interface's Scr_QueueNotify (2 times) (notify hashes 0xFFFFFFFF, 0xF35AC459, 0x4C202FDE, 0xDF26A293, 0x41800000, 0x42C80000, 0x21023515, 0xF8063D02, 0x51871234, 0x40A00000, 0x3F800000, 0x7FEBB9C1, 0x2F258724, 0xFAFCE2DC); sets to 1 the bytes +0x58, +0x5C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_Ev2Barn1Clear(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0076FFE0 push 0xFFFFFFFF
    Push(c, 0x36876Fu);  // 0076FFE2 push 0x36876F
    c.eax = R32(c.fs_base);  // 0076FFE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076FFED push eax
    W32(c.fs_base, c.esp);  // 0076FFEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0076FFF5 sub esp, 0x38
    Push(c, c.ebx);  // 0076FFF8 push ebx
    Push(c, c.ebp);  // 0076FFF9 push ebp
    Push(c, c.esi);  // 0076FFFA push esi
    c.ebp = 0u;  // 0076FFFB xor ebp, ebp
    Push(c, c.edi);  // 0076FFFD push edi
    W32(c.esp + 0x18u, c.ebp);  // 0076FFFE mov [esp+0x18], ebp
    c.ebx = R32(c.esp + 0x60u);  // 00770002 mov ebx, [esp+0x60]
    Push(c, 0xF35AC459u);  // 00770006 push 0xF35AC459
    Push(c, c.ebx);  // 0077000B push ebx
    W32(c.esp + 0x58u, c.ebp);  // 0077000C mov [esp+0x58], ebp
    CallAt(c, R32(0x922188u), 0x00770016);  // 00770010 call [0x00922188]
    c.esi = R32(c.esp + 0x60u);  // 00770016 mov esi, [esp+0x60]
    Push(c, 0x6730AE8u);  // 0077001A push 0x6730AE8
    Push(c, c.esi);  // 0077001F push esi
    CallAt(c, R32(0x922188u), 0x00770026);  // 00770020 call [0x00922188]
    Push(c, c.esi);  // 00770026 push esi
    CallAt(c, 0x0011DB20, 0x0077002C);  // 00770027 call 0x0011DB20
    c.edi = c.eax;  // 0077002C mov edi, eax
    c.esp = c.esp + 0x14u;  // 0077002E add esp, 0x14
    if (c.edi == c.ebp) {  // 00770033 jnz 0x0077003A
        c.edi = 0x922E94u;  // 00770035 mov edi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 0077003A push 0x4C202FDE
    c.ecx = c.edi;  // 0077003F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00770046);  // 00770041 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00770048 jnz 0x00770064
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0077004A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x58u, uint8_t((c.eax & 0xFF)));  // 0077004F mov byte ptr [esp+0x58], al
        c.ecx = R32(c.esp + 0x58u);  // 00770053 mov ecx, [esp+0x58]
        Push(c, c.ecx);  // 00770057 push ecx
        Push(c, 0x4C202FDEu);  // 00770058 push 0x4C202FDE
        c.ecx = c.edi;  // 0077005D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00770064);  // 0077005F call 0x0011EA10
    }
    Push(c, c.esi);  // 00770064 push esi
    W8(c.eax, uint8_t(0x0u));  // 00770065 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x0077006D);  // 00770068 call 0x0011DB20
    c.edi = c.eax;  // 0077006D mov edi, eax
    c.esp = c.esp + 0x4u;  // 0077006F add esp, 0x04
    if (c.edi == c.ebp) {  // 00770074 jnz 0x0077007B
        c.edi = 0x922E94u;  // 00770076 mov edi, 0x922E94
    }
    Push(c, 0xDF26A293u);  // 0077007B push 0xDF26A293
    c.ecx = c.edi;  // 00770080 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00770087);  // 00770082 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00770089 jnz 0x007700A6
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0077008B mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x58u, uint8_t((c.edx & 0xFF)));  // 00770091 mov byte ptr [esp+0x58], dl
        c.eax = R32(c.esp + 0x58u);  // 00770095 mov eax, [esp+0x58]
        Push(c, c.eax);  // 00770099 push eax
        Push(c, 0xDF26A293u);  // 0077009A push 0xDF26A293
        c.ecx = c.edi;  // 0077009F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x007700A6);  // 007700A1 call 0x0011EA10
    }
    Push(c, 0x41800000u);  // 007700A6 push 0x41800000
    Push(c, c.esi);  // 007700AB push esi
    W8(c.eax, uint8_t(0x0u));  // 007700AC mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922CFCu), 0x007700B5);  // 007700AF call [0x00922CFC]
    c.ebp = R32(c.esp + 0x64u);  // 007700B5 mov ebp, [esp+0x64]
    c.esp = c.esp + 0x8u;  // 007700B9 add esp, 0x08
    Push(c, c.ebp);  // 007700BC push ebp
    Push(c, c.ecx);  // 007700BD push ecx
    c.eax = c.esp;  // 007700BE mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 007700C0 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 007700C4 mov [eax], esi
    CallAt(c, 0x00766BA0, 0x007700CB);  // 007700C6 call 0x00766BA0
    Push(c, 0x42C80000u);  // 007700CB push 0x42C80000
    Push(c, c.esi);  // 007700D0 push esi
    CallAt(c, R32(0x922DF4u), 0x007700D7);  // 007700D1 call [0x00922DF4]
    c.eax = R32(0x922078u);  // 007700D7 mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 007700DC add esp, 0x10
    if (c.eax != 0) {  // 007700E1 jz 0x007700E8
        c.ecx = c.eax + 0x4u;  // 007700E3 lea ecx, [eax+0x04]
        goto loc_007700EA;  // 007700E6 jmp 0x007700EA
    }
    c.ecx = 0u;  // 007700E8 xor ecx, ecx
loc_007700EA:
    Push(c, c.ebp);  // 007700EA push ebp
    Push(c, c.ecx);  // 007700EB push ecx
    c.eax = c.esp;  // 007700EC mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 007700EE mov [esp+0x60], esp
    Push(c, c.ecx);  // 007700F2 push ecx
    W32(c.eax, c.esi);  // 007700F3 mov [eax], esi
    c.ecx = R32(c.ecx);  // 007700F5 mov ecx, [ecx]
    c.eax = c.esp;  // 007700F7 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 007700F9 mov [esp+0x64], esp
    W32(c.eax, c.ecx);  // 007700FD mov [eax], ecx
    CallAt(c, 0x007644C0, 0x00770104);  // 007700FF call 0x007644C0
    c.esp = c.esp + 0xCu;  // 00770104 add esp, 0x0C
    c.eax = 0x32304Cu;  // 00770107 mov eax, 0x32304C
    Push(c, c.eax);  // 0077010C push eax
    Push(c, c.ecx);  // 0077010D push ecx
    c.eax = c.esp;  // 0077010E mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00770110 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 00770114 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0077011B);  // 00770116 call 0x0011E570
    Push(c, c.ebx);  // 0077011B push ebx
    CallAt(c, 0x0011DB20, 0x00770121);  // 0077011C call 0x0011DB20
    c.edi = c.eax;  // 00770121 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00770123 add esp, 0x0C
    if (c.edi == 0) {  // 00770128 jnz 0x0077012F
        c.edi = 0x922E94u;  // 0077012A mov edi, 0x922E94
    }
    Push(c, 0x21023515u);  // 0077012F push 0x21023515
    c.ecx = c.edi;  // 00770134 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0077013B);  // 00770136 call 0x0011DB70
    if (c.eax == 0) {  // 0077013D jnz 0x00770151
        c.eax = R32(0x922EC0u);  // 0077013F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00770144 push eax
        Push(c, 0x21023515u);  // 00770145 push 0x21023515
        c.ecx = c.edi;  // 0077014A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00770151);  // 0077014C call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 00770151 mov edi, [eax]
    c.edi = c.edi + 1u;  // 00770153 inc edi
    Push(c, c.ebx);  // 00770154 push ebx
    W32(c.eax, c.edi);  // 00770155 mov [eax], edi
    CallAt(c, 0x0011DB20, 0x0077015C);  // 00770157 call 0x0011DB20
    c.edi = c.eax;  // 0077015C mov edi, eax
    c.esp = c.esp + 0x4u;  // 0077015E add esp, 0x04
    if (c.edi == 0) {  // 00770163 jnz 0x0077016A
        c.edi = 0x922E94u;  // 00770165 mov edi, 0x922E94
    }
    Push(c, 0xF8063D02u);  // 0077016A push 0xF8063D02
    c.ecx = c.edi;  // 0077016F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00770176);  // 00770171 call 0x0011DB70
    c.ebx = c.eax;  // 00770176 mov ebx, eax
    if (c.ebx == 0) {  // 0077017A jnz 0x00770190
        c.eax = R32(0x922EC0u);  // 0077017C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00770181 push eax
        Push(c, 0xF8063D02u);  // 00770182 push 0xF8063D02
        c.ecx = c.edi;  // 00770187 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0077018E);  // 00770189 call 0x0011EA10
        c.ebx = c.eax;  // 0077018E mov ebx, eax
    }
    c.edx = R32(c.esp + 0x60u);  // 00770190 mov edx, [esp+0x60]
    Push(c, c.edx);  // 00770194 push edx
    CallAt(c, 0x0011DB20, 0x0077019A);  // 00770195 call 0x0011DB20
    c.edi = c.eax;  // 0077019A mov edi, eax
    c.esp = c.esp + 0x4u;  // 0077019C add esp, 0x04
    if (c.edi == 0) {  // 007701A1 jnz 0x007701A8
        c.edi = 0x922E94u;  // 007701A3 mov edi, 0x922E94
    }
    Push(c, 0x21023515u);  // 007701A8 push 0x21023515
    c.ecx = c.edi;  // 007701AD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x007701B4);  // 007701AF call 0x0011DB70
    if (c.eax == 0) {  // 007701B6 jnz 0x007701CA
        c.eax = R32(0x922EC0u);  // 007701B8 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007701BD push eax
        Push(c, 0x21023515u);  // 007701BE push 0x21023515
        c.ecx = c.edi;  // 007701C3 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x007701CA);  // 007701C5 call 0x0011EA10
    }
    c.ebx = R32(c.ebx);  // 007701CA mov ebx, [ebx]
    if (R32(c.eax) != c.ebx) {  // 007701CE jz 0x007701ED
        c.eax = 0x51871234u;  // 007701D0 mov eax, 0x51871234
        Push(c, c.eax);  // 007701D5 push eax
        Push(c, c.ecx);  // 007701D6 push ecx
        c.ecx = R32(c.esp + 0x68u);  // 007701D7 mov ecx, [esp+0x68]
        c.eax = c.esp;  // 007701DB mov eax, esp
        W32(c.esp + 0x60u, c.esp);  // 007701DD mov [esp+0x60], esp
        W32(c.eax, c.ecx);  // 007701E1 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x007701E8);  // 007701E3 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007701E8 add esp, 0x08
        goto loc_0077023B;  // 007701EB jmp 0x0077023B
    }
    c.edi = R32(c.esp + 0x60u);  // 007701ED mov edi, [esp+0x60]
    Push(c, 0x51871234u);  // 007701F1 push 0x51871234
    Push(c, c.edi);  // 007701F6 push edi
    CallAt(c, R32(0x9221A4u), 0x007701FD);  // 007701F7 call [0x009221A4]
    c.ebx = R32(0x922EC0u);  // 007701FD mov ebx, [0x00922EC0]
    Push(c, c.edi);  // 00770203 push edi
    CallAt(c, 0x0011DB20, 0x00770209);  // 00770204 call 0x0011DB20
    c.edi = c.eax;  // 00770209 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0077020B add esp, 0x0C
    if (c.edi == 0) {  // 00770210 jnz 0x00770217
        c.edi = 0x922E94u;  // 00770212 mov edi, 0x922E94
    }
    Push(c, 0x21023515u);  // 00770217 push 0x21023515
    c.ecx = c.edi;  // 0077021C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00770223);  // 0077021E call 0x0011DB70
    if (c.eax == 0) {  // 00770225 jnz 0x00770239
        c.eax = R32(0x922EC0u);  // 00770227 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0077022C push eax
        Push(c, 0x21023515u);  // 0077022D push 0x21023515
        c.ecx = c.edi;  // 00770232 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00770239);  // 00770234 call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 00770239 mov [eax], ebx
loc_0077023B:
    c.edx = c.esp + 0x58u;  // 0077023B lea edx, [esp+0x58]
    Push(c, c.ebp);  // 0077023F push ebp
    Push(c, c.edx);  // 00770240 push edx
    CallAt(c, 0x00198A80, 0x00770246);  // 00770241 call 0x00198A80
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00770246 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00770248 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0077024D jz 0x00770269
        c.eax = c.esp + 0x58u;  // 0077024F lea eax, [esp+0x58]
        Push(c, c.ebp);  // 00770253 push ebp
        Push(c, c.eax);  // 00770254 push eax
        CallAt(c, 0x0018B150, 0x0077025A);  // 00770255 call 0x0018B150
        c.ecx = R32(c.esp + 0x60u);  // 0077025A mov ecx, [esp+0x60]
        Push(c, c.ecx);  // 0077025E push ecx
        CallAt(c, 0x0011E4F0, 0x00770264);  // 0077025F call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 00770264 add esp, 0x0C
        goto loc_007702AB;  // 00770267 jmp 0x007702AB
    }
    c.edx = c.esp + 0x58u;  // 00770269 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0077026D push edx
    c.ecx = c.esp + 0x60u;  // 0077026E lea ecx, [esp+0x60]
    CallAt(c, 0x0011CD30, 0x00770277);  // 00770272 call 0x0011CD30
    Push(c, 0x820E14u);  // 00770277 push 0x820E14
    Push(c, c.eax);  // 0077027C push eax
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0077027D mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D7C0, 0x00770287);  // 00770282 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00770287 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 0077028A lea ecx, [esp+0x58]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0077028E mov bl, al
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00770290 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x0077029A);  // 00770295 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007702AB;  // 0077029C jz 0x007702AB
    Push(c, 0x40A00000u);  // 0077029E push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x007702A8);  // 007702A3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007702A8 add esp, 0x04
loc_007702AB:
    c.eax = c.esp + 0x58u;  // 007702AB lea eax, [esp+0x58]
    Push(c, c.eax);  // 007702AF push eax
    c.ecx = c.esp + 0x60u;  // 007702B0 lea ecx, [esp+0x60]
    c.ebp = 0u;  // 007702B4 xor ebp, ebp
    CallAt(c, 0x00119A80, 0x007702BB);  // 007702B6 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x58u;  // 007702BE lea ecx, [esp+0x58]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 007702C2 setnz bl
    CallAt(c, 0x0011D640, 0x007702CA);  // 007702C5 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00770330;  // 007702CC jz 0x00770330
    Push(c, 0x82DDA8u);  // 007702CE push 0x82DDA8
    c.ecx = c.esp + 0x5Cu;  // 007702D3 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x007702DC);  // 007702D7 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 007702DC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007702E0 push ecx
    c.ecx = c.esp + 0x60u;  // 007702E1 lea ecx, [esp+0x60]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 007702E5 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x00119A80, 0x007702EF);  // 007702EA call 0x00119A80
    Push(c, c.ebp);  // 007702EF push ebp
    Push(c, c.ebp);  // 007702F0 push ebp
    c.edx = c.esp + 0x60u;  // 007702F1 lea edx, [esp+0x60]
    Push(c, c.edx);  // 007702F5 push edx
    Push(c, c.eax);  // 007702F6 push eax
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 007702F7 mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221CCu), 0x00770302);  // 007702FC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00770302 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 00770308 jnz 0x0077030C
        c.eax = 0u;  // 0077030A xor eax, eax
    }
    c.ecx = c.esp + 0x1Cu;  // 0077030C lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 00770310 mov ebp, eax
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00770312 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x0077031C);  // 00770317 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 0077031C lea ecx, [esp+0x58]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00770320 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x0077032A);  // 00770325 call 0x0011D640
    c.ebx = c.ebx;  // 0077032A lea ebx, [ebx]
loc_00770330:
    if (c.ebp == 0) goto loc_00770789;  // 00770332 jz 0x00770789
    if (c.ebp == 0xFFFFFFFFu) goto loc_00770789;  // 0077033B jz 0x00770789
    Push(c, 0x0u);  // 00770341 push 0x00
    Push(c, 0x1u);  // 00770343 push 0x01
    Push(c, 0x1u);  // 00770345 push 0x01
    Push(c, c.esi);  // 00770347 push esi
    W32(c.esp + 0x6Cu, c.ebp);  // 00770348 mov [esp+0x6C], ebp
    CallAt(c, R32(0x9223A0u), 0x00770352);  // 0077034C call [0x009223A0]
    Push(c, 0x3F800000u);  // 00770352 push 0x3F800000
    Push(c, c.esi);  // 00770357 push esi
    CallAt(c, R32(0x922DF4u), 0x0077035E);  // 00770358 call [0x00922DF4]
    Push(c, 0xCu);  // 0077035E push 0x0C
    CallAt(c, R32(0x922928u), 0x00770366);  // 00770360 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00770366 add esp, 0x1C
    if (c.eax != 0) {  // 0077036B jz 0x0077037F
        W32(c.eax, 0x7F5BA0u);  // 0077036D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7606F0u);  // 00770373 mov dword ptr [eax+0x04], 0x7606F0
        W32(c.eax + 0x8u, c.esi);  // 0077037A mov [eax+0x08], esi
        goto loc_00770381;  // 0077037D jmp 0x00770381
    }
    c.eax = 0u;  // 0077037F xor eax, eax
loc_00770381:
    Push(c, c.eax);  // 00770381 push eax
    Push(c, 0x32304Cu);  // 00770382 push 0x32304C
    Push(c, c.esi);  // 00770387 push esi
    Push(c, c.esi);  // 00770388 push esi
    Push(c, 0x0u);  // 00770389 push 0x00
    Push(c, 0x0u);  // 0077038B push 0x00
    Push(c, 0x0u);  // 0077038D push 0x00
    CallAt(c, R32(0x922170u), 0x00770395);  // 0077038F call [0x00922170]
    c.eax = c.esp + 0x78u;  // 00770395 lea eax, [esp+0x78]
    Push(c, c.eax);  // 00770399 push eax
    Push(c, c.esi);  // 0077039A push esi
    CallAt(c, R32(0x922688u), 0x007703A1);  // 0077039B call [0x00922688]
    c.esp = c.esp + 0x24u;  // 007703A1 add esp, 0x24
    c.ecx = c.esp + 0x24u;  // 007703A4 lea ecx, [esp+0x24]
    c.edi = c.ebp;  // 007703A8 mov edi, ebp
    c.ebp = R32(0x922EA0u);  // 007703AA mov ebp, [0x00922EA0]
    Push(c, c.ecx);  // 007703B0 push ecx
    c.ecx = c.esp + 0x18u;  // 007703B1 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.edi);  // 007703B5 mov [esp+0x18], edi
    CallAt(c, 0x0011B9A0, 0x007703BE);  // 007703B9 call 0x0011B9A0
    c.ebx = R32(c.esp + 0x18u);  // 007703BE mov ebx, [esp+0x18]
    c.ecx = R32(c.eax);  // 007703C2 mov ecx, [eax]
    c.ebx = c.ebx | 0x1u;  // 007703C4 or ebx, 0x01
    ua = c.ecx;
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 007703C9 mov byte ptr [esp+0x50], 0x04
    W32(c.esp + 0x18u, c.ebx);  // 007703CE mov [esp+0x18], ebx
    if (ua != 0) {  // 007703D2 jz 0x00770408
        c.edx = c.esp + 0x20u;  // 007703D4 lea edx, [esp+0x20]
        Push(c, c.edx);  // 007703D8 push edx
        c.ecx = c.esp + 0x18u;  // 007703D9 lea ecx, [esp+0x18]
        CallAt(c, 0x0011B9A0, 0x007703E2);  // 007703DD call 0x0011B9A0
        Push(c, 0x81BE24u);  // 007703E2 push 0x81BE24
        c.ebx = c.ebx | 0x2u;  // 007703E7 or ebx, 0x02
        Push(c, c.eax);  // 007703EA push eax
        W32(c.esp + 0x58u, 0x5u);  // 007703EB mov dword ptr [esp+0x58], 0x05
        W32(c.esp + 0x20u, c.ebx);  // 007703F3 mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x007703FC);  // 007703F7 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 007703FC add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 00770401 mov byte ptr [esp+0x5C], 0x01
        if (ua != 0) goto loc_0077040D;  // 00770406 jnz 0x0077040D
    }
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 00770408 mov byte ptr [esp+0x5C], 0x00
loc_0077040D:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x50u, 0x4u);  // 00770410 mov dword ptr [esp+0x50], 0x04
    if ((ua & ub) != 0) {  // 00770418 jz 0x0077042A
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0077041A and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x20u;  // 0077041D lea ecx, [esp+0x20]
        W32(c.esp + 0x18u, c.ebx);  // 00770421 mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x0077042A);  // 00770425 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x50u, 0x0u);  // 0077042D mov dword ptr [esp+0x50], 0x00
    if ((ua & ub) != 0) {  // 00770435 jz 0x00770447
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 00770437 and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x24u;  // 0077043A lea ecx, [esp+0x24]
        W32(c.esp + 0x18u, c.ebx);  // 0077043E mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x00770447);  // 00770442 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x5Cu)));  // 00770447 mov al, byte ptr [esp+0x5C]
    if ((c.eax & 0xFF) == 0) goto loc_0077049D;  // 0077044D jz 0x0077049D
    Push(c, 0x1Cu);  // 0077044F push 0x1C
    CallAt(c, R32(0x922928u), 0x00770457);  // 00770451 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00770457 add esp, 0x04
    if (c.eax != 0) {  // 0077045C jz 0x00770488
        c.ecx = R32(c.esp + 0x60u);  // 0077045E mov ecx, [esp+0x60]
        c.edx = R32(c.esp + 0x68u);  // 00770462 mov edx, [esp+0x68]
        W32(c.eax, 0x820578u);  // 00770466 mov dword ptr [eax], 0x820578
        W32(c.eax + 0x4u, 0x767BB0u);  // 0077046C mov dword ptr [eax+0x04], 0x767BB0
        W32(c.eax + 0x8u, c.esi);  // 00770473 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00770476 mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x6Cu);  // 00770479 mov ecx, [esp+0x6C]
        W32(c.eax + 0x10u, c.edx);  // 0077047D mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 00770480 mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.edi);  // 00770483 mov [eax+0x18], edi
        goto loc_0077048A;  // 00770486 jmp 0x0077048A
    }
    c.eax = 0u;  // 00770488 xor eax, eax
loc_0077048A:
    Push(c, 0x0u);  // 0077048A push 0x00
    Push(c, c.eax);  // 0077048C push eax
    Push(c, c.esi);  // 0077048D push esi
    Push(c, 0x0u);  // 0077048E push 0x00
    Push(c, 0x0u);  // 00770490 push 0x00
    Push(c, 0x0u);  // 00770492 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077049A);  // 00770494 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077049A add esp, 0x18
loc_0077049D:
    c.eax = 0x32304Cu;  // 0077049D mov eax, 0x32304C
    Push(c, c.eax);  // 007704A2 push eax
    Push(c, c.ecx);  // 007704A3 push ecx
    c.eax = c.esp;  // 007704A4 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 007704A6 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 007704AA mov [eax], esi
    CallAt(c, 0x0011E570, 0x007704B1);  // 007704AC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007704B1 add esp, 0x08
    c.edx = c.esp + 0x28u;  // 007704B4 lea edx, [esp+0x28]
    Push(c, c.edx);  // 007704B8 push edx
    c.ecx = c.esp + 0x18u;  // 007704B9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011B9A0, 0x007704C2);  // 007704BD call 0x0011B9A0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x28u;  // 007704C5 lea ecx, [esp+0x28]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 007704C9 setnz bl
    CallAt(c, 0x0011D640, 0x007704D1);  // 007704CC call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007705F4;  // 007704D3 jz 0x007705F4
    c.eax = c.esp + 0x2Cu;  // 007704D9 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 007704DD push eax
    c.ecx = c.esp + 0x18u;  // 007704DE lea ecx, [esp+0x18]
    CallAt(c, 0x0011B9A0, 0x007704E7);  // 007704E2 call 0x0011B9A0
    Push(c, 0x81BE24u);  // 007704E7 push 0x81BE24
    Push(c, c.eax);  // 007704EC push eax
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 007704ED mov byte ptr [esp+0x58], 0x06
    CallAt(c, 0x0011D7C0, 0x007704F7);  // 007704F2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007704F7 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 007704FA lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007704FE mov bl, al
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00770500 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x0077050A);  // 00770505 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00770586;  // 0077050C jz 0x00770586
    c.eax = R32(0x922078u);  // 0077050E mov eax, [0x00922078]
    if (c.eax != 0) {  // 00770515 jz 0x0077051C
        c.eax = c.eax + 0x4u;  // 00770517 add eax, 0x04
        goto loc_0077051E;  // 0077051A jmp 0x0077051E
    }
    c.eax = 0u;  // 0077051C xor eax, eax
loc_0077051E:
    c.eax = R32(c.eax);  // 0077051E mov eax, [eax]
    Push(c, 0x7FEBB9C1u);  // 00770520 push 0x7FEBB9C1
    Push(c, c.eax);  // 00770525 push eax
    CallAt(c, R32(0x9221A4u), 0x0077052C);  // 00770526 call [0x009221A4]
    c.ecx = R32(0x922078u);  // 0077052C mov ecx, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00770532 add esp, 0x08
    if (c.ecx != 0) {  // 00770537 jz 0x0077053E
        c.ecx = c.ecx + 0x4u;  // 00770539 add ecx, 0x04
        goto loc_00770540;  // 0077053C jmp 0x00770540
    }
    c.ecx = 0u;  // 0077053E xor ecx, ecx
loc_00770540:
    c.edx = R32(c.esp + 0x6Cu);  // 00770540 mov edx, [esp+0x6C]
    Push(c, c.ecx);  // 00770544 push ecx
    c.eax = c.esp;  // 00770545 mov eax, esp
    W32(c.eax, c.edx);  // 00770547 mov [eax], edx
    c.edx = R32(c.esp + 0x6Cu);  // 00770549 mov edx, [esp+0x6C]
    W32(c.esp + 0x60u, c.esp);  // 0077054D mov [esp+0x60], esp
    Push(c, c.ecx);  // 00770551 push ecx
    c.eax = c.esp;  // 00770552 mov eax, esp
    W32(c.eax, c.edx);  // 00770554 mov [eax], edx
    c.edx = R32(c.esp + 0x68u);  // 00770556 mov edx, [esp+0x68]
    W32(c.esp + 0x64u, c.esp);  // 0077055A mov [esp+0x64], esp
    Push(c, c.ecx);  // 0077055E push ecx
    c.eax = c.esp;  // 0077055F mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 00770561 mov [esp+0x68], esp
    W32(c.eax, c.edx);  // 00770565 mov [eax], edx
    Push(c, c.edi);  // 00770567 push edi
    Push(c, c.ecx);  // 00770568 push ecx
    c.eax = c.esp;  // 00770569 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 0077056B mov [esp+0x70], esp
    Push(c, c.ecx);  // 0077056F push ecx
    W32(c.eax, c.esi);  // 00770570 mov [eax], esi
    c.ecx = R32(c.ecx);  // 00770572 mov ecx, [ecx]
    c.eax = c.esp;  // 00770574 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 00770576 mov [esp+0x74], esp
    W32(c.eax, c.ecx);  // 0077057A mov [eax], ecx
    CallAt(c, 0x0076DDC0, 0x00770581);  // 0077057C call 0x0076DDC0
    c.esp = c.esp + 0x18u;  // 00770581 add esp, 0x18
    goto loc_007705F4;  // 00770584 jmp 0x007705F4
loc_00770586:
    c.edx = c.esp + 0x30u;  // 00770586 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0077058A push edx
    c.ecx = c.esp + 0x18u;  // 0077058B lea ecx, [esp+0x18]
    CallAt(c, 0x0011B9A0, 0x00770594);  // 0077058F call 0x0011B9A0
    Push(c, 0x820E0Cu);  // 00770594 push 0x820E0C
    Push(c, c.eax);  // 00770599 push eax
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0077059A mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011D7C0, 0x007705A4);  // 0077059F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007705A4 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 007705A7 lea ecx, [esp+0x30]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007705AB mov bl, al
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 007705AD mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x007705B7);  // 007705B2 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007705F4;  // 007705B9 jz 0x007705F4
    c.eax = R32(0x922078u);  // 007705BB mov eax, [0x00922078]
    if (c.eax != 0) {  // 007705C2 jz 0x007705C9
        c.ecx = c.eax + 0x4u;  // 007705C4 lea ecx, [eax+0x04]
        goto loc_007705CB;  // 007705C7 jmp 0x007705CB
    }
    c.ecx = 0u;  // 007705C9 xor ecx, ecx
loc_007705CB:
    c.edx = R32(c.esp + 0x60u);  // 007705CB mov edx, [esp+0x60]
    Push(c, c.ecx);  // 007705CF push ecx
    c.eax = c.esp;  // 007705D0 mov eax, esp
    W32(c.eax, c.edx);  // 007705D2 mov [eax], edx
    W32(c.esp + 0x60u, c.esp);  // 007705D4 mov [esp+0x60], esp
    Push(c, c.ecx);  // 007705D8 push ecx
    c.eax = c.esp;  // 007705D9 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 007705DB mov [esp+0x64], esp
    Push(c, c.ecx);  // 007705DF push ecx
    W32(c.eax, c.esi);  // 007705E0 mov [eax], esi
    c.ecx = R32(c.ecx);  // 007705E2 mov ecx, [ecx]
    c.eax = c.esp;  // 007705E4 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 007705E6 mov [esp+0x68], esp
    W32(c.eax, c.ecx);  // 007705EA mov [eax], ecx
    CallAt(c, 0x00764600, 0x007705F1);  // 007705EC call 0x00764600
    c.esp = c.esp + 0xCu;  // 007705F1 add esp, 0x0C
loc_007705F4:
    c.edx = c.esp + 0x58u;  // 007705F4 lea edx, [esp+0x58]
    Push(c, c.edi);  // 007705F8 push edi
    Push(c, c.edx);  // 007705F9 push edx
    CallAt(c, 0x00198B60, 0x007705FF);  // 007705FA call 0x00198B60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007705FF mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00770601 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00770655;  // 00770606 jz 0x00770655
    c.eax = c.esp + 0x34u;  // 00770608 lea eax, [esp+0x34]
    Push(c, c.edi);  // 0077060C push edi
    Push(c, c.eax);  // 0077060D push eax
    CallAt(c, 0x0018B360, 0x00770613);  // 0077060E call 0x0018B360
    c.esp = c.esp + 0x8u;  // 00770613 add esp, 0x08
    c.eax = R32(c.eax);  // 00770616 mov eax, [eax]
    ua = c.eax;
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 0077061A mov byte ptr [esp+0x50], 0x08
    if (ua != 0) {  // 0077061F jz 0x00770626
        c.eax = c.eax + 0x6u;  // 00770621 add eax, 0x06
        goto loc_00770628;  // 00770624 jmp 0x00770628
    }
    c.eax = 0u;  // 00770626 xor eax, eax
loc_00770628:
    Push(c, c.eax);  // 00770628 push eax
    Push(c, c.ecx);  // 00770629 push ecx
    c.ecx = R32(c.esp + 0x68u);  // 0077062A mov ecx, [esp+0x68]
    c.eax = c.esp;  // 0077062E mov eax, esp
    W32(c.eax, c.ecx);  // 00770630 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00770637);  // 00770632 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00770637 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0077063A lea ecx, [esp+0x34]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 0077063E mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x00770648);  // 00770643 call 0x0011D640
    Push(c, 0x3F800000u);  // 00770648 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00770652);  // 0077064D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00770652 add esp, 0x04
loc_00770655:
    c.edx = c.esp + 0x13u;  // 00770655 lea edx, [esp+0x13]
    Push(c, c.edi);  // 00770659 push edi
    Push(c, c.edx);  // 0077065A push edx
    CallAt(c, 0x00198A80, 0x00770660);  // 0077065B call 0x00198A80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00770660 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00770662 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00770667 jz 0x00770685
        c.eax = c.esp + 0x44u;  // 00770669 lea eax, [esp+0x44]
        Push(c, c.edi);  // 0077066D push edi
        Push(c, c.eax);  // 0077066E push eax
        CallAt(c, 0x0018B150, 0x00770674);  // 0077066F call 0x0018B150
        c.ecx = R32(c.eax);  // 00770674 mov ecx, [eax]
        c.edx = c.ecx;  // 00770676 mov edx, ecx
        Push(c, c.edx);  // 00770678 push edx
        W32(c.esp + 0x44u, c.ecx);  // 00770679 mov [esp+0x44], ecx
        CallAt(c, 0x0011E4F0, 0x00770682);  // 0077067D call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 00770682 add esp, 0x0C
    }
    c.eax = c.esp + 0x3Cu;  // 00770685 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00770689 push eax
    c.ecx = c.esp + 0x18u;  // 0077068A lea ecx, [esp+0x18]
    CallAt(c, 0x00119A80, 0x00770693);  // 0077068E call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x3Cu;  // 00770696 lea ecx, [esp+0x3C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0077069A setnz bl
    CallAt(c, 0x0011D640, 0x007706A2);  // 0077069D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00770330;  // 007706A4 jz 0x00770330
    Push(c, 0x82DDA8u);  // 007706AA push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 007706AF lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x007706B8);  // 007706B3 call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 007706B8 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 007706BC push ecx
    c.ecx = c.esp + 0x18u;  // 007706BD lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x9u));  // 007706C1 mov byte ptr [esp+0x54], 0x09
    CallAt(c, 0x00119A80, 0x007706CB);  // 007706C6 call 0x00119A80
    Push(c, 0x0u);  // 007706CB push 0x00
    Push(c, 0x0u);  // 007706CD push 0x00
    c.edx = c.esp + 0x24u;  // 007706CF lea edx, [esp+0x24]
    Push(c, c.edx);  // 007706D3 push edx
    Push(c, c.eax);  // 007706D4 push eax
    W8(c.esp + 0x60u, uint8_t(0xAu));  // 007706D5 mov byte ptr [esp+0x60], 0x0A
    CallAt(c, R32(0x9221CCu), 0x007706E0);  // 007706DA call [0x009221CC]
    c.edi = c.eax;  // 007706E0 mov edi, eax
    c.esp = c.esp + 0x10u;  // 007706E2 add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 007706E8 jnz 0x007706EC
        c.edi = 0u;  // 007706EA xor edi, edi
    }
    c.ecx = c.esp + 0x40u;  // 007706EC lea ecx, [esp+0x40]
    c.ebp = c.edi;  // 007706F0 mov ebp, edi
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 007706F2 mov byte ptr [esp+0x50], 0x09
    CallAt(c, 0x0011D640, 0x007706FC);  // 007706F7 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 007706FC lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00770700 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x0077070A);  // 00770705 call 0x0011D640
    Push(c, 0x0u);  // 0077070A push 0x00
    Push(c, 0x1u);  // 0077070C push 0x01
    Push(c, 0x1u);  // 0077070E push 0x01
    Push(c, c.esi);  // 00770710 push esi
    W32(c.esp + 0x6Cu, c.edi);  // 00770711 mov [esp+0x6C], edi
    CallAt(c, R32(0x9223A0u), 0x0077071B);  // 00770715 call [0x009223A0]
    Push(c, 0x3F800000u);  // 0077071B push 0x3F800000
    Push(c, c.esi);  // 00770720 push esi
    CallAt(c, R32(0x922DF4u), 0x00770727);  // 00770721 call [0x00922DF4]
    Push(c, 0xCu);  // 00770727 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077072F);  // 00770729 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0077072F add esp, 0x1C
    if (c.eax != 0) {  // 00770734 jz 0x00770748
        W32(c.eax, 0x7F5BA0u);  // 00770736 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7606F0u);  // 0077073C mov dword ptr [eax+0x04], 0x7606F0
        W32(c.eax + 0x8u, c.esi);  // 00770743 mov [eax+0x08], esi
        goto loc_0077074A;  // 00770746 jmp 0x0077074A
    }
    c.eax = 0u;  // 00770748 xor eax, eax
loc_0077074A:
    Push(c, c.eax);  // 0077074A push eax
    Push(c, 0x32304Cu);  // 0077074B push 0x32304C
    Push(c, c.esi);  // 00770750 push esi
    Push(c, c.esi);  // 00770751 push esi
    Push(c, 0x0u);  // 00770752 push 0x00
    Push(c, 0x0u);  // 00770754 push 0x00
    Push(c, 0x0u);  // 00770756 push 0x00
    CallAt(c, R32(0x922170u), 0x0077075E);  // 00770758 call [0x00922170]
    c.eax = c.esp + 0x78u;  // 0077075E lea eax, [esp+0x78]
    Push(c, c.eax);  // 00770762 push eax
    Push(c, c.esi);  // 00770763 push esi
    CallAt(c, R32(0x922688u), 0x0077076A);  // 00770764 call [0x00922688]
    c.esp = c.esp + 0x24u;  // 0077076A add esp, 0x24
    c.eax = 0x32304Cu;  // 0077076D mov eax, 0x32304C
    Push(c, c.eax);  // 00770772 push eax
    Push(c, c.ecx);  // 00770773 push ecx
    c.eax = c.esp;  // 00770774 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00770776 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0077077A mov [eax], esi
    CallAt(c, 0x0011E570, 0x00770781);  // 0077077C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00770781 add esp, 0x08
    goto loc_00770330;  // 00770784 jmp 0x00770330
loc_00770789:
    c.ebp = R32(c.esp + 0x60u);  // 00770789 mov ebp, [esp+0x60]
    Push(c, c.ebp);  // 0077078D push ebp
    CallAt(c, 0x0011DB20, 0x00770793);  // 0077078E call 0x0011DB20
    c.edi = c.eax;  // 00770793 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00770795 add esp, 0x04
    if (c.edi == 0) {  // 0077079A jnz 0x007707A1
        c.edi = 0x922E94u;  // 0077079C mov edi, 0x922E94
    }
    Push(c, 0x2F258724u);  // 007707A1 push 0x2F258724
    c.ecx = c.edi;  // 007707A6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x007707AD);  // 007707A8 call 0x0011DB70
    if (c.eax == 0) {  // 007707AF jnz 0x007707C3
        c.eax = R32(0x922EC0u);  // 007707B1 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007707B6 push eax
        Push(c, 0x2F258724u);  // 007707B7 push 0x2F258724
        c.ecx = c.edi;  // 007707BC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x007707C3);  // 007707BE call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 007707C3 mov edi, [eax]
    c.edi = c.edi + 1u;  // 007707C5 inc edi
    Push(c, c.esi);  // 007707C6 push esi
    W32(c.eax, c.edi);  // 007707C7 mov [eax], edi
    CallAt(c, 0x0011DB20, 0x007707CE);  // 007707C9 call 0x0011DB20
    c.edi = c.eax;  // 007707CE mov edi, eax
    c.esp = c.esp + 0x4u;  // 007707D0 add esp, 0x04
    if (c.edi == 0) {  // 007707D5 jnz 0x007707DC
        c.edi = 0x922E94u;  // 007707D7 mov edi, 0x922E94
    }
    Push(c, 0xDF26A293u);  // 007707DC push 0xDF26A293
    c.ecx = c.edi;  // 007707E1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x007707E8);  // 007707E3 call 0x0011DB70
    if (c.eax == 0) {  // 007707EA jnz 0x00770807
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 007707EC mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x60u, uint8_t((c.ecx & 0xFF)));  // 007707F2 mov byte ptr [esp+0x60], cl
        c.edx = R32(c.esp + 0x60u);  // 007707F6 mov edx, [esp+0x60]
        Push(c, c.edx);  // 007707FA push edx
        Push(c, 0xDF26A293u);  // 007707FB push 0xDF26A293
        c.ecx = c.edi;  // 00770800 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00770807);  // 00770802 call 0x0011EA10
    }
    Push(c, c.ebp);  // 00770807 push ebp
    W8(c.eax, uint8_t(0x1u));  // 00770808 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x00770810);  // 0077080B call 0x0011DB20
    c.edi = c.eax;  // 00770810 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00770812 add esp, 0x04
    if (c.edi == 0) {  // 00770817 jnz 0x0077081E
        c.edi = 0x922E94u;  // 00770819 mov edi, 0x922E94
    }
    Push(c, 0x2F258724u);  // 0077081E push 0x2F258724
    c.ecx = c.edi;  // 00770823 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0077082A);  // 00770825 call 0x0011DB70
    if (c.eax == 0) {  // 0077082C jnz 0x00770840
        c.eax = R32(0x922EC0u);  // 0077082E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00770833 push eax
        Push(c, 0x2F258724u);  // 00770834 push 0x2F258724
        c.ecx = c.edi;  // 00770839 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00770840);  // 0077083B call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 00770840 mov ebx, [eax]
    Push(c, c.ebp);  // 00770842 push ebp
    CallAt(c, 0x0011DB20, 0x00770848);  // 00770843 call 0x0011DB20
    c.edi = c.eax;  // 00770848 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0077084A add esp, 0x04
    if (c.edi == 0) {  // 0077084F jnz 0x00770856
        c.edi = 0x922E94u;  // 00770851 mov edi, 0x922E94
    }
    Push(c, 0xF8063D02u);  // 00770856 push 0xF8063D02
    c.ecx = c.edi;  // 0077085B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00770862);  // 0077085D call 0x0011DB70
    if (c.eax == 0) {  // 00770864 jnz 0x00770878
        c.eax = R32(0x922EC0u);  // 00770866 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0077086B push eax
        Push(c, 0xF8063D02u);  // 0077086C push 0xF8063D02
        c.ecx = c.edi;  // 00770871 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00770878);  // 00770873 call 0x0011EA10
    }
    if (int32_t(c.ebx) < int32_t(R32(c.eax))) goto loc_007708DC;  // 0077087A jl 0x007708DC
    c.eax = R32(0x922078u);  // 0077087C mov eax, [0x00922078]
    if (c.eax != 0) {  // 00770883 jz 0x0077088A
        c.edi = c.eax + 0x4u;  // 00770885 lea edi, [eax+0x04]
        goto loc_0077088C;  // 00770888 jmp 0x0077088C
    }
    c.edi = 0u;  // 0077088A xor edi, edi
loc_0077088C:
    Push(c, 0x82075Cu);  // 0077088C push 0x82075C
    c.eax = c.esp + 0x68u;  // 00770891 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00770895 push eax
    c.ecx = c.esp + 0x68u;  // 00770896 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0077089A push ecx
    CallAt(c, 0x0011EEC0, 0x007708A0);  // 0077089B call 0x0011EEC0
    Push(c, c.eax);  // 007708A0 push eax
    c.edx = c.esp + 0x6Cu;  // 007708A1 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 007708A5 push edx
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 007708A6 mov byte ptr [esp+0x64], 0x0B
    CallAt(c, 0x0011D8B0, 0x007708B0);  // 007708AB call 0x0011D8B0
    c.eax = R32(c.eax);  // 007708B0 mov eax, [eax]
    c.ecx = R32(c.edi);  // 007708B2 mov ecx, [edi]
    Push(c, c.eax);  // 007708B4 push eax
    Push(c, c.ecx);  // 007708B5 push ecx
    CallAt(c, R32(0x9221A4u), 0x007708BC);  // 007708B6 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 007708BC add esp, 0x1C
    c.ecx = c.esp + 0x60u;  // 007708BF lea ecx, [esp+0x60]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 007708C3 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x007708CD);  // 007708C8 call 0x0011D640
    Push(c, 0xFAFCE2DCu);  // 007708CD push 0xFAFCE2DC
    Push(c, c.esi);  // 007708D2 push esi
    CallAt(c, R32(0x9221A4u), 0x007708D9);  // 007708D3 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007708D9 add esp, 0x08
loc_007708DC:
    c.ecx = c.esp + 0x64u;  // 007708DC lea ecx, [esp+0x64]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 007708E0 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007708ED);  // 007708E8 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 007708ED mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 007708F1 pop edi
    c.esi = Pop(c);  // 007708F2 pop esi
    c.ebp = Pop(c);  // 007708F3 pop ebp
    W32(c.fs_base, c.ecx);  // 007708F4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007708FB pop ebx
    c.esp = c.esp + 0x44u;  // 007708FC add esp, 0x44
    return Ret(c);  // 007708FF ret
}

// BroLvl_buchholz_TrainCars (00770900): calls the script interface's GScr_FindZone ("buchholz_zone11"), Scr_WaitOnObject, BroLvl_buchholz_CopyEntArrayByName ("train_cars"), DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, DynArray_Resize, the script interface's GScr_LinkTo, DynArray_Resize, ScrField_hce29c482, the script interface's Checkpoint_GetVec, DynArray_Resize, the script interface's GScr_MoveTo, the script interface's Checkpoint_GetVec, DynArray_Resize (2 times), ScrField_hce29c482, the script interface's Checkpoint_GetVec, DynArray_Resize, the script interface's GScr_MoveTo, the script interface's Checkpoint_GetVec, DynArray_Resize (2 times), ScrField_hce29c482, DynArray_Resize ("o_prp_fuelcar_d1"), the script interface's GScr_SetModel, the script interface's Checkpoint_GetVec, DynArray_Resize, the script interface's GScr_MoveTo, the script interface's Checkpoint_GetVec, DynArray_Resize (2 times), ScrField_hce29c482, DynArray_Resize, ScrIface_GetVec3_328, the script interface's GScr_MoveTo, DynArray_Resize, ScrIface_GetVec3_328, the script interface's GScr_RotateTo, DynArray_Resize, ScrField_hce29c482, ScrIface_GetVec3_328, BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_MoveTo, BroLvl_prologue_DynArray_At_Resize, ScrField_hce29c482, ScrIface_GetVec3_328, BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_MoveTo, BroLvl_prologue_DynArray_At_Resize, ScrField_hce29c482, ScrIface_GetVec3_328, BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_MoveTo, BroLvl_prologue_DynArray_At_Resize, ScrField_hce29c482, ScrIface_GetVec3_328, BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_MoveTo, BroLvl_prologue_DynArray_At_Resize, ScrField_hce29c482, ScrIface_GetVec3_328, BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_MoveTo, BroLvl_prologue_DynArray_At_Resize, ScrField_hce29c482, ScrIface_GetVec3_328, BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_MoveTo, ScrIface_GetVec3_328, BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_RotateTo, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, Scr_Free; sets to 1 the bytes +0x170, +0x170 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_TrainCars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00770900 push 0xFFFFFFFF
    Push(c, 0x3687A5u);  // 00770902 push 0x3687A5
    c.eax = R32(c.fs_base);  // 00770907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077090D push eax
    W32(c.fs_base, c.esp);  // 0077090E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x158u;  // 00770915 sub esp, 0x158
    Push(c, c.ebx);  // 0077091B push ebx
    Push(c, c.ebp);  // 0077091C push ebp
    Push(c, c.esi);  // 0077091D push esi
    Push(c, c.edi);  // 0077091E push edi
    Push(c, 0x82097Cu);  // 0077091F push 0x82097C
    c.ecx = c.esp + 0x24u;  // 00770924 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0077092D);  // 00770928 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0077092D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00770931 push eax
    W32(c.esp + 0x174u, 0x0u);  // 00770932 mov dword ptr [esp+0x174], 0x00
    CallAt(c, R32(0x922494u), 0x00770943);  // 0077093D call [0x00922494]
    Push(c, c.eax);  // 00770943 push eax
    CallAt(c, 0x0011E780, 0x00770949);  // 00770944 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 00770949 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0077094C lea ecx, [esp+0x20]
    W32(c.esp + 0x170u, 0xFFFFFFFFu);  // 00770950 mov dword ptr [esp+0x170], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00770960);  // 0077095B call 0x0011D640
    Push(c, c.ecx);  // 00770960 push ecx
    c.ecx = c.esp;  // 00770961 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00770963 mov [esp+0x28], esp
    Push(c, 0x820E38u);  // 00770967 push 0x820E38
    CallAt(c, 0x0011EB50, 0x00770971);  // 0077096C call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00770971 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00770975 push ecx
    CallAt(c, 0x0076F8C0, 0x0077097B);  // 00770976 call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 0077097B add esp, 0x08
    c.ecx = R32(c.esp + 0x18u);  // 0077097E mov ecx, [esp+0x18]
    c.eax = 0u;  // 00770982 xor eax, eax
    c.esi = 0u;  // 00770984 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00770988 setnle al
    W32(c.esp + 0x170u, 0x1u);  // 0077098B mov dword ptr [esp+0x170], 0x01
    W32(c.esp + 0x24u, c.ecx);  // 00770996 mov [esp+0x24], ecx
    if (c.eax == 0) goto loc_007711FC;  // 0077099C jz 0x007711FC
    goto loc_007709A8;  // 007709A2 jmp 0x007709A8
loc_007709A4:
    c.ecx = R32(c.esp + 0x18u);  // 007709A4 mov ecx, [esp+0x18]
loc_007709A8:
    if (c.esi >= c.ecx) {  // 007709AA jb 0x007709BD
        c.eax = c.esi + 0x1u;  // 007709AC lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 007709AF lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 007709B2 push ecx
        Push(c, c.eax);  // 007709B3 push eax
        c.ecx = c.esp + 0x18u;  // 007709B4 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x007709BD);  // 007709B8 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 007709BD mov edx, [esp+0x10]
    c.eax = c.esp + 0x2Cu;  // 007709C1 lea eax, [esp+0x2C]
    c.ecx = c.edx + c.esi * 4;  // 007709C5 lea ecx, [edx+esi*4]
    Push(c, c.eax);  // 007709C8 push eax
    CallAt(c, 0x00119E50, 0x007709CE);  // 007709C9 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x2Cu;  // 007709D1 lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 007709D5 setnz bl
    CallAt(c, 0x0011D640, 0x007709DD);  // 007709D8 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00770A88;  // 007709DF jz 0x00770A88
    if (c.esi < R32(c.esp + 0x18u)) {  // 007709E9 jnb 0x007709F4
        c.ecx = R32(c.esp + 0x10u);  // 007709EB mov ecx, [esp+0x10]
        c.ecx = c.ecx + c.esi * 4;  // 007709EF lea ecx, [ecx+esi*4]
        goto loc_00770A0C;  // 007709F2 jmp 0x00770A0C
    }
    c.eax = c.esi + 0x1u;  // 007709F4 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 007709F7 lea edx, [eax+0x03]
    Push(c, c.edx);  // 007709FA push edx
    Push(c, c.eax);  // 007709FB push eax
    c.ecx = c.esp + 0x18u;  // 007709FC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770A05);  // 00770A00 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00770A05 mov eax, [esp+0x10]
    c.ecx = c.eax + c.esi * 4;  // 00770A09 lea ecx, [eax+esi*4]
loc_00770A0C:
    c.edx = c.esp + 0x28u;  // 00770A0C lea edx, [esp+0x28]
    Push(c, c.edx);  // 00770A10 push edx
    CallAt(c, 0x00119E50, 0x00770A16);  // 00770A11 call 0x00119E50
    Push(c, 0x1u);  // 00770A16 push 0x01
    Push(c, 0x0u);  // 00770A18 push 0x00
    Push(c, 0x0u);  // 00770A1A push 0x00
    Push(c, 0xD786B4Cu);  // 00770A1C push 0xD786B4C
    Push(c, c.eax);  // 00770A21 push eax
    W8(c.esp + 0x184u, uint8_t(0x2u));  // 00770A22 mov byte ptr [esp+0x184], 0x02
    CallAt(c, R32(0x9221C4u), 0x00770A30);  // 00770A2A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00770A30 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 00770A33 lea ecx, [esp+0x28]
    c.edi = c.eax;  // 00770A37 mov edi, eax
    W8(c.esp + 0x170u, uint8_t(0x1u));  // 00770A39 mov byte ptr [esp+0x170], 0x01
    CallAt(c, 0x0011D640, 0x00770A46);  // 00770A41 call 0x0011D640
    Push(c, c.edi);  // 00770A46 push edi
    CallAt(c, R32(0x922214u), 0x00770A4D);  // 00770A47 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00770A4D add esp, 0x04
    if (c.eax == 0) goto loc_00770A88;  // 00770A52 jz 0x00770A88
    if (c.esi < R32(c.esp + 0x18u)) {  // 00770A58 jnb 0x00770A63
        c.eax = R32(c.esp + 0x10u);  // 00770A5A mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 00770A5E lea eax, [eax+esi*4]
        goto loc_00770A7B;  // 00770A61 jmp 0x00770A7B
    }
    c.eax = c.esi + 0x1u;  // 00770A63 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00770A66 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00770A69 push ecx
    Push(c, c.eax);  // 00770A6A push eax
    c.ecx = c.esp + 0x18u;  // 00770A6B lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770A74);  // 00770A6F call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00770A74 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00770A78 lea eax, [edx+esi*4]
loc_00770A7B:
    c.eax = R32(c.eax);  // 00770A7B mov eax, [eax]
    Push(c, c.eax);  // 00770A7D push eax
    Push(c, c.edi);  // 00770A7E push edi
    CallAt(c, R32(0x9224FCu), 0x00770A85);  // 00770A7F call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00770A85 add esp, 0x08
loc_00770A88:
    if (c.esi < R32(c.esp + 0x18u)) {  // 00770A8C jnb 0x00770A97
        c.eax = R32(c.esp + 0x10u);  // 00770A8E mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 00770A92 lea eax, [eax+esi*4]
        goto loc_00770AAF;  // 00770A95 jmp 0x00770AAF
    }
    c.eax = c.esi + 0x1u;  // 00770A97 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00770A9A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00770A9D push ecx
    Push(c, c.eax);  // 00770A9E push eax
    c.ecx = c.esp + 0x18u;  // 00770A9F lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770AA8);  // 00770AA3 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00770AA8 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00770AAC lea eax, [edx+esi*4]
loc_00770AAF:
    c.eax = R32(c.eax);  // 00770AAF mov eax, [eax]
    Push(c, c.ecx);  // 00770AB1 push ecx
    c.ecx = c.esp;  // 00770AB2 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00770AB4 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 00770AB8 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00770ABF);  // 00770ABA call 0x0018F890
    c.ecx = R32(c.eax);  // 00770ABF mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00770AC1 add esp, 0x04
    if (c.ecx != 0) goto loc_00770BAD;  // 00770AC6 jnz 0x00770BAD
    c.ecx = c.esp + 0xA8u;  // 00770ACC lea ecx, [esp+0xA8]
    Push(c, 0x774CE78Au);  // 00770AD3 push 0x774CE78A
    Push(c, c.ecx);  // 00770AD8 push ecx
    CallAt(c, R32(0x922328u), 0x00770ADF);  // 00770AD9 call [0x00922328]
    c.edx = R32(c.eax);  // 00770ADF mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00770AE1 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00770AE5 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00770AE8 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00770AEC mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 00770AEF mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00770AF3 add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x38u, c.edx);  // 00770AF8 mov [esp+0x38], edx
    if (ua < ub) {  // 00770AFC jnb 0x00770B07
        c.eax = R32(c.esp + 0x10u);  // 00770AFE mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 00770B02 lea eax, [eax+esi*4]
        goto loc_00770B1F;  // 00770B05 jmp 0x00770B1F
    }
    c.eax = c.esi + 0x1u;  // 00770B07 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00770B0A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00770B0D push ecx
    Push(c, c.eax);  // 00770B0E push eax
    c.ecx = c.esp + 0x18u;  // 00770B0F lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770B18);  // 00770B13 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00770B18 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00770B1C lea eax, [edx+esi*4]
loc_00770B1F:
    c.eax = R32(c.eax);  // 00770B1F mov eax, [eax]
    Push(c, 0x0u);  // 00770B21 push 0x00
    Push(c, 0x0u);  // 00770B23 push 0x00
    Push(c, 0x3DCCCCCDu);  // 00770B25 push 0x3DCCCCCD
    c.ecx = c.esp + 0x3Cu;  // 00770B2A lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00770B2E push ecx
    Push(c, c.eax);  // 00770B2F push eax
    CallAt(c, R32(0x922794u), 0x00770B36);  // 00770B30 call [0x00922794]
    c.edx = c.esp + 0xA4u;  // 00770B36 lea edx, [esp+0xA4]
    Push(c, 0x774CA3BEu);  // 00770B3D push 0x774CA3BE
    Push(c, c.edx);  // 00770B42 push edx
    CallAt(c, R32(0x922328u), 0x00770B49);  // 00770B43 call [0x00922328]
    c.ecx = R32(c.eax);  // 00770B49 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 00770B4B mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 00770B4F mov edx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 00770B52 mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 00770B56 mov eax, [eax+0x08]
    W32(c.esp + 0x6Cu, c.eax);  // 00770B59 mov [esp+0x6C], eax
    c.eax = R32(c.esp + 0x34u);  // 00770B5D mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 00770B61 add esp, 0x1C
    if (c.esi < c.eax) {  // 00770B66 jnb 0x00770B82
        c.ecx = R32(c.esp + 0x10u);  // 00770B68 mov ecx, [esp+0x10]
        Push(c, 0x0u);  // 00770B6C push 0x00
        Push(c, 0x0u);  // 00770B6E push 0x00
        c.eax = c.ecx + c.esi * 4;  // 00770B70 lea eax, [ecx+esi*4]
        Push(c, 0x3DCCCCCDu);  // 00770B73 push 0x3DCCCCCD
        c.ecx = c.esp + 0x54u;  // 00770B78 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00770B7C push ecx
        goto loc_007711DC;  // 00770B7D jmp 0x007711DC
    }
    c.eax = c.esi + 0x1u;  // 00770B82 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00770B85 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00770B88 push edx
    Push(c, c.eax);  // 00770B89 push eax
    c.ecx = c.esp + 0x18u;  // 00770B8A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770B93);  // 00770B8E call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00770B93 mov eax, [esp+0x10]
    Push(c, 0x0u);  // 00770B97 push 0x00
    Push(c, 0x0u);  // 00770B99 push 0x00
    Push(c, 0x3DCCCCCDu);  // 00770B9B push 0x3DCCCCCD
    c.ecx = c.esp + 0x54u;  // 00770BA0 lea ecx, [esp+0x54]
    c.eax = c.eax + c.esi * 4;  // 00770BA4 lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 00770BA7 push ecx
    goto loc_007711DC;  // 00770BA8 jmp 0x007711DC
loc_00770BAD:
    if (c.esi >= R32(c.esp + 0x18u)) {  // 00770BB1 jb 0x00770BC4
        c.eax = c.esi + 0x1u;  // 00770BB3 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00770BB6 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00770BB9 push ecx
        Push(c, c.eax);  // 00770BBA push eax
        c.ecx = c.esp + 0x18u;  // 00770BBB lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00770BC4);  // 00770BBF call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 00770BC4 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00770BC8 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00770BCB mov eax, [eax]
    Push(c, c.ecx);  // 00770BCD push ecx
    c.ecx = c.esp;  // 00770BCE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00770BD0 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 00770BD4 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00770BDB);  // 00770BD6 call 0x0018F890
    c.ecx = R32(c.eax);  // 00770BDB mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00770BDD add esp, 0x04
    if (c.ecx != 0x1u) goto loc_00770CCA;  // 00770BE3 jnz 0x00770CCA
    c.ecx = c.esp + 0x150u;  // 00770BE9 lea ecx, [esp+0x150]
    Push(c, 0x47731EEu);  // 00770BF0 push 0x47731EE
    Push(c, c.ecx);  // 00770BF5 push ecx
    CallAt(c, R32(0x922328u), 0x00770BFC);  // 00770BF6 call [0x00922328]
    c.edx = R32(c.eax);  // 00770BFC mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 00770BFE mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 00770C02 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 00770C05 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00770C09 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 00770C0C mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00770C10 add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x68u, c.edx);  // 00770C15 mov [esp+0x68], edx
    if (ua < ub) {  // 00770C19 jnb 0x00770C24
        c.eax = R32(c.esp + 0x10u);  // 00770C1B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 00770C1F lea eax, [eax+esi*4]
        goto loc_00770C3C;  // 00770C22 jmp 0x00770C3C
    }
    c.eax = c.esi + 0x1u;  // 00770C24 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00770C27 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00770C2A push ecx
    Push(c, c.eax);  // 00770C2B push eax
    c.ecx = c.esp + 0x18u;  // 00770C2C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770C35);  // 00770C30 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00770C35 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00770C39 lea eax, [edx+esi*4]
loc_00770C3C:
    c.eax = R32(c.eax);  // 00770C3C mov eax, [eax]
    Push(c, 0x0u);  // 00770C3E push 0x00
    Push(c, 0x0u);  // 00770C40 push 0x00
    Push(c, 0x3DCCCCCDu);  // 00770C42 push 0x3DCCCCCD
    c.ecx = c.esp + 0x6Cu;  // 00770C47 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00770C4B push ecx
    Push(c, c.eax);  // 00770C4C push eax
    CallAt(c, R32(0x922794u), 0x00770C53);  // 00770C4D call [0x00922794]
    c.edx = c.esp + 0x8Cu;  // 00770C53 lea edx, [esp+0x8C]
    Push(c, 0x47775DAu);  // 00770C5A push 0x47775DA
    Push(c, c.edx);  // 00770C5F push edx
    CallAt(c, R32(0x922328u), 0x00770C66);  // 00770C60 call [0x00922328]
    c.ecx = R32(c.eax);  // 00770C66 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 00770C68 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00770C6C mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 00770C6F mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 00770C73 mov eax, [eax+0x08]
    W32(c.esp + 0x60u, c.eax);  // 00770C76 mov [esp+0x60], eax
    c.eax = R32(c.esp + 0x34u);  // 00770C7A mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 00770C7E add esp, 0x1C
    if (c.esi < c.eax) {  // 00770C83 jnb 0x00770C9F
        c.ecx = R32(c.esp + 0x10u);  // 00770C85 mov ecx, [esp+0x10]
        Push(c, 0x0u);  // 00770C89 push 0x00
        Push(c, 0x0u);  // 00770C8B push 0x00
        c.eax = c.ecx + c.esi * 4;  // 00770C8D lea eax, [ecx+esi*4]
        Push(c, 0x3DCCCCCDu);  // 00770C90 push 0x3DCCCCCD
        c.ecx = c.esp + 0x48u;  // 00770C95 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 00770C99 push ecx
        goto loc_007711DC;  // 00770C9A jmp 0x007711DC
    }
    c.eax = c.esi + 0x1u;  // 00770C9F lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00770CA2 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00770CA5 push edx
    Push(c, c.eax);  // 00770CA6 push eax
    c.ecx = c.esp + 0x18u;  // 00770CA7 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770CB0);  // 00770CAB call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00770CB0 mov eax, [esp+0x10]
    Push(c, 0x0u);  // 00770CB4 push 0x00
    Push(c, 0x0u);  // 00770CB6 push 0x00
    Push(c, 0x3DCCCCCDu);  // 00770CB8 push 0x3DCCCCCD
    c.ecx = c.esp + 0x48u;  // 00770CBD lea ecx, [esp+0x48]
    c.eax = c.eax + c.esi * 4;  // 00770CC1 lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 00770CC4 push ecx
    goto loc_007711DC;  // 00770CC5 jmp 0x007711DC
loc_00770CCA:
    if (c.esi >= R32(c.esp + 0x18u)) {  // 00770CCE jb 0x00770CE1
        c.eax = c.esi + 0x1u;  // 00770CD0 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00770CD3 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00770CD6 push ecx
        Push(c, c.eax);  // 00770CD7 push eax
        c.ecx = c.esp + 0x18u;  // 00770CD8 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00770CE1);  // 00770CDC call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 00770CE1 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00770CE5 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00770CE8 mov eax, [eax]
    Push(c, c.ecx);  // 00770CEA push ecx
    c.ecx = c.esp;  // 00770CEB mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00770CED mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 00770CF1 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00770CF8);  // 00770CF3 call 0x0018F890
    c.ecx = R32(c.eax);  // 00770CF8 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00770CFA add esp, 0x04
    if (c.ecx != 0x2u) goto loc_00770E51;  // 00770D00 jnz 0x00770E51
    Push(c, 0x820E24u);  // 00770D06 push 0x820E24
    c.ecx = c.esp + 0x24u;  // 00770D0B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00770D14);  // 00770D0F call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x170u, uint8_t(0x3u));  // 00770D18 mov byte ptr [esp+0x170], 0x03
    if (ua < ub) {  // 00770D20 jnb 0x00770D2B
        c.ecx = R32(c.esp + 0x10u);  // 00770D22 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 00770D26 lea eax, [ecx+esi*4]
        goto loc_00770D43;  // 00770D29 jmp 0x00770D43
    }
    c.eax = c.esi + 0x1u;  // 00770D2B lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00770D2E lea edx, [eax+0x03]
    Push(c, c.edx);  // 00770D31 push edx
    Push(c, c.eax);  // 00770D32 push eax
    c.ecx = c.esp + 0x18u;  // 00770D33 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770D3C);  // 00770D37 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00770D3C mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 00770D40 lea eax, [eax+esi*4]
loc_00770D43:
    c.eax = R32(c.eax);  // 00770D43 mov eax, [eax]
    Push(c, 0x0u);  // 00770D45 push 0x00
    c.ecx = c.esp + 0x24u;  // 00770D47 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00770D4B push ecx
    Push(c, c.eax);  // 00770D4C push eax
    CallAt(c, R32(0x922548u), 0x00770D53);  // 00770D4D call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00770D53 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 00770D56 lea ecx, [esp+0x20]
    W8(c.esp + 0x170u, uint8_t(0x1u));  // 00770D5A mov byte ptr [esp+0x170], 0x01
    CallAt(c, 0x0011D640, 0x00770D67);  // 00770D62 call 0x0011D640
    c.edx = c.esp + 0x108u;  // 00770D67 lea edx, [esp+0x108]
    Push(c, 0xA3546C96u);  // 00770D6E push 0xA3546C96
    Push(c, c.edx);  // 00770D73 push edx
    CallAt(c, R32(0x922328u), 0x00770D7A);  // 00770D74 call [0x00922328]
    c.ecx = R32(c.eax);  // 00770D7A mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 00770D7C mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00770D80 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 00770D83 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 00770D87 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.eax);  // 00770D8A mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x20u);  // 00770D8E mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00770D92 add esp, 0x08
    if (c.esi < c.eax) {  // 00770D97 jnb 0x00770DA2
        c.ecx = R32(c.esp + 0x10u);  // 00770D99 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 00770D9D lea eax, [ecx+esi*4]
        goto loc_00770DBA;  // 00770DA0 jmp 0x00770DBA
    }
    c.eax = c.esi + 0x1u;  // 00770DA2 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00770DA5 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00770DA8 push edx
    Push(c, c.eax);  // 00770DA9 push eax
    c.ecx = c.esp + 0x18u;  // 00770DAA lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770DB3);  // 00770DAE call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00770DB3 mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 00770DB7 lea eax, [eax+esi*4]
loc_00770DBA:
    c.eax = R32(c.eax);  // 00770DBA mov eax, [eax]
    Push(c, 0x0u);  // 00770DBC push 0x00
    Push(c, 0x0u);  // 00770DBE push 0x00
    Push(c, 0x3DCCCCCDu);  // 00770DC0 push 0x3DCCCCCD
    c.ecx = c.esp + 0x60u;  // 00770DC5 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00770DC9 push ecx
    Push(c, c.eax);  // 00770DCA push eax
    CallAt(c, R32(0x922794u), 0x00770DD1);  // 00770DCB call [0x00922794]
    c.edx = c.esp + 0xD4u;  // 00770DD1 lea edx, [esp+0xD4]
    Push(c, 0xA35428A2u);  // 00770DD8 push 0xA35428A2
    Push(c, c.edx);  // 00770DDD push edx
    CallAt(c, R32(0x922328u), 0x00770DE4);  // 00770DDE call [0x00922328]
    c.ecx = R32(c.eax);  // 00770DE4 mov ecx, [eax]
    W32(c.esp + 0x88u, c.ecx);  // 00770DE6 mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0x4u);  // 00770DED mov edx, [eax+0x04]
    W32(c.esp + 0x8Cu, c.edx);  // 00770DF0 mov [esp+0x8C], edx
    c.eax = R32(c.eax + 0x8u);  // 00770DF7 mov eax, [eax+0x08]
    W32(c.esp + 0x90u, c.eax);  // 00770DFA mov [esp+0x90], eax
    c.eax = R32(c.esp + 0x34u);  // 00770E01 mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 00770E05 add esp, 0x1C
    if (c.esi < c.eax) {  // 00770E0A jnb 0x00770E26
        c.ecx = R32(c.esp + 0x10u);  // 00770E0C mov ecx, [esp+0x10]
        Push(c, 0x0u);  // 00770E10 push 0x00
        Push(c, 0x0u);  // 00770E12 push 0x00
        c.eax = c.ecx + c.esi * 4;  // 00770E14 lea eax, [ecx+esi*4]
        Push(c, 0x3DCCCCCDu);  // 00770E17 push 0x3DCCCCCD
        c.ecx = c.esp + 0x78u;  // 00770E1C lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 00770E20 push ecx
        goto loc_007711DC;  // 00770E21 jmp 0x007711DC
    }
    c.eax = c.esi + 0x1u;  // 00770E26 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00770E29 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00770E2C push edx
    Push(c, c.eax);  // 00770E2D push eax
    c.ecx = c.esp + 0x18u;  // 00770E2E lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770E37);  // 00770E32 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00770E37 mov eax, [esp+0x10]
    Push(c, 0x0u);  // 00770E3B push 0x00
    Push(c, 0x0u);  // 00770E3D push 0x00
    Push(c, 0x3DCCCCCDu);  // 00770E3F push 0x3DCCCCCD
    c.ecx = c.esp + 0x78u;  // 00770E44 lea ecx, [esp+0x78]
    c.eax = c.eax + c.esi * 4;  // 00770E48 lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 00770E4B push ecx
    goto loc_007711DC;  // 00770E4C jmp 0x007711DC
loc_00770E51:
    if (c.esi >= R32(c.esp + 0x18u)) {  // 00770E55 jb 0x00770E68
        c.eax = c.esi + 0x1u;  // 00770E57 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00770E5A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00770E5D push ecx
        Push(c, c.eax);  // 00770E5E push eax
        c.ecx = c.esp + 0x18u;  // 00770E5F lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00770E68);  // 00770E63 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 00770E68 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00770E6C lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00770E6F mov eax, [eax]
    Push(c, c.ecx);  // 00770E71 push ecx
    c.ecx = c.esp;  // 00770E72 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00770E74 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 00770E78 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00770E7F);  // 00770E7A call 0x0018F890
    c.ecx = R32(c.eax);  // 00770E7F mov ecx, [eax]
    c.eax = R32(c.esp + 0x1Cu);  // 00770E81 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00770E85 add esp, 0x04
    if (c.ecx != 0x3u) goto loc_00770F2D;  // 00770E8B jnz 0x00770F2D
    ua = c.esi; ub = c.eax;
    c.ebp = 0xB361B17Bu;  // 00770E93 mov ebp, 0xB361B17B
    if (ua < ub) {  // 00770E98 jnb 0x00770EA3
        c.ecx = R32(c.esp + 0x10u);  // 00770E9A mov ecx, [esp+0x10]
        c.edi = c.ecx + c.esi * 4;  // 00770E9E lea edi, [ecx+esi*4]
        goto loc_00770EBB;  // 00770EA1 jmp 0x00770EBB
    }
    c.eax = c.esi + 0x1u;  // 00770EA3 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00770EA6 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00770EA9 push edx
    Push(c, c.eax);  // 00770EAA push eax
    c.ecx = c.esp + 0x18u;  // 00770EAB lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770EB4);  // 00770EAF call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00770EB4 mov eax, [esp+0x10]
    c.edi = c.eax + c.esi * 4;  // 00770EB8 lea edi, [eax+esi*4]
loc_00770EBB:
    c.ecx = c.esp + 0x138u;  // 00770EBB lea ecx, [esp+0x138]
    Push(c, c.ebp);  // 00770EC2 push ebp
    Push(c, c.ecx);  // 00770EC3 push ecx
    CallAt(c, 0x0011B390, 0x00770EC9);  // 00770EC4 call 0x0011B390
    c.ecx = R32(c.edi);  // 00770EC9 mov ecx, [edi]
    Push(c, 0x0u);  // 00770ECB push 0x00
    Push(c, 0x0u);  // 00770ECD push 0x00
    Push(c, 0x3DCCCCCDu);  // 00770ECF push 0x3DCCCCCD
    Push(c, c.eax);  // 00770ED4 push eax
    Push(c, c.ecx);  // 00770ED5 push ecx
    CallAt(c, R32(0x922794u), 0x00770EDC);  // 00770ED6 call [0x00922794]
    c.eax = R32(c.esp + 0x34u);  // 00770EDC mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 00770EE0 add esp, 0x1C
    ua = c.esi; ub = c.eax;
    c.ebp = 0xB361F54Fu;  // 00770EE5 mov ebp, 0xB361F54F
    if (ua >= ub) {  // 00770EEA jb 0x00770EFD
        c.eax = c.esi + 0x1u;  // 00770EEC lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00770EEF lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00770EF2 push ecx
        Push(c, c.eax);  // 00770EF3 push eax
        c.ecx = c.esp + 0x18u;  // 00770EF4 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00770EFD);  // 00770EF8 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 00770EFD mov edx, [esp+0x10]
    c.eax = c.esp + 0xD8u;  // 00770F01 lea eax, [esp+0xD8]
    Push(c, c.ebp);  // 00770F08 push ebp
    Push(c, c.eax);  // 00770F09 push eax
    c.edi = c.edx + c.esi * 4;  // 00770F0A lea edi, [edx+esi*4]
    CallAt(c, 0x0011B390, 0x00770F12);  // 00770F0D call 0x0011B390
    c.edi = R32(c.edi);  // 00770F12 mov edi, [edi]
    Push(c, 0x0u);  // 00770F14 push 0x00
    Push(c, 0x0u);  // 00770F16 push 0x00
    Push(c, 0x3DCCCCCDu);  // 00770F18 push 0x3DCCCCCD
    Push(c, c.eax);  // 00770F1D push eax
    Push(c, c.edi);  // 00770F1E push edi
    CallAt(c, R32(0x9227A8u), 0x00770F25);  // 00770F1F call [0x009227A8]
    c.esp = c.esp + 0x1Cu;  // 00770F25 add esp, 0x1C
    goto loc_007711E8;  // 00770F28 jmp 0x007711E8
loc_00770F2D:
    if (c.esi < c.eax) {  // 00770F2F jnb 0x00770F3A
        c.ecx = R32(c.esp + 0x10u);  // 00770F31 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 00770F35 lea eax, [ecx+esi*4]
        goto loc_00770F52;  // 00770F38 jmp 0x00770F52
    }
    c.eax = c.esi + 0x1u;  // 00770F3A lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00770F3D lea edx, [eax+0x03]
    Push(c, c.edx);  // 00770F40 push edx
    Push(c, c.eax);  // 00770F41 push eax
    c.ecx = c.esp + 0x18u;  // 00770F42 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00770F4B);  // 00770F46 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00770F4B mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 00770F4F lea eax, [eax+esi*4]
loc_00770F52:
    c.edx = R32(c.eax);  // 00770F52 mov edx, [eax]
    Push(c, c.ecx);  // 00770F54 push ecx
    c.ecx = c.esp;  // 00770F55 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00770F57 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00770F5B mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00770F62);  // 00770F5D call 0x0018F890
    c.ecx = R32(c.eax);  // 00770F62 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00770F64 add esp, 0x04
    if (c.ecx == 0x4u) {  // 00770F6A jnz 0x00770FB2
        c.eax = 0x44731EEu;  // 00770F6C mov eax, 0x44731EE
        Push(c, c.eax);  // 00770F71 push eax
        c.eax = c.esp + 0x124u;  // 00770F72 lea eax, [esp+0x124]
        Push(c, c.eax);  // 00770F79 push eax
        CallAt(c, 0x0011B390, 0x00770F7F);  // 00770F7A call 0x0011B390
        c.esp = c.esp + 0x8u;  // 00770F7F add esp, 0x08
        Push(c, c.esi);  // 00770F82 push esi
        c.ecx = c.esp + 0x14u;  // 00770F83 lea ecx, [esp+0x14]
        c.edi = c.eax;  // 00770F87 mov edi, eax
        CallAt(c, 0x0045CB70, 0x00770F8E);  // 00770F89 call 0x0045CB70
        c.eax = R32(c.eax);  // 00770F8E mov eax, [eax]
        Push(c, 0x0u);  // 00770F90 push 0x00
        Push(c, 0x0u);  // 00770F92 push 0x00
        Push(c, 0x3DCCCCCDu);  // 00770F94 push 0x3DCCCCCD
        Push(c, c.edi);  // 00770F99 push edi
        Push(c, c.eax);  // 00770F9A push eax
        CallAt(c, R32(0x922794u), 0x00770FA1);  // 00770F9B call [0x00922794]
        c.eax = 0x44775DAu;  // 00770FA1 mov eax, 0x44775DA
        c.ecx = c.esp + 0x104u;  // 00770FA6 lea ecx, [esp+0x104]
        goto loc_007711BC;  // 00770FAD jmp 0x007711BC
    }
    Push(c, c.esi);  // 00770FB2 push esi
    c.ecx = c.esp + 0x14u;  // 00770FB3 lea ecx, [esp+0x14]
    CallAt(c, 0x0045CB70, 0x00770FBC);  // 00770FB7 call 0x0045CB70
    c.edx = R32(c.eax);  // 00770FBC mov edx, [eax]
    Push(c, c.ecx);  // 00770FBE push ecx
    c.ecx = c.esp;  // 00770FBF mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00770FC1 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00770FC5 mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00770FCC);  // 00770FC7 call 0x0018F890
    c.ecx = R32(c.eax);  // 00770FCC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00770FCE add esp, 0x04
    if (c.ecx == 0x5u) {  // 00770FD4 jnz 0x0077101C
        c.eax = 0x45731EEu;  // 00770FD6 mov eax, 0x45731EE
        Push(c, c.eax);  // 00770FDB push eax
        c.eax = c.esp + 0x88u;  // 00770FDC lea eax, [esp+0x88]
        Push(c, c.eax);  // 00770FE3 push eax
        CallAt(c, 0x0011B390, 0x00770FE9);  // 00770FE4 call 0x0011B390
        c.esp = c.esp + 0x8u;  // 00770FE9 add esp, 0x08
        Push(c, c.esi);  // 00770FEC push esi
        c.ecx = c.esp + 0x14u;  // 00770FED lea ecx, [esp+0x14]
        c.edi = c.eax;  // 00770FF1 mov edi, eax
        CallAt(c, 0x0045CB70, 0x00770FF8);  // 00770FF3 call 0x0045CB70
        c.eax = R32(c.eax);  // 00770FF8 mov eax, [eax]
        Push(c, 0x0u);  // 00770FFA push 0x00
        Push(c, 0x0u);  // 00770FFC push 0x00
        Push(c, 0x3DCCCCCDu);  // 00770FFE push 0x3DCCCCCD
        Push(c, c.edi);  // 00771003 push edi
        Push(c, c.eax);  // 00771004 push eax
        CallAt(c, R32(0x922794u), 0x0077100B);  // 00771005 call [0x00922794]
        c.eax = 0x45775DAu;  // 0077100B mov eax, 0x45775DA
        c.ecx = c.esp + 0xB0u;  // 00771010 lea ecx, [esp+0xB0]
        goto loc_007711BC;  // 00771017 jmp 0x007711BC
    }
    Push(c, c.esi);  // 0077101C push esi
    c.ecx = c.esp + 0x14u;  // 0077101D lea ecx, [esp+0x14]
    CallAt(c, 0x0045CB70, 0x00771026);  // 00771021 call 0x0045CB70
    c.edx = R32(c.eax);  // 00771026 mov edx, [eax]
    Push(c, c.ecx);  // 00771028 push ecx
    c.ecx = c.esp;  // 00771029 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0077102B mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0077102F mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00771036);  // 00771031 call 0x0018F890
    c.ecx = R32(c.eax);  // 00771036 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00771038 add esp, 0x04
    if (c.ecx == 0x6u) {  // 0077103E jnz 0x00771086
        c.eax = 0x42731EEu;  // 00771040 mov eax, 0x42731EE
        Push(c, c.eax);  // 00771045 push eax
        c.eax = c.esp + 0xB8u;  // 00771046 lea eax, [esp+0xB8]
        Push(c, c.eax);  // 0077104D push eax
        CallAt(c, 0x0011B390, 0x00771053);  // 0077104E call 0x0011B390
        c.esp = c.esp + 0x8u;  // 00771053 add esp, 0x08
        Push(c, c.esi);  // 00771056 push esi
        c.ecx = c.esp + 0x14u;  // 00771057 lea ecx, [esp+0x14]
        c.edi = c.eax;  // 0077105B mov edi, eax
        CallAt(c, 0x0045CB70, 0x00771062);  // 0077105D call 0x0045CB70
        c.eax = R32(c.eax);  // 00771062 mov eax, [eax]
        Push(c, 0x0u);  // 00771064 push 0x00
        Push(c, 0x0u);  // 00771066 push 0x00
        Push(c, 0x3DCCCCCDu);  // 00771068 push 0x3DCCCCCD
        Push(c, c.edi);  // 0077106D push edi
        Push(c, c.eax);  // 0077106E push eax
        CallAt(c, R32(0x922794u), 0x00771075);  // 0077106F call [0x00922794]
        c.eax = 0x42775DAu;  // 00771075 mov eax, 0x42775DA
        c.ecx = c.esp + 0xE0u;  // 0077107A lea ecx, [esp+0xE0]
        goto loc_007711BC;  // 00771081 jmp 0x007711BC
    }
    Push(c, c.esi);  // 00771086 push esi
    c.ecx = c.esp + 0x14u;  // 00771087 lea ecx, [esp+0x14]
    CallAt(c, 0x0045CB70, 0x00771090);  // 0077108B call 0x0045CB70
    c.edx = R32(c.eax);  // 00771090 mov edx, [eax]
    Push(c, c.ecx);  // 00771092 push ecx
    c.ecx = c.esp;  // 00771093 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00771095 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00771099 mov [ecx], edx
    CallAt(c, 0x0018F890, 0x007710A0);  // 0077109B call 0x0018F890
    c.ecx = R32(c.eax);  // 007710A0 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007710A2 add esp, 0x04
    if (c.ecx == 0x7u) {  // 007710A8 jnz 0x007710F0
        c.eax = 0xB351B17Bu;  // 007710AA mov eax, 0xB351B17B
        Push(c, c.eax);  // 007710AF push eax
        c.eax = c.esp + 0xE8u;  // 007710B0 lea eax, [esp+0xE8]
        Push(c, c.eax);  // 007710B7 push eax
        CallAt(c, 0x0011B390, 0x007710BD);  // 007710B8 call 0x0011B390
        c.esp = c.esp + 0x8u;  // 007710BD add esp, 0x08
        Push(c, c.esi);  // 007710C0 push esi
        c.ecx = c.esp + 0x14u;  // 007710C1 lea ecx, [esp+0x14]
        c.edi = c.eax;  // 007710C5 mov edi, eax
        CallAt(c, 0x0045CB70, 0x007710CC);  // 007710C7 call 0x0045CB70
        c.eax = R32(c.eax);  // 007710CC mov eax, [eax]
        Push(c, 0x0u);  // 007710CE push 0x00
        Push(c, 0x0u);  // 007710D0 push 0x00
        Push(c, 0x3DCCCCCDu);  // 007710D2 push 0x3DCCCCCD
        Push(c, c.edi);  // 007710D7 push edi
        Push(c, c.eax);  // 007710D8 push eax
        CallAt(c, R32(0x922794u), 0x007710DF);  // 007710D9 call [0x00922794]
        c.eax = 0xB351F54Fu;  // 007710DF mov eax, 0xB351F54F
        c.ecx = c.esp + 0x110u;  // 007710E4 lea ecx, [esp+0x110]
        goto loc_007711BC;  // 007710EB jmp 0x007711BC
    }
    Push(c, c.esi);  // 007710F0 push esi
    c.ecx = c.esp + 0x14u;  // 007710F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0045CB70, 0x007710FA);  // 007710F5 call 0x0045CB70
    c.edx = R32(c.eax);  // 007710FA mov edx, [eax]
    Push(c, c.ecx);  // 007710FC push ecx
    c.ecx = c.esp;  // 007710FD mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007710FF mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00771103 mov [ecx], edx
    CallAt(c, 0x0018F890, 0x0077110A);  // 00771105 call 0x0018F890
    c.ecx = R32(c.eax);  // 0077110A mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0077110C add esp, 0x04
    if (c.ecx == 0x8u) {  // 00771112 jnz 0x00771157
        c.eax = 0x43731EEu;  // 00771114 mov eax, 0x43731EE
        Push(c, c.eax);  // 00771119 push eax
        c.eax = c.esp + 0x118u;  // 0077111A lea eax, [esp+0x118]
        Push(c, c.eax);  // 00771121 push eax
        CallAt(c, 0x0011B390, 0x00771127);  // 00771122 call 0x0011B390
        c.esp = c.esp + 0x8u;  // 00771127 add esp, 0x08
        Push(c, c.esi);  // 0077112A push esi
        c.ecx = c.esp + 0x14u;  // 0077112B lea ecx, [esp+0x14]
        c.edi = c.eax;  // 0077112F mov edi, eax
        CallAt(c, 0x0045CB70, 0x00771136);  // 00771131 call 0x0045CB70
        c.eax = R32(c.eax);  // 00771136 mov eax, [eax]
        Push(c, 0x0u);  // 00771138 push 0x00
        Push(c, 0x0u);  // 0077113A push 0x00
        Push(c, 0x3DCCCCCDu);  // 0077113C push 0x3DCCCCCD
        Push(c, c.edi);  // 00771141 push edi
        Push(c, c.eax);  // 00771142 push eax
        CallAt(c, R32(0x922794u), 0x00771149);  // 00771143 call [0x00922794]
        c.eax = 0x43775DAu;  // 00771149 mov eax, 0x43775DA
        c.ecx = c.esp + 0x140u;  // 0077114E lea ecx, [esp+0x140]
        goto loc_007711BC;  // 00771155 jmp 0x007711BC
    }
    Push(c, c.esi);  // 00771157 push esi
    c.ecx = c.esp + 0x14u;  // 00771158 lea ecx, [esp+0x14]
    CallAt(c, 0x0045CB70, 0x00771161);  // 0077115C call 0x0045CB70
    c.edx = R32(c.eax);  // 00771161 mov edx, [eax]
    Push(c, c.ecx);  // 00771163 push ecx
    c.ecx = c.esp;  // 00771164 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00771166 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0077116A mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00771171);  // 0077116C call 0x0018F890
    c.ecx = R32(c.eax);  // 00771171 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00771173 add esp, 0x04
    if (c.ecx != 0x9u) goto loc_007711E8;  // 00771179 jnz 0x007711E8
    c.eax = 0x40731EEu;  // 0077117B mov eax, 0x40731EE
    Push(c, c.eax);  // 00771180 push eax
    c.eax = c.esp + 0x148u;  // 00771181 lea eax, [esp+0x148]
    Push(c, c.eax);  // 00771188 push eax
    CallAt(c, 0x0011B390, 0x0077118E);  // 00771189 call 0x0011B390
    c.esp = c.esp + 0x8u;  // 0077118E add esp, 0x08
    Push(c, c.esi);  // 00771191 push esi
    c.ecx = c.esp + 0x14u;  // 00771192 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00771196 mov edi, eax
    CallAt(c, 0x0045CB70, 0x0077119D);  // 00771198 call 0x0045CB70
    c.eax = R32(c.eax);  // 0077119D mov eax, [eax]
    Push(c, 0x0u);  // 0077119F push 0x00
    Push(c, 0x0u);  // 007711A1 push 0x00
    Push(c, 0x3DCCCCCDu);  // 007711A3 push 0x3DCCCCCD
    Push(c, c.edi);  // 007711A8 push edi
    Push(c, c.eax);  // 007711A9 push eax
    CallAt(c, R32(0x922794u), 0x007711B0);  // 007711AA call [0x00922794]
    c.eax = 0x40775DAu;  // 007711B0 mov eax, 0x40775DA
    c.ecx = c.esp + 0x170u;  // 007711B5 lea ecx, [esp+0x170]
loc_007711BC:
    Push(c, c.eax);  // 007711BC push eax
    Push(c, c.ecx);  // 007711BD push ecx
    CallAt(c, 0x0011B390, 0x007711C3);  // 007711BE call 0x0011B390
    c.esp = c.esp + 0x1Cu;  // 007711C3 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 007711C6 lea ecx, [esp+0x10]
    Push(c, c.esi);  // 007711CA push esi
    c.edi = c.eax;  // 007711CB mov edi, eax
    CallAt(c, 0x0045CB70, 0x007711D2);  // 007711CD call 0x0045CB70
    Push(c, 0x0u);  // 007711D2 push 0x00
    Push(c, 0x0u);  // 007711D4 push 0x00
    Push(c, 0x3DCCCCCDu);  // 007711D6 push 0x3DCCCCCD
    Push(c, c.edi);  // 007711DB push edi
loc_007711DC:
    c.eax = R32(c.eax);  // 007711DC mov eax, [eax]
    Push(c, c.eax);  // 007711DE push eax
    CallAt(c, R32(0x9227A8u), 0x007711E5);  // 007711DF call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 007711E5 add esp, 0x14
loc_007711E8:
    c.edx = R32(c.esp + 0x24u);  // 007711E8 mov edx, [esp+0x24]
    c.esi = c.esi + 1u;  // 007711EC inc esi
    c.eax = 0u;  // 007711ED xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 007711F1 setl al
    if (c.eax != 0) goto loc_007709A4;  // 007711F6 jnz 0x007709A4
loc_007711FC:
    c.eax = R32(0x922078u);  // 007711FC mov eax, [0x00922078]
    if (c.eax != 0) {  // 00771203 jz 0x0077120C
        c.eax = c.eax + 0x4u;  // 00771205 add eax, 0x04
        c.ecx = c.eax;  // 00771208 mov ecx, eax
        goto loc_00771210;  // 0077120A jmp 0x00771210
    }
    c.eax = 0u;  // 0077120C xor eax, eax
    c.ecx = 0u;  // 0077120E xor ecx, ecx
loc_00771210:
    c.esi = R32(c.eax);  // 00771210 mov esi, [eax]
    c.edi = R32(c.ecx);  // 00771212 mov edi, [ecx]
    Push(c, 0xCu);  // 00771214 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077121C);  // 00771216 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077121C add esp, 0x04
    if (c.eax != 0) {  // 00771221 jz 0x00771235
        W32(c.eax, 0x7F5BA0u);  // 00771223 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x770900u);  // 00771229 mov dword ptr [eax+0x04], 0x770900
        W32(c.eax + 0x8u, c.esi);  // 00771230 mov [eax+0x08], esi
        goto loc_00771237;  // 00771233 jmp 0x00771237
    }
    c.eax = 0u;  // 00771235 xor eax, eax
loc_00771237:
    Push(c, c.eax);  // 00771237 push eax
    Push(c, 0x281EA37Bu);  // 00771238 push 0x281EA37B
    Push(c, c.edi);  // 0077123D push edi
    Push(c, c.esi);  // 0077123E push esi
    Push(c, 0x0u);  // 0077123F push 0x00
    Push(c, 0x0u);  // 00771241 push 0x00
    Push(c, 0x0u);  // 00771243 push 0x00
    CallAt(c, R32(0x922170u), 0x0077124B);  // 00771245 call [0x00922170]
    c.eax = R32(c.esp + 0x2Cu);  // 0077124B mov eax, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 0077124F add esp, 0x1C
    ua = c.eax;
    W32(c.esp + 0x170u, 0xFFFFFFFFu);  // 00771254 mov dword ptr [esp+0x170], 0xFFFFFFFF
    if (ua != 0) {  // 0077125F jz 0x0077126A
        Push(c, c.eax);  // 00771261 push eax
        CallAt(c, 0x002F5E10, 0x00771267);  // 00771262 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00771267 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x168u);  // 0077126A mov ecx, [esp+0x168]
    c.edi = Pop(c);  // 00771271 pop edi
    c.esi = Pop(c);  // 00771272 pop esi
    c.ebp = Pop(c);  // 00771273 pop ebp
    W32(c.fs_base, c.ecx);  // 00771274 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077127B pop ebx
    c.esp = c.esp + 0x164u;  // 0077127C add esp, 0x164
    return Ret(c);  // 00771282 ret
}

// BroLvl_buchholz_B527D7F6_IsDefined_BUCHHOLZ_AlliesKeyCheck_novistarget (007727CD): calls ScrField_B527D7F6_IsDefined_BUCHHOLZ, BroLvl_buchholz_AlliesKeyCheck, ScrField_script_accuracy_IsDefined, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, ScrField_script_accuracy, a tail jump to 0x772673, the script interface's Scr_RandomInt (3 times), a tail jump to 0x77273E, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, Vec3_SetScaled, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, the script interface's GScr_Vehicle_SetTurretTargetEnt, ScrField_Default_4D917BA7, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_AlliesKeyCheck, ScrField_Default_4D917BA7, the script interface's GScr_GetTime, Scr_Wait, Scr_HashName ("novistarget"), the script interface's Scr_QueueNotify, ScrField_Default_4D917BA7, BroLvl_buchholz_AlliesKeyCheck, the script interface's GScr_GetTime (2 times), BroLvl_buchholz_AlliesKeyCheck, Scr_Wait, BroLvl_buchholz_AlliesKeyCheck, BroLvl_buchholz_AlliesTeamOrigin, BroLvl_buchholz_TurretTagRandom, Scr_HashName ("turret_fire"), the script interface's Scr_QueueNotify, the script interface's GScr_GetTime (2 times), BroLvl_buchholz_AlliesKeyCheck, Scr_Wait, BroLvl_buchholz_AlliesKeyCheck, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's Scr_RandomInt, the script interface's GScr_GetTime (2 times), BroLvl_buchholz_AlliesKeyCheck, Scr_Wait, ScrField_B527D7F6_IsDefined_BUCHHOLZ, BroLvl_buchholz_AlliesKeyCheck, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, ScrField_B527D7F6_IsDefined_BUCHHOLZ, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrArray_RemoveValue, the script interface's Scr_QueueNotify, Scr_WaitFrames, Scr_Wait, a tail jump to 0x772497, the script interface's GScr_GetTime, the script interface's Scr_QueueNotify, the script interface's Scr_RandomInt, Scr_WaitFrames, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_buchholz_ArrayCopyLoopB, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, Scr_Free, the script interface's GScr_Vehicle_ClearTurretTarget, Scr_Wait, a tail jump to 0x772497 (notify hashes 0xB527D7F6, 0xFFFFFFFF, 0x3E4CCCCD, 0x3DCCCCCD, 0x3E99999A)
void BroLvl_buchholz_B527D7F6_IsDefined_BUCHHOLZ_AlliesKeyCheck_novistarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_007727CD;
loc_00772497:
    Push(c, c.ecx);  // 00772497 push ecx
    c.eax = c.esp;  // 00772498 mov eax, esp
    c.esi = c.esp + 0x23u;  // 0077249A lea esi, [esp+0x23]
    W32(c.eax, c.edi);  // 0077249E mov [eax], edi
    CallAt(c, 0x0076DC50, 0x007724A5);  // 007724A0 call 0x0076DC50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007724A5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007724A7 add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 007724AC jz 0x00772DC4
    Push(c, c.ecx);  // 007724B2 push ecx
    c.ecx = R32(0x922E84u);  // 007724B3 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 007724B9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007724BB mov [esp+0x14], esp
    Push(c, c.ecx);  // 007724BF push ecx
    W32(c.eax, c.ecx);  // 007724C0 mov [eax], ecx
    c.eax = c.esp;  // 007724C2 mov eax, esp
    c.edx = c.esp + 0x4Eu;  // 007724C4 lea edx, [esp+0x4E]
    W32(c.esp + 0x18u, c.esp);  // 007724C8 mov [esp+0x18], esp
    Push(c, c.edx);  // 007724CC push edx
    W32(c.eax, c.edi);  // 007724CD mov [eax], edi
    CallAt(c, 0x0076F310, 0x007724D4);  // 007724CF call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007724D4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 007724D6 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 007724DB jz 0x00772DC4
    Push(c, c.ecx);  // 007724E1 push ecx
    c.eax = c.esp;  // 007724E2 mov eax, esp
    W32(c.eax, c.edi);  // 007724E4 mov [eax], edi
    c.eax = c.esp + 0x3Au;  // 007724E6 lea eax, [esp+0x3A]
    W32(c.esp + 0x14u, c.esp);  // 007724EA mov [esp+0x14], esp
    Push(c, c.eax);  // 007724EE push eax
    CallAt(c, 0x001927C0, 0x007724F4);  // 007724EF call 0x001927C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007724F4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 007724F6 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772715;  // 007724FB jz 0x00772715
    Push(c, c.edi);  // 00772501 push edi
    CallAt(c, 0x0011DB20, 0x00772507);  // 00772502 call 0x0011DB20
    c.esi = c.eax;  // 00772507 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00772509 add esp, 0x04
    if (c.esi == c.ebx) {  // 0077250E jnz 0x00772515
        c.esi = 0x922E94u;  // 00772510 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 00772515 push 0xB527D7F6
    c.ecx = c.esi;  // 0077251A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00772521);  // 0077251C call 0x0011DB70
    if (c.eax == c.ebx) {  // 00772523 jnz 0x00772560
        W32(c.esp + 0xC0u, c.ebx);  // 00772525 mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 0077252C mov [esp+0xC4], ebx
        W32(c.esp + 0xC8u, c.ebx);  // 00772533 mov [esp+0xC8], ebx
        c.ecx = c.esp + 0xC0u;  // 0077253A lea ecx, [esp+0xC0]
        Push(c, c.ecx);  // 00772541 push ecx
        Push(c, 0xB527D7F6u);  // 00772542 push 0xB527D7F6
        c.ecx = c.esi;  // 00772547 mov ecx, esi
        W32(c.esp + 0x12Cu, c.ebx);  // 00772549 mov [esp+0x12C], ebx
        CallAt(c, 0x0045CC80, 0x00772555);  // 00772550 call 0x0045CC80
        W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 00772555 mov dword ptr [esp+0x124], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 00772560 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00772565 jnbe 0x00772572
        Push(c, 0x4u);  // 00772567 push 0x04
        Push(c, 0x1u);  // 00772569 push 0x01
        c.ecx = c.esi;  // 0077256B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00772572);  // 0077256D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00772572 mov esi, [esi]
    c.edx = R32(c.esi);  // 00772574 mov edx, [esi]
    Push(c, c.edx);  // 00772576 push edx
    c.eax = c.esp + 0xFCu;  // 00772577 lea eax, [esp+0xFC]
    Push(c, c.eax);  // 0077257E push eax
    CallAt(c, R32(0x922B20u), 0x00772585);  // 0077257F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00772585 mov ecx, [eax]
    W32(c.esp + 0x8Cu, c.ecx);  // 00772587 mov [esp+0x8C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077258E mov edx, [eax+0x04]
    W32(c.esp + 0x90u, c.edx);  // 00772591 mov [esp+0x90], edx
    c.eax = R32(c.eax + 0x8u);  // 00772598 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x10Cu;  // 0077259B lea ecx, [esp+0x10C]
    Push(c, c.edi);  // 007725A2 push edi
    Push(c, c.ecx);  // 007725A3 push ecx
    W32(c.esp + 0x9Cu, c.eax);  // 007725A4 mov [esp+0x9C], eax
    CallAt(c, R32(0x922B20u), 0x007725B1);  // 007725AB call [0x00922B20]
    c.edx = R32(c.eax);  // 007725B1 mov edx, [eax]
    W32(c.esp + 0xC4u, c.edx);  // 007725B3 mov [esp+0xC4], edx
    c.ecx = R32(c.eax + 0x4u);  // 007725BA mov ecx, [eax+0x04]
    W32(c.esp + 0xC8u, c.ecx);  // 007725BD mov [esp+0xC8], ecx
    c.edx = R32(c.eax + 0x8u);  // 007725C4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 007725C7 lea eax, [esp+0x94]
    Push(c, c.eax);  // 007725CE push eax
    c.ecx = c.esp + 0xC8u;  // 007725CF lea ecx, [esp+0xC8]
    Push(c, c.ecx);  // 007725D6 push ecx
    W32(c.esp + 0xD4u, c.edx);  // 007725D7 mov [esp+0xD4], edx
    CallAt(c, R32(0x922268u), 0x007725E4);  // 007725DE call [0x00922268]
    c.esp = c.esp + 0x14u;  // 007725E4 add esp, 0x14
    c.eax = c.esp;  // 007725E7 mov eax, esp
    FstpF(c, c.esp + 0x68u);  // 007725E9 fstp [esp+0x68]
    W32(c.esp + 0x14u, c.esp);  // 007725ED mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 007725F1 mov [eax], edi
    CallAt(c, 0x00192770, 0x007725F8);  // 007725F3 call 0x00192770
    c.edx = R32(c.eax);  // 007725F8 mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 007725FA movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7FEC48u));  // 00772600 mulss xmm0, [0x007FEC48]
    W32(c.esp + 0x14u, c.edx);  // 00772608 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0077260C movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00772612 mulss xmm1, xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 00772616 movss [esp+0x78], xmm1
    c.eax = R32(c.esp + 0x78u);  // 0077261C mov eax, [esp+0x78]
    W32(c.esp + 0x14u, c.eax);  // 00772620 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00772624 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F008u));  // 0077262A mulss xmm0, [0x0083F008]
    W32(c.esp + 0x14u, c.eax);  // 00772632 mov [esp+0x14], eax
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00772636 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 0077263C mulss xmm1, [0x0083ED2C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00772644 movss [esp+0x50], xmm0
    c.eax = R32(c.esp + 0x50u);  // 0077264A mov eax, [esp+0x50]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0077264E movss [esp+0x54], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 00772654 movss xmm1, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 0077265C add esp, 0x04
    W32(c.esp + 0x10u, c.eax);  // 0077265F mov [esp+0x10], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 00772668 jbe 0x00772671
        c.eax = 0x1u;  // 0077266A mov eax, 0x01
        goto loc_00772673;  // 0077266F jmp 0x00772673
    }
    c.eax = 0u;  // 00772671 xor eax, eax
loc_00772673:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00772673 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(0x83EAFCu)));  // 0077267E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00772682 jnp 0x00772687
        c.xmm[0] = c.xmm[1];  // 00772684 movaps xmm0, xmm1
    }
    c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00772687 cvttss2si esi, xmm0
    Push(c, c.esi);  // 0077268B push esi
    CallAt(c, R32(0x92222Cu), 0x00772692);  // 0077268C call [0x0092222C]
    c.ebp = R32(c.esp + 0x54u);  // 00772692 mov ebp, [esp+0x54]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772696 cvtsi2ss xmm0, eax
    W32(c.esp + 0x14u, c.ebp);  // 0077269A mov [esp+0x14], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0077269E addss xmm0, [esp+0x14]
    Push(c, c.esi);  // 007726A4 push esi
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007726A5 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x92222Cu), 0x007726B1);  // 007726AB call [0x0092222C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007726B1 cvtsi2ss xmm0, eax
    W32(c.esp + 0x18u, c.ebp);  // 007726B5 mov [esp+0x18], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 007726B9 addss xmm0, [esp+0x18]
    Push(c, c.esi);  // 007726BF push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007726C0 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92222Cu), 0x007726CC);  // 007726C6 call [0x0092222C]
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 007726CC movss xmm1, dword ptr [esp+0x60]
    W32(c.esp + 0x1Cu, c.ebp);  // 007726D2 mov [esp+0x1C], ebp
    c.ebp = R32(c.esp + 0x54u);  // 007726D6 mov ebp, [esp+0x54]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007726DA cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 007726DE addss xmm0, [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 007726E4 addss xmm0, [0x007E5BF0]
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 007726EC movss [esp+0x64], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 007726F2 movss xmm1, dword ptr [esp+0x38]
    c.ecx = R32(c.esp + 0x64u);  // 007726F8 mov ecx, [esp+0x64]
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 007726FC movss [esp+0x68], xmm1
    c.edx = R32(c.esp + 0x68u);  // 00772702 mov edx, [esp+0x68]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00772706 movss [esp+0x6C], xmm0
    c.eax = R32(c.esp + 0x6Cu);  // 0077270C mov eax, [esp+0x6C]
    c.esp = c.esp + 0xCu;  // 00772710 add esp, 0x0C
    goto loc_0077273E;  // 00772713 jmp 0x0077273E
loc_00772715:
    c.xmm[0] = X86Xmm{};  // 00772715 xorps xmm0, xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00772718 movss [esp+0x68], xmm0
    c.ecx = R32(c.esp + 0x68u);  // 0077271E mov ecx, [esp+0x68]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00772722 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 00772728 movss xmm0, dword ptr [0x007E5BF0]
    c.edx = R32(c.esp + 0x6Cu);  // 00772730 mov edx, [esp+0x6C]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00772734 movss [esp+0x70], xmm0
    c.eax = R32(c.esp + 0x70u);  // 0077273A mov eax, [esp+0x70]
loc_0077273E:
    W32(c.esp + 0x20u, c.ecx);  // 0077273E mov [esp+0x20], ecx
    c.ecx = R32(0x922078u);  // 00772742 mov ecx, [0x00922078]
    W32(c.esp + 0x24u, c.edx);  // 00772748 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 0077274C mov [esp+0x28], eax
    c.edx = R32(c.ecx + 0x6ECu);  // 00772750 mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 00772756 push edx
    CallAt(c, R32(0x922214u), 0x0077275D);  // 00772757 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0077275D add esp, 0x04
    if (c.eax == 0) goto loc_007728B5;  // 00772762 jz 0x007728B5
    Push(c, c.edi);  // 00772768 push edi
    CallAt(c, 0x0011DB20, 0x0077276E);  // 00772769 call 0x0011DB20
    c.esi = c.eax;  // 0077276E mov esi, eax
    c.esp = c.esp + 0x4u;  // 00772770 add esp, 0x04
    if (c.esi == c.ebx) {  // 00772775 jnz 0x0077277C
        c.esi = 0x922E94u;  // 00772777 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 0077277C push 0xB527D7F6
    c.ecx = c.esi;  // 00772781 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00772788);  // 00772783 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_007727D0;  // 0077278A jnz 0x007727D0
    W32(c.esp + 0x9Cu, c.ebx);  // 0077278C mov [esp+0x9C], ebx
    W32(c.esp + 0xA0u, c.ebx);  // 00772793 mov [esp+0xA0], ebx
    W32(c.esp + 0xA4u, c.ebx);  // 0077279A mov [esp+0xA4], ebx
    c.eax = c.esp + 0x9Cu;  // 007727A1 lea eax, [esp+0x9C]
    Push(c, c.eax);  // 007727A8 push eax
    Push(c, 0xB527D7F6u);  // 007727A9 push 0xB527D7F6
    c.ecx = c.esi;  // 007727AE mov ecx, esi
    W32(c.esp + 0x12Cu, 0x1u);  // 007727B0 mov dword ptr [esp+0x12C], 0x01
    CallAt(c, 0x0045CC80, 0x007727C0);  // 007727BB call 0x0045CC80
    W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 007727C0 mov dword ptr [esp+0x124], 0xFFFFFFFF
    goto loc_007727D0;  // 007727CB jmp 0x007727D0
loc_007727CD:
    c.ecx = c.ecx;  // 007727CD lea ecx, [ecx]
loc_007727D0:
    c.esi = R32(c.eax);  // 007727D0 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 007727D5 jnbe 0x007727E2
        Push(c, 0x4u);  // 007727D7 push 0x04
        Push(c, 0x1u);  // 007727D9 push 0x01
        c.ecx = c.esi;  // 007727DB mov ecx, esi
        CallAt(c, 0x00015A90, 0x007727E2);  // 007727DD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 007727E2 mov esi, [esi]
    c.eax = R32(0x922078u);  // 007727E4 mov eax, [0x00922078]
    c.esi = R32(c.esi);  // 007727E9 mov esi, [esi]
    if (c.esi != R32(c.eax + 0x6ECu)) goto loc_007728B5;  // 007727F1 jnz 0x007728B5
    c.eax = R32(c.eax + 0x928u);  // 007727F7 mov eax, [eax+0x928]
    if (c.eax == R32(0x922EC0u)) goto loc_007728B5;  // 00772803 jz 0x007728B5
    LoadSS(c, 0, R32(0x83EB24u));  // 00772809 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 00772811 push ecx
    c.eax = c.esp;  // 00772812 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00772814 movss [eax], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00772818 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 0077281C mov eax, [esp+0x28]
    W32(c.esp + 0x14u, c.esp);  // 00772820 mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 00772824 sub esp, 0x0C
    c.ecx = c.esp;  // 00772827 mov ecx, esp
    W32(c.ecx, c.edx);  // 00772829 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 0077282B mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 0077282F mov [ecx+0x04], eax
    c.eax = c.esp + 0x120u;  // 00772832 lea eax, [esp+0x120]
    Push(c, c.eax);  // 00772839 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0077283A mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x00772842);  // 0077283D call 0x00182090
    c.ecx = R32(c.eax);  // 00772842 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00772844 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00772848 mov edx, [eax+0x04]
    c.ecx = R32(0x922078u);  // 0077284B mov ecx, [0x00922078]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 00772851 movss xmm2, dword ptr [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 00772857 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0077285B mov eax, [eax+0x08]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0077285E movss xmm1, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 00772864 mov [esp+0x3C], eax
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x928u)));  // 00772868 cvtsi2ss xmm0, [ecx+0x928]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 00772870 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 00772876 movss [esp+0x8C], xmm2
    c.edx = R32(c.esp + 0x8Cu);  // 0077287F mov edx, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 00772886 movss [esp+0x90], xmm1
    c.eax = R32(c.esp + 0x90u);  // 0077288F mov eax, [esp+0x90]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00772896 movss [esp+0x94], xmm0
    c.ecx = R32(c.esp + 0x94u);  // 0077289F mov ecx, [esp+0x94]
    c.esp = c.esp + 0x14u;  // 007728A6 add esp, 0x14
    W32(c.esp + 0x20u, c.edx);  // 007728A9 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 007728AD mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 007728B1 mov [esp+0x28], ecx
loc_007728B5:
    Push(c, c.edi);  // 007728B5 push edi
    CallAt(c, 0x0011DB20, 0x007728BB);  // 007728B6 call 0x0011DB20
    c.esi = c.eax;  // 007728BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 007728BD add esp, 0x04
    if (c.esi == c.ebx) {  // 007728C2 jnz 0x007728C9
        c.esi = 0x922E94u;  // 007728C4 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 007728C9 push 0xB527D7F6
    c.ecx = c.esi;  // 007728CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007728D5);  // 007728D0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 007728D7 jnz 0x00772918
        W32(c.esp + 0xA8u, c.ebx);  // 007728D9 mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 007728E0 mov [esp+0xAC], ebx
        W32(c.esp + 0xB0u, c.ebx);  // 007728E7 mov [esp+0xB0], ebx
        c.edx = c.esp + 0xA8u;  // 007728EE lea edx, [esp+0xA8]
        Push(c, c.edx);  // 007728F5 push edx
        Push(c, 0xB527D7F6u);  // 007728F6 push 0xB527D7F6
        c.ecx = c.esi;  // 007728FB mov ecx, esi
        W32(c.esp + 0x12Cu, 0x2u);  // 007728FD mov dword ptr [esp+0x12C], 0x02
        CallAt(c, 0x0045CC80, 0x0077290D);  // 00772908 call 0x0045CC80
        W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 0077290D mov dword ptr [esp+0x124], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 00772918 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 0077291D jnbe 0x0077292A
        Push(c, 0x4u);  // 0077291F push 0x04
        Push(c, 0x1u);  // 00772921 push 0x01
        c.ecx = c.esi;  // 00772923 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0077292A);  // 00772925 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0077292A mov esi, [esi]
    c.eax = R32(c.esi);  // 0077292C mov eax, [esi]
    c.ecx = c.esp + 0x20u;  // 0077292E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00772932 push ecx
    Push(c, c.eax);  // 00772933 push eax
    Push(c, c.edi);  // 00772934 push edi
    CallAt(c, R32(0x9228CCu), 0x0077293B);  // 00772935 call [0x009228CC]
    c.esp = c.esp + 0x8u;  // 0077293B add esp, 0x08
    c.eax = c.esp;  // 0077293E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00772940 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 00772944 mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x0077294B);  // 00772946 call 0x0012DAB0
    Push(c, 0xCu);  // 0077294B push 0x0C
    W32(c.eax, c.ebx);  // 0077294D mov [eax], ebx
    CallAt(c, R32(0x922928u), 0x00772955);  // 0077294F call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00772955 add esp, 0x08
    if (c.eax != c.ebx) {  // 0077295A jz 0x0077296E
        W32(c.eax, 0x7F5BA0u);  // 0077295C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x772350u);  // 00772962 mov dword ptr [eax+0x04], 0x772350
        W32(c.eax + 0x8u, c.edi);  // 00772969 mov [eax+0x08], edi
        goto loc_00772970;  // 0077296C jmp 0x00772970
    }
    c.eax = 0u;  // 0077296E xor eax, eax
loc_00772970:
    Push(c, c.ebx);  // 00772970 push ebx
    Push(c, c.eax);  // 00772971 push eax
    Push(c, c.edi);  // 00772972 push edi
    Push(c, c.ebx);  // 00772973 push ebx
    Push(c, c.ebx);  // 00772974 push ebx
    Push(c, c.ebx);  // 00772975 push ebx
    CallAt(c, R32(0x92216Cu), 0x0077297C);  // 00772976 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077297C add esp, 0x18
loc_00772980:
    c.edx = R32(0x922E84u);  // 00772980 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 00772986 push ecx
    c.eax = c.esp;  // 00772987 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00772989 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0077298D push ecx
    W32(c.eax, c.edx);  // 0077298E mov [eax], edx
    c.eax = c.esp;  // 00772990 mov eax, esp
    W32(c.eax, c.edi);  // 00772992 mov [eax], edi
    c.eax = c.esp + 0x4Bu;  // 00772994 lea eax, [esp+0x4B]
    W32(c.esp + 0x18u, c.esp);  // 00772998 mov [esp+0x18], esp
    Push(c, c.eax);  // 0077299C push eax
    CallAt(c, 0x0076F310, 0x007729A2);  // 0077299D call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007729A2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 007729A4 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_007729EA;  // 007729A9 jz 0x007729EA
    Push(c, c.ecx);  // 007729AB push ecx
    c.eax = c.esp;  // 007729AC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007729AE mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 007729B2 mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x007729B9);  // 007729B4 call 0x0012DAB0
    c.ecx = R32(c.eax);  // 007729B9 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007729BB add esp, 0x04
    if (c.ecx != c.ebx) goto loc_007729EA;  // 007729C0 jnz 0x007729EA
    c.esi = c.ebp + 0x2710u;  // 007729C2 lea esi, [ebp+0x2710]
    CallAt(c, R32(0x9223C4u), 0x007729CE);  // 007729C8 call [0x009223C4]
    c.ecx = 0u;  // 007729CE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 007729D2 setl cl
    c.eax = c.ecx;  // 007729D5 mov eax, ecx
    if (c.eax == c.ebx) goto loc_007729EA;  // 007729D9 jz 0x007729EA
    Push(c, 0x3E4CCCCDu);  // 007729DB push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x007729E5);  // 007729E0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007729E5 add esp, 0x04
    goto loc_00772980;  // 007729E8 jmp 0x00772980
loc_007729EA:
    c.edx = c.esp + 0xE8u;  // 007729EA lea edx, [esp+0xE8]
    Push(c, 0x7FCEC8u);  // 007729F1 push 0x7FCEC8
    Push(c, c.edx);  // 007729F6 push edx
    CallAt(c, 0x0011D890, 0x007729FC);  // 007729F7 call 0x0011D890
    c.eax = R32(c.eax);  // 007729FC mov eax, [eax]
    Push(c, c.eax);  // 007729FE push eax
    Push(c, c.edi);  // 007729FF push edi
    CallAt(c, R32(0x9221A4u), 0x00772A06);  // 00772A00 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 00772A06 add esp, 0x0C
    c.eax = c.esp;  // 00772A09 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00772A0B mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 00772A0F mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x00772A16);  // 00772A11 call 0x0012DAB0
    W32(c.eax, c.ebx);  // 00772A16 mov [eax], ebx
    c.ecx = R32(0x922E84u);  // 00772A18 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00772A1E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00772A20 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00772A24 push ecx
    W32(c.eax, c.ecx);  // 00772A25 mov [eax], ecx
    c.eax = c.esp;  // 00772A27 mov eax, esp
    c.edx = c.esp + 0x4Du;  // 00772A29 lea edx, [esp+0x4D]
    W32(c.esp + 0x18u, c.esp);  // 00772A2D mov [esp+0x18], esp
    Push(c, c.edx);  // 00772A31 push edx
    W32(c.eax, c.edi);  // 00772A32 mov [eax], edi
    CallAt(c, 0x0076F310, 0x00772A39);  // 00772A34 call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772A39 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772A3B add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 00772A40 jz 0x00772DC4
    c.eax = R32(0x922078u);  // 00772A46 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x77Cu);  // 00772A4B mov eax, [eax+0x77C]
    if (c.eax == R32(0x922EC0u)) goto loc_00772AFA;  // 00772A57 jz 0x00772AFA
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E8u));  // 00772A5D imul eax, eax, 0x3E8
    c.esi = c.eax;  // 00772A63 mov esi, eax
    CallAt(c, R32(0x9223C4u), 0x00772A6B);  // 00772A65 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 00772A6B mov ecx, [0x00922EC0]
    c.eax = c.eax + c.esi;  // 00772A71 add eax, esi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772A75 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 00772A79 jnz 0x00772A83
        LoadSS(c, 0, R32(0x922EACu));  // 00772A7B movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00772A83 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00772A89 mov ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.ecx);  // 00772A8D mov [esp+0x10], ecx
loc_00772A91:
    CallAt(c, R32(0x9223C4u), 0x00772A97);  // 00772A91 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00772A97 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772A9D cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00772AA4 jbe 0x00772AAD
        c.eax = 0x1u;  // 00772AA6 mov eax, 0x01
        goto loc_00772AAF;  // 00772AAB jmp 0x00772AAF
    }
    c.eax = 0u;  // 00772AAD xor eax, eax
loc_00772AAF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772AAF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00772ABA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00772AFA;  // 00772ABE jnp 0x00772AFA
    c.edx = R32(0x922E84u);  // 00772AC0 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 00772AC6 push ecx
    c.eax = c.esp;  // 00772AC7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00772AC9 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772ACD push ecx
    W32(c.eax, c.edx);  // 00772ACE mov [eax], edx
    c.eax = c.esp;  // 00772AD0 mov eax, esp
    W32(c.eax, c.edi);  // 00772AD2 mov [eax], edi
    c.eax = c.esp + 0x4Fu;  // 00772AD4 lea eax, [esp+0x4F]
    W32(c.esp + 0x1Cu, c.esp);  // 00772AD8 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00772ADC push eax
    CallAt(c, 0x0076F310, 0x00772AE2);  // 00772ADD call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772AE2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772AE4 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772AFA;  // 00772AE9 jz 0x00772AFA
    Push(c, 0x3DCCCCCDu);  // 00772AEB push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00772AF5);  // 00772AF0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00772AF5 add esp, 0x04
    goto loc_00772A91;  // 00772AF8 jmp 0x00772A91
loc_00772AFA:
    Push(c, c.ecx);  // 00772AFA push ecx
    c.ecx = R32(0x922E84u);  // 00772AFB mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00772B01 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00772B03 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772B07 push ecx
    W32(c.eax, c.ecx);  // 00772B08 mov [eax], ecx
    c.eax = c.esp;  // 00772B0A mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 00772B0C lea edx, [esp+0x4C]
    W32(c.esp + 0x1Cu, c.esp);  // 00772B10 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00772B14 push edx
    W32(c.eax, c.edi);  // 00772B15 mov [eax], edi
    CallAt(c, 0x0076F310, 0x00772B1C);  // 00772B17 call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772B1C mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772B1E add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 00772B23 jz 0x00772DC4
    Push(c, c.ecx);  // 00772B29 push ecx
    c.eax = c.esp;  // 00772B2A mov eax, esp
    W32(c.eax, c.edi);  // 00772B2C mov [eax], edi
    c.eax = c.esp + 0x39u;  // 00772B2E lea eax, [esp+0x39]
    W32(c.esp + 0x18u, c.esp);  // 00772B32 mov [esp+0x18], esp
    Push(c, c.eax);  // 00772B36 push eax
    CallAt(c, 0x0076F640, 0x00772B3C);  // 00772B37 call 0x0076F640
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772B3C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00772B3E add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00772DC4;  // 00772B43 jnz 0x00772DC4
    Push(c, c.ecx);  // 00772B49 push ecx
    c.eax = c.esp;  // 00772B4A mov eax, esp
    c.ecx = c.esp + 0x46u;  // 00772B4C lea ecx, [esp+0x46]
    W32(c.esp + 0x18u, c.esp);  // 00772B50 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772B54 push ecx
    W32(c.eax, c.edi);  // 00772B55 mov [eax], edi
    CallAt(c, 0x0076F100, 0x00772B5C);  // 00772B57 call 0x0076F100
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772B5C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00772B5E add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 00772B63 jz 0x00772DC4
    c.edx = c.esp + 0xE4u;  // 00772B69 lea edx, [esp+0xE4]
    Push(c, 0x83AA04u);  // 00772B70 push 0x83AA04
    Push(c, c.edx);  // 00772B75 push edx
    CallAt(c, 0x0011D890, 0x00772B7B);  // 00772B76 call 0x0011D890
    c.eax = R32(c.eax);  // 00772B7B mov eax, [eax]
    Push(c, c.eax);  // 00772B7D push eax
    Push(c, c.edi);  // 00772B7E push edi
    CallAt(c, R32(0x9221A4u), 0x00772B85);  // 00772B7F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00772B85 add esp, 0x10
    CallAt(c, R32(0x9223C4u), 0x00772B8E);  // 00772B88 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 00772B8E mov ecx, [0x00922EC0]
    c.eax = c.eax + 0x3E8u;  // 00772B94 add eax, 0x3E8
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772B9B cvtsi2ss xmm0, eax
    if (ua == ub) {  // 00772B9F jnz 0x00772BA9
        LoadSS(c, 0, R32(0x922EACu));  // 00772BA1 movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00772BA9 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00772BAF mov eax, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00772BB3 mov [esp+0x10], eax
loc_00772BB7:
    CallAt(c, R32(0x9223C4u), 0x00772BBD);  // 00772BB7 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00772BBD movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772BC3 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00772BCA jbe 0x00772BD3
        c.eax = 0x1u;  // 00772BCC mov eax, 0x01
        goto loc_00772BD5;  // 00772BD1 jmp 0x00772BD5
    }
    c.eax = 0u;  // 00772BD3 xor eax, eax
loc_00772BD5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772BD5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00772BE0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00772C20;  // 00772BE4 jnp 0x00772C20
    Push(c, c.ecx);  // 00772BE6 push ecx
    c.ecx = R32(0x922E84u);  // 00772BE7 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00772BED mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00772BEF mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772BF3 push ecx
    W32(c.eax, c.ecx);  // 00772BF4 mov [eax], ecx
    c.eax = c.esp;  // 00772BF6 mov eax, esp
    c.edx = c.esp + 0x3Fu;  // 00772BF8 lea edx, [esp+0x3F]
    W32(c.esp + 0x1Cu, c.esp);  // 00772BFC mov [esp+0x1C], esp
    Push(c, c.edx);  // 00772C00 push edx
    W32(c.eax, c.edi);  // 00772C01 mov [eax], edi
    CallAt(c, 0x0076F310, 0x00772C08);  // 00772C03 call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772C08 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772C0A add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772C20;  // 00772C0F jz 0x00772C20
    Push(c, 0x3DCCCCCDu);  // 00772C11 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00772C1B);  // 00772C16 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00772C1B add esp, 0x04
    goto loc_00772BB7;  // 00772C1E jmp 0x00772BB7
loc_00772C20:
    Push(c, c.ecx);  // 00772C20 push ecx
    c.ecx = R32(0x922E84u);  // 00772C21 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00772C27 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00772C29 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772C2D push ecx
    W32(c.eax, c.ecx);  // 00772C2E mov [eax], ecx
    c.eax = c.esp;  // 00772C30 mov eax, esp
    c.edx = c.esp + 0x3Bu;  // 00772C32 lea edx, [esp+0x3B]
    W32(c.esp + 0x1Cu, c.esp);  // 00772C36 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00772C3A push edx
    W32(c.eax, c.edi);  // 00772C3B mov [eax], edi
    CallAt(c, 0x0076F310, 0x00772C42);  // 00772C3D call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772C42 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772C44 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DC4;  // 00772C49 jz 0x00772DC4
    c.xmm[0] = X86Xmm{};  // 00772C4F xorps xmm0, xmm0
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 00772C52 movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 00772C5B movss [esp+0xDC], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 00772C64 movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.edi);  // 00772C6C push edi
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 00772C6D movss [esp+0xE4], xmm0
    CallAt(c, 0x0011DB20, 0x00772C7B);  // 00772C76 call 0x0011DB20
    c.esi = c.eax;  // 00772C7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00772C7D add esp, 0x04
    if (c.esi == c.ebx) {  // 00772C82 jnz 0x00772C89
        c.esi = 0x922E94u;  // 00772C84 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 00772C89 push 0xB527D7F6
    c.ecx = c.esi;  // 00772C8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00772C95);  // 00772C90 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00772C97 jnz 0x00772CD8
        W32(c.esp + 0x90u, c.ebx);  // 00772C99 mov [esp+0x90], ebx
        W32(c.esp + 0x94u, c.ebx);  // 00772CA0 mov [esp+0x94], ebx
        W32(c.esp + 0x98u, c.ebx);  // 00772CA7 mov [esp+0x98], ebx
        c.eax = c.esp + 0x90u;  // 00772CAE lea eax, [esp+0x90]
        Push(c, c.eax);  // 00772CB5 push eax
        Push(c, 0xB527D7F6u);  // 00772CB6 push 0xB527D7F6
        c.ecx = c.esi;  // 00772CBB mov ecx, esi
        W32(c.esp + 0x12Cu, 0x3u);  // 00772CBD mov dword ptr [esp+0x12C], 0x03
        CallAt(c, 0x0045CC80, 0x00772CCD);  // 00772CC8 call 0x0045CC80
        W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 00772CCD mov dword ptr [esp+0x124], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 00772CD8 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00772CDD jnbe 0x00772CEA
        Push(c, 0x4u);  // 00772CDF push 0x04
        Push(c, 0x1u);  // 00772CE1 push 0x01
        c.ecx = c.esi;  // 00772CE3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00772CEA);  // 00772CE5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00772CEA mov esi, [esi]
    c.eax = R32(c.esi);  // 00772CEC mov eax, [esi]
    c.ecx = c.esp + 0xD8u;  // 00772CEE lea ecx, [esp+0xD8]
    Push(c, c.ecx);  // 00772CF5 push ecx
    Push(c, c.eax);  // 00772CF6 push eax
    Push(c, c.edi);  // 00772CF7 push edi
    CallAt(c, R32(0x9228CCu), 0x00772CFE);  // 00772CF8 call [0x009228CC]
    Push(c, 0x7D0u);  // 00772CFE push 0x7D0
    CallAt(c, R32(0x92222Cu), 0x00772D09);  // 00772D03 call [0x0092222C]
    c.esi = c.eax;  // 00772D09 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00772D0B add esp, 0x10
    c.esi = c.esi + 0x5DCu;  // 00772D0E add esi, 0x5DC
    CallAt(c, R32(0x9223C4u), 0x00772D1A);  // 00772D14 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 00772D1A mov ecx, [0x00922EC0]
    c.eax = c.eax + c.esi;  // 00772D20 add eax, esi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772D24 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 00772D28 jnz 0x00772D32
        LoadSS(c, 0, R32(0x922EACu));  // 00772D2A movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00772D32 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 00772D38 mov edx, [esp+0x18]
    W32(c.esp + 0x10u, c.edx);  // 00772D3C mov [esp+0x10], edx
loc_00772D40:
    CallAt(c, R32(0x9223C4u), 0x00772D46);  // 00772D40 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00772D46 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772D4C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00772D53 jbe 0x00772D5C
        c.eax = 0x1u;  // 00772D55 mov eax, 0x01
        goto loc_00772D5E;  // 00772D5A jmp 0x00772D5E
    }
    c.eax = 0u;  // 00772D5C xor eax, eax
loc_00772D5E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00772D5E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00772D69 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00772DA9;  // 00772D6D jnp 0x00772DA9
    Push(c, c.ecx);  // 00772D6F push ecx
    c.ecx = R32(0x922E84u);  // 00772D70 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00772D76 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00772D78 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00772D7C push ecx
    W32(c.eax, c.ecx);  // 00772D7D mov [eax], ecx
    c.eax = c.esp;  // 00772D7F mov eax, esp
    c.edx = c.esp + 0x47u;  // 00772D81 lea edx, [esp+0x47]
    W32(c.esp + 0x1Cu, c.esp);  // 00772D85 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00772D89 push edx
    W32(c.eax, c.edi);  // 00772D8A mov [eax], edi
    CallAt(c, 0x0076F310, 0x00772D91);  // 00772D8C call 0x0076F310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772D91 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00772D93 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00772DA9;  // 00772D98 jz 0x00772DA9
    Push(c, 0x3E99999Au);  // 00772D9A push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00772DA4);  // 00772D9F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00772DA4 add esp, 0x04
    goto loc_00772D40;  // 00772DA7 jmp 0x00772D40
loc_00772DA9:
    c.eax = R32(c.esp + 0x38u);  // 00772DA9 mov eax, [esp+0x38]
    c.eax = c.eax + 1u;  // 00772DAD inc eax
    c.ecx = 0u;  // 00772DAE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 00772DB3 setnle cl
    W32(c.esp + 0x38u, c.eax);  // 00772DB6 mov [esp+0x38], eax
    c.eax = c.ecx;  // 00772DBA mov eax, ecx
    if (c.eax == c.ebx) goto loc_00772497;  // 00772DBE jz 0x00772497
loc_00772DC4:
    Push(c, c.ecx);  // 00772DC4 push ecx
    c.eax = c.esp;  // 00772DC5 mov eax, esp
    c.esi = c.esp + 0x44u;  // 00772DC7 lea esi, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 00772DCB mov [esp+0x3C], ebx
    W32(c.esp + 0x18u, c.esp);  // 00772DCF mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00772DD3 mov [eax], edi
    CallAt(c, 0x0076DC50, 0x00772DDA);  // 00772DD5 call 0x0076DC50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772DDA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00772DDC add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00772DE1 jz 0x00772FDB
        c.edx = R32(0x922E84u);  // 00772DE7 mov edx, [0x00922E84]
        Push(c, c.ecx);  // 00772DED push ecx
        c.eax = c.esp;  // 00772DEE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00772DF0 mov [esp+0x18], esp
        Push(c, c.ecx);  // 00772DF4 push ecx
        W32(c.eax, c.edx);  // 00772DF5 mov [eax], edx
        c.eax = c.esp;  // 00772DF7 mov eax, esp
        W32(c.eax, c.edi);  // 00772DF9 mov [eax], edi
        c.eax = c.esp + 0x49u;  // 00772DFB lea eax, [esp+0x49]
        W32(c.esp + 0x1Cu, c.esp);  // 00772DFF mov [esp+0x1C], esp
        Push(c, c.eax);  // 00772E03 push eax
        CallAt(c, 0x0076F310, 0x00772E09);  // 00772E04 call 0x0076F310
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772E09 mov cl, byte ptr [eax]
        c.esp = c.esp + 0xCu;  // 00772E0B add esp, 0x0C
        if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 00772E10 jnz 0x00772F04
            Push(c, c.edi);  // 00772E16 push edi
            CallAt(c, 0x0011DB20, 0x00772E1C);  // 00772E17 call 0x0011DB20
            c.esi = c.eax;  // 00772E1C mov esi, eax
            c.esp = c.esp + 0x4u;  // 00772E1E add esp, 0x04
            if (c.esi == c.ebx) {  // 00772E23 jnz 0x00772E2A
                c.esi = 0x922E94u;  // 00772E25 mov esi, 0x922E94
            }
            Push(c, 0xB527D7F6u);  // 00772E2A push 0xB527D7F6
            c.ecx = c.esi;  // 00772E2F mov ecx, esi
            CallAt(c, 0x0011DB70, 0x00772E36);  // 00772E31 call 0x0011DB70
            if (c.eax == c.ebx) {  // 00772E38 jnz 0x00772E80
                W32(c.esp + 0xCCu, c.ebx);  // 00772E3A mov [esp+0xCC], ebx
                W32(c.esp + 0xD0u, c.ebx);  // 00772E41 mov [esp+0xD0], ebx
                W32(c.esp + 0xD4u, c.ebx);  // 00772E48 mov [esp+0xD4], ebx
                c.ecx = c.esp + 0xCCu;  // 00772E4F lea ecx, [esp+0xCC]
                Push(c, c.ecx);  // 00772E56 push ecx
                Push(c, 0xB527D7F6u);  // 00772E57 push 0xB527D7F6
                c.ecx = c.esi;  // 00772E5C mov ecx, esi
                W32(c.esp + 0x12Cu, 0x4u);  // 00772E5E mov dword ptr [esp+0x12C], 0x04
                CallAt(c, 0x0045CC80, 0x00772E6E);  // 00772E69 call 0x0045CC80
                W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 00772E6E mov dword ptr [esp+0x124], 0xFFFFFFFF
                c.esp = c.esp;  // 00772E79 lea esp, [esp]
            }
            c.esi = R32(c.eax);  // 00772E80 mov esi, [eax]
            if (R32(c.esi + 0x8u) <= c.ebx) {  // 00772E85 jnbe 0x00772E92
                Push(c, 0x4u);  // 00772E87 push 0x04
                Push(c, 0x1u);  // 00772E89 push 0x01
                c.ecx = c.esi;  // 00772E8B mov ecx, esi
                CallAt(c, 0x00015A90, 0x00772E92);  // 00772E8D call 0x00015A90
            }
            c.esi = R32(c.esi);  // 00772E92 mov esi, [esi]
            c.ebp = R32(c.esi);  // 00772E94 mov ebp, [esi]
            Push(c, c.ecx);  // 00772E96 push ecx
            c.eax = c.esp;  // 00772E97 mov eax, esp
            c.esi = c.esp + 0x38u;  // 00772E99 lea esi, [esp+0x38]
            W32(c.eax, c.edi);  // 00772E9D mov [eax], edi
            CallAt(c, 0x0076DC50, 0x00772EA4);  // 00772E9F call 0x0076DC50
            SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772EA4 mov cl, byte ptr [eax]
            c.esp = c.esp + 0x4u;  // 00772EA6 add esp, 0x04
            if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00772EAB jz 0x00772ED9
                Push(c, c.ecx);  // 00772EAD push ecx
                c.eax = c.esp;  // 00772EAE mov eax, esp
                Push(c, c.edi);  // 00772EB0 push edi
                W32(c.eax, c.ebp);  // 00772EB1 mov [eax], ebp
                CallAt(c, 0x0011DB20, 0x00772EB8);  // 00772EB3 call 0x0011DB20
                c.esp = c.esp + 0x4u;  // 00772EB8 add esp, 0x04
                if (c.eax == c.ebx) {  // 00772EBD jnz 0x00772EC4
                    c.eax = 0x922E94u;  // 00772EBF mov eax, 0x922E94
                }
                Push(c, 0xB527D7F6u);  // 00772EC4 push 0xB527D7F6
                c.ecx = c.eax;  // 00772EC9 mov ecx, eax
                CallAt(c, 0x0045CD50, 0x00772ED0);  // 00772ECB call 0x0045CD50
                Push(c, c.eax);  // 00772ED0 push eax
                CallAt(c, 0x0019BA60, 0x00772ED6);  // 00772ED1 call 0x0019BA60
                c.esp = c.esp + 0x8u;  // 00772ED6 add esp, 0x08
            }
            Push(c, 0xD76D0BDu);  // 00772ED9 push 0xD76D0BD
            Push(c, c.edi);  // 00772EDE push edi
            CallAt(c, R32(0x9221A4u), 0x00772EE5);  // 00772EDF call [0x009221A4]
            Push(c, c.ebx);  // 00772EE5 push ebx
            CallAt(c, 0x0011E540, 0x00772EEB);  // 00772EE6 call 0x0011E540
            c.ebp = R32(c.esp + 0x54u);  // 00772EEB mov ebp, [esp+0x54]
            c.esp = c.esp + 0xCu;  // 00772EEF add esp, 0x0C
            Push(c, 0x3E99999Au);  // 00772EF2 push 0x3E99999A
            CallAt(c, 0x0011E4F0, 0x00772EFC);  // 00772EF7 call 0x0011E4F0
            c.esp = c.esp + 0x4u;  // 00772EFC add esp, 0x04
            goto loc_00772497;  // 00772EFF jmp 0x00772497
        }
        c.esi = c.ebp + 0x2710u;  // 00772F04 lea esi, [ebp+0x2710]
        CallAt(c, R32(0x9223C4u), 0x00772F10);  // 00772F0A call [0x009223C4]
        c.edx = 0u;  // 00772F10 xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00772F14 setnle dl
        c.eax = c.edx;  // 00772F17 mov eax, edx
        if (c.eax == c.ebx) goto loc_00772FE5;  // 00772F1B jz 0x00772FE5
        Push(c, 0xD76D0BDu);  // 00772F21 push 0xD76D0BD
        Push(c, c.edi);  // 00772F26 push edi
        CallAt(c, R32(0x9221A4u), 0x00772F2D);  // 00772F27 call [0x009221A4]
        Push(c, 0x64u);  // 00772F2D push 0x64
        CallAt(c, R32(0x92222Cu), 0x00772F35);  // 00772F2F call [0x0092222C]
        c.esp = c.esp + 0xCu;  // 00772F35 add esp, 0x0C
        if (int32_t(c.eax) <= int32_t(0x4Bu)) goto loc_00772FE5;  // 00772F3B jle 0x00772FE5
        Push(c, c.ebx);  // 00772F41 push ebx
        CallAt(c, 0x0011E540, 0x00772F47);  // 00772F42 call 0x0011E540
        Push(c, c.edi);  // 00772F47 push edi
        CallAt(c, 0x0011DB20, 0x00772F4D);  // 00772F48 call 0x0011DB20
        c.esp = c.esp + 0x8u;  // 00772F4D add esp, 0x08
        if (c.eax == c.ebx) {  // 00772F52 jnz 0x00772F59
            c.eax = 0x922E94u;  // 00772F54 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 00772F59 push 0xB527D7F6
        c.ecx = c.eax;  // 00772F5E mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00772F65);  // 00772F60 call 0x0045CD50
        c.esp = c.esp - 0xCu;  // 00772F65 sub esp, 0x0C
        c.ecx = c.esp;  // 00772F68 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00772F6A mov [esp+0x20], esp
        Push(c, c.eax);  // 00772F6E push eax
        W32(c.ecx, c.ebx);  // 00772F6F mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 00772F71 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 00772F74 mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x00772F7C);  // 00772F77 call 0x0045C270
        c.eax = c.esp + 0xF8u;  // 00772F7C lea eax, [esp+0xF8]
        Push(c, c.eax);  // 00772F83 push eax
        CallAt(c, 0x0076D540, 0x00772F89);  // 00772F84 call 0x0076D540
        c.esp = c.esp + 0x10u;  // 00772F89 add esp, 0x10
        Push(c, c.eax);  // 00772F8C push eax
        Push(c, c.edi);  // 00772F8D push edi
        W32(c.esp + 0x12Cu, 0x5u);  // 00772F8E mov dword ptr [esp+0x12C], 0x05
        CallAt(c, 0x0011DB20, 0x00772F9E);  // 00772F99 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00772F9E add esp, 0x04
        if (c.eax == c.ebx) {  // 00772FA3 jnz 0x00772FAA
            c.eax = 0x922E94u;  // 00772FA5 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 00772FAA push 0xB527D7F6
        c.ecx = c.eax;  // 00772FAF mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00772FB6);  // 00772FB1 call 0x0045CD50
        c.ecx = c.eax;  // 00772FB6 mov ecx, eax
        CallAt(c, 0x0045C270, 0x00772FBD);  // 00772FB8 call 0x0045C270
        c.eax = R32(c.esp + 0xECu);  // 00772FBD mov eax, [esp+0xEC]
        ua = c.eax; ub = c.ebx;
        W32(c.esp + 0x124u, 0xFFFFFFFFu);  // 00772FC6 mov dword ptr [esp+0x124], 0xFFFFFFFF
        if (ua == ub) goto loc_00772FE5;  // 00772FD1 jz 0x00772FE5
        Push(c, c.eax);  // 00772FD3 push eax
        CallAt(c, 0x002F5E10, 0x00772FD9);  // 00772FD4 call 0x002F5E10
        goto loc_00772FE2;  // 00772FD9 jmp 0x00772FE2
    }
    Push(c, c.edi);  // 00772FDB push edi
    CallAt(c, R32(0x9228D0u), 0x00772FE2);  // 00772FDC call [0x009228D0]
loc_00772FE2:
    c.esp = c.esp + 0x4u;  // 00772FE2 add esp, 0x04
loc_00772FE5:
    Push(c, 0x3E99999Au);  // 00772FE5 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00772FEF);  // 00772FEA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00772FEF add esp, 0x04
    goto loc_00772497;  // 00772FF2 jmp 0x00772497
}

// BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_barnes202 (00781C60): calls BroLvl_buchholz_GetNodeByTargetname ("barnes202"), BroLvl_buchholz_SetSightFlagsAndFloat18, BroLvl_buchholz_SetSightFlagsLoop ("ev3_barn_chain2"), Scr_WaitTill, the script interface's Actor_SetAllowedStances, Scr_Wait, BroLvl_buchholz_HashString ("ev3_mg42_guy") (2 times), BroLvl_buchholz_SpawnPathFollowersCall_1 ("ev3_mg42_guy"), Scr_Free, BroLvl_buchholz_SpawnPathFollowersCall_1 ("ev3_group1"), Scr_Free, the script interface's GScr_PlaySoundWithNotify ("BUC_ADDL05_DEL_Sergeantf"), Scr_WaitTill, BroLvl_buchholz_StartThread_ent_i_f_i_i_BUCHHOLZ_WaitTill, BroLvl_buchholz_GetNodeByTargetname ("ev3_kickdoor"), BroLvl_buchholz_SetSightFlagsAndFloat18, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname ("soldier"), DynArray_Resize, BroLvl_buchholz_GetEntArrayFirst, PtrVector_Assign_PROLOGUE_45C270, Array_SetFlag1, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, PtrVector_Assign_PROLOGUE_45C270, Array_SetFlag0, Scr_StartThread_ent_arrent_str_i_f_f_b_BUCHHOLZ, Scr_WaitTillArgs, the script interface's GScr_PlaySound ("Door_Kick_wood"), the script interface's Ent_RotateYaw, the script interface's GScr_ConnectPaths, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname, Scr_Wait, BroLvl_buchholz_HashMapAssignString, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_SetObjectiveDone, HashMap_LowerBound_BUCHHOLZ ("active"), HashMap_InsertSigned_BUCHHOLZ, the script interface's GScr_ObjectiveAddLocalizedWithPosition, BroLvl_buchholz_GetEntArrayFirst ("active", "event3_flak1"), the script interface's ScrEnt_GetOrigin, HashMap_LowerBound_BUCHHOLZ, HashMap_InsertSigned_BUCHHOLZ, the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's Scr_SetObjectiveState ("current") (2 times), BroLvl_buchholz_RunOnLoop_780400, Scr_Free; sets to 1 the bytes +0x64, +0x64, +0x84, +0x64, +0x64, +0x64, +0x64, +0x64 of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Ev3FollowDelaney; in an SEH frame, its script strings released
void BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_barnes202(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00781C60 push 0xFFFFFFFF
    Push(c, 0x36916Du);  // 00781C62 push 0x36916D
    c.eax = R32(c.fs_base);  // 00781C67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00781C6D push eax
    W32(c.fs_base, c.esp);  // 00781C6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 00781C75 sub esp, 0x4C
    Push(c, c.ebx);  // 00781C78 push ebx
    Push(c, c.ebp);  // 00781C79 push ebp
    Push(c, c.esi);  // 00781C7A push esi
    Push(c, c.edi);  // 00781C7B push edi
    Push(c, c.ecx);  // 00781C7C push ecx
    c.ecx = c.esp;  // 00781C7D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00781C7F mov [esp+0x1C], esp
    Push(c, 0x821B54u);  // 00781C83 push 0x821B54
    CallAt(c, 0x0011EB50, 0x00781C8D);  // 00781C88 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00781C8D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00781C91 push eax
    CallAt(c, 0x00764EB0, 0x00781C97);  // 00781C92 call 0x00764EB0
    c.ecx = R32(c.eax);  // 00781C97 mov ecx, [eax]
    c.edx = R32(0x922078u);  // 00781C99 mov edx, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00781C9F add esp, 0x08
    Push(c, c.ecx);  // 00781CA2 push ecx
    Push(c, c.ecx);  // 00781CA3 push ecx
    c.ecx = R32(c.edx + 0x870u);  // 00781CA4 mov ecx, [edx+0x870]
    c.eax = c.esp;  // 00781CAA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00781CAC mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00781CB0 mov [eax], ecx
    CallAt(c, 0x00766BA0, 0x00781CB7);  // 00781CB2 call 0x00766BA0
    c.esp = c.esp + 0x4u;  // 00781CB7 add esp, 0x04
    c.ecx = c.esp;  // 00781CBA mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00781CBC mov [esp+0x1C], esp
    Push(c, 0x821B44u);  // 00781CC0 push 0x821B44
    CallAt(c, 0x0011EB50, 0x00781CCA);  // 00781CC5 call 0x0011EB50
    CallAt(c, 0x007669E0, 0x00781CCF);  // 00781CCA call 0x007669E0
    c.edx = R32(0x922078u);  // 00781CCF mov edx, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00781CD5 add esp, 0x04
    c.eax = 0x32304Cu;  // 00781CD8 mov eax, 0x32304C
    Push(c, c.eax);  // 00781CDD push eax
    Push(c, c.ecx);  // 00781CDE push ecx
    c.ecx = R32(c.edx + 0x870u);  // 00781CDF mov ecx, [edx+0x870]
    c.eax = c.esp;  // 00781CE5 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00781CE7 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00781CEB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00781CF2);  // 00781CED call 0x0011E570
    c.edx = R32(0x922078u);  // 00781CF2 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x870u);  // 00781CF8 mov eax, [edx+0x870]
    Push(c, 0x70B89A4u);  // 00781CFE push 0x70B89A4
    Push(c, 0x70B89A4u);  // 00781D03 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 00781D08 push 0x70B89A4
    Push(c, c.eax);  // 00781D0D push eax
    CallAt(c, R32(0x922710u), 0x00781D14);  // 00781D0E call [0x00922710]
    Push(c, 0x40000000u);  // 00781D14 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00781D1E);  // 00781D19 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00781D1E add esp, 0x1C
    Push(c, 0x76C0C0u);  // 00781D21 push 0x76C0C0
    c.eax = 0xF8736681u;  // 00781D26 mov eax, 0xF8736681
    Push(c, c.eax);  // 00781D2B push eax
    Push(c, c.ecx);  // 00781D2C push ecx
    c.ecx = c.esp;  // 00781D2D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00781D2F mov [esp+0x24], esp
    Push(c, 0x8216B8u);  // 00781D33 push 0x8216B8
    CallAt(c, 0x0011EB50, 0x00781D3D);  // 00781D38 call 0x0011EB50
    CallAt(c, 0x0077D1F0, 0x00781D42);  // 00781D3D call 0x0077D1F0
    c.esp = c.esp + 0xCu;  // 00781D42 add esp, 0x0C
    Push(c, 0x760F90u);  // 00781D45 push 0x760F90
    c.eax = 0xF909E6E7u;  // 00781D4A mov eax, 0xF909E6E7
    Push(c, c.eax);  // 00781D4F push eax
    Push(c, c.ecx);  // 00781D50 push ecx
    c.ecx = c.esp;  // 00781D51 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00781D53 mov [esp+0x24], esp
    Push(c, 0x8216B8u);  // 00781D57 push 0x8216B8
    CallAt(c, 0x0011EB50, 0x00781D61);  // 00781D5C call 0x0011EB50
    CallAt(c, 0x0077D1F0, 0x00781D66);  // 00781D61 call 0x0077D1F0
    c.esp = c.esp + 0x8u;  // 00781D66 add esp, 0x08
    W32(c.esp + 0x1Cu, c.esp);  // 00781D69 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00781D6D mov eax, esp
    Push(c, c.ecx);  // 00781D6F push ecx
    c.ecx = c.esp;  // 00781D70 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00781D72 mov [esp+0x20], esp
    Push(c, 0x8216B8u);  // 00781D76 push 0x8216B8
    W32(c.eax, 0x30u);  // 00781D7B mov dword ptr [eax], 0x30
    CallAt(c, 0x0011EB50, 0x00781D86);  // 00781D81 call 0x0011EB50
    c.eax = c.esp + 0x4Cu;  // 00781D86 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00781D8A push eax
    CallAt(c, 0x0077F700, 0x00781D90);  // 00781D8B call 0x0077F700
    c.eax = R32(c.esp + 0x50u);  // 00781D90 mov eax, [esp+0x50]
    c.esp = c.esp + 0xCu;  // 00781D94 add esp, 0x0C
    c.ebx = 0u;  // 00781D97 xor ebx, ebx
    if (c.eax != c.ebx) {  // 00781D9B jz 0x00781DA6
        Push(c, c.eax);  // 00781D9D push eax
        CallAt(c, 0x002F5E10, 0x00781DA3);  // 00781D9E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00781DA3 add esp, 0x04
    }
    Push(c, c.ecx);  // 00781DA6 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00781DA7 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00781DAB mov eax, esp
    Push(c, c.ecx);  // 00781DAD push ecx
    c.ecx = c.esp;  // 00781DAE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00781DB0 mov [esp+0x20], esp
    Push(c, 0x821908u);  // 00781DB4 push 0x821908
    W32(c.eax, 0x20u);  // 00781DB9 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x00781DC4);  // 00781DBF call 0x0011EB50
    c.ecx = c.esp + 0x4Cu;  // 00781DC4 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00781DC8 push ecx
    CallAt(c, 0x0077F700, 0x00781DCE);  // 00781DC9 call 0x0077F700
    c.eax = R32(c.esp + 0x50u);  // 00781DCE mov eax, [esp+0x50]
    c.esp = c.esp + 0xCu;  // 00781DD2 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00781DD7 jz 0x00781DE2
        Push(c, c.eax);  // 00781DD9 push eax
        CallAt(c, 0x002F5E10, 0x00781DDF);  // 00781DDA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00781DDF add esp, 0x04
    }
    Push(c, 0x821B28u);  // 00781DE2 push 0x821B28
    c.ecx = c.esp + 0x18u;  // 00781DE7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00781DF0);  // 00781DEB call 0x0011EB50
    c.edx = R32(0x922078u);  // 00781DF0 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x870u);  // 00781DF6 mov eax, [edx+0x870]
    Push(c, c.ebx);  // 00781DFC push ebx
    Push(c, 0xF7458E42u);  // 00781DFD push 0xF7458E42
    c.ecx = c.esp + 0x1Cu;  // 00781E02 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00781E06 push ecx
    Push(c, c.eax);  // 00781E07 push eax
    W32(c.esp + 0x74u, c.ebx);  // 00781E08 mov [esp+0x74], ebx
    CallAt(c, R32(0x92220Cu), 0x00781E12);  // 00781E0C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00781E12 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00781E15 lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 00781E19 mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00781E26);  // 00781E21 call 0x0011D640
    c.edx = R32(0x922078u);  // 00781E26 mov edx, [0x00922078]
    c.eax = 0xF7458E42u;  // 00781E2C mov eax, 0xF7458E42
    Push(c, c.eax);  // 00781E31 push eax
    Push(c, c.ecx);  // 00781E32 push ecx
    c.ecx = R32(c.edx + 0x870u);  // 00781E33 mov ecx, [edx+0x870]
    c.eax = c.esp;  // 00781E39 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00781E3B mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00781E3F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00781E46);  // 00781E41 call 0x0011E570
    LoadSS(c, 0, R32(0x83EBC0u));  // 00781E46 movss xmm0, dword ptr [0x0083EBC0]
    c.esp = c.esp + 0x4u;  // 00781E4E add esp, 0x04
    c.eax = c.esp;  // 00781E51 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00781E53 movss [eax], xmm0
    c.edx = R32(0x922078u);  // 00781E57 mov edx, [0x00922078]
    W32(c.esp + 0x1Cu, c.esp);  // 00781E5D mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00781E61 push ecx
    c.ecx = R32(c.edx + 0x870u);  // 00781E62 mov ecx, [edx+0x870]
    c.eax = c.esp;  // 00781E68 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00781E6A mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00781E6E mov [eax], ecx
    c.edx = R32(0x92208Cu);  // 00781E70 mov edx, [0x0092208C]
    Push(c, c.ecx);  // 00781E76 push ecx
    c.eax = c.esp;  // 00781E77 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00781E79 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00781E7D mov [eax], edx
    CallAt(c, 0x00765470, 0x00781E84);  // 00781E7F call 0x00765470
    c.esp = c.esp + 0x8u;  // 00781E84 add esp, 0x08
    c.ecx = c.esp;  // 00781E87 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00781E89 mov [esp+0x1C], esp
    Push(c, 0x821B18u);  // 00781E8D push 0x821B18
    CallAt(c, 0x0011EB50, 0x00781E97);  // 00781E92 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00781E97 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00781E9B push eax
    CallAt(c, 0x00764EB0, 0x00781EA1);  // 00781E9C call 0x00764EB0
    c.esi = R32(c.esp + 0x20u);  // 00781EA1 mov esi, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00781EA5 add esp, 0x08
    Push(c, c.esi);  // 00781EA8 push esi
    Push(c, c.ecx);  // 00781EA9 push ecx
    c.ecx = R32(0x922078u);  // 00781EAA mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 00781EB0 mov edx, [ecx+0x870]
    c.eax = c.esp;  // 00781EB6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00781EB8 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00781EBC mov [eax], edx
    CallAt(c, 0x00766BA0, 0x00781EC3);  // 00781EBE call 0x00766BA0
    c.esp = c.esp + 0x8u;  // 00781EC3 add esp, 0x08
    c.eax = 0x32304Cu;  // 00781EC6 mov eax, 0x32304C
    Push(c, c.eax);  // 00781ECB push eax
    Push(c, c.ecx);  // 00781ECC push ecx
    c.ecx = R32(0x922078u);  // 00781ECD mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 00781ED3 mov edx, [ecx+0x870]
    c.eax = c.esp;  // 00781ED9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00781EDB mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00781EDF mov [eax], edx
    CallAt(c, 0x0011E570, 0x00781EE6);  // 00781EE1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00781EE6 add esp, 0x08
    W32(c.esp + 0x38u, c.ebx);  // 00781EE9 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00781EED mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 00781EF1 mov [esp+0x40], ebx
    c.ecx = R32(0x922078u);  // 00781EF5 mov ecx, [0x00922078]
    c.eax = c.esp + 0x1Cu;  // 00781EFB lea eax, [esp+0x1C]
    W32(c.esp + 0x64u, 0x1u);  // 00781EFF mov dword ptr [esp+0x64], 0x01
    Push(c, c.eax);  // 00781F07 push eax
    c.ecx = c.ecx + 0x870u;  // 00781F08 add ecx, 0x870
    CallAt(c, 0x0011A170, 0x00781F13);  // 00781F0E call 0x0011A170
    c.ecx = R32(0x922078u);  // 00781F13 mov ecx, [0x00922078]
    Push(c, c.eax);  // 00781F19 push eax
    c.eax = R32(c.ecx + 0x870u);  // 00781F1A mov eax, [ecx+0x870]
    Push(c, c.eax);  // 00781F20 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 00781F21 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011DB20, 0x00781F2B);  // 00781F26 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00781F2B add esp, 0x04
    if (c.eax == c.ebx) {  // 00781F30 jnz 0x00781F37
        c.eax = 0x922E94u;  // 00781F32 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00781F37 push 0x555635D6
    c.ecx = c.eax;  // 00781F3C mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00781F43);  // 00781F3E call 0x00458DA0
    c.ecx = c.eax;  // 00781F43 mov ecx, eax
    CallAt(c, 0x0011D600, 0x00781F4A);  // 00781F45 call 0x0011D600
    c.ecx = c.esp + 0x1Cu;  // 00781F4A lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00781F4E mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x00781F58);  // 00781F53 call 0x0011D640
    Push(c, 0x7FA40Cu);  // 00781F58 push 0x7FA40C
    c.ecx = c.esp + 0x18u;  // 00781F5D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00781F66);  // 00781F61 call 0x0011EB50
    c.edi = R32(0x922078u);  // 00781F66 mov edi, [0x00922078]
    Push(c, c.ecx);  // 00781F6C push ecx
    c.edx = c.esp + 0x18u;  // 00781F6D lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00781F71 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00781F73 mov [esp+0x20], esp
    Push(c, c.edx);  // 00781F77 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 00781F78 mov byte ptr [esp+0x6C], 0x03
    c.edi = c.edi + 0x870u;  // 00781F7D add edi, 0x870
    CallAt(c, 0x0011D5E0, 0x00781F88);  // 00781F83 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00781F88 mov eax, [edi]
    Push(c, c.eax);  // 00781F8A push eax
    CallAt(c, R32(0x922C44u), 0x00781F91);  // 00781F8B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00781F91 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00781F94 lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00781F98 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x00781FA2);  // 00781F9D call 0x0011D640
    Push(c, 0x4u);  // 00781FA2 push 0x04
    Push(c, 0x1u);  // 00781FA4 push 0x01
    c.ecx = c.esp + 0x40u;  // 00781FA6 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00781FAF);  // 00781FAA call 0x00015A90
    c.ecx = R32(0x922078u);  // 00781FAF mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 00781FB5 mov edx, [ecx+0x870]
    c.eax = R32(c.esp + 0x38u);  // 00781FBB mov eax, [esp+0x38]
    Push(c, c.ecx);  // 00781FBF push ecx
    c.ecx = c.esp;  // 00781FC0 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00781FC2 mov [esp+0x20], esp
    Push(c, 0x8209C4u);  // 00781FC6 push 0x8209C4
    W32(c.eax, c.edx);  // 00781FCB mov [eax], edx
    CallAt(c, 0x0011EB50, 0x00781FD2);  // 00781FCD call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00781FD2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00781FD6 push ecx
    CallAt(c, 0x00764E40, 0x00781FDC);  // 00781FD7 call 0x00764E40
    Push(c, c.ecx);  // 00781FDC push ecx
    c.ecx = c.esp;  // 00781FDD mov ecx, esp
    c.edx = c.esp + 0x44u;  // 00781FDF lea edx, [esp+0x44]
    W32(c.esp + 0x28u, c.esp);  // 00781FE3 mov [esp+0x28], esp
    Push(c, c.edx);  // 00781FE7 push edx
    W32(c.ecx, c.ebx);  // 00781FE8 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00781FEA mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00781FED mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00781FF5);  // 00781FF0 call 0x0045C270
    CallAt(c, 0x00135590, 0x00781FFA);  // 00781FF5 call 0x00135590
    c.eax = R32(0x922078u);  // 00781FFA mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 00781FFF add esp, 0x0C
    if (c.eax != c.ebx) {  // 00782004 jz 0x0078200B
        c.edi = c.eax + 0x4u;  // 00782006 lea edi, [eax+0x04]
        goto loc_0078200D;  // 00782009 jmp 0x0078200D
    }
    c.edi = 0u;  // 0078200B xor edi, edi
loc_0078200D:
    Push(c, c.ecx);  // 0078200D push ecx
    c.ecx = R32(0x922E84u);  // 0078200E mov ecx, [0x00922E84]
    W32(c.esp + 0x20u, c.esp);  // 00782014 mov [esp+0x20], esp
    c.eax = c.esp;  // 00782018 mov eax, esp
    Push(c, c.esi);  // 0078201A push esi
    Push(c, c.ecx);  // 0078201B push ecx
    W32(c.eax, c.ecx);  // 0078201C mov [eax], ecx
    c.ecx = c.esp;  // 0078201E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00782020 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 00782024 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0078202E);  // 00782029 call 0x0011D5E0
    c.eax = 0x13C3D9C2u;  // 0078202E mov eax, 0x13C3D9C2
    Push(c, c.eax);  // 00782033 push eax
    c.esp = c.esp - 0xCu;  // 00782034 sub esp, 0x0C
    c.ecx = c.esp;  // 00782037 mov ecx, esp
    c.edx = c.esp + 0x54u;  // 00782039 lea edx, [esp+0x54]
    W32(c.esp + 0x40u, c.esp);  // 0078203D mov [esp+0x40], esp
    Push(c, c.edx);  // 00782041 push edx
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 00782042 mov byte ptr [esp+0x84], 0x04
    W32(c.ecx, c.ebx);  // 0078204A mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0078204C mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0078204F mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00782057);  // 00782052 call 0x0045C270
    Push(c, c.ecx);  // 00782057 push ecx
    c.ecx = R32(c.edi);  // 00782058 mov ecx, [edi]
    c.eax = c.esp;  // 0078205A mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0078205C mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 00782060 mov [eax], ecx
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 00782062 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0016CE40, 0x0078206F);  // 0078206A call 0x0016CE40
    c.esp = c.esp + 0x14u;  // 0078206F add esp, 0x14
    c.ecx = c.esp;  // 00782072 mov ecx, esp
    c.edx = c.esp + 0x44u;  // 00782074 lea edx, [esp+0x44]
    W32(c.esp + 0x30u, c.esp);  // 00782078 mov [esp+0x30], esp
    Push(c, c.edx);  // 0078207C push edx
    W32(c.ecx, c.ebx);  // 0078207D mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0078207F mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00782082 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0078208A);  // 00782085 call 0x0045C270
    CallAt(c, 0x001354F0, 0x0078208F);  // 0078208A call 0x001354F0
    c.eax = R32(0x922078u);  // 0078208F mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 00782094 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00782099 jz 0x007820A0
        c.ecx = c.eax + 0x4u;  // 0078209B lea ecx, [eax+0x04]
        goto loc_007820A2;  // 0078209E jmp 0x007820A2
    }
    c.ecx = 0u;  // 007820A0 xor ecx, ecx
loc_007820A2:
    c.eax = c.esp + 0x13u;  // 007820A2 lea eax, [esp+0x13]
    Push(c, c.eax);  // 007820A6 push eax
    Push(c, 0x922E84u);  // 007820A7 push 0x922E84
    c.edx = c.esp + 0x20u;  // 007820AC lea edx, [esp+0x20]
    Push(c, c.edx);  // 007820B0 push edx
    Push(c, 0x922E90u);  // 007820B1 push 0x922E90
    c.eax = c.esp + 0x2Cu;  // 007820B6 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 007820BA push eax
    c.edx = c.esp + 0x4Cu;  // 007820BB lea edx, [esp+0x4C]
    Push(c, c.edx);  // 007820BF push edx
    Push(c, c.ecx);  // 007820C0 push ecx
    c.ecx = R32(c.ecx);  // 007820C1 mov ecx, [ecx]
    c.eax = c.esp;  // 007820C3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 007820C5 mov [esp+0x40], esp
    Push(c, 0x767770u);  // 007820C9 push 0x767770
    Push(c, c.ebx);  // 007820CE push ebx
    Push(c, c.ebx);  // 007820CF push ebx
    Push(c, c.ebx);  // 007820D0 push ebx
    Push(c, c.ebx);  // 007820D1 push ebx
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 007820D2 mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x4Cu, 0x13C3D9C2u);  // 007820D6 mov dword ptr [esp+0x4C], 0x13C3D9C2
    W32(c.eax, c.ecx);  // 007820DE mov [eax], ecx
    CallAt(c, 0x0078B6D0, 0x007820E5);  // 007820E0 call 0x0078B6D0
    c.esp = c.esp + 0x2Cu;  // 007820E5 add esp, 0x2C
    c.eax = c.esp;  // 007820E8 mov eax, esp
    W32(c.eax, c.ebx);  // 007820EA mov [eax], ebx
    W32(c.esp + 0x28u, c.esp);  // 007820EC mov [esp+0x28], esp
    Push(c, c.ecx);  // 007820F0 push ecx
    c.eax = c.esp;  // 007820F1 mov eax, esp
    W32(c.eax, c.ebx);  // 007820F3 mov [eax], ebx
    c.edx = R32(0x922078u);  // 007820F5 mov edx, [0x00922078]
    W32(c.esp + 0x2Cu, c.esp);  // 007820FB mov [esp+0x2C], esp
    c.eax = 0x34280Bu;  // 007820FF mov eax, 0x34280B
    Push(c, c.eax);  // 00782104 push eax
    c.ecx = 0xCE00786Eu;  // 00782105 mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 0078210A push ecx
    Push(c, c.ecx);  // 0078210B push ecx
    c.ecx = R32(c.edx + 0x870u);  // 0078210C mov ecx, [edx+0x870]
    c.eax = c.esp;  // 00782112 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00782114 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 00782118 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x0078211F);  // 0078211A call 0x0011E650
    c.esp = c.esp + 0x14u;  // 0078211F add esp, 0x14
    Push(c, 0x7F62BCu);  // 00782122 push 0x7F62BC
    c.ecx = c.esp + 0x1Cu;  // 00782127 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00782130);  // 0078212B call 0x0011EB50
    c.esi = R32(c.esp + 0x14u);  // 00782130 mov esi, [esp+0x14]
    Push(c, c.ebx);  // 00782134 push ebx
    Push(c, c.ebx);  // 00782135 push ebx
    Push(c, c.ebx);  // 00782136 push ebx
    c.edx = c.esp + 0x24u;  // 00782137 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0078213B push edx
    Push(c, c.esi);  // 0078213C push esi
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 0078213D mov byte ptr [esp+0x78], 0x05
    CallAt(c, R32(0x9221DCu), 0x00782148);  // 00782142 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00782148 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0078214B lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0078214F mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x00782159);  // 00782154 call 0x0011D640
    Push(c, c.ebx);  // 00782159 push ebx
    Push(c, c.ebx);  // 0078215A push ebx
    Push(c, 0x3F800000u);  // 0078215B push 0x3F800000
    Push(c, 0xC2B40000u);  // 00782160 push 0xC2B40000
    Push(c, c.esi);  // 00782165 push esi
    CallAt(c, R32(0x9227B0u), 0x0078216C);  // 00782166 call [0x009227B0]
    Push(c, c.esi);  // 0078216C push esi
    CallAt(c, R32(0x922574u), 0x00782173);  // 0078216D call [0x00922574]
    c.eax = R32(0x922078u);  // 00782173 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00782178 add esp, 0x18
    if (c.eax != c.ebx) {  // 0078217D jz 0x00782186
        c.eax = c.eax + 0x4u;  // 0078217F add eax, 0x04
        c.ecx = c.eax;  // 00782182 mov ecx, eax
        goto loc_0078218A;  // 00782184 jmp 0x0078218A
    }
    c.eax = 0u;  // 00782186 xor eax, eax
    c.ecx = 0u;  // 00782188 xor ecx, ecx
loc_0078218A:
    c.esi = R32(c.eax);  // 0078218A mov esi, [eax]
    c.edi = R32(c.ecx);  // 0078218C mov edi, [ecx]
    Push(c, 0xCu);  // 0078218E push 0x0C
    CallAt(c, R32(0x922928u), 0x00782196);  // 00782190 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00782196 add esp, 0x04
    if (c.eax != c.ebx) {  // 0078219B jz 0x007821AF
        W32(c.eax, 0x7F5BA0u);  // 0078219D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x768910u);  // 007821A3 mov dword ptr [eax+0x04], 0x768910
        W32(c.eax + 0x8u, c.esi);  // 007821AA mov [eax+0x08], esi
        goto loc_007821B1;  // 007821AD jmp 0x007821B1
    }
    c.eax = 0u;  // 007821AF xor eax, eax
loc_007821B1:
    Push(c, c.eax);  // 007821B1 push eax
    Push(c, 0x281EA359u);  // 007821B2 push 0x281EA359
    Push(c, c.edi);  // 007821B7 push edi
    Push(c, c.esi);  // 007821B8 push esi
    Push(c, c.ebx);  // 007821B9 push ebx
    Push(c, c.ebx);  // 007821BA push ebx
    Push(c, c.ebx);  // 007821BB push ebx
    CallAt(c, R32(0x922170u), 0x007821C2);  // 007821BC call [0x00922170]
    c.eax = R32(0x922078u);  // 007821C2 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x870u);  // 007821C7 mov eax, [eax+0x870]
    Push(c, c.eax);  // 007821CD push eax
    CallAt(c, 0x0011DB20, 0x007821D3);  // 007821CE call 0x0011DB20
    c.esp = c.esp + 0x20u;  // 007821D3 add esp, 0x20
    if (c.eax == c.ebx) {  // 007821D8 jnz 0x007821DF
        c.eax = 0x922E94u;  // 007821DA mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 007821DF push 0x555635D6
    c.ecx = c.eax;  // 007821E4 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x007821EB);  // 007821E6 call 0x00458DA0
    c.esi = R32(0x922078u);  // 007821EB mov esi, [0x00922078]
    Push(c, c.ecx);  // 007821F1 push ecx
    c.ecx = c.esp;  // 007821F2 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007821F4 mov [esp+0x28], esp
    Push(c, c.eax);  // 007821F8 push eax
    c.esi = c.esi + 0x870u;  // 007821F9 add esi, 0x870
    CallAt(c, 0x0011D5E0, 0x00782204);  // 007821FF call 0x0011D5E0
    c.ecx = R32(c.esi);  // 00782204 mov ecx, [esi]
    Push(c, c.ecx);  // 00782206 push ecx
    CallAt(c, R32(0x922C44u), 0x0078220D);  // 00782207 call [0x00922C44]
    Push(c, 0x3F800000u);  // 0078220D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00782217);  // 00782212 call 0x0011E4F0
    c.eax = 0xE3C75D90u;  // 00782217 mov eax, 0xE3C75D90
    c.ecx = 0x1C593687u;  // 0078221C mov ecx, 0x1C593687
    Push(c, c.eax);  // 00782221 push eax
    Push(c, c.ecx);  // 00782222 push ecx
    CallAt(c, 0x0077CB10, 0x00782228);  // 00782223 call 0x0077CB10
    c.eax = R32(0x922078u);  // 00782228 mov eax, [0x00922078]
    c.esp = c.esp + 0x14u;  // 0078222D add esp, 0x14
    if (c.eax != c.ebx) {  // 00782232 jz 0x00782239
        c.eax = c.eax + 0x4u;  // 00782234 add eax, 0x04
        goto loc_0078223B;  // 00782237 jmp 0x0078223B
    }
    c.eax = 0u;  // 00782239 xor eax, eax
loc_0078223B:
    c.esi = R32(c.eax);  // 0078223B mov esi, [eax]
    Push(c, 0xCu);  // 0078223D push 0x0C
    CallAt(c, R32(0x922928u), 0x00782245);  // 0078223F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00782245 add esp, 0x04
    if (c.eax != c.ebx) {  // 0078224A jz 0x0078225E
        W32(c.eax, 0x7F5BA0u);  // 0078224C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76E350u);  // 00782252 mov dword ptr [eax+0x04], 0x76E350
        W32(c.eax + 0x8u, c.esi);  // 00782259 mov [eax+0x08], esi
        goto loc_00782260;  // 0078225C jmp 0x00782260
    }
    c.eax = 0u;  // 0078225E xor eax, eax
loc_00782260:
    Push(c, c.ebx);  // 00782260 push ebx
    Push(c, c.eax);  // 00782261 push eax
    Push(c, c.esi);  // 00782262 push esi
    Push(c, c.ebx);  // 00782263 push ebx
    Push(c, c.ebx);  // 00782264 push ebx
    Push(c, c.ebx);  // 00782265 push ebx
    CallAt(c, R32(0x92216Cu), 0x0078226C);  // 00782266 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0078226C add esp, 0x14
    c.eax = c.esp;  // 0078226F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00782271 mov [esp+0x28], esp
    W32(c.eax, 0x1u);  // 00782275 mov dword ptr [eax], 0x01
    CallAt(c, 0x00760280, 0x00782280);  // 0078227B call 0x00760280
    c.esp = c.esp + 0x4u;  // 00782280 add esp, 0x04
    c.edi = 0x2u;  // 00782283 mov edi, 0x02
    Push(c, 0x83AECCu);  // 00782288 push 0x83AECC
    c.ecx = c.esp + 0x1Cu;  // 0078228D lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.edi);  // 00782291 mov [esp+0x20], edi
    CallAt(c, 0x0011EB50, 0x0078229A);  // 00782295 call 0x0011EB50
    LoadSS(c, 0, R32(0x821B14u));  // 0078229A movss xmm0, dword ptr [0x00821B14]
    c.esi = R32(0x922078u);  // 007822A2 mov esi, [0x00922078]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007822A8 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x821B10u));  // 007822AE movss xmm0, dword ptr [0x00821B10]
    c.edx = c.esp + 0x1Cu;  // 007822B6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007822BA push edx
    c.eax = c.esp + 0x18u;  // 007822BB lea eax, [esp+0x18]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 007822BF movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83F17Cu));  // 007822C5 movss xmm0, dword ptr [0x0083F17C]
    c.esi = c.esi + 0x8D8u;  // 007822CD add esi, 0x8D8
    Push(c, c.eax);  // 007822D3 push eax
    c.ecx = c.esi;  // 007822D4 mov ecx, esi
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 007822D6 mov byte ptr [esp+0x6C], 0x06
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 007822DB movss [esp+0x54], xmm0
    CallAt(c, 0x0078B560, 0x007822E6);  // 007822E1 call 0x0078B560
    c.ecx = R32(c.esi + 0x8u);  // 007822E6 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 007822E9 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 007822EF jnz 0x00782312
        c.ecx = R32(0x922EB4u);  // 007822F1 mov ecx, [0x00922EB4]
        c.edx = c.esp + 0x2Cu;  // 007822F7 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 007822FB push edx
        c.eax = c.esp + 0x28u;  // 007822FC lea eax, [esp+0x28]
        W32(c.esp + 0x34u, c.ecx);  // 00782300 mov [esp+0x34], ecx
        Push(c, c.eax);  // 00782304 push eax
        c.ecx = c.esi;  // 00782305 mov ecx, esi
        W32(c.esp + 0x34u, c.edi);  // 00782307 mov [esp+0x34], edi
        CallAt(c, 0x0078D040, 0x00782310);  // 0078230B call 0x0078D040
        c.eax = R32(c.eax);  // 00782310 mov eax, [eax]
    }
    c.edx = R32(c.esp + 0x48u);  // 00782312 mov edx, [esp+0x48]
    c.eax = R32(c.eax + 0xCu);  // 00782316 mov eax, [eax+0x0C]
    c.ecx = R32(c.esp + 0x44u);  // 00782319 mov ecx, [esp+0x44]
    W32(c.esp + 0x30u, c.edx);  // 0078231D mov [esp+0x30], edx
    c.edx = c.esp + 0x2Cu;  // 00782321 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00782325 push edx
    Push(c, c.eax);  // 00782326 push eax
    c.eax = c.esp + 0x20u;  // 00782327 lea eax, [esp+0x20]
    W32(c.esp + 0x34u, c.ecx);  // 0078232B mov [esp+0x34], ecx
    c.ecx = R32(c.esp + 0x54u);  // 0078232F mov ecx, [esp+0x54]
    Push(c, c.eax);  // 00782333 push eax
    Push(c, c.edi);  // 00782334 push edi
    W32(c.esp + 0x44u, c.ecx);  // 00782335 mov [esp+0x44], ecx
    CallAt(c, R32(0x9222B4u), 0x0078233F);  // 00782339 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 0078233F add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00782342 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00782346 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x00782350);  // 0078234B call 0x0011D640
    Push(c, 0x83AECCu);  // 00782350 push 0x83AECC
    c.ecx = c.esp + 0x1Cu;  // 00782355 lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, 0x3u);  // 00782359 mov dword ptr [esp+0x20], 0x03
    CallAt(c, 0x0011EB50, 0x00782366);  // 00782361 call 0x0011EB50
    Push(c, c.ecx);  // 00782366 push ecx
    c.ecx = c.esp;  // 00782367 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00782369 mov [esp+0x28], esp
    Push(c, 0x7FF624u);  // 0078236D push 0x7FF624
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 00782372 mov byte ptr [esp+0x6C], 0x07
    CallAt(c, 0x0011EB50, 0x0078237C);  // 00782377 call 0x0011EB50
    c.ecx = c.esp + 0x30u;  // 0078237C lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00782380 push ecx
    CallAt(c, 0x00764E40, 0x00782386);  // 00782381 call 0x00764E40
    c.edx = R32(c.eax);  // 00782386 mov edx, [eax]
    Push(c, c.edx);  // 00782388 push edx
    c.eax = c.esp + 0x5Cu;  // 00782389 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0078238D push eax
    CallAt(c, R32(0x922B20u), 0x00782394);  // 0078238E call [0x00922B20]
    c.esi = R32(0x922078u);  // 00782394 mov esi, [0x00922078]
    c.edi = R32(c.eax);  // 0078239A mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0078239C mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 0078239F mov ebp, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 007823A2 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 007823A5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007823A9 push ecx
    c.edx = c.esp + 0x18u;  // 007823AA lea edx, [esp+0x18]
    c.esi = c.esi + 0x8D8u;  // 007823AE add esi, 0x8D8
    Push(c, c.edx);  // 007823B4 push edx
    c.ecx = c.esi;  // 007823B5 mov ecx, esi
    CallAt(c, 0x0078B560, 0x007823BC);  // 007823B7 call 0x0078B560
    c.ecx = R32(c.esi + 0x8u);  // 007823BC mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 007823BF mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 007823C5 jnz 0x007823EB
        c.eax = R32(0x922EB4u);  // 007823C7 mov eax, [0x00922EB4]
        c.ecx = c.esp + 0x24u;  // 007823CC lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 007823D0 push ecx
        c.edx = c.esp + 0x20u;  // 007823D1 lea edx, [esp+0x20]
        Push(c, c.edx);  // 007823D5 push edx
        c.ecx = c.esi;  // 007823D6 mov ecx, esi
        W32(c.esp + 0x2Cu, 0x3u);  // 007823D8 mov dword ptr [esp+0x2C], 0x03
        W32(c.esp + 0x30u, c.eax);  // 007823E0 mov [esp+0x30], eax
        CallAt(c, 0x0078D040, 0x007823E9);  // 007823E4 call 0x0078D040
        c.eax = R32(c.eax);  // 007823E9 mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 007823EB mov eax, [eax+0x0C]
    c.ecx = c.esp + 0x44u;  // 007823EE lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 007823F2 push ecx
    Push(c, c.eax);  // 007823F3 push eax
    c.edx = c.esp + 0x20u;  // 007823F4 lea edx, [esp+0x20]
    Push(c, c.edx);  // 007823F8 push edx
    Push(c, 0x3u);  // 007823F9 push 0x03
    W32(c.esp + 0x54u, c.edi);  // 007823FB mov [esp+0x54], edi
    W32(c.esp + 0x58u, c.ebx);  // 007823FF mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.ebp);  // 00782403 mov [esp+0x5C], ebp
    CallAt(c, R32(0x9222B4u), 0x0078240D);  // 00782407 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 0078240D add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00782410 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00782414 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x0078241E);  // 00782419 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 0078241E push 0x83AE6C
    c.ecx = c.esp + 0x1Cu;  // 00782423 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0078242C);  // 00782427 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0078242C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00782430 push eax
    Push(c, 0x2u);  // 00782431 push 0x02
    W8(c.esp + 0x6Cu, uint8_t(0x8u));  // 00782433 mov byte ptr [esp+0x6C], 0x08
    CallAt(c, R32(0x9222BCu), 0x0078243E);  // 00782438 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0078243E add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00782441 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00782445 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x0078244F);  // 0078244A call 0x0011D640
    Push(c, 0x83AE6Cu);  // 0078244F push 0x83AE6C
    c.ecx = c.esp + 0x20u;  // 00782454 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0078245D);  // 00782458 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 0078245D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00782461 push ecx
    Push(c, 0x3u);  // 00782462 push 0x03
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 00782464 mov byte ptr [esp+0x6C], 0x09
    CallAt(c, R32(0x9222BCu), 0x0078246F);  // 00782469 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0078246F add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00782472 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00782476 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x00782480);  // 0078247B call 0x0011D640
    CallAt(c, 0x00780400, 0x00782485);  // 00782480 call 0x00780400
    c.edx = R32(c.esp + 0x38u);  // 00782485 mov edx, [esp+0x38]
    Push(c, c.edx);  // 00782489 push edx
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 0078248A mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00782497);  // 00782492 call 0x002F5E10
    c.ecx = R32(c.esp + 0x60u);  // 00782497 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x4u;  // 0078249B add esp, 0x04
    c.edi = Pop(c);  // 0078249E pop edi
    c.esi = Pop(c);  // 0078249F pop esi
    c.ebp = Pop(c);  // 007824A0 pop ebp
    W32(c.fs_base, c.ecx);  // 007824A1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007824A8 pop ebx
    c.esp = c.esp + 0x58u;  // 007824A9 add esp, 0x58
    return Ret(c);  // 007824AC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0076FFE0) { decomp::BroLvl_buchholz_Ev2Barn1Clear(ctx); }
DECOMP_FUNC(00770900) { decomp::BroLvl_buchholz_TrainCars(ctx); }
DECOMP_FUNC(007727CD) { decomp::BroLvl_buchholz_B527D7F6_IsDefined_BUCHHOLZ_AlliesKeyCheck_novistarget(ctx); }
DECOMP_FUNC(00781C60) { decomp::BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_barnes202(ctx); }
