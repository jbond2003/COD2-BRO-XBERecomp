// script / DRAGEETH mission section, agent 2 round 28: drageeth level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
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

// BroLvl_drageeth_PtrArrayRemove (0078F920): calls PtrArray_RemoveValue
void BroLvl_drageeth_PtrArrayRemove(X86Context& c) {
    Push(c, c.ecx);  // 0078F920 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 0078F921 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 0078F925 mov eax, esp
    W32(c.eax, c.ecx);  // 0078F927 mov [eax], ecx
    c.edx = R32(0x9220D8u);  // 0078F929 mov edx, [0x009220D8]
    c.edx = c.edx + 0x8FCu;  // 0078F92F add edx, 0x8FC
    Push(c, c.edx);  // 0078F935 push edx
    CallAt(c, 0x0019BA60, 0x0078F93B);  // 0078F936 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 0078F93B add esp, 0x08
    return Ret(c);  // 0078F93E ret
}

// BroLvl_drageeth_NotifyObjective15aComplete (0078F940): calls Scr_HashName ("objective_15a_complete"), the script interface's Scr_QueueNotify
void BroLvl_drageeth_NotifyObjective15aComplete(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0078F940 push ecx
    c.eax = R32(0x9220D8u);  // 0078F941 mov eax, [0x009220D8]
    ua = c.eax;
    Push(c, c.esi);  // 0078F948 push esi
    if (ua != 0) {  // 0078F949 jz 0x0078F950
        c.esi = c.eax + 0x4u;  // 0078F94B lea esi, [eax+0x04]
        goto loc_0078F952;  // 0078F94E jmp 0x0078F952
    }
    c.esi = 0u;  // 0078F950 xor esi, esi
loc_0078F952:
    c.eax = c.esp + 0x4u;  // 0078F952 lea eax, [esp+0x04]
    Push(c, 0x822214u);  // 0078F956 push 0x822214
    Push(c, c.eax);  // 0078F95B push eax
    CallAt(c, 0x0011D890, 0x0078F961);  // 0078F95C call 0x0011D890
    c.ecx = R32(c.eax);  // 0078F961 mov ecx, [eax]
    c.edx = R32(c.esi);  // 0078F963 mov edx, [esi]
    Push(c, c.ecx);  // 0078F965 push ecx
    Push(c, c.edx);  // 0078F966 push edx
    CallAt(c, R32(0x9221A4u), 0x0078F96D);  // 0078F967 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0078F96D add esp, 0x10
    c.esi = Pop(c);  // 0078F970 pop esi
    c.ecx = Pop(c);  // 0078F971 pop ecx
    return Ret(c);  // 0078F972 ret
}

// BroLvl_drageeth_KellyMoveInDialog (00790C60): calls the script interface's Scr_RandomIntRange, the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_MVT_05_MoveIn", "SQD_KEL_MVT_06_MoveIt", "SQD_KEL_MVT_08_MoveMove", "SQD_KEL_MVT_04_LetsGo"), ScrIface_Call20C ("BAN_KEL_SMI_DidIgethim"), ScrIface_Call20C ("BAN_KEL_SMI_Ineedmorea", "BAN_KEL_SMI_Ineedhelpo"), ScrIface_Call20C ("BAN_KEL_BLO_Keepyourhe", "BAN_KEL_SMI_Keepyourhe"), ScrIface_Call20C ("BAN_KEL_BLO_Watchout"), ScrIface_Call20C ("BAN_KEL_SMI_Watchout", "BAN_KEL_BLO_Getdown"), ScrIface_Call20C ("BAN_KEL_SMI_Getdown"); in an SEH frame, its script strings released
void BroLvl_drageeth_KellyMoveInDialog(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00790C60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00790C66 push 0xFFFFFFFF
    Push(c, 0x369D65u);  // 00790C68 push 0x369D65
    Push(c, c.eax);  // 00790C6D push eax
    W32(c.fs_base, c.esp);  // 00790C6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00790C75 sub esp, 0x08
    Push(c, c.esi);  // 00790C78 push esi
    Push(c, 0xBu);  // 00790C79 push 0x0B
    c.esi = 0x1u;  // 00790C7B mov esi, 0x01
    Push(c, c.esi);  // 00790C80 push esi
    CallAt(c, R32(0x922234u), 0x00790C87);  // 00790C81 call [0x00922234]
    c.esp = c.esp + 0x8u;  // 00790C87 add esp, 0x08
    if (c.eax == c.esi) {  // 00790C8C jnz 0x00790CB1
        Push(c, 0x822388u);  // 00790C8E push 0x822388
        c.ecx = c.esp + 0x8u;  // 00790C93 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00790C9C);  // 00790C97 call 0x0011EB50
        c.eax = R32(0x9220D8u);  // 00790C9C mov eax, [0x009220D8]
        c.eax = R32(c.eax + 0x840u);  // 00790CA1 mov eax, [eax+0x840]
        W32(c.esp + 0x14u, 0x0u);  // 00790CA7 mov dword ptr [esp+0x14], 0x00
        goto loc_00790D0E;  // 00790CAF jmp 0x00790D0E
    }
    if (c.eax == 0x2u) {  // 00790CB4 jnz 0x00790CCA
        Push(c, 0x822370u);  // 00790CB6 push 0x822370
        c.ecx = c.esp + 0x8u;  // 00790CBB lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00790CC4);  // 00790CBF call 0x0011EB50
        W32(c.esp + 0x14u, c.esi);  // 00790CC4 mov [esp+0x14], esi
        goto loc_00790D02;  // 00790CC8 jmp 0x00790D02
    }
    if (c.eax == 0x3u) {  // 00790CCD jnz 0x00790CE7
        Push(c, 0x809580u);  // 00790CCF push 0x809580
        c.ecx = c.esp + 0x8u;  // 00790CD4 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00790CDD);  // 00790CD8 call 0x0011EB50
        W32(c.esp + 0x14u, 0x2u);  // 00790CDD mov dword ptr [esp+0x14], 0x02
        goto loc_00790D02;  // 00790CE5 jmp 0x00790D02
    }
    if (c.eax != 0x4u) goto loc_00790D2D;  // 00790CEA jnz 0x00790D2D
    Push(c, 0x815780u);  // 00790CEC push 0x815780
    c.ecx = c.esp + 0x8u;  // 00790CF1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00790CFA);  // 00790CF5 call 0x0011EB50
    W32(c.esp + 0x14u, 0x3u);  // 00790CFA mov dword ptr [esp+0x14], 0x03
loc_00790D02:
    c.edx = R32(0x9220D8u);  // 00790D02 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x840u);  // 00790D08 mov eax, [edx+0x840]
loc_00790D0E:
    Push(c, 0x0u);  // 00790D0E push 0x00
    Push(c, 0xC569A492u);  // 00790D10 push 0xC569A492
    c.ecx = c.esp + 0xCu;  // 00790D15 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00790D19 push ecx
    Push(c, c.eax);  // 00790D1A push eax
    CallAt(c, R32(0x92220Cu), 0x00790D21);  // 00790D1B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00790D21 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00790D24 lea ecx, [esp+0x04]
    goto loc_00790F18;  // 00790D28 jmp 0x00790F18
loc_00790D2D:
    if (c.eax == 0x5u) {  // 00790D30 jnz 0x00790D6C
        Push(c, 0x822358u);  // 00790D32 push 0x822358
        c.ecx = c.esp + 0x8u;  // 00790D37 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00790D40);  // 00790D3B call 0x0011EB50
        c.eax = 0xC569A492u;  // 00790D40 mov eax, 0xC569A492
        Push(c, c.eax);  // 00790D45 push eax
        c.eax = R32(0x9220D8u);  // 00790D46 mov eax, [0x009220D8]
        c.edx = c.esp + 0x8u;  // 00790D4B lea edx, [esp+0x08]
        Push(c, c.edx);  // 00790D4F push edx
        c.eax = c.eax + 0x840u;  // 00790D50 add eax, 0x840
        Push(c, c.eax);  // 00790D55 push eax
        W32(c.esp + 0x20u, 0x4u);  // 00790D56 mov dword ptr [esp+0x20], 0x04
        CallAt(c, 0x0011A7B0, 0x00790D63);  // 00790D5E call 0x0011A7B0
        c.ecx = c.esp + 0x10u;  // 00790D63 lea ecx, [esp+0x10]
        goto loc_00790F15;  // 00790D67 jmp 0x00790F15
    }
    if (c.eax == 0x6u) {  // 00790D6F jnz 0x00790D8C
        Push(c, 0x822340u);  // 00790D71 push 0x822340
        c.ecx = c.esp + 0x8u;  // 00790D76 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00790D7F);  // 00790D7A call 0x0011EB50
        W32(c.esp + 0x14u, 0x5u);  // 00790D7F mov dword ptr [esp+0x14], 0x05
        goto loc_00790EBB;  // 00790D87 jmp 0x00790EBB
    }
    if (c.eax != 0x7u) goto loc_00790DCD;  // 00790D8F jnz 0x00790DCD
    Push(c, 0x822328u);  // 00790D91 push 0x822328
    c.ecx = c.esp + 0x8u;  // 00790D96 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00790D9F);  // 00790D9A call 0x0011EB50
    W32(c.esp + 0x14u, 0x6u);  // 00790D9F mov dword ptr [esp+0x14], 0x06
loc_00790DA7:
    c.ecx = R32(0x9220D8u);  // 00790DA7 mov ecx, [0x009220D8]
    c.eax = 0xC569A492u;  // 00790DAD mov eax, 0xC569A492
    Push(c, c.eax);  // 00790DB2 push eax
    c.eax = c.esp + 0x8u;  // 00790DB3 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00790DB7 push eax
    c.ecx = c.ecx + 0x840u;  // 00790DB8 add ecx, 0x840
    Push(c, c.ecx);  // 00790DBE push ecx
    CallAt(c, 0x0011A7B0, 0x00790DC4);  // 00790DBF call 0x0011A7B0
    c.ecx = c.esp + 0x10u;  // 00790DC4 lea ecx, [esp+0x10]
    goto loc_00790F15;  // 00790DC8 jmp 0x00790F15
loc_00790DCD:
    if (c.eax == 0x8u) {  // 00790DD0 jnz 0x00790E2E
        c.edx = R32(0x9220D8u);  // 00790DD2 mov edx, [0x009220D8]
        ua = R32(c.edx + 0x910u); ub = c.esi;
        c.ecx = c.esp + 0x4u;  // 00790DDE lea ecx, [esp+0x04]
        if (ua != ub) {  // 00790DE2 jz 0x00790DF8
            Push(c, 0x808A68u);  // 00790DE4 push 0x808A68
            CallAt(c, 0x0011EB50, 0x00790DEE);  // 00790DE9 call 0x0011EB50
            W32(c.esp + 0x14u, 0x7u);  // 00790DEE mov dword ptr [esp+0x14], 0x07
            goto loc_00790DA7;  // 00790DF6 jmp 0x00790DA7
        }
        Push(c, 0x81E0ACu);  // 00790DF8 push 0x81E0AC
        CallAt(c, 0x0011EB50, 0x00790E02);  // 00790DFD call 0x0011EB50
        c.eax = 0xC569A492u;  // 00790E02 mov eax, 0xC569A492
        Push(c, c.eax);  // 00790E07 push eax
        c.eax = R32(0x9220D8u);  // 00790E08 mov eax, [0x009220D8]
        c.edx = c.esp + 0x8u;  // 00790E0D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00790E11 push edx
        c.eax = c.eax + 0x840u;  // 00790E12 add eax, 0x840
        Push(c, c.eax);  // 00790E17 push eax
        W32(c.esp + 0x20u, 0x8u);  // 00790E18 mov dword ptr [esp+0x20], 0x08
        CallAt(c, 0x0011A7B0, 0x00790E25);  // 00790E20 call 0x0011A7B0
        c.ecx = c.esp + 0x10u;  // 00790E25 lea ecx, [esp+0x10]
        goto loc_00790F15;  // 00790E29 jmp 0x00790F15
    }
    if (c.eax == 0x9u) {  // 00790E31 jnz 0x00790E8F
        c.ecx = R32(0x9220D8u);  // 00790E33 mov ecx, [0x009220D8]
        ua = R32(c.ecx + 0x910u); ub = c.esi;
        c.ecx = c.esp + 0x4u;  // 00790E3F lea ecx, [esp+0x04]
        if (ua != ub) {  // 00790E43 jz 0x00790E7B
            Push(c, 0x80BA44u);  // 00790E45 push 0x80BA44
            CallAt(c, 0x0011EB50, 0x00790E4F);  // 00790E4A call 0x0011EB50
            c.eax = 0xC569A492u;  // 00790E4F mov eax, 0xC569A492
            Push(c, c.eax);  // 00790E54 push eax
            c.eax = R32(0x9220D8u);  // 00790E55 mov eax, [0x009220D8]
            c.edx = c.esp + 0x8u;  // 00790E5A lea edx, [esp+0x08]
            Push(c, c.edx);  // 00790E5E push edx
            c.eax = c.eax + 0x840u;  // 00790E5F add eax, 0x840
            Push(c, c.eax);  // 00790E64 push eax
            W32(c.esp + 0x20u, 0x9u);  // 00790E65 mov dword ptr [esp+0x20], 0x09
            CallAt(c, 0x0011A7B0, 0x00790E72);  // 00790E6D call 0x0011A7B0
            c.ecx = c.esp + 0x10u;  // 00790E72 lea ecx, [esp+0x10]
            goto loc_00790F15;  // 00790E76 jmp 0x00790F15
        }
        Push(c, 0x822310u);  // 00790E7B push 0x822310
        CallAt(c, 0x0011EB50, 0x00790E85);  // 00790E80 call 0x0011EB50
        W32(c.esp + 0x14u, 0xAu);  // 00790E85 mov dword ptr [esp+0x14], 0x0A
        goto loc_00790EBB;  // 00790E8D jmp 0x00790EBB
    }
    if (c.eax != 0xAu) goto loc_00790F25;  // 00790E92 jnz 0x00790F25
    c.eax = R32(0x9220D8u);  // 00790E98 mov eax, [0x009220D8]
    if (R32(c.eax + 0x910u) == c.esi) goto loc_00790EDE;  // 00790EA3 jz 0x00790EDE
    Push(c, 0x80913Cu);  // 00790EA5 push 0x80913C
    c.ecx = c.esp + 0x8u;  // 00790EAA lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00790EB3);  // 00790EAE call 0x0011EB50
    W32(c.esp + 0x14u, 0xBu);  // 00790EB3 mov dword ptr [esp+0x14], 0x0B
loc_00790EBB:
    c.edx = R32(0x9220D8u);  // 00790EBB mov edx, [0x009220D8]
    c.eax = 0xC569A492u;  // 00790EC1 mov eax, 0xC569A492
    Push(c, c.eax);  // 00790EC6 push eax
    c.ecx = c.esp + 0x8u;  // 00790EC7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00790ECB push ecx
    c.edx = c.edx + 0x840u;  // 00790ECC add edx, 0x840
    Push(c, c.edx);  // 00790ED2 push edx
    CallAt(c, 0x0011A7B0, 0x00790ED8);  // 00790ED3 call 0x0011A7B0
    c.ecx = c.esp + 0x10u;  // 00790ED8 lea ecx, [esp+0x10]
    goto loc_00790F15;  // 00790EDC jmp 0x00790F15
loc_00790EDE:
    Push(c, 0x8222FCu);  // 00790EDE push 0x8222FC
    c.ecx = c.esp + 0xCu;  // 00790EE3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00790EEC);  // 00790EE7 call 0x0011EB50
    c.ecx = R32(0x9220D8u);  // 00790EEC mov ecx, [0x009220D8]
    c.eax = 0xC569A492u;  // 00790EF2 mov eax, 0xC569A492
    Push(c, c.eax);  // 00790EF7 push eax
    c.eax = c.esp + 0xCu;  // 00790EF8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00790EFC push eax
    c.ecx = c.ecx + 0x840u;  // 00790EFD add ecx, 0x840
    Push(c, c.ecx);  // 00790F03 push ecx
    W32(c.esp + 0x20u, 0xCu);  // 00790F04 mov dword ptr [esp+0x20], 0x0C
    CallAt(c, 0x0011A7B0, 0x00790F11);  // 00790F0C call 0x0011A7B0
    c.ecx = c.esp + 0x14u;  // 00790F11 lea ecx, [esp+0x14]
loc_00790F15:
    c.esp = c.esp + 0xCu;  // 00790F15 add esp, 0x0C
loc_00790F18:
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00790F18 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00790F25);  // 00790F20 call 0x0011D640
loc_00790F25:
    c.ecx = R32(c.esp + 0xCu);  // 00790F25 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 00790F29 pop esi
    W32(c.fs_base, c.ecx);  // 00790F2A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00790F31 add esp, 0x14
    return Ret(c);  // 00790F34 ret
}

// BroLvl_drageeth_SmithKeepMovingDialog (00790F40): calls the script interface's Scr_RandomIntRange, the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_MVT_03_KeepMoving", "SQD_SMI_MVT_02_HustleItUp"), the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_MVT_04_LetsGo"); in an SEH frame, its script strings released
void BroLvl_drageeth_SmithKeepMovingDialog(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00790F40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00790F46 push 0xFFFFFFFF
    Push(c, 0x369D87u);  // 00790F48 push 0x369D87
    Push(c, c.eax);  // 00790F4D push eax
    W32(c.fs_base, c.esp);  // 00790F4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00790F55 sub esp, 0x08
    Push(c, 0x4u);  // 00790F58 push 0x04
    Push(c, 0x1u);  // 00790F5A push 0x01
    CallAt(c, R32(0x922234u), 0x00790F62);  // 00790F5C call [0x00922234]
    c.esp = c.esp + 0x8u;  // 00790F62 add esp, 0x08
    if (c.eax == 0x1u) {  // 00790F68 jnz 0x00790F8D
        Push(c, 0x8223D4u);  // 00790F6A push 0x8223D4
        c.ecx = c.esp + 0x4u;  // 00790F6F lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x00790F78);  // 00790F73 call 0x0011EB50
        c.eax = R32(0x9220D8u);  // 00790F78 mov eax, [0x009220D8]
        c.eax = R32(c.eax + 0x840u);  // 00790F7D mov eax, [eax+0x840]
        W32(c.esp + 0x10u, 0x0u);  // 00790F83 mov dword ptr [esp+0x10], 0x00
        goto loc_00790FB4;  // 00790F8B jmp 0x00790FB4
    }
    if (c.eax != 0x2u) goto loc_00790FCD;  // 00790F90 jnz 0x00790FCD
    Push(c, 0x8223B8u);  // 00790F92 push 0x8223B8
    c.ecx = c.esp + 0x4u;  // 00790F97 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00790FA0);  // 00790F9B call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 00790FA0 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x840u);  // 00790FA6 mov eax, [edx+0x840]
    W32(c.esp + 0x10u, 0x1u);  // 00790FAC mov dword ptr [esp+0x10], 0x01
loc_00790FB4:
    Push(c, 0x0u);  // 00790FB4 push 0x00
    Push(c, 0xC569A492u);  // 00790FB6 push 0xC569A492
    c.ecx = c.esp + 0x8u;  // 00790FBB lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00790FBF push ecx
    Push(c, c.eax);  // 00790FC0 push eax
    CallAt(c, R32(0x92220Cu), 0x00790FC7);  // 00790FC1 call [0x0092220C]
    c.ecx = c.esp + 0x10u;  // 00790FC7 lea ecx, [esp+0x10]
    goto loc_0079100B;  // 00790FCB jmp 0x0079100B
loc_00790FCD:
    if (c.eax != 0x3u) goto loc_0079101B;  // 00790FD0 jnz 0x0079101B
    Push(c, 0x8223A0u);  // 00790FD2 push 0x8223A0
    c.ecx = c.esp + 0x8u;  // 00790FD7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00790FE0);  // 00790FDB call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 00790FE0 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x840u);  // 00790FE6 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 00790FEC push 0x00
    Push(c, 0xC569A492u);  // 00790FEE push 0xC569A492
    c.ecx = c.esp + 0xCu;  // 00790FF3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00790FF7 push ecx
    Push(c, c.eax);  // 00790FF8 push eax
    W32(c.esp + 0x20u, 0x2u);  // 00790FF9 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x92220Cu), 0x00791007);  // 00791001 call [0x0092220C]
    c.ecx = c.esp + 0x14u;  // 00791007 lea ecx, [esp+0x14]
loc_0079100B:
    c.esp = c.esp + 0x10u;  // 0079100B add esp, 0x10
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0079100E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079101B);  // 00791016 call 0x0011D640
loc_0079101B:
    c.ecx = R32(c.esp + 0x8u);  // 0079101B mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0079101F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00791026 add esp, 0x14
    return Ret(c);  // 00791029 ret
}

// BroLvl_drageeth_KellyCouldUseADialog (00791030): calls the script interface's Scr_RandomIntRange, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_KEL_Icouldusea", "BAN_BLO_SMI_Icouldusea", "BAN_BLO_KEL_Getoverher", "BAN_BLO_SMI_Getoverher"), ScrIface_Call20C ("BAN_BLO_SMI_Getdown"), ScrIface_Call20C ("BAN_BLO_KEL_Keepyourhe"), ScrIface_Call20C ("BAN_BLO_KEL_HaDidjasee"), ScrIface_Call20C ("BAN_BLO_Thatshowwedoiti"); in an SEH frame, its script strings released
void BroLvl_drageeth_KellyCouldUseADialog(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00791030 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00791036 push 0xFFFFFFFF
    Push(c, 0x369DD1u);  // 00791038 push 0x369DD1
    Push(c, c.eax);  // 0079103D push eax
    W32(c.fs_base, c.esp);  // 0079103E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00791045 sub esp, 0x08
    Push(c, 0x9u);  // 00791048 push 0x09
    Push(c, 0x1u);  // 0079104A push 0x01
    CallAt(c, R32(0x922234u), 0x00791052);  // 0079104C call [0x00922234]
    c.esp = c.esp + 0x8u;  // 00791052 add esp, 0x08
    if (c.eax == 0x1u) {  // 00791058 jnz 0x0079107D
        Push(c, 0x822438u);  // 0079105A push 0x822438
        c.ecx = c.esp + 0x4u;  // 0079105F lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x00791068);  // 00791063 call 0x0011EB50
        c.eax = R32(0x9220D8u);  // 00791068 mov eax, [0x009220D8]
        c.eax = R32(c.eax + 0x854u);  // 0079106D mov eax, [eax+0x854]
        W32(c.esp + 0x10u, 0x0u);  // 00791073 mov dword ptr [esp+0x10], 0x00
        goto loc_007910DE;  // 0079107B jmp 0x007910DE
    }
    if (c.eax == 0x2u) {  // 00791080 jnz 0x0079109A
        Push(c, 0x8196A8u);  // 00791082 push 0x8196A8
        c.ecx = c.esp + 0x4u;  // 00791087 lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x00791090);  // 0079108B call 0x0011EB50
        W32(c.esp + 0x10u, 0x1u);  // 00791090 mov dword ptr [esp+0x10], 0x01
        goto loc_007910D2;  // 00791098 jmp 0x007910D2
    }
    if (c.eax == 0x3u) {  // 0079109D jnz 0x007910B7
        Push(c, 0x822420u);  // 0079109F push 0x822420
        c.ecx = c.esp + 0x4u;  // 007910A4 lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x007910AD);  // 007910A8 call 0x0011EB50
        W32(c.esp + 0x10u, 0x2u);  // 007910AD mov dword ptr [esp+0x10], 0x02
        goto loc_007910D2;  // 007910B5 jmp 0x007910D2
    }
    if (c.eax != 0x4u) goto loc_007910FC;  // 007910BA jnz 0x007910FC
    Push(c, 0x822408u);  // 007910BC push 0x822408
    c.ecx = c.esp + 0x4u;  // 007910C1 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x007910CA);  // 007910C5 call 0x0011EB50
    W32(c.esp + 0x10u, 0x3u);  // 007910CA mov dword ptr [esp+0x10], 0x03
loc_007910D2:
    c.edx = R32(0x9220D8u);  // 007910D2 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x854u);  // 007910D8 mov eax, [edx+0x854]
loc_007910DE:
    Push(c, 0x0u);  // 007910DE push 0x00
    Push(c, 0xC569A492u);  // 007910E0 push 0xC569A492
    c.ecx = c.esp + 0x8u;  // 007910E5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007910E9 push ecx
    Push(c, c.eax);  // 007910EA push eax
    CallAt(c, R32(0x92220Cu), 0x007910F1);  // 007910EB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 007910F1 add esp, 0x10
    c.ecx = c.esp;  // 007910F4 lea ecx, [esp]
    goto loc_007911F4;  // 007910F7 jmp 0x007911F4
loc_007910FC:
    if (c.eax == 0x5u) {  // 007910FF jnz 0x0079113B
        Push(c, 0x81B4FCu);  // 00791101 push 0x81B4FC
        c.ecx = c.esp + 0x4u;  // 00791106 lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0079110F);  // 0079110A call 0x0011EB50
        c.eax = 0xC569A492u;  // 0079110F mov eax, 0xC569A492
        Push(c, c.eax);  // 00791114 push eax
        c.eax = R32(0x9220D8u);  // 00791115 mov eax, [0x009220D8]
        c.edx = c.esp + 0x4u;  // 0079111A lea edx, [esp+0x04]
        Push(c, c.edx);  // 0079111E push edx
        c.eax = c.eax + 0x854u;  // 0079111F add eax, 0x854
        Push(c, c.eax);  // 00791124 push eax
        W32(c.esp + 0x1Cu, 0x4u);  // 00791125 mov dword ptr [esp+0x1C], 0x04
        CallAt(c, 0x0011A7B0, 0x00791132);  // 0079112D call 0x0011A7B0
        c.ecx = c.esp + 0xCu;  // 00791132 lea ecx, [esp+0x0C]
        goto loc_007911F1;  // 00791136 jmp 0x007911F1
    }
    if (c.eax == 0x6u) {  // 0079113E jnz 0x00791179
        Push(c, 0x8223F0u);  // 00791140 push 0x8223F0
        c.ecx = c.esp + 0x4u;  // 00791145 lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0079114E);  // 00791149 call 0x0011EB50
        c.edx = R32(0x9220D8u);  // 0079114E mov edx, [0x009220D8]
        c.eax = 0xC569A492u;  // 00791154 mov eax, 0xC569A492
        Push(c, c.eax);  // 00791159 push eax
        c.ecx = c.esp + 0x4u;  // 0079115A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0079115E push ecx
        c.edx = c.edx + 0x854u;  // 0079115F add edx, 0x854
        Push(c, c.edx);  // 00791165 push edx
        W32(c.esp + 0x1Cu, 0x5u);  // 00791166 mov dword ptr [esp+0x1C], 0x05
        CallAt(c, 0x0011A7B0, 0x00791173);  // 0079116E call 0x0011A7B0
        c.ecx = c.esp + 0xCu;  // 00791173 lea ecx, [esp+0x0C]
        goto loc_007911F1;  // 00791177 jmp 0x007911F1
    }
    if (c.eax == 0x7u) {  // 0079117C jnz 0x007911B7
        Push(c, 0x808FECu);  // 0079117E push 0x808FEC
        c.ecx = c.esp + 0x4u;  // 00791183 lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0079118C);  // 00791187 call 0x0011EB50
        c.ecx = R32(0x9220D8u);  // 0079118C mov ecx, [0x009220D8]
        c.eax = 0xC569A492u;  // 00791192 mov eax, 0xC569A492
        Push(c, c.eax);  // 00791197 push eax
        c.eax = c.esp + 0x4u;  // 00791198 lea eax, [esp+0x04]
        Push(c, c.eax);  // 0079119C push eax
        c.ecx = c.ecx + 0x854u;  // 0079119D add ecx, 0x854
        Push(c, c.ecx);  // 007911A3 push ecx
        W32(c.esp + 0x1Cu, 0x6u);  // 007911A4 mov dword ptr [esp+0x1C], 0x06
        CallAt(c, 0x0011A7B0, 0x007911B1);  // 007911AC call 0x0011A7B0
        c.ecx = c.esp + 0xCu;  // 007911B1 lea ecx, [esp+0x0C]
        goto loc_007911F1;  // 007911B5 jmp 0x007911F1
    }
    if (c.eax != 0x8u) goto loc_00791201;  // 007911BA jnz 0x00791201
    Push(c, 0x808EB0u);  // 007911BC push 0x808EB0
    c.ecx = c.esp + 0x8u;  // 007911C1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007911CA);  // 007911C5 call 0x0011EB50
    c.eax = 0xC569A492u;  // 007911CA mov eax, 0xC569A492
    Push(c, c.eax);  // 007911CF push eax
    c.eax = R32(0x9220D8u);  // 007911D0 mov eax, [0x009220D8]
    c.edx = c.esp + 0x8u;  // 007911D5 lea edx, [esp+0x08]
    Push(c, c.edx);  // 007911D9 push edx
    c.eax = c.eax + 0x854u;  // 007911DA add eax, 0x854
    Push(c, c.eax);  // 007911DF push eax
    W32(c.esp + 0x1Cu, 0x7u);  // 007911E0 mov dword ptr [esp+0x1C], 0x07
    CallAt(c, 0x0011A7B0, 0x007911ED);  // 007911E8 call 0x0011A7B0
    c.ecx = c.esp + 0x10u;  // 007911ED lea ecx, [esp+0x10]
loc_007911F1:
    c.esp = c.esp + 0xCu;  // 007911F1 add esp, 0x0C
loc_007911F4:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007911F4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00791201);  // 007911FC call 0x0011D640
loc_00791201:
    c.ecx = R32(c.esp + 0x8u);  // 00791201 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00791205 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0079120C add esp, 0x14
    return Ret(c);  // 0079120F ret
}

// BroLvl_drageeth_LightSnowFx (00791220): calls the script interface's GScr_PlaySound ("snow_light_lo"); in an SEH frame, its script strings released
void BroLvl_drageeth_LightSnowFx(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00791220 push 0xFFFFFFFF
    Push(c, 0x369DE3u);  // 00791222 push 0x369DE3
    c.eax = R32(c.fs_base);  // 00791227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079122D push eax
    W32(c.fs_base, c.esp);  // 0079122E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00791235 push ecx
    Push(c, 0x820728u);  // 00791236 push 0x820728
    c.ecx = c.esp + 0x4u;  // 0079123B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00791244);  // 0079123F call 0x0011EB50
    c.ecx = R32(0x9220ECu);  // 00791244 mov ecx, [0x009220EC]
    Push(c, 0x0u);  // 0079124A push 0x00
    Push(c, 0x0u);  // 0079124C push 0x00
    Push(c, 0x0u);  // 0079124E push 0x00
    c.eax = c.esp + 0xCu;  // 00791250 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00791254 push eax
    Push(c, c.ecx);  // 00791255 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 00791256 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x00791264);  // 0079125E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00791264 add esp, 0x14
    c.ecx = c.esp;  // 00791267 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0079126A mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00791277);  // 00791272 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00791277 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0079127B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00791282 add esp, 0x10
    return Ret(c);  // 00791285 ret
}

// BroScr_TraceGroundPos_DRAGEETH (00791320): calls the script interface's GScr_LocationalTraceSurface; in an SEH frame, its script strings released
void BroScr_TraceGroundPos_DRAGEETH(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00791320 push 0xFFFFFFFF
    Push(c, 0x369E07u);  // 00791322 push 0x369E07
    c.eax = R32(c.fs_base);  // 00791327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079132D push eax
    W32(c.fs_base, c.esp);  // 0079132E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00791335 sub esp, 0x3C
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00791338 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 0079133E addss xmm0, [0x0083EEAC]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00791346 movss xmm1, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB9Cu);  // 0079134C subss xmm0, [0x0083EB9C]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 00791354 movss xmm2, dword ptr [esp+0x50]
    Push(c, c.esi);  // 0079135A push esi
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0079135B movss [esp+0x08], xmm1
    c.ecx = R32(c.esp + 0x8u);  // 00791361 mov ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00791365 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0079136B movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0xCu);  // 00791373 mov edx, [esp+0x0C]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 00791377 movss [esp+0x04], xmm2
    c.eax = R32(c.esp + 0x4u);  // 0079137D mov eax, [esp+0x04]
    c.esi = 0u;  // 00791381 xor esi, esi
    W32(c.esp + 0x14u, c.ecx);  // 00791383 mov [esp+0x14], ecx
    Push(c, c.esi);  // 00791387 push esi
    c.ecx = c.esp + 0x40u;  // 00791388 lea ecx, [esp+0x40]
    W32(c.esp + 0x14u, c.eax);  // 0079138C mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.edx);  // 00791390 mov [esp+0x1C], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00791394 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0079139A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007913A0 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.esi);  // 007913A6 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 007913AA movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007913B0 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007913B6 movss [esp+0x3C], xmm0
    CallAt(c, 0x0011D5D0, 0x007913C1);  // 007913BC call 0x0011D5D0
    Push(c, c.esi);  // 007913C1 push esi
    Push(c, c.esi);  // 007913C2 push esi
    c.eax = c.esp + 0x18u;  // 007913C3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007913C7 push eax
    c.ecx = c.esp + 0x60u;  // 007913C8 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 007913CC push ecx
    c.edx = c.esp + 0x2Cu;  // 007913CD lea edx, [esp+0x2C]
    Push(c, c.edx);  // 007913D1 push edx
    W32(c.esp + 0x5Cu, c.esi);  // 007913D2 mov [esp+0x5C], esi
    CallAt(c, R32(0x922414u), 0x007913DC);  // 007913D6 call [0x00922414]
    c.esi = R32(c.esp + 0x64u);  // 007913DC mov esi, [esp+0x64]
    c.ecx = R32(c.esp + 0x34u);  // 007913E0 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 007913E4 mov edx, [esp+0x38]
    c.eax = c.esi;  // 007913E8 mov eax, esi
    W32(c.eax, c.ecx);  // 007913EA mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 007913EC mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 007913F0 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 007913F3 mov [eax+0x08], ecx
    c.esp = c.esp + 0x14u;  // 007913F6 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 007913F9 lea ecx, [esp+0x3C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 007913FD mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079140A);  // 00791405 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0079140A mov ecx, [esp+0x40]
    c.eax = c.esi;  // 0079140E mov eax, esi
    c.esi = Pop(c);  // 00791410 pop esi
    W32(c.fs_base, c.ecx);  // 00791411 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x48u;  // 00791418 add esp, 0x48
    return Ret(c);  // 0079141B ret
}

// BroLvl_drageeth_SetSightFlagsIfAlive (007920D0): calls the script interface's Ent_SetSightFlags (3 times), the script interface's GScr_IsAlive, the script interface's ScrActor_SetFloat_130c, the script interface's Ent_SetSightFlags, the script interface's ScrActor_SetFloat_130c (3 times)
void BroLvl_drageeth_SetSightFlagsIfAlive(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 007920D0 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x914u);  // 007920D5 mov ecx, [eax+0x914]
    Push(c, 0x0u);  // 007920DB push 0x00
    Push(c, 0x1u);  // 007920DD push 0x01
    Push(c, 0x1u);  // 007920DF push 0x01
    Push(c, c.ecx);  // 007920E1 push ecx
    CallAt(c, R32(0x9223A0u), 0x007920E8);  // 007920E2 call [0x009223A0]
    c.edx = R32(0x9220D8u);  // 007920E8 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8D4u);  // 007920EE mov eax, [edx+0x8D4]
    Push(c, 0x0u);  // 007920F4 push 0x00
    Push(c, 0x1u);  // 007920F6 push 0x01
    Push(c, 0x1u);  // 007920F8 push 0x01
    Push(c, c.eax);  // 007920FA push eax
    CallAt(c, R32(0x9223A0u), 0x00792101);  // 007920FB call [0x009223A0]
    c.ecx = R32(0x9220D8u);  // 00792101 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x840u);  // 00792107 mov edx, [ecx+0x840]
    Push(c, 0x0u);  // 0079210D push 0x00
    Push(c, 0x1u);  // 0079210F push 0x01
    Push(c, 0x1u);  // 00792111 push 0x01
    Push(c, c.edx);  // 00792113 push edx
    CallAt(c, R32(0x9223A0u), 0x0079211A);  // 00792114 call [0x009223A0]
    c.eax = R32(0x9220D8u);  // 0079211A mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x854u);  // 0079211F mov eax, [eax+0x854]
    Push(c, c.eax);  // 00792125 push eax
    CallAt(c, R32(0x922210u), 0x0079212C);  // 00792126 call [0x00922210]
    c.esp = c.esp + 0x34u;  // 0079212C add esp, 0x34
    if (c.eax != 0) {  // 00792131 jz 0x00792163
        c.ecx = R32(0x9220D8u);  // 00792133 mov ecx, [0x009220D8]
        c.edx = R32(c.ecx + 0x854u);  // 00792139 mov edx, [ecx+0x854]
        Push(c, 0x0u);  // 0079213F push 0x00
        Push(c, c.edx);  // 00792141 push edx
        CallAt(c, R32(0x922D54u), 0x00792148);  // 00792142 call [0x00922D54]
        c.eax = R32(0x9220D8u);  // 00792148 mov eax, [0x009220D8]
        c.ecx = R32(c.eax + 0x854u);  // 0079214D mov ecx, [eax+0x854]
        Push(c, 0x0u);  // 00792153 push 0x00
        Push(c, 0x1u);  // 00792155 push 0x01
        Push(c, 0x1u);  // 00792157 push 0x01
        Push(c, c.ecx);  // 00792159 push ecx
        CallAt(c, R32(0x9223A0u), 0x00792160);  // 0079215A call [0x009223A0]
        c.esp = c.esp + 0x18u;  // 00792160 add esp, 0x18
    }
    c.edx = R32(0x9220D8u);  // 00792163 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 00792169 mov eax, [edx+0x914]
    Push(c, 0x0u);  // 0079216F push 0x00
    Push(c, c.eax);  // 00792171 push eax
    CallAt(c, R32(0x922D54u), 0x00792178);  // 00792172 call [0x00922D54]
    c.ecx = R32(0x9220D8u);  // 00792178 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x8D4u);  // 0079217E mov edx, [ecx+0x8D4]
    Push(c, 0x0u);  // 00792184 push 0x00
    Push(c, c.edx);  // 00792186 push edx
    CallAt(c, R32(0x922D54u), 0x0079218D);  // 00792187 call [0x00922D54]
    c.eax = R32(0x9220D8u);  // 0079218D mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x840u);  // 00792192 mov ecx, [eax+0x840]
    Push(c, 0x0u);  // 00792198 push 0x00
    Push(c, c.ecx);  // 0079219A push ecx
    CallAt(c, R32(0x922D54u), 0x007921A1);  // 0079219B call [0x00922D54]
    c.esp = c.esp + 0x18u;  // 007921A1 add esp, 0x18
    return Ret(c);  // 007921A4 ret
}

// BroLvl_drageeth_SetSightFlagsIfAliveB (007921B0): calls the script interface's Ent_SetSightFlags (3 times), the script interface's GScr_IsAlive, the script interface's ScrActor_SetFloat_130c, the script interface's Ent_SetSightFlags, the script interface's ScrActor_SetFloat_130c (3 times)
void BroLvl_drageeth_SetSightFlagsIfAliveB(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 007921B0 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x914u);  // 007921B5 mov ecx, [eax+0x914]
    Push(c, 0x0u);  // 007921BB push 0x00
    Push(c, 0x0u);  // 007921BD push 0x00
    Push(c, 0x0u);  // 007921BF push 0x00
    Push(c, c.ecx);  // 007921C1 push ecx
    CallAt(c, R32(0x9223A0u), 0x007921C8);  // 007921C2 call [0x009223A0]
    c.edx = R32(0x9220D8u);  // 007921C8 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8D4u);  // 007921CE mov eax, [edx+0x8D4]
    Push(c, 0x0u);  // 007921D4 push 0x00
    Push(c, 0x0u);  // 007921D6 push 0x00
    Push(c, 0x0u);  // 007921D8 push 0x00
    Push(c, c.eax);  // 007921DA push eax
    CallAt(c, R32(0x9223A0u), 0x007921E1);  // 007921DB call [0x009223A0]
    c.ecx = R32(0x9220D8u);  // 007921E1 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x840u);  // 007921E7 mov edx, [ecx+0x840]
    Push(c, 0x0u);  // 007921ED push 0x00
    Push(c, 0x0u);  // 007921EF push 0x00
    Push(c, 0x0u);  // 007921F1 push 0x00
    Push(c, c.edx);  // 007921F3 push edx
    CallAt(c, R32(0x9223A0u), 0x007921FA);  // 007921F4 call [0x009223A0]
    c.eax = R32(0x9220D8u);  // 007921FA mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x854u);  // 007921FF mov eax, [eax+0x854]
    Push(c, c.eax);  // 00792205 push eax
    CallAt(c, R32(0x922210u), 0x0079220C);  // 00792206 call [0x00922210]
    c.esp = c.esp + 0x34u;  // 0079220C add esp, 0x34
    if (c.eax != 0) {  // 00792211 jz 0x00792246
        c.ecx = R32(0x9220D8u);  // 00792213 mov ecx, [0x009220D8]
        c.edx = R32(c.ecx + 0x854u);  // 00792219 mov edx, [ecx+0x854]
        Push(c, 0x3F800000u);  // 0079221F push 0x3F800000
        Push(c, c.edx);  // 00792224 push edx
        CallAt(c, R32(0x922D54u), 0x0079222B);  // 00792225 call [0x00922D54]
        c.eax = R32(0x9220D8u);  // 0079222B mov eax, [0x009220D8]
        c.ecx = R32(c.eax + 0x854u);  // 00792230 mov ecx, [eax+0x854]
        Push(c, 0x0u);  // 00792236 push 0x00
        Push(c, 0x0u);  // 00792238 push 0x00
        Push(c, 0x0u);  // 0079223A push 0x00
        Push(c, c.ecx);  // 0079223C push ecx
        CallAt(c, R32(0x9223A0u), 0x00792243);  // 0079223D call [0x009223A0]
        c.esp = c.esp + 0x18u;  // 00792243 add esp, 0x18
    }
    c.edx = R32(0x9220D8u);  // 00792246 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079224C mov eax, [edx+0x914]
    Push(c, 0x3F800000u);  // 00792252 push 0x3F800000
    Push(c, c.eax);  // 00792257 push eax
    CallAt(c, R32(0x922D54u), 0x0079225E);  // 00792258 call [0x00922D54]
    c.ecx = R32(0x9220D8u);  // 0079225E mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x8D4u);  // 00792264 mov edx, [ecx+0x8D4]
    Push(c, 0x3F800000u);  // 0079226A push 0x3F800000
    Push(c, c.edx);  // 0079226F push edx
    CallAt(c, R32(0x922D54u), 0x00792276);  // 00792270 call [0x00922D54]
    c.eax = R32(0x9220D8u);  // 00792276 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x840u);  // 0079227B mov ecx, [eax+0x840]
    Push(c, 0x3F800000u);  // 00792281 push 0x3F800000
    Push(c, c.ecx);  // 00792286 push ecx
    CallAt(c, R32(0x922D54u), 0x0079228D);  // 00792287 call [0x00922D54]
    c.esp = c.esp + 0x18u;  // 0079228D add esp, 0x18
    return Ret(c);  // 00792290 ret
}

// LevelScript_dragons_teeth_AnimHandles_dragons_teeth_building (007924A0): no calls: works on its arguments and the words they point to
void LevelScript_dragons_teeth_AnimHandles_dragons_teeth_building(X86Context& c) {
    c.edx = c.edx + 0x58C7E5A0u;  // 007924A0 add edx, 0x58C7E5A0
    if (c.edx > 0xDu) goto loc_007925A9;  // 007924A9 jnbe 0x007925A9
    switch (R32(c.edx * 4 + 0x7925ACu)) {  // 007924AF jmp [edx*4+0x7925AC]
    case 0x792522u: goto loc_00792522;
    case 0x792507u: goto loc_00792507;
    case 0x792558u: goto loc_00792558;
    case 0x79253Du: goto loc_0079253D;
    case 0x7924B6u: goto loc_007924B6;
    case 0x7925A9u: goto loc_007925A9;
    case 0x7924ECu: goto loc_007924EC;
    case 0x7924D1u: goto loc_007924D1;
    case 0x79258Eu: goto loc_0079258E;
    case 0x792573u: goto loc_00792573;
    default: return Jump(c, R32(c.edx * 4 + 0x7925ACu));
    }
loc_007924B6:
    if (c.eax != 0) {  // 007924B8 jz 0x007924C8
        c.ecx = R32(0x8CC9D0u);  // 007924BA mov ecx, [0x008CC9D0]
        W32(c.eax, c.ecx);  // 007924C0 mov [eax], ecx
        c.eax = R32(0x8CC9D0u);  // 007924C2 mov eax, [0x008CC9D0]
        return Ret(c);  // 007924C7 ret
    }
    W32(0x8CC9D0u, c.ecx);  // 007924C8 mov [0x008CC9D0], ecx
    c.eax = c.ecx;  // 007924CE mov eax, ecx
    return Ret(c);  // 007924D0 ret
loc_007924D1:
    if (c.eax != 0) {  // 007924D3 jz 0x007924E3
        c.edx = R32(0x8CC9DCu);  // 007924D5 mov edx, [0x008CC9DC]
        W32(c.eax, c.edx);  // 007924DB mov [eax], edx
        c.eax = R32(0x8CC9DCu);  // 007924DD mov eax, [0x008CC9DC]
        return Ret(c);  // 007924E2 ret
    }
    W32(0x8CC9DCu, c.ecx);  // 007924E3 mov [0x008CC9DC], ecx
    c.eax = c.ecx;  // 007924E9 mov eax, ecx
    return Ret(c);  // 007924EB ret
loc_007924EC:
    if (c.eax != 0) {  // 007924EE jz 0x007924FE
        c.ecx = R32(0x8CC9E8u);  // 007924F0 mov ecx, [0x008CC9E8]
        W32(c.eax, c.ecx);  // 007924F6 mov [eax], ecx
        c.eax = R32(0x8CC9E8u);  // 007924F8 mov eax, [0x008CC9E8]
        return Ret(c);  // 007924FD ret
    }
    W32(0x8CC9E8u, c.ecx);  // 007924FE mov [0x008CC9E8], ecx
    c.eax = c.ecx;  // 00792504 mov eax, ecx
    return Ret(c);  // 00792506 ret
loc_00792507:
    if (c.eax != 0) {  // 00792509 jz 0x00792519
        c.edx = R32(0x8CC9F4u);  // 0079250B mov edx, [0x008CC9F4]
        W32(c.eax, c.edx);  // 00792511 mov [eax], edx
        c.eax = R32(0x8CC9F4u);  // 00792513 mov eax, [0x008CC9F4]
        return Ret(c);  // 00792518 ret
    }
    W32(0x8CC9F4u, c.ecx);  // 00792519 mov [0x008CC9F4], ecx
    c.eax = c.ecx;  // 0079251F mov eax, ecx
    return Ret(c);  // 00792521 ret
loc_00792522:
    if (c.eax != 0) {  // 00792524 jz 0x00792534
        c.ecx = R32(0x8CCA00u);  // 00792526 mov ecx, [0x008CCA00]
        W32(c.eax, c.ecx);  // 0079252C mov [eax], ecx
        c.eax = R32(0x8CCA00u);  // 0079252E mov eax, [0x008CCA00]
        return Ret(c);  // 00792533 ret
    }
    W32(0x8CCA00u, c.ecx);  // 00792534 mov [0x008CCA00], ecx
    c.eax = c.ecx;  // 0079253A mov eax, ecx
    return Ret(c);  // 0079253C ret
loc_0079253D:
    if (c.eax != 0) {  // 0079253F jz 0x0079254F
        c.edx = R32(0x8CCA0Cu);  // 00792541 mov edx, [0x008CCA0C]
        W32(c.eax, c.edx);  // 00792547 mov [eax], edx
        c.eax = R32(0x8CCA0Cu);  // 00792549 mov eax, [0x008CCA0C]
        return Ret(c);  // 0079254E ret
    }
    W32(0x8CCA0Cu, c.ecx);  // 0079254F mov [0x008CCA0C], ecx
    c.eax = c.ecx;  // 00792555 mov eax, ecx
    return Ret(c);  // 00792557 ret
loc_00792558:
    if (c.eax != 0) {  // 0079255A jz 0x0079256A
        c.ecx = R32(0x8CCA18u);  // 0079255C mov ecx, [0x008CCA18]
        W32(c.eax, c.ecx);  // 00792562 mov [eax], ecx
        c.eax = R32(0x8CCA18u);  // 00792564 mov eax, [0x008CCA18]
        return Ret(c);  // 00792569 ret
    }
    W32(0x8CCA18u, c.ecx);  // 0079256A mov [0x008CCA18], ecx
    c.eax = c.ecx;  // 00792570 mov eax, ecx
    return Ret(c);  // 00792572 ret
loc_00792573:
    if (c.eax != 0) {  // 00792575 jz 0x00792585
        c.edx = R32(0x8CCA24u);  // 00792577 mov edx, [0x008CCA24]
        W32(c.eax, c.edx);  // 0079257D mov [eax], edx
        c.eax = R32(0x8CCA24u);  // 0079257F mov eax, [0x008CCA24]
        return Ret(c);  // 00792584 ret
    }
    W32(0x8CCA24u, c.ecx);  // 00792585 mov [0x008CCA24], ecx
    c.eax = c.ecx;  // 0079258B mov eax, ecx
    return Ret(c);  // 0079258D ret
loc_0079258E:
    if (c.eax != 0) {  // 00792590 jz 0x007925A0
        c.ecx = R32(0x8CCA30u);  // 00792592 mov ecx, [0x008CCA30]
        W32(c.eax, c.ecx);  // 00792598 mov [eax], ecx
        c.eax = R32(0x8CCA30u);  // 0079259A mov eax, [0x008CCA30]
        return Ret(c);  // 0079259F ret
    }
    W32(0x8CCA30u, c.ecx);  // 007925A0 mov [0x008CCA30], ecx
    c.eax = c.ecx;  // 007925A6 mov eax, ecx
    return Ret(c);  // 007925A8 ret
loc_007925A9:
    c.eax = 0u;  // 007925A9 xor eax, eax
    return Ret(c);  // 007925AB ret
}

// LevelScript_dragons_teeth_AnimHandle_GetSet (007925F0): calls BroScr_AnimHandle_GetSet, a tail jump to LevelScript_dragons_teeth_AnimHandles_generic_human, a tail jump to LevelScript_dragons_teeth_AnimHandles_dragons_teeth_drones, a tail jump to LevelScript_dragons_teeth_AnimHandles_dragons_teeth_building
void LevelScript_dragons_teeth_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 007925F0 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 007925F1 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 007925F5 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 007925F6 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 007925FA push esi
    c.esi = R32(c.esp + 0x18u);  // 007925FB mov esi, [esp+0x18]
    Push(c, c.edi);  // 007925FF push edi
    c.edi = R32(c.esp + 0x14u);  // 00792600 mov edi, [esp+0x14]
    Push(c, c.ebx);  // 00792604 push ebx
    Push(c, c.esi);  // 00792605 push esi
    Push(c, c.ebp);  // 00792606 push ebp
    Push(c, c.edi);  // 00792607 push edi
    CallAt(c, 0x00124AB0, 0x0079260D);  // 00792608 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 0079260D add esp, 0x10
    if (c.eax != 0) {  // 00792612 jz 0x0079261E
        c.edi = Pop(c);  // 00792614 pop edi
        c.esi = Pop(c);  // 00792615 pop esi
        c.ebp = Pop(c);  // 00792616 pop ebp
        c.eax = 0x1u;  // 00792617 mov eax, 0x01
        c.ebx = Pop(c);  // 0079261C pop ebx
        return Ret(c);  // 0079261D ret
    }
    if (c.edi > 0xB7238101u) goto loc_00792687;  // 00792624 jnbe 0x00792687
    if (c.edi != 0xB7238101u) {  // 00792626 jz 0x00792656
        if (c.edi != 0xCA80D4u) {  // 0079262E jz 0x00792647
            if (c.edi != 0x3B8FE918u) goto loc_0079265E;  // 00792636 jnz 0x0079265E
            c.edi = Pop(c);  // 00792638 pop edi
            c.eax = c.esi;  // 00792639 mov eax, esi
            c.esi = Pop(c);  // 0079263B pop esi
            c.ecx = c.ebp;  // 0079263C mov ecx, ebp
            c.ebp = Pop(c);  // 0079263E pop ebp
            c.edx = c.ebx;  // 0079263F mov edx, ebx
            c.ebx = Pop(c);  // 00792641 pop ebx
            return Jump(c, 0x00792420);  // 00792642 jmp 0x00792420
        }
        c.edi = Pop(c);  // 00792647 pop edi
        c.eax = c.esi;  // 00792648 mov eax, esi
        c.esi = Pop(c);  // 0079264A pop esi
        c.ecx = c.ebp;  // 0079264B mov ecx, ebp
        c.ebp = Pop(c);  // 0079264D pop ebp
        c.edx = c.ebx;  // 0079264E mov edx, ebx
        c.ebx = Pop(c);  // 00792650 pop ebx
        return Jump(c, 0x007922A0);  // 00792651 jmp 0x007922A0
    }
    if (c.ebp == 0x79DB1BA5u) goto loc_00792665;  // 0079265C jz 0x00792665
loc_0079265E:
    c.edi = Pop(c);  // 0079265E pop edi
    c.esi = Pop(c);  // 0079265F pop esi
    c.ebp = Pop(c);  // 00792660 pop ebp
    c.eax = 0u;  // 00792661 xor eax, eax
    c.ebx = Pop(c);  // 00792663 pop ebx
    return Ret(c);  // 00792664 ret
loc_00792665:
    if (c.esi != 0) {  // 00792667 jz 0x0079267A
        c.eax = R32(0x8CC9C4u);  // 00792669 mov eax, [0x008CC9C4]
        c.edi = Pop(c);  // 0079266E pop edi
        W32(c.esi, c.eax);  // 0079266F mov [esi], eax
        c.eax = R32(0x8CC9C4u);  // 00792671 mov eax, [0x008CC9C4]
        c.esi = Pop(c);  // 00792676 pop esi
        c.ebp = Pop(c);  // 00792677 pop ebp
        c.ebx = Pop(c);  // 00792678 pop ebx
        return Ret(c);  // 00792679 ret
    }
    c.edi = Pop(c);  // 0079267A pop edi
    c.esi = Pop(c);  // 0079267B pop esi
    c.ebp = Pop(c);  // 0079267C pop ebp
    W32(0x8CC9C4u, c.ebx);  // 0079267D mov [0x008CC9C4], ebx
    c.eax = c.ebx;  // 00792683 mov eax, ebx
    c.ebx = Pop(c);  // 00792685 pop ebx
    return Ret(c);  // 00792686 ret
loc_00792687:
    if (c.edi != 0xE623B595u) goto loc_0079265E;  // 0079268D jnz 0x0079265E
    c.edi = Pop(c);  // 0079268F pop edi
    c.eax = c.esi;  // 00792690 mov eax, esi
    c.esi = Pop(c);  // 00792692 pop esi
    c.edx = c.ebp;  // 00792693 mov edx, ebp
    c.ebp = Pop(c);  // 00792695 pop ebp
    c.ecx = c.ebx;  // 00792696 mov ecx, ebx
    c.ebx = Pop(c);  // 00792698 pop ebx
    return Jump(c, 0x007924A0);  // 00792699 jmp 0x007924A0
}

// LevelScript_dragons_teeth_AnimHandle_Lookup (007926A0): calls BroScr_AnimHandle_Lookup, LevelScript_dragons_teeth_AnimHandles_generic_human, LevelScript_dragons_teeth_AnimHandles_dragons_teeth_drones, LevelScript_dragons_teeth_AnimHandles_dragons_teeth_building
void LevelScript_dragons_teeth_AnimHandle_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 007926A0 push ecx
    Push(c, c.esi);  // 007926A1 push esi
    c.esi = R32(c.esp + 0xCu);  // 007926A2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 007926A6 push edi
    c.edi = R32(c.esp + 0x14u);  // 007926A7 mov edi, [esp+0x14]
    Push(c, c.edi);  // 007926AB push edi
    Push(c, c.esi);  // 007926AC push esi
    CallAt(c, 0x00124BE0, 0x007926B2);  // 007926AD call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 007926B2 add esp, 0x08
    if (c.eax != 0) goto loc_00792728;  // 007926B7 jnz 0x00792728
    if (c.esi <= 0xB7238101u) {  // 007926BF jnbe 0x0079270D
        if (c.esi != 0xB7238101u) {  // 007926C1 jz 0x007926F5
            if (c.esi != 0xCA80D4u) {  // 007926C9 jz 0x007926E4
                if (c.esi != 0x3B8FE918u) goto loc_00792715;  // 007926D1 jnz 0x00792715
                c.edx = 0u;  // 007926D3 xor edx, edx
                c.eax = c.esp + 0x8u;  // 007926D5 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 007926D9 mov ecx, edi
                CallAt(c, 0x00792420, 0x007926E0);  // 007926DB call 0x00792420
                c.edi = Pop(c);  // 007926E0 pop edi
                c.esi = Pop(c);  // 007926E1 pop esi
                c.ecx = Pop(c);  // 007926E2 pop ecx
                return Ret(c);  // 007926E3 ret
            }
            c.edx = 0u;  // 007926E4 xor edx, edx
            c.eax = c.esp + 0x8u;  // 007926E6 lea eax, [esp+0x08]
            c.ecx = c.edi;  // 007926EA mov ecx, edi
            CallAt(c, 0x007922A0, 0x007926F1);  // 007926EC call 0x007922A0
            c.edi = Pop(c);  // 007926F1 pop edi
            c.esi = Pop(c);  // 007926F2 pop esi
            c.ecx = Pop(c);  // 007926F3 pop ecx
            return Ret(c);  // 007926F4 ret
        }
        c.ecx = R32(0x8CC9C4u);  // 007926F5 mov ecx, [0x008CC9C4]
        c.eax = 0u;  // 007926FB xor eax, eax
        SetLow8(c.eax, (c.edi != 0x79DB1BA5u) ? 1u : 0u);  // 00792703 setnz al
        c.edi = Pop(c);  // 00792706 pop edi
        c.esi = Pop(c);  // 00792707 pop esi
        c.eax = c.eax - 1u;  // 00792708 dec eax
        c.eax = c.eax & c.ecx;  // 00792709 and eax, ecx
        c.ecx = Pop(c);  // 0079270B pop ecx
        return Ret(c);  // 0079270C ret
    }
    if (c.esi == 0xE623B595u) goto loc_0079271B;  // 00792713 jz 0x0079271B
loc_00792715:
    c.edi = Pop(c);  // 00792715 pop edi
    c.eax = 0u;  // 00792716 xor eax, eax
    c.esi = Pop(c);  // 00792718 pop esi
    c.ecx = Pop(c);  // 00792719 pop ecx
    return Ret(c);  // 0079271A ret
loc_0079271B:
    c.ecx = 0u;  // 0079271B xor ecx, ecx
    c.eax = c.esp + 0x8u;  // 0079271D lea eax, [esp+0x08]
    c.edx = c.edi;  // 00792721 mov edx, edi
    CallAt(c, 0x007924A0, 0x00792728);  // 00792723 call 0x007924A0
loc_00792728:
    c.edi = Pop(c);  // 00792728 pop edi
    c.esi = Pop(c);  // 00792729 pop esi
    c.ecx = Pop(c);  // 0079272A pop ecx
    return Ret(c);  // 0079272B ret
}

// BroLvl_drageeth_KickMetalDoor (00792A10): calls the script interface's GScr_PlaySound ("Door_Kick_Metal"), the script interface's GScr_ConnectPaths, the script interface's Scr_RandomIntRange, the script interface's Ent_RotateYaw; in an SEH frame, its script strings released
void BroLvl_drageeth_KickMetalDoor(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00792A10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00792A16 push 0xFFFFFFFF
    Push(c, 0x369F3Fu);  // 00792A18 push 0x369F3F
    Push(c, c.eax);  // 00792A1D push eax
    W32(c.fs_base, c.esp);  // 00792A1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00792A25 sub esp, 0x08
    Push(c, c.esi);  // 00792A28 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00792A29 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 00792A2D push esi
    CallAt(c, R32(0x922214u), 0x00792A34);  // 00792A2E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00792A34 add esp, 0x04
    if (c.eax != 0) {  // 00792A39 jz 0x00792ABF
        Push(c, 0x80B694u);  // 00792A3F push 0x80B694
        c.ecx = c.esp + 0x8u;  // 00792A44 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00792A4D);  // 00792A48 call 0x0011EB50
        Push(c, 0x0u);  // 00792A4D push 0x00
        Push(c, 0x0u);  // 00792A4F push 0x00
        Push(c, 0x0u);  // 00792A51 push 0x00
        c.eax = c.esp + 0x10u;  // 00792A53 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00792A57 push eax
        Push(c, c.esi);  // 00792A58 push esi
        W32(c.esp + 0x28u, 0x0u);  // 00792A59 mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221DCu), 0x00792A67);  // 00792A61 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00792A67 add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 00792A6A lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00792A6E mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00792A7B);  // 00792A76 call 0x0011D640
        Push(c, c.esi);  // 00792A7B push esi
        CallAt(c, R32(0x922574u), 0x00792A82);  // 00792A7C call [0x00922574]
        Push(c, 0x64u);  // 00792A82 push 0x64
        Push(c, 0x5Au);  // 00792A84 push 0x5A
        CallAt(c, R32(0x922234u), 0x00792A8C);  // 00792A86 call [0x00922234]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x2Cu)));  // 00792A8C imul eax, [esp+0x2C]
        c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x30u)));  // 00792A91 cvtsi2ss xmm0, [esp+0x30]
        c.esp = c.esp + 0xCu;  // 00792A97 add esp, 0x0C
        W32(c.esp + 0x8u, c.eax);  // 00792A9A mov [esp+0x08], eax
        Push(c, 0x0u);  // 00792A9E push 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00792AA0 fild [esp+0x0C]
        Push(c, 0x0u);  // 00792AA4 push 0x00
        Push(c, c.ecx);  // 00792AA6 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00792AA7 movss [esp], xmm0
        FstpF(c, c.esp + 0x14u);  // 00792AAC fstp [esp+0x14]
        c.ecx = R32(c.esp + 0x14u);  // 00792AB0 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00792AB4 push ecx
        Push(c, c.esi);  // 00792AB5 push esi
        CallAt(c, R32(0x9227B0u), 0x00792ABC);  // 00792AB6 call [0x009227B0]
        c.esp = c.esp + 0x14u;  // 00792ABC add esp, 0x14
    }
    c.ecx = R32(c.esp + 0xCu);  // 00792ABF mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 00792AC3 pop esi
    W32(c.fs_base, c.ecx);  // 00792AC4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00792ACB add esp, 0x14
    return Ret(c);  // 00792ACE ret
}

// BroLvl_drageeth_StartLoopingFxThreads (007940D0): calls Scr_StartThreadFunctor1 ("artillery_snow"), Scr_StartThreadFunctor1; threads of BroScr_StartLoopingFx
void BroLvl_drageeth_StartLoopingFxThreads(X86Context& c) {
    c.ecx = R32(0x9220D8u);  // 007940D0 mov ecx, [0x009220D8]
    Push(c, 0x821284u);  // 007940D6 push 0x821284
    c.ecx = c.ecx + 0x6E8u;  // 007940DB add ecx, 0x6E8
    CallAt(c, 0x0011DD20, 0x007940E6);  // 007940E1 call 0x0011DD20
    c.eax = R32(0x9220D8u);  // 007940E6 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007940ED jz 0x007940F4
        c.ecx = c.eax + 0x4u;  // 007940EF lea ecx, [eax+0x04]
        goto loc_007940F6;  // 007940F2 jmp 0x007940F6
    }
    c.ecx = 0u;  // 007940F4 xor ecx, ecx
loc_007940F6:
    Push(c, c.ecx);  // 007940F6 push ecx
    c.ecx = R32(c.ecx);  // 007940F7 mov ecx, [ecx]
    c.eax = c.esp;  // 007940F9 mov eax, esp
    Push(c, 0x164750u);  // 007940FB push 0x164750
    Push(c, 0x0u);  // 00794100 push 0x00
    Push(c, 0x0u);  // 00794102 push 0x00
    Push(c, 0x0u);  // 00794104 push 0x00
    Push(c, 0x0u);  // 00794106 push 0x00
    W32(c.eax, c.ecx);  // 00794108 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0079410F);  // 0079410A call 0x0011A910
    c.eax = R32(0x9220D8u);  // 0079410F mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00794114 add esp, 0x18
    if (c.eax != 0) {  // 00794119 jz 0x00794120
        c.eax = c.eax + 0x4u;  // 0079411B add eax, 0x04
        goto loc_00794122;  // 0079411E jmp 0x00794122
    }
    c.eax = 0u;  // 00794120 xor eax, eax
loc_00794122:
    c.edx = R32(c.eax);  // 00794122 mov edx, [eax]
    Push(c, c.ecx);  // 00794124 push ecx
    c.ecx = c.esp;  // 00794125 mov ecx, esp
    Push(c, 0x791220u);  // 00794127 push 0x791220
    Push(c, 0x0u);  // 0079412C push 0x00
    Push(c, 0x0u);  // 0079412E push 0x00
    Push(c, 0x0u);  // 00794130 push 0x00
    Push(c, 0x0u);  // 00794132 push 0x00
    W32(c.ecx, c.edx);  // 00794134 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0079413B);  // 00794136 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0079413B add esp, 0x18
    return Ret(c);  // 0079413E ret
}

// BroLvl_drageeth_SpawnOriginSound (00794CA0): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x10 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_drageeth_SpawnOriginSound(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00794CA0 push 0xFFFFFFFF
    Push(c, 0x36A20Du);  // 00794CA2 push 0x36A20D
    c.eax = R32(c.fs_base);  // 00794CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00794CAD push eax
    W32(c.fs_base, c.esp);  // 00794CAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00794CB5 sub esp, 0x1C
    Push(c, c.esi);  // 00794CB8 push esi
    Push(c, 0x83AB88u);  // 00794CB9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 00794CBE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00794CC7);  // 00794CC2 call 0x0011EB50
    c.eax = R32(0x9220ECu);  // 00794CC7 mov eax, [0x009220EC]
    Push(c, c.eax);  // 00794CCC push eax
    c.ecx = c.esp + 0x18u;  // 00794CCD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00794CD1 push ecx
    W32(c.esp + 0x30u, 0x0u);  // 00794CD2 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x922B20u), 0x00794CE0);  // 00794CDA call [0x00922B20]
    c.edx = R32(c.eax);  // 00794CE0 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00794CE2 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 00794CE6 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00794CE9 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 00794CED mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00794CF0 push 0x00
    c.eax = c.esp + 0x14u;  // 00794CF2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00794CF6 push eax
    c.ecx = c.esp + 0x14u;  // 00794CF7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00794CFB push ecx
    W32(c.esp + 0x24u, c.edx);  // 00794CFC mov [esp+0x24], edx
    CallAt(c, R32(0x9222F0u), 0x00794D06);  // 00794D00 call [0x009222F0]
    c.edx = R32(0x9220D8u);  // 00794D06 mov edx, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 00794D0C add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00794D0F lea ecx, [esp+0x04]
    W32(c.edx + 0x924u, c.eax);  // 00794D13 mov [edx+0x924], eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00794D19 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00794D26);  // 00794D21 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 00794D26 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x924u);  // 00794D2B mov ecx, [eax+0x924]
    c.edx = R32(0x9220ECu);  // 00794D31 mov edx, [0x009220EC]
    Push(c, c.ecx);  // 00794D37 push ecx
    Push(c, c.edx);  // 00794D38 push edx
    CallAt(c, R32(0x9224FCu), 0x00794D3F);  // 00794D39 call [0x009224FC]
    c.eax = R32(0x9220D8u);  // 00794D3F mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00794D44 add esp, 0x08
    if (c.eax != 0) {  // 00794D49 jz 0x00794D50
        c.eax = c.eax + 0x4u;  // 00794D4B add eax, 0x04
        goto loc_00794D52;  // 00794D4E jmp 0x00794D52
    }
    c.eax = 0u;  // 00794D50 xor eax, eax
loc_00794D52:
    c.esi = R32(c.eax);  // 00794D52 mov esi, [eax]
    Push(c, 0x14u);  // 00794D54 push 0x14
    CallAt(c, R32(0x922928u), 0x00794D5C);  // 00794D56 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00794D5C add esp, 0x04
    if (c.eax != 0) {  // 00794D61 jz 0x00794D80
        c.ecx = R32(c.esp + 0x34u);  // 00794D63 mov ecx, [esp+0x34]
        W32(c.eax, 0x7F4BE4u);  // 00794D67 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00794D6D mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00794D74 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00794D77 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00794D7A mov byte ptr [eax+0x10], 0x01
        goto loc_00794D82;  // 00794D7E jmp 0x00794D82
    }
    c.eax = 0u;  // 00794D80 xor eax, eax
loc_00794D82:
    Push(c, 0x0u);  // 00794D82 push 0x00
    Push(c, c.eax);  // 00794D84 push eax
    Push(c, c.esi);  // 00794D85 push esi
    Push(c, 0x0u);  // 00794D86 push 0x00
    Push(c, 0x0u);  // 00794D88 push 0x00
    Push(c, 0x0u);  // 00794D8A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00794D92);  // 00794D8C call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 00794D92 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00794D96 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00794D99 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00794DA0 pop esi
    c.esp = c.esp + 0x28u;  // 00794DA1 add esp, 0x28
    return Ret(c);  // 00794DA4 ret
}

// BroLvl_drageeth_NoteworthyThreads (00794E20): calls ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void BroLvl_drageeth_NoteworthyThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00794E20 push ecx
    Push(c, c.ebx);  // 00794E21 push ebx
    c.eax = c.esp + 0x4u;  // 00794E22 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00794E26 push eax
    c.ecx = c.esp + 0x10u;  // 00794E27 lea ecx, [esp+0x10]
    CallAt(c, 0x0011A0D0, 0x00794E30);  // 00794E2B call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x4u;  // 00794E33 lea ecx, [esp+0x04]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00794E37 setnz bl
    CallAt(c, 0x0011D640, 0x00794E3F);  // 00794E3A call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00794E41 pop ebx
    if (ua == 0) goto loc_00794E7E;  // 00794E42 jz 0x00794E7E
    Push(c, 0xCu);  // 00794E44 push 0x0C
    CallAt(c, R32(0x922928u), 0x00794E4C);  // 00794E46 call [0x00922928]
    c.ecx = R32(c.esp + 0xCu);  // 00794E4C mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00794E50 add esp, 0x04
    if (c.eax != 0) {  // 00794E55 jz 0x00794E69
        W32(c.eax, 0x7F5BA0u);  // 00794E57 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x791DC0u);  // 00794E5D mov dword ptr [eax+0x04], 0x791DC0
        W32(c.eax + 0x8u, c.ecx);  // 00794E64 mov [eax+0x08], ecx
        goto loc_00794E6B;  // 00794E67 jmp 0x00794E6B
    }
    c.eax = 0u;  // 00794E69 xor eax, eax
loc_00794E6B:
    Push(c, 0x0u);  // 00794E6B push 0x00
    Push(c, c.eax);  // 00794E6D push eax
    Push(c, c.ecx);  // 00794E6E push ecx
    Push(c, 0x0u);  // 00794E6F push 0x00
    Push(c, 0x0u);  // 00794E71 push 0x00
    Push(c, 0x0u);  // 00794E73 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00794E7B);  // 00794E75 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00794E7B add esp, 0x18
loc_00794E7E:
    c.ecx = Pop(c);  // 00794E7E pop ecx
    return Ret(c);  // 00794E7F ret
}

// BroLvl_drageeth_PushAndSetGoalEntity (00794FE0): calls DynArray_PushBack, the script interface's GScr_SetGoalEntity
void BroLvl_drageeth_PushAndSetGoalEntity(X86Context& c) {
    c.ecx = R32(0x9220D8u);  // 00794FE0 mov ecx, [0x009220D8]
    c.eax = c.esp + 0x8u;  // 00794FE6 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00794FEA push eax
    c.ecx = c.ecx + 0x8FCu;  // 00794FEB add ecx, 0x8FC
    CallAt(c, 0x00015B50, 0x00794FF6);  // 00794FF1 call 0x00015B50
    c.ecx = R32(0x9220ECu);  // 00794FF6 mov ecx, [0x009220EC]
    c.edx = R32(c.esp + 0x8u);  // 00794FFC mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00795000 push ecx
    Push(c, c.edx);  // 00795001 push edx
    CallAt(c, R32(0x92268Cu), 0x00795008);  // 00795002 call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 00795008 add esp, 0x08
    return Ret(c);  // 0079500B ret
}

// BroLvl_drageeth_Ev16EnemiesLoop (00795580): calls the script interface's GScr_GetAIAll, DynArray_Resize ("ev16_enemies"), ScrCall_ScrEnt_GetGroupname, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_drageeth_Ev16EnemiesLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00795580 push 0xFFFFFFFF
    Push(c, 0x36A2D0u);  // 00795582 push 0x36A2D0
    c.eax = R32(c.fs_base);  // 00795587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079558D push eax
    W32(c.fs_base, c.esp);  // 0079558E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00795595 sub esp, 0x30
    Push(c, c.edi);  // 00795598 push edi
    c.edi = 0u;  // 00795599 xor edi, edi
    W32(c.esp + 0x10u, c.edi);  // 0079559B mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 0079559F mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 007955A3 mov [esp+0x18], edi
    c.eax = c.esp + 0x10u;  // 007955A7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007955AB push eax
    W32(c.esp + 0x40u, c.edi);  // 007955AC mov [esp+0x40], edi
    CallAt(c, R32(0x9223D4u), 0x007955B6);  // 007955B0 call [0x009223D4]
    c.esp = c.esp + 0x4u;  // 007955B6 add esp, 0x04
    Push(c, 0x8225A4u);  // 007955B9 push 0x8225A4
    c.ecx = c.esp + 0x8u;  // 007955BE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007955C7);  // 007955C2 call 0x0011EB50
    W32(c.esp + 0x28u, c.edi);  // 007955C7 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 007955CB mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 007955CF mov [esp+0x30], edi
    c.ecx = R32(c.esp + 0x18u);  // 007955D3 mov ecx, [esp+0x18]
    c.eax = 0u;  // 007955D7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 007955DB setnle al
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 007955DE mov byte ptr [esp+0x3C], 0x02
    if (c.eax == c.edi) goto loc_00795739;  // 007955E5 jz 0x00795739
    Push(c, c.ebx);  // 007955EB push ebx
    Push(c, c.ebp);  // 007955EC push ebp
    Push(c, c.esi);  // 007955ED push esi
    c.esi = 0x1u;  // 007955EE mov esi, 0x01
loc_007955F3:
    c.ebp = c.esi - 0x1u;  // 007955F3 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 007955F8 jnb 0x00795602
        c.ecx = R32(c.esp + 0x1Cu);  // 007955FA mov ecx, [esp+0x1C]
        c.ecx = c.ecx + c.edi;  // 007955FE add ecx, edi
        goto loc_00795617;  // 00795600 jmp 0x00795617
    }
    c.edx = c.esi + 0x3u;  // 00795602 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00795605 push edx
    Push(c, c.esi);  // 00795606 push esi
    c.ecx = c.esp + 0x24u;  // 00795607 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00795610);  // 0079560B call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00795610 mov eax, [esp+0x1C]
    c.ecx = c.edi + c.eax * 1;  // 00795614 lea ecx, [edi+eax*1]
loc_00795617:
    c.edx = c.esp + 0x14u;  // 00795617 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079561B push edx
    CallAt(c, 0x0011A030, 0x00795621);  // 0079561C call 0x0011A030
    c.ecx = c.esp + 0x10u;  // 00795621 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00795625 push ecx
    Push(c, c.eax);  // 00795626 push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00795627 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D820, 0x00795631);  // 0079562C call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00795631 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00795634 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00795638 mov bl, al
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0079563A mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x00795644);  // 0079563F call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00795718;  // 00795646 jz 0x00795718
    if (c.ebp < R32(c.esp + 0x24u)) {  // 00795650 jnb 0x0079565B
        c.edx = R32(c.esp + 0x1Cu);  // 00795652 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00795656 lea eax, [edi+edx*1]
        goto loc_00795670;  // 00795659 jmp 0x00795670
    }
    c.eax = c.esi + 0x3u;  // 0079565B lea eax, [esi+0x03]
    Push(c, c.eax);  // 0079565E push eax
    Push(c, c.esi);  // 0079565F push esi
    c.ecx = c.esp + 0x24u;  // 00795660 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00795669);  // 00795664 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00795669 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 0079566D lea eax, [edi+ecx*1]
loc_00795670:
    c.eax = R32(c.eax);  // 00795670 mov eax, [eax]
    Push(c, c.eax);  // 00795672 push eax
    CallAt(c, R32(0x922210u), 0x00795679);  // 00795673 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00795679 add esp, 0x04
    if (c.eax == 0) goto loc_00795718;  // 0079567E jz 0x00795718
    LoadSS(c, 0, R32(0x922EB8u));  // 00795684 movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00795690 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00795696 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079569C movss [esp+0x30], xmm0
    if (ua < ub) {  // 007956A2 jnb 0x007956AD
        c.edx = R32(c.esp + 0x1Cu);  // 007956A4 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 007956A8 lea eax, [edi+edx*1]
        goto loc_007956C2;  // 007956AB jmp 0x007956C2
    }
    c.eax = c.esi + 0x3u;  // 007956AD lea eax, [esi+0x03]
    Push(c, c.eax);  // 007956B0 push eax
    Push(c, c.esi);  // 007956B1 push esi
    c.ecx = c.esp + 0x24u;  // 007956B2 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007956BB);  // 007956B6 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 007956BB mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 007956BF lea eax, [edi+ecx*1]
loc_007956C2:
    c.edx = R32(c.eax);  // 007956C2 mov edx, [eax]
    Push(c, c.edx);  // 007956C4 push edx
    CallAt(c, R32(0x922B90u), 0x007956CB);  // 007956C5 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 007956CB add eax, 0x64
    W32(c.esp + 0x1Cu, c.eax);  // 007956CE mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x28u);  // 007956D2 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 007956D6 add esp, 0x04
    if (c.ebp < c.eax) {  // 007956DB jnb 0x007956E5
        c.eax = R32(c.esp + 0x1Cu);  // 007956DD mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 007956E1 add eax, edi
        goto loc_007956FA;  // 007956E3 jmp 0x007956FA
    }
    c.ecx = c.esi + 0x3u;  // 007956E5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 007956E8 push ecx
    Push(c, c.esi);  // 007956E9 push esi
    c.ecx = c.esp + 0x24u;  // 007956EA lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007956F3);  // 007956EE call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 007956F3 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 007956F7 lea eax, [edi+edx*1]
loc_007956FA:
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007956FA fild [esp+0x18]
    c.eax = R32(c.eax);  // 007956FE mov eax, [eax]
    c.ecx = c.esp + 0x28u;  // 00795700 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00795704 push ecx
    FstpF(c, c.esp + 0x1Cu);  // 00795705 fstp [esp+0x1C]
    c.edx = R32(c.esp + 0x1Cu);  // 00795709 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0079570D push edx
    Push(c, c.eax);  // 0079570E push eax
    CallAt(c, R32(0x922558u), 0x00795715);  // 0079570F call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00795715 add esp, 0x0C
loc_00795718:
    c.ecx = R32(c.esp + 0x24u);  // 00795718 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 0079571C inc esi
    c.edx = 0u;  // 0079571D xor edx, edx
    c.eax = c.esi - 0x1u;  // 0079571F lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00795722 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00795727 setl dl
    c.eax = c.edx;  // 0079572A mov eax, edx
    if (c.eax != 0) goto loc_007955F3;  // 0079572E jnz 0x007955F3
    c.esi = Pop(c);  // 00795734 pop esi
    c.ebp = Pop(c);  // 00795735 pop ebp
    c.edi = 0u;  // 00795736 xor edi, edi
    c.ebx = Pop(c);  // 00795738 pop ebx
loc_00795739:
    c.ecx = c.esp + 0x4u;  // 00795739 lea ecx, [esp+0x04]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0079573D mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x00795747);  // 00795742 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 00795747 mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0079574D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    c.edi = Pop(c);  // 00795755 pop edi
    if (ua != ub) {  // 00795756 jz 0x00795761
        Push(c, c.eax);  // 00795758 push eax
        CallAt(c, 0x002F5E10, 0x0079575E);  // 00795759 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0079575E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00795761 mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 00795765 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 0079576C add esp, 0x3C
    return Ret(c);  // 0079576F ret
}

// BroLvl_drageeth_NotifyObjective17Complete (00795770): calls Scr_HashName ("objective_17_complete"), the script interface's Scr_QueueNotify (2 times), BroLvl_dragons_teeth_GetEntArrayCall_1 ("V2_steam"), the script interface's GScr_PlaySound ("vent_a"), BroLvl_dragons_teeth_GetEntArrayCall_1 ("V2_Rocket1"), the script interface's GScr_PlaySound ("v2_idle") (notify hashes 0xFFFFFFFF, 0x7B17741D); in an SEH frame, its script strings released
void BroLvl_drageeth_NotifyObjective17Complete(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00795770 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00795776 push 0xFFFFFFFF
    Push(c, 0x36A2EAu);  // 00795778 push 0x36A2EA
    Push(c, c.eax);  // 0079577D push eax
    c.eax = R32(0x9220D8u);  // 0079577E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 00795783 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0079578A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0079578F push esi
    if (ua != 0) {  // 00795790 jz 0x00795797
        c.esi = c.eax + 0x4u;  // 00795792 lea esi, [eax+0x04]
        goto loc_00795799;  // 00795795 jmp 0x00795799
    }
    c.esi = 0u;  // 00795797 xor esi, esi
loc_00795799:
    c.eax = c.esp + 0x4u;  // 00795799 lea eax, [esp+0x04]
    Push(c, 0x8225DCu);  // 0079579D push 0x8225DC
    Push(c, c.eax);  // 007957A2 push eax
    CallAt(c, 0x0011D890, 0x007957A8);  // 007957A3 call 0x0011D890
    c.eax = R32(c.eax);  // 007957A8 mov eax, [eax]
    c.ecx = R32(c.esi);  // 007957AA mov ecx, [esi]
    Push(c, c.eax);  // 007957AC push eax
    Push(c, c.ecx);  // 007957AD push ecx
    CallAt(c, R32(0x9221A4u), 0x007957B4);  // 007957AE call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 007957B4 mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 007957B9 add esp, 0x10
    if (c.eax != 0) {  // 007957BE jz 0x007957C5
        c.eax = c.eax + 0x4u;  // 007957C0 add eax, 0x04
        goto loc_007957C7;  // 007957C3 jmp 0x007957C7
    }
    c.eax = 0u;  // 007957C5 xor eax, eax
loc_007957C7:
    c.eax = R32(c.eax);  // 007957C7 mov eax, [eax]
    Push(c, 0x7B17741Du);  // 007957C9 push 0x7B17741D
    Push(c, c.eax);  // 007957CE push eax
    CallAt(c, R32(0x9221A4u), 0x007957D5);  // 007957CF call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 007957D5 add esp, 0x04
    c.ecx = c.esp;  // 007957D8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007957DA mov [esp+0x08], esp
    Push(c, 0x8225D0u);  // 007957DE push 0x8225D0
    CallAt(c, 0x0011EB50, 0x007957E8);  // 007957E3 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 007957E8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007957EC push ecx
    CallAt(c, 0x007942F0, 0x007957F2);  // 007957ED call 0x007942F0
    c.edx = R32(c.eax);  // 007957F2 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 007957F4 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007957F9 add esp, 0x08
    Push(c, 0x8225C8u);  // 007957FC push 0x8225C8
    c.ecx = c.esp + 0x8u;  // 00795801 lea ecx, [esp+0x08]
    W32(c.eax + 0x8A0u, c.edx);  // 00795805 mov [eax+0x8A0], edx
    CallAt(c, 0x0011EB50, 0x00795810);  // 0079580B call 0x0011EB50
    c.ecx = R32(0x9220D8u);  // 00795810 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x8A0u);  // 00795816 mov eax, [ecx+0x8A0]
    Push(c, 0x0u);  // 0079581C push 0x00
    Push(c, 0x0u);  // 0079581E push 0x00
    Push(c, 0x0u);  // 00795820 push 0x00
    c.edx = c.esp + 0x10u;  // 00795822 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00795826 push edx
    Push(c, c.eax);  // 00795827 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00795828 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x00795836);  // 00795830 call [0x009221DC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00795836 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00795839 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0079583C lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00795840 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00795849);  // 00795844 call 0x0011D640
    Push(c, c.ecx);  // 00795849 push ecx
    c.ecx = c.esp;  // 0079584A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079584C mov [esp+0x08], esp
    Push(c, 0x8225BCu);  // 00795850 push 0x8225BC
    CallAt(c, 0x0011EB50, 0x0079585A);  // 00795855 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079585A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079585E push eax
    CallAt(c, 0x007942F0, 0x00795864);  // 0079585F call 0x007942F0
    c.ecx = R32(c.eax);  // 00795864 mov ecx, [eax]
    c.edx = R32(0x9220D8u);  // 00795866 mov edx, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079586C add esp, 0x08
    W32(c.edx + 0x93Cu, c.ecx);  // 0079586F mov [edx+0x93C], ecx
    Push(c, 0x8225B4u);  // 00795875 push 0x8225B4
    c.ecx = c.esp + 0xCu;  // 0079587A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00795883);  // 0079587E call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00795883 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x93Cu);  // 00795888 mov eax, [eax+0x93C]
    Push(c, 0x0u);  // 0079588E push 0x00
    Push(c, 0x0u);  // 00795890 push 0x00
    Push(c, 0x0u);  // 00795892 push 0x00
    c.ecx = c.esp + 0x14u;  // 00795894 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00795898 push ecx
    Push(c, c.eax);  // 00795899 push eax
    W32(c.esp + 0x28u, 0x1u);  // 0079589A mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x007958A8);  // 007958A2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007958A8 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 007958AB lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 007958AF mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007958B8);  // 007958B3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 007958B8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 007958BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007958C3 pop esi
    c.esp = c.esp + 0x14u;  // 007958C4 add esp, 0x14
    return Ret(c);  // 007958C7 ret
}

// BroLvl_drageeth_Pillbox2DoorTrigOff (007958D0): calls BroLvl_dragons_teeth_GetEntArrayCall_1 ("pillbox2_doortrig"), BroScr_TriggerOff, BroLvl_dragons_teeth_GetEntArrayCall_1 ("friendlychain5"), BroScr_TriggerOff
void BroLvl_drageeth_Pillbox2DoorTrigOff(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 007958D0 sub esp, 0x08
    Push(c, c.ecx);  // 007958D3 push ecx
    c.ecx = c.esp;  // 007958D4 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 007958D6 mov [esp+0x04], esp
    Push(c, 0x822604u);  // 007958DA push 0x822604
    CallAt(c, 0x0011EB50, 0x007958E4);  // 007958DF call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007958E4 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007958E8 push eax
    CallAt(c, 0x007942F0, 0x007958EE);  // 007958E9 call 0x007942F0
    c.ecx = R32(c.esp + 0x8u);  // 007958EE mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 007958F2 add esp, 0x04
    c.eax = c.esp;  // 007958F5 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 007958F7 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 007958FB mov [eax], ecx
    CallAt(c, 0x0019B830, 0x00795902);  // 007958FD call 0x0019B830
    c.ecx = c.esp;  // 00795902 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00795904 mov [esp+0x08], esp
    Push(c, 0x8225F4u);  // 00795908 push 0x8225F4
    CallAt(c, 0x0011EB50, 0x00795912);  // 0079590D call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 00795912 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00795916 push edx
    CallAt(c, 0x007942F0, 0x0079591C);  // 00795917 call 0x007942F0
    c.ecx = R32(c.esp + 0x8u);  // 0079591C mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00795920 add esp, 0x04
    c.eax = c.esp;  // 00795923 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00795925 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 00795929 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x00795930);  // 0079592B call 0x0019B830
    c.esp = c.esp + 0xCu;  // 00795930 add esp, 0x0C
    return Ret(c);  // 00795933 ret
}

// Bro_dragons_teeth_15__Zone5_VisControl (00796410): calls ScrCall_ScrEnt_GetScriptNoteworthy (2 times), the script interface's GScr_FindZone ("dragons_teeth_zone5"), the script interface's GScr_ZoneClearField34, Scr_HashName ("dragons_teeth_15::Zone5_VisControl"), the script interface's GScr_GetEntVar, BroLvl_dragons_teeth_GetEntArrayCall_1 ("Turn_off5"), the script interface's GScr_FindZone ("dragons_teeth_zone5"), the script interface's GameApi_SetFloat34AndBump, Scr_HashName ("dragons_teeth_15::Zone5_VisControl"), the script interface's GScr_GetEntVar, BroLvl_dragons_teeth_GetEntArrayCall_1 ("Turn_on5"), Scr_HashName ("dragons_teeth_15::Zone5_VisControl"), the script interface's GScr_SetEntVar; in an SEH frame, its script strings released
void Bro_dragons_teeth_15__Zone5_VisControl(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00796410 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00796416 push 0xFFFFFFFF
    Push(c, 0x36A3CAu);  // 00796418 push 0x36A3CA
    Push(c, c.eax);  // 0079641D push eax
    W32(c.fs_base, c.esp);  // 0079641E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00796425 sub esp, 0x10
    Push(c, c.ebx);  // 00796428 push ebx
    Push(c, c.esi);  // 00796429 push esi
    c.eax = c.esp + 0x8u;  // 0079642A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079642E push eax
    c.ecx = c.esp + 0x2Cu;  // 0079642F lea ecx, [esp+0x2C]
    CallAt(c, 0x0011A0D0, 0x00796438);  // 00796433 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 0079643B lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0079643F setnz bl
    CallAt(c, 0x0011D640, 0x00796447);  // 00796442 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0x8u;  // 00796449 lea ecx, [esp+0x08]
    if (ua != 0) {  // 0079644D jz 0x0079650C
        Push(c, c.ecx);  // 00796453 push ecx
        c.ecx = c.esp + 0x2Cu;  // 00796454 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011A0D0, 0x0079645D);  // 00796458 call 0x0011A0D0
        Push(c, 0x1u);  // 0079645D push 0x01
        Push(c, c.eax);  // 0079645F push eax
        W32(c.esp + 0x28u, 0x0u);  // 00796460 mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x00119A20, 0x0079646D);  // 00796468 call 0x00119A20
        c.esi = c.esi | 0xFFFFFFFFu;  // 0079646D or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 00796470 add esp, 0x08
        c.ecx = c.esp + 0x8u;  // 00796473 lea ecx, [esp+0x08]
        SetLow8(c.ebx, (c.eax & 0xFF));  // 00796477 mov bl, al
        W32(c.esp + 0x20u, c.esi);  // 00796479 mov [esp+0x20], esi
        CallAt(c, 0x0011D640, 0x00796482);  // 0079647D call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_007965AD;  // 00796484 jz 0x007965AD
        Push(c, 0x8226CCu);  // 0079648A push 0x8226CC
        c.ecx = c.esp + 0xCu;  // 0079648F lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x00796498);  // 00796493 call 0x0011EB50
        c.edx = c.esp + 0x8u;  // 00796498 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0079649C push edx
        W32(c.esp + 0x24u, 0x1u);  // 0079649D mov dword ptr [esp+0x24], 0x01
        CallAt(c, R32(0x922494u), 0x007964AB);  // 007964A5 call [0x00922494]
        Push(c, c.eax);  // 007964AB push eax
        CallAt(c, R32(0x9224A8u), 0x007964B2);  // 007964AC call [0x009224A8]
        c.esp = c.esp + 0x8u;  // 007964B2 add esp, 0x08
        c.ecx = c.esp + 0x8u;  // 007964B5 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, c.esi);  // 007964B9 mov [esp+0x20], esi
        CallAt(c, 0x0011D640, 0x007964C2);  // 007964BD call 0x0011D640
        c.eax = c.esp + 0x8u;  // 007964C2 lea eax, [esp+0x08]
        Push(c, 0x8226A8u);  // 007964C6 push 0x8226A8
        Push(c, c.eax);  // 007964CB push eax
        CallAt(c, 0x0011D890, 0x007964D1);  // 007964CC call 0x0011D890
        c.eax = R32(c.eax);  // 007964D1 mov eax, [eax]
        c.ecx = R32(c.esp + 0x30u);  // 007964D3 mov ecx, [esp+0x30]
        Push(c, c.eax);  // 007964D7 push eax
        Push(c, 0xE2A210CFu);  // 007964D8 push 0xE2A210CF
        Push(c, c.ecx);  // 007964DD push ecx
        CallAt(c, R32(0x9221C0u), 0x007964E4);  // 007964DE call [0x009221C0]
        c.esp = c.esp + 0x10u;  // 007964E4 add esp, 0x10
        c.ecx = c.esp;  // 007964E7 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 007964E9 mov [esp+0x0C], esp
        Push(c, 0x82269Cu);  // 007964ED push 0x82269C
        CallAt(c, 0x0011EB50, 0x007964F7);  // 007964F2 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 007964F7 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 007964FB push edx
        CallAt(c, 0x007942F0, 0x00796501);  // 007964FC call 0x007942F0
        c.esi = c.eax;  // 00796501 mov esi, eax
        c.eax = c.esp + 0x14u;  // 00796503 lea eax, [esp+0x14]
        goto loc_0079658E;  // 00796507 jmp 0x0079658E
    }
    Push(c, 0x8226CCu);  // 0079650C push 0x8226CC
    CallAt(c, 0x0011EB50, 0x00796516);  // 00796511 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00796516 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0079651A push edx
    W32(c.esp + 0x24u, 0x2u);  // 0079651B mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922494u), 0x00796529);  // 00796523 call [0x00922494]
    Push(c, 0xBF800000u);  // 00796529 push 0xBF800000
    Push(c, c.eax);  // 0079652E push eax
    CallAt(c, R32(0x9224A4u), 0x00796535);  // 0079652F call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 00796535 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00796538 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0079653C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00796549);  // 00796544 call 0x0011D640
    c.eax = c.esp + 0xCu;  // 00796549 lea eax, [esp+0x0C]
    Push(c, 0x8226A8u);  // 0079654D push 0x8226A8
    Push(c, c.eax);  // 00796552 push eax
    CallAt(c, 0x0011D890, 0x00796558);  // 00796553 call 0x0011D890
    c.eax = R32(c.eax);  // 00796558 mov eax, [eax]
    c.ecx = R32(c.esp + 0x30u);  // 0079655A mov ecx, [esp+0x30]
    Push(c, c.eax);  // 0079655E push eax
    Push(c, 0xE2A210CFu);  // 0079655F push 0xE2A210CF
    Push(c, c.ecx);  // 00796564 push ecx
    CallAt(c, R32(0x9221C0u), 0x0079656B);  // 00796565 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 0079656B add esp, 0x10
    c.ecx = c.esp;  // 0079656E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00796570 mov [esp+0x10], esp
    Push(c, 0x822690u);  // 00796574 push 0x822690
    CallAt(c, 0x0011EB50, 0x0079657E);  // 00796579 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079657E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00796582 push edx
    CallAt(c, 0x007942F0, 0x00796588);  // 00796583 call 0x007942F0
    c.esi = c.eax;  // 00796588 mov esi, eax
    c.eax = c.esp + 0x1Cu;  // 0079658A lea eax, [esp+0x1C]
loc_0079658E:
    Push(c, 0x8226A8u);  // 0079658E push 0x8226A8
    Push(c, c.eax);  // 00796593 push eax
    CallAt(c, 0x0011D890, 0x00796599);  // 00796594 call 0x0011D890
    c.eax = R32(c.eax);  // 00796599 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0079659B mov ecx, [esi]
    Push(c, c.eax);  // 0079659D push eax
    Push(c, 0xE2A210CFu);  // 0079659E push 0xE2A210CF
    Push(c, c.ecx);  // 007965A3 push ecx
    CallAt(c, R32(0x9221BCu), 0x007965AA);  // 007965A4 call [0x009221BC]
    c.esp = c.esp + 0x1Cu;  // 007965AA add esp, 0x1C
loc_007965AD:
    c.ecx = R32(c.esp + 0x18u);  // 007965AD mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 007965B1 pop esi
    W32(c.fs_base, c.ecx);  // 007965B2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007965B9 pop ebx
    c.esp = c.esp + 0x1Cu;  // 007965BA add esp, 0x1C
    return Ret(c);  // 007965BD ret
}

// Bro_dragons_teeth_16__BunkerCeilingDust (00796640): calls Scr_HashName ("dragons_teeth_16::BunkerCeilingDust"), the script interface's GScr_GetEntVar, ScrCall_ScrEnt_GetTarget, BroLvl_dragons_teeth_GetEntArrayCall_1, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's GScr_PlaySound ("dust_ceiling_arti_lg"); in an SEH frame, its script strings released
void Bro_dragons_teeth_16__BunkerCeilingDust(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00796640 push 0xFFFFFFFF
    Push(c, 0x36A3DCu);  // 00796642 push 0x36A3DC
    c.eax = R32(c.fs_base);  // 00796647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079664D push eax
    W32(c.fs_base, c.esp);  // 0079664E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00796655 sub esp, 0x20
    Push(c, c.esi);  // 00796658 push esi
    c.eax = c.esp + 0x8u;  // 00796659 lea eax, [esp+0x08]
    Push(c, 0x822714u);  // 0079665D push 0x822714
    Push(c, c.eax);  // 00796662 push eax
    CallAt(c, 0x0011D890, 0x00796668);  // 00796663 call 0x0011D890
    c.eax = R32(c.eax);  // 00796668 mov eax, [eax]
    c.ecx = R32(c.esp + 0x3Cu);  // 0079666A mov ecx, [esp+0x3C]
    Push(c, c.eax);  // 0079666E push eax
    Push(c, 0xE2A210CFu);  // 0079666F push 0xE2A210CF
    Push(c, c.ecx);  // 00796674 push ecx
    CallAt(c, R32(0x9221C0u), 0x0079667B);  // 00796675 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 0079667B add esp, 0x10
    c.edx = c.esp;  // 0079667E mov edx, esp
    W32(c.esp + 0xCu, c.esp);  // 00796680 mov [esp+0x0C], esp
    Push(c, c.edx);  // 00796684 push edx
    c.ecx = c.esp + 0x3Cu;  // 00796685 lea ecx, [esp+0x3C]
    CallAt(c, 0x00119E50, 0x0079668E);  // 00796689 call 0x00119E50
    c.eax = c.esp + 0xCu;  // 0079668E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00796692 push eax
    CallAt(c, 0x007942F0, 0x00796698);  // 00796693 call 0x007942F0
    c.esi = R32(c.esp + 0x10u);  // 00796698 mov esi, [esp+0x10]
    c.ecx = c.esp + 0x20u;  // 0079669C lea ecx, [esp+0x20]
    Push(c, c.esi);  // 007966A0 push esi
    Push(c, c.ecx);  // 007966A1 push ecx
    CallAt(c, R32(0x922B20u), 0x007966A8);  // 007966A2 call [0x00922B20]
    c.edx = R32(c.eax);  // 007966A8 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 007966AA mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 007966AE mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 007966B1 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 007966B5 mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 007966B8 push 0x44BB8000
    c.eax = c.esp + 0x20u;  // 007966BD lea eax, [esp+0x20]
    Push(c, c.eax);  // 007966C1 push eax
    Push(c, 0x40400000u);  // 007966C2 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 007966C7 push 0x3ECCCCCD
    W32(c.esp + 0x34u, c.edx);  // 007966CC mov [esp+0x34], edx
    CallAt(c, R32(0x922444u), 0x007966D6);  // 007966D0 call [0x00922444]
    c.esp = c.esp + 0x20u;  // 007966D6 add esp, 0x20
    Push(c, 0x813474u);  // 007966D9 push 0x813474
    c.ecx = c.esp + 0x8u;  // 007966DE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007966E7);  // 007966E2 call 0x0011EB50
    Push(c, 0x0u);  // 007966E7 push 0x00
    Push(c, 0x0u);  // 007966E9 push 0x00
    Push(c, 0x0u);  // 007966EB push 0x00
    c.ecx = c.esp + 0x10u;  // 007966ED lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007966F1 push ecx
    Push(c, c.esi);  // 007966F2 push esi
    W32(c.esp + 0x40u, 0x0u);  // 007966F3 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221DCu), 0x00796701);  // 007966FB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00796701 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00796704 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00796708 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00796715);  // 00796710 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00796715 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 00796719 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00796720 pop esi
    c.esp = c.esp + 0x2Cu;  // 00796721 add esp, 0x2C
    return Ret(c);  // 00796724 ret
}

// BroLvl_drageeth_AlliesLoop (00796AE0): calls the script interface's GScr_GetAI ("allies"), DynArray_Resize (4 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage; in an SEH frame, its script strings released
void BroLvl_drageeth_AlliesLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00796AE0 push 0xFFFFFFFF
    Push(c, 0x36A430u);  // 00796AE2 push 0x36A430
    c.eax = R32(c.fs_base);  // 00796AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00796AED push eax
    W32(c.fs_base, c.esp);  // 00796AEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00796AF5 sub esp, 0x10
    c.eax = R32(0x9220D8u);  // 00796AF8 mov eax, [0x009220D8]
    Push(c, c.edi);  // 00796AFD push edi
    Push(c, 0x832084u);  // 00796AFE push 0x832084
    c.ecx = c.esp + 0x8u;  // 00796B03 lea ecx, [esp+0x08]
    W32(c.eax + 0x158u, 0x3u);  // 00796B07 mov dword ptr [eax+0x158], 0x03
    CallAt(c, 0x0011EB50, 0x00796B16);  // 00796B11 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00796B16 mov eax, [0x009220D8]
    c.ecx = c.esp + 0x4u;  // 00796B1B lea ecx, [esp+0x04]
    c.eax = c.eax + 0x8FCu;  // 00796B1F add eax, 0x8FC
    Push(c, c.ecx);  // 00796B24 push ecx
    c.edi = 0u;  // 00796B25 xor edi, edi
    Push(c, c.eax);  // 00796B27 push eax
    W32(c.esp + 0x24u, c.edi);  // 00796B28 mov [esp+0x24], edi
    CallAt(c, R32(0x9223D0u), 0x00796B32);  // 00796B2C call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00796B32 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00796B35 lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00796B39 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00796B46);  // 00796B41 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 00796B46 mov ecx, [0x009220D8]
    if (int32_t(R32(c.ecx + 0x904u)) <= int32_t(c.edi)) goto loc_00796CE5;  // 00796B52 jle 0x00796CE5
    Push(c, c.ebx);  // 00796B58 push ebx
    Push(c, c.ebp);  // 00796B59 push ebp
    Push(c, c.esi);  // 00796B5A push esi
    c.esi = 0x1u;  // 00796B5B mov esi, 0x01
loc_00796B60:
    c.eax = R32(c.ecx + 0x904u);  // 00796B60 mov eax, [ecx+0x904]
    c.ebx = c.ecx + 0x8FCu;  // 00796B66 lea ebx, [ecx+0x8FC]
    c.ebp = c.esi - 0x1u;  // 00796B6C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00796B71 jb 0x00796B85
        c.edx = c.esi + 0x3u;  // 00796B73 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00796B76 push edx
        Push(c, c.esi);  // 00796B77 push esi
        c.ecx = c.ebx;  // 00796B78 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00796B7F);  // 00796B7A call 0x00015A90
        c.ecx = R32(0x9220D8u);  // 00796B7F mov ecx, [0x009220D8]
    }
    c.eax = R32(c.ebx);  // 00796B85 mov eax, [ebx]
    c.edx = R32(c.ecx + 0x914u);  // 00796B87 mov edx, [ecx+0x914]
    c.eax = c.eax + c.edi;  // 00796B8D add eax, edi
    c.eax = R32(c.eax);  // 00796B8F mov eax, [eax]
    if (c.eax == c.edx) goto loc_00796CCD;  // 00796B93 jz 0x00796CCD
    c.eax = R32(c.ecx + 0x904u);  // 00796B99 mov eax, [ecx+0x904]
    ua = c.ebp; ub = c.eax;
    c.ebx = c.ecx + 0x8FCu;  // 00796BA1 lea ebx, [ecx+0x8FC]
    if (ua >= ub) {  // 00796BA7 jb 0x00796BBB
        c.ecx = c.esi + 0x3u;  // 00796BA9 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00796BAC push ecx
        Push(c, c.esi);  // 00796BAD push esi
        c.ecx = c.ebx;  // 00796BAE mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00796BB5);  // 00796BB0 call 0x00015A90
        c.ecx = R32(0x9220D8u);  // 00796BB5 mov ecx, [0x009220D8]
    }
    c.eax = R32(c.ebx);  // 00796BBB mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 00796BBD mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00796BC0 add eax, edi
    if (c.edx == R32(c.ecx + 0x840u)) goto loc_00796CCD;  // 00796BC8 jz 0x00796CCD
    c.eax = R32(c.ecx + 0x904u);  // 00796BCE mov eax, [ecx+0x904]
    ua = c.ebp; ub = c.eax;
    c.ebx = c.ecx + 0x8FCu;  // 00796BD6 lea ebx, [ecx+0x8FC]
    if (ua >= ub) {  // 00796BDC jb 0x00796BF0
        c.eax = c.esi + 0x3u;  // 00796BDE lea eax, [esi+0x03]
        Push(c, c.eax);  // 00796BE1 push eax
        Push(c, c.esi);  // 00796BE2 push esi
        c.ecx = c.ebx;  // 00796BE3 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00796BEA);  // 00796BE5 call 0x00015A90
        c.ecx = R32(0x9220D8u);  // 00796BEA mov ecx, [0x009220D8]
    }
    c.eax = R32(c.ebx);  // 00796BF0 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 00796BF2 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00796BF5 add eax, edi
    if (c.edx == R32(c.ecx + 0x8D4u)) goto loc_00796CCD;  // 00796BFD jz 0x00796CCD
    c.eax = R32(c.ecx + 0x904u);  // 00796C03 mov eax, [ecx+0x904]
    ua = c.ebp; ub = c.eax;
    c.ebx = c.ecx + 0x8FCu;  // 00796C0B lea ebx, [ecx+0x8FC]
    if (ua >= ub) {  // 00796C11 jb 0x00796C1F
        c.eax = c.esi + 0x3u;  // 00796C13 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00796C16 push eax
        Push(c, c.esi);  // 00796C17 push esi
        c.ecx = c.ebx;  // 00796C18 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00796C1F);  // 00796C1A call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00796C1F mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00796C21 add eax, edi
    c.eax = R32(c.eax);  // 00796C23 mov eax, [eax]
    Push(c, c.eax);  // 00796C25 push eax
    CallAt(c, R32(0x922210u), 0x00796C2C);  // 00796C26 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00796C2C add esp, 0x04
    if (c.eax != 0) {  // 00796C31 jz 0x00796CC7
        LoadSS(c, 0, R32(0x922EB8u));  // 00796C37 movss xmm0, dword ptr [0x00922EB8]
        c.ebx = R32(0x9220D8u);  // 00796C3F mov ebx, [0x009220D8]
        c.ebx = c.ebx + 0x8FCu;  // 00796C45 add ebx, 0x8FC
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00796C4B movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00796C51 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00796C57 movss [esp+0x1C], xmm0
        if (c.ebp >= R32(c.ebx + 0x8u)) {  // 00796C60 jb 0x00796C6E
            c.ecx = c.esi + 0x3u;  // 00796C62 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00796C65 push ecx
            Push(c, c.esi);  // 00796C66 push esi
            c.ecx = c.ebx;  // 00796C67 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x00796C6E);  // 00796C69 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 00796C6E mov eax, [ebx]
        c.edx = R32(c.eax + c.edi * 1);  // 00796C70 mov edx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 00796C73 add eax, edi
        Push(c, c.edx);  // 00796C75 push edx
        CallAt(c, R32(0x922B90u), 0x00796C7C);  // 00796C76 call [0x00922B90]
        c.ebx = R32(0x9220D8u);  // 00796C7C mov ebx, [0x009220D8]
        c.ecx = R32(c.ebx + 0x904u);  // 00796C82 mov ecx, [ebx+0x904]
        c.ebx = c.ebx + 0x8FCu;  // 00796C88 add ebx, 0x8FC
        c.ebp = c.eax + 0x64u;  // 00796C8E lea ebp, [eax+0x64]
        c.eax = c.esi - 0x1u;  // 00796C91 lea eax, [esi-0x01]
        c.esp = c.esp + 0x4u;  // 00796C94 add esp, 0x04
        if (c.eax >= c.ecx) {  // 00796C99 jb 0x00796CA7
            c.eax = c.esi + 0x3u;  // 00796C9B lea eax, [esi+0x03]
            Push(c, c.eax);  // 00796C9E push eax
            Push(c, c.esi);  // 00796C9F push esi
            c.ecx = c.ebx;  // 00796CA0 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x00796CA7);  // 00796CA2 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 00796CA7 mov eax, [ebx]
        c.edx = R32(c.eax + c.edi * 1);  // 00796CA9 mov edx, [eax+edi*1]
        c.ecx = c.esp + 0x14u;  // 00796CAC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00796CB0 push ecx
        c.eax = c.eax + c.edi;  // 00796CB1 add eax, edi
        Push(c, c.ecx);  // 00796CB3 push ecx
        c.xmm[0].f[0] = float(int32_t(c.ebp));  // 00796CB4 cvtsi2ss xmm0, ebp
        W32(c.esp, c.xmm[0].u[0]);  // 00796CB8 movss [esp], xmm0
        Push(c, c.edx);  // 00796CBD push edx
        CallAt(c, R32(0x922558u), 0x00796CC4);  // 00796CBE call [0x00922558]
        c.esp = c.esp + 0xCu;  // 00796CC4 add esp, 0x0C
    }
    c.ecx = R32(0x9220D8u);  // 00796CC7 mov ecx, [0x009220D8]
loc_00796CCD:
    c.edx = R32(c.ecx + 0x904u);  // 00796CCD mov edx, [ecx+0x904]
    c.esi = c.esi + 1u;  // 00796CD3 inc esi
    c.eax = c.esi - 0x1u;  // 00796CD4 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00796CD7 add edi, 0x04
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00796B60;  // 00796CDC jl 0x00796B60
    c.esi = Pop(c);  // 00796CE2 pop esi
    c.ebp = Pop(c);  // 00796CE3 pop ebp
    c.ebx = Pop(c);  // 00796CE4 pop ebx
loc_00796CE5:
    c.ecx = R32(c.esp + 0x14u);  // 00796CE5 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00796CE9 pop edi
    W32(c.fs_base, c.ecx);  // 00796CEA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00796CF1 add esp, 0x1C
    return Ret(c);  // 00796CF4 ret
}

// BroLvl_drageeth_FinalIgcTrigOn (007973E0): calls BroLvl_dragons_teeth_GetEntArrayCall_1 ("final_IGC_trig"), BroScr_TriggerOn
void BroLvl_drageeth_FinalIgcTrigOn(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 007973E0 sub esp, 0x08
    Push(c, c.ecx);  // 007973E3 push ecx
    c.ecx = c.esp;  // 007973E4 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 007973E6 mov [esp+0x04], esp
    Push(c, 0x8227A4u);  // 007973EA push 0x8227A4
    CallAt(c, 0x0011EB50, 0x007973F4);  // 007973EF call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007973F4 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007973F8 push eax
    CallAt(c, 0x007942F0, 0x007973FE);  // 007973F9 call 0x007942F0
    c.ecx = R32(c.esp + 0x8u);  // 007973FE mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00797402 add esp, 0x04
    c.eax = c.esp;  // 00797405 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00797407 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0079740B mov [eax], ecx
    CallAt(c, 0x0019B940, 0x00797412);  // 0079740D call 0x0019B940
    c.esp = c.esp + 0xCu;  // 00797412 add esp, 0x0C
    return Ret(c);  // 00797415 ret
}

// BroLvl_drageeth_SpawnOriginThread (00797420): calls the script interface's GScr_Spawn ("script_origin") (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_drageeth_SpawnOriginThread(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00797420 push 0xFFFFFFFF
    Push(c, 0x36A46Eu);  // 00797422 push 0x36A46E
    c.eax = R32(c.fs_base);  // 00797427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079742D push eax
    W32(c.fs_base, c.esp);  // 0079742E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00797435 sub esp, 0x10
    Push(c, c.esi);  // 00797438 push esi
    Push(c, 0x83AB88u);  // 00797439 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0079743E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00797447);  // 00797442 call 0x0011EB50
    LoadSS(c, 0, R32(0x8227C8u));  // 00797447 movss xmm0, dword ptr [0x008227C8]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0079744F movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x8227C4u));  // 00797455 movss xmm0, dword ptr [0x008227C4]
    Push(c, 0x0u);  // 0079745D push 0x00
    c.eax = c.esp + 0xCu;  // 0079745F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00797463 push eax
    c.ecx = c.esp + 0xCu;  // 00797464 lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00797468 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x8227C0u));  // 0079746E movss xmm0, dword ptr [0x008227C0]
    Push(c, c.ecx);  // 00797476 push ecx
    W32(c.esp + 0x28u, 0x0u);  // 00797477 mov dword ptr [esp+0x28], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0079747F movss [esp+0x1C], xmm0
    CallAt(c, R32(0x9222F0u), 0x0079748B);  // 00797485 call [0x009222F0]
    c.edx = R32(0x9220D8u);  // 0079748B mov edx, [0x009220D8]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00797491 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00797494 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00797497 lea ecx, [esp+0x04]
    W32(c.edx + 0x880u, c.eax);  // 0079749B mov [edx+0x880], eax
    W32(c.esp + 0x1Cu, c.esi);  // 007974A1 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x007974AA);  // 007974A5 call 0x0011D640
    Push(c, 0x83AB88u);  // 007974AA push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 007974AF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007974B8);  // 007974B3 call 0x0011EB50
    LoadSS(c, 0, R32(0x8227BCu));  // 007974B8 movss xmm0, dword ptr [0x008227BC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 007974C0 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x8227B8u));  // 007974C6 movss xmm0, dword ptr [0x008227B8]
    Push(c, 0x0u);  // 007974CE push 0x00
    c.eax = c.esp + 0xCu;  // 007974D0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007974D4 push eax
    c.ecx = c.esp + 0xCu;  // 007974D5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007974D9 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x8227B4u));  // 007974DF movss xmm0, dword ptr [0x008227B4]
    Push(c, c.ecx);  // 007974E7 push ecx
    W32(c.esp + 0x28u, 0x1u);  // 007974E8 mov dword ptr [esp+0x28], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007974F0 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x9222F0u), 0x007974FC);  // 007974F6 call [0x009222F0]
    c.edx = R32(0x9220D8u);  // 007974FC mov edx, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 00797502 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00797505 lea ecx, [esp+0x04]
    W32(c.edx + 0x894u, c.eax);  // 00797509 mov [edx+0x894], eax
    W32(c.esp + 0x1Cu, c.esi);  // 0079750F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00797518);  // 00797513 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 00797518 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079751F jz 0x00797526
        c.eax = c.eax + 0x4u;  // 00797521 add eax, 0x04
        goto loc_00797528;  // 00797524 jmp 0x00797528
    }
    c.eax = 0u;  // 00797526 xor eax, eax
loc_00797528:
    c.esi = R32(c.eax);  // 00797528 mov esi, [eax]
    Push(c, 0xCu);  // 0079752A push 0x0C
    CallAt(c, R32(0x922928u), 0x00797532);  // 0079752C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00797532 add esp, 0x04
    if (c.eax != 0) {  // 00797537 jz 0x0079754B
        W32(c.eax, 0x7F5BA0u);  // 00797539 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x790010u);  // 0079753F mov dword ptr [eax+0x04], 0x790010
        W32(c.eax + 0x8u, c.esi);  // 00797546 mov [eax+0x08], esi
        goto loc_0079754D;  // 00797549 jmp 0x0079754D
    }
    c.eax = 0u;  // 0079754B xor eax, eax
loc_0079754D:
    Push(c, 0x0u);  // 0079754D push 0x00
    Push(c, c.eax);  // 0079754F push eax
    Push(c, c.esi);  // 00797550 push esi
    Push(c, 0x0u);  // 00797551 push 0x00
    Push(c, 0x0u);  // 00797553 push 0x00
    Push(c, 0x0u);  // 00797555 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079755D);  // 00797557 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079755D mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00797562 add esp, 0x18
    if (c.eax != 0) {  // 00797567 jz 0x0079756E
        c.eax = c.eax + 0x4u;  // 00797569 add eax, 0x04
        goto loc_00797570;  // 0079756C jmp 0x00797570
    }
    c.eax = 0u;  // 0079756E xor eax, eax
loc_00797570:
    c.esi = R32(c.eax);  // 00797570 mov esi, [eax]
    Push(c, 0xCu);  // 00797572 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079757A);  // 00797574 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079757A add esp, 0x04
    if (c.eax != 0) {  // 0079757F jz 0x00797593
        W32(c.eax, 0x7F5BA0u);  // 00797581 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7900C0u);  // 00797587 mov dword ptr [eax+0x04], 0x7900C0
        W32(c.eax + 0x8u, c.esi);  // 0079758E mov [eax+0x08], esi
        goto loc_00797595;  // 00797591 jmp 0x00797595
    }
    c.eax = 0u;  // 00797593 xor eax, eax
loc_00797595:
    Push(c, 0x0u);  // 00797595 push 0x00
    Push(c, c.eax);  // 00797597 push eax
    Push(c, c.esi);  // 00797598 push esi
    Push(c, 0x0u);  // 00797599 push 0x00
    Push(c, 0x0u);  // 0079759B push 0x00
    Push(c, 0x0u);  // 0079759D push 0x00
    CallAt(c, R32(0x92216Cu), 0x007975A5);  // 0079759F call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007975A5 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007975AA add esp, 0x18
    if (c.eax != 0) {  // 007975AF jz 0x007975B6
        c.eax = c.eax + 0x4u;  // 007975B1 add eax, 0x04
        goto loc_007975B8;  // 007975B4 jmp 0x007975B8
    }
    c.eax = 0u;  // 007975B6 xor eax, eax
loc_007975B8:
    c.esi = R32(c.eax);  // 007975B8 mov esi, [eax]
    Push(c, 0xCu);  // 007975BA push 0x0C
    CallAt(c, R32(0x922928u), 0x007975C2);  // 007975BC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007975C2 add esp, 0x04
    if (c.eax != 0) {  // 007975C7 jz 0x007975DB
        W32(c.eax, 0x7F5BA0u);  // 007975C9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x793470u);  // 007975CF mov dword ptr [eax+0x04], 0x793470
        W32(c.eax + 0x8u, c.esi);  // 007975D6 mov [eax+0x08], esi
        goto loc_007975DD;  // 007975D9 jmp 0x007975DD
    }
    c.eax = 0u;  // 007975DB xor eax, eax
loc_007975DD:
    Push(c, 0x0u);  // 007975DD push 0x00
    Push(c, c.eax);  // 007975DF push eax
    Push(c, c.esi);  // 007975E0 push esi
    Push(c, 0x0u);  // 007975E1 push 0x00
    Push(c, 0x0u);  // 007975E3 push 0x00
    Push(c, 0x0u);  // 007975E5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007975ED);  // 007975E7 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007975ED mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007975F2 add esp, 0x18
    if (c.eax != 0) {  // 007975F7 jz 0x007975FE
        c.eax = c.eax + 0x4u;  // 007975F9 add eax, 0x04
        goto loc_00797600;  // 007975FC jmp 0x00797600
    }
    c.eax = 0u;  // 007975FE xor eax, eax
loc_00797600:
    c.esi = R32(c.eax);  // 00797600 mov esi, [eax]
    Push(c, 0xCu);  // 00797602 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079760A);  // 00797604 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079760A add esp, 0x04
    if (c.eax != 0) {  // 0079760F jz 0x00797623
        W32(c.eax, 0x7F5BA0u);  // 00797611 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x790170u);  // 00797617 mov dword ptr [eax+0x04], 0x790170
        W32(c.eax + 0x8u, c.esi);  // 0079761E mov [eax+0x08], esi
        goto loc_00797625;  // 00797621 jmp 0x00797625
    }
    c.eax = 0u;  // 00797623 xor eax, eax
loc_00797625:
    Push(c, 0x0u);  // 00797625 push 0x00
    Push(c, c.eax);  // 00797627 push eax
    Push(c, c.esi);  // 00797628 push esi
    Push(c, 0x0u);  // 00797629 push 0x00
    Push(c, 0x0u);  // 0079762B push 0x00
    Push(c, 0x0u);  // 0079762D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00797635);  // 0079762F call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 00797635 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079763A add esp, 0x18
    if (c.eax != 0) {  // 0079763F jz 0x00797646
        c.eax = c.eax + 0x4u;  // 00797641 add eax, 0x04
        goto loc_00797648;  // 00797644 jmp 0x00797648
    }
    c.eax = 0u;  // 00797646 xor eax, eax
loc_00797648:
    c.esi = R32(c.eax);  // 00797648 mov esi, [eax]
    Push(c, 0xCu);  // 0079764A push 0x0C
    CallAt(c, R32(0x922928u), 0x00797652);  // 0079764C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00797652 add esp, 0x04
    if (c.eax != 0) {  // 00797657 jz 0x0079766B
        W32(c.eax, 0x7F5BA0u);  // 00797659 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7935D0u);  // 0079765F mov dword ptr [eax+0x04], 0x7935D0
        W32(c.eax + 0x8u, c.esi);  // 00797666 mov [eax+0x08], esi
        goto loc_0079766D;  // 00797669 jmp 0x0079766D
    }
    c.eax = 0u;  // 0079766B xor eax, eax
loc_0079766D:
    Push(c, 0x0u);  // 0079766D push 0x00
    Push(c, c.eax);  // 0079766F push eax
    Push(c, c.esi);  // 00797670 push esi
    Push(c, 0x0u);  // 00797671 push 0x00
    Push(c, 0x0u);  // 00797673 push 0x00
    Push(c, 0x0u);  // 00797675 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079767D);  // 00797677 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079767D mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00797682 add esp, 0x18
    if (c.eax != 0) {  // 00797687 jz 0x0079768E
        c.eax = c.eax + 0x4u;  // 00797689 add eax, 0x04
        goto loc_00797690;  // 0079768C jmp 0x00797690
    }
    c.eax = 0u;  // 0079768E xor eax, eax
loc_00797690:
    c.esi = R32(c.eax);  // 00797690 mov esi, [eax]
    Push(c, 0xCu);  // 00797692 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079769A);  // 00797694 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079769A add esp, 0x04
    if (c.eax != 0) {  // 0079769F jz 0x007976B3
        W32(c.eax, 0x7F5BA0u);  // 007976A1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7936B0u);  // 007976A7 mov dword ptr [eax+0x04], 0x7936B0
        W32(c.eax + 0x8u, c.esi);  // 007976AE mov [eax+0x08], esi
        goto loc_007976B5;  // 007976B1 jmp 0x007976B5
    }
    c.eax = 0u;  // 007976B3 xor eax, eax
loc_007976B5:
    Push(c, 0x0u);  // 007976B5 push 0x00
    Push(c, c.eax);  // 007976B7 push eax
    Push(c, c.esi);  // 007976B8 push esi
    Push(c, 0x0u);  // 007976B9 push 0x00
    Push(c, 0x0u);  // 007976BB push 0x00
    Push(c, 0x0u);  // 007976BD push 0x00
    CallAt(c, R32(0x92216Cu), 0x007976C5);  // 007976BF call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007976C5 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007976CA add esp, 0x18
    if (c.eax != 0) {  // 007976CF jz 0x007976D6
        c.eax = c.eax + 0x4u;  // 007976D1 add eax, 0x04
        goto loc_007976D8;  // 007976D4 jmp 0x007976D8
    }
    c.eax = 0u;  // 007976D6 xor eax, eax
loc_007976D8:
    c.esi = R32(c.eax);  // 007976D8 mov esi, [eax]
    Push(c, 0xCu);  // 007976DA push 0x0C
    CallAt(c, R32(0x922928u), 0x007976E2);  // 007976DC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007976E2 add esp, 0x04
    if (c.eax != 0) {  // 007976E7 jz 0x007976FB
        W32(c.eax, 0x7F5BA0u);  // 007976E9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7937D0u);  // 007976EF mov dword ptr [eax+0x04], 0x7937D0
        W32(c.eax + 0x8u, c.esi);  // 007976F6 mov [eax+0x08], esi
        goto loc_007976FD;  // 007976F9 jmp 0x007976FD
    }
    c.eax = 0u;  // 007976FB xor eax, eax
loc_007976FD:
    Push(c, 0x0u);  // 007976FD push 0x00
    Push(c, c.eax);  // 007976FF push eax
    Push(c, c.esi);  // 00797700 push esi
    Push(c, 0x0u);  // 00797701 push 0x00
    Push(c, 0x0u);  // 00797703 push 0x00
    Push(c, 0x0u);  // 00797705 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079770D);  // 00797707 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079770D mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00797712 add esp, 0x18
    if (c.eax != 0) {  // 00797717 jz 0x0079771E
        c.eax = c.eax + 0x4u;  // 00797719 add eax, 0x04
        goto loc_00797720;  // 0079771C jmp 0x00797720
    }
    c.eax = 0u;  // 0079771E xor eax, eax
loc_00797720:
    c.esi = R32(c.eax);  // 00797720 mov esi, [eax]
    Push(c, 0xCu);  // 00797722 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079772A);  // 00797724 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079772A add esp, 0x04
    if (c.eax != 0) {  // 0079772F jz 0x00797743
        W32(c.eax, 0x7F5BA0u);  // 00797731 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7938F0u);  // 00797737 mov dword ptr [eax+0x04], 0x7938F0
        W32(c.eax + 0x8u, c.esi);  // 0079773E mov [eax+0x08], esi
        goto loc_00797745;  // 00797741 jmp 0x00797745
    }
    c.eax = 0u;  // 00797743 xor eax, eax
loc_00797745:
    Push(c, 0x0u);  // 00797745 push 0x00
    Push(c, c.eax);  // 00797747 push eax
    Push(c, c.esi);  // 00797748 push esi
    Push(c, 0x0u);  // 00797749 push 0x00
    Push(c, 0x0u);  // 0079774B push 0x00
    Push(c, 0x0u);  // 0079774D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00797755);  // 0079774F call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00797755 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00797759 add esp, 0x18
    c.esi = Pop(c);  // 0079775C pop esi
    W32(c.fs_base, c.ecx);  // 0079775D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00797764 add esp, 0x1C
    return Ret(c);  // 00797767 ret
}

// BroLvl_drageeth_SetGoalNodeThread (007979A0): calls 0x794360, the script interface's GScr_SetGoalPosFromNode, 0x794360, the script interface's GScr_SetGoalPosFromNode, 0x794360, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void BroLvl_drageeth_SetGoalNodeThread(X86Context& c) {
    Push(c, c.ecx);  // 007979A0 push ecx
    Push(c, c.esi);  // 007979A1 push esi
    Push(c, c.ecx);  // 007979A2 push ecx
    c.ecx = c.esp;  // 007979A3 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007979A5 mov [esp+0x08], esp
    Push(c, 0x8227ECu);  // 007979A9 push 0x8227EC
    CallAt(c, 0x0011EB50, 0x007979B3);  // 007979AE call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007979B3 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007979B7 push eax
    CallAt(c, 0x00794360, 0x007979BD);  // 007979B8 call 0x00794360
    c.ecx = R32(0x9220D8u);  // 007979BD mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x840u);  // 007979C3 mov edx, [ecx+0x840]
    Push(c, c.eax);  // 007979C9 push eax
    Push(c, c.edx);  // 007979CA push edx
    CallAt(c, R32(0x922688u), 0x007979D1);  // 007979CB call [0x00922688]
    c.esp = c.esp + 0xCu;  // 007979D1 add esp, 0x0C
    c.ecx = c.esp;  // 007979D4 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007979D6 mov [esp+0x08], esp
    Push(c, 0x8227E4u);  // 007979DA push 0x8227E4
    CallAt(c, 0x0011EB50, 0x007979E4);  // 007979DF call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007979E4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007979E8 push eax
    CallAt(c, 0x00794360, 0x007979EE);  // 007979E9 call 0x00794360
    c.ecx = R32(0x9220D8u);  // 007979EE mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x8D4u);  // 007979F4 mov edx, [ecx+0x8D4]
    Push(c, c.eax);  // 007979FA push eax
    Push(c, c.edx);  // 007979FB push edx
    CallAt(c, R32(0x922688u), 0x00797A02);  // 007979FC call [0x00922688]
    c.esp = c.esp + 0xCu;  // 00797A02 add esp, 0x0C
    c.ecx = c.esp;  // 00797A05 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00797A07 mov [esp+0x08], esp
    Push(c, 0x8227DCu);  // 00797A0B push 0x8227DC
    CallAt(c, 0x0011EB50, 0x00797A15);  // 00797A10 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00797A15 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00797A19 push eax
    CallAt(c, 0x00794360, 0x00797A1F);  // 00797A1A call 0x00794360
    c.ecx = R32(0x9220D8u);  // 00797A1F mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 00797A25 mov edx, [ecx+0x914]
    Push(c, c.eax);  // 00797A2B push eax
    Push(c, c.edx);  // 00797A2C push edx
    CallAt(c, R32(0x922688u), 0x00797A33);  // 00797A2D call [0x00922688]
    c.eax = R32(0x9220D8u);  // 00797A33 mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 00797A38 add esp, 0x10
    if (c.eax != 0) {  // 00797A3D jz 0x00797A44
        c.eax = c.eax + 0x4u;  // 00797A3F add eax, 0x04
        goto loc_00797A46;  // 00797A42 jmp 0x00797A46
    }
    c.eax = 0u;  // 00797A44 xor eax, eax
loc_00797A46:
    c.esi = R32(c.eax);  // 00797A46 mov esi, [eax]
    Push(c, 0xCu);  // 00797A48 push 0x0C
    CallAt(c, R32(0x922928u), 0x00797A50);  // 00797A4A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00797A50 add esp, 0x04
    if (c.eax != 0) {  // 00797A55 jz 0x00797A69
        W32(c.eax, 0x7F5BA0u);  // 00797A57 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x78F9C0u);  // 00797A5D mov dword ptr [eax+0x04], 0x78F9C0
        W32(c.eax + 0x8u, c.esi);  // 00797A64 mov [eax+0x08], esi
        goto loc_00797A6B;  // 00797A67 jmp 0x00797A6B
    }
    c.eax = 0u;  // 00797A69 xor eax, eax
loc_00797A6B:
    Push(c, 0x0u);  // 00797A6B push 0x00
    Push(c, c.eax);  // 00797A6D push eax
    Push(c, c.esi);  // 00797A6E push esi
    Push(c, 0x0u);  // 00797A6F push 0x00
    Push(c, 0x0u);  // 00797A71 push 0x00
    Push(c, 0x0u);  // 00797A73 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00797A7B);  // 00797A75 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00797A7B add esp, 0x18
    c.esi = Pop(c);  // 00797A7E pop esi
    c.ecx = Pop(c);  // 00797A7F pop ecx
    return Ret(c);  // 00797A80 ret
}

// BroLvl_drageeth_GotThemAllDialog (0079B570): calls 0x797F50 ("I think we got them all.", "dialogue"), the script interface's GScr_PlaySoundWithNotify ("EIL_E01L17_KEL_IThinkWeGo"); in an SEH frame, its script strings released
void BroLvl_drageeth_GotThemAllDialog(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079B570 push 0xFFFFFFFF
    Push(c, 0x36A902u);  // 0079B572 push 0x36A902
    c.eax = R32(c.fs_base);  // 0079B577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079B57D push eax
    W32(c.fs_base, c.esp);  // 0079B57E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079B585 sub esp, 0x0C
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079B588 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ecx);  // 0079B590 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0079B591 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079B595 mov eax, esp
    Push(c, c.ecx);  // 0079B597 push ecx
    c.ecx = c.esp;  // 0079B598 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079B59A mov [esp+0x0C], esp
    Push(c, 0x822D5Cu);  // 0079B59E push 0x822D5C
    W32(c.eax, c.xmm[0].u[0]);  // 0079B5A3 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079B5AC);  // 0079B5A7 call 0x0011EB50
    Push(c, c.ecx);  // 0079B5AC push ecx
    c.ecx = c.esp;  // 0079B5AD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079B5AF mov [esp+0x14], esp
    Push(c, 0x81093Cu);  // 0079B5B3 push 0x81093C
    W32(c.esp + 0x24u, 0x0u);  // 0079B5B8 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0079B5C5);  // 0079B5C0 call 0x0011EB50
    Push(c, c.ecx);  // 0079B5C5 push ecx
    c.ecx = R32(0x9220D8u);  // 0079B5C6 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x840u);  // 0079B5CC mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0079B5D2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079B5D4 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079B5D8 mov [eax], edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0079B5DA mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x00797F50, 0x0079B5E7);  // 0079B5E2 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079B5E7 add esp, 0x10
    Push(c, 0x81DF68u);  // 0079B5EA push 0x81DF68
    c.ecx = c.esp + 0x4u;  // 0079B5EF lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0079B5F8);  // 0079B5F3 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079B5F8 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x840u);  // 0079B5FD mov eax, [eax+0x840]
    Push(c, 0x0u);  // 0079B603 push 0x00
    Push(c, 0xC569A492u);  // 0079B605 push 0xC569A492
    c.ecx = c.esp + 0x8u;  // 0079B60A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079B60E push ecx
    Push(c, c.eax);  // 0079B60F push eax
    W32(c.esp + 0x24u, 0x1u);  // 0079B610 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079B61E);  // 0079B618 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079B61E add esp, 0x10
    c.ecx = c.esp;  // 0079B621 lea ecx, [esp]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079B624 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079B631);  // 0079B62C call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0079B631 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0079B635 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0079B63C add esp, 0x18
    return Ret(c);  // 0079B63F ret
}

// Bro_dragons_teeth__Check_Bunker_EnemiesAlive (0079C510): calls Scr_HashName ("dragons_teeth::Check_Bunker_EnemiesAlive"), the script interface's GScr_GetEntVar, Scr_StartThreadFunctor1 (2 times); threads of BroLvl_dragons_teeth_BunkerBust
void Bro_dragons_teeth__Check_Bunker_EnemiesAlive(X86Context& c) {
    Push(c, c.ecx);  // 0079C510 push ecx
    c.eax = c.esp;  // 0079C511 lea eax, [esp]
    Push(c, 0x822EA0u);  // 0079C514 push 0x822EA0
    Push(c, c.eax);  // 0079C519 push eax
    CallAt(c, 0x0011D890, 0x0079C51F);  // 0079C51A call 0x0011D890
    c.eax = R32(c.eax);  // 0079C51F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0079C521 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0079C525 push eax
    Push(c, 0xE2A210CFu);  // 0079C526 push 0xE2A210CF
    Push(c, c.ecx);  // 0079C52B push ecx
    CallAt(c, R32(0x9221C0u), 0x0079C532);  // 0079C52C call [0x009221C0]
    c.eax = R32(0x9220D8u);  // 0079C532 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079C537 add esp, 0x14
    if (c.eax != 0) {  // 0079C53C jz 0x0079C543
        c.ecx = c.eax + 0x4u;  // 0079C53E lea ecx, [eax+0x04]
        goto loc_0079C545;  // 0079C541 jmp 0x0079C545
    }
    c.ecx = 0u;  // 0079C543 xor ecx, ecx
loc_0079C545:
    c.edx = R32(c.ecx);  // 0079C545 mov edx, [ecx]
    Push(c, c.ecx);  // 0079C547 push ecx
    c.eax = c.esp;  // 0079C548 mov eax, esp
    Push(c, 0x79AC30u);  // 0079C54A push 0x79AC30
    Push(c, 0x0u);  // 0079C54F push 0x00
    Push(c, 0x0u);  // 0079C551 push 0x00
    Push(c, 0x0u);  // 0079C553 push 0x00
    Push(c, 0x0u);  // 0079C555 push 0x00
    W32(c.eax, c.edx);  // 0079C557 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0079C55E);  // 0079C559 call 0x0011A910
    c.eax = R32(0x9220D8u);  // 0079C55E mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079C563 add esp, 0x18
    if (c.eax != 0) {  // 0079C568 jz 0x0079C56F
        c.eax = c.eax + 0x4u;  // 0079C56A add eax, 0x04
        goto loc_0079C571;  // 0079C56D jmp 0x0079C571
    }
    c.eax = 0u;  // 0079C56F xor eax, eax
loc_0079C571:
    c.eax = R32(c.eax);  // 0079C571 mov eax, [eax]
    Push(c, c.ecx);  // 0079C573 push ecx
    c.ecx = c.esp;  // 0079C574 mov ecx, esp
    Push(c, 0x798530u);  // 0079C576 push 0x798530
    Push(c, 0x0u);  // 0079C57B push 0x00
    Push(c, 0x0u);  // 0079C57D push 0x00
    Push(c, 0x0u);  // 0079C57F push 0x00
    Push(c, 0x0u);  // 0079C581 push 0x00
    W32(c.ecx, c.eax);  // 0079C583 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0079C58A);  // 0079C585 call 0x0011A910
    c.esp = c.esp + 0x1Cu;  // 0079C58A add esp, 0x1C
    return Ret(c);  // 0079C58D ret
}

// BroLvl_drageeth_NotifyFF80193E (0079C6A0): calls the script interface's Scr_QueueNotify, Scr_StartThreadFunctor1, the script interface's Scr_QueueNotify, a tail jump to the script interface's GScr_Delete (notify hashes 0xFF80193E, 0x3FC28021); threads of BroLvl_dragons_teeth_LineFindCover
void BroLvl_drageeth_NotifyFF80193E(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 0079C6A0 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079C6A7 jz 0x0079C6AE
        c.eax = c.eax + 0x4u;  // 0079C6A9 add eax, 0x04
        goto loc_0079C6B0;  // 0079C6AC jmp 0x0079C6B0
    }
    c.eax = 0u;  // 0079C6AE xor eax, eax
loc_0079C6B0:
    c.eax = R32(c.eax);  // 0079C6B0 mov eax, [eax]
    Push(c, 0xFF80193Eu);  // 0079C6B2 push 0xFF80193E
    Push(c, c.eax);  // 0079C6B7 push eax
    CallAt(c, R32(0x9221A4u), 0x0079C6BE);  // 0079C6B8 call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 0079C6BE mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079C6C3 add esp, 0x08
    if (c.eax != 0) {  // 0079C6C8 jz 0x0079C6CF
        c.ecx = c.eax + 0x4u;  // 0079C6CA lea ecx, [eax+0x04]
        goto loc_0079C6D1;  // 0079C6CD jmp 0x0079C6D1
    }
    c.ecx = 0u;  // 0079C6CF xor ecx, ecx
loc_0079C6D1:
    Push(c, c.ecx);  // 0079C6D1 push ecx
    c.ecx = R32(c.ecx);  // 0079C6D2 mov ecx, [ecx]
    c.eax = c.esp;  // 0079C6D4 mov eax, esp
    Push(c, 0x79A8F0u);  // 0079C6D6 push 0x79A8F0
    Push(c, 0x0u);  // 0079C6DB push 0x00
    Push(c, 0x0u);  // 0079C6DD push 0x00
    Push(c, 0x0u);  // 0079C6DF push 0x00
    Push(c, 0x0u);  // 0079C6E1 push 0x00
    W32(c.eax, c.ecx);  // 0079C6E3 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0079C6EA);  // 0079C6E5 call 0x0011A910
    c.eax = R32(0x9220D8u);  // 0079C6EA mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079C6EF add esp, 0x18
    if (c.eax != 0) {  // 0079C6F4 jz 0x0079C6FB
        c.eax = c.eax + 0x4u;  // 0079C6F6 add eax, 0x04
        goto loc_0079C6FD;  // 0079C6F9 jmp 0x0079C6FD
    }
    c.eax = 0u;  // 0079C6FB xor eax, eax
loc_0079C6FD:
    c.edx = R32(c.eax);  // 0079C6FD mov edx, [eax]
    Push(c, 0x3FC28021u);  // 0079C6FF push 0x3FC28021
    Push(c, c.edx);  // 0079C704 push edx
    CallAt(c, R32(0x9221A4u), 0x0079C70B);  // 0079C705 call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 0079C70B mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x8E4u);  // 0079C710 mov ecx, [eax+0x8E4]
    c.esp = c.esp + 0x8u;  // 0079C716 add esp, 0x08
    W32(c.esp + 0x4u, c.ecx);  // 0079C719 mov [esp+0x04], ecx
    return Jump(c, R32(0x922540u));  // 0079C71D jmp [0x00922540]
}

// Bro_dragons_teeth_17__Start_RBRedshirts (0079CA10): calls Scr_HashName ("dragons_teeth_17::Start_RBRedshirts"), the script interface's GScr_GetEntVar, 0x794360 ("RB_AI_node1"), BroLvl_dragons_teeth_GetEntArrayCall_1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, 0x794360 ("RB_AI_node2"), BroLvl_dragons_teeth_GetEntArrayCall_1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, 0x794360 ("RB_AI_node3"), BroLvl_dragons_teeth_GetEntArrayCall_1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_dragons_teeth_Event17Drones
void Bro_dragons_teeth_17__Start_RBRedshirts(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0079CA10 sub esp, 0x0C
    Push(c, c.ebx);  // 0079CA13 push ebx
    Push(c, c.esi);  // 0079CA14 push esi
    Push(c, c.edi);  // 0079CA15 push edi
    c.eax = c.esp + 0xCu;  // 0079CA16 lea eax, [esp+0x0C]
    Push(c, 0x822F78u);  // 0079CA1A push 0x822F78
    Push(c, c.eax);  // 0079CA1F push eax
    CallAt(c, 0x0011D890, 0x0079CA25);  // 0079CA20 call 0x0011D890
    c.eax = R32(c.eax);  // 0079CA25 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 0079CA27 mov ecx, [esp+0x24]
    Push(c, c.eax);  // 0079CA2B push eax
    Push(c, 0xE2A210CFu);  // 0079CA2C push 0xE2A210CF
    Push(c, c.ecx);  // 0079CA31 push ecx
    CallAt(c, R32(0x9221C0u), 0x0079CA38);  // 0079CA32 call [0x009221C0]
    c.eax = R32(0x9220D8u);  // 0079CA38 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079CA3D add esp, 0x14
    if (c.eax != 0) {  // 0079CA42 jz 0x0079CA49
        c.esi = c.eax + 0x4u;  // 0079CA44 lea esi, [eax+0x04]
        goto loc_0079CA4B;  // 0079CA47 jmp 0x0079CA4B
    }
    c.esi = 0u;  // 0079CA49 xor esi, esi
loc_0079CA4B:
    Push(c, c.ecx);  // 0079CA4B push ecx
    c.ecx = c.esp;  // 0079CA4C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0079CA4E mov [esp+0x10], esp
    Push(c, 0x822F6Cu);  // 0079CA52 push 0x822F6C
    CallAt(c, 0x0011EB50, 0x0079CA5C);  // 0079CA57 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0079CA5C lea edx, [esp+0x10]
    Push(c, c.edx);  // 0079CA60 push edx
    CallAt(c, 0x00794360, 0x0079CA66);  // 0079CA61 call 0x00794360
    c.esp = c.esp + 0x4u;  // 0079CA66 add esp, 0x04
    c.ecx = c.esp;  // 0079CA69 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079CA6B mov [esp+0x14], esp
    Push(c, 0x822F64u);  // 0079CA6F push 0x822F64
    c.edi = c.eax;  // 0079CA74 mov edi, eax
    CallAt(c, 0x0011EB50, 0x0079CA7B);  // 0079CA76 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0079CA7B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079CA7F push eax
    CallAt(c, 0x007942F0, 0x0079CA85);  // 0079CA80 call 0x007942F0
    c.esi = R32(c.esi);  // 0079CA85 mov esi, [esi]
    Push(c, 0x14u);  // 0079CA87 push 0x14
    c.ebx = c.eax;  // 0079CA89 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0079CA91);  // 0079CA8B call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0079CA91 add esp, 0x0C
    if (c.eax != 0) {  // 0079CA96 jz 0x0079CAB4
        W32(c.eax, 0x81A3A8u);  // 0079CA98 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x7933D0u);  // 0079CA9E mov dword ptr [eax+0x04], 0x7933D0
        W32(c.eax + 0x8u, c.esi);  // 0079CAA5 mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 0079CAA8 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 0079CAAA mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 0079CAAD mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 0079CAAF mov [eax+0x10], edx
        goto loc_0079CAB6;  // 0079CAB2 jmp 0x0079CAB6
    }
    c.eax = 0u;  // 0079CAB4 xor eax, eax
loc_0079CAB6:
    Push(c, 0x0u);  // 0079CAB6 push 0x00
    Push(c, c.eax);  // 0079CAB8 push eax
    Push(c, c.esi);  // 0079CAB9 push esi
    Push(c, 0x0u);  // 0079CABA push 0x00
    Push(c, 0x0u);  // 0079CABC push 0x00
    Push(c, 0x0u);  // 0079CABE push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079CAC6);  // 0079CAC0 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079CAC6 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079CACB add esp, 0x18
    if (c.eax != 0) {  // 0079CAD0 jz 0x0079CAD7
        c.esi = c.eax + 0x4u;  // 0079CAD2 lea esi, [eax+0x04]
        goto loc_0079CAD9;  // 0079CAD5 jmp 0x0079CAD9
    }
    c.esi = 0u;  // 0079CAD7 xor esi, esi
loc_0079CAD9:
    Push(c, c.ecx);  // 0079CAD9 push ecx
    c.ecx = c.esp;  // 0079CADA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079CADC mov [esp+0x18], esp
    Push(c, 0x822F58u);  // 0079CAE0 push 0x822F58
    CallAt(c, 0x0011EB50, 0x0079CAEA);  // 0079CAE5 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0079CAEA lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079CAEE push eax
    CallAt(c, 0x00794360, 0x0079CAF4);  // 0079CAEF call 0x00794360
    c.esp = c.esp + 0x4u;  // 0079CAF4 add esp, 0x04
    c.ecx = c.esp;  // 0079CAF7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079CAF9 mov [esp+0x14], esp
    Push(c, 0x822F50u);  // 0079CAFD push 0x822F50
    c.edi = c.eax;  // 0079CB02 mov edi, eax
    CallAt(c, 0x0011EB50, 0x0079CB09);  // 0079CB04 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0079CB09 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079CB0D push ecx
    CallAt(c, 0x007942F0, 0x0079CB13);  // 0079CB0E call 0x007942F0
    c.esi = R32(c.esi);  // 0079CB13 mov esi, [esi]
    Push(c, 0x14u);  // 0079CB15 push 0x14
    c.ebx = c.eax;  // 0079CB17 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0079CB1F);  // 0079CB19 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0079CB1F add esp, 0x0C
    if (c.eax != 0) {  // 0079CB24 jz 0x0079CB42
        W32(c.eax, 0x81A3A8u);  // 0079CB26 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x7933D0u);  // 0079CB2C mov dword ptr [eax+0x04], 0x7933D0
        W32(c.eax + 0x8u, c.esi);  // 0079CB33 mov [eax+0x08], esi
        c.edx = R32(c.ebx);  // 0079CB36 mov edx, [ebx]
        W32(c.eax + 0xCu, c.edx);  // 0079CB38 mov [eax+0x0C], edx
        c.ecx = R32(c.edi);  // 0079CB3B mov ecx, [edi]
        W32(c.eax + 0x10u, c.ecx);  // 0079CB3D mov [eax+0x10], ecx
        goto loc_0079CB44;  // 0079CB40 jmp 0x0079CB44
    }
    c.eax = 0u;  // 0079CB42 xor eax, eax
loc_0079CB44:
    Push(c, 0x0u);  // 0079CB44 push 0x00
    Push(c, c.eax);  // 0079CB46 push eax
    Push(c, c.esi);  // 0079CB47 push esi
    Push(c, 0x0u);  // 0079CB48 push 0x00
    Push(c, 0x0u);  // 0079CB4A push 0x00
    Push(c, 0x0u);  // 0079CB4C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079CB54);  // 0079CB4E call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079CB54 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079CB59 add esp, 0x18
    if (c.eax != 0) {  // 0079CB5E jz 0x0079CB65
        c.esi = c.eax + 0x4u;  // 0079CB60 lea esi, [eax+0x04]
        goto loc_0079CB67;  // 0079CB63 jmp 0x0079CB67
    }
    c.esi = 0u;  // 0079CB65 xor esi, esi
loc_0079CB67:
    Push(c, c.ecx);  // 0079CB67 push ecx
    c.ecx = c.esp;  // 0079CB68 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079CB6A mov [esp+0x18], esp
    Push(c, 0x822F44u);  // 0079CB6E push 0x822F44
    CallAt(c, 0x0011EB50, 0x0079CB78);  // 0079CB73 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0079CB78 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0079CB7C push edx
    CallAt(c, 0x00794360, 0x0079CB82);  // 0079CB7D call 0x00794360
    c.esp = c.esp + 0x4u;  // 0079CB82 add esp, 0x04
    c.ecx = c.esp;  // 0079CB85 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079CB87 mov [esp+0x14], esp
    Push(c, 0x822F3Cu);  // 0079CB8B push 0x822F3C
    c.edi = c.eax;  // 0079CB90 mov edi, eax
    CallAt(c, 0x0011EB50, 0x0079CB97);  // 0079CB92 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0079CB97 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0079CB9B push eax
    CallAt(c, 0x007942F0, 0x0079CBA1);  // 0079CB9C call 0x007942F0
    c.esi = R32(c.esi);  // 0079CBA1 mov esi, [esi]
    Push(c, 0x14u);  // 0079CBA3 push 0x14
    c.ebx = c.eax;  // 0079CBA5 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0079CBAD);  // 0079CBA7 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0079CBAD add esp, 0x0C
    if (c.eax != 0) {  // 0079CBB2 jz 0x0079CBD0
        W32(c.eax, 0x81A3A8u);  // 0079CBB4 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x7933D0u);  // 0079CBBA mov dword ptr [eax+0x04], 0x7933D0
        W32(c.eax + 0x8u, c.esi);  // 0079CBC1 mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 0079CBC4 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 0079CBC6 mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 0079CBC9 mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 0079CBCB mov [eax+0x10], edx
        goto loc_0079CBD2;  // 0079CBCE jmp 0x0079CBD2
    }
    c.eax = 0u;  // 0079CBD0 xor eax, eax
loc_0079CBD2:
    Push(c, 0x0u);  // 0079CBD2 push 0x00
    Push(c, c.eax);  // 0079CBD4 push eax
    Push(c, c.esi);  // 0079CBD5 push esi
    Push(c, 0x0u);  // 0079CBD6 push 0x00
    Push(c, 0x0u);  // 0079CBD8 push 0x00
    Push(c, 0x0u);  // 0079CBDA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079CBE2);  // 0079CBDC call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079CBE2 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079CBE7 add esp, 0x18
    if (c.eax != 0) {  // 0079CBEC jz 0x0079CBF3
        c.eax = c.eax + 0x4u;  // 0079CBEE add eax, 0x04
        goto loc_0079CBF5;  // 0079CBF1 jmp 0x0079CBF5
    }
    c.eax = 0u;  // 0079CBF3 xor eax, eax
loc_0079CBF5:
    c.esi = R32(c.eax);  // 0079CBF5 mov esi, [eax]
    Push(c, 0xCu);  // 0079CBF7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079CBFF);  // 0079CBF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079CBFF add esp, 0x04
    if (c.eax != 0) {  // 0079CC04 jz 0x0079CC18
        W32(c.eax, 0x7F5BA0u);  // 0079CC06 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x798DB0u);  // 0079CC0C mov dword ptr [eax+0x04], 0x798DB0
        W32(c.eax + 0x8u, c.esi);  // 0079CC13 mov [eax+0x08], esi
        goto loc_0079CC1A;  // 0079CC16 jmp 0x0079CC1A
    }
    c.eax = 0u;  // 0079CC18 xor eax, eax
loc_0079CC1A:
    Push(c, 0x0u);  // 0079CC1A push 0x00
    Push(c, c.eax);  // 0079CC1C push eax
    Push(c, c.esi);  // 0079CC1D push esi
    Push(c, 0x0u);  // 0079CC1E push 0x00
    Push(c, 0x0u);  // 0079CC20 push 0x00
    Push(c, 0x0u);  // 0079CC22 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079CC2A);  // 0079CC24 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0079CC2A add esp, 0x18
    c.edi = Pop(c);  // 0079CC2D pop edi
    c.esi = Pop(c);  // 0079CC2E pop esi
    c.ebx = Pop(c);  // 0079CC2F pop ebx
    c.esp = c.esp + 0xCu;  // 0079CC30 add esp, 0x0C
    return Ret(c);  // 0079CC33 ret
}

// Bro_dragons_teeth_17__RB1_MortarAttackEnd (0079CC40): calls Scr_HashName ("dragons_teeth_17::RB1_MortarAttackEnd"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_dragons_teeth_GetEntArrayCall_1, the script interface's ScrActor_SetFloat_d4; threads of BroLvl_dragons_teeth_Flk88_01Drones
void Bro_dragons_teeth_17__RB1_MortarAttackEnd(X86Context& c) {
    Push(c, c.ecx);  // 0079CC40 push ecx
    Push(c, c.esi);  // 0079CC41 push esi
    c.eax = c.esp + 0x4u;  // 0079CC42 lea eax, [esp+0x04]
    Push(c, 0x822FA4u);  // 0079CC46 push 0x822FA4
    Push(c, c.eax);  // 0079CC4B push eax
    CallAt(c, 0x0011D890, 0x0079CC51);  // 0079CC4C call 0x0011D890
    c.eax = R32(c.eax);  // 0079CC51 mov eax, [eax]
    c.ecx = R32(c.esp + 0x14u);  // 0079CC53 mov ecx, [esp+0x14]
    Push(c, c.eax);  // 0079CC57 push eax
    Push(c, 0xE2A210CFu);  // 0079CC58 push 0xE2A210CF
    Push(c, c.ecx);  // 0079CC5D push ecx
    CallAt(c, R32(0x9221C0u), 0x0079CC64);  // 0079CC5E call [0x009221C0]
    c.eax = R32(0x9220D8u);  // 0079CC64 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079CC69 add esp, 0x14
    if (c.eax != 0) {  // 0079CC6E jz 0x0079CC75
        c.eax = c.eax + 0x4u;  // 0079CC70 add eax, 0x04
        goto loc_0079CC77;  // 0079CC73 jmp 0x0079CC77
    }
    c.eax = 0u;  // 0079CC75 xor eax, eax
loc_0079CC77:
    c.esi = R32(c.eax);  // 0079CC77 mov esi, [eax]
    Push(c, 0xCu);  // 0079CC79 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079CC81);  // 0079CC7B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079CC81 add esp, 0x04
    if (c.eax != 0) {  // 0079CC86 jz 0x0079CC9A
        W32(c.eax, 0x7F5BA0u);  // 0079CC88 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x798F50u);  // 0079CC8E mov dword ptr [eax+0x04], 0x798F50
        W32(c.eax + 0x8u, c.esi);  // 0079CC95 mov [eax+0x08], esi
        goto loc_0079CC9C;  // 0079CC98 jmp 0x0079CC9C
    }
    c.eax = 0u;  // 0079CC9A xor eax, eax
loc_0079CC9C:
    Push(c, 0x0u);  // 0079CC9C push 0x00
    Push(c, c.eax);  // 0079CC9E push eax
    Push(c, c.esi);  // 0079CC9F push esi
    Push(c, 0x0u);  // 0079CCA0 push 0x00
    Push(c, 0x0u);  // 0079CCA2 push 0x00
    Push(c, 0x0u);  // 0079CCA4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079CCAC);  // 0079CCA6 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0079CCAC add esp, 0x14
    c.ecx = c.esp;  // 0079CCAF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079CCB1 mov [esp+0x08], esp
    Push(c, 0x822F9Cu);  // 0079CCB5 push 0x822F9C
    CallAt(c, 0x0011EB50, 0x0079CCBF);  // 0079CCBA call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0079CCBF lea edx, [esp+0x08]
    Push(c, c.edx);  // 0079CCC3 push edx
    CallAt(c, 0x007942F0, 0x0079CCC9);  // 0079CCC4 call 0x007942F0
    c.eax = R32(c.esp + 0xCu);  // 0079CCC9 mov eax, [esp+0x0C]
    Push(c, 0x3F000000u);  // 0079CCCD push 0x3F000000
    Push(c, c.eax);  // 0079CCD2 push eax
    CallAt(c, R32(0x922C5Cu), 0x0079CCD9);  // 0079CCD3 call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 0079CCD9 add esp, 0x10
    c.esi = Pop(c);  // 0079CCDC pop esi
    c.ecx = Pop(c);  // 0079CCDD pop ecx
    return Ret(c);  // 0079CCDE ret
}

// Bro_dragons_teeth_17__RB2_MortarAttackEnd (0079CCE0): calls Scr_HashName ("dragons_teeth_17::RB2_MortarAttackEnd"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify, Scr_StartThreadFunctor1 (2 times) (notify hashes 0xE2A210CF, 0x4A69A96C); threads of BroLvl_dragons_teeth_Flk88_02Drones
void Bro_dragons_teeth_17__RB2_MortarAttackEnd(X86Context& c) {
    Push(c, c.ecx);  // 0079CCE0 push ecx
    c.eax = c.esp;  // 0079CCE1 lea eax, [esp]
    Push(c, 0x822FCCu);  // 0079CCE4 push 0x822FCC
    Push(c, c.eax);  // 0079CCE9 push eax
    CallAt(c, 0x0011D890, 0x0079CCEF);  // 0079CCEA call 0x0011D890
    c.eax = R32(c.eax);  // 0079CCEF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0079CCF1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0079CCF5 push eax
    Push(c, 0xE2A210CFu);  // 0079CCF6 push 0xE2A210CF
    Push(c, c.ecx);  // 0079CCFB push ecx
    CallAt(c, R32(0x9221C0u), 0x0079CD02);  // 0079CCFC call [0x009221C0]
    c.eax = R32(0x9220D8u);  // 0079CD02 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079CD07 add esp, 0x14
    if (c.eax != 0) {  // 0079CD0C jz 0x0079CD13
        c.eax = c.eax + 0x4u;  // 0079CD0E add eax, 0x04
        goto loc_0079CD15;  // 0079CD11 jmp 0x0079CD15
    }
    c.eax = 0u;  // 0079CD13 xor eax, eax
loc_0079CD15:
    c.edx = R32(c.eax);  // 0079CD15 mov edx, [eax]
    Push(c, 0x4A69A96Cu);  // 0079CD17 push 0x4A69A96C
    Push(c, c.edx);  // 0079CD1C push edx
    CallAt(c, R32(0x9221A4u), 0x0079CD23);  // 0079CD1D call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 0079CD23 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079CD28 add esp, 0x08
    if (c.eax != 0) {  // 0079CD2D jz 0x0079CD34
        c.ecx = c.eax + 0x4u;  // 0079CD2F lea ecx, [eax+0x04]
        goto loc_0079CD36;  // 0079CD32 jmp 0x0079CD36
    }
    c.ecx = 0u;  // 0079CD34 xor ecx, ecx
loc_0079CD36:
    Push(c, c.ecx);  // 0079CD36 push ecx
    c.ecx = R32(c.ecx);  // 0079CD37 mov ecx, [ecx]
    c.eax = c.esp;  // 0079CD39 mov eax, esp
    Push(c, 0x799120u);  // 0079CD3B push 0x799120
    Push(c, 0x0u);  // 0079CD40 push 0x00
    Push(c, 0x0u);  // 0079CD42 push 0x00
    Push(c, 0x0u);  // 0079CD44 push 0x00
    Push(c, 0x0u);  // 0079CD46 push 0x00
    W32(c.eax, c.ecx);  // 0079CD48 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0079CD4F);  // 0079CD4A call 0x0011A910
    c.eax = R32(0x9220D8u);  // 0079CD4F mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079CD54 add esp, 0x18
    if (c.eax != 0) {  // 0079CD59 jz 0x0079CD60
        c.eax = c.eax + 0x4u;  // 0079CD5B add eax, 0x04
        goto loc_0079CD62;  // 0079CD5E jmp 0x0079CD62
    }
    c.eax = 0u;  // 0079CD60 xor eax, eax
loc_0079CD62:
    c.edx = R32(c.eax);  // 0079CD62 mov edx, [eax]
    Push(c, c.ecx);  // 0079CD64 push ecx
    c.ecx = c.esp;  // 0079CD65 mov ecx, esp
    Push(c, 0x796AE0u);  // 0079CD67 push 0x796AE0
    Push(c, 0x0u);  // 0079CD6C push 0x00
    Push(c, 0x0u);  // 0079CD6E push 0x00
    Push(c, 0x0u);  // 0079CD70 push 0x00
    Push(c, 0x0u);  // 0079CD72 push 0x00
    W32(c.ecx, c.edx);  // 0079CD74 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0079CD7B);  // 0079CD76 call 0x0011A910
    c.esp = c.esp + 0x1Cu;  // 0079CD7B add esp, 0x1C
    return Ret(c);  // 0079CD7E ret
}

// BroLvl_drageeth_DeleteEvent18V2BombTrigger1 (0079EB20): calls BroLvl_dragons_teeth_GetEntArrayCall_1 ("event18_V2_1_bomb_trigger"), the script interface's GScr_Delete, the script interface's Ent_SetRefFlagEF, the script interface's GScr_PlaySound ("plant_bomb_notick"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_drageeth_DeleteEvent18V2BombTrigger1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079EB20 push 0xFFFFFFFF
    Push(c, 0x36ABB0u);  // 0079EB22 push 0x36ABB0
    c.eax = R32(c.fs_base);  // 0079EB27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079EB2D push eax
    W32(c.fs_base, c.esp);  // 0079EB2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0079EB35 push ecx
    Push(c, c.esi);  // 0079EB36 push esi
    Push(c, c.ecx);  // 0079EB37 push ecx
    c.ecx = c.esp;  // 0079EB38 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079EB3A mov [esp+0x08], esp
    Push(c, 0x8230D8u);  // 0079EB3E push 0x8230D8
    CallAt(c, 0x0011EB50, 0x0079EB48);  // 0079EB43 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079EB48 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079EB4C push eax
    CallAt(c, 0x007942F0, 0x0079EB52);  // 0079EB4D call 0x007942F0
    c.ecx = R32(c.esp + 0xCu);  // 0079EB52 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079EB56 push ecx
    CallAt(c, R32(0x922540u), 0x0079EB5D);  // 0079EB57 call [0x00922540]
    c.edx = R32(0x9220D8u);  // 0079EB5D mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x87Cu);  // 0079EB63 mov eax, [edx+0x87C]
    Push(c, 0x0u);  // 0079EB69 push 0x00
    Push(c, c.eax);  // 0079EB6B push eax
    CallAt(c, R32(0x922544u), 0x0079EB72);  // 0079EB6C call [0x00922544]
    c.esp = c.esp + 0x14u;  // 0079EB72 add esp, 0x14
    Push(c, 0x823194u);  // 0079EB75 push 0x823194
    c.ecx = c.esp + 0x8u;  // 0079EB7A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0079EB83);  // 0079EB7E call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079EB83 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x87Cu);  // 0079EB88 mov eax, [eax+0x87C]
    Push(c, 0x0u);  // 0079EB8E push 0x00
    Push(c, 0x0u);  // 0079EB90 push 0x00
    Push(c, 0x0u);  // 0079EB92 push 0x00
    c.ecx = c.esp + 0x10u;  // 0079EB94 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079EB98 push ecx
    Push(c, c.eax);  // 0079EB99 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0079EB9A mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x0079EBA8);  // 0079EBA2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079EBA8 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0079EBAB lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0079EBAF mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079EBBC);  // 0079EBB7 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079EBBC mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x884u);  // 0079EBC1 mov ecx, [eax+0x884]
    c.ecx = c.ecx + 1u;  // 0079EBC7 inc ecx
    W32(c.eax + 0x884u, c.ecx);  // 0079EBC8 mov [eax+0x884], ecx
    c.edx = R32(0x9220D8u);  // 0079EBCE mov edx, [0x009220D8]
    c.esi = R32(c.edx + 0x4u);  // 0079EBD4 mov esi, [edx+0x04]
    Push(c, 0xCu);  // 0079EBD7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079EBDF);  // 0079EBD9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079EBDF add esp, 0x04
    if (c.eax != 0) {  // 0079EBE4 jz 0x0079EBF8
        W32(c.eax, 0x7F5BA0u);  // 0079EBE6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79DFE0u);  // 0079EBEC mov dword ptr [eax+0x04], 0x79DFE0
        W32(c.eax + 0x8u, c.esi);  // 0079EBF3 mov [eax+0x08], esi
        goto loc_0079EBFA;  // 0079EBF6 jmp 0x0079EBFA
    }
    c.eax = 0u;  // 0079EBF8 xor eax, eax
loc_0079EBFA:
    Push(c, 0x0u);  // 0079EBFA push 0x00
    Push(c, c.eax);  // 0079EBFC push eax
    Push(c, c.esi);  // 0079EBFD push esi
    Push(c, 0x0u);  // 0079EBFE push 0x00
    Push(c, 0x0u);  // 0079EC00 push 0x00
    Push(c, 0x0u);  // 0079EC02 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079EC0A);  // 0079EC04 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 0079EC0A mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 0079EC0E add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0079EC11 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079EC18 pop esi
    c.esp = c.esp + 0x10u;  // 0079EC19 add esp, 0x10
    return Ret(c);  // 0079EC1C ret
}

// BroLvl_drageeth_DeleteEvent18V2BombTrigger2 (0079EC20): calls BroLvl_dragons_teeth_GetEntArrayCall_1 ("event18_V2_2_bomb_trigger"), the script interface's GScr_Delete, the script interface's Ent_SetRefFlagEF, the script interface's GScr_PlaySound ("plant_bomb_notick"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_drageeth_DeleteEvent18V2BombTrigger2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079EC20 push 0xFFFFFFFF
    Push(c, 0x36ABC2u);  // 0079EC22 push 0x36ABC2
    c.eax = R32(c.fs_base);  // 0079EC27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079EC2D push eax
    W32(c.fs_base, c.esp);  // 0079EC2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0079EC35 push ecx
    Push(c, c.esi);  // 0079EC36 push esi
    Push(c, c.ecx);  // 0079EC37 push ecx
    c.ecx = c.esp;  // 0079EC38 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079EC3A mov [esp+0x08], esp
    Push(c, 0x8230BCu);  // 0079EC3E push 0x8230BC
    CallAt(c, 0x0011EB50, 0x0079EC48);  // 0079EC43 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079EC48 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079EC4C push eax
    CallAt(c, 0x007942F0, 0x0079EC52);  // 0079EC4D call 0x007942F0
    c.ecx = R32(c.esp + 0xCu);  // 0079EC52 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079EC56 push ecx
    CallAt(c, R32(0x922540u), 0x0079EC5D);  // 0079EC57 call [0x00922540]
    c.edx = R32(0x9220D8u);  // 0079EC5D mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x930u);  // 0079EC63 mov eax, [edx+0x930]
    Push(c, 0x0u);  // 0079EC69 push 0x00
    Push(c, c.eax);  // 0079EC6B push eax
    CallAt(c, R32(0x922544u), 0x0079EC72);  // 0079EC6C call [0x00922544]
    c.esp = c.esp + 0x14u;  // 0079EC72 add esp, 0x14
    Push(c, 0x823194u);  // 0079EC75 push 0x823194
    c.ecx = c.esp + 0x8u;  // 0079EC7A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0079EC83);  // 0079EC7E call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079EC83 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x930u);  // 0079EC88 mov eax, [eax+0x930]
    Push(c, 0x0u);  // 0079EC8E push 0x00
    Push(c, 0x0u);  // 0079EC90 push 0x00
    Push(c, 0x0u);  // 0079EC92 push 0x00
    c.ecx = c.esp + 0x10u;  // 0079EC94 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079EC98 push ecx
    Push(c, c.eax);  // 0079EC99 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0079EC9A mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x0079ECA8);  // 0079ECA2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079ECA8 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0079ECAB lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0079ECAF mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079ECBC);  // 0079ECB7 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079ECBC mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x884u);  // 0079ECC1 mov ecx, [eax+0x884]
    c.ecx = c.ecx + 1u;  // 0079ECC7 inc ecx
    W32(c.eax + 0x884u, c.ecx);  // 0079ECC8 mov [eax+0x884], ecx
    c.edx = R32(0x9220D8u);  // 0079ECCE mov edx, [0x009220D8]
    c.esi = R32(c.edx + 0x4u);  // 0079ECD4 mov esi, [edx+0x04]
    Push(c, 0xCu);  // 0079ECD7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079ECDF);  // 0079ECD9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079ECDF add esp, 0x04
    if (c.eax != 0) {  // 0079ECE4 jz 0x0079ECF8
        W32(c.eax, 0x7F5BA0u);  // 0079ECE6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79DFE0u);  // 0079ECEC mov dword ptr [eax+0x04], 0x79DFE0
        W32(c.eax + 0x8u, c.esi);  // 0079ECF3 mov [eax+0x08], esi
        goto loc_0079ECFA;  // 0079ECF6 jmp 0x0079ECFA
    }
    c.eax = 0u;  // 0079ECF8 xor eax, eax
loc_0079ECFA:
    Push(c, 0x0u);  // 0079ECFA push 0x00
    Push(c, c.eax);  // 0079ECFC push eax
    Push(c, c.esi);  // 0079ECFD push esi
    Push(c, 0x0u);  // 0079ECFE push 0x00
    Push(c, 0x0u);  // 0079ED00 push 0x00
    Push(c, 0x0u);  // 0079ED02 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079ED0A);  // 0079ED04 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 0079ED0A mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 0079ED0E add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0079ED11 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079ED18 pop esi
    c.esp = c.esp + 0x10u;  // 0079ED19 add esp, 0x10
    return Ret(c);  // 0079ED1C ret
}

// BroLvl_drageeth_RegisterArtillerySnowA (0079F4C0): calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, StringMap_Index_PROLOGUE_461120 ("artillery_snow"), 0x797DF0 ("PB_mortar_attack"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_Free; threads of BroScr_MortarGroupShuffledLoop; in an SEH frame, its script strings released
void BroLvl_drageeth_RegisterArtillerySnowA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0079F4C0 push 0xFFFFFFFF
    Push(c, 0x36AC00u);  // 0079F4C2 push 0x36AC00
    c.eax = R32(c.fs_base);  // 0079F4C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079F4CD push eax
    W32(c.fs_base, c.esp);  // 0079F4CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0079F4D5 sub esp, 0x20
    Push(c, c.esi);  // 0079F4D8 push esi
    c.esi = R32(0x9220D8u);  // 0079F4D9 mov esi, [0x009220D8]
    Push(c, c.edi);  // 0079F4DF push edi
    c.eax = c.esp + 0x8u;  // 0079F4E0 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079F4E4 push eax
    c.ecx = c.esp + 0x10u;  // 0079F4E5 lea ecx, [esp+0x10]
    c.esi = c.esi + 0x2E8u;  // 0079F4E9 add esi, 0x2E8
    Push(c, c.ecx);  // 0079F4EF push ecx
    c.edi = 0xD4F7F8B4u;  // 0079F4F0 mov edi, 0xD4F7F8B4
    c.ecx = c.esi;  // 0079F4F5 mov ecx, esi
    W32(c.esp + 0x10u, c.edi);  // 0079F4F7 mov [esp+0x10], edi
    CallAt(c, 0x0045E6D0, 0x0079F500);  // 0079F4FB call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0079F500 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0079F503 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0079F509 jnz 0x0079F52C
        c.edx = R32(0x922EC0u);  // 0079F50B mov edx, [0x00922EC0]
        c.eax = c.esp + 0x14u;  // 0079F511 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0079F515 push eax
        c.ecx = c.esp + 0x10u;  // 0079F516 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0079F51A push ecx
        c.ecx = c.esi;  // 0079F51B mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0079F51D mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.edx);  // 0079F521 mov [esp+0x20], edx
        CallAt(c, 0x004608A0, 0x0079F52A);  // 0079F525 call 0x004608A0
        c.eax = R32(c.eax);  // 0079F52A mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x0u);  // 0079F52C mov dword ptr [eax+0x0C], 0x00
    c.esi = R32(0x9220D8u);  // 0079F533 mov esi, [0x009220D8]
    c.edx = c.esp + 0xCu;  // 0079F539 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0079F53D push edx
    c.eax = c.esp + 0xCu;  // 0079F53E lea eax, [esp+0x0C]
    c.esi = c.esi + 0x208u;  // 0079F542 add esi, 0x208
    Push(c, c.eax);  // 0079F548 push eax
    c.ecx = c.esi;  // 0079F549 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 0079F54B mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x0079F554);  // 0079F54F call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0079F554 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 0079F557 mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 0079F55D jnz 0x0079F580
        c.ecx = R32(0x922EC0u);  // 0079F55F mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x14u;  // 0079F565 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0079F569 push edx
        c.eax = c.esp + 0x10u;  // 0079F56A lea eax, [esp+0x10]
        W32(c.esp + 0x1Cu, c.ecx);  // 0079F56E mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0079F572 push eax
        c.ecx = c.esi;  // 0079F573 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0079F575 mov [esp+0x1C], edi
        CallAt(c, 0x004608A0, 0x0079F57E);  // 0079F579 call 0x004608A0
        c.eax = R32(c.eax);  // 0079F57E mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 0079F580 mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x9220D8u);  // 0079F587 mov esi, [0x009220D8]
    c.ecx = c.esp + 0xCu;  // 0079F58D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079F591 push ecx
    c.edx = c.esp + 0xCu;  // 0079F592 lea edx, [esp+0x0C]
    c.esi = c.esi + 0x71Cu;  // 0079F596 add esi, 0x71C
    Push(c, c.edx);  // 0079F59C push edx
    c.ecx = c.esi;  // 0079F59D mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 0079F59F mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x0079F5A8);  // 0079F5A3 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0079F5A8 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 0079F5AB mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 0079F5B1 jnz 0x0079F5D3
        c.eax = R32(0x922EC0u);  // 0079F5B3 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 0079F5B8 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0079F5BC push ecx
        c.edx = c.esp + 0x10u;  // 0079F5BD lea edx, [esp+0x10]
        Push(c, c.edx);  // 0079F5C1 push edx
        c.ecx = c.esi;  // 0079F5C2 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0079F5C4 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.eax);  // 0079F5C8 mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x0079F5D1);  // 0079F5CC call 0x004608A0
        c.eax = R32(c.eax);  // 0079F5D1 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x0u);  // 0079F5D3 mov dword ptr [eax+0x0C], 0x00
    c.ecx = R32(0x9220D8u);  // 0079F5DA mov ecx, [0x009220D8]
    Push(c, 0x821284u);  // 0079F5E0 push 0x821284
    c.eax = c.esp + 0x10u;  // 0079F5E5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0079F5E9 push eax
    c.ecx = c.ecx + 0x488u;  // 0079F5EA add ecx, 0x488
    W32(c.esp + 0x14u, c.edi);  // 0079F5F0 mov [esp+0x14], edi
    CallAt(c, 0x00461120, 0x0079F5F9);  // 0079F5F4 call 0x00461120
    c.ecx = c.eax;  // 0079F5F9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0079F600);  // 0079F5FB call 0x0011DD20
    c.eax = 0xD786B4Cu;  // 0079F600 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0079F605 push eax
    Push(c, c.ecx);  // 0079F606 push ecx
    c.ecx = c.esp;  // 0079F607 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079F609 mov [esp+0x14], esp
    Push(c, 0x8231ECu);  // 0079F60D push 0x8231EC
    CallAt(c, 0x0011EB50, 0x0079F617);  // 0079F612 call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 0079F617 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0079F61B push ecx
    CallAt(c, 0x00797DF0, 0x0079F621);  // 0079F61C call 0x00797DF0
    c.esp = c.esp + 0xCu;  // 0079F621 add esp, 0x0C
    c.eax = R32(0x9220D8u);  // 0079F624 mov eax, [0x009220D8]
    ua = c.eax;
    W32(c.esp + 0x30u, 0x0u);  // 0079F62B mov dword ptr [esp+0x30], 0x00
    if (ua != 0) {  // 0079F633 jz 0x0079F63A
        c.ecx = c.eax + 0x4u;  // 0079F635 lea ecx, [eax+0x04]
        goto loc_0079F63C;  // 0079F638 jmp 0x0079F63C
    }
    c.ecx = 0u;  // 0079F63A xor ecx, ecx
loc_0079F63C:
    c.edx = c.esp + 0xCu;  // 0079F63C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0079F640 push edx
    c.eax = c.esp + 0xCu;  // 0079F641 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0079F645 push eax
    c.edx = c.esp + 0x24u;  // 0079F646 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0079F64A push edx
    Push(c, c.ecx);  // 0079F64B push ecx
    c.ecx = R32(c.ecx);  // 0079F64C mov ecx, [ecx]
    c.eax = c.esp;  // 0079F64E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0079F650 mov [esp+0x24], esp
    Push(c, 0x170A90u);  // 0079F654 push 0x170A90
    Push(c, 0x0u);  // 0079F659 push 0x00
    Push(c, 0x0u);  // 0079F65B push 0x00
    Push(c, 0x0u);  // 0079F65D push 0x00
    Push(c, 0x0u);  // 0079F65F push 0x00
    W32(c.esp + 0x30u, c.edi);  // 0079F661 mov [esp+0x30], edi
    W32(c.esp + 0x2Cu, 0xFF80193Eu);  // 0079F665 mov dword ptr [esp+0x2C], 0xFF80193E
    W32(c.eax, c.ecx);  // 0079F66D mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x0079F674);  // 0079F66F call 0x0045DEF0
    c.eax = R32(c.esp + 0x40u);  // 0079F674 mov eax, [esp+0x40]
    c.esp = c.esp + 0x24u;  // 0079F678 add esp, 0x24
    ua = c.eax;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0079F67D mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != 0) {  // 0079F685 jz 0x0079F690
        Push(c, c.eax);  // 0079F687 push eax
        CallAt(c, 0x002F5E10, 0x0079F68D);  // 0079F688 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0079F68D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0079F690 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0079F694 pop edi
    W32(c.fs_base, c.ecx);  // 0079F695 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079F69C pop esi
    c.esp = c.esp + 0x2Cu;  // 0079F69D add esp, 0x2C
    return Ret(c);  // 0079F6A0 ret
}

// BroLvl_drageeth_RegisterArtillerySnowB (0079F6B0): calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, StringMap_Index_PROLOGUE_461120 ("artillery_snow"), BroLvl_dragons_teeth_GetEntArrayCall_1 ("e15_mortar_attack"), ScrCall_ScrEnt_GetTarget, Scr_GetEntArray, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_Free; sets to 1 the byte +0x44 of an object it holds (the level object for a notify); threads of BroScr_MortarGroupShuffledLoop; in an SEH frame, its script strings released
void BroLvl_drageeth_RegisterArtillerySnowB(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0079F6B0 push 0xFFFFFFFF
    Push(c, 0x36AC1Au);  // 0079F6B2 push 0x36AC1A
    c.eax = R32(c.fs_base);  // 0079F6B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079F6BD push eax
    W32(c.fs_base, c.esp);  // 0079F6BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0079F6C5 sub esp, 0x20
    Push(c, c.ebx);  // 0079F6C8 push ebx
    Push(c, c.esi);  // 0079F6C9 push esi
    c.esi = R32(0x9220D8u);  // 0079F6CA mov esi, [0x009220D8]
    Push(c, c.edi);  // 0079F6D0 push edi
    c.eax = c.esp + 0xCu;  // 0079F6D1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0079F6D5 push eax
    c.ecx = c.esp + 0x14u;  // 0079F6D6 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 0079F6DA add esi, 0x2E8
    Push(c, c.ecx);  // 0079F6E0 push ecx
    c.edi = 0xD4F7F8B4u;  // 0079F6E1 mov edi, 0xD4F7F8B4
    c.ecx = c.esi;  // 0079F6E6 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 0079F6E8 mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x0079F6F1);  // 0079F6EC call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0079F6F1 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0079F6F4 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0079F6FA jnz 0x0079F71D
        c.edx = R32(0x922EC0u);  // 0079F6FC mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 0079F702 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0079F706 push eax
        c.ecx = c.esp + 0x14u;  // 0079F707 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0079F70B push ecx
        c.ecx = c.esi;  // 0079F70C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0079F70E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 0079F712 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x0079F71B);  // 0079F716 call 0x004608A0
        c.eax = R32(c.eax);  // 0079F71B mov eax, [eax]
    }
    c.ebx = 0u;  // 0079F71D xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 0079F71F mov [eax+0x0C], ebx
    c.esi = R32(0x9220D8u);  // 0079F722 mov esi, [0x009220D8]
    c.edx = c.esp + 0x10u;  // 0079F728 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0079F72C push edx
    c.eax = c.esp + 0x10u;  // 0079F72D lea eax, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 0079F731 add esi, 0x208
    Push(c, c.eax);  // 0079F737 push eax
    c.ecx = c.esi;  // 0079F738 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 0079F73A mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x0079F743);  // 0079F73E call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0079F743 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0079F746 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0079F74C jnz 0x0079F76F
        c.ecx = R32(0x922EC0u);  // 0079F74E mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 0079F754 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0079F758 push edx
        c.eax = c.esp + 0x14u;  // 0079F759 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0079F75D mov [esp+0x20], ecx
        Push(c, c.eax);  // 0079F761 push eax
        c.ecx = c.esi;  // 0079F762 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0079F764 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x0079F76D);  // 0079F768 call 0x004608A0
        c.eax = R32(c.eax);  // 0079F76D mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 0079F76F mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x9220D8u);  // 0079F776 mov esi, [0x009220D8]
    c.ecx = c.esp + 0x10u;  // 0079F77C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079F780 push ecx
    c.edx = c.esp + 0x10u;  // 0079F781 lea edx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 0079F785 add esi, 0x71C
    Push(c, c.edx);  // 0079F78B push edx
    c.ecx = c.esi;  // 0079F78C mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 0079F78E mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x0079F797);  // 0079F792 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0079F797 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0079F79A mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0079F7A0 jnz 0x0079F7C2
        c.eax = R32(0x922EC0u);  // 0079F7A2 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 0079F7A7 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0079F7AB push ecx
        c.edx = c.esp + 0x14u;  // 0079F7AC lea edx, [esp+0x14]
        Push(c, c.edx);  // 0079F7B0 push edx
        c.ecx = c.esi;  // 0079F7B1 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0079F7B3 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 0079F7B7 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x0079F7C0);  // 0079F7BB call 0x004608A0
        c.eax = R32(c.eax);  // 0079F7C0 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0079F7C2 mov [eax+0x0C], ebx
    c.ecx = R32(0x9220D8u);  // 0079F7C5 mov ecx, [0x009220D8]
    Push(c, 0x821284u);  // 0079F7CB push 0x821284
    c.eax = c.esp + 0x14u;  // 0079F7D0 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0079F7D4 push eax
    c.ecx = c.ecx + 0x488u;  // 0079F7D5 add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 0079F7DB mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0079F7E4);  // 0079F7DF call 0x00461120
    c.ecx = c.eax;  // 0079F7E4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0079F7EB);  // 0079F7E6 call 0x0011DD20
    Push(c, c.ecx);  // 0079F7EB push ecx
    c.ecx = c.esp;  // 0079F7EC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079F7EE mov [esp+0x14], esp
    Push(c, 0x823200u);  // 0079F7F2 push 0x823200
    CallAt(c, 0x0011EB50, 0x0079F7FC);  // 0079F7F7 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0079F7FC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0079F800 push ecx
    CallAt(c, 0x007942F0, 0x0079F806);  // 0079F801 call 0x007942F0
    c.edx = R32(c.eax);  // 0079F806 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 0079F808 mov eax, [0x009220D8]
    W32(c.eax + 0x948u, c.edx);  // 0079F80D mov [eax+0x948], edx
    c.esp = c.esp + 0x8u;  // 0079F813 add esp, 0x08
    W32(c.esp + 0x20u, c.ebx);  // 0079F816 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0079F81A mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0079F81E mov [esp+0x28], ebx
    c.ecx = c.esp + 0x10u;  // 0079F822 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079F826 push ecx
    c.ecx = R32(0x9220D8u);  // 0079F827 mov ecx, [0x009220D8]
    c.ecx = c.ecx + 0x948u;  // 0079F82D add ecx, 0x948
    W32(c.esp + 0x38u, c.ebx);  // 0079F833 mov [esp+0x38], ebx
    CallAt(c, 0x00119E50, 0x0079F83C);  // 0079F837 call 0x00119E50
    Push(c, c.ebx);  // 0079F83C push ebx
    c.edx = c.esp + 0x24u;  // 0079F83D lea edx, [esp+0x24]
    Push(c, c.edx);  // 0079F841 push edx
    c.ecx = 0xD786B4Cu;  // 0079F842 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 0079F847 push ecx
    Push(c, c.eax);  // 0079F848 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0079F849 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x0079F853);  // 0079F84E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0079F853 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0079F856 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0079F85A mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0079F863);  // 0079F85E call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079F863 mov eax, [0x009220D8]
    if (c.eax != c.ebx) {  // 0079F86A jz 0x0079F871
        c.ecx = c.eax + 0x4u;  // 0079F86C lea ecx, [eax+0x04]
        goto loc_0079F873;  // 0079F86F jmp 0x0079F873
    }
    c.ecx = 0u;  // 0079F871 xor ecx, ecx
loc_0079F873:
    c.eax = c.esp + 0x10u;  // 0079F873 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0079F877 push eax
    c.edx = c.esp + 0x10u;  // 0079F878 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0079F87C push edx
    c.eax = c.esp + 0x28u;  // 0079F87D lea eax, [esp+0x28]
    Push(c, c.eax);  // 0079F881 push eax
    Push(c, c.ecx);  // 0079F882 push ecx
    c.ecx = R32(c.ecx);  // 0079F883 mov ecx, [ecx]
    c.eax = c.esp;  // 0079F885 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0079F887 mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 0079F88B push 0x170A90
    Push(c, c.ebx);  // 0079F890 push ebx
    Push(c, c.ebx);  // 0079F891 push ebx
    Push(c, c.ebx);  // 0079F892 push ebx
    Push(c, c.ebx);  // 0079F893 push ebx
    W32(c.esp + 0x34u, c.edi);  // 0079F894 mov [esp+0x34], edi
    W32(c.esp + 0x30u, 0x98822CD0u);  // 0079F898 mov dword ptr [esp+0x30], 0x98822CD0
    W32(c.eax, c.ecx);  // 0079F8A0 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x0079F8A7);  // 0079F8A2 call 0x0045DEF0
    c.eax = R32(c.esp + 0x44u);  // 0079F8A7 mov eax, [esp+0x44]
    c.esp = c.esp + 0x24u;  // 0079F8AB add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0079F8B0 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 0079F8B8 jz 0x0079F8C3
        Push(c, c.eax);  // 0079F8BA push eax
        CallAt(c, 0x002F5E10, 0x0079F8C0);  // 0079F8BB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0079F8C0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0079F8C3 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0079F8C7 pop edi
    c.esi = Pop(c);  // 0079F8C8 pop esi
    W32(c.fs_base, c.ecx);  // 0079F8C9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079F8D0 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0079F8D1 add esp, 0x2C
    return Ret(c);  // 0079F8D4 ret
}

// BroLvl_drageeth_RegisterArtillerySnowC (0079F8E0): calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, StringMap_Index_PROLOGUE_461120 ("artillery_snow"), ScrCall_ScrEnt_GetTarget, Scr_GetEntArray, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_Free; sets to 1 the byte +0x44 of an object it holds (the level object for a notify); threads of BroScr_MortarGroupShuffledLoop; in an SEH frame, its script strings released
void BroLvl_drageeth_RegisterArtillerySnowC(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0079F8E0 push 0xFFFFFFFF
    Push(c, 0x36AC34u);  // 0079F8E2 push 0x36AC34
    c.eax = R32(c.fs_base);  // 0079F8E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079F8ED push eax
    W32(c.fs_base, c.esp);  // 0079F8EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0079F8F5 sub esp, 0x20
    Push(c, c.ebx);  // 0079F8F8 push ebx
    Push(c, c.esi);  // 0079F8F9 push esi
    c.esi = R32(0x9220D8u);  // 0079F8FA mov esi, [0x009220D8]
    Push(c, c.edi);  // 0079F900 push edi
    c.eax = c.esp + 0xCu;  // 0079F901 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0079F905 push eax
    c.ecx = c.esp + 0x14u;  // 0079F906 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 0079F90A add esi, 0x2E8
    Push(c, c.ecx);  // 0079F910 push ecx
    c.edi = 0xD4F7F8B4u;  // 0079F911 mov edi, 0xD4F7F8B4
    c.ecx = c.esi;  // 0079F916 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 0079F918 mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x0079F921);  // 0079F91C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0079F921 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0079F924 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0079F92A jnz 0x0079F94D
        c.edx = R32(0x922EC0u);  // 0079F92C mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 0079F932 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0079F936 push eax
        c.ecx = c.esp + 0x14u;  // 0079F937 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0079F93B push ecx
        c.ecx = c.esi;  // 0079F93C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0079F93E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 0079F942 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x0079F94B);  // 0079F946 call 0x004608A0
        c.eax = R32(c.eax);  // 0079F94B mov eax, [eax]
    }
    c.ebx = 0u;  // 0079F94D xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 0079F94F mov [eax+0x0C], ebx
    c.esi = R32(0x9220D8u);  // 0079F952 mov esi, [0x009220D8]
    c.edx = c.esp + 0x10u;  // 0079F958 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0079F95C push edx
    c.eax = c.esp + 0x10u;  // 0079F95D lea eax, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 0079F961 add esi, 0x208
    Push(c, c.eax);  // 0079F967 push eax
    c.ecx = c.esi;  // 0079F968 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 0079F96A mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x0079F973);  // 0079F96E call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0079F973 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0079F976 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0079F97C jnz 0x0079F99F
        c.ecx = R32(0x922EC0u);  // 0079F97E mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 0079F984 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0079F988 push edx
        c.eax = c.esp + 0x14u;  // 0079F989 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0079F98D mov [esp+0x20], ecx
        Push(c, c.eax);  // 0079F991 push eax
        c.ecx = c.esi;  // 0079F992 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0079F994 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x0079F99D);  // 0079F998 call 0x004608A0
        c.eax = R32(c.eax);  // 0079F99D mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 0079F99F mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x9220D8u);  // 0079F9A6 mov esi, [0x009220D8]
    c.ecx = c.esp + 0x10u;  // 0079F9AC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079F9B0 push ecx
    c.edx = c.esp + 0x10u;  // 0079F9B1 lea edx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 0079F9B5 add esi, 0x71C
    Push(c, c.edx);  // 0079F9BB push edx
    c.ecx = c.esi;  // 0079F9BC mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 0079F9BE mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x0079F9C7);  // 0079F9C2 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0079F9C7 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0079F9CA mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0079F9D0 jnz 0x0079F9F2
        c.eax = R32(0x922EC0u);  // 0079F9D2 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 0079F9D7 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0079F9DB push ecx
        c.edx = c.esp + 0x14u;  // 0079F9DC lea edx, [esp+0x14]
        Push(c, c.edx);  // 0079F9E0 push edx
        c.ecx = c.esi;  // 0079F9E1 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0079F9E3 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 0079F9E7 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x0079F9F0);  // 0079F9EB call 0x004608A0
        c.eax = R32(c.eax);  // 0079F9F0 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0079F9F2 mov [eax+0x0C], ebx
    c.ecx = R32(0x9220D8u);  // 0079F9F5 mov ecx, [0x009220D8]
    Push(c, 0x821284u);  // 0079F9FB push 0x821284
    c.eax = c.esp + 0x14u;  // 0079FA00 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0079FA04 push eax
    c.ecx = c.ecx + 0x488u;  // 0079FA05 add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 0079FA0B mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0079FA14);  // 0079FA0F call 0x00461120
    c.ecx = c.eax;  // 0079FA14 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0079FA1B);  // 0079FA16 call 0x0011DD20
    W32(c.esp + 0x20u, c.ebx);  // 0079FA1B mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0079FA1F mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0079FA23 mov [esp+0x28], ebx
    c.ecx = c.esp + 0x10u;  // 0079FA27 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079FA2B push ecx
    c.ecx = R32(0x9220D8u);  // 0079FA2C mov ecx, [0x009220D8]
    c.ecx = c.ecx + 0x8F0u;  // 0079FA32 add ecx, 0x8F0
    W32(c.esp + 0x38u, c.ebx);  // 0079FA38 mov [esp+0x38], ebx
    CallAt(c, 0x00119E50, 0x0079FA41);  // 0079FA3C call 0x00119E50
    Push(c, c.ebx);  // 0079FA41 push ebx
    c.edx = c.esp + 0x24u;  // 0079FA42 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0079FA46 push edx
    c.ecx = 0xD786B4Cu;  // 0079FA47 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 0079FA4C push ecx
    Push(c, c.eax);  // 0079FA4D push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0079FA4E mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x0079FA58);  // 0079FA53 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0079FA58 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0079FA5B lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0079FA5F mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0079FA68);  // 0079FA63 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079FA68 mov eax, [0x009220D8]
    if (c.eax != c.ebx) {  // 0079FA6F jz 0x0079FA76
        c.ecx = c.eax + 0x4u;  // 0079FA71 lea ecx, [eax+0x04]
        goto loc_0079FA78;  // 0079FA74 jmp 0x0079FA78
    }
    c.ecx = 0u;  // 0079FA76 xor ecx, ecx
loc_0079FA78:
    c.eax = c.esp + 0x10u;  // 0079FA78 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0079FA7C push eax
    c.edx = c.esp + 0x10u;  // 0079FA7D lea edx, [esp+0x10]
    Push(c, c.edx);  // 0079FA81 push edx
    c.eax = c.esp + 0x28u;  // 0079FA82 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0079FA86 push eax
    Push(c, c.ecx);  // 0079FA87 push ecx
    c.ecx = R32(c.ecx);  // 0079FA88 mov ecx, [ecx]
    c.eax = c.esp;  // 0079FA8A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0079FA8C mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 0079FA90 push 0x170A90
    Push(c, c.ebx);  // 0079FA95 push ebx
    Push(c, c.ebx);  // 0079FA96 push ebx
    Push(c, c.ebx);  // 0079FA97 push ebx
    Push(c, c.ebx);  // 0079FA98 push ebx
    W32(c.esp + 0x34u, c.edi);  // 0079FA99 mov [esp+0x34], edi
    W32(c.esp + 0x30u, 0x4A69A96Cu);  // 0079FA9D mov dword ptr [esp+0x30], 0x4A69A96C
    W32(c.eax, c.ecx);  // 0079FAA5 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x0079FAAC);  // 0079FAA7 call 0x0045DEF0
    c.eax = R32(c.esp + 0x44u);  // 0079FAAC mov eax, [esp+0x44]
    c.esp = c.esp + 0x24u;  // 0079FAB0 add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0079FAB5 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 0079FABD jz 0x0079FAC8
        Push(c, c.eax);  // 0079FABF push eax
        CallAt(c, 0x002F5E10, 0x0079FAC5);  // 0079FAC0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0079FAC5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0079FAC8 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0079FACC pop edi
    c.esi = Pop(c);  // 0079FACD pop esi
    W32(c.fs_base, c.ecx);  // 0079FACE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079FAD5 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0079FAD6 add esp, 0x2C
    return Ret(c);  // 0079FAD9 ret
}

// BroLvl_dragons_teeth_P47BridgeFlak (007A3D10): calls BroLvl_dragons_teeth_GetEntArrayCall_1 ("p47_bridge"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_dragons_teeth_GetEntArrayCall_1 ("e17_Flk88_01"), BroLvl_dragons_teeth_GetEntArrayCall_1 ("e17_Flk88_02"), the script interface's ScrEnt_SetHealth (2 times), BroLvl_dragons_teeth_FlakGunCrew (2 times), BroLvl_dragons_teeth_GetEntArrayCall_1 ("e17_Flk88_trig01"), ScrCall_ScrEnt_GetTarget, Scr_StartThread_ent_str_PROLOGUE, ScrCall_ScrEnt_GetTarget, Scr_StartThread_ent_str_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait; in an SEH frame, its script strings released
void BroLvl_dragons_teeth_P47BridgeFlak(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007A3D10 push 0xFFFFFFFF
    Push(c, 0x36AD1Au);  // 007A3D12 push 0x36AD1A
    c.eax = R32(c.fs_base);  // 007A3D17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A3D1D push eax
    W32(c.fs_base, c.esp);  // 007A3D1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007A3D25 sub esp, 0x08
    Push(c, c.esi);  // 007A3D28 push esi
    Push(c, c.edi);  // 007A3D29 push edi
    Push(c, c.ecx);  // 007A3D2A push ecx
    c.ecx = c.esp;  // 007A3D2B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A3D2D mov [esp+0x10], esp
    Push(c, 0x8230B0u);  // 007A3D31 push 0x8230B0
    CallAt(c, 0x0011EB50, 0x007A3D3B);  // 007A3D36 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007A3D3B lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A3D3F push eax
    CallAt(c, 0x007942F0, 0x007A3D45);  // 007A3D40 call 0x007942F0
    c.ecx = R32(c.eax);  // 007A3D45 mov ecx, [eax]
    c.edx = R32(0x9220D8u);  // 007A3D47 mov edx, [0x009220D8]
    W32(c.edx + 0x940u, c.ecx);  // 007A3D4D mov [edx+0x940], ecx
    c.eax = R32(0x9220D8u);  // 007A3D53 mov eax, [0x009220D8]
    c.esi = R32(c.eax + 0x4u);  // 007A3D58 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 007A3D5B push 0x0C
    CallAt(c, R32(0x922928u), 0x007A3D63);  // 007A3D5D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007A3D63 add esp, 0x0C
    if (c.eax != 0) {  // 007A3D68 jz 0x007A3D7C
        W32(c.eax, 0x7F5BA0u);  // 007A3D6A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x796AA0u);  // 007A3D70 mov dword ptr [eax+0x04], 0x796AA0
        W32(c.eax + 0x8u, c.esi);  // 007A3D77 mov [eax+0x08], esi
        goto loc_007A3D7E;  // 007A3D7A jmp 0x007A3D7E
    }
    c.eax = 0u;  // 007A3D7C xor eax, eax
loc_007A3D7E:
    Push(c, 0x0u);  // 007A3D7E push 0x00
    Push(c, c.eax);  // 007A3D80 push eax
    Push(c, c.esi);  // 007A3D81 push esi
    Push(c, 0x0u);  // 007A3D82 push 0x00
    Push(c, 0x0u);  // 007A3D84 push 0x00
    Push(c, 0x0u);  // 007A3D86 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A3D8E);  // 007A3D88 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007A3D8E add esp, 0x14
    c.ecx = c.esp;  // 007A3D91 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A3D93 mov [esp+0x10], esp
    Push(c, 0x8228B4u);  // 007A3D97 push 0x8228B4
    CallAt(c, 0x0011EB50, 0x007A3DA1);  // 007A3D9C call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 007A3DA1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007A3DA5 push ecx
    CallAt(c, 0x007942F0, 0x007A3DAB);  // 007A3DA6 call 0x007942F0
    c.esp = c.esp + 0x4u;  // 007A3DAB add esp, 0x04
    c.ecx = c.esp;  // 007A3DAE mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A3DB0 mov [esp+0x10], esp
    Push(c, 0x8228DCu);  // 007A3DB4 push 0x8228DC
    CallAt(c, 0x0011EB50, 0x007A3DBE);  // 007A3DB9 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 007A3DBE lea edx, [esp+0x10]
    Push(c, c.edx);  // 007A3DC2 push edx
    CallAt(c, 0x007942F0, 0x007A3DC8);  // 007A3DC3 call 0x007942F0
    c.esi = R32(c.esp + 0x10u);  // 007A3DC8 mov esi, [esp+0x10]
    Push(c, 0x2710u);  // 007A3DCC push 0x2710
    Push(c, c.esi);  // 007A3DD1 push esi
    CallAt(c, R32(0x922B94u), 0x007A3DD8);  // 007A3DD2 call [0x00922B94]
    c.edi = R32(c.esp + 0x1Cu);  // 007A3DD8 mov edi, [esp+0x1C]
    Push(c, 0x2710u);  // 007A3DDC push 0x2710
    Push(c, c.edi);  // 007A3DE1 push edi
    CallAt(c, R32(0x922B94u), 0x007A3DE8);  // 007A3DE2 call [0x00922B94]
    c.eax = R32(0x922EB4u);  // 007A3DE8 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x18u;  // 007A3DED add esp, 0x18
    Push(c, c.eax);  // 007A3DF0 push eax
    Push(c, c.ecx);  // 007A3DF1 push ecx
    c.eax = c.esp;  // 007A3DF2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007A3DF4 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 007A3DF8 mov [eax], esi
    CallAt(c, 0x007A3070, 0x007A3DFF);  // 007A3DFA call 0x007A3070
    c.ecx = R32(0x922EB4u);  // 007A3DFF mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 007A3E05 add esp, 0x08
    Push(c, c.ecx);  // 007A3E08 push ecx
    Push(c, c.ecx);  // 007A3E09 push ecx
    c.eax = c.esp;  // 007A3E0A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007A3E0C mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 007A3E10 mov [eax], edi
    CallAt(c, 0x007A3070, 0x007A3E17);  // 007A3E12 call 0x007A3070
    c.esp = c.esp + 0x4u;  // 007A3E17 add esp, 0x04
    c.ecx = c.esp;  // 007A3E1A mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A3E1C mov [esp+0x10], esp
    Push(c, 0x82326Cu);  // 007A3E20 push 0x82326C
    CallAt(c, 0x0011EB50, 0x007A3E2A);  // 007A3E25 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 007A3E2A lea edx, [esp+0x10]
    Push(c, c.edx);  // 007A3E2E push edx
    CallAt(c, 0x007942F0, 0x007A3E34);  // 007A3E2F call 0x007942F0
    c.ecx = R32(0x9220D8u);  // 007A3E34 mov ecx, [0x009220D8]
    c.eax = R32(c.eax);  // 007A3E3A mov eax, [eax]
    W32(c.ecx + 0x8F0u, c.eax);  // 007A3E3C mov [ecx+0x8F0], eax
    c.ecx = R32(0x9220D8u);  // 007A3E42 mov ecx, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A3E48 add esp, 0x08
    c.edx = c.esp + 0xCu;  // 007A3E4B lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007A3E4F push edx
    c.ecx = c.ecx + 0x8F0u;  // 007A3E50 add ecx, 0x8F0
    CallAt(c, 0x00119E50, 0x007A3E5B);  // 007A3E56 call 0x00119E50
    Push(c, c.eax);  // 007A3E5B push eax
    Push(c, c.ecx);  // 007A3E5C push ecx
    c.eax = c.esp;  // 007A3E5D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007A3E5F mov [esp+0x10], esp
    Push(c, 0x7A3C30u);  // 007A3E63 push 0x7A3C30
    Push(c, 0x0u);  // 007A3E68 push 0x00
    Push(c, 0x0u);  // 007A3E6A push 0x00
    Push(c, 0x0u);  // 007A3E6C push 0x00
    Push(c, 0x0u);  // 007A3E6E push 0x00
    W32(c.esp + 0x34u, 0x0u);  // 007A3E70 mov dword ptr [esp+0x34], 0x00
    W32(c.eax, c.esi);  // 007A3E78 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x007A3E7F);  // 007A3E7A call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 007A3E7F add esp, 0x1C
    c.esi = c.esi | 0xFFFFFFFFu;  // 007A3E82 or esi, 0xFFFFFFFF
    W32(c.esp + 0x18u, c.esi);  // 007A3E85 mov [esp+0x18], esi
    c.ecx = c.esp + 0xCu;  // 007A3E89 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x007A3E92);  // 007A3E8D call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 007A3E92 mov ecx, [0x009220D8]
    c.eax = c.esp + 0xCu;  // 007A3E98 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007A3E9C push eax
    c.ecx = c.ecx + 0x8F0u;  // 007A3E9D add ecx, 0x8F0
    CallAt(c, 0x00119E50, 0x007A3EA8);  // 007A3EA3 call 0x00119E50
    Push(c, c.eax);  // 007A3EA8 push eax
    Push(c, c.ecx);  // 007A3EA9 push ecx
    c.eax = c.esp;  // 007A3EAA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007A3EAC mov [esp+0x10], esp
    Push(c, 0x7A3C30u);  // 007A3EB0 push 0x7A3C30
    Push(c, 0x0u);  // 007A3EB5 push 0x00
    Push(c, 0x0u);  // 007A3EB7 push 0x00
    Push(c, 0x0u);  // 007A3EB9 push 0x00
    Push(c, 0x0u);  // 007A3EBB push 0x00
    W32(c.esp + 0x34u, 0x1u);  // 007A3EBD mov dword ptr [esp+0x34], 0x01
    W32(c.eax, c.edi);  // 007A3EC5 mov [eax], edi
    CallAt(c, 0x0045A7C0, 0x007A3ECC);  // 007A3EC7 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 007A3ECC add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 007A3ECF lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 007A3ED3 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x007A3EDC);  // 007A3ED7 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 007A3EDC mov ecx, [0x009220D8]
    c.esi = R32(c.ecx + 0x8F0u);  // 007A3EE2 mov esi, [ecx+0x8F0]
    Push(c, 0xCu);  // 007A3EE8 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A3EF0);  // 007A3EEA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A3EF0 add esp, 0x04
    if (c.eax != 0) {  // 007A3EF5 jz 0x007A3F09
        W32(c.eax, 0x7F5BA0u);  // 007A3EF7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79F8E0u);  // 007A3EFD mov dword ptr [eax+0x04], 0x79F8E0
        W32(c.eax + 0x8u, c.esi);  // 007A3F04 mov [eax+0x08], esi
        goto loc_007A3F0B;  // 007A3F07 jmp 0x007A3F0B
    }
    c.eax = 0u;  // 007A3F09 xor eax, eax
loc_007A3F0B:
    Push(c, c.eax);  // 007A3F0B push eax
    Push(c, 0xE2A210CFu);  // 007A3F0C push 0xE2A210CF
    Push(c, c.esi);  // 007A3F11 push esi
    Push(c, c.esi);  // 007A3F12 push esi
    Push(c, 0x0u);  // 007A3F13 push 0x00
    Push(c, 0x0u);  // 007A3F15 push 0x00
    Push(c, 0x0u);  // 007A3F17 push 0x00
    CallAt(c, R32(0x922170u), 0x007A3F1F);  // 007A3F19 call [0x00922170]
    c.ecx = R32(c.esp + 0x2Cu);  // 007A3F1F mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 007A3F23 add esp, 0x1C
    c.edi = Pop(c);  // 007A3F26 pop edi
    W32(c.fs_base, c.ecx);  // 007A3F27 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A3F2E pop esi
    c.esp = c.esp + 0x14u;  // 007A3F2F add esp, 0x14
    return Ret(c);  // 007A3F32 ret
}

// BroLvl_dragons_teeth_SetupDrones (007A50F0): calls StringMap_Index_PROLOGUE_461120 ("dragons_teeth_drones"), HashMap_Index_PROLOGUE_4642B0 ("c_1stInfwntr_Multi_2"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_dragons_teeth_SetupDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 007A50F0 sub esp, 0x10
    c.ecx = R32(0x9220D8u);  // 007A50F3 mov ecx, [0x009220D8]
    Push(c, c.esi);  // 007A50F9 push esi
    Push(c, c.edi);  // 007A50FA push edi
    Push(c, 0x8221E4u);  // 007A50FB push 0x8221E4
    c.eax = c.esp + 0xCu;  // 007A5100 lea eax, [esp+0x0C]
    c.edi = 0x5C2084A1u;  // 007A5104 mov edi, 0x5C2084A1
    Push(c, c.eax);  // 007A5109 push eax
    c.ecx = c.ecx + 0x238u;  // 007A510A add ecx, 0x238
    W32(c.esp + 0x10u, c.edi);  // 007A5110 mov [esp+0x10], edi
    CallAt(c, 0x00461120, 0x007A5119);  // 007A5114 call 0x00461120
    c.ecx = c.eax;  // 007A5119 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007A5120);  // 007A511B call 0x0011DD20
    Push(c, 0x823364u);  // 007A5120 push 0x823364
    c.ecx = c.esp + 0xCu;  // 007A5125 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007A5129 push ecx
    c.ecx = R32(0x9220D8u);  // 007A512A mov ecx, [0x009220D8]
    c.edx = c.esp + 0x18u;  // 007A5130 lea edx, [esp+0x18]
    c.esi = 0u;  // 007A5134 xor esi, esi
    Push(c, c.edx);  // 007A5136 push edx
    c.ecx = c.ecx + 0x814u;  // 007A5137 add ecx, 0x814
    W32(c.esp + 0x14u, c.esi);  // 007A513D mov [esp+0x14], esi
    W32(c.esp + 0x1Cu, c.edi);  // 007A5141 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x007A514A);  // 007A5145 call 0x004642B0
    c.ecx = c.eax;  // 007A514A mov ecx, eax
    CallAt(c, 0x00461230, 0x007A5151);  // 007A514C call 0x00461230
    c.ecx = c.eax;  // 007A5151 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007A5158);  // 007A5153 call 0x0011DD20
    Push(c, 0x7F8584u);  // 007A5158 push 0x7F8584
    c.eax = c.esp + 0x14u;  // 007A515D lea eax, [esp+0x14]
    Push(c, c.eax);  // 007A5161 push eax
    c.ecx = c.esp + 0x10u;  // 007A5162 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A5166 push ecx
    c.ecx = R32(0x9220D8u);  // 007A5167 mov ecx, [0x009220D8]
    c.ecx = c.ecx + 0x274u;  // 007A516D add ecx, 0x274
    W32(c.esp + 0x1Cu, c.esi);  // 007A5173 mov [esp+0x1C], esi
    W32(c.esp + 0x14u, c.edi);  // 007A5177 mov [esp+0x14], edi
    CallAt(c, 0x004642B0, 0x007A5180);  // 007A517B call 0x004642B0
    c.ecx = c.eax;  // 007A5180 mov ecx, eax
    CallAt(c, 0x00461230, 0x007A5187);  // 007A5182 call 0x00461230
    c.ecx = c.eax;  // 007A5187 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007A518E);  // 007A5189 call 0x0011DD20
    c.esi = R32(0x9220D8u);  // 007A518E mov esi, [0x009220D8]
    c.edx = c.esp + 0x10u;  // 007A5194 lea edx, [esp+0x10]
    Push(c, c.edx);  // 007A5198 push edx
    c.eax = c.esp + 0xCu;  // 007A5199 lea eax, [esp+0x0C]
    c.esi = c.esi + 0x7C8u;  // 007A519D add esi, 0x7C8
    Push(c, c.eax);  // 007A51A3 push eax
    c.ecx = c.esi;  // 007A51A4 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 007A51A6 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x007A51AF);  // 007A51AA call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 007A51AF mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 007A51B6 jnz 0x007A51D9
        c.ecx = R32(0x922EC0u);  // 007A51B8 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x10u;  // 007A51BE lea edx, [esp+0x10]
        Push(c, c.edx);  // 007A51C2 push edx
        c.eax = c.esp + 0xCu;  // 007A51C3 lea eax, [esp+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 007A51C7 mov [esp+0x18], ecx
        Push(c, c.eax);  // 007A51CB push eax
        c.ecx = c.esi;  // 007A51CC mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 007A51CE mov [esp+0x18], edi
        CallAt(c, 0x004608A0, 0x007A51D7);  // 007A51D2 call 0x004608A0
        c.eax = R32(c.eax);  // 007A51D7 mov eax, [eax]
    }
    c.ecx = R32(0x8CC9A0u);  // 007A51D9 mov ecx, [0x008CC9A0]
    Push(c, c.ebx);  // 007A51DF push ebx
    W32(c.eax + 0xCu, c.ecx);  // 007A51E0 mov [eax+0x0C], ecx
    c.ecx = R32(0x9220D8u);  // 007A51E3 mov ecx, [0x009220D8]
    c.edx = c.esp + 0x14u;  // 007A51E9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A51ED push edx
    c.eax = c.esp + 0x10u;  // 007A51EE lea eax, [esp+0x10]
    c.ebx = 0x6E28ADC5u;  // 007A51F2 mov ebx, 0x6E28ADC5
    Push(c, c.eax);  // 007A51F7 push eax
    c.ecx = c.ecx + 0x744u;  // 007A51F8 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 007A51FE mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 007A5202 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x007A520B);  // 007A5206 call 0x00464380
    c.ecx = c.eax;  // 007A520B mov ecx, eax
    CallAt(c, 0x004612F0, 0x007A5212);  // 007A520D call 0x004612F0
    c.esi = c.eax;  // 007A5212 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 007A5214 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 007A5219 jnbe 0x007A5226
        Push(c, 0x4u);  // 007A521B push 0x04
        Push(c, 0x1u);  // 007A521D push 0x01
        c.ecx = c.esi;  // 007A521F mov ecx, esi
        CallAt(c, 0x0045D480, 0x007A5226);  // 007A5221 call 0x0045D480
    }
    c.ecx = R32(0x8CC934u);  // 007A5226 mov ecx, [0x008CC934]
    c.esi = R32(c.esi);  // 007A522C mov esi, [esi]
    W32(c.esi, c.ecx);  // 007A522E mov [esi], ecx
    c.ecx = R32(0x9220D8u);  // 007A5230 mov ecx, [0x009220D8]
    c.edx = c.esp + 0x14u;  // 007A5236 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A523A push edx
    c.eax = c.esp + 0x10u;  // 007A523B lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A523F push eax
    c.ecx = c.ecx + 0x744u;  // 007A5240 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 007A5246 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 007A524A mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x007A5253);  // 007A524E call 0x00464380
    c.ecx = c.eax;  // 007A5253 mov ecx, eax
    CallAt(c, 0x004612F0, 0x007A525A);  // 007A5255 call 0x004612F0
    c.esi = c.eax;  // 007A525A mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 007A5260 jnbe 0x007A526D
        Push(c, 0x5u);  // 007A5262 push 0x05
        Push(c, 0x2u);  // 007A5264 push 0x02
        c.ecx = c.esi;  // 007A5266 mov ecx, esi
        CallAt(c, 0x0045D480, 0x007A526D);  // 007A5268 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 007A526D mov eax, [esi]
    c.ecx = R32(0x8CC940u);  // 007A526F mov ecx, [0x008CC940]
    c.eax = c.eax + 0x4u;  // 007A5275 add eax, 0x04
    W32(c.eax, c.ecx);  // 007A5278 mov [eax], ecx
    c.ecx = R32(0x9220D8u);  // 007A527A mov ecx, [0x009220D8]
    c.edx = c.esp + 0x14u;  // 007A5280 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A5284 push edx
    c.eax = c.esp + 0x10u;  // 007A5285 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A5289 push eax
    c.ecx = c.ecx + 0x744u;  // 007A528A add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 007A5290 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 007A5294 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x007A529D);  // 007A5298 call 0x00464380
    c.ecx = c.eax;  // 007A529D mov ecx, eax
    CallAt(c, 0x004612F0, 0x007A52A4);  // 007A529F call 0x004612F0
    c.esi = c.eax;  // 007A52A4 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 007A52AA jnbe 0x007A52B7
        Push(c, 0x6u);  // 007A52AC push 0x06
        Push(c, 0x3u);  // 007A52AE push 0x03
        c.ecx = c.esi;  // 007A52B0 mov ecx, esi
        CallAt(c, 0x0045D480, 0x007A52B7);  // 007A52B2 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 007A52B7 mov eax, [esi]
    c.ecx = R32(0x8CC994u);  // 007A52B9 mov ecx, [0x008CC994]
    c.eax = c.eax + 0x8u;  // 007A52BF add eax, 0x08
    W32(c.eax, c.ecx);  // 007A52C2 mov [eax], ecx
    c.ecx = R32(0x9220D8u);  // 007A52C4 mov ecx, [0x009220D8]
    c.edx = c.esp + 0x14u;  // 007A52CA lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A52CE push edx
    c.eax = c.esp + 0x10u;  // 007A52CF lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A52D3 push eax
    c.ecx = c.ecx + 0x744u;  // 007A52D4 add ecx, 0x744
    W32(c.esp + 0x1Cu, 0xD5CDD358u);  // 007A52DA mov dword ptr [esp+0x1C], 0xD5CDD358
    W32(c.esp + 0x14u, c.edi);  // 007A52E2 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x007A52EB);  // 007A52E6 call 0x00464380
    c.ecx = c.eax;  // 007A52EB mov ecx, eax
    CallAt(c, 0x004612F0, 0x007A52F2);  // 007A52ED call 0x004612F0
    c.esi = c.eax;  // 007A52F2 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 007A52F4 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 007A52F9 jnbe 0x007A5306
        Push(c, 0x4u);  // 007A52FB push 0x04
        Push(c, 0x1u);  // 007A52FD push 0x01
        c.ecx = c.esi;  // 007A52FF mov ecx, esi
        CallAt(c, 0x0045D480, 0x007A5306);  // 007A5301 call 0x0045D480
    }
    c.ecx = R32(0x8CC988u);  // 007A5306 mov ecx, [0x008CC988]
    c.esi = R32(c.esi);  // 007A530C mov esi, [esi]
    W32(c.esi, c.ecx);  // 007A530E mov [esi], ecx
    c.ecx = R32(0x9220D8u);  // 007A5310 mov ecx, [0x009220D8]
    c.edx = c.esp + 0x14u;  // 007A5316 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A531A push edx
    c.eax = c.esp + 0x10u;  // 007A531B lea eax, [esp+0x10]
    c.ebx = 0xFC1193Cu;  // 007A531F mov ebx, 0xFC1193C
    Push(c, c.eax);  // 007A5324 push eax
    c.ecx = c.ecx + 0x744u;  // 007A5325 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 007A532B mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 007A532F mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x007A5338);  // 007A5333 call 0x00464380
    c.ecx = c.eax;  // 007A5338 mov ecx, eax
    CallAt(c, 0x004612F0, 0x007A533F);  // 007A533A call 0x004612F0
    c.esi = c.eax;  // 007A533F mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 007A5341 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 007A5346 jnbe 0x007A5353
        Push(c, 0x4u);  // 007A5348 push 0x04
        Push(c, 0x1u);  // 007A534A push 0x01
        c.ecx = c.esi;  // 007A534C mov ecx, esi
        CallAt(c, 0x0045D480, 0x007A5353);  // 007A534E call 0x0045D480
    }
    c.ecx = R32(0x8CC97Cu);  // 007A5353 mov ecx, [0x008CC97C]
    c.esi = R32(c.esi);  // 007A5359 mov esi, [esi]
    W32(c.esi, c.ecx);  // 007A535B mov [esi], ecx
    c.ecx = R32(0x9220D8u);  // 007A535D mov ecx, [0x009220D8]
    c.edx = c.esp + 0x14u;  // 007A5363 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A5367 push edx
    c.eax = c.esp + 0x10u;  // 007A5368 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A536C push eax
    c.ecx = c.ecx + 0x744u;  // 007A536D add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 007A5373 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 007A5377 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x007A5380);  // 007A537B call 0x00464380
    c.ecx = c.eax;  // 007A5380 mov ecx, eax
    CallAt(c, 0x004612F0, 0x007A5387);  // 007A5382 call 0x004612F0
    c.esi = c.eax;  // 007A5387 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 007A538D jnbe 0x007A539A
        Push(c, 0x5u);  // 007A538F push 0x05
        Push(c, 0x2u);  // 007A5391 push 0x02
        c.ecx = c.esi;  // 007A5393 mov ecx, esi
        CallAt(c, 0x0045D480, 0x007A539A);  // 007A5395 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 007A539A mov eax, [esi]
    c.ecx = R32(0x8CC94Cu);  // 007A539C mov ecx, [0x008CC94C]
    c.eax = c.eax + 0x4u;  // 007A53A2 add eax, 0x04
    W32(c.eax, c.ecx);  // 007A53A5 mov [eax], ecx
    c.ecx = R32(0x9220D8u);  // 007A53A7 mov ecx, [0x009220D8]
    c.edx = c.esp + 0x14u;  // 007A53AD lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A53B1 push edx
    c.eax = c.esp + 0x10u;  // 007A53B2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A53B6 push eax
    c.ecx = c.ecx + 0x744u;  // 007A53B7 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 007A53BD mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 007A53C1 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x007A53CA);  // 007A53C5 call 0x00464380
    c.ecx = c.eax;  // 007A53CA mov ecx, eax
    CallAt(c, 0x004612F0, 0x007A53D1);  // 007A53CC call 0x004612F0
    c.esi = c.eax;  // 007A53D1 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 007A53D7 jnbe 0x007A53E4
        Push(c, 0x6u);  // 007A53D9 push 0x06
        Push(c, 0x3u);  // 007A53DB push 0x03
        c.ecx = c.esi;  // 007A53DD mov ecx, esi
        CallAt(c, 0x0045D480, 0x007A53E4);  // 007A53DF call 0x0045D480
    }
    c.eax = R32(c.esi);  // 007A53E4 mov eax, [esi]
    c.ecx = R32(0x8CC958u);  // 007A53E6 mov ecx, [0x008CC958]
    c.eax = c.eax + 0x8u;  // 007A53EC add eax, 0x08
    W32(c.eax, c.ecx);  // 007A53EF mov [eax], ecx
    c.ecx = R32(0x9220D8u);  // 007A53F1 mov ecx, [0x009220D8]
    c.edx = c.esp + 0x14u;  // 007A53F7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A53FB push edx
    c.eax = c.esp + 0x10u;  // 007A53FC lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A5400 push eax
    c.ecx = c.ecx + 0x744u;  // 007A5401 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 007A5407 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 007A540B mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x007A5414);  // 007A540F call 0x00464380
    c.ecx = c.eax;  // 007A5414 mov ecx, eax
    CallAt(c, 0x004612F0, 0x007A541B);  // 007A5416 call 0x004612F0
    c.esi = c.eax;  // 007A541B mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 007A5421 jnbe 0x007A542E
        Push(c, 0x7u);  // 007A5423 push 0x07
        Push(c, 0x4u);  // 007A5425 push 0x04
        c.ecx = c.esi;  // 007A5427 mov ecx, esi
        CallAt(c, 0x0045D480, 0x007A542E);  // 007A5429 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 007A542E mov eax, [esi]
    c.ecx = R32(0x8CC964u);  // 007A5430 mov ecx, [0x008CC964]
    c.eax = c.eax + 0xCu;  // 007A5436 add eax, 0x0C
    W32(c.eax, c.ecx);  // 007A5439 mov [eax], ecx
    c.ecx = R32(0x9220D8u);  // 007A543B mov ecx, [0x009220D8]
    c.edx = c.esp + 0x14u;  // 007A5441 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A5445 push edx
    c.eax = c.esp + 0x10u;  // 007A5446 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A544A push eax
    c.ecx = c.ecx + 0x744u;  // 007A544B add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 007A5451 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 007A5455 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x007A545E);  // 007A5459 call 0x00464380
    c.ecx = c.eax;  // 007A545E mov ecx, eax
    CallAt(c, 0x004612F0, 0x007A5465);  // 007A5460 call 0x004612F0
    c.esi = c.eax;  // 007A5465 mov esi, eax
    ua = R32(c.esi + 0x8u); ub = 0x4u;
    c.ebx = Pop(c);  // 007A546B pop ebx
    if (ua > ub) {  // 007A546C jbe 0x007A5481
        c.esi = R32(c.esi);  // 007A546E mov esi, [esi]
        c.ecx = R32(0x8CC970u);  // 007A5470 mov ecx, [0x008CC970]
        c.esi = c.esi + 0x10u;  // 007A5476 add esi, 0x10
        c.edi = Pop(c);  // 007A5479 pop edi
        W32(c.esi, c.ecx);  // 007A547A mov [esi], ecx
        c.esi = Pop(c);  // 007A547C pop esi
        c.esp = c.esp + 0x10u;  // 007A547D add esp, 0x10
        return Ret(c);  // 007A5480 ret
    }
    Push(c, 0x8u);  // 007A5481 push 0x08
    Push(c, 0x5u);  // 007A5483 push 0x05
    c.ecx = c.esi;  // 007A5485 mov ecx, esi
    CallAt(c, 0x0045D480, 0x007A548C);  // 007A5487 call 0x0045D480
    c.esi = R32(c.esi);  // 007A548C mov esi, [esi]
    c.edx = R32(0x8CC970u);  // 007A548E mov edx, [0x008CC970]
    c.esi = c.esi + 0x10u;  // 007A5494 add esi, 0x10
    c.edi = Pop(c);  // 007A5497 pop edi
    W32(c.esi, c.edx);  // 007A5498 mov [esi], edx
    c.esi = Pop(c);  // 007A549A pop esi
    c.esp = c.esp + 0x10u;  // 007A549B add esp, 0x10
    return Ret(c);  // 007A549E ret
}

// BroLvl_dragons_teeth_HandleSkipto (007A6D80): calls ScrCall_GScr_GetCvar ("skipto"), the script interface's ScrIface_Alloc ("event15"), the script interface's Scr_CreateThread, ScrCall_GScr_GetCvar ("skipto"), the script interface's ScrIface_Alloc ("event16"), ScrCall_GScr_GetCvar ("skipto"), ScrCall_GScr_GetCvar ("event17", "skipto"), Scr_StartThreadFunctor1 ("event18"); threads of BroLvl_dragons_teeth_FinalIgc; in an SEH frame, its script strings released
void BroLvl_dragons_teeth_HandleSkipto(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007A6D80 push 0xFFFFFFFF
    Push(c, 0x36AE46u);  // 007A6D82 push 0x36AE46
    c.eax = R32(c.fs_base);  // 007A6D87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A6D8D push eax
    W32(c.fs_base, c.esp);  // 007A6D8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007A6D95 sub esp, 0x08
    Push(c, c.ebx);  // 007A6D98 push ebx
    Push(c, c.esi);  // 007A6D99 push esi
    c.eax = c.esp + 0x8u;  // 007A6D9A lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 007A6D9E push 0x7F4CCC
    Push(c, c.eax);  // 007A6DA3 push eax
    CallAt(c, 0x0011A6B0, 0x007A6DA9);  // 007A6DA4 call 0x0011A6B0
    Push(c, 0x823494u);  // 007A6DA9 push 0x823494
    Push(c, c.eax);  // 007A6DAE push eax
    W32(c.esp + 0x28u, 0x0u);  // 007A6DAF mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D7C0, 0x007A6DBC);  // 007A6DB7 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 007A6DBC or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 007A6DBF add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007A6DC2 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007A6DC6 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 007A6DC8 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x007A6DD1);  // 007A6DCC call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007A6E35;  // 007A6DD3 jz 0x007A6E35
    c.eax = R32(0x9220D8u);  // 007A6DD5 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007A6DDC jz 0x007A6DE3
        c.eax = c.eax + 0x4u;  // 007A6DDE add eax, 0x04
        goto loc_007A6DE5;  // 007A6DE1 jmp 0x007A6DE5
    }
    c.eax = 0u;  // 007A6DE3 xor eax, eax
loc_007A6DE5:
    c.esi = R32(c.eax);  // 007A6DE5 mov esi, [eax]
    Push(c, 0xCu);  // 007A6DE7 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A6DEF);  // 007A6DE9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A6DEF add esp, 0x04
    if (c.eax == 0) goto loc_007A6E08;  // 007A6DF4 jz 0x007A6E08
    W32(c.eax, 0x7F5BA0u);  // 007A6DF6 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x7A5F40u);  // 007A6DFC mov dword ptr [eax+0x04], 0x7A5F40
    W32(c.eax + 0x8u, c.esi);  // 007A6E03 mov [eax+0x08], esi
    goto loc_007A6E0A;  // 007A6E06 jmp 0x007A6E0A
loc_007A6E08:
    c.eax = 0u;  // 007A6E08 xor eax, eax
loc_007A6E0A:
    Push(c, 0x0u);  // 007A6E0A push 0x00
    Push(c, c.eax);  // 007A6E0C push eax
    Push(c, c.esi);  // 007A6E0D push esi
    Push(c, 0x0u);  // 007A6E0E push 0x00
    Push(c, 0x0u);  // 007A6E10 push 0x00
    Push(c, 0x0u);  // 007A6E12 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A6E1A);  // 007A6E14 call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 007A6E1A mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 007A6E1E add esp, 0x18
    W8(c.eax, uint8_t(0x1u));  // 007A6E21 mov byte ptr [eax], 0x01
    c.ecx = R32(c.esp + 0x10u);  // 007A6E24 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 007A6E28 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A6E2F pop esi
    c.ebx = Pop(c);  // 007A6E30 pop ebx
    c.esp = c.esp + 0x14u;  // 007A6E31 add esp, 0x14
    return Ret(c);  // 007A6E34 ret
loc_007A6E35:
    c.ecx = c.esp + 0x8u;  // 007A6E35 lea ecx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 007A6E39 push 0x7F4CCC
    Push(c, c.ecx);  // 007A6E3E push ecx
    CallAt(c, 0x0011A6B0, 0x007A6E44);  // 007A6E3F call 0x0011A6B0
    Push(c, 0x82348Cu);  // 007A6E44 push 0x82348C
    Push(c, c.eax);  // 007A6E49 push eax
    W32(c.esp + 0x28u, 0x1u);  // 007A6E4A mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D7C0, 0x007A6E57);  // 007A6E52 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007A6E57 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007A6E5A lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007A6E5E mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 007A6E60 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x007A6E69);  // 007A6E64 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007A6EA7;  // 007A6E6B jz 0x007A6EA7
    c.eax = R32(0x9220D8u);  // 007A6E6D mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007A6E74 jz 0x007A6E7B
        c.eax = c.eax + 0x4u;  // 007A6E76 add eax, 0x04
        goto loc_007A6E7D;  // 007A6E79 jmp 0x007A6E7D
    }
    c.eax = 0u;  // 007A6E7B xor eax, eax
loc_007A6E7D:
    c.esi = R32(c.eax);  // 007A6E7D mov esi, [eax]
    Push(c, 0xCu);  // 007A6E7F push 0x0C
    CallAt(c, R32(0x922928u), 0x007A6E87);  // 007A6E81 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A6E87 add esp, 0x04
    if (c.eax == 0) goto loc_007A6E08;  // 007A6E8C jz 0x007A6E08
    W32(c.eax, 0x7F5BA0u);  // 007A6E92 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x79ED20u);  // 007A6E98 mov dword ptr [eax+0x04], 0x79ED20
    W32(c.eax + 0x8u, c.esi);  // 007A6E9F mov [eax+0x08], esi
    goto loc_007A6E0A;  // 007A6EA2 jmp 0x007A6E0A
loc_007A6EA7:
    c.edx = c.esp + 0x8u;  // 007A6EA7 lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 007A6EAB push 0x7F4CCC
    Push(c, c.edx);  // 007A6EB0 push edx
    CallAt(c, 0x0011A6B0, 0x007A6EB6);  // 007A6EB1 call 0x0011A6B0
    Push(c, 0x823484u);  // 007A6EB6 push 0x823484
    Push(c, c.eax);  // 007A6EBB push eax
    W32(c.esp + 0x28u, 0x2u);  // 007A6EBC mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D7C0, 0x007A6EC9);  // 007A6EC4 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007A6EC9 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007A6ECC lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007A6ED0 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 007A6ED2 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x007A6EDB);  // 007A6ED6 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 007A6EDD jz 0x007A6F09
        c.eax = R32(0x9220D8u);  // 007A6EDF mov eax, [0x009220D8]
        if (c.eax != 0) {  // 007A6EE6 jz 0x007A6EF9
            c.ecx = c.eax + 0x4u;  // 007A6EE8 lea ecx, [eax+0x04]
            Push(c, c.ecx);  // 007A6EEB push ecx
            W32(c.esp + 0xCu, c.esp);  // 007A6EEC mov [esp+0x0C], esp
            c.eax = c.esp;  // 007A6EF0 mov eax, esp
            Push(c, 0x7A3FF0u);  // 007A6EF2 push 0x7A3FF0
            goto loc_007A6F5D;  // 007A6EF7 jmp 0x007A6F5D
        }
        c.ecx = 0u;  // 007A6EF9 xor ecx, ecx
        Push(c, c.ecx);  // 007A6EFB push ecx
        W32(c.esp + 0xCu, c.esp);  // 007A6EFC mov [esp+0x0C], esp
        c.eax = c.esp;  // 007A6F00 mov eax, esp
        Push(c, 0x7A3FF0u);  // 007A6F02 push 0x7A3FF0
        goto loc_007A6F5D;  // 007A6F07 jmp 0x007A6F5D
    }
    c.edx = c.esp + 0xCu;  // 007A6F09 lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 007A6F0D push 0x7F4CCC
    Push(c, c.edx);  // 007A6F12 push edx
    CallAt(c, 0x0011A6B0, 0x007A6F18);  // 007A6F13 call 0x0011A6B0
    Push(c, 0x82347Cu);  // 007A6F18 push 0x82347C
    Push(c, c.eax);  // 007A6F1D push eax
    W32(c.esp + 0x28u, 0x3u);  // 007A6F1E mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D7C0, 0x007A6F2B);  // 007A6F26 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007A6F2B add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 007A6F2E lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007A6F32 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 007A6F34 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x007A6F3D);  // 007A6F38 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007A6F89;  // 007A6F3F jz 0x007A6F89
    c.eax = R32(0x9220D8u);  // 007A6F41 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007A6F48 jz 0x007A6F4F
        c.ecx = c.eax + 0x4u;  // 007A6F4A lea ecx, [eax+0x04]
        goto loc_007A6F51;  // 007A6F4D jmp 0x007A6F51
    }
    c.ecx = 0u;  // 007A6F4F xor ecx, ecx
loc_007A6F51:
    Push(c, c.ecx);  // 007A6F51 push ecx
    W32(c.esp + 0xCu, c.esp);  // 007A6F52 mov [esp+0x0C], esp
    c.eax = c.esp;  // 007A6F56 mov eax, esp
    Push(c, 0x7A4760u);  // 007A6F58 push 0x7A4760
loc_007A6F5D:
    c.ecx = R32(c.ecx);  // 007A6F5D mov ecx, [ecx]
    Push(c, 0x0u);  // 007A6F5F push 0x00
    Push(c, 0x0u);  // 007A6F61 push 0x00
    Push(c, 0x0u);  // 007A6F63 push 0x00
    Push(c, 0x0u);  // 007A6F65 push 0x00
    W32(c.eax, c.ecx);  // 007A6F67 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007A6F6E);  // 007A6F69 call 0x0011A910
    c.eax = R32(c.esp + 0x38u);  // 007A6F6E mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 007A6F72 add esp, 0x18
    W8(c.eax, uint8_t(0x1u));  // 007A6F75 mov byte ptr [eax], 0x01
    c.ecx = R32(c.esp + 0x10u);  // 007A6F78 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 007A6F7C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A6F83 pop esi
    c.ebx = Pop(c);  // 007A6F84 pop ebx
    c.esp = c.esp + 0x14u;  // 007A6F85 add esp, 0x14
    return Ret(c);  // 007A6F88 ret
loc_007A6F89:
    c.eax = R32(c.esp + 0x20u);  // 007A6F89 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 007A6F8D mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 007A6F91 pop esi
    W8(c.eax, uint8_t(0x0u));  // 007A6F92 mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 007A6F95 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A6F9C pop ebx
    c.esp = c.esp + 0x14u;  // 007A6F9D add esp, 0x14
    return Ret(c);  // 007A6FA0 ret
}

// LevelScript_dragons_teeth_Main (007A89A0): calls Scr_Alloc, 0x7A9C90, Scr_Alloc, anim_wad_Anim_Ctor_PROLOGUE, the script interface's GScr_GetLevelEnt8Handle, the script interface's GScr_GetPlayerHandle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread ("InternalMain", "entrypoint.inl"); threads of LevelScript_dragons_teeth_InternalMain; in an SEH frame, its script strings released
void LevelScript_dragons_teeth_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007A89A0 push 0xFFFFFFFF
    Push(c, 0x36AF06u);  // 007A89A2 push 0x36AF06
    c.eax = R32(c.fs_base);  // 007A89A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A89AD push eax
    W32(c.fs_base, c.esp);  // 007A89AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007A89B5 push ecx
    Push(c, 0x4u);  // 007A89B6 push 0x04
    Push(c, 0x94Cu);  // 007A89B8 push 0x94C
    CallAt(c, 0x002FB3D0, 0x007A89C2);  // 007A89BD call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 007A89C2 add esp, 0x08
    W32(c.esp, c.eax);  // 007A89C5 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 007A89CA mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 007A89D2 jz 0x007A89DD
        c.ecx = c.eax;  // 007A89D4 mov ecx, eax
        CallAt(c, 0x007A9C90, 0x007A89DB);  // 007A89D6 call 0x007A9C90
        goto loc_007A89DF;  // 007A89DB jmp 0x007A89DF
    }
    c.eax = 0u;  // 007A89DD xor eax, eax
loc_007A89DF:
    Push(c, c.esi);  // 007A89DF push esi
    Push(c, 0x4u);  // 007A89E0 push 0x04
    Push(c, 0x19Cu);  // 007A89E2 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 007A89E7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x9220E0u, c.eax);  // 007A89EF mov [0x009220E0], eax
    W32(0x9220D8u, c.eax);  // 007A89F4 mov [0x009220D8], eax
    W32(0x922EF8u, c.eax);  // 007A89F9 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 007A89FE mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x007A8A08);  // 007A8A03 call 0x002FB3D0
    c.esi = c.eax;  // 007A8A08 mov esi, eax
    c.esp = c.esp + 0x8u;  // 007A8A0A add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 007A8A0D mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 007A8A13 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 007A8A1B jz 0x007A8A2E
        c.ecx = c.esi;  // 007A8A1D mov ecx, esi
        CallAt(c, 0x0045D710, 0x007A8A24);  // 007A8A1F call 0x0045D710
        W32(c.esi, 0x8230ACu);  // 007A8A24 mov dword ptr [esi], 0x8230AC
        c.eax = c.esi;  // 007A8A2A mov eax, esi
        goto loc_007A8A30;  // 007A8A2C jmp 0x007A8A30
    }
    c.eax = 0u;  // 007A8A2E xor eax, eax
loc_007A8A30:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007A8A30 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x9220E4u, c.eax);  // 007A8A38 mov [0x009220E4], eax
    W32(0x9220DCu, c.eax);  // 007A8A3D mov [0x009220DC], eax
    W32(0x922EFCu, c.eax);  // 007A8A42 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 007A8A47 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x007A8A52);  // 007A8A4C call [0x009229EC]
    c.ecx = R32(0x9220E0u);  // 007A8A52 mov ecx, [0x009220E0]
    W32(c.ecx + 0x4u, c.eax);  // 007A8A58 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x007A8A61);  // 007A8A5B call [0x009229F0]
    Push(c, 0xCu);  // 007A8A61 push 0x0C
    W32(0x922EECu, c.eax);  // 007A8A63 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 007A8A68 mov [0x009236DC], eax
    W32(0x9220ECu, c.eax);  // 007A8A6D mov [0x009220EC], eax
    CallAt(c, R32(0x922928u), 0x007A8A78);  // 007A8A72 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A8A78 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 007A8A7D pop esi
    if (ua == 0) goto loc_007A8AA5;  // 007A8A7E jz 0x007A8AA5
    c.ecx = R32(0x9220E0u);  // 007A8A80 mov ecx, [0x009220E0]
    if (c.ecx != 0) {  // 007A8A88 jz 0x007A8A8F
        c.ecx = c.ecx + 0x4u;  // 007A8A8A add ecx, 0x04
        goto loc_007A8A91;  // 007A8A8D jmp 0x007A8A91
    }
    c.ecx = 0u;  // 007A8A8F xor ecx, ecx
loc_007A8A91:
    W32(c.eax, 0x7F5BA0u);  // 007A8A91 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x7A81B0u);  // 007A8A97 mov dword ptr [eax+0x04], 0x7A81B0
    c.edx = R32(c.ecx);  // 007A8A9E mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 007A8AA0 mov [eax+0x08], edx
    goto loc_007A8AA7;  // 007A8AA3 jmp 0x007A8AA7
loc_007A8AA5:
    c.eax = 0u;  // 007A8AA5 xor eax, eax
loc_007A8AA7:
    c.ecx = R32(0x9220E0u);  // 007A8AA7 mov ecx, [0x009220E0]
    c.ecx = R32(c.ecx + 0x4u);  // 007A8AAD mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 007A8AB0 push 0x01
    Push(c, c.eax);  // 007A8AB2 push eax
    Push(c, c.ecx);  // 007A8AB3 push ecx
    Push(c, 0x7F8B1Cu);  // 007A8AB4 push 0x7F8B1C
    Push(c, 0x0u);  // 007A8AB9 push 0x00
    Push(c, 0x7F8B0Cu);  // 007A8ABB push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x007A8AC6);  // 007A8AC0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 007A8AC6 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 007A8ACA mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 007A8ACF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 007A8AD6 add esp, 0x28
    return Ret(c);  // 007A8AD9 ret
}

// BroLvl_drageeth_Level_Ctor (007A9C90): calls util_wad_Level_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE; in an SEH frame, its script strings released
void BroLvl_drageeth_Level_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007A9C90 push 0xFFFFFFFF
    Push(c, 0x36AF78u);  // 007A9C92 push 0x36AF78
    c.eax = R32(c.fs_base);  // 007A9C97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A9C9D push eax
    W32(c.fs_base, c.esp);  // 007A9C9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007A9CA5 sub esp, 0x08
    Push(c, c.esi);  // 007A9CA8 push esi
    c.esi = c.ecx;  // 007A9CA9 mov esi, ecx
    Push(c, c.edi);  // 007A9CAB push edi
    W32(c.esp + 0xCu, c.esi);  // 007A9CAC mov [esp+0x0C], esi
    CallAt(c, 0x00465BD0, 0x007A9CB5);  // 007A9CB0 call 0x00465BD0
    W32(c.esi, 0x823508u);  // 007A9CB5 mov dword ptr [esi], 0x823508
    c.edi = 0u;  // 007A9CBB xor edi, edi
    W32(c.esi + 0x840u, c.edi);  // 007A9CBD mov [esi+0x840], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 007A9CC3 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x844u, uint8_t((c.eax & 0xFF)));  // 007A9CC8 mov byte ptr [esi+0x844], al
    W32(c.esi + 0x848u, c.edi);  // 007A9CCE mov [esi+0x848], edi
    c.ecx = R32(0x922EC0u);  // 007A9CD4 mov ecx, [0x00922EC0]
    W32(c.esi + 0x84Cu, c.ecx);  // 007A9CDA mov [esi+0x84C], ecx
    c.edx = R32(0x922EC0u);  // 007A9CE0 mov edx, [0x00922EC0]
    W32(c.esi + 0x850u, c.edx);  // 007A9CE6 mov [esi+0x850], edx
    W32(c.esi + 0x854u, c.edi);  // 007A9CEC mov [esi+0x854], edi
    W32(c.esi + 0x858u, c.edi);  // 007A9CF2 mov [esi+0x858], edi
    W32(c.esi + 0x85Cu, c.edi);  // 007A9CF8 mov [esi+0x85C], edi
    W32(c.esi + 0x860u, c.edi);  // 007A9CFE mov [esi+0x860], edi
    W32(c.esi + 0x868u, c.edi);  // 007A9D04 mov [esi+0x868], edi
    W32(c.esi + 0x86Cu, c.edi);  // 007A9D0A mov [esi+0x86C], edi
    W32(c.esi + 0x870u, c.edi);  // 007A9D10 mov [esi+0x870], edi
    W32(c.esi + 0x874u, c.edi);  // 007A9D16 mov [esi+0x874], edi
    c.eax = R32(0x922EC0u);  // 007A9D1C mov eax, [0x00922EC0]
    W32(c.esi + 0x878u, c.eax);  // 007A9D21 mov [esi+0x878], eax
    W32(c.esi + 0x87Cu, c.edi);  // 007A9D27 mov [esi+0x87C], edi
    W32(c.esi + 0x880u, c.edi);  // 007A9D2D mov [esi+0x880], edi
    c.ecx = R32(0x922EC0u);  // 007A9D33 mov ecx, [0x00922EC0]
    W32(c.esi + 0x884u, c.ecx);  // 007A9D39 mov [esi+0x884], ecx
    W32(c.esi + 0x888u, c.edi);  // 007A9D3F mov [esi+0x888], edi
    W32(c.esi + 0x88Cu, c.edi);  // 007A9D45 mov [esi+0x88C], edi
    c.edx = R32(0x922EC0u);  // 007A9D4B mov edx, [0x00922EC0]
    W32(c.esi + 0x890u, c.edx);  // 007A9D51 mov [esi+0x890], edx
    W32(c.esi + 0x894u, c.edi);  // 007A9D57 mov [esi+0x894], edi
    W32(c.esi + 0x898u, c.edi);  // 007A9D5D mov [esi+0x898], edi
    c.eax = c.esp + 0xBu;  // 007A9D63 lea eax, [esp+0x0B]
    W32(c.esi + 0x89Cu, c.edi);  // 007A9D67 mov [esi+0x89C], edi
    Push(c, c.eax);  // 007A9D6D push eax
    c.ecx = c.esp + 0xFu;  // 007A9D6E lea ecx, [esp+0x0F]
    W32(c.esi + 0x8A0u, c.edi);  // 007A9D72 mov [esi+0x8A0], edi
    Push(c, c.ecx);  // 007A9D78 push ecx
    W32(c.esi + 0x8A4u, c.edi);  // 007A9D79 mov [esi+0x8A4], edi
    c.ecx = c.esi + 0x8ACu;  // 007A9D7F lea ecx, [esi+0x8AC]
    W32(c.esp + 0x20u, c.edi);  // 007A9D85 mov [esp+0x20], edi
    W32(c.esi + 0x8A8u, c.edi);  // 007A9D89 mov [esi+0x8A8], edi
    CallAt(c, 0x0045F8B0, 0x007A9D94);  // 007A9D8F call 0x0045F8B0
    W32(c.esi + 0x8D4u, c.edi);  // 007A9D94 mov [esi+0x8D4], edi
    c.edx = R32(0x922EC0u);  // 007A9D9A mov edx, [0x00922EC0]
    W32(c.esi + 0x8D8u, c.edx);  // 007A9DA0 mov [esi+0x8D8], edx
    W32(c.esi + 0x8DCu, c.edi);  // 007A9DA6 mov [esi+0x8DC], edi
    c.eax = R32(0x922EC0u);  // 007A9DAC mov eax, [0x00922EC0]
    W32(c.esi + 0x8E0u, c.eax);  // 007A9DB1 mov [esi+0x8E0], eax
    W32(c.esi + 0x8E4u, c.edi);  // 007A9DB7 mov [esi+0x8E4], edi
    W32(c.esi + 0x8E8u, c.edi);  // 007A9DBD mov [esi+0x8E8], edi
    W32(c.esi + 0x8ECu, c.edi);  // 007A9DC3 mov [esi+0x8EC], edi
    W32(c.esi + 0x8F0u, c.edi);  // 007A9DC9 mov [esi+0x8F0], edi
    W32(c.esi + 0x8F4u, c.edi);  // 007A9DCF mov [esi+0x8F4], edi
    W32(c.esi + 0x8F8u, c.edi);  // 007A9DD5 mov [esi+0x8F8], edi
    W32(c.esi + 0x8FCu, c.edi);  // 007A9DDB mov [esi+0x8FC], edi
    W32(c.esi + 0x900u, c.edi);  // 007A9DE1 mov [esi+0x900], edi
    W32(c.esi + 0x904u, c.edi);  // 007A9DE7 mov [esi+0x904], edi
    c.ecx = R32(0x922EC0u);  // 007A9DED mov ecx, [0x00922EC0]
    W32(c.esi + 0x908u, c.ecx);  // 007A9DF3 mov [esi+0x908], ecx
    W32(c.esi + 0x90Cu, c.edi);  // 007A9DF9 mov [esi+0x90C], edi
    c.edx = R32(0x922EC0u);  // 007A9DFF mov edx, [0x00922EC0]
    W32(c.esi + 0x910u, c.edx);  // 007A9E05 mov [esi+0x910], edx
    W32(c.esi + 0x914u, c.edi);  // 007A9E0B mov [esi+0x914], edi
    W32(c.esi + 0x918u, c.edi);  // 007A9E11 mov [esi+0x918], edi
    W32(c.esi + 0x91Cu, c.edi);  // 007A9E17 mov [esi+0x91C], edi
    W32(c.esi + 0x920u, c.edi);  // 007A9E1D mov [esi+0x920], edi
    W32(c.esi + 0x924u, c.edi);  // 007A9E23 mov [esi+0x924], edi
    W32(c.esi + 0x928u, c.edi);  // 007A9E29 mov [esi+0x928], edi
    W32(c.esi + 0x92Cu, c.edi);  // 007A9E2F mov [esi+0x92C], edi
    W32(c.esi + 0x930u, c.edi);  // 007A9E35 mov [esi+0x930], edi
    c.eax = R32(0x922EC0u);  // 007A9E3B mov eax, [0x00922EC0]
    W32(c.esi + 0x934u, c.eax);  // 007A9E40 mov [esi+0x934], eax
    c.ecx = R32(0x922EC0u);  // 007A9E46 mov ecx, [0x00922EC0]
    W32(c.esi + 0x938u, c.ecx);  // 007A9E4C mov [esi+0x938], ecx
    W32(c.esi + 0x93Cu, c.edi);  // 007A9E52 mov [esi+0x93C], edi
    W32(c.esi + 0x940u, c.edi);  // 007A9E58 mov [esi+0x940], edi
    c.edx = R32(0x922EC0u);  // 007A9E5E mov edx, [0x00922EC0]
    c.ecx = R32(c.esp + 0x10u);  // 007A9E64 mov ecx, [esp+0x10]
    W32(c.esi + 0x944u, c.edx);  // 007A9E68 mov [esi+0x944], edx
    W32(c.esi + 0x948u, c.edi);  // 007A9E6E mov [esi+0x948], edi
    c.edi = Pop(c);  // 007A9E74 pop edi
    c.eax = c.esi;  // 007A9E75 mov eax, esi
    c.esi = Pop(c);  // 007A9E77 pop esi
    W32(c.fs_base, c.ecx);  // 007A9E78 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007A9E7F add esp, 0x14
    return Ret(c);  // 007A9E82 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0078F920) { decomp::BroLvl_drageeth_PtrArrayRemove(ctx); }
DECOMP_FUNC(0078F940) { decomp::BroLvl_drageeth_NotifyObjective15aComplete(ctx); }
DECOMP_FUNC(00790C60) { decomp::BroLvl_drageeth_KellyMoveInDialog(ctx); }
DECOMP_FUNC(00790F40) { decomp::BroLvl_drageeth_SmithKeepMovingDialog(ctx); }
DECOMP_FUNC(00791030) { decomp::BroLvl_drageeth_KellyCouldUseADialog(ctx); }
DECOMP_FUNC(00791220) { decomp::BroLvl_drageeth_LightSnowFx(ctx); }
DECOMP_FUNC(00791320) { decomp::BroScr_TraceGroundPos_DRAGEETH(ctx); }
DECOMP_FUNC(007920D0) { decomp::BroLvl_drageeth_SetSightFlagsIfAlive(ctx); }
DECOMP_FUNC(007921B0) { decomp::BroLvl_drageeth_SetSightFlagsIfAliveB(ctx); }
DECOMP_FUNC(007924A0) { decomp::LevelScript_dragons_teeth_AnimHandles_dragons_teeth_building(ctx); }
DECOMP_FUNC(007925F0) { decomp::LevelScript_dragons_teeth_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(007926A0) { decomp::LevelScript_dragons_teeth_AnimHandle_Lookup(ctx); }
DECOMP_FUNC(00792A10) { decomp::BroLvl_drageeth_KickMetalDoor(ctx); }
DECOMP_FUNC(007940D0) { decomp::BroLvl_drageeth_StartLoopingFxThreads(ctx); }
DECOMP_FUNC(00794CA0) { decomp::BroLvl_drageeth_SpawnOriginSound(ctx); }
DECOMP_FUNC(00794E20) { decomp::BroLvl_drageeth_NoteworthyThreads(ctx); }
DECOMP_FUNC(00794FE0) { decomp::BroLvl_drageeth_PushAndSetGoalEntity(ctx); }
DECOMP_FUNC(00795580) { decomp::BroLvl_drageeth_Ev16EnemiesLoop(ctx); }
DECOMP_FUNC(00795770) { decomp::BroLvl_drageeth_NotifyObjective17Complete(ctx); }
DECOMP_FUNC(007958D0) { decomp::BroLvl_drageeth_Pillbox2DoorTrigOff(ctx); }
DECOMP_FUNC(00796410) { decomp::Bro_dragons_teeth_15__Zone5_VisControl(ctx); }
DECOMP_FUNC(00796640) { decomp::Bro_dragons_teeth_16__BunkerCeilingDust(ctx); }
DECOMP_FUNC(00796AE0) { decomp::BroLvl_drageeth_AlliesLoop(ctx); }
DECOMP_FUNC(007973E0) { decomp::BroLvl_drageeth_FinalIgcTrigOn(ctx); }
DECOMP_FUNC(00797420) { decomp::BroLvl_drageeth_SpawnOriginThread(ctx); }
DECOMP_FUNC(007979A0) { decomp::BroLvl_drageeth_SetGoalNodeThread(ctx); }
DECOMP_FUNC(0079B570) { decomp::BroLvl_drageeth_GotThemAllDialog(ctx); }
DECOMP_FUNC(0079C510) { decomp::Bro_dragons_teeth__Check_Bunker_EnemiesAlive(ctx); }
DECOMP_FUNC(0079C6A0) { decomp::BroLvl_drageeth_NotifyFF80193E(ctx); }
DECOMP_FUNC(0079CA10) { decomp::Bro_dragons_teeth_17__Start_RBRedshirts(ctx); }
DECOMP_FUNC(0079CC40) { decomp::Bro_dragons_teeth_17__RB1_MortarAttackEnd(ctx); }
DECOMP_FUNC(0079CCE0) { decomp::Bro_dragons_teeth_17__RB2_MortarAttackEnd(ctx); }
DECOMP_FUNC(0079EB20) { decomp::BroLvl_drageeth_DeleteEvent18V2BombTrigger1(ctx); }
DECOMP_FUNC(0079EC20) { decomp::BroLvl_drageeth_DeleteEvent18V2BombTrigger2(ctx); }
DECOMP_FUNC(0079F4C0) { decomp::BroLvl_drageeth_RegisterArtillerySnowA(ctx); }
DECOMP_FUNC(0079F6B0) { decomp::BroLvl_drageeth_RegisterArtillerySnowB(ctx); }
DECOMP_FUNC(0079F8E0) { decomp::BroLvl_drageeth_RegisterArtillerySnowC(ctx); }
DECOMP_FUNC(007A3D10) { decomp::BroLvl_dragons_teeth_P47BridgeFlak(ctx); }
DECOMP_FUNC(007A50F0) { decomp::BroLvl_dragons_teeth_SetupDrones(ctx); }
DECOMP_FUNC(007A6D80) { decomp::BroLvl_dragons_teeth_HandleSkipto(ctx); }
DECOMP_FUNC(007A89A0) { decomp::LevelScript_dragons_teeth_Main(ctx); }
DECOMP_FUNC(007A9C90) { decomp::BroLvl_drageeth_Level_Ctor(ctx); }
