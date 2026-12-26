// script / KASSRINE mission section, agent 1 round 66: kassrine functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Bro_kasserine_pass__MissionFail_KASSRINE (00533950): the texts kasserine_pass::MissionFail, KASSERINE_PASS_LEAVING_COMBAT_FAILURE; calls Scr_HashName, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C0, 0x922438; an SEH frame (the same code as Bro_kasserine_pass__MissionFail, 0x004EE400, of KASSPASS)
void Bro_kasserine_pass__MissionFail_KASSRINE(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00533950 push 0xFFFFFFFF
    Push(c, 0x349912u);  // 00533952 push 0x349912
    c.eax = R32(c.fs_base);  // 00533957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053395D push eax
    W32(c.fs_base, c.esp);  // 0053395E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00533965 sub esp, 0x08
    c.eax = c.esp + 0x4u;  // 00533968 lea eax, [esp+0x04]
    Push(c, 0x802618u);  // 0053396C push 0x802618
    Push(c, c.eax);  // 00533971 push eax
    CallAt(c, 0x0011D890, 0x00533977);  // 00533972 call 0x0011D890
    c.eax = R32(c.eax);  // 00533977 mov eax, [eax]
    c.ecx = R32(c.esp + 0x20u);  // 00533979 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0053397D push eax
    Push(c, 0xE2A210CFu);  // 0053397E push 0xE2A210CF
    Push(c, c.ecx);  // 00533983 push ecx
    CallAt(c, R32(0x9221C0u), 0x0053398A);  // 00533984 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 0053398A add esp, 0x14
    Push(c, 0x8025FCu);  // 0053398D push 0x8025FC
    c.ecx = c.esp + 0x4u;  // 00533992 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0053399B);  // 00533996 call 0x0011EB50
    c.edx = c.esp;  // 0053399B lea edx, [esp]
    Push(c, c.edx);  // 0053399E push edx
    W32(c.esp + 0x14u, 0x0u);  // 0053399F mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922438u), 0x005339AD);  // 005339A7 call [0x00922438]
    c.esp = c.esp + 0x4u;  // 005339AD add esp, 0x04
    c.ecx = c.esp;  // 005339B0 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005339B3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005339C0);  // 005339BB call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005339C0 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005339C4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005339CB add esp, 0x14
    return Ret(c);  // 005339CE ret
}

// BroLvl_kassrine_AnimCallByNames (005378F0): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_kassrine_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 005378F0 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 005378F3 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 005378F7 push esi
    Push(c, c.eax);  // 005378F8 push eax
    c.ecx = c.esp + 0xCu;  // 005378F9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005378FD push ecx
    W32(c.esp + 0xCu, 0x0u);  // 005378FE mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x0053790B);  // 00537906 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 0053790B mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 0053790F mov esi, [eax]
    Push(c, c.edx);  // 00537911 push edx
    c.eax = c.esp + 0x14u;  // 00537912 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00537916 push eax
    CallAt(c, 0x0011D890, 0x0053791C);  // 00537917 call 0x0011D890
    c.eax = R32(c.eax);  // 0053791C mov eax, [eax]
    Push(c, 0x0u);  // 0053791E push 0x00
    c.ecx = c.esp + 0x18u;  // 00537920 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00537924 push ecx
    Push(c, c.eax);  // 00537925 push eax
    Push(c, c.esi);  // 00537926 push esi
    CallAt(c, 0x00537450, 0x0053792C);  // 00537927 call 0x00537450
    c.ecx = R32(c.esp + 0x24u);  // 0053792C mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 00537930 add esp, 0x20
    c.eax = 0u - c.eax;  // 00537933 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 00537935 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 00537937 and eax, ecx
    c.esi = Pop(c);  // 00537939 pop esi
    c.esp = c.esp + 0x8u;  // 0053793A add esp, 0x08
    return Ret(c);  // 0053793D ret
}

// LevelScript_kassrine_ModuleEntry (00564950): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_kassrine_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 00564950 push esi
    c.esi = R32(c.esp + 0xCu);  // 00564951 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x0056495B);  // 00564955 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 0056495B mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 0056495F push 0x9C
    W32(c.eax, 0x922140u);  // 00564964 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 0056496A push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 0056496F mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x00564978);  // 00564976 call [esi]
    Push(c, c.esi);  // 00564978 push esi
    W32(0x922E70u, 0x54BFC0u);  // 00564979 mov dword ptr [0x00922E70], 0x54BFC0
    CallAt(c, 0x0011F180, 0x00564988);  // 00564983 call 0x0011F180
    Push(c, c.esi);  // 00564988 push esi
    CallAt(c, 0x00554370, 0x0056498E);  // 00564989 call 0x00554370
    Push(c, 0x1DCCA0u);  // 0056498E push 0x1DCCA0
    Push(c, 0x83A884u);  // 00564993 push 0x83A884
    W32(c.esi + 0x74u, 0x531560u);  // 00564998 mov dword ptr [esi+0x74], 0x531560
    W32(c.esi + 0x58u, 0x5378C0u);  // 0056499F mov dword ptr [esi+0x58], 0x5378C0
    W32(c.esi + 0x5Cu, 0x531580u);  // 005649A6 mov dword ptr [esi+0x5C], 0x531580
    W32(c.esi + 0x60u, 0x531590u);  // 005649AD mov dword ptr [esi+0x60], 0x531590
    W32(c.esi + 0x54u, 0x5374F0u);  // 005649B4 mov dword ptr [esi+0x54], 0x5374F0
    W32(c.esi + 0x68u, 0x531630u);  // 005649BB mov dword ptr [esi+0x68], 0x531630
    W32(c.esi + 0x64u, 0x531640u);  // 005649C2 mov dword ptr [esi+0x64], 0x531640
    W32(c.esi + 0x6Cu, 0x5378F0u);  // 005649C9 mov dword ptr [esi+0x6C], 0x5378F0
    W32(c.esi + 0x70u, 0x531570u);  // 005649D0 mov dword ptr [esi+0x70], 0x531570
    W32(c.esi + 0x88u, 0x531650u);  // 005649D7 mov dword ptr [esi+0x88], 0x531650
    W32(c.esi + 0x8Cu, 0x5545F0u);  // 005649E1 mov dword ptr [esi+0x8C], 0x5545F0
    W32(c.esi + 0x84u, 0x1ACC10u);  // 005649EB mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x546360u);  // 005649F5 mov dword ptr [esi+0x80], 0x546360
    CallAt(c, R32(c.esi + 0x94u), 0x00564A05);  // 005649FF call [esi+0x94]
    Push(c, 0x1DD850u);  // 00564A05 push 0x1DD850
    Push(c, 0x83A870u);  // 00564A0A push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x00564A15);  // 00564A0F call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 00564A15 push 0x1DCCD0
    Push(c, 0x83A850u);  // 00564A1A push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x00564A25);  // 00564A1F call [esi+0x94]
    Push(c, 0x1DE940u);  // 00564A25 push 0x1DE940
    Push(c, 0x83A834u);  // 00564A2A push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x00564A35);  // 00564A2F call [esi+0x94]
    Push(c, 0x1D96D0u);  // 00564A35 push 0x1D96D0
    Push(c, 0x83A818u);  // 00564A3A push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x00564A45);  // 00564A3F call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 00564A45 push 0x1DCCF0
    Push(c, 0x83A800u);  // 00564A4A push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x00564A55);  // 00564A4F call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00564A55 add esp, 0x40
    Push(c, 0x1DD870u);  // 00564A58 push 0x1DD870
    Push(c, 0x83A7E8u);  // 00564A5D push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x00564A68);  // 00564A62 call [esi+0x94]
    Push(c, 0x1DE960u);  // 00564A68 push 0x1DE960
    Push(c, 0x83A7D0u);  // 00564A6D push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x00564A78);  // 00564A72 call [esi+0x94]
    Push(c, 0x1DD890u);  // 00564A78 push 0x1DD890
    Push(c, 0x83A7B8u);  // 00564A7D push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x00564A88);  // 00564A82 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 00564A88 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 00564A8D push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x00564A98);  // 00564A92 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 00564A98 push 0x1D96F0
    Push(c, 0x83A784u);  // 00564A9D push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x00564AA8);  // 00564AA2 call [esi+0x94]
    Push(c, 0x1D9710u);  // 00564AA8 push 0x1D9710
    Push(c, 0x83A768u);  // 00564AAD push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x00564AB8);  // 00564AB2 call [esi+0x94]
    Push(c, 0x1D9730u);  // 00564AB8 push 0x1D9730
    Push(c, 0x83A758u);  // 00564ABD push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x00564AC8);  // 00564AC2 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 00564AC8 push 0x1C79E0
    Push(c, 0x83A738u);  // 00564ACD push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x00564AD8);  // 00564AD2 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00564AD8 add esp, 0x40
    Push(c, 0x1CDB10u);  // 00564ADB push 0x1CDB10
    Push(c, 0x83A728u);  // 00564AE0 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x00564AEB);  // 00564AE5 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 00564AEB push 0x1E3DA0
    Push(c, 0x83A714u);  // 00564AF0 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x00564AFB);  // 00564AF5 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 00564AFB push 0x1E3C60
    Push(c, 0x83A704u);  // 00564B00 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x00564B0B);  // 00564B05 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 00564B0B push 0x1DCD10
    Push(c, 0x83A6F4u);  // 00564B10 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x00564B1B);  // 00564B15 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 00564B1B push 0x1CDB30
    Push(c, 0x83A6E0u);  // 00564B20 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x00564B2B);  // 00564B25 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 00564B2B push 0x1C25F0
    Push(c, 0x83A6C8u);  // 00564B30 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x00564B3B);  // 00564B35 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 00564B3B push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 00564B40 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x00564B4B);  // 00564B45 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 00564B4B push 0x1C7A00
    Push(c, 0x83A69Cu);  // 00564B50 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x00564B5B);  // 00564B55 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00564B5B add esp, 0x40
    Push(c, 0x1C7A40u);  // 00564B5E push 0x1C7A40
    Push(c, 0x7F8C78u);  // 00564B63 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x00564B6E);  // 00564B68 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 00564B6E push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 00564B73 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x00564B7E);  // 00564B78 call [esi+0x94]
    Push(c, 0x1C2610u);  // 00564B7E push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 00564B83 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x00564B8E);  // 00564B88 call [esi+0x94]
    Push(c, 0x1C2640u);  // 00564B8E push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 00564B93 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x00564B9E);  // 00564B98 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 00564B9E push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 00564BA3 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x00564BAE);  // 00564BA8 call [esi+0x94]
    Push(c, 0x1836A0u);  // 00564BAE push 0x1836A0
    Push(c, 0x83A5F0u);  // 00564BB3 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x00564BBE);  // 00564BB8 call [esi+0x94]
    Push(c, 0x1836C0u);  // 00564BBE push 0x1836C0
    Push(c, 0x83A5C0u);  // 00564BC3 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x00564BCE);  // 00564BC8 call [esi+0x94]
    Push(c, 0x1836E0u);  // 00564BCE push 0x1836E0
    Push(c, 0x83A4FCu);  // 00564BD3 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x00564BDE);  // 00564BD8 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00564BDE add esp, 0x40
    Push(c, 0x1B8D80u);  // 00564BE1 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 00564BE6 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x00564BF1);  // 00564BEB call [esi+0x94]
    Push(c, 0x1B8D60u);  // 00564BF1 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 00564BF6 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x00564C01);  // 00564BFB call [esi+0x94]
    Push(c, 0x1B8C80u);  // 00564C01 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 00564C06 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x00564C11);  // 00564C0B call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 00564C11 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 00564C16 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x00564C21);  // 00564C1B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 00564C21 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 00564C26 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x00564C31);  // 00564C2B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 00564C31 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 00564C36 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x00564C41);  // 00564C3B call [esi+0x94]
    Push(c, 0x1B8D20u);  // 00564C41 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 00564C46 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x00564C51);  // 00564C4B call [esi+0x94]
    Push(c, 0x1B8D40u);  // 00564C51 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 00564C56 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x00564C61);  // 00564C5B call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00564C61 add esp, 0x40
    Push(c, 0x1B8E00u);  // 00564C64 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 00564C69 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x00564C74);  // 00564C6E call [esi+0x94]
    Push(c, 0x1B8C60u);  // 00564C74 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 00564C79 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x00564C84);  // 00564C7E call [esi+0x94]
    Push(c, 0x1B8E80u);  // 00564C84 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 00564C89 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x00564C94);  // 00564C8E call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 00564C94 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 00564C99 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x00564CA4);  // 00564C9E call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 00564CA4 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 00564CA9 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x00564CB4);  // 00564CAE call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 00564CB4 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 00564CB9 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x00564CC4);  // 00564CBE call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 00564CC4 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 00564CC9 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x00564CD4);  // 00564CCE call [esi+0x94]
    Push(c, 0x1B8E60u);  // 00564CD4 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 00564CD9 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x00564CE4);  // 00564CDE call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00564CE4 add esp, 0x40
    Push(c, 0x1B8E20u);  // 00564CE7 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 00564CEC push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x00564CF7);  // 00564CF1 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 00564CF7 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 00564CFC push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x00564D07);  // 00564D01 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 00564D07 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 00564D0C push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x00564D17);  // 00564D11 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 00564D17 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 00564D1C push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x00564D27);  // 00564D21 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 00564D27 add esp, 0x20
    c.eax = 0x564810u;  // 00564D2A mov eax, 0x564810
    c.esi = Pop(c);  // 00564D2F pop esi
    return Ret(c);  // 00564D30 ret
}

// AeThreadFunctor4_ent_ent_str_b_KASSRINE_Ctor (00564D40): calls ScriptString_Copy; an SEH frame; ret 0x14 (the same code as AeThreadFunctor4_ent_ent_str_b_KASSPASS_Ctor, 0x0052C000, of KASSPASS)
void AeThreadFunctor4_ent_ent_str_b_KASSRINE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00564D40 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 00564D42 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 00564D47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00564D4D push eax
    W32(c.fs_base, c.esp);  // 00564D4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00564D55 push ecx
    Push(c, c.esi);  // 00564D56 push esi
    c.esi = c.ecx;  // 00564D57 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00564D59 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00564D5D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00564D61 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00564D65 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00564D68 mov eax, [esp+0x20]
    W32(c.esi, 0x8023B0u);  // 00564D6C mov dword ptr [esi], 0x8023B0
    c.edx = R32(c.ecx);  // 00564D72 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00564D74 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00564D77 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00564D79 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 00564D7D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 00564D80 push edx
    c.ecx = c.esi + 0x10u;  // 00564D81 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 00564D84 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x00564D91);  // 00564D8C call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 00564D91 mov eax, [esp+0x28]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00564D95 mov cl, byte ptr [eax]
    W8(c.esi + 0x14u, uint8_t((c.ecx & 0xFF)));  // 00564D97 mov byte ptr [esi+0x14], cl
    c.ecx = R32(c.esp + 0x8u);  // 00564D9A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00564D9E mov eax, esi
    c.esi = Pop(c);  // 00564DA0 pop esi
    W32(c.fs_base, c.ecx);  // 00564DA1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00564DA8 add esp, 0x10
    return Ret(c, 0x14);  // 00564DAB ret 0x14
}

// AeThreadFunctor4_ent_ent_i_str_KASSRINE_Ctor (00564E50): calls ScriptString_Copy; an SEH frame; ret 0x14 (the same code as AeThreadFunctor4_ent_ent_i_str_KASSPASS_Ctor, 0x0052BD90, of KASSPASS)
void AeThreadFunctor4_ent_ent_i_str_KASSRINE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00564E50 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 00564E52 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 00564E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00564E5D push eax
    W32(c.fs_base, c.esp);  // 00564E5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00564E65 push ecx
    Push(c, c.esi);  // 00564E66 push esi
    c.esi = c.ecx;  // 00564E67 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00564E69 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00564E6D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00564E71 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00564E75 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00564E78 mov eax, [esp+0x20]
    W32(c.esi, 0x8023ECu);  // 00564E7C mov dword ptr [esi], 0x8023EC
    c.edx = R32(c.ecx);  // 00564E82 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00564E84 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00564E87 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00564E89 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 00564E8D mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00564E90 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 00564E94 mov eax, [edx]
    Push(c, c.ecx);  // 00564E96 push ecx
    c.ecx = c.esi + 0x14u;  // 00564E97 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 00564E9A mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 00564EA2 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x00564EAA);  // 00564EA5 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00564EAA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00564EAE mov eax, esi
    c.esi = Pop(c);  // 00564EB0 pop esi
    W32(c.fs_base, c.ecx);  // 00564EB1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00564EB8 add esp, 0x10
    return Ret(c, 0x14);  // 00564EBB ret 0x14
}

// BroLvl_kassrine_RegisterKey550880 (00550880): one key of the level's map (HashMap_Index_PROLOGUE_4641E0) found or inserted (HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2) (the same code as BroLvl_oran_RegisterKey496290, 0x00496290, of ORAN)
void BroLvl_kassrine_RegisterKey550880(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00550880 sub esp, 0x10
    c.ecx = R32(0x921E04u);  // 00550883 mov ecx, [0x00921E04]
    Push(c, c.esi);  // 00550889 push esi
    c.eax = c.esp + 0x4u;  // 0055088A lea eax, [esp+0x04]
    Push(c, c.eax);  // 0055088E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0055088F add ecx, 0x19C
    W32(c.esp + 0x10u, 0x11BE7E9Bu);  // 00550895 mov dword ptr [esp+0x10], 0x11BE7E9B
    W32(c.esp + 0x8u, 0xB2C623DAu);  // 0055089D mov dword ptr [esp+0x08], 0xB2C623DA
    CallAt(c, 0x004641E0, 0x005508AA);  // 005508A5 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 005508AA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005508AE push ecx
    c.esi = c.eax;  // 005508AF mov esi, eax
    c.edx = c.esp + 0x8u;  // 005508B1 lea edx, [esp+0x08]
    Push(c, c.edx);  // 005508B5 push edx
    c.ecx = c.esi;  // 005508B6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005508BD);  // 005508B8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 005508BD mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005508C4 jnz 0x005508F7
        c.eax = c.esp + 0xCu;  // 005508C6 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 005508CA push eax
        c.ecx = c.esp + 0x8u;  // 005508CB lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005508CF push ecx
        c.ecx = c.esi;  // 005508D0 mov ecx, esi
        W32(c.esp + 0x14u, 0x11BE7E9Bu);  // 005508D2 mov dword ptr [esp+0x14], 0x11BE7E9B
        W32(c.esp + 0x18u, 0x0u);  // 005508DA mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x005508E7);  // 005508E2 call 0x004608A0
        c.eax = R32(c.eax);  // 005508E7 mov eax, [eax]
        c.edx = R32(0x8CECF4u);  // 005508E9 mov edx, [0x008CECF4]
        W32(c.eax + 0xCu, c.edx);  // 005508EF mov [eax+0x0C], edx
        c.esi = Pop(c);  // 005508F2 pop esi
        c.esp = c.esp + 0x10u;  // 005508F3 add esp, 0x10
        return Ret(c);  // 005508F6 ret
    }
    c.ecx = R32(0x8CECF4u);  // 005508F7 mov ecx, [0x008CECF4]
    W32(c.eax + 0xCu, c.ecx);  // 005508FD mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00550900 pop esi
    c.esp = c.esp + 0x10u;  // 00550901 add esp, 0x10
    return Ret(c);  // 00550904 ret
}

// BroLvl_kasserine_ReserveArray551980_KASSRINE (00551980): entity arrays reserved; calls HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE (the same code as BroLvl_kasserine_ReserveArray551630, 0x00551630, of KASSRINE)
void BroLvl_kasserine_ReserveArray551980_KASSRINE(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00551980 sub esp, 0x08
    Push(c, c.esi);  // 00551983 push esi
    c.eax = c.esp + 0x4u;  // 00551984 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00551988 push eax
    c.ecx = c.esp + 0xCu;  // 00551989 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0055198D push ecx
    c.ecx = R32(0x921E04u);  // 0055198E mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00551994 add ecx, 0x744
    W32(c.esp + 0xCu, 0xB808655Fu);  // 0055199A mov dword ptr [esp+0x0C], 0xB808655F
    W32(c.esp + 0x10u, 0x2507DC9Du);  // 005519A2 mov dword ptr [esp+0x10], 0x2507DC9D
    CallAt(c, 0x00464380, 0x005519AF);  // 005519AA call 0x00464380
    c.ecx = c.eax;  // 005519AF mov ecx, eax
    CallAt(c, 0x004612F0, 0x005519B6);  // 005519B1 call 0x004612F0
    c.esi = c.eax;  // 005519B6 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005519B8 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005519BD jnbe 0x005519CA
        Push(c, 0x4u);  // 005519BF push 0x04
        Push(c, 0x1u);  // 005519C1 push 0x01
        c.ecx = c.esi;  // 005519C3 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005519CA);  // 005519C5 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005519CA mov esi, [esi]
    c.edx = R32(0x8C8D30u);  // 005519CC mov edx, [0x008C8D30]
    c.eax = c.esp + 0x8u;  // 005519D2 lea eax, [esp+0x08]
    Push(c, c.eax);  // 005519D6 push eax
    c.ecx = c.esp + 0x8u;  // 005519D7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005519DB push ecx
    W32(c.esi, c.edx);  // 005519DC mov [esi], edx
    c.ecx = R32(0x921E04u);  // 005519DE mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 005519E4 add ecx, 0x744
    W32(c.esp + 0x10u, 0xB808655Fu);  // 005519EA mov dword ptr [esp+0x10], 0xB808655F
    W32(c.esp + 0xCu, 0xC9FC49D9u);  // 005519F2 mov dword ptr [esp+0x0C], 0xC9FC49D9
    CallAt(c, 0x00464380, 0x005519FF);  // 005519FA call 0x00464380
    c.ecx = c.eax;  // 005519FF mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551A06);  // 00551A01 call 0x004612F0
    c.esi = c.eax;  // 00551A06 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551A08 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00551A0D jnbe 0x00551A1A
        Push(c, 0x4u);  // 00551A0F push 0x04
        Push(c, 0x1u);  // 00551A11 push 0x01
        c.ecx = c.esi;  // 00551A13 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00551A1A);  // 00551A15 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00551A1A mov esi, [esi]
    c.edx = R32(0x8C8D3Cu);  // 00551A1C mov edx, [0x008C8D3C]
    c.eax = c.esp + 0x8u;  // 00551A22 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00551A26 push eax
    c.ecx = c.esp + 0x8u;  // 00551A27 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00551A2B push ecx
    W32(c.esi, c.edx);  // 00551A2C mov [esi], edx
    c.ecx = R32(0x921E04u);  // 00551A2E mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00551A34 add ecx, 0x744
    W32(c.esp + 0x10u, 0xB975341Au);  // 00551A3A mov dword ptr [esp+0x10], 0xB975341A
    W32(c.esp + 0xCu, 0x2128BD5Au);  // 00551A42 mov dword ptr [esp+0x0C], 0x2128BD5A
    CallAt(c, 0x00464380, 0x00551A4F);  // 00551A4A call 0x00464380
    c.ecx = c.eax;  // 00551A4F mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551A56);  // 00551A51 call 0x004612F0
    c.esi = c.eax;  // 00551A56 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551A58 mov eax, [esi+0x08]
    if (int32_t(c.eax) != 0) {  // 00551A5D jbe 0x00551A6E
        c.esi = R32(c.esi);  // 00551A5F mov esi, [esi]
        c.edx = R32(0x8C8D48u);  // 00551A61 mov edx, [0x008C8D48]
        W32(c.esi, c.edx);  // 00551A67 mov [esi], edx
        c.esi = Pop(c);  // 00551A69 pop esi
        c.esp = c.esp + 0x8u;  // 00551A6A add esp, 0x08
        return Ret(c);  // 00551A6D ret
    }
    Push(c, 0x4u);  // 00551A6E push 0x04
    Push(c, 0x1u);  // 00551A70 push 0x01
    c.ecx = c.esi;  // 00551A72 mov ecx, esi
    CallAt(c, 0x0045D480, 0x00551A79);  // 00551A74 call 0x0045D480
    c.esi = R32(c.esi);  // 00551A79 mov esi, [esi]
    c.eax = R32(0x8C8D48u);  // 00551A7B mov eax, [0x008C8D48]
    W32(c.esi, c.eax);  // 00551A80 mov [esi], eax
    c.esi = Pop(c);  // 00551A82 pop esi
    c.esp = c.esp + 0x8u;  // 00551A83 add esp, 0x08
    return Ret(c);  // 00551A86 ret
}

// BroLvl_kassrine_FriendlyChainTriggersOff (0053B270): the trigger_friendlychain triggers read and turned off; the texts trigger_friendlychain; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, BroScr_TriggerOff, Scr_Free; a loop; an SEH frame (the same code as BroLvl_kasspass_FriendlyChainTriggersOff, 0x004FBC80, of KASSPASS)
void BroLvl_kassrine_FriendlyChainTriggersOff(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0053B270 push 0xFFFFFFFF
    Push(c, 0x349F40u);  // 0053B272 push 0x349F40
    c.eax = R32(c.fs_base);  // 0053B277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053B27D push eax
    W32(c.fs_base, c.esp);  // 0053B27E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0053B285 sub esp, 0x14
    Push(c, c.ebx);  // 0053B288 push ebx
    c.ebx = 0u;  // 0053B289 xor ebx, ebx
    Push(c, c.esi);  // 0053B28B push esi
    W32(c.esp + 0x10u, c.ebx);  // 0053B28C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0053B290 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0053B294 mov [esp+0x18], ebx
    Push(c, 0x8353B8u);  // 0053B298 push 0x8353B8
    c.ecx = c.esp + 0xCu;  // 0053B29D lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 0053B2A1 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0053B2AA);  // 0053B2A5 call 0x0011EB50
    Push(c, c.ebx);  // 0053B2AA push ebx
    c.ecx = c.esp + 0x14u;  // 0053B2AB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0053B2AF push ecx
    c.eax = 0xD786B4Cu;  // 0053B2B0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0053B2B5 push eax
    c.edx = c.esp + 0x14u;  // 0053B2B6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0053B2BA push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0053B2BB mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x0053B2C5);  // 0053B2C0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0053B2C5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0053B2C8 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0053B2CC mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0053B2D5);  // 0053B2D0 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0053B2D5 mov ecx, [esp+0x18]
    c.eax = 0u;  // 0053B2D9 xor eax, eax
    c.esi = 0u;  // 0053B2DB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0053B2DF setnle al
    if (c.eax == c.ebx) goto loc_0053B32E;  // 0053B2E4 jz 0x0053B32E
loc_0053B2E6:
    if (c.esi < c.ecx) {  // 0053B2E8 jnb 0x0053B2F3
        c.eax = R32(c.esp + 0x10u);  // 0053B2EA mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0053B2EE lea eax, [eax+esi*4]
        goto loc_0053B30B;  // 0053B2F1 jmp 0x0053B30B
    }
    c.eax = c.esi + 0x1u;  // 0053B2F3 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0053B2F6 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0053B2F9 push ecx
    Push(c, c.eax);  // 0053B2FA push eax
    c.ecx = c.esp + 0x18u;  // 0053B2FB lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0053B304);  // 0053B2FF call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0053B304 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 0053B308 lea eax, [edx+esi*4]
loc_0053B30B:
    c.eax = R32(c.eax);  // 0053B30B mov eax, [eax]
    Push(c, c.ecx);  // 0053B30D push ecx
    c.ecx = c.esp;  // 0053B30E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0053B310 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 0053B314 mov [ecx], eax
    CallAt(c, 0x0019B830, 0x0053B31B);  // 0053B316 call 0x0019B830
    c.ecx = R32(c.esp + 0x1Cu);  // 0053B31B mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0053B31F add esp, 0x04
    c.esi = c.esi + 1u;  // 0053B322 inc esi
    c.eax = 0u;  // 0053B323 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0053B327 setl al
    if (c.eax != c.ebx) goto loc_0053B2E6;  // 0053B32C jnz 0x0053B2E6
loc_0053B32E:
    c.eax = R32(c.esp + 0x10u);  // 0053B32E mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0053B334 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 0053B33C jz 0x0053B347
        Push(c, c.eax);  // 0053B33E push eax
        CallAt(c, 0x002F5E10, 0x0053B344);  // 0053B33F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0053B344 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0053B347 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 0053B34B pop esi
    W32(c.fs_base, c.ecx);  // 0053B34C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053B353 pop ebx
    c.esp = c.esp + 0x20u;  // 0053B354 add esp, 0x20
    return Ret(c);  // 0053B357 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00533950) { decomp::Bro_kasserine_pass__MissionFail_KASSRINE(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_KASSRINE (00536C70): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
static void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_KASSRINE(X86Context& c) {
    if (c.ecx != 0x50DF2A42u) {  // 00536C76 jz 0x00536C7B
        c.eax = 0u;  // 00536C78 xor eax, eax
        return Ret(c);  // 00536C7A ret
    }
    if (c.eax != 0) {  // 00536C7D jz 0x00536C8D
        c.ecx = R32(0x8C8D24u);  // 00536C7F mov ecx, [0x008C8D24]
        W32(c.eax, c.ecx);  // 00536C85 mov [eax], ecx
        c.eax = R32(0x8C8D24u);  // 00536C87 mov eax, [0x008C8D24]
        return Ret(c);  // 00536C8C ret
    }
    W32(0x8C8D24u, c.edx);  // 00536C8D mov [0x008C8D24], edx
    c.eax = c.edx;  // 00536C93 mov eax, edx
    return Ret(c);  // 00536C95 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00536C70) { decomp::exact::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_KASSRINE(ctx); }
DECOMP_FUNC(005378F0) { decomp::BroLvl_kassrine_AnimCallByNames(ctx); }
DECOMP_FUNC(00564950) { decomp::LevelScript_kassrine_ModuleEntry(ctx); }
DECOMP_FUNC(00564D40) { decomp::AeThreadFunctor4_ent_ent_str_b_KASSRINE_Ctor(ctx); }
DECOMP_FUNC(00564E50) { decomp::AeThreadFunctor4_ent_ent_i_str_KASSRINE_Ctor(ctx); }
DECOMP_FUNC(00550880) { decomp::BroLvl_kassrine_RegisterKey550880(ctx); }
DECOMP_FUNC(00551980) { decomp::BroLvl_kasserine_ReserveArray551980_KASSRINE(ctx); }
DECOMP_FUNC(0053B270) { decomp::BroLvl_kassrine_FriendlyChainTriggersOff(ctx); }
