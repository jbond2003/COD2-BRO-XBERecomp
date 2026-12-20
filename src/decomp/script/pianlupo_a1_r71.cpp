// script / PIANLUPO mission section, agent 1 round 71: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_piano_lupo_Ev8BunkerBazookas (00621CB0): a piece of FUN_00621b80 (+0x130); the texts ev8_bunker1_touch_trig, default, ev8_bazooka_b1_s1, PIA_E08L10_DEN_STAYONEMDO, PIA_E08L11_DEN_GiveMeHelp, ev8_bazooka_b1_s2, ev8_bunker2_touch_trig, ev8_bazooka_b2_s1, PIA_E08L12_BLO_EastBunker, PIA_E08L13_BLO_WereLosing, ev8_bazooka_b2_s2, ev8_bunker3_touch_trig, ev8_bazooka_b3_s1, ev8_bazooka_b3_s2; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, ScrField_09D222D1_PIANLUPO, ScriptString_Copy, Mission_StartThread13D650, Scr_CallImport221C4, ScrIface_Jump530, BroLvl_prologue_DynArray_At_Resize, Scr_Free; the script interface's 0x9221A4, 0x9221C4, 0x922530, 0x922624, 0x922558, 0x922540, 0x92220C; a loop; an SEH frame
void BroLvl_piano_lupo_Ev8BunkerBazookas(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00621CB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00621CB6 push 0xFFFFFFFF
    Push(c, 0x355028u);  // 00621CB8 push 0x355028
    Push(c, c.eax);  // 00621CBD push eax
    c.eax = R32(c.esp + 0x14u);  // 00621CBE mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 00621CC2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00621CC9 sub esp, 0x2C
    ua = c.eax; ub = 0x1u;
    Push(c, c.ebx);  // 00621CCF push ebx
    Push(c, c.ebp);  // 00621CD0 push ebp
    Push(c, c.esi);  // 00621CD1 push esi
    Push(c, c.edi);  // 00621CD2 push edi
    if (ua != ub) goto loc_006221D0;  // 00621CD3 jnz 0x006221D0
    c.edi = R32(c.esp + 0x4Cu);  // 00621CD9 mov edi, [esp+0x4C]
    Push(c, c.edi);  // 00621CDD push edi
    CallAt(c, 0x0011DB20, 0x00621CE3);  // 00621CDE call 0x0011DB20
    c.esi = c.eax;  // 00621CE3 mov esi, eax
    c.ebp = 0u;  // 00621CE5 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 00621CE7 add esp, 0x04
    if (c.esi == c.ebp) {  // 00621CEC jnz 0x00621CF3
        c.esi = 0x922E94u;  // 00621CEE mov esi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 00621CF3 push 0x9D222D1
    c.ecx = c.esi;  // 00621CF8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00621CFF);  // 00621CFA call 0x0011DB70
    if (c.eax == c.ebp) {  // 00621D01 jnz 0x00621D15
        c.eax = R32(0x922EC0u);  // 00621D03 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00621D08 push eax
        Push(c, 0x9D222D1u);  // 00621D09 push 0x9D222D1
        c.ecx = c.esi;  // 00621D0E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00621D15);  // 00621D10 call 0x0011EA10
    }
    if (R32(c.eax) != 0x1u) goto loc_00621EEE;  // 00621D18 jnz 0x00621EEE
    c.eax = R32(0x921F04u);  // 00621D1E mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00621D25 jz 0x00621D2C
        c.eax = c.eax + 0x4u;  // 00621D27 add eax, 0x04
        goto loc_00621D2E;  // 00621D2A jmp 0x00621D2E
    }
    c.eax = 0u;  // 00621D2C xor eax, eax
loc_00621D2E:
    c.eax = R32(c.eax);  // 00621D2E mov eax, [eax]
    Push(c, 0x47D18FCDu);  // 00621D30 push 0x47D18FCD
    Push(c, c.eax);  // 00621D35 push eax
    CallAt(c, R32(0x9221A4u), 0x00621D3C);  // 00621D36 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00621D3C add esp, 0x08
    Push(c, 0x810734u);  // 00621D3F push 0x810734
    c.ecx = c.esp + 0x54u;  // 00621D44 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00621D4D);  // 00621D48 call 0x0011EB50
    Push(c, c.ebp);  // 00621D4D push ebp
    Push(c, c.ebp);  // 00621D4E push ebp
    Push(c, c.ebp);  // 00621D4F push ebp
    c.eax = c.esp + 0x5Cu;  // 00621D50 lea eax, [esp+0x5C]
    Push(c, 0xD786B4Cu);  // 00621D54 push 0xD786B4C
    Push(c, c.eax);  // 00621D59 push eax
    W32(c.esp + 0x58u, c.ebp);  // 00621D5A mov [esp+0x58], ebp
    CallAt(c, R32(0x9221C4u), 0x00621D64);  // 00621D5E call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00621D64 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00621D6A mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00621D70 push ecx
    Push(c, c.eax);  // 00621D71 push eax
    CallAt(c, R32(0x922530u), 0x00621D78);  // 00621D72 call [0x00922530]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00621D78 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 00621D7B add esp, 0x1C
    c.ecx = c.esp + 0x50u;  // 00621D7E lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00621D82 mov bl, al
    W32(c.esp + 0x44u, c.edi);  // 00621D84 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x00621D8D);  // 00621D88 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00621D8F jz 0x00621E02
        Push(c, 0x831F70u);  // 00621D91 push 0x831F70
        c.ecx = c.esp + 0x54u;  // 00621D96 lea ecx, [esp+0x54]
        CallAt(c, 0x0011EB50, 0x00621D9F);  // 00621D9A call 0x0011EB50
        c.eax = R32(0x921F18u);  // 00621D9F mov eax, [0x00921F18]
        Push(c, 0x3FC00000u);  // 00621DA4 push 0x3FC00000
        c.edx = c.esp + 0x54u;  // 00621DA9 lea edx, [esp+0x54]
        Push(c, c.edx);  // 00621DAD push edx
        Push(c, c.eax);  // 00621DAE push eax
        W32(c.esp + 0x50u, 0x1u);  // 00621DAF mov dword ptr [esp+0x50], 0x01
        CallAt(c, R32(0x922624u), 0x00621DBD);  // 00621DB7 call [0x00922624]
        c.esp = c.esp + 0xCu;  // 00621DBD add esp, 0x0C
        c.ecx = c.esp + 0x50u;  // 00621DC0 lea ecx, [esp+0x50]
        W32(c.esp + 0x44u, c.edi);  // 00621DC4 mov [esp+0x44], edi
        CallAt(c, 0x0011D640, 0x00621DCD);  // 00621DC8 call 0x0011D640
        c.xmm[0] = X86Xmm{};  // 00621DCD xorps xmm0, xmm0
        c.ecx = R32(0x921F04u);  // 00621DD0 mov ecx, [0x00921F04]
        c.edx = c.esp + 0x30u;  // 00621DD6 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00621DDA push edx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00621DDB movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00621DE1 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00621DE7 movss [esp+0x3C], xmm0
        c.eax = R32(c.ecx + 0x7F8u);  // 00621DED mov eax, [ecx+0x7F8]
        Push(c, 0x41700000u);  // 00621DF3 push 0x41700000
        Push(c, c.eax);  // 00621DF8 push eax
        CallAt(c, R32(0x922558u), 0x00621DFF);  // 00621DF9 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 00621DFF add esp, 0x0C
    }
    W32(c.esp + 0x18u, c.ebp);  // 00621E02 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00621E06 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00621E0A mov [esp+0x20], ebp
    Push(c, 0x810720u);  // 00621E0E push 0x810720
    c.ecx = c.esp + 0x54u;  // 00621E13 lea ecx, [esp+0x54]
    W32(c.esp + 0x48u, 0x2u);  // 00621E17 mov dword ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x00621E24);  // 00621E1F call 0x0011EB50
    Push(c, c.ebp);  // 00621E24 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00621E25 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00621E29 push ecx
    c.eax = 0xD786B4Cu;  // 00621E2A mov eax, 0xD786B4C
    Push(c, c.eax);  // 00621E2F push eax
    c.edx = c.esp + 0x5Cu;  // 00621E30 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00621E34 push edx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 00621E35 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011F5D0, 0x00621E3F);  // 00621E3A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00621E3F add esp, 0x10
    c.ecx = c.esp + 0x50u;  // 00621E42 lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00621E46 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x00621E50);  // 00621E4B call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00621E50 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00621E54 xor eax, eax
    c.esi = 0u;  // 00621E56 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00621E5A setnle al
    if (c.eax == c.ebp) goto loc_00621EA2;  // 00621E5F jz 0x00621EA2
loc_00621E61:
    if (c.esi < c.ecx) {  // 00621E63 jnb 0x00621E6E
        c.eax = R32(c.esp + 0x18u);  // 00621E65 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 00621E69 lea eax, [eax+esi*4]
        goto loc_00621E86;  // 00621E6C jmp 0x00621E86
    }
    c.eax = c.esi + 0x1u;  // 00621E6E lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00621E71 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00621E74 push ecx
    Push(c, c.eax);  // 00621E75 push eax
    c.ecx = c.esp + 0x20u;  // 00621E76 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00621E7F);  // 00621E7A call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00621E7F mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 00621E83 lea eax, [edx+esi*4]
loc_00621E86:
    c.eax = R32(c.eax);  // 00621E86 mov eax, [eax]
    Push(c, c.eax);  // 00621E88 push eax
    CallAt(c, R32(0x922540u), 0x00621E8F);  // 00621E89 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 00621E8F mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00621E93 add esp, 0x04
    c.esi = c.esi + 1u;  // 00621E96 inc esi
    c.eax = 0u;  // 00621E97 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00621E9B setl al
    if (c.eax != c.ebp) goto loc_00621E61;  // 00621EA0 jnz 0x00621E61
loc_00621EA2:
    Push(c, 0x810704u);  // 00621EA2 push 0x810704
    c.ecx = c.esp + 0x54u;  // 00621EA7 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00621EB0);  // 00621EAB call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00621EB0 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 00621EB5 mov eax, [eax+0x960]
    Push(c, c.ebp);  // 00621EBB push ebp
    Push(c, c.ebp);  // 00621EBC push ebp
    c.ecx = c.esp + 0x58u;  // 00621EBD lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00621EC1 push ecx
    Push(c, c.eax);  // 00621EC2 push eax
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 00621EC3 mov byte ptr [esp+0x54], 0x04
    CallAt(c, R32(0x92220Cu), 0x00621ECE);  // 00621EC8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00621ECE add esp, 0x10
    c.ecx = c.esp + 0x50u;  // 00621ED1 lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00621ED5 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x00621EDF);  // 00621EDA call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 00621EDF mov eax, [esp+0x18]
    W32(c.esp + 0x44u, c.edi);  // 00621EE3 mov [esp+0x44], edi
    ua = c.eax; ub = c.ebp;  // 00621EE7 cmp eax, ebp
    goto loc_00622B42;  // 00621EE9 jmp 0x00622B42
loc_00621EEE:
    Push(c, c.ecx);  // 00621EEE push ecx
    c.eax = c.esp;  // 00621EEF mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00621EF1 mov [esp+0x54], esp
    W32(c.eax, c.edi);  // 00621EF5 mov [eax], edi
    CallAt(c, 0x006128A0, 0x00621EFC);  // 00621EF7 call 0x006128A0
    c.ecx = R32(c.eax);  // 00621EFC mov ecx, [eax]
    c.eax = R32(0x921F04u);  // 00621EFE mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00621F03 add esp, 0x04
    if (c.ecx != 0x2u) goto loc_0062200F;  // 00621F09 jnz 0x0062200F
    if (c.eax != c.ebp) {  // 00621F11 jz 0x00621F18
        c.eax = c.eax + 0x4u;  // 00621F13 add eax, 0x04
        goto loc_00621F1A;  // 00621F16 jmp 0x00621F1A
    }
    c.eax = 0u;  // 00621F18 xor eax, eax
loc_00621F1A:
    c.eax = R32(c.eax);  // 00621F1A mov eax, [eax]
    Push(c, 0x47D18FCEu);  // 00621F1C push 0x47D18FCE
    Push(c, c.eax);  // 00621F21 push eax
    CallAt(c, R32(0x9221A4u), 0x00621F28);  // 00621F22 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00621F28 add esp, 0x08
    Push(c, 0x810734u);  // 00621F2B push 0x810734
    c.ecx = c.esp + 0x54u;  // 00621F30 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00621F39);  // 00621F34 call 0x0011EB50
    Push(c, c.ebp);  // 00621F39 push ebp
    Push(c, c.ebp);  // 00621F3A push ebp
    Push(c, c.ebp);  // 00621F3B push ebp
    c.edx = c.esp + 0x5Cu;  // 00621F3C lea edx, [esp+0x5C]
    Push(c, 0xD786B4Cu);  // 00621F40 push 0xD786B4C
    Push(c, c.edx);  // 00621F45 push edx
    W32(c.esp + 0x58u, 0x5u);  // 00621F46 mov dword ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221C4u), 0x00621F54);  // 00621F4E call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00621F54 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00621F5A mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00621F60 push ecx
    Push(c, c.eax);  // 00621F61 push eax
    CallAt(c, R32(0x922530u), 0x00621F68);  // 00621F62 call [0x00922530]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00621F68 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 00621F6B add esp, 0x1C
    c.ecx = c.esp + 0x50u;  // 00621F6E lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00621F72 mov bl, al
    W32(c.esp + 0x44u, c.esi);  // 00621F74 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x00621F7D);  // 00621F78 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00621F7F jz 0x00621FF2
        c.xmm[0] = X86Xmm{};  // 00621F81 xorps xmm0, xmm0
        c.edx = R32(0x921F04u);  // 00621F84 mov edx, [0x00921F04]
        c.ecx = c.esp + 0x30u;  // 00621F8A lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00621F8E push ecx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00621F8F movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00621F95 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00621F9B movss [esp+0x3C], xmm0
        c.eax = R32(c.edx + 0x7F8u);  // 00621FA1 mov eax, [edx+0x7F8]
        Push(c, 0x41700000u);  // 00621FA7 push 0x41700000
        Push(c, c.eax);  // 00621FAC push eax
        CallAt(c, R32(0x922558u), 0x00621FB3);  // 00621FAD call [0x00922558]
        c.esp = c.esp + 0xCu;  // 00621FB3 add esp, 0x0C
        Push(c, 0x831F70u);  // 00621FB6 push 0x831F70
        c.ecx = c.esp + 0x54u;  // 00621FBB lea ecx, [esp+0x54]
        CallAt(c, 0x0011EB50, 0x00621FC4);  // 00621FBF call 0x0011EB50
        c.eax = R32(0x921F18u);  // 00621FC4 mov eax, [0x00921F18]
        Push(c, 0x40200000u);  // 00621FC9 push 0x40200000
        c.edx = c.esp + 0x54u;  // 00621FCE lea edx, [esp+0x54]
        Push(c, c.edx);  // 00621FD2 push edx
        Push(c, c.eax);  // 00621FD3 push eax
        W32(c.esp + 0x50u, 0x6u);  // 00621FD4 mov dword ptr [esp+0x50], 0x06
        CallAt(c, R32(0x922624u), 0x00621FE2);  // 00621FDC call [0x00922624]
        c.esp = c.esp + 0xCu;  // 00621FE2 add esp, 0x0C
        c.ecx = c.esp + 0x50u;  // 00621FE5 lea ecx, [esp+0x50]
        W32(c.esp + 0x44u, c.esi);  // 00621FE9 mov [esp+0x44], esi
        CallAt(c, 0x0011D640, 0x00621FF2);  // 00621FED call 0x0011D640
    }
    Push(c, 0x8106E8u);  // 00621FF2 push 0x8106E8
    c.ecx = c.esp + 0x54u;  // 00621FF7 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00622000);  // 00621FFB call 0x0011EB50
    Push(c, c.ebp);  // 00622000 push ebp
    W32(c.esp + 0x48u, 0x7u);  // 00622001 mov dword ptr [esp+0x48], 0x07
    Push(c, c.ebp);  // 00622009 push ebp
    goto loc_006224E9;  // 0062200A jmp 0x006224E9
loc_0062200F:
    if (c.eax != c.ebp) {  // 00622011 jz 0x00622018
        c.eax = c.eax + 0x4u;  // 00622013 add eax, 0x04
        goto loc_0062201A;  // 00622016 jmp 0x0062201A
    }
    c.eax = 0u;  // 00622018 xor eax, eax
loc_0062201A:
    c.eax = R32(c.eax);  // 0062201A mov eax, [eax]
    Push(c, 0x47D18FCFu);  // 0062201C push 0x47D18FCF
    Push(c, c.eax);  // 00622021 push eax
    CallAt(c, R32(0x9221A4u), 0x00622028);  // 00622022 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00622028 add esp, 0x08
    Push(c, 0x810734u);  // 0062202B push 0x810734
    c.ecx = c.esp + 0x54u;  // 00622030 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00622039);  // 00622034 call 0x0011EB50
    Push(c, c.ebp);  // 00622039 push ebp
    Push(c, c.ebp);  // 0062203A push ebp
    Push(c, c.ebp);  // 0062203B push ebp
    c.eax = c.esp + 0x5Cu;  // 0062203C lea eax, [esp+0x5C]
    Push(c, 0xD786B4Cu);  // 00622040 push 0xD786B4C
    Push(c, c.eax);  // 00622045 push eax
    W32(c.esp + 0x58u, 0x8u);  // 00622046 mov dword ptr [esp+0x58], 0x08
    CallAt(c, R32(0x9221C4u), 0x00622054);  // 0062204E call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00622054 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0062205A mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00622060 push ecx
    Push(c, c.eax);  // 00622061 push eax
    CallAt(c, R32(0x922530u), 0x00622068);  // 00622062 call [0x00922530]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00622068 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 0062206B add esp, 0x1C
    c.ecx = c.esp + 0x50u;  // 0062206E lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00622072 mov bl, al
    W32(c.esp + 0x44u, c.edi);  // 00622074 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0062207D);  // 00622078 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062207F jz 0x0062211A
        c.xmm[0] = X86Xmm{};  // 00622085 xorps xmm0, xmm0
        c.edx = R32(0x921F04u);  // 00622088 mov edx, [0x00921F04]
        c.ecx = c.esp + 0x30u;  // 0062208E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00622092 push ecx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00622093 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00622099 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0062209F movss [esp+0x3C], xmm0
        c.eax = R32(c.edx + 0x7F8u);  // 006220A5 mov eax, [edx+0x7F8]
        Push(c, 0x420C0000u);  // 006220AB push 0x420C0000
        Push(c, c.eax);  // 006220B0 push eax
        CallAt(c, R32(0x922558u), 0x006220B7);  // 006220B1 call [0x00922558]
        c.esp = c.esp + 0x8u;  // 006220B7 add esp, 0x08
        c.ecx = c.esp;  // 006220BA mov ecx, esp
        W32(c.esp + 0x54u, c.esp);  // 006220BC mov [esp+0x54], esp
        Push(c, 0x922E90u);  // 006220C0 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x006220CA);  // 006220C5 call 0x0011D5E0
        Push(c, c.ecx);  // 006220CA push ecx
        c.eax = c.esp;  // 006220CB mov eax, esp
        W32(c.eax, c.ebp);  // 006220CD mov [eax], ebp
        W32(c.esp + 0x58u, c.esp);  // 006220CF mov [esp+0x58], esp
        Push(c, c.ecx);  // 006220D3 push ecx
        c.eax = c.esp;  // 006220D4 mov eax, esp
        W32(c.eax, c.ebp);  // 006220D6 mov [eax], ebp
        W32(c.esp + 0x5Cu, c.esp);  // 006220D8 mov [esp+0x5C], esp
        Push(c, c.ecx);  // 006220DC push ecx
        c.eax = c.esp;  // 006220DD mov eax, esp
        W32(c.eax, 0x2u);  // 006220DF mov dword ptr [eax], 0x02
        W32(c.esp + 0x60u, c.esp);  // 006220E5 mov [esp+0x60], esp
        Push(c, c.ecx);  // 006220E9 push ecx
        c.eax = c.esp;  // 006220EA mov eax, esp
        W32(c.eax, 0xAu);  // 006220EC mov dword ptr [eax], 0x0A
        W32(c.esp + 0x64u, c.esp);  // 006220F2 mov [esp+0x64], esp
        Push(c, c.ecx);  // 006220F6 push ecx
        c.eax = c.esp;  // 006220F7 mov eax, esp
        W32(c.esp + 0x68u, c.esp);  // 006220F9 mov [esp+0x68], esp
        W32(c.eax, 0x5u);  // 006220FD mov dword ptr [eax], 0x05
        c.edx = R32(0x921F18u);  // 00622103 mov edx, [0x00921F18]
        Push(c, c.ecx);  // 00622109 push ecx
        c.eax = c.esp;  // 0062210A mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 0062210C mov [esp+0x6C], esp
        W32(c.eax, c.edx);  // 00622110 mov [eax], edx
        CallAt(c, 0x00145000, 0x00622117);  // 00622112 call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 00622117 add esp, 0x1C
    }
    W32(c.esp + 0x18u, c.ebp);  // 0062211A mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0062211E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00622122 mov [esp+0x20], ebp
    c.ebx = 0x9u;  // 00622126 mov ebx, 0x09
    Push(c, 0x8106D4u);  // 0062212B push 0x8106D4
    c.ecx = c.esp + 0x54u;  // 00622130 lea ecx, [esp+0x54]
    W32(c.esp + 0x48u, c.ebx);  // 00622134 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0062213D);  // 00622138 call 0x0011EB50
    Push(c, c.ebp);  // 0062213D push ebp
    c.ecx = c.esp + 0x1Cu;  // 0062213E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00622142 push ecx
    c.eax = 0xD786B4Cu;  // 00622143 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00622148 push eax
    c.edx = c.esp + 0x5Cu;  // 00622149 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0062214D push edx
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 0062214E mov byte ptr [esp+0x54], 0x0A
    CallAt(c, 0x0011F5D0, 0x00622158);  // 00622153 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00622158 add esp, 0x10
    c.ecx = c.esp + 0x50u;  // 0062215B lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0062215F mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00622168);  // 00622163 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 00622168 mov eax, [esp+0x20]
    c.ecx = 0u;  // 0062216C xor ecx, ecx
    c.esi = 0u;  // 0062216E xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00622172 setnle cl
    if (c.ecx == c.ebp) goto loc_006221C1;  // 00622177 jz 0x006221C1
    c.esp = c.esp;  // 00622179 lea esp, [esp]
loc_00622180:
    if (c.esi < c.eax) {  // 00622182 jnb 0x0062218D
        c.eax = R32(c.esp + 0x18u);  // 00622184 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 00622188 lea eax, [eax+esi*4]
        goto loc_006221A5;  // 0062218B jmp 0x006221A5
    }
    c.eax = c.esi + 0x1u;  // 0062218D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00622190 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00622193 push ecx
    Push(c, c.eax);  // 00622194 push eax
    c.ecx = c.esp + 0x20u;  // 00622195 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0062219E);  // 00622199 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0062219E mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 006221A2 lea eax, [edx+esi*4]
loc_006221A5:
    c.eax = R32(c.eax);  // 006221A5 mov eax, [eax]
    Push(c, c.eax);  // 006221A7 push eax
    CallAt(c, R32(0x922540u), 0x006221AE);  // 006221A8 call [0x00922540]
    c.eax = R32(c.esp + 0x24u);  // 006221AE mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006221B2 add esp, 0x04
    c.esi = c.esi + 1u;  // 006221B5 inc esi
    c.ecx = 0u;  // 006221B6 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006221BA setl cl
    if (c.ecx != c.ebp) goto loc_00622180;  // 006221BF jnz 0x00622180
loc_006221C1:
    c.eax = R32(c.esp + 0x18u);  // 006221C1 mov eax, [esp+0x18]
    W32(c.esp + 0x44u, c.edi);  // 006221C5 mov [esp+0x44], edi
    ua = c.eax; ub = c.ebp;  // 006221C9 cmp eax, ebp
    goto loc_00622B42;  // 006221CB jmp 0x00622B42
loc_006221D0:
    if (c.eax != 0x2u) goto loc_006226DA;  // 006221D3 jnz 0x006226DA
    c.esi = R32(c.esp + 0x4Cu);  // 006221D9 mov esi, [esp+0x4C]
    Push(c, c.ecx);  // 006221DD push ecx
    c.eax = c.esp;  // 006221DE mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006221E0 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 006221E4 mov [eax], esi
    CallAt(c, 0x006128A0, 0x006221EB);  // 006221E6 call 0x006128A0
    c.ecx = R32(c.eax);  // 006221EB mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 006221ED add esp, 0x04
    if (c.ecx != 0x1u) goto loc_006223C8;  // 006221F3 jnz 0x006223C8
    c.eax = R32(0x921F04u);  // 006221F9 mov eax, [0x00921F04]
    c.edi = 0u;  // 006221FE xor edi, edi
    if (c.eax != c.edi) {  // 00622202 jz 0x00622209
        c.eax = c.eax + 0x4u;  // 00622204 add eax, 0x04
        goto loc_0062220B;  // 00622207 jmp 0x0062220B
    }
    c.eax = 0u;  // 00622209 xor eax, eax
loc_0062220B:
    c.eax = R32(c.eax);  // 0062220B mov eax, [eax]
    Push(c, 0x47D18FD5u);  // 0062220D push 0x47D18FD5
    Push(c, c.eax);  // 00622212 push eax
    CallAt(c, R32(0x9221A4u), 0x00622219);  // 00622213 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00622219 add esp, 0x08
    Push(c, 0x8106BCu);  // 0062221C push 0x8106BC
    c.ecx = c.esp + 0x54u;  // 00622221 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x0062222A);  // 00622225 call 0x0011EB50
    Push(c, c.edi);  // 0062222A push edi
    Push(c, c.edi);  // 0062222B push edi
    Push(c, c.edi);  // 0062222C push edi
    c.eax = c.esp + 0x5Cu;  // 0062222D lea eax, [esp+0x5C]
    Push(c, 0xD786B4Cu);  // 00622231 push 0xD786B4C
    Push(c, c.eax);  // 00622236 push eax
    W32(c.esp + 0x58u, 0xBu);  // 00622237 mov dword ptr [esp+0x58], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00622245);  // 0062223F call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00622245 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0062224B mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00622251 push ecx
    Push(c, c.eax);  // 00622252 push eax
    CallAt(c, R32(0x922530u), 0x00622259);  // 00622253 call [0x00922530]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00622259 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 0062225C add esp, 0x1C
    c.ecx = c.esp + 0x50u;  // 0062225F lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00622263 mov bl, al
    W32(c.esp + 0x44u, c.ebp);  // 00622265 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0062226E);  // 00622269 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00622270 jz 0x006222E3
        Push(c, 0x831F70u);  // 00622272 push 0x831F70
        c.ecx = c.esp + 0x54u;  // 00622277 lea ecx, [esp+0x54]
        CallAt(c, 0x0011EB50, 0x00622280);  // 0062227B call 0x0011EB50
        c.eax = R32(0x921F18u);  // 00622280 mov eax, [0x00921F18]
        Push(c, 0x3FC00000u);  // 00622285 push 0x3FC00000
        c.edx = c.esp + 0x54u;  // 0062228A lea edx, [esp+0x54]
        Push(c, c.edx);  // 0062228E push edx
        Push(c, c.eax);  // 0062228F push eax
        W32(c.esp + 0x50u, 0xCu);  // 00622290 mov dword ptr [esp+0x50], 0x0C
        CallAt(c, R32(0x922624u), 0x0062229E);  // 00622298 call [0x00922624]
        c.esp = c.esp + 0xCu;  // 0062229E add esp, 0x0C
        c.ecx = c.esp + 0x50u;  // 006222A1 lea ecx, [esp+0x50]
        W32(c.esp + 0x44u, c.ebp);  // 006222A5 mov [esp+0x44], ebp
        CallAt(c, 0x0011D640, 0x006222AE);  // 006222A9 call 0x0011D640
        c.xmm[0] = X86Xmm{};  // 006222AE xorps xmm0, xmm0
        c.ecx = R32(0x921F04u);  // 006222B1 mov ecx, [0x00921F04]
        c.edx = c.esp + 0x30u;  // 006222B7 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006222BB push edx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006222BC movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006222C2 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006222C8 movss [esp+0x3C], xmm0
        c.eax = R32(c.ecx + 0x7F8u);  // 006222CE mov eax, [ecx+0x7F8]
        Push(c, 0x41700000u);  // 006222D4 push 0x41700000
        Push(c, c.eax);  // 006222D9 push eax
        CallAt(c, R32(0x922558u), 0x006222E0);  // 006222DA call [0x00922558]
        c.esp = c.esp + 0xCu;  // 006222E0 add esp, 0x0C
    }
    W32(c.esp + 0x18u, c.edi);  // 006222E3 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006222E7 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006222EB mov [esp+0x20], edi
    c.ebx = 0xDu;  // 006222EF mov ebx, 0x0D
    Push(c, 0x8106A8u);  // 006222F4 push 0x8106A8
    c.ecx = c.esp + 0x54u;  // 006222F9 lea ecx, [esp+0x54]
    W32(c.esp + 0x48u, c.ebx);  // 006222FD mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x00622306);  // 00622301 call 0x0011EB50
    Push(c, c.edi);  // 00622306 push edi
    c.ecx = c.esp + 0x1Cu;  // 00622307 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062230B push ecx
    c.eax = 0xD786B4Cu;  // 0062230C mov eax, 0xD786B4C
    Push(c, c.eax);  // 00622311 push eax
    c.edx = c.esp + 0x5Cu;  // 00622312 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00622316 push edx
    W8(c.esp + 0x54u, uint8_t(0xEu));  // 00622317 mov byte ptr [esp+0x54], 0x0E
    CallAt(c, 0x0011F5D0, 0x00622321);  // 0062231C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00622321 add esp, 0x10
    c.ecx = c.esp + 0x50u;  // 00622324 lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00622328 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00622331);  // 0062232C call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00622331 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00622335 xor eax, eax
    c.esi = 0u;  // 00622337 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0062233B setnle al
    if (c.eax == c.edi) goto loc_00622383;  // 00622340 jz 0x00622383
loc_00622342:
    if (c.esi < c.ecx) {  // 00622344 jnb 0x0062234F
        c.eax = R32(c.esp + 0x18u);  // 00622346 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 0062234A lea eax, [eax+esi*4]
        goto loc_00622367;  // 0062234D jmp 0x00622367
    }
    c.eax = c.esi + 0x1u;  // 0062234F lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00622352 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00622355 push ecx
    Push(c, c.eax);  // 00622356 push eax
    c.ecx = c.esp + 0x20u;  // 00622357 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00622360);  // 0062235B call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00622360 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 00622364 lea eax, [edx+esi*4]
loc_00622367:
    c.eax = R32(c.eax);  // 00622367 mov eax, [eax]
    Push(c, c.eax);  // 00622369 push eax
    CallAt(c, R32(0x922540u), 0x00622370);  // 0062236A call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 00622370 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00622374 add esp, 0x04
    c.esi = c.esi + 1u;  // 00622377 inc esi
    c.eax = 0u;  // 00622378 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0062237C setl al
    if (c.eax != c.edi) goto loc_00622342;  // 00622381 jnz 0x00622342
loc_00622383:
    Push(c, 0x81068Cu);  // 00622383 push 0x81068C
    c.ecx = c.esp + 0x54u;  // 00622388 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00622391);  // 0062238C call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00622391 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 00622396 mov eax, [eax+0x960]
    Push(c, c.edi);  // 0062239C push edi
    Push(c, c.edi);  // 0062239D push edi
    c.ecx = c.esp + 0x58u;  // 0062239E lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 006223A2 push ecx
    Push(c, c.eax);  // 006223A3 push eax
    W8(c.esp + 0x54u, uint8_t(0xFu));  // 006223A4 mov byte ptr [esp+0x54], 0x0F
    CallAt(c, R32(0x92220Cu), 0x006223AF);  // 006223A9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006223AF add esp, 0x10
    c.ecx = c.esp + 0x50u;  // 006223B2 lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006223B6 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x006223BF);  // 006223BA call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 006223BF mov eax, [esp+0x18]
    goto loc_00622B3C;  // 006223C3 jmp 0x00622B3C
loc_006223C8:
    Push(c, c.ecx);  // 006223C8 push ecx
    c.eax = c.esp;  // 006223C9 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006223CB mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 006223CF mov [eax], esi
    CallAt(c, 0x006128A0, 0x006223D6);  // 006223D1 call 0x006128A0
    c.ecx = R32(c.eax);  // 006223D6 mov ecx, [eax]
    c.eax = R32(0x921F04u);  // 006223D8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 006223DD add esp, 0x04
    if (c.ecx != 0x2u) goto loc_00622524;  // 006223E3 jnz 0x00622524
    if (c.eax != 0) {  // 006223EB jz 0x006223F2
        c.eax = c.eax + 0x4u;  // 006223ED add eax, 0x04
        goto loc_006223F4;  // 006223F0 jmp 0x006223F4
    }
    c.eax = 0u;  // 006223F2 xor eax, eax
loc_006223F4:
    c.eax = R32(c.eax);  // 006223F4 mov eax, [eax]
    Push(c, 0x47D18FD6u);  // 006223F6 push 0x47D18FD6
    Push(c, c.eax);  // 006223FB push eax
    CallAt(c, R32(0x9221A4u), 0x00622402);  // 006223FC call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00622402 add esp, 0x08
    Push(c, 0x8106BCu);  // 00622405 push 0x8106BC
    c.ecx = c.esp + 0x54u;  // 0062240A lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00622413);  // 0062240E call 0x0011EB50
    Push(c, 0x0u);  // 00622413 push 0x00
    Push(c, 0x0u);  // 00622415 push 0x00
    Push(c, 0x0u);  // 00622417 push 0x00
    c.edx = c.esp + 0x5Cu;  // 00622419 lea edx, [esp+0x5C]
    Push(c, 0xD786B4Cu);  // 0062241D push 0xD786B4C
    Push(c, c.edx);  // 00622422 push edx
    W32(c.esp + 0x58u, 0x10u);  // 00622423 mov dword ptr [esp+0x58], 0x10
    CallAt(c, R32(0x9221C4u), 0x00622431);  // 0062242B call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00622431 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00622437 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 0062243D push ecx
    Push(c, c.eax);  // 0062243E push eax
    CallAt(c, R32(0x922530u), 0x00622445);  // 0062243F call [0x00922530]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00622445 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 00622448 add esp, 0x1C
    c.ecx = c.esp + 0x50u;  // 0062244B lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0062244F mov bl, al
    W32(c.esp + 0x44u, c.esi);  // 00622451 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0062245A);  // 00622455 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062245C jz 0x006224CF
        c.xmm[0] = X86Xmm{};  // 0062245E xorps xmm0, xmm0
        c.edx = R32(0x921F04u);  // 00622461 mov edx, [0x00921F04]
        c.ecx = c.esp + 0x30u;  // 00622467 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0062246B push ecx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0062246C movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00622472 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00622478 movss [esp+0x3C], xmm0
        c.eax = R32(c.edx + 0x7F8u);  // 0062247E mov eax, [edx+0x7F8]
        Push(c, 0x41700000u);  // 00622484 push 0x41700000
        Push(c, c.eax);  // 00622489 push eax
        CallAt(c, R32(0x922558u), 0x00622490);  // 0062248A call [0x00922558]
        c.esp = c.esp + 0xCu;  // 00622490 add esp, 0x0C
        Push(c, 0x831F70u);  // 00622493 push 0x831F70
        c.ecx = c.esp + 0x54u;  // 00622498 lea ecx, [esp+0x54]
        CallAt(c, 0x0011EB50, 0x006224A1);  // 0062249C call 0x0011EB50
        c.eax = R32(0x921F18u);  // 006224A1 mov eax, [0x00921F18]
        Push(c, 0x40200000u);  // 006224A6 push 0x40200000
        c.edx = c.esp + 0x54u;  // 006224AB lea edx, [esp+0x54]
        Push(c, c.edx);  // 006224AF push edx
        Push(c, c.eax);  // 006224B0 push eax
        W32(c.esp + 0x50u, 0x11u);  // 006224B1 mov dword ptr [esp+0x50], 0x11
        CallAt(c, R32(0x922624u), 0x006224BF);  // 006224B9 call [0x00922624]
        c.esp = c.esp + 0xCu;  // 006224BF add esp, 0x0C
        c.ecx = c.esp + 0x50u;  // 006224C2 lea ecx, [esp+0x50]
        W32(c.esp + 0x44u, c.esi);  // 006224C6 mov [esp+0x44], esi
        CallAt(c, 0x0011D640, 0x006224CF);  // 006224CA call 0x0011D640
    }
    Push(c, 0x810670u);  // 006224CF push 0x810670
    c.ecx = c.esp + 0x54u;  // 006224D4 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x006224DD);  // 006224D8 call 0x0011EB50
    Push(c, 0x0u);  // 006224DD push 0x00
    W32(c.esp + 0x48u, 0x12u);  // 006224DF mov dword ptr [esp+0x48], 0x12
    Push(c, 0x0u);  // 006224E7 push 0x00
loc_006224E9:
    c.ecx = R32(0x921F04u);  // 006224E9 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x960u);  // 006224EF mov eax, [ecx+0x960]
    c.edx = c.esp + 0x58u;  // 006224F5 lea edx, [esp+0x58]
    Push(c, c.edx);  // 006224F9 push edx
    Push(c, c.eax);  // 006224FA push eax
    CallAt(c, R32(0x92220Cu), 0x00622501);  // 006224FB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00622501 add esp, 0x10
loc_00622504:
    c.ecx = c.esp + 0x50u;  // 00622504 lea ecx, [esp+0x50]
    W32(c.esp + 0x44u, c.esi);  // 00622508 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x00622511);  // 0062250C call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 00622511 mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 00622515 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0062251C pop edi
    c.esi = Pop(c);  // 0062251D pop esi
    c.ebp = Pop(c);  // 0062251E pop ebp
    c.ebx = Pop(c);  // 0062251F pop ebx
    c.esp = c.esp + 0x38u;  // 00622520 add esp, 0x38
    return Ret(c);  // 00622523 ret
loc_00622524:
    c.edi = 0u;  // 00622524 xor edi, edi
    if (c.eax != c.edi) {  // 00622528 jz 0x0062252F
        c.eax = c.eax + 0x4u;  // 0062252A add eax, 0x04
        goto loc_00622531;  // 0062252D jmp 0x00622531
    }
    c.eax = 0u;  // 0062252F xor eax, eax
loc_00622531:
    c.eax = R32(c.eax);  // 00622531 mov eax, [eax]
    Push(c, 0x47D18FD7u);  // 00622533 push 0x47D18FD7
    Push(c, c.eax);  // 00622538 push eax
    CallAt(c, R32(0x9221A4u), 0x0062253F);  // 00622539 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0062253F add esp, 0x08
    Push(c, 0x8106BCu);  // 00622542 push 0x8106BC
    c.ecx = c.esp + 0x54u;  // 00622547 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00622550);  // 0062254B call 0x0011EB50
    Push(c, c.edi);  // 00622550 push edi
    Push(c, c.edi);  // 00622551 push edi
    Push(c, c.edi);  // 00622552 push edi
    c.eax = c.esp + 0x5Cu;  // 00622553 lea eax, [esp+0x5C]
    Push(c, 0xD786B4Cu);  // 00622557 push 0xD786B4C
    Push(c, c.eax);  // 0062255C push eax
    W32(c.esp + 0x58u, 0x13u);  // 0062255D mov dword ptr [esp+0x58], 0x13
    CallAt(c, R32(0x9221C4u), 0x0062256B);  // 00622565 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 0062256B mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00622571 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00622577 push ecx
    Push(c, c.eax);  // 00622578 push eax
    CallAt(c, R32(0x922530u), 0x0062257F);  // 00622579 call [0x00922530]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0062257F or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 00622582 add esp, 0x1C
    c.ecx = c.esp + 0x50u;  // 00622585 lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00622589 mov bl, al
    W32(c.esp + 0x44u, c.ebp);  // 0062258B mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00622594);  // 0062258F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00622596 jz 0x00622631
        c.xmm[0] = X86Xmm{};  // 0062259C xorps xmm0, xmm0
        c.edx = R32(0x921F04u);  // 0062259F mov edx, [0x00921F04]
        c.ecx = c.esp + 0x30u;  // 006225A5 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006225A9 push ecx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006225AA movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006225B0 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006225B6 movss [esp+0x3C], xmm0
        c.eax = R32(c.edx + 0x7F8u);  // 006225BC mov eax, [edx+0x7F8]
        Push(c, 0x420C0000u);  // 006225C2 push 0x420C0000
        Push(c, c.eax);  // 006225C7 push eax
        CallAt(c, R32(0x922558u), 0x006225CE);  // 006225C8 call [0x00922558]
        c.esp = c.esp + 0x8u;  // 006225CE add esp, 0x08
        c.ecx = c.esp;  // 006225D1 mov ecx, esp
        W32(c.esp + 0x54u, c.esp);  // 006225D3 mov [esp+0x54], esp
        Push(c, 0x922E90u);  // 006225D7 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x006225E1);  // 006225DC call 0x0011D5E0
        Push(c, c.ecx);  // 006225E1 push ecx
        c.eax = c.esp;  // 006225E2 mov eax, esp
        W32(c.eax, c.edi);  // 006225E4 mov [eax], edi
        W32(c.esp + 0x58u, c.esp);  // 006225E6 mov [esp+0x58], esp
        Push(c, c.ecx);  // 006225EA push ecx
        c.eax = c.esp;  // 006225EB mov eax, esp
        W32(c.eax, c.edi);  // 006225ED mov [eax], edi
        W32(c.esp + 0x5Cu, c.esp);  // 006225EF mov [esp+0x5C], esp
        Push(c, c.ecx);  // 006225F3 push ecx
        c.eax = c.esp;  // 006225F4 mov eax, esp
        W32(c.eax, 0x2u);  // 006225F6 mov dword ptr [eax], 0x02
        W32(c.esp + 0x60u, c.esp);  // 006225FC mov [esp+0x60], esp
        Push(c, c.ecx);  // 00622600 push ecx
        c.eax = c.esp;  // 00622601 mov eax, esp
        W32(c.eax, 0xAu);  // 00622603 mov dword ptr [eax], 0x0A
        W32(c.esp + 0x64u, c.esp);  // 00622609 mov [esp+0x64], esp
        Push(c, c.ecx);  // 0062260D push ecx
        c.eax = c.esp;  // 0062260E mov eax, esp
        W32(c.esp + 0x68u, c.esp);  // 00622610 mov [esp+0x68], esp
        W32(c.eax, 0x5u);  // 00622614 mov dword ptr [eax], 0x05
        c.edx = R32(0x921F18u);  // 0062261A mov edx, [0x00921F18]
        Push(c, c.ecx);  // 00622620 push ecx
        c.eax = c.esp;  // 00622621 mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 00622623 mov [esp+0x6C], esp
        W32(c.eax, c.edx);  // 00622627 mov [eax], edx
        CallAt(c, 0x00145000, 0x0062262E);  // 00622629 call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 0062262E add esp, 0x1C
    }
    W32(c.esp + 0x18u, c.edi);  // 00622631 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 00622635 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00622639 mov [esp+0x20], edi
    c.ebx = 0x14u;  // 0062263D mov ebx, 0x14
    Push(c, 0x81065Cu);  // 00622642 push 0x81065C
    c.ecx = c.esp + 0x54u;  // 00622647 lea ecx, [esp+0x54]
    W32(c.esp + 0x48u, c.ebx);  // 0062264B mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x00622654);  // 0062264F call 0x0011EB50
    Push(c, c.edi);  // 00622654 push edi
    c.ecx = c.esp + 0x1Cu;  // 00622655 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00622659 push ecx
    c.eax = 0xD786B4Cu;  // 0062265A mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062265F push eax
    c.edx = c.esp + 0x5Cu;  // 00622660 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00622664 push edx
    W8(c.esp + 0x54u, uint8_t(0x15u));  // 00622665 mov byte ptr [esp+0x54], 0x15
    CallAt(c, 0x0011F5D0, 0x0062266F);  // 0062266A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0062266F add esp, 0x10
    c.ecx = c.esp + 0x50u;  // 00622672 lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00622676 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0062267F);  // 0062267A call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0062267F mov ecx, [esp+0x20]
    c.eax = 0u;  // 00622683 xor eax, eax
    c.esi = 0u;  // 00622685 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00622689 setnle al
    if (c.eax == c.edi) goto loc_006226D1;  // 0062268E jz 0x006226D1
loc_00622690:
    if (c.esi < c.ecx) {  // 00622692 jnb 0x0062269D
        c.eax = R32(c.esp + 0x18u);  // 00622694 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 00622698 lea eax, [eax+esi*4]
        goto loc_006226B5;  // 0062269B jmp 0x006226B5
    }
    c.eax = c.esi + 0x1u;  // 0062269D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006226A0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006226A3 push ecx
    Push(c, c.eax);  // 006226A4 push eax
    c.ecx = c.esp + 0x20u;  // 006226A5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006226AE);  // 006226A9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 006226AE mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 006226B2 lea eax, [edx+esi*4]
loc_006226B5:
    c.eax = R32(c.eax);  // 006226B5 mov eax, [eax]
    Push(c, c.eax);  // 006226B7 push eax
    CallAt(c, R32(0x922540u), 0x006226BE);  // 006226B8 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 006226BE mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006226C2 add esp, 0x04
    c.esi = c.esi + 1u;  // 006226C5 inc esi
    c.eax = 0u;  // 006226C6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006226CA setl al
    if (c.eax != c.edi) goto loc_00622690;  // 006226CF jnz 0x00622690
loc_006226D1:
    c.eax = R32(c.esp + 0x18u);  // 006226D1 mov eax, [esp+0x18]
    goto loc_00622B3C;  // 006226D5 jmp 0x00622B3C
loc_006226DA:
    if (c.eax != 0x3u) goto loc_00622B4D;  // 006226DD jnz 0x00622B4D
    c.esi = R32(c.esp + 0x4Cu);  // 006226E3 mov esi, [esp+0x4C]
    Push(c, c.ecx);  // 006226E7 push ecx
    c.eax = c.esp;  // 006226E8 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006226EA mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 006226EE mov [eax], esi
    CallAt(c, 0x006128A0, 0x006226F5);  // 006226F0 call 0x006128A0
    c.ecx = R32(c.eax);  // 006226F5 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 006226F7 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_0062289A;  // 006226FD jnz 0x0062289A
    c.eax = R32(0x921F04u);  // 00622703 mov eax, [0x00921F04]
    c.edi = 0u;  // 00622708 xor edi, edi
    if (c.eax != c.edi) {  // 0062270C jz 0x00622713
        c.eax = c.eax + 0x4u;  // 0062270E add eax, 0x04
        goto loc_00622715;  // 00622711 jmp 0x00622715
    }
    c.eax = 0u;  // 00622713 xor eax, eax
loc_00622715:
    c.eax = R32(c.eax);  // 00622715 mov eax, [eax]
    Push(c, 0x47D18FDDu);  // 00622717 push 0x47D18FDD
    Push(c, c.eax);  // 0062271C push eax
    CallAt(c, R32(0x9221A4u), 0x00622723);  // 0062271D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00622723 add esp, 0x08
    Push(c, 0x810644u);  // 00622726 push 0x810644
    c.ecx = c.esp + 0x54u;  // 0062272B lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00622734);  // 0062272F call 0x0011EB50
    Push(c, c.edi);  // 00622734 push edi
    Push(c, c.edi);  // 00622735 push edi
    Push(c, c.edi);  // 00622736 push edi
    c.eax = c.esp + 0x5Cu;  // 00622737 lea eax, [esp+0x5C]
    Push(c, 0xD786B4Cu);  // 0062273B push 0xD786B4C
    Push(c, c.eax);  // 00622740 push eax
    W32(c.esp + 0x58u, 0x16u);  // 00622741 mov dword ptr [esp+0x58], 0x16
    CallAt(c, R32(0x9221C4u), 0x0062274F);  // 00622749 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 0062274F mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00622755 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 0062275B push ecx
    Push(c, c.eax);  // 0062275C push eax
    CallAt(c, R32(0x922530u), 0x00622763);  // 0062275D call [0x00922530]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00622763 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 00622766 add esp, 0x1C
    c.ecx = c.esp + 0x50u;  // 00622769 lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0062276D mov bl, al
    W32(c.esp + 0x44u, c.ebp);  // 0062276F mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00622778);  // 00622773 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062277A jz 0x006227ED
        Push(c, 0x831F70u);  // 0062277C push 0x831F70
        c.ecx = c.esp + 0x54u;  // 00622781 lea ecx, [esp+0x54]
        CallAt(c, 0x0011EB50, 0x0062278A);  // 00622785 call 0x0011EB50
        c.eax = R32(0x921F18u);  // 0062278A mov eax, [0x00921F18]
        Push(c, 0x3FC00000u);  // 0062278F push 0x3FC00000
        c.edx = c.esp + 0x54u;  // 00622794 lea edx, [esp+0x54]
        Push(c, c.edx);  // 00622798 push edx
        Push(c, c.eax);  // 00622799 push eax
        W32(c.esp + 0x50u, 0x17u);  // 0062279A mov dword ptr [esp+0x50], 0x17
        CallAt(c, R32(0x922624u), 0x006227A8);  // 006227A2 call [0x00922624]
        c.esp = c.esp + 0xCu;  // 006227A8 add esp, 0x0C
        c.ecx = c.esp + 0x50u;  // 006227AB lea ecx, [esp+0x50]
        W32(c.esp + 0x44u, c.ebp);  // 006227AF mov [esp+0x44], ebp
        CallAt(c, 0x0011D640, 0x006227B8);  // 006227B3 call 0x0011D640
        c.xmm[0] = X86Xmm{};  // 006227B8 xorps xmm0, xmm0
        c.ecx = R32(0x921F04u);  // 006227BB mov ecx, [0x00921F04]
        c.edx = c.esp + 0x30u;  // 006227C1 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006227C5 push edx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006227C6 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006227CC movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006227D2 movss [esp+0x3C], xmm0
        c.eax = R32(c.ecx + 0x7F8u);  // 006227D8 mov eax, [ecx+0x7F8]
        Push(c, 0x41700000u);  // 006227DE push 0x41700000
        Push(c, c.eax);  // 006227E3 push eax
        CallAt(c, R32(0x922558u), 0x006227EA);  // 006227E4 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 006227EA add esp, 0x0C
    }
    W32(c.esp + 0x18u, c.edi);  // 006227ED mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006227F1 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006227F5 mov [esp+0x20], edi
    c.ebx = 0x18u;  // 006227F9 mov ebx, 0x18
    Push(c, 0x810630u);  // 006227FE push 0x810630
    c.ecx = c.esp + 0x54u;  // 00622803 lea ecx, [esp+0x54]
    W32(c.esp + 0x48u, c.ebx);  // 00622807 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x00622810);  // 0062280B call 0x0011EB50
    Push(c, c.edi);  // 00622810 push edi
    c.ecx = c.esp + 0x1Cu;  // 00622811 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00622815 push ecx
    c.eax = 0xD786B4Cu;  // 00622816 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062281B push eax
    c.edx = c.esp + 0x5Cu;  // 0062281C lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00622820 push edx
    W8(c.esp + 0x54u, uint8_t(0x19u));  // 00622821 mov byte ptr [esp+0x54], 0x19
    CallAt(c, 0x0011F5D0, 0x0062282B);  // 00622826 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0062282B add esp, 0x10
    c.ecx = c.esp + 0x50u;  // 0062282E lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00622832 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0062283B);  // 00622836 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0062283B mov ecx, [esp+0x20]
    c.eax = 0u;  // 0062283F xor eax, eax
    c.esi = 0u;  // 00622841 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00622845 setnle al
    if (c.eax == c.edi) goto loc_00622891;  // 0062284A jz 0x00622891
    c.esp = c.esp;  // 0062284C lea esp, [esp]
loc_00622850:
    if (c.esi < c.ecx) {  // 00622852 jnb 0x0062285D
        c.eax = R32(c.esp + 0x18u);  // 00622854 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 00622858 lea eax, [eax+esi*4]
        goto loc_00622875;  // 0062285B jmp 0x00622875
    }
    c.eax = c.esi + 0x1u;  // 0062285D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00622860 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00622863 push ecx
    Push(c, c.eax);  // 00622864 push eax
    c.ecx = c.esp + 0x20u;  // 00622865 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0062286E);  // 00622869 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0062286E mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 00622872 lea eax, [edx+esi*4]
loc_00622875:
    c.eax = R32(c.eax);  // 00622875 mov eax, [eax]
    Push(c, c.eax);  // 00622877 push eax
    CallAt(c, R32(0x922540u), 0x0062287E);  // 00622878 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 0062287E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00622882 add esp, 0x04
    c.esi = c.esi + 1u;  // 00622885 inc esi
    c.eax = 0u;  // 00622886 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0062288A setl al
    if (c.eax != c.edi) goto loc_00622850;  // 0062288F jnz 0x00622850
loc_00622891:
    c.eax = R32(c.esp + 0x18u);  // 00622891 mov eax, [esp+0x18]
    goto loc_00622B3C;  // 00622895 jmp 0x00622B3C
loc_0062289A:
    Push(c, c.ecx);  // 0062289A push ecx
    c.eax = c.esp;  // 0062289B mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0062289D mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 006228A1 mov [eax], esi
    CallAt(c, 0x006128A0, 0x006228A8);  // 006228A3 call 0x006128A0
    c.ecx = R32(c.eax);  // 006228A8 mov ecx, [eax]
    c.eax = R32(0x921F04u);  // 006228AA mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 006228AF add esp, 0x04
    if (c.ecx != 0x2u) goto loc_006229A1;  // 006228B5 jnz 0x006229A1
    if (c.eax != 0) {  // 006228BD jz 0x006228C4
        c.eax = c.eax + 0x4u;  // 006228BF add eax, 0x04
        goto loc_006228C6;  // 006228C2 jmp 0x006228C6
    }
    c.eax = 0u;  // 006228C4 xor eax, eax
loc_006228C6:
    c.eax = R32(c.eax);  // 006228C6 mov eax, [eax]
    Push(c, 0x47D18FDEu);  // 006228C8 push 0x47D18FDE
    Push(c, c.eax);  // 006228CD push eax
    CallAt(c, R32(0x9221A4u), 0x006228D4);  // 006228CE call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006228D4 add esp, 0x08
    Push(c, 0x810644u);  // 006228D7 push 0x810644
    c.ecx = c.esp + 0x54u;  // 006228DC lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x006228E5);  // 006228E0 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 006228E5 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x7F8u;  // 006228EB add ecx, 0x7F8
    Push(c, c.ecx);  // 006228F1 push ecx
    Push(c, 0x0u);  // 006228F2 push 0x00
    c.eax = 0xD786B4Cu;  // 006228F4 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006228F9 push eax
    c.edx = c.esp + 0x5Cu;  // 006228FA lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006228FE push edx
    c.eax = c.esp + 0x24u;  // 006228FF lea eax, [esp+0x24]
    Push(c, c.eax);  // 00622903 push eax
    W32(c.esp + 0x58u, 0x1Au);  // 00622904 mov dword ptr [esp+0x58], 0x1A
    CallAt(c, 0x0011A2E0, 0x00622911);  // 0062290C call 0x0011A2E0
    c.esp = c.esp + 0x10u;  // 00622911 add esp, 0x10
    Push(c, c.eax);  // 00622914 push eax
    CallAt(c, 0x0011A440, 0x0062291A);  // 00622915 call 0x0011A440
    c.esi = c.esi | 0xFFFFFFFFu;  // 0062291A or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0062291D add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 00622920 lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00622924 mov bl, al
    W32(c.esp + 0x44u, c.esi);  // 00622926 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0062292F);  // 0062292A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00622B4D;  // 00622931 jz 0x00622B4D
    c.xmm[0] = X86Xmm{};  // 00622937 xorps xmm0, xmm0
    c.ecx = R32(0x921F04u);  // 0062293A mov ecx, [0x00921F04]
    c.edx = c.esp + 0x30u;  // 00622940 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00622944 push edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00622945 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0062294B movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00622951 movss [esp+0x3C], xmm0
    c.eax = R32(c.ecx + 0x7F8u);  // 00622957 mov eax, [ecx+0x7F8]
    Push(c, 0x41700000u);  // 0062295D push 0x41700000
    Push(c, c.eax);  // 00622962 push eax
    CallAt(c, R32(0x922558u), 0x00622969);  // 00622963 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00622969 add esp, 0x0C
    Push(c, 0x831F70u);  // 0062296C push 0x831F70
    c.ecx = c.esp + 0x54u;  // 00622971 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x0062297A);  // 00622975 call 0x0011EB50
    c.ecx = R32(0x921F18u);  // 0062297A mov ecx, [0x00921F18]
    Push(c, 0x40200000u);  // 00622980 push 0x40200000
    c.eax = c.esp + 0x54u;  // 00622985 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00622989 push eax
    Push(c, c.ecx);  // 0062298A push ecx
    W32(c.esp + 0x50u, 0x1Bu);  // 0062298B mov dword ptr [esp+0x50], 0x1B
    CallAt(c, R32(0x922624u), 0x00622999);  // 00622993 call [0x00922624]
    c.esp = c.esp + 0xCu;  // 00622999 add esp, 0x0C
    goto loc_00622504;  // 0062299C jmp 0x00622504
loc_006229A1:
    c.edi = 0u;  // 006229A1 xor edi, edi
    if (c.eax != c.edi) {  // 006229A5 jz 0x006229AC
        c.eax = c.eax + 0x4u;  // 006229A7 add eax, 0x04
        goto loc_006229AE;  // 006229AA jmp 0x006229AE
    }
    c.eax = 0u;  // 006229AC xor eax, eax
loc_006229AE:
    c.eax = R32(c.eax);  // 006229AE mov eax, [eax]
    Push(c, 0x47D18FDFu);  // 006229B0 push 0x47D18FDF
    Push(c, c.eax);  // 006229B5 push eax
    CallAt(c, R32(0x9221A4u), 0x006229BC);  // 006229B6 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006229BC add esp, 0x08
    Push(c, 0x810644u);  // 006229BF push 0x810644
    c.ecx = c.esp + 0x54u;  // 006229C4 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x006229CD);  // 006229C8 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006229CD mov edx, [0x00921F04]
    c.edx = c.edx + 0x7F8u;  // 006229D3 add edx, 0x7F8
    Push(c, c.edx);  // 006229D9 push edx
    Push(c, c.edi);  // 006229DA push edi
    c.eax = 0xD786B4Cu;  // 006229DB mov eax, 0xD786B4C
    Push(c, c.eax);  // 006229E0 push eax
    c.eax = c.esp + 0x5Cu;  // 006229E1 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 006229E5 push eax
    c.ecx = c.esp + 0x24u;  // 006229E6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006229EA push ecx
    W32(c.esp + 0x58u, 0x1Cu);  // 006229EB mov dword ptr [esp+0x58], 0x1C
    CallAt(c, 0x0011A2E0, 0x006229F8);  // 006229F3 call 0x0011A2E0
    c.esp = c.esp + 0x10u;  // 006229F8 add esp, 0x10
    Push(c, c.eax);  // 006229FB push eax
    CallAt(c, 0x0011A440, 0x00622A01);  // 006229FC call 0x0011A440
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00622A01 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00622A04 add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 00622A07 lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00622A0B mov bl, al
    W32(c.esp + 0x44u, c.ebp);  // 00622A0D mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00622A16);  // 00622A11 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00622A18 jz 0x00622AB3
        c.xmm[0] = X86Xmm{};  // 00622A1E xorps xmm0, xmm0
        c.edx = R32(0x921F04u);  // 00622A21 mov edx, [0x00921F04]
        c.ecx = c.esp + 0x30u;  // 00622A27 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00622A2B push ecx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00622A2C movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00622A32 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00622A38 movss [esp+0x3C], xmm0
        c.eax = R32(c.edx + 0x7F8u);  // 00622A3E mov eax, [edx+0x7F8]
        Push(c, 0x420C0000u);  // 00622A44 push 0x420C0000
        Push(c, c.eax);  // 00622A49 push eax
        CallAt(c, R32(0x922558u), 0x00622A50);  // 00622A4A call [0x00922558]
        c.esp = c.esp + 0x8u;  // 00622A50 add esp, 0x08
        c.ecx = c.esp;  // 00622A53 mov ecx, esp
        W32(c.esp + 0x54u, c.esp);  // 00622A55 mov [esp+0x54], esp
        Push(c, 0x922E90u);  // 00622A59 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x00622A63);  // 00622A5E call 0x0011D5E0
        Push(c, c.ecx);  // 00622A63 push ecx
        c.eax = c.esp;  // 00622A64 mov eax, esp
        W32(c.eax, c.edi);  // 00622A66 mov [eax], edi
        W32(c.esp + 0x58u, c.esp);  // 00622A68 mov [esp+0x58], esp
        Push(c, c.ecx);  // 00622A6C push ecx
        c.eax = c.esp;  // 00622A6D mov eax, esp
        W32(c.eax, c.edi);  // 00622A6F mov [eax], edi
        W32(c.esp + 0x5Cu, c.esp);  // 00622A71 mov [esp+0x5C], esp
        Push(c, c.ecx);  // 00622A75 push ecx
        c.eax = c.esp;  // 00622A76 mov eax, esp
        W32(c.eax, 0x2u);  // 00622A78 mov dword ptr [eax], 0x02
        W32(c.esp + 0x60u, c.esp);  // 00622A7E mov [esp+0x60], esp
        Push(c, c.ecx);  // 00622A82 push ecx
        c.eax = c.esp;  // 00622A83 mov eax, esp
        W32(c.eax, 0xAu);  // 00622A85 mov dword ptr [eax], 0x0A
        W32(c.esp + 0x64u, c.esp);  // 00622A8B mov [esp+0x64], esp
        Push(c, c.ecx);  // 00622A8F push ecx
        c.eax = c.esp;  // 00622A90 mov eax, esp
        W32(c.esp + 0x68u, c.esp);  // 00622A92 mov [esp+0x68], esp
        W32(c.eax, 0x5u);  // 00622A96 mov dword ptr [eax], 0x05
        c.edx = R32(0x921F18u);  // 00622A9C mov edx, [0x00921F18]
        Push(c, c.ecx);  // 00622AA2 push ecx
        c.eax = c.esp;  // 00622AA3 mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 00622AA5 mov [esp+0x6C], esp
        W32(c.eax, c.edx);  // 00622AA9 mov [eax], edx
        CallAt(c, 0x00145000, 0x00622AB0);  // 00622AAB call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 00622AB0 add esp, 0x1C
    }
    W32(c.esp + 0x24u, c.edi);  // 00622AB3 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 00622AB7 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00622ABB mov [esp+0x2C], edi
    c.ebx = 0x1Du;  // 00622ABF mov ebx, 0x1D
    Push(c, 0x81061Cu);  // 00622AC4 push 0x81061C
    c.ecx = c.esp + 0x14u;  // 00622AC9 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.ebx);  // 00622ACD mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x00622AD6);  // 00622AD1 call 0x0011EB50
    Push(c, c.edi);  // 00622AD6 push edi
    c.ecx = c.esp + 0x28u;  // 00622AD7 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00622ADB push ecx
    c.eax = 0xD786B4Cu;  // 00622ADC mov eax, 0xD786B4C
    Push(c, c.eax);  // 00622AE1 push eax
    c.edx = c.esp + 0x1Cu;  // 00622AE2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00622AE6 push edx
    W8(c.esp + 0x54u, uint8_t(0x1Eu));  // 00622AE7 mov byte ptr [esp+0x54], 0x1E
    CallAt(c, 0x0011F5D0, 0x00622AF1);  // 00622AEC call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00622AF1 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00622AF4 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00622AF8 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00622B01);  // 00622AFC call 0x0011D640
    c.edx = R32(c.esp + 0x2Cu);  // 00622B01 mov edx, [esp+0x2C]
    c.eax = 0u;  // 00622B05 xor eax, eax
    c.esi = 0u;  // 00622B07 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 00622B0B setnle al
    if (c.eax == c.edi) goto loc_00622B38;  // 00622B10 jz 0x00622B38
loc_00622B12:
    Push(c, c.esi);  // 00622B12 push esi
    c.ecx = c.esp + 0x28u;  // 00622B13 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CB70, 0x00622B1C);  // 00622B17 call 0x0045CB70
    c.eax = R32(c.eax);  // 00622B1C mov eax, [eax]
    Push(c, c.eax);  // 00622B1E push eax
    CallAt(c, R32(0x922540u), 0x00622B25);  // 00622B1F call [0x00922540]
    c.edx = R32(c.esp + 0x30u);  // 00622B25 mov edx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 00622B29 add esp, 0x04
    c.esi = c.esi + 1u;  // 00622B2C inc esi
    c.eax = 0u;  // 00622B2D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00622B31 setl al
    if (c.eax != c.edi) goto loc_00622B12;  // 00622B36 jnz 0x00622B12
loc_00622B38:
    c.eax = R32(c.esp + 0x24u);  // 00622B38 mov eax, [esp+0x24]
loc_00622B3C:
    W32(c.esp + 0x44u, c.ebp);  // 00622B3C mov [esp+0x44], ebp
    ua = c.eax; ub = c.edi;  // 00622B40 cmp eax, edi
loc_00622B42:
    if (ua == ub) goto loc_00622B4D;  // 00622B42 jz 0x00622B4D (the zero flag of the cmp or test before each way in)
    Push(c, c.eax);  // 00622B44 push eax
    CallAt(c, 0x002F5E10, 0x00622B4A);  // 00622B45 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00622B4A add esp, 0x04
loc_00622B4D:
    c.ecx = R32(c.esp + 0x3Cu);  // 00622B4D mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 00622B51 pop edi
    c.esi = Pop(c);  // 00622B52 pop esi
    c.ebp = Pop(c);  // 00622B53 pop ebp
    W32(c.fs_base, c.ecx);  // 00622B54 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00622B5B pop ebx
    c.esp = c.esp + 0x38u;  // 00622B5C add esp, 0x38
    return Ret(c);  // 00622B5F ret
}

// BroLvl_piano_lupo_LookupThreadInfoByHash (00634490): a piece of BroLvl_piano_lupo_ArtilleryEvent (+0x860); the level's script thread for a name hash: its function and arguments written through the out pointers (a search tree of compares); a loop
void BroLvl_piano_lupo_LookupThreadInfoByHash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00634490 mov eax, [esp+0x04]
    if (c.eax > 0x80BDB846u) goto loc_00635399;  // 00634499 jnbe 0x00635399
    if (c.eax == 0x80BDB846u) goto loc_00634623;  // 0063449F jz 0x00634623
    if (c.eax > 0x31AAF853u) goto loc_00634D7E;  // 006344AA jnbe 0x00634D7E
    if (c.eax == 0x31AAF853u) goto loc_00634BCC;  // 006344B0 jz 0x00634BCC
    if (c.eax > 0x175567A8u) goto loc_006349B3;  // 006344BB jnbe 0x006349B3
    if (c.eax == 0x175567A8u) goto loc_00634AAF;  // 006344C1 jz 0x00634AAF
    if (c.eax > 0x86550BEu) goto loc_006347F0;  // 006344CC jnbe 0x006347F0
    if (c.eax == 0x86550BEu) goto loc_00634671;  // 006344D2 jz 0x00634671
    if (c.eax > 0x3375C37u) goto loc_006346AA;  // 006344DD jnbe 0x006346AA
    if (c.eax == 0x3375C37u) goto loc_00634671;  // 006344E3 jz 0x00634671
    if (c.eax > 0x398AE8u) goto loc_006345FC;  // 006344EE jnbe 0x006345FC
    if (c.eax == 0x398AE8u) goto loc_006345BF;  // 006344F4 jz 0x006345BF
    if (c.eax > 0x325B53u) goto loc_00634561;  // 006344FF jnbe 0x00634561
    if (c.eax == 0x325B53u) goto loc_00634524;  // 00634501 jz 0x00634524
    if (c.eax == 0x1B227u) goto loc_006351D1;  // 00634508 jz 0x006351D1
    if (c.eax == 0x1CD93u) goto loc_00635972;  // 00634513 jz 0x00635972
    ua = c.eax; ub = 0x30B1C2u;  // 00634519 cmp eax, 0x30B1C2
loc_0063451E:
    if (ua != ub) goto loc_006346A9;  // 0063451E jnz 0x006346A9 (the zero flag of the cmp or test before each way in)
loc_00634524:
    c.eax = R32(c.esp + 0x8u);  // 00634524 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0063452A jz 0x00634532
        W32(c.eax, 0x0u);  // 0063452C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00634532 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00634538 jz 0x00634540
        W32(c.eax, 0x45CFD0u);  // 0063453A mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 00634540 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00634546 jz 0x0063454E
        W32(c.eax, 0x0u);  // 00634548 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0063454E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 00634554 jz 0x006346A9
    W32(c.eax, 0x45E330u);  // 0063455A mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00634560 ret
loc_00634561:
    if (c.eax == 0x339844u) goto loc_00634623;  // 00634566 jz 0x00634623
    if (c.eax == 0x382B25u) goto loc_00634671;  // 00634571 jz 0x00634671
    ua = c.eax; ub = 0x38B194u;  // 00634577 cmp eax, 0x38B194
loc_0063457C:
    if (ua != ub) goto loc_006346A9;  // 0063457C jnz 0x006346A9 (the zero flag of the cmp or test before each way in)
loc_00634582:
    c.eax = R32(c.esp + 0x8u);  // 00634582 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00634588 jz 0x00634590
        W32(c.eax, 0x0u);  // 0063458A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00634590 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00634596 jz 0x0063459E
        W32(c.eax, 0x458F30u);  // 00634598 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0063459E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006345A4 jz 0x006345AC
        W32(c.eax, 0x0u);  // 006345A6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006345AC mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 006345B2 jz 0x006346A9
    W32(c.eax, 0x458EC0u);  // 006345B8 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006345BE ret
loc_006345BF:
    c.eax = R32(c.esp + 0x8u);  // 006345BF mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006345C5 jz 0x006345CD
        W32(c.eax, 0x0u);  // 006345C7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006345CD mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006345D3 jz 0x006345DB
        W32(c.eax, 0x458F30u);  // 006345D5 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006345DB mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006345E1 jz 0x006345E9
        W32(c.eax, 0x0u);  // 006345E3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006345E9 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 006345EF jz 0x006346A9
    W32(c.eax, 0x458EC0u);  // 006345F5 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006345FB ret
loc_006345FC:
    if (c.eax > 0x26E8E55u) goto loc_0063465C;  // 00634601 jnbe 0x0063465C
    if (c.eax == 0x26E8E55u) goto loc_00634671;  // 00634603 jz 0x00634671
    if (c.eax == 0x3B40C4u) goto loc_00634671;  // 0063460A jz 0x00634671
    if (c.eax == 0x11452C7u) goto loc_00634623;  // 00634611 jz 0x00634623
    ua = c.eax; ub = 0x1757A0Eu;  // 00634613 cmp eax, 0x1757A0E
    goto loc_0063479B;  // 00634618 jmp 0x0063479B
loc_0063461D:
    if (ua != ub) goto loc_006346A9;  // 0063461D jnz 0x006346A9 (the zero flag of the cmp or test before each way in)
loc_00634623:
    c.eax = R32(c.esp + 0x8u);  // 00634623 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00634629 jz 0x00634631
        W32(c.eax, 0x0u);  // 0063462B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00634631 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00634637 jz 0x0063463F
        W32(c.eax, 0x458E20u);  // 00634639 mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 0063463F mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00634645 jz 0x0063464D
        W32(c.eax, 0x0u);  // 00634647 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0063464D mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 00634653 jz 0x006346A9
    W32(c.eax, 0x458EC0u);  // 00634655 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0063465B ret
loc_0063465C:
    if (c.eax == 0x28E36D6u) goto loc_00634671;  // 00634661 jz 0x00634671
    if (c.eax == 0x2D62A20u) goto loc_00634671;  // 00634668 jz 0x00634671
    ua = c.eax; ub = 0x2F1DFC6u;  // 0063466A cmp eax, 0x2F1DFC6
loc_0063466F:
    if (ua != ub) goto loc_006346A9;  // 0063466F jnz 0x006346A9 (the zero flag of the cmp or test before each way in)
loc_00634671:
    c.eax = R32(c.esp + 0x8u);  // 00634671 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00634677 jz 0x0063467F
        W32(c.eax, 0x11DA60u);  // 00634679 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 0063467F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00634685 jz 0x0063468D
        W32(c.eax, 0x458F30u);  // 00634687 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0063468D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00634693 jz 0x0063469B
        W32(c.eax, 0x11DA70u);  // 00634695 mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 0063469B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 006346A1 jz 0x006346A9
    W32(c.eax, 0x458EC0u);  // 006346A3 mov dword ptr [eax], 0x458EC0
loc_006346A9:
    return Ret(c);  // 006346A9 ret
loc_006346AA:
    if (c.eax > 0x605894Eu) goto loc_00634773;  // 006346AF jnbe 0x00634773
    if (c.eax == 0x605894Eu) goto loc_00634524;  // 006346B5 jz 0x00634524
    if (c.eax > 0x5903940u) goto loc_00634753;  // 006346C0 jnbe 0x00634753
    if (c.eax == 0x5903940u) goto loc_00634671;  // 006346C6 jz 0x00634671
    if (c.eax == 0x4F6B3C6u) goto loc_00634716;  // 006346CD jz 0x00634716
    if (c.eax == 0x5374CC6u) goto loc_00634716;  // 006346D4 jz 0x00634716
    if (c.eax != 0x53FE992u) goto loc_006346A9;  // 006346DB jnz 0x006346A9
    c.eax = R32(c.esp + 0x8u);  // 006346DD mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006346E3 jz 0x006346EB
        W32(c.eax, 0x0u);  // 006346E5 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006346EB mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006346F1 jz 0x006346F9
        W32(c.eax, 0x45E600u);  // 006346F3 mov dword ptr [eax], 0x45E600
    }
    c.eax = R32(c.esp + 0x10u);  // 006346F9 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006346FF jz 0x00634707
        W32(c.eax, 0x0u);  // 00634701 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00634707 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 0063470D jz 0x006346A9
    W32(c.eax, 0x45E660u);  // 0063470F mov dword ptr [eax], 0x45E660
    return Ret(c);  // 00634715 ret
loc_00634716:
    c.eax = R32(c.esp + 0x8u);  // 00634716 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0063471C jz 0x00634724
        W32(c.eax, 0x0u);  // 0063471E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00634724 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0063472A jz 0x00634732
        W32(c.eax, 0x458F30u);  // 0063472C mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00634732 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00634738 jz 0x00634740
        W32(c.eax, 0x0u);  // 0063473A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00634740 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 00634746 jz 0x006346A9
    W32(c.eax, 0x458EC0u);  // 0063474C mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00634752 ret
loc_00634753:
    if (c.eax == 0x5A82FEDu) goto loc_00634671;  // 00634758 jz 0x00634671
    if (c.eax == 0x5C4CEB7u) goto loc_00634524;  // 00634763 jz 0x00634524
    ua = c.eax; ub = 0x5D2529Au;  // 00634769 cmp eax, 0x5D2529A
    goto loc_00635CE6;  // 0063476E jmp 0x00635CE6
loc_00634773:
    if (c.eax > 0x70B8A34u) goto loc_006347DE;  // 00634778 jnbe 0x006347DE
    if (c.eax == 0x70B8A34u) goto loc_00634671;  // 0063477A jz 0x00634671
    if (c.eax == 0x62BEA65u) goto loc_00635CEC;  // 00634785 jz 0x00635CEC
    if (c.eax == 0x6F63273u) goto loc_00634671;  // 00634790 jz 0x00634671
    ua = c.eax; ub = 0x70009E5u;  // 00634796 cmp eax, 0x70009E5
loc_0063479B:
    if (ua != ub) goto loc_006346A9;  // 0063479B jnz 0x006346A9 (the zero flag of the cmp or test before each way in)
loc_006347A1:
    c.eax = R32(c.esp + 0x8u);  // 006347A1 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006347A7 jz 0x006347AF
        W32(c.eax, 0x11DA40u);  // 006347A9 mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 006347AF mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006347B5 jz 0x006347BD
        W32(c.eax, 0x458ED0u);  // 006347B7 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 006347BD mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006347C3 jz 0x006347CB
        W32(c.eax, 0x11DA90u);  // 006347C5 mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 006347CB mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 006347D1 jz 0x006346A9
    W32(c.eax, 0x458EC0u);  // 006347D7 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006347DD ret
loc_006347DE:
    if (c.eax == 0x718B2C3u) goto loc_00634623;  // 006347E3 jz 0x00634623
    ua = c.eax; ub = 0x7355C08u;  // 006347E9 cmp eax, 0x7355C08
    goto loc_0063479B;  // 006347EE jmp 0x0063479B
loc_006347F0:
    if (c.eax > 0xE625B35u) goto loc_006348DA;  // 006347F5 jnbe 0x006348DA
    if (c.eax == 0xE625B35u) goto loc_00634671;  // 006347FB jz 0x00634671
    if (c.eax > 0xBFD0E20u) goto loc_00634898;  // 00634806 jnbe 0x00634898
    if (c.eax == 0xBFD0E20u) goto loc_00634671;  // 0063480C jz 0x00634671
    if (c.eax > 0xAA8C328u) goto loc_00634878;  // 00634817 jnbe 0x00634878
    if (c.eax == 0xAA8C328u) goto loc_00634623;  // 00634819 jz 0x00634623
    if (c.eax == 0x881AAD6u) goto loc_00634671;  // 00634824 jz 0x00634671
    if (c.eax == 0x95A5675u) goto loc_0063483B;  // 0063482F jz 0x0063483B
    ua = c.eax; ub = 0x9D222D1u;  // 00634831 cmp eax, 0x9D222D1
    goto loc_0063466F;  // 00634836 jmp 0x0063466F
loc_0063483B:
    c.eax = R32(c.esp + 0x8u);  // 0063483B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00634841 jz 0x00634849
        W32(c.eax, 0x0u);  // 00634843 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00634849 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0063484F jz 0x00634857
        W32(c.eax, 0x458F30u);  // 00634851 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00634857 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0063485D jz 0x00634865
        W32(c.eax, 0x0u);  // 0063485F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00634865 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 0063486B jz 0x006346A9
    W32(c.eax, 0x458EC0u);  // 00634871 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00634877 ret
loc_00634878:
    if (c.eax == 0xAEDCB08u) goto loc_00635CEC;  // 0063487D jz 0x00635CEC
    if (c.eax == 0xB086F30u) goto loc_00634623;  // 00634888 jz 0x00634623
    ua = c.eax; ub = 0xBC3EFC4u;  // 0063488E cmp eax, 0xBC3EFC4
    goto loc_0063466F;  // 00634893 jmp 0x0063466F
loc_00634898:
    if (c.eax <= 0xD60FB3Du) {  // 0063489D jnbe 0x006348C5
        if (c.eax == 0xD60FB3Du) goto loc_00634BCC;  // 0063489F jz 0x00634BCC
        if (c.eax == 0xC4D3FA0u) goto loc_00635CEC;  // 006348AA jz 0x00635CEC
        if (c.eax == 0xCA29C7Fu) goto loc_00634AAF;  // 006348B5 jz 0x00634AAF
    ua = c.eax; ub = 0xCCEE5C1u;  // 006348BB cmp eax, 0xCCEE5C1
        goto loc_00634AA9;  // 006348C0 jmp 0x00634AA9
    }
    if (c.eax == 0xE22C955u) goto loc_00634671;  // 006348CA jz 0x00634671
    ua = c.eax; ub = 0xE297820u;  // 006348D0 cmp eax, 0xE297820
    goto loc_0063466F;  // 006348D5 jmp 0x0063466F
loc_006348DA:
    if (c.eax <= 0x14B95ADAu) {  // 006348DF jnbe 0x00634971
        if (c.eax == 0x14B95ADAu) goto loc_00634623;  // 006348E5 jz 0x00634623
        if (c.eax <= 0x12993A44u) {  // 006348F0 jnbe 0x00634951
            if (c.eax != 0x12993A44u) {  // 006348F2 jz 0x00634914
                if (c.eax == 0xF865995u) goto loc_00634671;  // 006348F9 jz 0x00634671
                if (c.eax == 0xFC14A52u) goto loc_00634623;  // 00634904 jz 0x00634623
    ua = c.eax; ub = 0xFEDDBEAu;  // 0063490A cmp eax, 0xFEDDBEA
                goto loc_0063466F;  // 0063490F jmp 0x0063466F
            }
            c.eax = R32(c.esp + 0x8u);  // 00634914 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 0063491A jz 0x00634922
                W32(c.eax, 0x0u);  // 0063491C mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00634922 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00634928 jz 0x00634930
                W32(c.eax, 0x45BC20u);  // 0063492A mov dword ptr [eax], 0x45BC20
            }
            c.eax = R32(c.esp + 0x10u);  // 00634930 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00634936 jz 0x0063493E
                W32(c.eax, 0x0u);  // 00634938 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 0063493E mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_006346A9;  // 00634944 jz 0x006346A9
            W32(c.eax, 0x45BC80u);  // 0063494A mov dword ptr [eax], 0x45BC80
            return Ret(c);  // 00634950 ret
        }
        if (c.eax == 0x14264808u) goto loc_006347A1;  // 00634956 jz 0x006347A1
        if (c.eax == 0x142A3D9Eu) goto loc_00635CEC;  // 00634961 jz 0x00635CEC
    ua = c.eax; ub = 0x147BEB00u;  // 00634967 cmp eax, 0x147BEB00
        goto loc_0063466F;  // 0063496C jmp 0x0063466F
    }
    if (c.eax <= 0x16E6CF7Eu) {  // 00634976 jnbe 0x0063499E
        if (c.eax == 0x16E6CF7Eu) goto loc_00635CEC;  // 00634978 jz 0x00635CEC
        if (c.eax == 0x16246D58u) goto loc_00634671;  // 00634983 jz 0x00634671
        if (c.eax == 0x1666E7CFu) goto loc_006347A1;  // 0063498E jz 0x006347A1
    ua = c.eax; ub = 0x166FE566u;  // 00634994 cmp eax, 0x166FE566
        goto loc_0063479B;  // 00634999 jmp 0x0063479B
    }
    if (c.eax == 0x17138232u) goto loc_00635CEC;  // 006349A3 jz 0x00635CEC
    ua = c.eax; ub = 0x1751689Cu;  // 006349A9 cmp eax, 0x1751689C
    goto loc_0063466F;  // 006349AE jmp 0x0063466F
loc_006349B3:
    if (c.eax > 0x22CB4CDDu) goto loc_00634B84;  // 006349B8 jnbe 0x00634B84
    if (c.eax == 0x22CB4CDDu) goto loc_00635CEC;  // 006349BE jz 0x00635CEC
    if (c.eax > 0x1E0D2E88u) goto loc_00634AEC;  // 006349C9 jnbe 0x00634AEC
    if (c.eax == 0x1E0D2E88u) goto loc_00635CEC;  // 006349CF jz 0x00635CEC
    if (c.eax <= 0x19A3D654u) {  // 006349DA jnbe 0x00634A6C
        if (c.eax == 0x19A3D654u) goto loc_00634623;  // 006349E0 jz 0x00634623
        if (c.eax <= 0x185DADCAu) {  // 006349EB jnbe 0x00634A4C
            if (c.eax == 0x185DADCAu) goto loc_00634623;  // 006349ED jz 0x00634623
            if (c.eax != 0x1791F035u) {  // 006349F8 jz 0x00634A0F
                if (c.eax == 0x17930C9Cu) goto loc_00634524;  // 006349FF jz 0x00634524
    ua = c.eax; ub = 0x185CAC5Bu;  // 00634A05 cmp eax, 0x185CAC5B
                goto loc_0063466F;  // 00634A0A jmp 0x0063466F
            }
            c.eax = R32(c.esp + 0x8u);  // 00634A0F mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00634A15 jz 0x00634A1D
                W32(c.eax, 0x0u);  // 00634A17 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00634A1D mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00634A23 jz 0x00634A2B
                W32(c.eax, 0x45E150u);  // 00634A25 mov dword ptr [eax], 0x45E150
            }
            c.eax = R32(c.esp + 0x10u);  // 00634A2B mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00634A31 jz 0x00634A39
                W32(c.eax, 0x0u);  // 00634A33 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00634A39 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_006346A9;  // 00634A3F jz 0x006346A9
            W32(c.eax, 0x45E330u);  // 00634A45 mov dword ptr [eax], 0x45E330
            return Ret(c);  // 00634A4B ret
        }
        if (c.eax == 0x18B0887Bu) goto loc_00634623;  // 00634A51 jz 0x00634623
        if (c.eax == 0x18CD6AF8u) goto loc_00634671;  // 00634A5C jz 0x00634671
    ua = c.eax; ub = 0x19738AF8u;  // 00634A62 cmp eax, 0x19738AF8
        goto loc_0063461D;  // 00634A67 jmp 0x0063461D
    }
    if (c.eax <= 0x1CC76848u) {  // 00634A71 jnbe 0x00634A99
        if (c.eax == 0x1CC76848u) goto loc_00635CEC;  // 00634A73 jz 0x00635CEC
        if (c.eax == 0x1A7E7545u) goto loc_00635CEC;  // 00634A7E jz 0x00635CEC
        if (c.eax == 0x1AA720D8u) goto loc_00634671;  // 00634A89 jz 0x00634671
    ua = c.eax; ub = 0x1CC418A4u;  // 00634A8F cmp eax, 0x1CC418A4
        goto loc_00635CE6;  // 00634A94 jmp 0x00635CE6
    }
    if (c.eax == 0x1CCAAAF3u) goto loc_00634671;  // 00634A9E jz 0x00634671
    ua = c.eax; ub = 0x1DE0C645u;  // 00634AA4 cmp eax, 0x1DE0C645
loc_00634AA9:
    if (ua != ub) goto loc_006346A9;  // 00634AA9 jnz 0x006346A9 (the zero flag of the cmp or test before each way in)
loc_00634AAF:
    c.eax = R32(c.esp + 0x8u);  // 00634AAF mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00634AB5 jz 0x00634ABD
        W32(c.eax, 0x0u);  // 00634AB7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00634ABD mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00634AC3 jz 0x00634ACB
        W32(c.eax, 0x458F30u);  // 00634AC5 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00634ACB mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00634AD1 jz 0x00634AD9
        W32(c.eax, 0x0u);  // 00634AD3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00634AD9 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 00634ADF jz 0x006346A9
    W32(c.eax, 0x458EC0u);  // 00634AE5 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00634AEB ret
loc_00634AEC:
    if (c.eax <= 0x2181000Bu) {  // 00634AF1 jnbe 0x00634B42
        if (c.eax == 0x2181000Bu) goto loc_00634AAF;  // 00634AF3 jz 0x00634AAF
        if (c.eax <= 0x1FBF2135u) {  // 00634AFA jnbe 0x00634B22
            if (c.eax == 0x1FBF2135u) goto loc_00635CEC;  // 00634AFC jz 0x00635CEC
            if (c.eax == 0x1E46F957u) goto loc_00634623;  // 00634B07 jz 0x00634623
            if (c.eax == 0x1EA97196u) goto loc_00634623;  // 00634B12 jz 0x00634623
    ua = c.eax; ub = 0x1EE3F374u;  // 00634B18 cmp eax, 0x1EE3F374
            goto loc_0063466F;  // 00634B1D jmp 0x0063466F
        }
        if (c.eax == 0x20B11EFCu) goto loc_00634671;  // 00634B27 jz 0x00634671
        if (c.eax == 0x210B183Cu) goto loc_00635CEC;  // 00634B32 jz 0x00635CEC
    ua = c.eax; ub = 0x217D7784u;  // 00634B38 cmp eax, 0x217D7784
        goto loc_0063461D;  // 00634B3D jmp 0x0063461D
    }
    if (c.eax <= 0x227464A0u) {  // 00634B47 jnbe 0x00634B6F
        if (c.eax == 0x227464A0u) goto loc_00634671;  // 00634B49 jz 0x00634671
        if (c.eax == 0x22282CA0u) goto loc_00635CEC;  // 00634B54 jz 0x00635CEC
        if (c.eax == 0x2263CE3Du) goto loc_00634671;  // 00634B5F jz 0x00634671
    ua = c.eax; ub = 0x2266F963u;  // 00634B65 cmp eax, 0x2266F963
        goto loc_0063466F;  // 00634B6A jmp 0x0063466F
    }
    if (c.eax == 0x22950D34u) goto loc_00635CEC;  // 00634B74 jz 0x00635CEC
    ua = c.eax; ub = 0x2297B461u;  // 00634B7A cmp eax, 0x2297B461
    goto loc_0063479B;  // 00634B7F jmp 0x0063479B
loc_00634B84:
    if (c.eax > 0x2AFA5406u) goto loc_00634C67;  // 00634B89 jnbe 0x00634C67
    if (c.eax == 0x2AFA5406u) goto loc_00634AAF;  // 00634B8F jz 0x00634AAF
    if (c.eax > 0x27CC2178u) goto loc_00634C29;  // 00634B9A jnbe 0x00634C29
    if (c.eax == 0x27CC2178u) goto loc_00634BCC;  // 00634BA0 jz 0x00634BCC
    if (c.eax > 0x257ACBA4u) goto loc_00634C09;  // 00634BA7 jnbe 0x00634C09
    if (c.eax == 0x257ACBA4u) goto loc_00634671;  // 00634BA9 jz 0x00634671
    if (c.eax == 0x230139DEu) goto loc_00634582;  // 00634BB4 jz 0x00634582
    if (c.eax == 0x236FC839u) goto loc_00634BCC;  // 00634BBF jz 0x00634BCC
    ua = c.eax; ub = 0x23FC6ED4u;  // 00634BC1 cmp eax, 0x23FC6ED4
loc_00634BC6:
    if (ua != ub) goto loc_006346A9;  // 00634BC6 jnz 0x006346A9 (the zero flag of the cmp or test before each way in)
loc_00634BCC:
    c.eax = R32(c.esp + 0x8u);  // 00634BCC mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00634BD2 jz 0x00634BDA
        W32(c.eax, 0x0u);  // 00634BD4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00634BDA mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00634BE0 jz 0x00634BE8
        W32(c.eax, 0x458F30u);  // 00634BE2 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00634BE8 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00634BEE jz 0x00634BF6
        W32(c.eax, 0x0u);  // 00634BF0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00634BF6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 00634BFC jz 0x006346A9
    W32(c.eax, 0x458EC0u);  // 00634C02 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00634C08 ret
loc_00634C09:
    if (c.eax == 0x25BF26C6u) goto loc_006347A1;  // 00634C0E jz 0x006347A1
    if (c.eax == 0x262B2A4Bu) goto loc_00634623;  // 00634C19 jz 0x00634623
    ua = c.eax; ub = 0x2663B762u;  // 00634C1F cmp eax, 0x2663B762
    goto loc_0063466F;  // 00634C24 jmp 0x0063466F
loc_00634C29:
    if (c.eax <= 0x28667A5Bu) {  // 00634C2E jnbe 0x00634C52
        if (c.eax == 0x28667A5Bu) goto loc_00634BCC;  // 00634C30 jz 0x00634BCC
        if (c.eax == 0x27ED5A85u) goto loc_00634671;  // 00634C37 jz 0x00634671
        if (c.eax == 0x27F6BBD8u) goto loc_00634671;  // 00634C42 jz 0x00634671
    ua = c.eax; ub = 0x2861269Au;  // 00634C48 cmp eax, 0x2861269A
        goto loc_0063466F;  // 00634C4D jmp 0x0063466F
    }
    if (c.eax == 0x28CE30A6u) goto loc_00635CEC;  // 00634C57 jz 0x00635CEC
    ua = c.eax; ub = 0x2A11980Eu;  // 00634C5D cmp eax, 0x2A11980E
    goto loc_00635CE6;  // 00634C62 jmp 0x00635CE6
loc_00634C67:
    if (c.eax <= 0x2EBDBC24u) {  // 00634C6C jnbe 0x00634CFE
        if (c.eax == 0x2EBDBC24u) goto loc_00634671;  // 00634C72 jz 0x00634671
        if (c.eax <= 0x2D4A70B5u) {  // 00634C7D jnbe 0x00634CDE
            if (c.eax == 0x2D4A70B5u) goto loc_006347A1;  // 00634C7F jz 0x006347A1
            if (c.eax != 0x2CD69A2Au) {  // 00634C8A jz 0x00634CA1
                if (c.eax == 0x2CD7FBD6u) goto loc_00634582;  // 00634C91 jz 0x00634582
    ua = c.eax; ub = 0x2CDBAAD4u;  // 00634C97 cmp eax, 0x2CDBAAD4
                goto loc_0063461D;  // 00634C9C jmp 0x0063461D
            }
            c.eax = R32(c.esp + 0x8u);  // 00634CA1 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00634CA7 jz 0x00634CAF
                W32(c.eax, 0x0u);  // 00634CA9 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00634CAF mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00634CB5 jz 0x00634CBD
                W32(c.eax, 0x45E270u);  // 00634CB7 mov dword ptr [eax], 0x45E270
            }
            c.eax = R32(c.esp + 0x10u);  // 00634CBD mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00634CC3 jz 0x00634CCB
                W32(c.eax, 0x0u);  // 00634CC5 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00634CCB mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_006346A9;  // 00634CD1 jz 0x006346A9
            W32(c.eax, 0x45E330u);  // 00634CD7 mov dword ptr [eax], 0x45E330
            return Ret(c);  // 00634CDD ret
        }
        if (c.eax == 0x2D7DB3F6u) goto loc_00634582;  // 00634CE3 jz 0x00634582
        if (c.eax == 0x2DAE9972u) goto loc_00635CEC;  // 00634CEE jz 0x00635CEC
    ua = c.eax; ub = 0x2DF5BA35u;  // 00634CF4 cmp eax, 0x2DF5BA35
        goto loc_0063466F;  // 00634CF9 jmp 0x0063466F
    }
    if (c.eax <= 0x2F66B4D8u) {  // 00634D03 jnbe 0x00634D69
        if (c.eax == 0x2F66B4D8u) goto loc_00634671;  // 00634D05 jz 0x00634671
        if (c.eax == 0x2EECEFB8u) goto loc_00634623;  // 00634D10 jz 0x00634623
        if (c.eax == 0x2F2D9764u) goto loc_00634671;  // 00634D1B jz 0x00634671
        if (c.eax != 0x2F31323Bu) goto loc_006346A9;  // 00634D26 jnz 0x006346A9
        c.eax = R32(c.esp + 0x8u);  // 00634D2C mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00634D32 jz 0x00634D3A
            W32(c.eax, 0x0u);  // 00634D34 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00634D3A mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00634D40 jz 0x00634D48
            W32(c.eax, 0x458F30u);  // 00634D42 mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 00634D48 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00634D4E jz 0x00634D56
            W32(c.eax, 0x0u);  // 00634D50 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00634D56 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_006346A9;  // 00634D5C jz 0x006346A9
        W32(c.eax, 0x458EC0u);  // 00634D62 mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 00634D68 ret
    }
    if (c.eax == 0x2F68C7A5u) goto loc_00634BCC;  // 00634D6E jz 0x00634BCC
    ua = c.eax; ub = 0x30248704u;  // 00634D74 cmp eax, 0x30248704
    goto loc_0063457C;  // 00634D79 jmp 0x0063457C
loc_00634D7E:
    if (c.eax > 0x644536D0u) goto loc_00635075;  // 00634D83 jnbe 0x00635075
    if (c.eax == 0x644536D0u) goto loc_00634671;  // 00634D89 jz 0x00634671
    if (c.eax <= 0x4C5A47B9u) {  // 00634D94 jnbe 0x00634EEF
        if (c.eax == 0x4C5A47B9u) goto loc_00634671;  // 00634D9A jz 0x00634671
        if (c.eax <= 0x3DBA7DEAu) {  // 00634DA5 jnbe 0x00634E53
            if (c.eax == 0x3DBA7DEAu) goto loc_006347A1;  // 00634DAB jz 0x006347A1
            if (c.eax <= 0x35EE66AFu) {  // 00634DB6 jnbe 0x00634E0B
                if (c.eax == 0x35EE66AFu) goto loc_006347A1;  // 00634DB8 jz 0x006347A1
                if (c.eax <= 0x33227998u) {  // 00634DC3 jnbe 0x00634DEB
                    if (c.eax == 0x33227998u) goto loc_00634623;  // 00634DC5 jz 0x00634623
                    if (c.eax == 0x32222D6Eu) goto loc_00634671;  // 00634DD0 jz 0x00634671
                    if (c.eax == 0x32292CF8u) goto loc_00634671;  // 00634DDB jz 0x00634671
    ua = c.eax; ub = 0x33197128u;  // 00634DE1 cmp eax, 0x33197128
                    goto loc_00635CE6;  // 00634DE6 jmp 0x00635CE6
                }
                if (c.eax == 0x33A4EA6Cu) goto loc_00634671;  // 00634DF0 jz 0x00634671
                if (c.eax == 0x34314719u) goto loc_00634623;  // 00634DFB jz 0x00634623
    ua = c.eax; ub = 0x358AD77Bu;  // 00634E01 cmp eax, 0x358AD77B
                goto loc_00634AA9;  // 00634E06 jmp 0x00634AA9
            }
            if (c.eax <= 0x3873520Au) {  // 00634E10 jnbe 0x00634E3E
                if (c.eax == 0x3873520Au) goto loc_006347A1;  // 00634E12 jz 0x006347A1
                if (c.eax == 0x35F3ABC6u) goto loc_00635CEC;  // 00634E1D jz 0x00635CEC
                if (c.eax == 0x380A75C4u) goto loc_00634671;  // 00634E28 jz 0x00634671
                if (c.eax != 0x384AD510u) goto loc_006346A9;  // 00634E33 jnz 0x006346A9
                goto loc_0063483B;  // 00634E39 jmp 0x0063483B
            }
            if (c.eax == 0x3BFCF651u) goto loc_00635CEC;  // 00634E43 jz 0x00635CEC
    ua = c.eax; ub = 0x3D130364u;  // 00634E49 cmp eax, 0x3D130364
            goto loc_0063457C;  // 00634E4E jmp 0x0063457C
        }
        if (c.eax <= 0x46861906u) {  // 00634E58 jnbe 0x00634EAD
            if (c.eax == 0x46861906u) goto loc_00635CEC;  // 00634E5A jz 0x00635CEC
            if (c.eax <= 0x4225D5C5u) {  // 00634E65 jnbe 0x00634E8D
                if (c.eax == 0x4225D5C5u) goto loc_00634BCC;  // 00634E67 jz 0x00634BCC
                if (c.eax == 0x3FD9BE84u) goto loc_00634AAF;  // 00634E72 jz 0x00634AAF
                if (c.eax == 0x41A569D7u) goto loc_006347A1;  // 00634E7D jz 0x006347A1
    ua = c.eax; ub = 0x41A849D7u;  // 00634E83 cmp eax, 0x41A849D7
                goto loc_00635CE6;  // 00634E88 jmp 0x00635CE6
            }
            if (c.eax == 0x42F377F3u) goto loc_00634AAF;  // 00634E92 jz 0x00634AAF
            if (c.eax == 0x434381BDu) goto loc_006345BF;  // 00634E9D jz 0x006345BF
    ua = c.eax; ub = 0x460BF109u;  // 00634EA3 cmp eax, 0x460BF109
            goto loc_0063466F;  // 00634EA8 jmp 0x0063466F
        }
        if (c.eax <= 0x4AF51227u) {  // 00634EB2 jnbe 0x00634EDA
            if (c.eax == 0x4AF51227u) goto loc_00634671;  // 00634EB4 jz 0x00634671
            if (c.eax == 0x474F5086u) goto loc_00634716;  // 00634EBF jz 0x00634716
            if (c.eax == 0x484FD687u) goto loc_00634671;  // 00634ECA jz 0x00634671
    ua = c.eax; ub = 0x4A3B5A6Cu;  // 00634ED0 cmp eax, 0x4A3B5A6C
            goto loc_0063466F;  // 00634ED5 jmp 0x0063466F
        }
        if (c.eax == 0x4B1FAFE5u) goto loc_00634671;  // 00634EDF jz 0x00634671
    ua = c.eax; ub = 0x4C202FDEu;  // 00634EE5 cmp eax, 0x4C202FDE
        goto loc_0063461D;  // 00634EEA jmp 0x0063461D
    }
    if (c.eax > 0x55576ED6u) goto loc_00634FD9;  // 00634EF4 jnbe 0x00634FD9
    if (c.eax == 0x55576ED6u) goto loc_00635CEC;  // 00634EFA jz 0x00635CEC
    if (c.eax > 0x512D9463u) goto loc_00634F97;  // 00634F05 jnbe 0x00634F97
    if (c.eax == 0x512D9463u) goto loc_00634F5A;  // 00634F0B jz 0x00634F5A
    if (c.eax <= 0x4D917BA7u) {  // 00634F12 jnbe 0x00634F3A
        if (c.eax == 0x4D917BA7u) goto loc_00634671;  // 00634F14 jz 0x00634671
        if (c.eax == 0x4C7E3571u) goto loc_00634671;  // 00634F1F jz 0x00634671
        if (c.eax == 0x4C9E9556u) goto loc_00634BCC;  // 00634F2A jz 0x00634BCC
    ua = c.eax; ub = 0x4CED49F6u;  // 00634F30 cmp eax, 0x4CED49F6
        goto loc_0063451E;  // 00634F35 jmp 0x0063451E
    }
    if (c.eax == 0x4DE32B74u) goto loc_00634AAF;  // 00634F3F jz 0x00634AAF
    if (c.eax == 0x4F7C0A56u) goto loc_00635972;  // 00634F4A jz 0x00635972
    ua = c.eax; ub = 0x4FCF92F3u;  // 00634F50 cmp eax, 0x4FCF92F3
    goto loc_0063604C;  // 00634F55 jmp 0x0063604C
loc_00634F5A:
    c.eax = R32(c.esp + 0x8u);  // 00634F5A mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00634F60 jz 0x00634F68
        W32(c.eax, 0x0u);  // 00634F62 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00634F68 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00634F6E jz 0x00634F76
        W32(c.eax, 0x45E1B0u);  // 00634F70 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 00634F76 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00634F7C jz 0x00634F84
        W32(c.eax, 0x0u);  // 00634F7E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00634F84 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 00634F8A jz 0x006346A9
    W32(c.eax, 0x45E330u);  // 00634F90 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00634F96 ret
loc_00634F97:
    if (c.eax <= 0x552CFCABu) {  // 00634F9C jnbe 0x00634FC4
        if (c.eax == 0x552CFCABu) goto loc_00634623;  // 00634F9E jz 0x00634623
        if (c.eax == 0x515816FAu) goto loc_006347A1;  // 00634FA9 jz 0x006347A1
        if (c.eax == 0x521B4BF0u) goto loc_00634671;  // 00634FB4 jz 0x00634671
    ua = c.eax; ub = 0x54E90118u;  // 00634FBA cmp eax, 0x54E90118
        goto loc_0063466F;  // 00634FBF jmp 0x0063466F
    }
    if (c.eax == 0x5553515Du) goto loc_00634BCC;  // 00634FC9 jz 0x00634BCC
    ua = c.eax; ub = 0x555635D6u;  // 00634FCF cmp eax, 0x555635D6
    goto loc_00635CE6;  // 00634FD4 jmp 0x00635CE6
loc_00634FD9:
    if (c.eax <= 0x60046515u) {  // 00634FDE jnbe 0x00635033
        if (c.eax == 0x60046515u) goto loc_00634671;  // 00634FE0 jz 0x00634671
        if (c.eax <= 0x59CB9DD1u) {  // 00634FEB jnbe 0x00635013
            if (c.eax == 0x59CB9DD1u) goto loc_00634AAF;  // 00634FED jz 0x00634AAF
            if (c.eax == 0x56AED3DAu) goto loc_00634671;  // 00634FF8 jz 0x00634671
            if (c.eax == 0x58489939u) goto loc_00635CEC;  // 00635003 jz 0x00635CEC
    ua = c.eax; ub = 0x599FDCF6u;  // 00635009 cmp eax, 0x599FDCF6
            goto loc_0063466F;  // 0063500E jmp 0x0063466F
        }
        if (c.eax == 0x5CD3D8B8u) goto loc_00634671;  // 00635018 jz 0x00634671
        if (c.eax == 0x5E1A2A0Cu) goto loc_00634671;  // 00635023 jz 0x00634671
    ua = c.eax; ub = 0x5F01D656u;  // 00635029 cmp eax, 0x5F01D656
        goto loc_0063466F;  // 0063502E jmp 0x0063466F
    }
    if (c.eax <= 0x60D7DF22u) {  // 00635038 jnbe 0x00635060
        if (c.eax == 0x60D7DF22u) goto loc_00634671;  // 0063503A jz 0x00634671
        if (c.eax == 0x602384D4u) goto loc_00634623;  // 00635045 jz 0x00634623
        if (c.eax == 0x6067ECE3u) goto loc_00634671;  // 00635050 jz 0x00634671
    ua = c.eax; ub = 0x60A41C54u;  // 00635056 cmp eax, 0x60A41C54
        goto loc_0063466F;  // 0063505B jmp 0x0063466F
    }
    if (c.eax == 0x62271501u) goto loc_00634671;  // 00635065 jz 0x00634671
    ua = c.eax; ub = 0x629AFC27u;  // 0063506B cmp eax, 0x629AFC27
    goto loc_0063466F;  // 00635070 jmp 0x0063466F
loc_00635075:
    if (c.eax > 0x75545F54u) goto loc_00635250;  // 0063507A jnbe 0x00635250
    if (c.eax == 0x75545F54u) goto loc_00635CEC;  // 00635080 jz 0x00635CEC
    if (c.eax <= 0x6C6AD902u) {  // 0063508B jnbe 0x0063516C
        if (c.eax == 0x6C6AD902u) goto loc_00634524;  // 00635091 jz 0x00634524
        if (c.eax <= 0x677E856Bu) {  // 0063509C jnbe 0x006350F1
            if (c.eax == 0x677E856Bu) goto loc_00634F5A;  // 0063509E jz 0x00634F5A
            if (c.eax <= 0x6671D055u) {  // 006350A9 jnbe 0x006350D1
                if (c.eax == 0x6671D055u) goto loc_00634BCC;  // 006350AB jz 0x00634BCC
                if (c.eax == 0x64D387A6u) goto loc_00635CEC;  // 006350B6 jz 0x00635CEC
                if (c.eax == 0x65637EE2u) goto loc_00636052;  // 006350C1 jz 0x00636052
    ua = c.eax; ub = 0x662486E7u;  // 006350C7 cmp eax, 0x662486E7
                goto loc_0063466F;  // 006350CC jmp 0x0063466F
            }
            if (c.eax == 0x66973BEEu) goto loc_00634582;  // 006350D6 jz 0x00634582
            if (c.eax == 0x66A44409u) goto loc_00634582;  // 006350E1 jz 0x00634582
    ua = c.eax; ub = 0x66DB43F0u;  // 006350E7 cmp eax, 0x66DB43F0
            goto loc_0063479B;  // 006350EC jmp 0x0063479B
        }
        if (c.eax <= 0x6BD99ABBu) {  // 006350F6 jnbe 0x00635157
            if (c.eax != 0x6BD99ABBu) {  // 006350F8 jz 0x0063511A
                if (c.eax == 0x682EA6E9u) goto loc_00634582;  // 006350FF jz 0x00634582
                if (c.eax == 0x6937C3B9u) goto loc_006347A1;  // 0063510A jz 0x006347A1
    ua = c.eax; ub = 0x6A80EC39u;  // 00635110 cmp eax, 0x6A80EC39
                goto loc_0063479B;  // 00635115 jmp 0x0063479B
            }
            c.eax = R32(c.esp + 0x8u);  // 0063511A mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00635120 jz 0x00635128
                W32(c.eax, 0x0u);  // 00635122 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00635128 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 0063512E jz 0x00635136
                W32(c.eax, 0x458F30u);  // 00635130 mov dword ptr [eax], 0x458F30
            }
            c.eax = R32(c.esp + 0x10u);  // 00635136 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 0063513C jz 0x00635144
                W32(c.eax, 0x0u);  // 0063513E mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00635144 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_006346A9;  // 0063514A jz 0x006346A9
            W32(c.eax, 0x458EC0u);  // 00635150 mov dword ptr [eax], 0x458EC0
            return Ret(c);  // 00635156 ret
        }
        if (c.eax == 0x6C663E5Fu) goto loc_006347A1;  // 0063515C jz 0x006347A1
    ua = c.eax; ub = 0x6C663F49u;  // 00635162 cmp eax, 0x6C663F49
        goto loc_0063479B;  // 00635167 jmp 0x0063479B
    }
    if (c.eax > 0x703296F4u) goto loc_0063520E;  // 00635171 jnbe 0x0063520E
    if (c.eax == 0x703296F4u) goto loc_006347A1;  // 00635177 jz 0x006347A1
    if (c.eax <= 0x6E62EEDDu) {  // 00635182 jnbe 0x006351B0
        if (c.eax == 0x6E62EEDDu) goto loc_006347A1;  // 00635184 jz 0x006347A1
        if (c.eax == 0x6CFAD87Au) goto loc_00635CEC;  // 0063518F jz 0x00635CEC
        if (c.eax == 0x6D482943u) goto loc_00635CEC;  // 0063519A jz 0x00635CEC
        if (c.eax != 0x6DCB7C56u) goto loc_006346A9;  // 006351A5 jnz 0x006346A9
        goto loc_00634716;  // 006351AB jmp 0x00634716
    }
    if (c.eax == 0x6E688ECDu) goto loc_00634BCC;  // 006351B5 jz 0x00634BCC
    if (c.eax == 0x6F631B0Eu) goto loc_00634AAF;  // 006351C0 jz 0x00634AAF
    ua = c.eax; ub = 0x6FF72745u;  // 006351C6 cmp eax, 0x6FF72745
loc_006351CB:
    if (ua != ub) goto loc_006346A9;  // 006351CB jnz 0x006346A9 (the zero flag of the cmp or test before each way in)
loc_006351D1:
    c.eax = R32(c.esp + 0x8u);  // 006351D1 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006351D7 jz 0x006351DF
        W32(c.eax, 0x0u);  // 006351D9 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006351DF mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006351E5 jz 0x006351ED
        W32(c.eax, 0x458E40u);  // 006351E7 mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 006351ED mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006351F3 jz 0x006351FB
        W32(c.eax, 0x0u);  // 006351F5 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006351FB mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 00635201 jz 0x006346A9
    W32(c.eax, 0x458F20u);  // 00635207 mov dword ptr [eax], 0x458F20
    return Ret(c);  // 0063520D ret
loc_0063520E:
    if (c.eax <= 0x72E59FFDu) {  // 00635213 jnbe 0x0063523B
        if (c.eax == 0x72E59FFDu) goto loc_00634AAF;  // 00635215 jz 0x00634AAF
        if (c.eax == 0x70C2E5BBu) goto loc_00634671;  // 00635220 jz 0x00634671
        if (c.eax == 0x7212D405u) goto loc_00634671;  // 0063522B jz 0x00634671
    ua = c.eax; ub = 0x7212D513u;  // 00635231 cmp eax, 0x7212D513
        goto loc_0063466F;  // 00635236 jmp 0x0063466F
    }
    if (c.eax == 0x73623F0Du) goto loc_00634671;  // 00635240 jz 0x00634671
    ua = c.eax; ub = 0x747CDE6Cu;  // 00635246 cmp eax, 0x747CDE6C
    goto loc_0063466F;  // 0063524B jmp 0x0063466F
loc_00635250:
    if (c.eax <= 0x7A6BF1DDu) {  // 00635255 jnbe 0x006352FD
        if (c.eax == 0x7A6BF1DDu) goto loc_00635CEC;  // 0063525B jz 0x00635CEC
        if (c.eax <= 0x77749BE9u) {  // 00635266 jnbe 0x006352BB
            if (c.eax == 0x77749BE9u) goto loc_00634671;  // 00635268 jz 0x00634671
            if (c.eax <= 0x764918AEu) {  // 00635273 jnbe 0x0063529B
                if (c.eax == 0x764918AEu) goto loc_00634AAF;  // 00635275 jz 0x00634AAF
                if (c.eax == 0x7599373Du) goto loc_00634671;  // 00635280 jz 0x00634671
                if (c.eax == 0x75C85F71u) goto loc_00634623;  // 0063528B jz 0x00634623
    ua = c.eax; ub = 0x75F8CAEAu;  // 00635291 cmp eax, 0x75F8CAEA
                goto loc_00635CE6;  // 00635296 jmp 0x00635CE6
            }
            if (c.eax == 0x766FE577u) goto loc_006347A1;  // 006352A0 jz 0x006347A1
            if (c.eax == 0x77123C0Fu) goto loc_00634671;  // 006352AB jz 0x00634671
    ua = c.eax; ub = 0x77123D19u;  // 006352B1 cmp eax, 0x77123D19
            goto loc_0063466F;  // 006352B6 jmp 0x0063466F
        }
        if (c.eax <= 0x78063481u) {  // 006352C0 jnbe 0x006352E8
            if (c.eax == 0x78063481u) goto loc_00634671;  // 006352C2 jz 0x00634671
            if (c.eax == 0x7790B9A1u) goto loc_00634671;  // 006352CD jz 0x00634671
            if (c.eax == 0x77C745B5u) goto loc_006347A1;  // 006352D8 jz 0x006347A1
    ua = c.eax; ub = 0x77F1E6FAu;  // 006352DE cmp eax, 0x77F1E6FA
            goto loc_0063466F;  // 006352E3 jmp 0x0063466F
        }
        if (c.eax == 0x788065EBu) goto loc_00634623;  // 006352ED jz 0x00634623
    ua = c.eax; ub = 0x7954A99Eu;  // 006352F3 cmp eax, 0x7954A99E
        goto loc_0063466F;  // 006352F8 jmp 0x0063466F
    }
    if (c.eax <= 0x7F3C9F90u) {  // 00635302 jnbe 0x00635357
        if (c.eax == 0x7F3C9F90u) goto loc_00634671;  // 00635304 jz 0x00634671
        if (c.eax <= 0x7B74EA2Fu) {  // 0063530F jnbe 0x00635337
            if (c.eax == 0x7B74EA2Fu) goto loc_00634671;  // 00635311 jz 0x00634671
            if (c.eax == 0x7AB1FDF4u) goto loc_00634671;  // 0063531C jz 0x00634671
            if (c.eax == 0x7AEB941Au) goto loc_006351D1;  // 00635327 jz 0x006351D1
    ua = c.eax; ub = 0x7B1E85BAu;  // 0063532D cmp eax, 0x7B1E85BA
            goto loc_0063466F;  // 00635332 jmp 0x0063466F
        }
        if (c.eax == 0x7BC62F6Eu) goto loc_00634AAF;  // 0063533C jz 0x00634AAF
        if (c.eax == 0x7C52AC8Eu) goto loc_00635CEC;  // 00635347 jz 0x00635CEC
    ua = c.eax; ub = 0x7D9F2C49u;  // 0063534D cmp eax, 0x7D9F2C49
        goto loc_00634BC6;  // 00635352 jmp 0x00634BC6
    }
    if (c.eax <= 0x8064B64Fu) {  // 0063535C jnbe 0x00635384
        if (c.eax == 0x8064B64Fu) goto loc_00635CEC;  // 0063535E jz 0x00635CEC
        if (c.eax == 0x7FA1FC35u) goto loc_00634671;  // 00635369 jz 0x00634671
        if (c.eax == 0x8007A3D3u) goto loc_00635CEC;  // 00635374 jz 0x00635CEC
    ua = c.eax; ub = 0x8035694Du;  // 0063537A cmp eax, 0x8035694D
        goto loc_00635CE6;  // 0063537F jmp 0x00635CE6
    }
    if (c.eax == 0x80658B23u) goto loc_00634671;  // 00635389 jz 0x00634671
    ua = c.eax; ub = 0x807116C4u;  // 0063538F cmp eax, 0x807116C4
    goto loc_0063479B;  // 00635394 jmp 0x0063479B
loc_00635399:
    if (c.eax > 0xB8EAFADDu) goto loc_006359C4;  // 0063539E jnbe 0x006359C4
    if (c.eax == 0xB8EAFADDu) goto loc_00635CEC;  // 006353A4 jz 0x00635CEC
    if (c.eax <= 0x9CAD0B77u) {  // 006353AF jnbe 0x00635669
        if (c.eax == 0x9CAD0B77u) goto loc_00634671;  // 006353B5 jz 0x00634671
        if (c.eax <= 0x8D68BAE9u) {  // 006353C0 jnbe 0x00635520
            if (c.eax == 0x8D68BAE9u) goto loc_00634623;  // 006353C6 jz 0x00634623
            if (c.eax <= 0x8473DD9Du) {  // 006353D1 jnbe 0x00635484
                if (c.eax == 0x8473DD9Du) goto loc_00634671;  // 006353D7 jz 0x00634671
                if (c.eax <= 0x81EA0DD3u) {  // 006353E2 jnbe 0x00635437
                    if (c.eax == 0x81EA0DD3u) goto loc_00635CEC;  // 006353E4 jz 0x00635CEC
                    if (c.eax <= 0x810BB259u) {  // 006353EF jnbe 0x00635417
                        if (c.eax == 0x810BB259u) goto loc_00634671;  // 006353F1 jz 0x00634671
                        if (c.eax == 0x80CAB64Fu) goto loc_00634671;  // 006353FC jz 0x00634671
                        if (c.eax == 0x81047339u) goto loc_00635CEC;  // 00635407 jz 0x00635CEC
    ua = c.eax; ub = 0x8109A0A9u;  // 0063540D cmp eax, 0x8109A0A9
                        goto loc_0063466F;  // 00635412 jmp 0x0063466F
                    }
                    if (c.eax == 0x8135A338u) goto loc_00634671;  // 0063541C jz 0x00634671
                    if (c.eax == 0x8166D37Cu) goto loc_006347A1;  // 00635427 jz 0x006347A1
    ua = c.eax; ub = 0x8177124Fu;  // 0063542D cmp eax, 0x8177124F
                    goto loc_0063466F;  // 00635432 jmp 0x0063466F
                }
                if (c.eax <= 0x838D6A89u) {  // 0063543C jnbe 0x00635464
                    if (c.eax == 0x838D6A89u) goto loc_006347A1;  // 0063543E jz 0x006347A1
                    if (c.eax == 0x81F1FDCBu) goto loc_00634AAF;  // 00635449 jz 0x00634AAF
                    if (c.eax == 0x828396C6u) goto loc_00634524;  // 00635454 jz 0x00634524
    ua = c.eax; ub = 0x83048760u;  // 0063545A cmp eax, 0x83048760
                    goto loc_00635CE6;  // 0063545F jmp 0x00635CE6
                }
                if (c.eax == 0x83CCAF2Au) goto loc_00634623;  // 00635469 jz 0x00634623
                if (c.eax == 0x846E35F4u) goto loc_00634671;  // 00635474 jz 0x00634671
    ua = c.eax; ub = 0x846E4EEAu;  // 0063547A cmp eax, 0x846E4EEA
                goto loc_006351CB;  // 0063547F jmp 0x006351CB
            }
            if (c.eax <= 0x8969D6D6u) {  // 00635489 jnbe 0x006354DE
                if (c.eax == 0x8969D6D6u) goto loc_00634524;  // 0063548B jz 0x00634524
                if (c.eax <= 0x881DCAFAu) {  // 00635496 jnbe 0x006354BE
                    if (c.eax == 0x881DCAFAu) goto loc_00634582;  // 00635498 jz 0x00634582
                    if (c.eax == 0x85644AAAu) goto loc_00635972;  // 006354A3 jz 0x00635972
                    if (c.eax == 0x872C50BFu) goto loc_00634671;  // 006354AE jz 0x00634671
    ua = c.eax; ub = 0x875C95E1u;  // 006354B4 cmp eax, 0x875C95E1
                    goto loc_0063457C;  // 006354B9 jmp 0x0063457C
                }
                if (c.eax == 0x88260B0Du) goto loc_00634623;  // 006354C3 jz 0x00634623
                if (c.eax == 0x88C31FB5u) goto loc_00634671;  // 006354CE jz 0x00634671
    ua = c.eax; ub = 0x8903EF3Cu;  // 006354D4 cmp eax, 0x8903EF3C
                goto loc_0063461D;  // 006354D9 jmp 0x0063461D
            }
            if (c.eax <= 0x8C05EF86u) {  // 006354E3 jnbe 0x0063550B
                if (c.eax == 0x8C05EF86u) goto loc_00634671;  // 006354E5 jz 0x00634671
                if (c.eax == 0x8B05303Fu) goto loc_006351D1;  // 006354F0 jz 0x006351D1
                if (c.eax == 0x8BBE4822u) goto loc_00634671;  // 006354FB jz 0x00634671
    ua = c.eax; ub = 0x8BBF13FEu;  // 00635501 cmp eax, 0x8BBF13FE
                goto loc_0063466F;  // 00635506 jmp 0x0063466F
            }
            if (c.eax == 0x8CB5047Au) goto loc_00634AAF;  // 00635510 jz 0x00634AAF
    ua = c.eax; ub = 0x8D3BA799u;  // 00635516 cmp eax, 0x8D3BA799
            goto loc_0063466F;  // 0063551B jmp 0x0063466F
        }
        if (c.eax <= 0x976440C4u) {  // 00635525 jnbe 0x006355CD
            if (c.eax == 0x976440C4u) goto loc_00635CEC;  // 0063552B jz 0x00635CEC
            if (c.eax <= 0x93572AC3u) {  // 00635536 jnbe 0x0063558B
                if (c.eax == 0x93572AC3u) goto loc_00635CEC;  // 00635538 jz 0x00635CEC
                if (c.eax <= 0x900ED884u) {  // 00635543 jnbe 0x0063556B
                    if (c.eax == 0x900ED884u) goto loc_00634671;  // 00635545 jz 0x00634671
                    if (c.eax == 0x8DC89B75u) goto loc_00635CEC;  // 00635550 jz 0x00635CEC
                    if (c.eax == 0x8ECBBB75u) goto loc_00634623;  // 0063555B jz 0x00634623
    ua = c.eax; ub = 0x8EF2AD7Cu;  // 00635561 cmp eax, 0x8EF2AD7C
                    goto loc_0063466F;  // 00635566 jmp 0x0063466F
                }
                if (c.eax == 0x90E6CDC7u) goto loc_00634BCC;  // 00635570 jz 0x00634BCC
                if (c.eax == 0x916AA46Cu) goto loc_00634671;  // 0063557B jz 0x00634671
    ua = c.eax; ub = 0x93348A05u;  // 00635581 cmp eax, 0x93348A05
                goto loc_0063457C;  // 00635586 jmp 0x0063457C
            }
            if (c.eax <= 0x95B9EDC3u) {  // 00635590 jnbe 0x006355B8
                if (c.eax == 0x95B9EDC3u) goto loc_00634671;  // 00635592 jz 0x00634671
                if (c.eax == 0x93655872u) goto loc_006347A1;  // 0063559D jz 0x006347A1
                if (c.eax == 0x93C3CF6Cu) goto loc_00634671;  // 006355A8 jz 0x00634671
    ua = c.eax; ub = 0x94CE2DCBu;  // 006355AE cmp eax, 0x94CE2DCB
                goto loc_0063466F;  // 006355B3 jmp 0x0063466F
            }
            if (c.eax == 0x95EC6A8Du) goto loc_00634671;  // 006355BD jz 0x00634671
    ua = c.eax; ub = 0x96F9883Fu;  // 006355C3 cmp eax, 0x96F9883F
            goto loc_0063466F;  // 006355C8 jmp 0x0063466F
        }
        if (c.eax <= 0x9A44DF1Eu) {  // 006355D2 jnbe 0x00635627
            if (c.eax == 0x9A44DF1Eu) goto loc_006347A1;  // 006355D4 jz 0x006347A1
            if (c.eax <= 0x98D8D171u) {  // 006355DF jnbe 0x00635607
                if (c.eax == 0x98D8D171u) goto loc_00634623;  // 006355E1 jz 0x00634623
                if (c.eax == 0x97C730FDu) goto loc_00634AAF;  // 006355EC jz 0x00634AAF
                if (c.eax == 0x97C82B3Du) goto loc_00634671;  // 006355F7 jz 0x00634671
    ua = c.eax; ub = 0x98B54D9Fu;  // 006355FD cmp eax, 0x98B54D9F
                goto loc_0063479B;  // 00635602 jmp 0x0063479B
            }
            if (c.eax == 0x99CA82D7u) goto loc_00635CEC;  // 0063560C jz 0x00635CEC
            if (c.eax == 0x99CB8902u) goto loc_00634671;  // 00635617 jz 0x00634671
    ua = c.eax; ub = 0x99CCF0CCu;  // 0063561D cmp eax, 0x99CCF0CC
            goto loc_0063466F;  // 00635622 jmp 0x0063466F
        }
        if (c.eax <= 0x9AF3E4C4u) {  // 0063562C jnbe 0x00635654
            if (c.eax == 0x9AF3E4C4u) goto loc_00634582;  // 0063562E jz 0x00634582
            if (c.eax == 0x9A652FCDu) goto loc_00634671;  // 00635639 jz 0x00634671
            if (c.eax == 0x9A7145F5u) goto loc_00634582;  // 00635644 jz 0x00634582
    ua = c.eax; ub = 0x9AEC9C1Au;  // 0063564A cmp eax, 0x9AEC9C1A
            goto loc_0063466F;  // 0063564F jmp 0x0063466F
        }
        if (c.eax == 0x9C0E3C3Du) goto loc_00634671;  // 00635659 jz 0x00634671
    ua = c.eax; ub = 0x9C1519ACu;  // 0063565F cmp eax, 0x9C1519AC
        goto loc_00635CE6;  // 00635664 jmp 0x00635CE6
    }
    if (c.eax <= 0xAD8F34A0u) {  // 0063566E jnbe 0x00635800
        if (c.eax == 0xAD8F34A0u) goto loc_00634671;  // 00635674 jz 0x00634671
        if (c.eax <= 0xA31C116Eu) {  // 0063567F jnbe 0x00635764
            if (c.eax == 0xA31C116Eu) goto loc_00634671;  // 00635685 jz 0x00634671
            if (c.eax <= 0xA0A79061u) {  // 00635690 jnbe 0x00635722
                if (c.eax == 0xA0A79061u) goto loc_00634671;  // 00635696 jz 0x00634671
                if (c.eax <= 0x9EF08B23u) {  // 006356A1 jnbe 0x00635702
                    if (c.eax != 0x9EF08B23u) {  // 006356A3 jz 0x006356C5
                        if (c.eax == 0x9DC74345u) goto loc_00634582;  // 006356AA jz 0x00634582
                        if (c.eax == 0x9E8B61C4u) goto loc_00635CEC;  // 006356B5 jz 0x00635CEC
    ua = c.eax; ub = 0x9ECCE58Au;  // 006356BB cmp eax, 0x9ECCE58A
                        goto loc_0063451E;  // 006356C0 jmp 0x0063451E
                    }
                    c.eax = R32(c.esp + 0x8u);  // 006356C5 mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 006356CB jz 0x006356D3
                        W32(c.eax, 0x0u);  // 006356CD mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 006356D3 mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 006356D9 jz 0x006356E1
                        W32(c.eax, 0x45E1B0u);  // 006356DB mov dword ptr [eax], 0x45E1B0
                    }
                    c.eax = R32(c.esp + 0x10u);  // 006356E1 mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 006356E7 jz 0x006356EF
                        W32(c.eax, 0x0u);  // 006356E9 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 006356EF mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_006346A9;  // 006356F5 jz 0x006346A9
                    W32(c.eax, 0x45E330u);  // 006356FB mov dword ptr [eax], 0x45E330
                    return Ret(c);  // 00635701 ret
                }
                if (c.eax == 0x9F19950Cu) goto loc_00635CEC;  // 00635707 jz 0x00635CEC
                if (c.eax == 0xA027AABFu) goto loc_00634671;  // 00635712 jz 0x00634671
    ua = c.eax; ub = 0xA066A2F6u;  // 00635718 cmp eax, 0xA066A2F6
                goto loc_00635CE6;  // 0063571D jmp 0x00635CE6
            }
            if (c.eax <= 0xA22FA6BAu) {  // 00635727 jnbe 0x0063574F
                if (c.eax == 0xA22FA6BAu) goto loc_006347A1;  // 00635729 jz 0x006347A1
                if (c.eax == 0xA171373Fu) goto loc_006347A1;  // 00635734 jz 0x006347A1
                if (c.eax == 0xA1763CC1u) goto loc_00635CEC;  // 0063573F jz 0x00635CEC
    ua = c.eax; ub = 0xA1930943u;  // 00635745 cmp eax, 0xA1930943
                goto loc_0063466F;  // 0063574A jmp 0x0063466F
            }
            if (c.eax == 0xA264FBF5u) goto loc_00635CEC;  // 00635754 jz 0x00635CEC
    ua = c.eax; ub = 0xA287DC52u;  // 0063575A cmp eax, 0xA287DC52
            goto loc_0063461D;  // 0063575F jmp 0x0063461D
        }
        if (c.eax <= 0xAA35A0B5u) {  // 00635769 jnbe 0x006357BE
            if (c.eax == 0xAA35A0B5u) goto loc_00634671;  // 0063576B jz 0x00634671
            if (c.eax <= 0xA78B2C24u) {  // 00635776 jnbe 0x0063579E
                if (c.eax == 0xA78B2C24u) goto loc_00636052;  // 00635778 jz 0x00636052
                if (c.eax == 0xA33A251Du) goto loc_00634716;  // 00635783 jz 0x00634716
                if (c.eax == 0xA3B8E90Eu) goto loc_006347A1;  // 0063578E jz 0x006347A1
    ua = c.eax; ub = 0xA3D681E3u;  // 00635794 cmp eax, 0xA3D681E3
                goto loc_00635CE6;  // 00635799 jmp 0x00635CE6
            }
            if (c.eax == 0xA7AD4A18u) goto loc_00634671;  // 006357A3 jz 0x00634671
            if (c.eax == 0xA8CD6CB7u) goto loc_00634671;  // 006357AE jz 0x00634671
    ua = c.eax; ub = 0xA8CE4655u;  // 006357B4 cmp eax, 0xA8CE4655
            goto loc_0063466F;  // 006357B9 jmp 0x0063466F
        }
        if (c.eax <= 0xAC835695u) {  // 006357C3 jnbe 0x006357EB
            if (c.eax == 0xAC835695u) goto loc_00634623;  // 006357C5 jz 0x00634623
            if (c.eax == 0xAA3CDDDEu) goto loc_00634623;  // 006357D0 jz 0x00634623
            if (c.eax == 0xAA7E54B7u) goto loc_00634671;  // 006357DB jz 0x00634671
    ua = c.eax; ub = 0xABC1DF0Au;  // 006357E1 cmp eax, 0xABC1DF0A
            goto loc_0063466F;  // 006357E6 jmp 0x0063466F
        }
        if (c.eax == 0xAC91E5FBu) goto loc_00634671;  // 006357F0 jz 0x00634671
    ua = c.eax; ub = 0xAD6D6FD5u;  // 006357F6 cmp eax, 0xAD6D6FD5
        goto loc_0063466F;  // 006357FB jmp 0x0063466F
    }
    if (c.eax <= 0xB3845CC4u) {  // 00635805 jnbe 0x006358EA
        if (c.eax == 0xB3845CC4u) goto loc_006347A1;  // 0063580B jz 0x006347A1
        if (c.eax <= 0xB0996BDCu) {  // 00635816 jnbe 0x006358A8
            if (c.eax == 0xB0996BDCu) goto loc_00634524;  // 0063581C jz 0x00634524
            if (c.eax <= 0xAEE61F94u) {  // 00635827 jnbe 0x00635888
                if (c.eax == 0xAEE61F94u) goto loc_00635CEC;  // 00635829 jz 0x00635CEC
                if (c.eax != 0xAEAE4E0Bu) {  // 00635834 jz 0x0063584B
                    if (c.eax == 0xAEB1527Du) goto loc_00634582;  // 0063583B jz 0x00634582
    ua = c.eax; ub = 0xAEE44119u;  // 00635841 cmp eax, 0xAEE44119
                    goto loc_0063604C;  // 00635846 jmp 0x0063604C
                }
                c.eax = R32(c.esp + 0x8u);  // 0063584B mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00635851 jz 0x00635859
                    W32(c.eax, 0x0u);  // 00635853 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00635859 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 0063585F jz 0x00635867
                    W32(c.eax, 0x45E2D0u);  // 00635861 mov dword ptr [eax], 0x45E2D0
                }
                c.eax = R32(c.esp + 0x10u);  // 00635867 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 0063586D jz 0x00635875
                    W32(c.eax, 0x0u);  // 0063586F mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00635875 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_006346A9;  // 0063587B jz 0x006346A9
                W32(c.eax, 0x45E330u);  // 00635881 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 00635887 ret
            }
            if (c.eax == 0xAF6FD78Fu) goto loc_00634BCC;  // 0063588D jz 0x00634BCC
            if (c.eax == 0xAFF32D79u) goto loc_00635CEC;  // 00635898 jz 0x00635CEC
    ua = c.eax; ub = 0xAFF9C3B8u;  // 0063589E cmp eax, 0xAFF9C3B8
            goto loc_0063479B;  // 006358A3 jmp 0x0063479B
        }
        if (c.eax <= 0xB2F8556Fu) {  // 006358AD jnbe 0x006358D5
            if (c.eax == 0xB2F8556Fu) goto loc_00634623;  // 006358AF jz 0x00634623
            if (c.eax == 0xB13F0C5Eu) goto loc_00635CEC;  // 006358BA jz 0x00635CEC
            if (c.eax == 0xB1812439u) goto loc_00634582;  // 006358C5 jz 0x00634582
    ua = c.eax; ub = 0xB217897Fu;  // 006358CB cmp eax, 0xB217897F
            goto loc_006351CB;  // 006358D0 jmp 0x006351CB
        }
        if (c.eax == 0xB31E91B0u) goto loc_00634671;  // 006358DA jz 0x00634671
    ua = c.eax; ub = 0xB330B301u;  // 006358E0 cmp eax, 0xB330B301
        goto loc_0063466F;  // 006358E5 jmp 0x0063466F
    }
    if (c.eax <= 0xB7F3F874u) {  // 006358EF jnbe 0x00635944
        if (c.eax == 0xB7F3F874u) goto loc_00634AAF;  // 006358F1 jz 0x00634AAF
        if (c.eax <= 0xB5EF42C3u) {  // 006358FC jnbe 0x00635924
            if (c.eax == 0xB5EF42C3u) goto loc_00634671;  // 006358FE jz 0x00634671
            if (c.eax == 0xB42C3B83u) goto loc_00634671;  // 00635909 jz 0x00634671
            if (c.eax == 0xB5B3A1F8u) goto loc_00634671;  // 00635914 jz 0x00634671
    ua = c.eax; ub = 0xB5EA7CDFu;  // 0063591A cmp eax, 0xB5EA7CDF
            goto loc_0063466F;  // 0063591F jmp 0x0063466F
        }
        if (c.eax == 0xB61A7388u) goto loc_00634671;  // 00635929 jz 0x00634671
        if (c.eax == 0xB66101F1u) goto loc_00634671;  // 00635934 jz 0x00634671
    ua = c.eax; ub = 0xB6ABDC5Eu;  // 0063593A cmp eax, 0xB6ABDC5E
        goto loc_00635CE6;  // 0063593F jmp 0x00635CE6
    }
    if (c.eax > 0xB8B83CDCu) goto loc_006359AF;  // 00635949 jnbe 0x006359AF
    if (c.eax == 0xB8B83CDCu) goto loc_00636052;  // 0063594B jz 0x00636052
    if (c.eax == 0xB873524Fu) goto loc_006347A1;  // 00635956 jz 0x006347A1
    if (c.eax == 0xB8826C68u) goto loc_00634671;  // 00635961 jz 0x00634671
    if (c.eax != 0xB89AEC99u) goto loc_006346A9;  // 0063596C jnz 0x006346A9
loc_00635972:
    c.eax = R32(c.esp + 0x8u);  // 00635972 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00635978 jz 0x00635980
        W32(c.eax, 0x0u);  // 0063597A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00635980 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00635986 jz 0x0063598E
        W32(c.eax, 0x45D030u);  // 00635988 mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 0063598E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00635994 jz 0x0063599C
        W32(c.eax, 0x0u);  // 00635996 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0063599C mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 006359A2 jz 0x006346A9
    W32(c.eax, 0x45E330u);  // 006359A8 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 006359AE ret
loc_006359AF:
    if (c.eax == 0xB8CA1C8Cu) goto loc_00634671;  // 006359B4 jz 0x00634671
    ua = c.eax; ub = 0xB8E86881u;  // 006359BA cmp eax, 0xB8E86881
    goto loc_0063457C;  // 006359BF jmp 0x0063457C
loc_006359C4:
    if (c.eax > 0xDD7E1820u) goto loc_00635D67;  // 006359C9 jnbe 0x00635D67
    if (c.eax == 0xDD7E1820u) goto loc_00634671;  // 006359CF jz 0x00634671
    if (c.eax <= 0xC8B639CEu) {  // 006359DA jnbe 0x00635BEB
        if (c.eax == 0xC8B639CEu) goto loc_006347A1;  // 006359E0 jz 0x006347A1
        if (c.eax <= 0xC0F54BD2u) {  // 006359EB jnbe 0x00635AD0
            if (c.eax == 0xC0F54BD2u) goto loc_00634623;  // 006359F1 jz 0x00634623
            if (c.eax <= 0xBE944753u) {  // 006359FC jnbe 0x00635A8E
                if (c.eax == 0xBE944753u) goto loc_00634623;  // 00635A02 jz 0x00634623
                if (c.eax <= 0xBB50E708u) {  // 00635A0D jnbe 0x00635A6E
                    if (c.eax == 0xBB50E708u) goto loc_00634AAF;  // 00635A0F jz 0x00634AAF
                    if (c.eax != 0xB910AEBAu) {  // 00635A1A jz 0x00635A31
                        if (c.eax == 0xB9766E80u) goto loc_006351D1;  // 00635A21 jz 0x006351D1
    ua = c.eax; ub = 0xBAD1EF6Du;  // 00635A27 cmp eax, 0xBAD1EF6D
                        goto loc_00634AA9;  // 00635A2C jmp 0x00634AA9
                    }
                    c.eax = R32(c.esp + 0x8u);  // 00635A31 mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 00635A37 jz 0x00635A3F
                        W32(c.eax, 0x0u);  // 00635A39 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 00635A3F mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 00635A45 jz 0x00635A4D
                        W32(c.eax, 0x660A50u);  // 00635A47 mov dword ptr [eax], 0x660A50
                    }
                    c.eax = R32(c.esp + 0x10u);  // 00635A4D mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 00635A53 jz 0x00635A5B
                        W32(c.eax, 0x0u);  // 00635A55 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 00635A5B mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_006346A9;  // 00635A61 jz 0x006346A9
                    W32(c.eax, 0x660C50u);  // 00635A67 mov dword ptr [eax], 0x660C50
                    return Ret(c);  // 00635A6D ret
                }
                if (c.eax == 0xBB86CAB1u) goto loc_00634671;  // 00635A73 jz 0x00634671
                if (c.eax == 0xBE149B8Cu) goto loc_006347A1;  // 00635A7E jz 0x006347A1
    ua = c.eax; ub = 0xBE5F9A9Fu;  // 00635A84 cmp eax, 0xBE5F9A9F
                goto loc_0063466F;  // 00635A89 jmp 0x0063466F
            }
            if (c.eax <= 0xC07C63AAu) {  // 00635A93 jnbe 0x00635ABB
                if (c.eax == 0xC07C63AAu) goto loc_00634671;  // 00635A95 jz 0x00634671
                if (c.eax == 0xBF1ECAAAu) goto loc_00635CEC;  // 00635AA0 jz 0x00635CEC
                if (c.eax == 0xBF9DC6E4u) goto loc_00634671;  // 00635AAB jz 0x00634671
    ua = c.eax; ub = 0xBFC60F36u;  // 00635AB1 cmp eax, 0xBFC60F36
                goto loc_00634AA9;  // 00635AB6 jmp 0x00634AA9
            }
            if (c.eax == 0xC0BB2676u) goto loc_00634623;  // 00635AC0 jz 0x00634623
    ua = c.eax; ub = 0xC0F54BD1u;  // 00635AC6 cmp eax, 0xC0F54BD1
            goto loc_0063461D;  // 00635ACB jmp 0x0063461D
        }
        if (c.eax <= 0xC511E266u) {  // 00635AD5 jnbe 0x00635BA9
            if (c.eax != 0xC511E266u) {  // 00635ADB jz 0x00635B6C
                if (c.eax <= 0xC25F482Cu) {  // 00635AE6 jnbe 0x00635B0E
                    if (c.eax == 0xC25F482Cu) goto loc_00635CEC;  // 00635AE8 jz 0x00635CEC
                    if (c.eax == 0xC0F54BD3u) goto loc_00634623;  // 00635AF3 jz 0x00634623
                    if (c.eax == 0xC0F54BD4u) goto loc_00634623;  // 00635AFE jz 0x00634623
    ua = c.eax; ub = 0xC17829FBu;  // 00635B04 cmp eax, 0xC17829FB
                    goto loc_0063604C;  // 00635B09 jmp 0x0063604C
                }
                if (c.eax == 0xC271A9CFu) goto loc_00635CEC;  // 00635B13 jz 0x00635CEC
                if (c.eax == 0xC3F4BDFCu) goto loc_00636052;  // 00635B1E jz 0x00636052
                if (c.eax != 0xC4813666u) goto loc_006346A9;  // 00635B29 jnz 0x006346A9
                c.eax = R32(c.esp + 0x8u);  // 00635B2F mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00635B35 jz 0x00635B3D
                    W32(c.eax, 0x0u);  // 00635B37 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00635B3D mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00635B43 jz 0x00635B4B
                    W32(c.eax, 0x458EF0u);  // 00635B45 mov dword ptr [eax], 0x458EF0
                }
                c.eax = R32(c.esp + 0x10u);  // 00635B4B mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00635B51 jz 0x00635B59
                    W32(c.eax, 0x0u);  // 00635B53 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00635B59 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_006346A9;  // 00635B5F jz 0x006346A9
                W32(c.eax, 0x458F20u);  // 00635B65 mov dword ptr [eax], 0x458F20
                return Ret(c);  // 00635B6B ret
            }
            c.eax = R32(c.esp + 0x8u);  // 00635B6C mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00635B72 jz 0x00635B7A
                W32(c.eax, 0x0u);  // 00635B74 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00635B7A mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00635B80 jz 0x00635B88
                W32(c.eax, 0x458F30u);  // 00635B82 mov dword ptr [eax], 0x458F30
            }
            c.eax = R32(c.esp + 0x10u);  // 00635B88 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00635B8E jz 0x00635B96
                W32(c.eax, 0x0u);  // 00635B90 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00635B96 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_006346A9;  // 00635B9C jz 0x006346A9
            W32(c.eax, 0x458EC0u);  // 00635BA2 mov dword ptr [eax], 0x458EC0
            return Ret(c);  // 00635BA8 ret
        }
        if (c.eax <= 0xC6C08C3Fu) {  // 00635BAE jnbe 0x00635BD6
            if (c.eax == 0xC6C08C3Fu) goto loc_00634671;  // 00635BB0 jz 0x00634671
            if (c.eax == 0xC51219A9u) goto loc_00634BCC;  // 00635BBB jz 0x00634BCC
            if (c.eax == 0xC548BCB7u) goto loc_00634524;  // 00635BC6 jz 0x00634524
    ua = c.eax; ub = 0xC54B0523u;  // 00635BCC cmp eax, 0xC54B0523
            goto loc_0063461D;  // 00635BD1 jmp 0x0063461D
        }
        if (c.eax == 0xC786FA48u) goto loc_00634671;  // 00635BDB jz 0x00634671
    ua = c.eax; ub = 0xC8B638D8u;  // 00635BE1 cmp eax, 0xC8B638D8
        goto loc_0063479B;  // 00635BE6 jmp 0x0063479B
    }
    if (c.eax <= 0xD553F35Au) {  // 00635BF0 jnbe 0x00635C94
        if (c.eax == 0xD553F35Au) goto loc_00634671;  // 00635BF6 jz 0x00634671
        if (c.eax <= 0xCD84C908u) {  // 00635C01 jnbe 0x00635C56
            if (c.eax == 0xCD84C908u) goto loc_00634671;  // 00635C03 jz 0x00634671
            if (c.eax <= 0xCBFFAC0Du) {  // 00635C0E jnbe 0x00635C36
                if (c.eax == 0xCBFFAC0Du) goto loc_00634AAF;  // 00635C10 jz 0x00634AAF
                if (c.eax == 0xC904BB71u) goto loc_00634671;  // 00635C1B jz 0x00634671
                if (c.eax == 0xCAEBA6A6u) goto loc_00634AAF;  // 00635C26 jz 0x00634AAF
    ua = c.eax; ub = 0xCBFBA6D8u;  // 00635C2C cmp eax, 0xCBFBA6D8
                goto loc_0063466F;  // 00635C31 jmp 0x0063466F
            }
            if (c.eax == 0xCC043125u) goto loc_00634BCC;  // 00635C3B jz 0x00634BCC
            if (c.eax == 0xCC045C84u) goto loc_006351D1;  // 00635C46 jz 0x006351D1
    ua = c.eax; ub = 0xCC2BACA1u;  // 00635C4C cmp eax, 0xCC2BACA1
            goto loc_00635CE6;  // 00635C51 jmp 0x00635CE6
        }
        if (c.eax <= 0xCF5A61C0u) {  // 00635C5B jnbe 0x00635C83
            if (c.eax == 0xCF5A61C0u) goto loc_00634716;  // 00635C5D jz 0x00634716
            if (c.eax == 0xCE29C482u) goto loc_00634671;  // 00635C68 jz 0x00634671
            if (c.eax == 0xCE8A66F4u) goto loc_006347A1;  // 00635C73 jz 0x006347A1
    ua = c.eax; ub = 0xCF1E52A5u;  // 00635C79 cmp eax, 0xCF1E52A5
            goto loc_00634BC6;  // 00635C7E jmp 0x00634BC6
        }
        if (c.eax == 0xD1C52A4Fu) goto loc_00635CEC;  // 00635C88 jz 0x00635CEC
    ua = c.eax; ub = 0xD4133AF2u;  // 00635C8A cmp eax, 0xD4133AF2
        goto loc_0063466F;  // 00635C8F jmp 0x0063466F
    }
    if (c.eax > 0xD8E13E71u) goto loc_00635D29;  // 00635C99 jnbe 0x00635D29
    if (c.eax == 0xD8E13E71u) goto loc_00634623;  // 00635C9F jz 0x00634623
    if (c.eax <= 0xD70ABFB1u) {  // 00635CAA jnbe 0x00635CCB
        if (c.eax == 0xD70ABFB1u) goto loc_00635CEC;  // 00635CAC jz 0x00635CEC
        if (c.eax == 0xD57E151Du) goto loc_00634623;  // 00635CB3 jz 0x00634623
        if (c.eax == 0xD66DCF8Cu) goto loc_00634671;  // 00635CBE jz 0x00634671
    ua = c.eax; ub = 0xD6EAFAD9u;  // 00635CC4 cmp eax, 0xD6EAFAD9
        goto loc_00635CE6;  // 00635CC9 jmp 0x00635CE6
    }
    if (c.eax == 0xD82F7174u) goto loc_00634AAF;  // 00635CD0 jz 0x00634AAF
    if (c.eax == 0xD850F89Eu) goto loc_00636052;  // 00635CDB jz 0x00636052
    ua = c.eax; ub = 0xD8DBB2BBu;  // 00635CE1 cmp eax, 0xD8DBB2BB
loc_00635CE6:
    if (ua != ub) goto loc_006346A9;  // 00635CE6 jnz 0x006346A9 (the zero flag of the cmp or test before each way in)
loc_00635CEC:
    c.eax = R32(c.esp + 0x8u);  // 00635CEC mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00635CF2 jz 0x00635CFA
        W32(c.eax, 0x11EFC0u);  // 00635CF4 mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 00635CFA mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00635D00 jz 0x00635D08
        W32(c.eax, 0x458E70u);  // 00635D02 mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 00635D08 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00635D0E jz 0x00635D16
        W32(c.eax, 0x11DAC0u);  // 00635D10 mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 00635D16 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 00635D1C jz 0x006346A9
    W32(c.eax, 0x45BC10u);  // 00635D22 mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 00635D28 ret
loc_00635D29:
    if (c.eax <= 0xDA24DBE7u) {  // 00635D2E jnbe 0x00635D52
        if (c.eax == 0xDA24DBE7u) goto loc_00634BCC;  // 00635D30 jz 0x00634BCC
        if (c.eax == 0xD91B375Du) goto loc_006351D1;  // 00635D3B jz 0x006351D1
        if (c.eax == 0xD91E5C5Bu) goto loc_00635CEC;  // 00635D46 jz 0x00635CEC
    ua = c.eax; ub = 0xD952B5CFu;  // 00635D48 cmp eax, 0xD952B5CF
        goto loc_00634BC6;  // 00635D4D jmp 0x00634BC6
    }
    if (c.eax == 0xDBCF23C0u) goto loc_00634623;  // 00635D57 jz 0x00634623
    ua = c.eax; ub = 0xDCE273FBu;  // 00635D5D cmp eax, 0xDCE273FB
    goto loc_00634AA9;  // 00635D62 jmp 0x00634AA9
loc_00635D67:
    if (c.eax <= 0xEC02FC10u) {  // 00635D6C jnbe 0x00635F40
        if (c.eax == 0xEC02FC10u) goto loc_00635CEC;  // 00635D72 jz 0x00635CEC
        if (c.eax <= 0xE29137E5u) {  // 00635D7D jnbe 0x00635E67
            if (c.eax == 0xE29137E5u) goto loc_00634623;  // 00635D83 jz 0x00634623
            if (c.eax <= 0xE0854EEFu) {  // 00635D8E jnbe 0x00635E25
                if (c.eax == 0xE0854EEFu) goto loc_00634671;  // 00635D94 jz 0x00634671
                if (c.eax <= 0xDEDBF624u) {  // 00635D9F jnbe 0x00635DC7
                    if (c.eax == 0xDEDBF624u) goto loc_00634623;  // 00635DA1 jz 0x00634623
                    if (c.eax == 0xDDFA2C42u) goto loc_00634623;  // 00635DAC jz 0x00634623
                    if (c.eax == 0xDE065107u) goto loc_00634671;  // 00635DB7 jz 0x00634671
    ua = c.eax; ub = 0xDECA7F50u;  // 00635DBD cmp eax, 0xDECA7F50
                    goto loc_0063451E;  // 00635DC2 jmp 0x0063451E
                }
                if (c.eax == 0xDF09FD77u) goto loc_006347A1;  // 00635DCC jz 0x006347A1
                if (c.eax == 0xDFE2186Cu) goto loc_00635CEC;  // 00635DD7 jz 0x00635CEC
                if (c.eax != 0xE057503Bu) goto loc_006346A9;  // 00635DE2 jnz 0x006346A9
                c.eax = R32(c.esp + 0x8u);  // 00635DE8 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00635DEE jz 0x00635DF6
                    W32(c.eax, 0x0u);  // 00635DF0 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00635DF6 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00635DFC jz 0x00635E04
                    W32(c.eax, 0x458F30u);  // 00635DFE mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 00635E04 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00635E0A jz 0x00635E12
                    W32(c.eax, 0x0u);  // 00635E0C mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00635E12 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_006346A9;  // 00635E18 jz 0x006346A9
                W32(c.eax, 0x458EC0u);  // 00635E1E mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 00635E24 ret
            }
            if (c.eax <= 0xE104FD5Cu) {  // 00635E2A jnbe 0x00635E52
                if (c.eax == 0xE104FD5Cu) goto loc_00634524;  // 00635E2C jz 0x00634524
                if (c.eax == 0xE0B632E1u) goto loc_00634582;  // 00635E37 jz 0x00634582
                if (c.eax == 0xE0B632E2u) goto loc_00634582;  // 00635E42 jz 0x00634582
    ua = c.eax; ub = 0xE0E46B1Du;  // 00635E48 cmp eax, 0xE0E46B1D
                goto loc_00635CE6;  // 00635E4D jmp 0x00635CE6
            }
            if (c.eax == 0xE223AAD3u) goto loc_00634671;  // 00635E57 jz 0x00634671
    ua = c.eax; ub = 0xE223C6AAu;  // 00635E5D cmp eax, 0xE223C6AA
            goto loc_0063479B;  // 00635E62 jmp 0x0063479B
        }
        if (c.eax <= 0xE5D3774Fu) {  // 00635E6C jnbe 0x00635EFE
            if (c.eax == 0xE5D3774Fu) goto loc_00635CEC;  // 00635E72 jz 0x00635CEC
            if (c.eax <= 0xE337F297u) {  // 00635E7D jnbe 0x00635EDE
                if (c.eax != 0xE337F297u) {  // 00635E7F jz 0x00635EA1
                    if (c.eax == 0xE2A39A33u) goto loc_00634524;  // 00635E86 jz 0x00634524
                    if (c.eax == 0xE2C9CCDDu) goto loc_00634671;  // 00635E91 jz 0x00634671
    ua = c.eax; ub = 0xE2E8D8A5u;  // 00635E97 cmp eax, 0xE2E8D8A5
                    goto loc_006351CB;  // 00635E9C jmp 0x006351CB
                }
                c.eax = R32(c.esp + 0x8u);  // 00635EA1 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00635EA7 jz 0x00635EAF
                    W32(c.eax, 0x0u);  // 00635EA9 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00635EAF mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00635EB5 jz 0x00635EBD
                    W32(c.eax, 0x45E210u);  // 00635EB7 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 00635EBD mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00635EC3 jz 0x00635ECB
                    W32(c.eax, 0x0u);  // 00635EC5 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00635ECB mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_006346A9;  // 00635ED1 jz 0x006346A9
                W32(c.eax, 0x45E330u);  // 00635ED7 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 00635EDD ret
            }
            if (c.eax == 0xE33CB884u) goto loc_00635CEC;  // 00635EE3 jz 0x00635CEC
            if (c.eax == 0xE3659D25u) goto loc_00634623;  // 00635EEE jz 0x00634623
    ua = c.eax; ub = 0xE5A4FA17u;  // 00635EF4 cmp eax, 0xE5A4FA17
            goto loc_0063466F;  // 00635EF9 jmp 0x0063466F
        }
        if (c.eax <= 0xE6F61FA7u) {  // 00635F03 jnbe 0x00635F2B
            if (c.eax == 0xE6F61FA7u) goto loc_00635CEC;  // 00635F05 jz 0x00635CEC
            if (c.eax == 0xE5D3A68Du) goto loc_00635CEC;  // 00635F10 jz 0x00635CEC
            if (c.eax == 0xE5F891D2u) goto loc_00634671;  // 00635F1B jz 0x00634671
    ua = c.eax; ub = 0xE6F61FA4u;  // 00635F21 cmp eax, 0xE6F61FA4
            goto loc_00635CE6;  // 00635F26 jmp 0x00635CE6
        }
        if (c.eax == 0xE86F599Au) goto loc_00635CEC;  // 00635F30 jz 0x00635CEC
    ua = c.eax; ub = 0xEA4A313Au;  // 00635F36 cmp eax, 0xEA4A313A
        goto loc_0063466F;  // 00635F3B jmp 0x0063466F
    }
    if (c.eax <= 0xEEADF3F2u) {  // 00635F45 jnbe 0x00635FF3
        if (c.eax == 0xEEADF3F2u) goto loc_00634BCC;  // 00635F4B jz 0x00634BCC
        if (c.eax <= 0xEC2BCFDDu) {  // 00635F56 jnbe 0x00635FAB
            if (c.eax == 0xEC2BCFDDu) goto loc_00635CEC;  // 00635F58 jz 0x00635CEC
            if (c.eax <= 0xEC0A1800u) {  // 00635F63 jnbe 0x00635F8B
                if (c.eax == 0xEC0A1800u) goto loc_006347A1;  // 00635F65 jz 0x006347A1
                if (c.eax == 0xEC05B8E0u) goto loc_00635CEC;  // 00635F70 jz 0x00635CEC
                if (c.eax == 0xEC070BE6u) goto loc_00634671;  // 00635F7B jz 0x00634671
    ua = c.eax; ub = 0xEC099BBCu;  // 00635F81 cmp eax, 0xEC099BBC
                goto loc_00635CE6;  // 00635F86 jmp 0x00635CE6
            }
            if (c.eax == 0xEC0B8919u) goto loc_00635CEC;  // 00635F90 jz 0x00635CEC
            if (c.eax == 0xEC0BD591u) goto loc_00635CEC;  // 00635F9B jz 0x00635CEC
    ua = c.eax; ub = 0xEC299128u;  // 00635FA1 cmp eax, 0xEC299128
            goto loc_0063461D;  // 00635FA6 jmp 0x0063461D
        }
        if (c.eax <= 0xEE367AFAu) {  // 00635FB0 jnbe 0x00635FDE
            if (c.eax == 0xEE367AFAu) goto loc_00634671;  // 00635FB2 jz 0x00634671
            if (c.eax == 0xEC5D0F65u) goto loc_00634671;  // 00635FBD jz 0x00634671
            if (c.eax == 0xED6F4CCCu) goto loc_00634623;  // 00635FC8 jz 0x00634623
            if (c.eax != 0xEDC6DDD3u) goto loc_006346A9;  // 00635FD3 jnz 0x006346A9
            goto loc_006345BF;  // 00635FD9 jmp 0x006345BF
        }
        if (c.eax == 0xEE885A52u) goto loc_00634671;  // 00635FE3 jz 0x00634671
    ua = c.eax; ub = 0xEEAD8089u;  // 00635FE9 cmp eax, 0xEEAD8089
        goto loc_00634BC6;  // 00635FEE jmp 0x00634BC6
    }
    if (c.eax > 0xF8CB7452u) goto loc_0063608F;  // 00635FF8 jnbe 0x0063608F
    if (c.eax == 0xF8CB7452u) goto loc_00635CEC;  // 00635FFE jz 0x00635CEC
    if (c.eax <= 0xF3B8DCE5u) {  // 00636009 jnbe 0x00636031
        if (c.eax == 0xF3B8DCE5u) goto loc_00634671;  // 0063600B jz 0x00634671
        if (c.eax == 0xEF260D98u) goto loc_00634524;  // 00636016 jz 0x00634524
        if (c.eax == 0xEF6522F9u) goto loc_00634BCC;  // 00636021 jz 0x00634BCC
    ua = c.eax; ub = 0xF203DF5Eu;  // 00636027 cmp eax, 0xF203DF5E
        goto loc_00635CE6;  // 0063602C jmp 0x00635CE6
    }
    if (c.eax == 0xF56955A1u) goto loc_00634671;  // 00636036 jz 0x00634671
    if (c.eax == 0xF895A04Cu) goto loc_00634671;  // 00636041 jz 0x00634671
    ua = c.eax; ub = 0xF8B8E073u;  // 00636047 cmp eax, 0xF8B8E073
loc_0063604C:
    if (ua != ub) goto loc_006346A9;  // 0063604C jnz 0x006346A9 (the zero flag of the cmp or test before each way in)
loc_00636052:
    c.eax = R32(c.esp + 0x8u);  // 00636052 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00636058 jz 0x00636060
        W32(c.eax, 0x0u);  // 0063605A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00636060 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00636066 jz 0x0063606E
        W32(c.eax, 0x458F30u);  // 00636068 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0063606E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00636074 jz 0x0063607C
        W32(c.eax, 0x0u);  // 00636076 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0063607C mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006346A9;  // 00636082 jz 0x006346A9
    W32(c.eax, 0x458EC0u);  // 00636088 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0063608E ret
loc_0063608F:
    if (c.eax <= 0xFD2768EAu) {  // 00636094 jnbe 0x006360BC
        if (c.eax == 0xFD2768EAu) goto loc_006345BF;  // 00636096 jz 0x006345BF
        if (c.eax == 0xFA79D674u) goto loc_00634AAF;  // 006360A1 jz 0x00634AAF
        if (c.eax == 0xFA9A8384u) goto loc_00634671;  // 006360AC jz 0x00634671
    ua = c.eax; ub = 0xFBAC8485u;  // 006360B2 cmp eax, 0xFBAC8485
        goto loc_0063466F;  // 006360B7 jmp 0x0063466F
    }
    if (c.eax == 0xFD6181BDu) goto loc_00634671;  // 006360C1 jz 0x00634671
    ua = c.eax; ub = 0xFF7C2A57u;  // 006360C7 cmp eax, 0xFF7C2A57
    goto loc_00635CE6;  // 006360CC jmp 0x00635CE6
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00621CB0) { decomp::BroLvl_piano_lupo_Ev8BunkerBazookas(ctx); }
DECOMP_FUNC(00634490) { decomp::BroLvl_piano_lupo_LookupThreadInfoByHash(ctx); }
