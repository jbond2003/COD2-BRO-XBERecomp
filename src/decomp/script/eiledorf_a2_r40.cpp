// script / EILEDORF mission section, agent 2 round 40: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// Bro_eilendorf__last_bunker_exit (0073F890): calls Scr_HashName ("eilendorf::last_bunker_exit"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("nb_left"), the script interface's GScr_SetModel ("vehicles/german/nebelwerfer/nebelwerfer_d1"), the script interface's GScr_GetEntArray ("nb_left_bomb"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("nb_center"), the script interface's GScr_SetModel ("vehicles/german/nebelwerfer/nebelwerfer_d1"), the script interface's GScr_GetEntArray ("nb_center_bomb"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("nb_right"), the script interface's GScr_SetModel ("vehicles/german/nebelwerfer/nebelwerfer_d1"), the script interface's GScr_GetEntArray ("nb_right_bomb"), the script interface's GScr_Delete, Scr_Wait, Scr_HashName ("eilendorf::last_bunker_exit"), the script interface's GScr_SetEntVar (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0xCFC6D8B4, 0x3F800000); sets to 1 the byte +0x8D1 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void Bro_eilendorf__last_bunker_exit(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0073F890 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0073F896 push 0xFFFFFFFF
    Push(c, 0x365732u);  // 0073F898 push 0x365732
    Push(c, c.eax);  // 0073F89D push eax
    W32(c.fs_base, c.esp);  // 0073F89E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073F8A5 sub esp, 0x08
    Push(c, c.ebp);  // 0073F8A8 push ebp
    Push(c, c.esi);  // 0073F8A9 push esi
    Push(c, c.edi);  // 0073F8AA push edi
    c.eax = c.esp + 0xCu;  // 0073F8AB lea eax, [esp+0x0C]
    Push(c, 0x81E3FCu);  // 0073F8AF push 0x81E3FC
    Push(c, c.eax);  // 0073F8B4 push eax
    CallAt(c, 0x0011D890, 0x0073F8BA);  // 0073F8B5 call 0x0011D890
    c.eax = R32(c.eax);  // 0073F8BA mov eax, [eax]
    c.ebp = R32(c.esp + 0x2Cu);  // 0073F8BC mov ebp, [esp+0x2C]
    Push(c, c.eax);  // 0073F8C0 push eax
    Push(c, 0xE2A210CFu);  // 0073F8C1 push 0xE2A210CF
    Push(c, c.ebp);  // 0073F8C6 push ebp
    CallAt(c, R32(0x9221C0u), 0x0073F8CD);  // 0073F8C7 call [0x009221C0]
    c.ecx = R32(0x922030u);  // 0073F8CD mov ecx, [0x00922030]
    W8(c.ecx + 0x8D1u, uint8_t(0x1u));  // 0073F8D3 mov byte ptr [ecx+0x8D1], 0x01
    c.eax = R32(0x922030u);  // 0073F8DA mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0073F8DF add esp, 0x14
    if (c.eax != 0) {  // 0073F8E4 jz 0x0073F8EB
        c.eax = c.eax + 0x4u;  // 0073F8E6 add eax, 0x04
        goto loc_0073F8ED;  // 0073F8E9 jmp 0x0073F8ED
    }
    c.eax = 0u;  // 0073F8EB xor eax, eax
loc_0073F8ED:
    c.eax = R32(c.eax);  // 0073F8ED mov eax, [eax]
    Push(c, 0xCFC6D8B4u);  // 0073F8EF push 0xCFC6D8B4
    Push(c, c.eax);  // 0073F8F4 push eax
    CallAt(c, R32(0x9221A4u), 0x0073F8FB);  // 0073F8F5 call [0x009221A4]
    c.edx = R32(0x922030u);  // 0073F8FB mov edx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x968u)));  // 0073F901 mov al, byte ptr [edx+0x968]
    c.esp = c.esp + 0x8u;  // 0073F907 add esp, 0x08
    c.esi = c.esi | 0xFFFFFFFFu;  // 0073F90A or esi, 0xFFFFFFFF
    if ((c.eax & 0xFF) != 0) {  // 0073F90F jz 0x0073F9CA
        Push(c, 0x81E3F4u);  // 0073F915 push 0x81E3F4
        c.ecx = c.esp + 0x10u;  // 0073F91A lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0073F923);  // 0073F91E call 0x0011EB50
        Push(c, 0x0u);  // 0073F923 push 0x00
        Push(c, 0x0u);  // 0073F925 push 0x00
        Push(c, 0x0u);  // 0073F927 push 0x00
        c.eax = c.esp + 0x18u;  // 0073F929 lea eax, [esp+0x18]
        Push(c, 0xD786B4Cu);  // 0073F92D push 0xD786B4C
        Push(c, c.eax);  // 0073F932 push eax
        W32(c.esp + 0x30u, 0x0u);  // 0073F933 mov dword ptr [esp+0x30], 0x00
        CallAt(c, R32(0x9221C4u), 0x0073F941);  // 0073F93B call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0073F941 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0073F944 lea ecx, [esp+0x0C]
        c.edi = c.eax;  // 0073F948 mov edi, eax
        W32(c.esp + 0x1Cu, c.esi);  // 0073F94A mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0073F953);  // 0073F94E call 0x0011D640
        Push(c, 0x81E3C8u);  // 0073F953 push 0x81E3C8
        c.ecx = c.esp + 0x10u;  // 0073F958 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0073F961);  // 0073F95C call 0x0011EB50
        Push(c, 0x0u);  // 0073F961 push 0x00
        c.ecx = c.esp + 0x10u;  // 0073F963 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0073F967 push ecx
        Push(c, c.edi);  // 0073F968 push edi
        W32(c.esp + 0x28u, 0x1u);  // 0073F969 mov dword ptr [esp+0x28], 0x01
        CallAt(c, R32(0x922548u), 0x0073F977);  // 0073F971 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 0073F977 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0073F97A lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0073F97E mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0073F987);  // 0073F982 call 0x0011D640
        Push(c, 0x81E3B8u);  // 0073F987 push 0x81E3B8
        c.ecx = c.esp + 0x10u;  // 0073F98C lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0073F995);  // 0073F990 call 0x0011EB50
        Push(c, 0x1u);  // 0073F995 push 0x01
        Push(c, 0x0u);  // 0073F997 push 0x00
        Push(c, 0x0u);  // 0073F999 push 0x00
        c.edx = c.esp + 0x18u;  // 0073F99B lea edx, [esp+0x18]
        Push(c, 0xD786B4Cu);  // 0073F99F push 0xD786B4C
        Push(c, c.edx);  // 0073F9A4 push edx
        W32(c.esp + 0x30u, 0x2u);  // 0073F9A5 mov dword ptr [esp+0x30], 0x02
        CallAt(c, R32(0x9221C4u), 0x0073F9B3);  // 0073F9AD call [0x009221C4]
        Push(c, c.eax);  // 0073F9B3 push eax
        CallAt(c, R32(0x922540u), 0x0073F9BA);  // 0073F9B4 call [0x00922540]
        c.esp = c.esp + 0x18u;  // 0073F9BA add esp, 0x18
        c.ecx = c.esp + 0xCu;  // 0073F9BD lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0073F9C1 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0073F9CA);  // 0073F9C5 call 0x0011D640
    }
    c.eax = R32(0x922030u);  // 0073F9CA mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x88Du)));  // 0073F9CF mov cl, byte ptr [eax+0x88D]
    if ((c.ecx & 0xFF) != 0) {  // 0073F9D7 jz 0x0073FA92
        Push(c, 0x81E3ACu);  // 0073F9DD push 0x81E3AC
        c.ecx = c.esp + 0x10u;  // 0073F9E2 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0073F9EB);  // 0073F9E6 call 0x0011EB50
        Push(c, 0x0u);  // 0073F9EB push 0x00
        Push(c, 0x0u);  // 0073F9ED push 0x00
        Push(c, 0x0u);  // 0073F9EF push 0x00
        c.ecx = c.esp + 0x18u;  // 0073F9F1 lea ecx, [esp+0x18]
        Push(c, 0xD786B4Cu);  // 0073F9F5 push 0xD786B4C
        Push(c, c.ecx);  // 0073F9FA push ecx
        W32(c.esp + 0x30u, 0x3u);  // 0073F9FB mov dword ptr [esp+0x30], 0x03
        CallAt(c, R32(0x9221C4u), 0x0073FA09);  // 0073FA03 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0073FA09 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0073FA0C lea ecx, [esp+0x0C]
        c.edi = c.eax;  // 0073FA10 mov edi, eax
        W32(c.esp + 0x1Cu, c.esi);  // 0073FA12 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0073FA1B);  // 0073FA16 call 0x0011D640
        Push(c, 0x81E3C8u);  // 0073FA1B push 0x81E3C8
        c.ecx = c.esp + 0x10u;  // 0073FA20 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0073FA29);  // 0073FA24 call 0x0011EB50
        Push(c, 0x0u);  // 0073FA29 push 0x00
        c.edx = c.esp + 0x10u;  // 0073FA2B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0073FA2F push edx
        Push(c, c.edi);  // 0073FA30 push edi
        W32(c.esp + 0x28u, 0x4u);  // 0073FA31 mov dword ptr [esp+0x28], 0x04
        CallAt(c, R32(0x922548u), 0x0073FA3F);  // 0073FA39 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 0073FA3F add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0073FA42 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0073FA46 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0073FA4F);  // 0073FA4A call 0x0011D640
        Push(c, 0x81E39Cu);  // 0073FA4F push 0x81E39C
        c.ecx = c.esp + 0x10u;  // 0073FA54 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0073FA5D);  // 0073FA58 call 0x0011EB50
        Push(c, 0x1u);  // 0073FA5D push 0x01
        Push(c, 0x0u);  // 0073FA5F push 0x00
        Push(c, 0x0u);  // 0073FA61 push 0x00
        c.eax = c.esp + 0x18u;  // 0073FA63 lea eax, [esp+0x18]
        Push(c, 0xD786B4Cu);  // 0073FA67 push 0xD786B4C
        Push(c, c.eax);  // 0073FA6C push eax
        W32(c.esp + 0x30u, 0x5u);  // 0073FA6D mov dword ptr [esp+0x30], 0x05
        CallAt(c, R32(0x9221C4u), 0x0073FA7B);  // 0073FA75 call [0x009221C4]
        Push(c, c.eax);  // 0073FA7B push eax
        CallAt(c, R32(0x922540u), 0x0073FA82);  // 0073FA7C call [0x00922540]
        c.esp = c.esp + 0x18u;  // 0073FA82 add esp, 0x18
        c.ecx = c.esp + 0xCu;  // 0073FA85 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0073FA89 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0073FA92);  // 0073FA8D call 0x0011D640
    }
    c.ecx = R32(0x922030u);  // 0073FA92 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x994u)));  // 0073FA98 mov al, byte ptr [ecx+0x994]
    if ((c.eax & 0xFF) != 0) {  // 0073FAA0 jz 0x0073FB5B
        Push(c, 0x81E390u);  // 0073FAA6 push 0x81E390
        c.ecx = c.esp + 0x10u;  // 0073FAAB lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0073FAB4);  // 0073FAAF call 0x0011EB50
        Push(c, 0x0u);  // 0073FAB4 push 0x00
        Push(c, 0x0u);  // 0073FAB6 push 0x00
        Push(c, 0x0u);  // 0073FAB8 push 0x00
        c.edx = c.esp + 0x18u;  // 0073FABA lea edx, [esp+0x18]
        Push(c, 0xD786B4Cu);  // 0073FABE push 0xD786B4C
        Push(c, c.edx);  // 0073FAC3 push edx
        W32(c.esp + 0x30u, 0x6u);  // 0073FAC4 mov dword ptr [esp+0x30], 0x06
        CallAt(c, R32(0x9221C4u), 0x0073FAD2);  // 0073FACC call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0073FAD2 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0073FAD5 lea ecx, [esp+0x0C]
        c.edi = c.eax;  // 0073FAD9 mov edi, eax
        W32(c.esp + 0x1Cu, c.esi);  // 0073FADB mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0073FAE4);  // 0073FADF call 0x0011D640
        Push(c, 0x81E3C8u);  // 0073FAE4 push 0x81E3C8
        c.ecx = c.esp + 0x10u;  // 0073FAE9 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0073FAF2);  // 0073FAED call 0x0011EB50
        Push(c, 0x0u);  // 0073FAF2 push 0x00
        c.eax = c.esp + 0x10u;  // 0073FAF4 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0073FAF8 push eax
        Push(c, c.edi);  // 0073FAF9 push edi
        W32(c.esp + 0x28u, 0x7u);  // 0073FAFA mov dword ptr [esp+0x28], 0x07
        CallAt(c, R32(0x922548u), 0x0073FB08);  // 0073FB02 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 0073FB08 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0073FB0B lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0073FB0F mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0073FB18);  // 0073FB13 call 0x0011D640
        Push(c, 0x81E380u);  // 0073FB18 push 0x81E380
        c.ecx = c.esp + 0x10u;  // 0073FB1D lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0073FB26);  // 0073FB21 call 0x0011EB50
        Push(c, 0x1u);  // 0073FB26 push 0x01
        Push(c, 0x0u);  // 0073FB28 push 0x00
        Push(c, 0x0u);  // 0073FB2A push 0x00
        c.ecx = c.esp + 0x18u;  // 0073FB2C lea ecx, [esp+0x18]
        Push(c, 0xD786B4Cu);  // 0073FB30 push 0xD786B4C
        Push(c, c.ecx);  // 0073FB35 push ecx
        W32(c.esp + 0x30u, 0x8u);  // 0073FB36 mov dword ptr [esp+0x30], 0x08
        CallAt(c, R32(0x9221C4u), 0x0073FB44);  // 0073FB3E call [0x009221C4]
        Push(c, c.eax);  // 0073FB44 push eax
        CallAt(c, R32(0x922540u), 0x0073FB4B);  // 0073FB45 call [0x00922540]
        c.esp = c.esp + 0x18u;  // 0073FB4B add esp, 0x18
        c.ecx = c.esp + 0xCu;  // 0073FB4E lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0073FB52 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0073FB5B);  // 0073FB56 call 0x0011D640
    }
    Push(c, 0x3F800000u);  // 0073FB5B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0073FB65);  // 0073FB60 call 0x0011E4F0
    c.edx = c.esp + 0x14u;  // 0073FB65 lea edx, [esp+0x14]
    Push(c, 0x81E3FCu);  // 0073FB69 push 0x81E3FC
    Push(c, c.edx);  // 0073FB6E push edx
    CallAt(c, 0x0011D890, 0x0073FB74);  // 0073FB6F call 0x0011D890
    c.eax = R32(c.eax);  // 0073FB74 mov eax, [eax]
    Push(c, c.eax);  // 0073FB76 push eax
    Push(c, 0xE2A210CFu);  // 0073FB77 push 0xE2A210CF
    Push(c, c.ebp);  // 0073FB7C push ebp
    CallAt(c, R32(0x9221BCu), 0x0073FB83);  // 0073FB7D call [0x009221BC]
    c.ecx = R32(c.esp + 0x2Cu);  // 0073FB83 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0073FB87 add esp, 0x18
    c.edi = Pop(c);  // 0073FB8A pop edi
    c.esi = Pop(c);  // 0073FB8B pop esi
    c.ebp = Pop(c);  // 0073FB8C pop ebp
    W32(c.fs_base, c.ecx);  // 0073FB8D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0073FB94 add esp, 0x14
    return Ret(c);  // 0073FB97 ret
}

// BroLvl_eilendorf_SetupSquad (007432E0): calls the script interface's GScr_GetEntArray ("smith"), the script interface's GScr_GetEntArray ("kelly"), the script interface's ScrActor_SetString_ec ("Cpl. Smith"), the script interface's ScrEnt_SetAnimname ("smith"), the script interface's ScrActor_SetString_ec ("Sgt. Kelly"), the script interface's ScrEnt_SetAnimname ("kelly"), Scr_Wait, the script interface's ScrSentient_SetInt_28, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetInt_7b0, the script interface's ScrActor_SetInt_7b4, the script interface's ScrSentient_SetInt_28, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetInt_7b0, the script interface's ScrActor_SetInt_7b4, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_eilendorf_SetupSquad(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007432E0 push 0xFFFFFFFF
    Push(c, 0x365CA2u);  // 007432E2 push 0x365CA2
    c.eax = R32(c.fs_base);  // 007432E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007432ED push eax
    W32(c.fs_base, c.esp);  // 007432EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007432F5 sub esp, 0x08
    Push(c, c.esi);  // 007432F8 push esi
    Push(c, c.edi);  // 007432F9 push edi
    Push(c, 0x816A7Cu);  // 007432FA push 0x816A7C
    c.ecx = c.esp + 0xCu;  // 007432FF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00743308);  // 00743303 call 0x0011EB50
    Push(c, 0x0u);  // 00743308 push 0x00
    Push(c, 0x0u);  // 0074330A push 0x00
    Push(c, 0x0u);  // 0074330C push 0x00
    c.eax = c.esp + 0x14u;  // 0074330E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00743312 push 0xD786B4C
    Push(c, c.eax);  // 00743317 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00743318 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00743326);  // 00743320 call [0x009221C4]
    c.ecx = R32(0x922030u);  // 00743326 mov ecx, [0x00922030]
    W32(c.ecx + 0x908u, c.eax);  // 0074332C mov [ecx+0x908], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 00743332 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00743335 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00743338 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 0074333C mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00743345);  // 00743340 call 0x0011D640
    Push(c, 0x7F6024u);  // 00743345 push 0x7F6024
    c.ecx = c.esp + 0xCu;  // 0074334A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00743353);  // 0074334E call 0x0011EB50
    Push(c, 0x0u);  // 00743353 push 0x00
    Push(c, 0x0u);  // 00743355 push 0x00
    Push(c, 0x0u);  // 00743357 push 0x00
    c.edx = c.esp + 0x14u;  // 00743359 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0074335D push 0xD786B4C
    Push(c, c.edx);  // 00743362 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00743363 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00743371);  // 0074336B call [0x009221C4]
    c.ecx = R32(0x922030u);  // 00743371 mov ecx, [0x00922030]
    W32(c.ecx + 0x848u, c.eax);  // 00743377 mov [ecx+0x848], eax
    c.esp = c.esp + 0x14u;  // 0074337D add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00743380 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 00743384 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0074338D);  // 00743388 call 0x0011D640
    Push(c, 0x81EAC0u);  // 0074338D push 0x81EAC0
    c.ecx = c.esp + 0xCu;  // 00743392 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074339B);  // 00743396 call 0x0011EB50
    c.edi = R32(0x922030u);  // 0074339B mov edi, [0x00922030]
    Push(c, c.ecx);  // 007433A1 push ecx
    c.edx = c.esp + 0xCu;  // 007433A2 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 007433A6 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007433A8 mov [esp+0x10], esp
    Push(c, c.edx);  // 007433AC push edx
    W32(c.esp + 0x20u, 0x2u);  // 007433AD mov dword ptr [esp+0x20], 0x02
    c.edi = c.edi + 0x908u;  // 007433B5 add edi, 0x908
    CallAt(c, 0x0011D5E0, 0x007433C0);  // 007433BB call 0x0011D5E0
    c.eax = R32(c.edi);  // 007433C0 mov eax, [edi]
    Push(c, c.eax);  // 007433C2 push eax
    CallAt(c, R32(0x922D2Cu), 0x007433C9);  // 007433C3 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 007433C9 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007433CC lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 007433D0 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x007433D9);  // 007433D4 call 0x0011D640
    Push(c, 0x816A7Cu);  // 007433D9 push 0x816A7C
    c.ecx = c.esp + 0xCu;  // 007433DE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007433E7);  // 007433E2 call 0x0011EB50
    c.edi = R32(0x922030u);  // 007433E7 mov edi, [0x00922030]
    Push(c, c.ecx);  // 007433ED push ecx
    c.edx = c.esp + 0xCu;  // 007433EE lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 007433F2 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007433F4 mov [esp+0x10], esp
    Push(c, c.edx);  // 007433F8 push edx
    W32(c.esp + 0x20u, 0x3u);  // 007433F9 mov dword ptr [esp+0x20], 0x03
    c.edi = c.edi + 0x908u;  // 00743401 add edi, 0x908
    CallAt(c, 0x0011D5E0, 0x0074340C);  // 00743407 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0074340C mov eax, [edi]
    Push(c, c.eax);  // 0074340E push eax
    CallAt(c, R32(0x922C44u), 0x00743415);  // 0074340F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00743415 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00743418 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 0074341C mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00743425);  // 00743420 call 0x0011D640
    Push(c, 0x81EAB4u);  // 00743425 push 0x81EAB4
    c.ecx = c.esp + 0xCu;  // 0074342A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00743433);  // 0074342E call 0x0011EB50
    c.edi = R32(0x922030u);  // 00743433 mov edi, [0x00922030]
    Push(c, c.ecx);  // 00743439 push ecx
    c.edx = c.esp + 0xCu;  // 0074343A lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0074343E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00743440 mov [esp+0x10], esp
    Push(c, c.edx);  // 00743444 push edx
    W32(c.esp + 0x20u, 0x4u);  // 00743445 mov dword ptr [esp+0x20], 0x04
    c.edi = c.edi + 0x848u;  // 0074344D add edi, 0x848
    CallAt(c, 0x0011D5E0, 0x00743458);  // 00743453 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00743458 mov eax, [edi]
    Push(c, c.eax);  // 0074345A push eax
    CallAt(c, R32(0x922D2Cu), 0x00743461);  // 0074345B call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00743461 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00743464 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 00743468 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00743471);  // 0074346C call 0x0011D640
    Push(c, 0x7F6024u);  // 00743471 push 0x7F6024
    c.ecx = c.esp + 0xCu;  // 00743476 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074347F);  // 0074347A call 0x0011EB50
    c.edi = R32(0x922030u);  // 0074347F mov edi, [0x00922030]
    Push(c, c.ecx);  // 00743485 push ecx
    c.edx = c.esp + 0xCu;  // 00743486 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0074348A mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0074348C mov [esp+0x10], esp
    Push(c, c.edx);  // 00743490 push edx
    W32(c.esp + 0x20u, 0x5u);  // 00743491 mov dword ptr [esp+0x20], 0x05
    c.edi = c.edi + 0x848u;  // 00743499 add edi, 0x848
    CallAt(c, 0x0011D5E0, 0x007434A4);  // 0074349F call 0x0011D5E0
    c.eax = R32(c.edi);  // 007434A4 mov eax, [edi]
    Push(c, c.eax);  // 007434A6 push eax
    CallAt(c, R32(0x922C44u), 0x007434AD);  // 007434A7 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007434AD add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007434B0 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 007434B4 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x007434BD);  // 007434B8 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 007434BD push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x007434C7);  // 007434C2 call 0x0011E4F0
    c.ecx = R32(0x922030u);  // 007434C7 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 007434CD mov edx, [ecx+0x908]
    Push(c, 0xFFFFFF38u);  // 007434D3 push 0xFFFFFF38
    Push(c, c.edx);  // 007434D8 push edx
    CallAt(c, R32(0x922DD4u), 0x007434DF);  // 007434D9 call [0x00922DD4]
    c.eax = R32(0x922030u);  // 007434DF mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x908u);  // 007434E4 mov ecx, [eax+0x908]
    Push(c, 0x43000000u);  // 007434EA push 0x43000000
    Push(c, c.ecx);  // 007434EF push ecx
    CallAt(c, R32(0x922DF4u), 0x007434F6);  // 007434F0 call [0x00922DF4]
    c.edx = R32(0x922030u);  // 007434F6 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 007434FC mov eax, [edx+0x908]
    Push(c, 0xFFFFFFFBu);  // 00743502 push 0xFFFFFFFB
    Push(c, c.eax);  // 00743504 push eax
    CallAt(c, R32(0x922CA4u), 0x0074350B);  // 00743505 call [0x00922CA4]
    c.ecx = R32(0x922030u);  // 0074350B mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 00743511 mov edx, [ecx+0x908]
    Push(c, c.esi);  // 00743517 push esi
    Push(c, c.edx);  // 00743518 push edx
    CallAt(c, R32(0x922CACu), 0x0074351F);  // 00743519 call [0x00922CAC]
    c.eax = R32(0x922030u);  // 0074351F mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x848u);  // 00743524 mov ecx, [eax+0x848]
    Push(c, 0xFFFFFF38u);  // 0074352A push 0xFFFFFF38
    Push(c, c.ecx);  // 0074352F push ecx
    CallAt(c, R32(0x922DD4u), 0x00743536);  // 00743530 call [0x00922DD4]
    c.edx = R32(0x922030u);  // 00743536 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0074353C mov eax, [edx+0x848]
    Push(c, 0x43000000u);  // 00743542 push 0x43000000
    Push(c, c.eax);  // 00743547 push eax
    CallAt(c, R32(0x922DF4u), 0x0074354E);  // 00743548 call [0x00922DF4]
    c.ecx = R32(0x922030u);  // 0074354E mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x848u);  // 00743554 mov edx, [ecx+0x848]
    Push(c, 0xFFFFFFFBu);  // 0074355A push 0xFFFFFFFB
    Push(c, c.edx);  // 0074355C push edx
    CallAt(c, R32(0x922CA4u), 0x00743563);  // 0074355D call [0x00922CA4]
    c.eax = R32(0x922030u);  // 00743563 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x848u);  // 00743568 mov ecx, [eax+0x848]
    Push(c, c.esi);  // 0074356E push esi
    Push(c, c.ecx);  // 0074356F push ecx
    CallAt(c, R32(0x922CACu), 0x00743576);  // 00743570 call [0x00922CAC]
    c.esp = c.esp + 0x44u;  // 00743576 add esp, 0x44
    c.edx = R32(0x922030u);  // 00743579 mov edx, [0x00922030]
    c.esi = R32(c.edx + 0x908u);  // 0074357F mov esi, [edx+0x908]
    Push(c, 0xCu);  // 00743585 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074358D);  // 00743587 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074358D add esp, 0x04
    ua = c.eax;
    c.edi = 0x1A95A0u;  // 00743592 mov edi, 0x1A95A0
    if (ua != 0) {  // 00743597 jz 0x007435A7
        W32(c.eax, 0x7F5BA0u);  // 00743599 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0074359F mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 007435A2 mov [eax+0x08], esi
        goto loc_007435A9;  // 007435A5 jmp 0x007435A9
    }
    c.eax = 0u;  // 007435A7 xor eax, eax
loc_007435A9:
    Push(c, 0x0u);  // 007435A9 push 0x00
    Push(c, c.eax);  // 007435AB push eax
    Push(c, c.esi);  // 007435AC push esi
    Push(c, 0x0u);  // 007435AD push 0x00
    Push(c, 0x0u);  // 007435AF push 0x00
    Push(c, 0x0u);  // 007435B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007435B9);  // 007435B3 call [0x0092216C]
    c.eax = R32(0x922030u);  // 007435B9 mov eax, [0x00922030]
    c.esi = R32(c.eax + 0x848u);  // 007435BE mov esi, [eax+0x848]
    Push(c, 0xCu);  // 007435C4 push 0x0C
    CallAt(c, R32(0x922928u), 0x007435CC);  // 007435C6 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007435CC add esp, 0x1C
    if (c.eax != 0) {  // 007435D1 jz 0x007435E1
        W32(c.eax, 0x7F5BA0u);  // 007435D3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 007435D9 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 007435DC mov [eax+0x08], esi
        goto loc_007435E3;  // 007435DF jmp 0x007435E3
    }
    c.eax = 0u;  // 007435E1 xor eax, eax
loc_007435E3:
    Push(c, 0x0u);  // 007435E3 push 0x00
    Push(c, c.eax);  // 007435E5 push eax
    Push(c, c.esi);  // 007435E6 push esi
    Push(c, 0x0u);  // 007435E7 push 0x00
    Push(c, 0x0u);  // 007435E9 push 0x00
    Push(c, 0x0u);  // 007435EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x007435F3);  // 007435ED call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 007435F3 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 007435F7 add esp, 0x18
    c.edi = Pop(c);  // 007435FA pop edi
    W32(c.fs_base, c.ecx);  // 007435FB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00743602 pop esi
    c.esp = c.esp + 0x14u;  // 00743603 add esp, 0x14
    return Ret(c);  // 00743606 ret
}

// BroLvl_eilendorf_SoldierKickMetalDoor (007486A0): calls ScrCall_ScrEnt_GetAnimname, the script interface's ScrEnt_SetAnimname ("soldier"), BroLvl_eiledorf_RunWithOneEntryArray, BroLvl_eiledorf_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_7484A0, BroLvl_eiledorf_RunWithOneEntryArray_748610, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("kick"), Scr_HashName ("single_anim"), Scr_WaitTillArgs, the script interface's Scr_QueueNotify, the script interface's ScrEnt_SetAnimname, the script interface's Ent_RotateYaw, the script interface's GScr_PlaySound ("Door_Kick_Metal"), ScrWait_NotifyName ("rotatedone"), the script interface's GScr_ConnectPaths, the script interface's GScr_Delete (2 times) (notify hashes 0xFFFFFFFF, 0xA2DE892D); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_SoldierKickMetalDoor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007486A0 push 0xFFFFFFFF
    Push(c, 0x3662C6u);  // 007486A2 push 0x3662C6
    c.eax = R32(c.fs_base);  // 007486A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007486AD push eax
    W32(c.fs_base, c.esp);  // 007486AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007486B5 sub esp, 0x10
    Push(c, c.ebx);  // 007486B8 push ebx
    Push(c, c.ebp);  // 007486B9 push ebp
    Push(c, c.esi);  // 007486BA push esi
    Push(c, c.edi);  // 007486BB push edi
    c.ebx = 0u;  // 007486BC xor ebx, ebx
    Push(c, c.ebx);  // 007486BE push ebx
    c.ecx = c.esp + 0x14u;  // 007486BF lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x007486C8);  // 007486C3 call 0x0011D5D0
    LoadSS(c, 0, R32(0x81EBD8u));  // 007486C8 movss xmm0, dword ptr [0x0081EBD8]
    c.eax = c.esp + 0x14u;  // 007486D0 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007486D4 push eax
    c.ecx = c.esp + 0x34u;  // 007486D5 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, c.ebx);  // 007486D9 mov [esp+0x2C], ebx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007486DD movss [esp+0x1C], xmm0
    CallAt(c, 0x0011A170, 0x007486E8);  // 007486E3 call 0x0011A170
    Push(c, c.eax);  // 007486E8 push eax
    c.ecx = c.esp + 0x14u;  // 007486E9 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 007486ED mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D600, 0x007486F7);  // 007486F2 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 007486F7 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 007486FB mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00748704);  // 007486FF call 0x0011D640
    Push(c, 0x7FA40Cu);  // 00748704 push 0x7FA40C
    c.ecx = c.esp + 0x18u;  // 00748709 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00748712);  // 0074870D call 0x0011EB50
    Push(c, c.ecx);  // 00748712 push ecx
    c.edx = c.esp + 0x18u;  // 00748713 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00748717 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00748719 mov [esp+0x20], esp
    Push(c, c.edx);  // 0074871D push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0074871E mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D5E0, 0x00748728);  // 00748723 call 0x0011D5E0
    c.esi = R32(c.esp + 0x34u);  // 00748728 mov esi, [esp+0x34]
    Push(c, c.esi);  // 0074872C push esi
    CallAt(c, R32(0x922C44u), 0x00748733);  // 0074872D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00748733 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00748736 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0074873A mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00748743);  // 0074873E call 0x0011D640
    Push(c, c.ecx);  // 00748743 push ecx
    c.eax = c.esp;  // 00748744 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00748746 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0074874A mov [eax], esi
    CallAt(c, 0x00748580, 0x00748751);  // 0074874C call 0x00748580
    c.edi = R32(c.esp + 0x38u);  // 00748751 mov edi, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00748755 add esp, 0x04
    Push(c, c.edi);  // 00748758 push edi
    Push(c, c.ecx);  // 00748759 push ecx
    c.ecx = c.esp;  // 0074875A mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0074875C mov [esp+0x38], esp
    Push(c, 0x922E90u);  // 00748760 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0074876A);  // 00748765 call 0x0011D5E0
    c.eax = 0x787B3873u;  // 0074876A mov eax, 0x787B3873
    Push(c, c.eax);  // 0074876F push eax
    Push(c, c.ecx);  // 00748770 push ecx
    c.eax = c.esp;  // 00748771 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00748773 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00748777 mov [eax], esi
    CallAt(c, 0x007484A0, 0x0074877E);  // 00748779 call 0x007484A0
    c.esp = c.esp + 0xCu;  // 0074877E add esp, 0x0C
    c.eax = c.esp;  // 00748781 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00748783 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 00748787 mov [eax], esi
    CallAt(c, 0x00748610, 0x0074878E);  // 00748789 call 0x00748610
    Push(c, 0x14u);  // 0074878E push 0x14
    CallAt(c, R32(0x922928u), 0x00748796);  // 00748790 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00748796 add esp, 0x08
    if (c.eax != c.ebx) {  // 0074879B jz 0x007487B9
        W32(c.eax, 0x81DE18u);  // 0074879D mov dword ptr [eax], 0x81DE18
        W32(c.eax + 0x4u, 0x7483E0u);  // 007487A3 mov dword ptr [eax+0x04], 0x7483E0
        W32(c.eax + 0x8u, c.esi);  // 007487AA mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x787B3873u);  // 007487AD mov dword ptr [eax+0x0C], 0x787B3873
        W32(c.eax + 0x10u, c.edi);  // 007487B4 mov [eax+0x10], edi
        goto loc_007487BB;  // 007487B7 jmp 0x007487BB
    }
    c.eax = 0u;  // 007487B9 xor eax, eax
loc_007487BB:
    Push(c, c.ebx);  // 007487BB push ebx
    Push(c, c.eax);  // 007487BC push eax
    Push(c, c.esi);  // 007487BD push esi
    Push(c, c.ebx);  // 007487BE push ebx
    Push(c, c.ebx);  // 007487BF push ebx
    Push(c, c.ebx);  // 007487C0 push ebx
    CallAt(c, R32(0x92216Cu), 0x007487C7);  // 007487C1 call [0x0092216C]
    LoadSS(c, 0, R32(0x83ECE8u));  // 007487C7 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x14u);  // 007487CF push 0x14
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 007487D1 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922928u), 0x007487DD);  // 007487D7 call [0x00922928]
    c.ebp = R32(c.esp + 0x58u);  // 007487DD mov ebp, [esp+0x58]
    c.edi = R32(c.esp + 0x54u);  // 007487E1 mov edi, [esp+0x54]
    c.esp = c.esp + 0x1Cu;  // 007487E5 add esp, 0x1C
    if (c.eax != c.ebx) {  // 007487EA jz 0x00748808
        c.ecx = R32(c.esp + 0x30u);  // 007487EC mov ecx, [esp+0x30]
        W32(c.eax, 0x7F4A64u);  // 007487F0 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x745560u);  // 007487F6 mov dword ptr [eax+0x04], 0x745560
        W32(c.eax + 0x8u, c.edi);  // 007487FD mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 00748800 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ecx);  // 00748803 mov [eax+0x10], ecx
        goto loc_0074880A;  // 00748806 jmp 0x0074880A
    }
    c.eax = 0u;  // 00748808 xor eax, eax
loc_0074880A:
    Push(c, c.ebx);  // 0074880A push ebx
    Push(c, c.eax);  // 0074880B push eax
    Push(c, c.edi);  // 0074880C push edi
    Push(c, c.ebx);  // 0074880D push ebx
    Push(c, c.ebx);  // 0074880E push ebx
    Push(c, c.ebx);  // 0074880F push ebx
    CallAt(c, R32(0x92216Cu), 0x00748816);  // 00748810 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00748816 add esp, 0x14
    c.eax = c.esp;  // 00748819 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0074881B mov [esp+0x34], esp
    Push(c, c.ecx);  // 0074881F push ecx
    W32(c.eax, c.ebx);  // 00748820 mov [eax], ebx
    c.eax = c.esp;  // 00748822 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00748824 mov [esp+0x38], esp
    c.edx = c.esp + 0x3Cu;  // 00748828 lea edx, [esp+0x3C]
    Push(c, 0x7FADECu);  // 0074882C push 0x7FADEC
    Push(c, c.edx);  // 00748831 push edx
    W32(c.eax, c.ebx);  // 00748832 mov [eax], ebx
    CallAt(c, 0x0011D890, 0x00748839);  // 00748834 call 0x0011D890
    c.eax = R32(c.eax);  // 00748839 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0074883B add esp, 0x08
    Push(c, c.eax);  // 0074883E push eax
    c.ecx = c.esp + 0x44u;  // 0074883F lea ecx, [esp+0x44]
    Push(c, 0x83CE88u);  // 00748843 push 0x83CE88
    Push(c, c.ecx);  // 00748848 push ecx
    CallAt(c, 0x0011D890, 0x0074884E);  // 00748849 call 0x0011D890
    c.edx = R32(c.eax);  // 0074884E mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00748850 add esp, 0x08
    Push(c, c.edx);  // 00748853 push edx
    Push(c, c.ecx);  // 00748854 push ecx
    c.eax = c.esp;  // 00748855 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00748857 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 0074885B mov [eax], esi
    CallAt(c, 0x0011E650, 0x00748862);  // 0074885D call 0x0011E650
    c.eax = R32(0x922030u);  // 00748862 mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 00748867 add esp, 0x14
    if (c.eax != c.ebx) {  // 0074886C jz 0x00748873
        c.eax = c.eax + 0x4u;  // 0074886E add eax, 0x04
        goto loc_00748875;  // 00748871 jmp 0x00748875
    }
    c.eax = 0u;  // 00748873 xor eax, eax
loc_00748875:
    c.eax = R32(c.eax);  // 00748875 mov eax, [eax]
    Push(c, 0xA2DE892Du);  // 00748877 push 0xA2DE892D
    Push(c, c.eax);  // 0074887C push eax
    CallAt(c, R32(0x9221A4u), 0x00748883);  // 0074887D call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 00748883 add esp, 0x04
    c.eax = c.esp + 0x14u;  // 00748886 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0074888A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0074888C mov [esp+0x34], esp
    Push(c, c.eax);  // 00748890 push eax
    CallAt(c, 0x0011D5E0, 0x00748896);  // 00748891 call 0x0011D5E0
    Push(c, c.esi);  // 00748896 push esi
    CallAt(c, R32(0x922C44u), 0x0074889D);  // 00748897 call [0x00922C44]
    Push(c, c.edi);  // 0074889D push edi
    CallAt(c, R32(0x922214u), 0x007488A4);  // 0074889E call [0x00922214]
    c.esp = c.esp + 0xCu;  // 007488A4 add esp, 0x0C
    if (c.eax != 0) {  // 007488A9 jz 0x00748926
        x87_push(c, double(F(c.esp + 0x3Cu)));  // 007488AB fld [esp+0x3C]
        c.ecx = R32(c.esp + 0x18u);  // 007488AF mov ecx, [esp+0x18]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 007488B3 fabs
        W32(c.esp + 0x30u, c.ecx);  // 007488B5 mov [esp+0x30], ecx
        x87_push(c, double(F(c.esp + 0x30u)));  // 007488B9 fld [esp+0x30]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 007488BD fmul st0, st1
        Push(c, c.ebx);  // 007488BF push ebx
        Push(c, c.ebx);  // 007488C0 push ebx
        FstpF(c, c.esp + 0x38u);  // 007488C1 fstp [esp+0x38]
        c.edx = R32(c.esp + 0x38u);  // 007488C5 mov edx, [esp+0x38]
        Push(c, c.edx);  // 007488C9 push edx
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 007488CA fstp st0
        Push(c, c.ebp);  // 007488CC push ebp
        Push(c, c.edi);  // 007488CD push edi
        CallAt(c, R32(0x9227B0u), 0x007488D4);  // 007488CE call [0x009227B0]
        c.esp = c.esp + 0x14u;  // 007488D4 add esp, 0x14
        Push(c, 0x80B694u);  // 007488D7 push 0x80B694
        c.ecx = c.esp + 0x34u;  // 007488DC lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x007488E5);  // 007488E0 call 0x0011EB50
        Push(c, c.ebx);  // 007488E5 push ebx
        Push(c, c.ebx);  // 007488E6 push ebx
        Push(c, c.ebx);  // 007488E7 push ebx
        c.eax = c.esp + 0x3Cu;  // 007488E8 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 007488EC push eax
        Push(c, c.edi);  // 007488ED push edi
        W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 007488EE mov byte ptr [esp+0x3C], 0x03
        CallAt(c, R32(0x9221DCu), 0x007488F9);  // 007488F3 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 007488F9 add esp, 0x14
        c.ecx = c.esp + 0x30u;  // 007488FC lea ecx, [esp+0x30]
        W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00748900 mov byte ptr [esp+0x28], bl
        CallAt(c, 0x0011D640, 0x00748909);  // 00748904 call 0x0011D640
        Push(c, 0x83ABC8u);  // 00748909 push 0x83ABC8
        Push(c, c.ecx);  // 0074890E push ecx
        c.eax = c.esp;  // 0074890F mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 00748911 mov [esp+0x3C], esp
        W32(c.eax, c.edi);  // 00748915 mov [eax], edi
        CallAt(c, 0x0011E750, 0x0074891C);  // 00748917 call 0x0011E750
        Push(c, c.edi);  // 0074891C push edi
        CallAt(c, R32(0x922574u), 0x00748923);  // 0074891D call [0x00922574]
        c.esp = c.esp + 0xCu;  // 00748923 add esp, 0x0C
    }
    Push(c, c.ebx);  // 00748926 push ebx
    CallAt(c, R32(0x922214u), 0x0074892D);  // 00748927 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074892D add esp, 0x04
    if (c.eax != 0) {  // 00748932 jz 0x0074893E
        Push(c, c.ebx);  // 00748934 push ebx
        CallAt(c, R32(0x922540u), 0x0074893B);  // 00748935 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0074893B add esp, 0x04
    }
    Push(c, c.ebx);  // 0074893E push ebx
    CallAt(c, R32(0x922214u), 0x00748945);  // 0074893F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00748945 add esp, 0x04
    if (c.eax != 0) {  // 0074894A jz 0x00748956
        Push(c, c.ebx);  // 0074894C push ebx
        CallAt(c, R32(0x922540u), 0x00748953);  // 0074894D call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00748953 add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 00748956 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0074895A mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00748967);  // 00748962 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00748967 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0074896B pop edi
    c.esi = Pop(c);  // 0074896C pop esi
    c.ebp = Pop(c);  // 0074896D pop ebp
    W32(c.fs_base, c.ecx);  // 0074896E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00748975 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00748976 add esp, 0x1C
    return Ret(c);  // 00748979 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073F890) { decomp::Bro_eilendorf__last_bunker_exit(ctx); }
DECOMP_FUNC(007432E0) { decomp::BroLvl_eilendorf_SetupSquad(ctx); }
DECOMP_FUNC(007486A0) { decomp::BroLvl_eilendorf_SoldierKickMetalDoor(ctx); }
