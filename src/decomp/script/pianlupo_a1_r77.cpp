// script / PIANLUPO mission section, agent 1 round 77: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_piano_lupo_WaitTillLoop_603FD0 (00603FD0): a piece of FUN_00603f20 (+0xB0); the texts ev6_track_swicher1, BG_PIANO_EXT_2, ev6_track_swicher2, BG_Piano_Stukas; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroScr_MusicStopThenPlay; the script interface's 0x922188, 0x9221C4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitTillLoop_603FD0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00603FD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00603FD6 push 0xFFFFFFFF
    Push(c, 0x3530BCu);  // 00603FD8 push 0x3530BC
    Push(c, c.eax);  // 00603FDD push eax
    c.eax = R32(0x921F04u);  // 00603FDE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00603FE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00603FEA sub esp, 0x14
    ua = c.eax;
    Push(c, c.ebx);  // 00603FEF push ebx
    Push(c, c.ebp);  // 00603FF0 push ebp
    Push(c, c.esi);  // 00603FF1 push esi
    Push(c, c.edi);  // 00603FF2 push edi
    if (ua != 0) {  // 00603FF3 jz 0x00603FFA
        c.eax = c.eax + 0x4u;  // 00603FF5 add eax, 0x04
        goto loc_00603FFC;  // 00603FF8 jmp 0x00603FFC
    }
    c.eax = 0u;  // 00603FFA xor eax, eax
loc_00603FFC:
    c.eax = R32(c.eax);  // 00603FFC mov eax, [eax]
    Push(c, 0xA7CCEF47u);  // 00603FFE push 0xA7CCEF47
    Push(c, c.eax);  // 00604003 push eax
    CallAt(c, R32(0x922188u), 0x0060400A);  // 00604004 call [0x00922188]
    c.ebx = 0xE2A210CFu;  // 0060400A mov ebx, 0xE2A210CF
    c.esp = c.esp + 0x8u;  // 0060400F add esp, 0x08
    c.ebp = c.ebx;  // 00604012 mov ebp, ebx
    c.edi = c.edi | 0xFFFFFFFFu;  // 00604014 or edi, 0xFFFFFFFF
    goto loc_00604020;  // 00604017 jmp 0x00604020
loc_00604020:
    Push(c, 0x80DE60u);  // 00604020 push 0x80DE60
    c.ecx = c.esp + 0x14u;  // 00604025 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060402E);  // 00604029 call 0x0011EB50
    Push(c, 0x0u);  // 0060402E push 0x00
    Push(c, 0x0u);  // 00604030 push 0x00
    Push(c, 0x0u);  // 00604032 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00604034 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00604038 push 0xD786B4C
    Push(c, c.eax);  // 0060403D push eax
    W32(c.esp + 0x40u, 0x0u);  // 0060403E mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060404C);  // 00604046 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060404C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060404F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00604053 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00604055 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0060405E);  // 00604059 call 0x0011D640
    Push(c, c.ebx);  // 0060405E push ebx
    Push(c, c.ecx);  // 0060405F push ecx
    c.eax = c.esp;  // 00604060 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00604062 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00604066 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060406D);  // 00604068 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060406D add esp, 0x08
    Push(c, 0x80DE50u);  // 00604070 push 0x80DE50
    c.ecx = c.esp + 0x18u;  // 00604075 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0060407E);  // 00604079 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0060407E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00604082 push ecx
    W32(c.esp + 0x30u, 0x1u);  // 00604083 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x00182650, 0x00604090);  // 0060408B call 0x00182650
    c.esp = c.esp + 0x4u;  // 00604090 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00604093 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 00604097 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006040A0);  // 0060409B call 0x0011D640
    Push(c, 0x80DE3Cu);  // 006040A0 push 0x80DE3C
    c.ecx = c.esp + 0x1Cu;  // 006040A5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006040AE);  // 006040A9 call 0x0011EB50
    Push(c, 0x0u);  // 006040AE push 0x00
    Push(c, 0x0u);  // 006040B0 push 0x00
    Push(c, 0x0u);  // 006040B2 push 0x00
    c.edx = c.esp + 0x24u;  // 006040B4 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006040B8 push 0xD786B4C
    Push(c, c.edx);  // 006040BD push edx
    W32(c.esp + 0x40u, 0x2u);  // 006040BE mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x006040CC);  // 006040C6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006040CC add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006040CF lea ecx, [esp+0x18]
    c.esi = c.eax;  // 006040D3 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 006040D5 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006040DE);  // 006040D9 call 0x0011D640
    Push(c, c.ebp);  // 006040DE push ebp
    Push(c, c.ecx);  // 006040DF push ecx
    c.eax = c.esp;  // 006040E0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006040E2 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006040E6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006040ED);  // 006040E8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006040ED add esp, 0x08
    Push(c, 0x80DE2Cu);  // 006040F0 push 0x80DE2C
    c.ecx = c.esp + 0x20u;  // 006040F5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006040FE);  // 006040F9 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 006040FE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00604102 push eax
    W32(c.esp + 0x30u, 0x3u);  // 00604103 mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x00182650, 0x00604110);  // 0060410B call 0x00182650
    c.esp = c.esp + 0x4u;  // 00604110 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 00604113 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edi);  // 00604117 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00604120);  // 0060411B call 0x0011D640
    goto loc_00604020;  // 00604120 jmp 0x00604020
}

// BroLvl_piano_lupo_PanzerIVDeath_Wait_605990 (00605990): the texts v_panzerIV_d1, vehicle_explode, explo_metal_rand; calls ScrField_Slot_D6EAFAD9, ScriptString_SetText, ScrField_Slot_CC2BACA1, ScrField_Slot_D70ABFB1, Scr_Wait; the script interface's 0x9221DC, 0x9228B0, 0x922548, 0x922B20, 0x922444, 0x92289C
void BroLvl_piano_lupo_PanzerIVDeath_Wait_605990(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00605990 sub esp, 0x18
    Push(c, c.esi);  // 00605993 push esi
    c.esi = R32(c.esp + 0x24u);  // 00605994 mov esi, [esp+0x24]
    Push(c, 0x80E0D0u);  // 00605998 push 0x80E0D0
    Push(c, c.ecx);  // 0060599D push ecx
    c.eax = c.esp;  // 0060599E mov eax, esp
    W32(c.eax, c.esi);  // 006059A0 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x006059A7);  // 006059A2 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 006059A7 add esp, 0x04
    c.ecx = c.eax;  // 006059AA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006059B1);  // 006059AC call 0x0011DD20
    Push(c, 0x7F4E40u);  // 006059B1 push 0x7F4E40
    Push(c, c.ecx);  // 006059B6 push ecx
    c.eax = c.esp;  // 006059B7 mov eax, esp
    W32(c.eax, c.esi);  // 006059B9 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x006059C0);  // 006059BB call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 006059C0 add esp, 0x04
    c.ecx = c.eax;  // 006059C3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006059CA);  // 006059C5 call 0x0011DD20
    Push(c, 0x8007A8u);  // 006059CA push 0x8007A8
    Push(c, c.ecx);  // 006059CF push ecx
    c.eax = c.esp;  // 006059D0 mov eax, esp
    W32(c.eax, c.esi);  // 006059D2 mov [eax], esi
    CallAt(c, 0x0012E570, 0x006059D9);  // 006059D4 call 0x0012E570
    c.esp = c.esp + 0x4u;  // 006059D9 add esp, 0x04
    c.ecx = c.eax;  // 006059DC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006059E3);  // 006059DE call 0x0011DD20
    c.esi = R32(c.esp + 0x20u);  // 006059E3 mov esi, [esp+0x20]
    Push(c, 0x80E0D0u);  // 006059E7 push 0x80E0D0
    Push(c, c.ecx);  // 006059EC push ecx
    c.eax = c.esp;  // 006059ED mov eax, esp
    W32(c.eax, c.esi);  // 006059EF mov [eax], esi
    CallAt(c, 0x0012CF80, 0x006059F6);  // 006059F1 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 006059F6 add esp, 0x04
    c.ecx = c.eax;  // 006059F9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00605A00);  // 006059FB call 0x0011DD20
    Push(c, 0x7F4E40u);  // 00605A00 push 0x7F4E40
    Push(c, c.ecx);  // 00605A05 push ecx
    c.eax = c.esp;  // 00605A06 mov eax, esp
    W32(c.eax, c.esi);  // 00605A08 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x00605A0F);  // 00605A0A call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 00605A0F add esp, 0x04
    c.ecx = c.eax;  // 00605A12 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00605A19);  // 00605A14 call 0x0011DD20
    Push(c, 0x8007A8u);  // 00605A19 push 0x8007A8
    Push(c, c.ecx);  // 00605A1E push ecx
    c.eax = c.esp;  // 00605A1F mov eax, esp
    W32(c.eax, c.esi);  // 00605A21 mov [eax], esi
    CallAt(c, 0x0012E570, 0x00605A28);  // 00605A23 call 0x0012E570
    c.esp = c.esp + 0x4u;  // 00605A28 add esp, 0x04
    c.ecx = c.eax;  // 00605A2B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00605A32);  // 00605A2D call 0x0011DD20
    Push(c, c.ecx);  // 00605A32 push ecx
    c.eax = c.esp;  // 00605A33 mov eax, esp
    W32(c.eax, c.esi);  // 00605A35 mov [eax], esi
    CallAt(c, 0x0012E570, 0x00605A3C);  // 00605A37 call 0x0012E570
    Push(c, 0x0u);  // 00605A3C push 0x00
    Push(c, 0x0u);  // 00605A3E push 0x00
    Push(c, 0x0u);  // 00605A40 push 0x00
    Push(c, c.eax);  // 00605A42 push eax
    Push(c, c.esi);  // 00605A43 push esi
    CallAt(c, R32(0x9221DCu), 0x00605A4A);  // 00605A44 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00605A4A add esp, 0x14
    c.eax = c.esp;  // 00605A4D mov eax, esp
    W32(c.eax, c.esi);  // 00605A4F mov [eax], esi
    CallAt(c, 0x0012BC60, 0x00605A56);  // 00605A51 call 0x0012BC60
    Push(c, 0x0u);  // 00605A56 push 0x00
    Push(c, 0x0u);  // 00605A58 push 0x00
    Push(c, 0x0u);  // 00605A5A push 0x00
    Push(c, c.eax);  // 00605A5C push eax
    Push(c, c.esi);  // 00605A5D push esi
    CallAt(c, R32(0x9221DCu), 0x00605A64);  // 00605A5E call [0x009221DC]
    Push(c, c.esi);  // 00605A64 push esi
    CallAt(c, R32(0x9228B0u), 0x00605A6B);  // 00605A65 call [0x009228B0]
    c.esp = c.esp + 0x18u;  // 00605A6B add esp, 0x18
    c.eax = c.esp;  // 00605A6E mov eax, esp
    W32(c.eax, c.esi);  // 00605A70 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x00605A77);  // 00605A72 call 0x0012CF80
    c.ecx = R32(0x921F04u);  // 00605A77 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x844u);  // 00605A7D mov edx, [ecx+0x844]
    Push(c, c.edx);  // 00605A83 push edx
    Push(c, c.eax);  // 00605A84 push eax
    Push(c, c.esi);  // 00605A85 push esi
    CallAt(c, R32(0x922548u), 0x00605A8C);  // 00605A86 call [0x00922548]
    c.eax = c.esp + 0x20u;  // 00605A8C lea eax, [esp+0x20]
    Push(c, c.esi);  // 00605A90 push esi
    Push(c, c.eax);  // 00605A91 push eax
    CallAt(c, R32(0x922B20u), 0x00605A98);  // 00605A92 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00605A98 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00605A9A mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00605A9E mov edx, [eax+0x04]
    Push(c, 0x45002000u);  // 00605AA1 push 0x45002000
    c.ecx = c.esp + 0x20u;  // 00605AA6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00605AAA push ecx
    W32(c.esp + 0x28u, c.edx);  // 00605AAB mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00605AAF mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00605AB2 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 00605AB7 push 0x3ECCCCCD
    W32(c.esp + 0x34u, c.eax);  // 00605ABC mov [esp+0x34], eax
    CallAt(c, R32(0x922444u), 0x00605AC6);  // 00605AC0 call [0x00922444]
    Push(c, 0x40400000u);  // 00605AC6 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00605AD0);  // 00605ACB call 0x0011E4F0
    Push(c, c.esi);  // 00605AD0 push esi
    CallAt(c, R32(0x92289Cu), 0x00605AD7);  // 00605AD1 call [0x0092289C]
    c.esp = c.esp + 0x30u;  // 00605AD7 add esp, 0x30
    c.esi = Pop(c);  // 00605ADA pop esi
    c.esp = c.esp + 0x18u;  // 00605ADB add esp, 0x18
    return Ret(c);  // 00605ADE ret
}

// BroLvl_piano_lupo_StukaTracker_WaitFramesLoop_606BE0 (00606BE0): the texts death, end stuka tracker, active, current; calls Scr_EndOnString, ScriptString_FromText, ScriptString_Release, Scr_WaitFrames; the script interface's 0x922B20, 0x9222AC, 0x9222BC, 0x9222CC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_StukaTracker_WaitFramesLoop_606BE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00606BE0 push 0xFFFFFFFF
    Push(c, 0x353486u);  // 00606BE2 push 0x353486
    c.eax = R32(c.fs_base);  // 00606BE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00606BED push eax
    W32(c.fs_base, c.esp);  // 00606BEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00606BF5 sub esp, 0x34
    Push(c, c.esi);  // 00606BF8 push esi
    Push(c, c.edi);  // 00606BF9 push edi
    c.edi = R32(c.esp + 0x4Cu);  // 00606BFA mov edi, [esp+0x4C]
    Push(c, 0x831F60u);  // 00606BFE push 0x831F60
    Push(c, c.ecx);  // 00606C03 push ecx
    c.eax = c.esp;  // 00606C04 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00606C06 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 00606C0A mov [eax], edi
    CallAt(c, 0x0011D930, 0x00606C11);  // 00606C0C call 0x0011D930
    c.eax = R32(0x921F04u);  // 00606C11 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00606C16 add esp, 0x08
    if (c.eax != 0) {  // 00606C1B jz 0x00606C22
        c.ecx = c.eax + 0x4u;  // 00606C1D lea ecx, [eax+0x04]
        goto loc_00606C24;  // 00606C20 jmp 0x00606C24
    }
    c.ecx = 0u;  // 00606C22 xor ecx, ecx
loc_00606C24:
    Push(c, 0x80E2DCu);  // 00606C24 push 0x80E2DC
    Push(c, c.ecx);  // 00606C29 push ecx
    c.ecx = R32(c.ecx);  // 00606C2A mov ecx, [ecx]
    c.eax = c.esp;  // 00606C2C mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00606C2E mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 00606C32 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00606C39);  // 00606C34 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00606C39 add esp, 0x08
    Push(c, 0x82DFEBu);  // 00606C3C push 0x82DFEB
    c.ecx = c.esp + 0xCu;  // 00606C41 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00606C4A);  // 00606C45 call 0x0011EB50
    Push(c, 0x83AECCu);  // 00606C4A push 0x83AECC
    c.ecx = c.esp + 0x50u;  // 00606C4F lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, 0x0u);  // 00606C53 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x00606C60);  // 00606C5B call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 00606C60 lea edx, [esp+0x24]
    Push(c, c.edi);  // 00606C64 push edi
    Push(c, c.edx);  // 00606C65 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00606C66 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x922B20u), 0x00606C71);  // 00606C6B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00606C71 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00606C73 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00606C76 mov eax, [eax+0x08]
    c.esi = R32(c.esp + 0x58u);  // 00606C79 mov esi, [esp+0x58]
    W32(c.esp + 0x14u, c.ecx);  // 00606C7D mov [esp+0x14], ecx
    c.ecx = c.esp + 0x14u;  // 00606C81 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00606C85 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00606C86 mov [esp+0x1C], edx
    c.edx = c.esp + 0x14u;  // 00606C8A lea edx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 00606C8E mov [esp+0x20], eax
    Push(c, c.edx);  // 00606C92 push edx
    c.eax = c.esp + 0x5Cu;  // 00606C93 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00606C97 push eax
    Push(c, c.esi);  // 00606C98 push esi
    CallAt(c, R32(0x9222ACu), 0x00606C9F);  // 00606C99 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 00606C9F add esp, 0x18
    c.ecx = c.esp + 0x4Cu;  // 00606CA2 lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 00606CA6 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x00606CB0);  // 00606CAB call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00606CB0 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00606CB4 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00606CC1);  // 00606CBC call 0x0011D640
    Push(c, 0x83AE6Cu);  // 00606CC1 push 0x83AE6C
    c.ecx = c.esp + 0x50u;  // 00606CC6 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x00606CCF);  // 00606CCA call 0x0011EB50
    c.ecx = c.esp + 0x4Cu;  // 00606CCF lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00606CD3 push ecx
    Push(c, c.esi);  // 00606CD4 push esi
    W32(c.esp + 0x4Cu, 0x2u);  // 00606CD5 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9222BCu), 0x00606CE3);  // 00606CDD call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00606CE3 add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 00606CE6 lea ecx, [esp+0x4C]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00606CEA mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00606CF7);  // 00606CF2 call 0x0011D640
loc_00606CF7:
    c.edx = c.esp + 0x30u;  // 00606CF7 lea edx, [esp+0x30]
    Push(c, c.edi);  // 00606CFB push edi
    Push(c, c.edx);  // 00606CFC push edx
    CallAt(c, R32(0x922B20u), 0x00606D03);  // 00606CFD call [0x00922B20]
    c.ecx = R32(c.eax);  // 00606D03 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00606D05 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00606D09 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x20u;  // 00606D0C lea ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 00606D10 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00606D14 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00606D17 push ecx
    Push(c, c.esi);  // 00606D18 push esi
    W32(c.esp + 0x30u, c.eax);  // 00606D19 mov [esp+0x30], eax
    CallAt(c, R32(0x9222CCu), 0x00606D23);  // 00606D1D call [0x009222CC]
    Push(c, 0x0u);  // 00606D23 push 0x00
    CallAt(c, 0x0011E540, 0x00606D2A);  // 00606D25 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 00606D2A add esp, 0x14
    goto loc_00606CF7;  // 00606D2D jmp 0x00606CF7
}

// BroLvl_piano_lupo_HanomagDeath_WaitTill_60F0A0 (0060F0A0): the texts v_hanomag_d1, vehicle_explode, BAN_BLO_Takethatyalousy; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x922548, 0x9221DC, 0x922B20, 0x922428, 0x92220C; an SEH frame
void BroLvl_piano_lupo_HanomagDeath_WaitTill_60F0A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060F0A0 push 0xFFFFFFFF
    Push(c, 0x353D04u);  // 0060F0A2 push 0x353D04
    c.eax = R32(c.fs_base);  // 0060F0A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060F0AD push eax
    W32(c.fs_base, c.esp);  // 0060F0AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0060F0B5 sub esp, 0x2C
    Push(c, c.esi);  // 0060F0B8 push esi
    c.esi = R32(c.esp + 0x40u);  // 0060F0B9 mov esi, [esp+0x40]
    c.eax = 0x6730AE8u;  // 0060F0BD mov eax, 0x6730AE8
    Push(c, c.eax);  // 0060F0C2 push eax
    Push(c, c.ecx);  // 0060F0C3 push ecx
    c.eax = c.esp;  // 0060F0C4 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0060F0C6 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0060F0CA mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060F0D1);  // 0060F0CC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060F0D1 add esp, 0x08
    Push(c, 0x80ECE8u);  // 0060F0D4 push 0x80ECE8
    c.ecx = c.esp + 0x44u;  // 0060F0D9 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0060F0E2);  // 0060F0DD call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0060F0E2 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x844u);  // 0060F0E7 mov eax, [eax+0x844]
    Push(c, c.eax);  // 0060F0ED push eax
    c.ecx = c.esp + 0x44u;  // 0060F0EE lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0060F0F2 push ecx
    Push(c, c.esi);  // 0060F0F3 push esi
    W32(c.esp + 0x44u, 0x0u);  // 0060F0F4 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x922548u), 0x0060F102);  // 0060F0FC call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0060F102 add esp, 0x0C
    c.ecx = c.esp + 0x40u;  // 0060F105 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0060F109 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060F116);  // 0060F111 call 0x0011D640
    Push(c, 0x7F4E40u);  // 0060F116 push 0x7F4E40
    c.ecx = c.esp + 0x44u;  // 0060F11B lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0060F124);  // 0060F11F call 0x0011EB50
    Push(c, 0x0u);  // 0060F124 push 0x00
    Push(c, 0x0u);  // 0060F126 push 0x00
    Push(c, 0x0u);  // 0060F128 push 0x00
    c.edx = c.esp + 0x4Cu;  // 0060F12A lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0060F12E push edx
    Push(c, c.esi);  // 0060F12F push esi
    W32(c.esp + 0x4Cu, 0x1u);  // 0060F130 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221DCu), 0x0060F13E);  // 0060F138 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0060F13E add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 0060F141 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0060F145 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060F152);  // 0060F14D call 0x0011D640
    c.eax = c.esp + 0x24u;  // 0060F152 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0060F156 push esi
    Push(c, c.eax);  // 0060F157 push eax
    CallAt(c, R32(0x922B20u), 0x0060F15E);  // 0060F158 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060F15E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0060F160 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0060F163 mov eax, [eax+0x08]
    Push(c, 0x43480000u);  // 0060F166 push 0x43480000
    W32(c.esp + 0x18u, c.ecx);  // 0060F16B mov [esp+0x18], ecx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0060F16F movss xmm2, dword ptr [esp+0x18]
    Push(c, 0x43C80000u);  // 0060F175 push 0x43C80000
    W32(c.esp + 0x24u, c.eax);  // 0060F17A mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0060F17E movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 0060F184 addss xmm0, [0x007E5BF0]
    c.ecx = c.esp + 0x28u;  // 0060F18C lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.edx);  // 0060F190 mov [esp+0x20], edx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0060F194 movss xmm1, dword ptr [esp+0x20]
    Push(c, 0x44480000u);  // 0060F19A push 0x44480000
    Push(c, c.ecx);  // 0060F19F push ecx
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0060F1A0 movss [esp+0x30], xmm2
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0060F1A6 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0060F1AC movss [esp+0x38], xmm0
    CallAt(c, R32(0x922428u), 0x0060F1B8);  // 0060F1B2 call [0x00922428]
    c.edx = R32(0x921F04u);  // 0060F1B8 mov edx, [0x00921F04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x950u)));  // 0060F1BE mov al, byte ptr [edx+0x950]
    c.esp = c.esp + 0x18u;  // 0060F1C4 add esp, 0x18
    if ((c.eax & 0xFF) == 0) {  // 0060F1C9 jnz 0x0060F21D
        Push(c, 0x8088CCu);  // 0060F1CB push 0x8088CC
        c.ecx = c.esp + 0x8u;  // 0060F1D0 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0060F1D9);  // 0060F1D4 call 0x0011EB50
        c.eax = R32(0x921F04u);  // 0060F1D9 mov eax, [0x00921F04]
        c.eax = R32(c.eax + 0x854u);  // 0060F1DE mov eax, [eax+0x854]
        Push(c, 0x0u);  // 0060F1E4 push 0x00
        Push(c, 0x0u);  // 0060F1E6 push 0x00
        c.ecx = c.esp + 0xCu;  // 0060F1E8 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0060F1EC push ecx
        Push(c, c.eax);  // 0060F1ED push eax
        W32(c.esp + 0x48u, 0x2u);  // 0060F1EE mov dword ptr [esp+0x48], 0x02
        CallAt(c, R32(0x92220Cu), 0x0060F1FC);  // 0060F1F6 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 0060F1FC add esp, 0x10
        c.ecx = c.esp + 0x4u;  // 0060F1FF lea ecx, [esp+0x04]
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0060F203 mov dword ptr [esp+0x38], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0060F210);  // 0060F20B call 0x0011D640
        c.edx = R32(0x921F04u);  // 0060F210 mov edx, [0x00921F04]
        W8(c.edx + 0x950u, uint8_t(0x1u));  // 0060F216 mov byte ptr [edx+0x950], 0x01
    }
    c.ecx = R32(c.esp + 0x30u);  // 0060F21D mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 0060F221 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060F228 pop esi
    c.esp = c.esp + 0x38u;  // 0060F229 add esp, 0x38
    return Ret(c);  // 0060F22C ret
}

// BroLvl_piano_lupo_SpawnMangin_WaitNotify_612FA0 (00612FA0): the texts ev5_naval_guy, finished spawning, mangin; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScriptString_Copy; the script interface's 0x9221C4, 0x922520, 0x922C44, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo_SpawnMangin_WaitNotify_612FA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00612FA0 push 0xFFFFFFFF
    Push(c, 0x35401Cu);  // 00612FA2 push 0x35401C
    c.eax = R32(c.fs_base);  // 00612FA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00612FAD push eax
    W32(c.fs_base, c.esp);  // 00612FAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00612FB5 sub esp, 0x08
    Push(c, c.ebx);  // 00612FB8 push ebx
    Push(c, c.ebp);  // 00612FB9 push ebp
    Push(c, c.esi);  // 00612FBA push esi
    Push(c, c.edi);  // 00612FBB push edi
    Push(c, 0x80F0A0u);  // 00612FBC push 0x80F0A0
    c.ecx = c.esp + 0x14u;  // 00612FC1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00612FCA);  // 00612FC5 call 0x0011EB50
    Push(c, 0x0u);  // 00612FCA push 0x00
    Push(c, 0x0u);  // 00612FCC push 0x00
    Push(c, 0x0u);  // 00612FCE push 0x00
    c.eax = c.esp + 0x1Cu;  // 00612FD0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00612FD4 push 0xD786B4C
    Push(c, c.eax);  // 00612FD9 push eax
    W32(c.esp + 0x34u, 0x0u);  // 00612FDA mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x00612FE8);  // 00612FE2 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00612FE8 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00612FEB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00612FEE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00612FF2 mov esi, eax
    W32(c.esp + 0x20u, c.edi);  // 00612FF4 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x00612FFD);  // 00612FF8 call 0x0011D640
    Push(c, 0x0u);  // 00612FFD push 0x00
    Push(c, c.esi);  // 00612FFF push esi
    CallAt(c, R32(0x922520u), 0x00613006);  // 00613000 call [0x00922520]
    c.ecx = R32(0x921F04u);  // 00613006 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0061300C add esp, 0x08
    W32(c.ecx + 0x95Cu, c.eax);  // 0061300F mov [ecx+0x95C], eax
    c.edx = R32(0x921F04u);  // 00613015 mov edx, [0x00921F04]
    Push(c, 0x7F6000u);  // 0061301B push 0x7F6000
    Push(c, c.ecx);  // 00613020 push ecx
    c.ecx = R32(c.edx + 0x95Cu);  // 00613021 mov ecx, [edx+0x95C]
    c.eax = c.esp;  // 00613027 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00613029 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0061302D mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00613034);  // 0061302F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00613034 add esp, 0x08
    Push(c, 0x80F098u);  // 00613037 push 0x80F098
    c.ecx = c.esp + 0x14u;  // 0061303C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00613045);  // 00613040 call 0x0011EB50
    c.esi = R32(0x921F04u);  // 00613045 mov esi, [0x00921F04]
    Push(c, c.ecx);  // 0061304B push ecx
    c.edx = c.esp + 0x14u;  // 0061304C lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00613050 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00613052 mov [esp+0x18], esp
    Push(c, c.edx);  // 00613056 push edx
    W32(c.esp + 0x28u, 0x1u);  // 00613057 mov dword ptr [esp+0x28], 0x01
    c.esi = c.esi + 0x95Cu;  // 0061305F add esi, 0x95C
    CallAt(c, 0x0011D5E0, 0x0061306A);  // 00613065 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0061306A mov eax, [esi]
    Push(c, c.eax);  // 0061306C push eax
    CallAt(c, R32(0x922C44u), 0x00613073);  // 0061306D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00613073 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00613076 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 0061307A mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x00613083);  // 0061307E call 0x0011D640
    c.eax = R32(0x922EC0u);  // 00613083 mov eax, [0x00922EC0]
    c.ecx = R32(0x921F04u);  // 00613088 mov ecx, [0x00921F04]
    LoadSS(c, 0, R32(0x922EACu));  // 0061308E movss xmm0, dword ptr [0x00922EAC]
    c.esi = R32(c.ecx + 0x95Cu);  // 00613096 mov esi, [ecx+0x95C]
    Push(c, 0x1Cu);  // 0061309C push 0x1C
    c.edi = c.eax;  // 0061309E mov edi, eax
    c.ebx = c.eax;  // 006130A0 mov ebx, eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006130A2 movss [esp+0x14], xmm0
    c.ebp = c.eax;  // 006130A8 mov ebp, eax
    CallAt(c, R32(0x922928u), 0x006130B0);  // 006130AA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006130B0 add esp, 0x04
    if (c.eax != 0) {  // 006130B5 jz 0x006130D9
        c.edx = R32(c.esp + 0x10u);  // 006130B7 mov edx, [esp+0x10]
        W32(c.eax, 0x7F49F8u);  // 006130BB mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 006130C1 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 006130C8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 006130CB mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 006130CE mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebx);  // 006130D1 mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.edi);  // 006130D4 mov [eax+0x18], edi
        goto loc_006130DB;  // 006130D7 jmp 0x006130DB
    }
    c.eax = 0u;  // 006130D9 xor eax, eax
loc_006130DB:
    Push(c, 0x0u);  // 006130DB push 0x00
    Push(c, c.eax);  // 006130DD push eax
    Push(c, c.esi);  // 006130DE push esi
    Push(c, 0x0u);  // 006130DF push 0x00
    Push(c, 0x0u);  // 006130E1 push 0x00
    Push(c, 0x0u);  // 006130E3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006130EB);  // 006130E5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 006130EB mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 006130EF add esp, 0x18
    c.edi = Pop(c);  // 006130F2 pop edi
    c.esi = Pop(c);  // 006130F3 pop esi
    c.ebp = Pop(c);  // 006130F4 pop ebp
    W32(c.fs_base, c.ecx);  // 006130F5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006130FC pop ebx
    c.esp = c.esp + 0x14u;  // 006130FD add esp, 0x14
    return Ret(c);  // 00613100 ret
}

// BroLvl_piano_lupo_Ev8HawkinsHit_WaitTill_616770 (00616770): a piece of BroLvl_piano_lupo_Ev8HawkinsHit (+0x3C0); the texts PIA_E08L23_MAN_FireMissio, PIA_E08L24_MAN_LetsHopeTh; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x92220C, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo_Ev8HawkinsHit_WaitTill_616770(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00616770 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00616776 push 0xFFFFFFFF
    Push(c, 0x354470u);  // 00616778 push 0x354470
    Push(c, c.eax);  // 0061677D push eax
    c.eax = R32(c.esp + 0x10u);  // 0061677E mov eax, [esp+0x10]
    W32(c.fs_base, c.esp);  // 00616782 mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00616789 push ebx
    Push(c, c.esi);  // 0061678A push esi
    Push(c, 0xCE166F92u);  // 0061678B push 0xCE166F92
    Push(c, c.eax);  // 00616790 push eax
    CallAt(c, R32(0x922188u), 0x00616797);  // 00616791 call [0x00922188]
    c.eax = R32(0x921F04u);  // 00616797 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0061679C add esp, 0x08
    if (c.eax != 0) {  // 006167A1 jz 0x006167A8
        c.ecx = c.eax + 0x4u;  // 006167A3 lea ecx, [eax+0x04]
        goto loc_006167AA;  // 006167A6 jmp 0x006167AA
    }
    c.ecx = 0u;  // 006167A8 xor ecx, ecx
loc_006167AA:
    c.eax = 0xC1FBA840u;  // 006167AA mov eax, 0xC1FBA840
    Push(c, c.eax);  // 006167AF push eax
    Push(c, c.ecx);  // 006167B0 push ecx
    c.ecx = R32(c.ecx);  // 006167B1 mov ecx, [ecx]
    c.eax = c.esp;  // 006167B3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006167B5 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006167B9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006167C0);  // 006167BB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006167C0 add esp, 0x08
    Push(c, 0x80F6B8u);  // 006167C3 push 0x80F6B8
    c.ecx = c.esp + 0x1Cu;  // 006167C8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006167D1);  // 006167CC call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006167D1 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 006167D7 mov eax, [edx+0x95C]
    Push(c, 0x0u);  // 006167DD push 0x00
    Push(c, 0x87C3B29Fu);  // 006167DF push 0x87C3B29F
    c.ecx = c.esp + 0x20u;  // 006167E4 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006167E8 push ecx
    Push(c, c.eax);  // 006167E9 push eax
    W32(c.esp + 0x20u, 0x0u);  // 006167EA mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x006167F8);  // 006167F2 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006167F8 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006167FB add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0x18u;  // 00616800 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00616804 setnz bl
    W32(c.esp + 0x10u, c.esi);  // 00616807 mov [esp+0x10], esi
    CallAt(c, 0x0011D640, 0x00616810);  // 0061680B call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00616812 jz 0x00616837
        c.edx = R32(0x921F04u);  // 00616814 mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0061681A mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0061681F push eax
        Push(c, c.ecx);  // 00616820 push ecx
        c.ecx = R32(c.edx + 0x95Cu);  // 00616821 mov ecx, [edx+0x95C]
        c.eax = c.esp;  // 00616827 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00616829 mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 0061682D mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00616834);  // 0061682F call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00616834 add esp, 0x08
    }
    Push(c, 0x3FC00000u);  // 00616837 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00616841);  // 0061683C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00616841 add esp, 0x04
    Push(c, 0x80F69Cu);  // 00616844 push 0x80F69C
    c.ecx = c.esp + 0x1Cu;  // 00616849 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00616852);  // 0061684D call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00616852 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00616858 mov eax, [edx+0x95C]
    Push(c, 0x0u);  // 0061685E push 0x00
    Push(c, 0x87C3B29Fu);  // 00616860 push 0x87C3B29F
    c.ecx = c.esp + 0x20u;  // 00616865 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00616869 push ecx
    Push(c, c.eax);  // 0061686A push eax
    W32(c.esp + 0x20u, 0x1u);  // 0061686B mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x00616879);  // 00616873 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00616879 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0061687C lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.esi);  // 00616880 mov [esp+0x10], esi
    CallAt(c, 0x0011D640, 0x00616889);  // 00616884 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00616889 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00616890 jz 0x00616897
        c.eax = c.eax + 0x4u;  // 00616892 add eax, 0x04
        goto loc_00616899;  // 00616895 jmp 0x00616899
    }
    c.eax = 0u;  // 00616897 xor eax, eax
loc_00616899:
    c.esi = R32(c.eax);  // 00616899 mov esi, [eax]
    Push(c, 0xCu);  // 0061689B push 0x0C
    CallAt(c, R32(0x922928u), 0x006168A3);  // 0061689D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006168A3 add esp, 0x04
    if (c.eax != 0) {  // 006168A8 jz 0x006168BC
        W32(c.eax, 0x7F5BA0u);  // 006168AA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6056E0u);  // 006168B0 mov dword ptr [eax+0x04], 0x6056E0
        W32(c.eax + 0x8u, c.esi);  // 006168B7 mov [eax+0x08], esi
        goto loc_006168BE;  // 006168BA jmp 0x006168BE
    }
    c.eax = 0u;  // 006168BC xor eax, eax
loc_006168BE:
    Push(c, 0x0u);  // 006168BE push 0x00
    Push(c, c.eax);  // 006168C0 push eax
    Push(c, c.esi);  // 006168C1 push esi
    Push(c, 0x0u);  // 006168C2 push 0x00
    Push(c, 0x0u);  // 006168C4 push 0x00
    Push(c, 0x0u);  // 006168C6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006168CE);  // 006168C8 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 006168CE mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 006168D2 add esp, 0x18
    c.esi = Pop(c);  // 006168D5 pop esi
    W32(c.fs_base, c.ecx);  // 006168D6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006168DD pop ebx
    c.esp = c.esp + 0xCu;  // 006168DE add esp, 0x0C
    return Ret(c);  // 006168E1 ret
}

// BroLvl_piano_lupo_Ev1Redshirts_RunOnLoop_61C530 (0061C530): a piece of BroLvl_piano_lupo_Ev1Redshirts (+0x1230); calls Scr_WaitTillOutputEnt_ORAN, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE; the script interface's 0x922188, 0x922B90; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_Ev1Redshirts_RunOnLoop_61C530(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F04u);  // 0061C530 mov eax, [0x00921F04]
    c.esp = c.esp - 0x20u;  // 0061C535 sub esp, 0x20
    ua = c.eax;
    Push(c, c.ebx);  // 0061C53A push ebx
    Push(c, c.ebp);  // 0061C53B push ebp
    Push(c, c.esi);  // 0061C53C push esi
    Push(c, c.edi);  // 0061C53D push edi
    if (ua != 0) {  // 0061C53E jz 0x0061C545
        c.eax = c.eax + 0x4u;  // 0061C540 add eax, 0x04
        goto loc_0061C547;  // 0061C543 jmp 0x0061C547
    }
    c.eax = 0u;  // 0061C545 xor eax, eax
loc_0061C547:
    c.eax = R32(c.eax);  // 0061C547 mov eax, [eax]
    Push(c, 0x9CB8657Au);  // 0061C549 push 0x9CB8657A
    Push(c, c.eax);  // 0061C54E push eax
    CallAt(c, R32(0x922188u), 0x0061C555);  // 0061C54F call [0x00922188]
    c.ebx = R32(c.esp + 0x3Cu);  // 0061C555 mov ebx, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 0061C559 add esp, 0x08
    W32(c.esp + 0x10u, 0x0u);  // 0061C55C mov dword ptr [esp+0x10], 0x00
    c.ebp = 0xE2A210CFu;  // 0061C564 mov ebp, 0xE2A210CF
    c.esp = c.esp;  // 0061C569 lea esp, [esp]
loc_0061C570:
    c.eax = c.esp + 0x10u;  // 0061C570 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0061C574 push eax
    Push(c, c.ebp);  // 0061C575 push ebp
    Push(c, c.ecx);  // 0061C576 push ecx
    c.eax = c.esp;  // 0061C577 mov eax, esp
    W32(c.eax, c.ebx);  // 0061C579 mov [eax], ebx
    CallAt(c, 0x004B1590, 0x0061C580);  // 0061C57B call 0x004B1590
    c.edi = R32(c.esp + 0x1Cu);  // 0061C580 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 0061C584 push edi
    CallAt(c, R32(0x922B90u), 0x0061C58B);  // 0061C585 call [0x00922B90]
    c.ecx = 0u;  // 0061C58B xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 0061C58D add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0061C592 setnle cl
    c.eax = c.ecx;  // 0061C595 mov eax, ecx
    if (c.eax == 0) goto loc_0061C570;  // 0061C599 jz 0x0061C570
    Push(c, c.edi);  // 0061C59B push edi
    CallAt(c, 0x0011DB20, 0x0061C5A1);  // 0061C59C call 0x0011DB20
    c.esi = c.eax;  // 0061C5A1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061C5A3 add esp, 0x04
    if (c.esi == 0) {  // 0061C5A8 jnz 0x0061C5AF
        c.esi = 0x922E94u;  // 0061C5AA mov esi, 0x922E94
    }
    Push(c, 0xE3659D25u);  // 0061C5AF push 0xE3659D25
    c.ecx = c.esi;  // 0061C5B4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0061C5BB);  // 0061C5B6 call 0x0011DB70
    if (c.eax == 0) {  // 0061C5BD jnz 0x0061C5DA
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0061C5BF mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x34u, uint8_t((c.edx & 0xFF)));  // 0061C5C5 mov byte ptr [esp+0x34], dl
        c.eax = R32(c.esp + 0x34u);  // 0061C5C9 mov eax, [esp+0x34]
        Push(c, c.eax);  // 0061C5CD push eax
        Push(c, 0xE3659D25u);  // 0061C5CE push 0xE3659D25
        c.ecx = c.esi;  // 0061C5D3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0061C5DA);  // 0061C5D5 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0061C570;  // 0061C5DD jnz 0x0061C570
    Push(c, c.edi);  // 0061C5DF push edi
    CallAt(c, 0x0011DB20, 0x0061C5E5);  // 0061C5E0 call 0x0011DB20
    c.esi = c.eax;  // 0061C5E5 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061C5E7 add esp, 0x04
    if (c.esi == 0) {  // 0061C5EC jnz 0x0061C5F3
        c.esi = 0x922E94u;  // 0061C5EE mov esi, 0x922E94
    }
    Push(c, 0xE3659D25u);  // 0061C5F3 push 0xE3659D25
    c.ecx = c.esi;  // 0061C5F8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0061C5FF);  // 0061C5FA call 0x0011DB70
    if (c.eax == 0) {  // 0061C601 jnz 0x0061C61E
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0061C603 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 0061C609 mov byte ptr [esp+0x14], cl
        c.edx = R32(c.esp + 0x14u);  // 0061C60D mov edx, [esp+0x14]
        Push(c, c.edx);  // 0061C611 push edx
        Push(c, 0xE3659D25u);  // 0061C612 push 0xE3659D25
        c.ecx = c.esi;  // 0061C617 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0061C61E);  // 0061C619 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB58u));  // 0061C61E movss xmm0, dword ptr [0x0083EB58]
    W8(c.eax, uint8_t(0x1u));  // 0061C626 mov byte ptr [eax], 0x01
    c.eax = c.esp + 0x18u;  // 0061C629 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0061C62D push eax
    c.ecx = c.esp + 0x20u;  // 0061C62E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0061C632 push ecx
    c.edx = c.esp + 0x28u;  // 0061C633 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0061C637 push edx
    c.eax = c.esp + 0x30u;  // 0061C638 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0061C63C push eax
    c.ecx = c.esp + 0x38u;  // 0061C63D lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0061C641 push ecx
    c.edx = c.esp + 0x40u;  // 0061C642 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0061C646 push edx
    Push(c, c.ecx);  // 0061C647 push ecx
    c.eax = c.esp;  // 0061C648 mov eax, esp
    Push(c, 0x171920u);  // 0061C64A push 0x171920
    Push(c, 0x0u);  // 0061C64F push 0x00
    Push(c, 0x0u);  // 0061C651 push 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0061C653 movss [esp+0x4C], xmm0
    c.xmm[0] = X86Xmm{};  // 0061C659 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0061C65C push 0x00
    Push(c, 0x0u);  // 0061C65E push 0x00
    W32(c.esp + 0x48u, 0xC8u);  // 0061C660 mov dword ptr [esp+0x48], 0xC8
    W32(c.esp + 0x4Cu, 0xE1u);  // 0061C668 mov dword ptr [esp+0x4C], 0xE1
    W32(c.esp + 0x50u, 0x400u);  // 0061C670 mov dword ptr [esp+0x50], 0x400
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0061C678 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, 0x2u);  // 0061C67E mov dword ptr [esp+0x5C], 0x02
    W32(c.eax, c.edi);  // 0061C686 mov [eax], edi
    CallAt(c, 0x0045B8F0, 0x0061C68D);  // 0061C688 call 0x0045B8F0
    c.esp = c.esp + 0x30u;  // 0061C68D add esp, 0x30
    goto loc_0061C570;  // 0061C690 jmp 0x0061C570
}

// BroLvl_piano_lupo_Ev5AlliedFighters_WaitNotifyLoop_61F9F0 (0061F9F0): the texts ev5_allied_fighters, finished spawning; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrWait_NotifyName, Scr_Free; the script interface's 0x922520, 0x922DF4, 0x922D0C, 0x922C5C, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_piano_lupo_Ev5AlliedFighters_WaitNotifyLoop_61F9F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0061F9F0 push 0xFFFFFFFF
    Push(c, 0x354D20u);  // 0061F9F2 push 0x354D20
    c.eax = R32(c.fs_base);  // 0061F9F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061F9FD push eax
    W32(c.fs_base, c.esp);  // 0061F9FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0061FA05 sub esp, 0x10
    Push(c, c.ebx);  // 0061FA08 push ebx
    c.ebx = 0u;  // 0061FA09 xor ebx, ebx
    Push(c, c.esi);  // 0061FA0B push esi
    Push(c, c.edi);  // 0061FA0C push edi
    W32(c.esp + 0x10u, c.ebx);  // 0061FA0D mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0061FA11 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0061FA15 mov [esp+0x18], ebx
    Push(c, 0x81036Cu);  // 0061FA19 push 0x81036C
    c.ecx = c.esp + 0x10u;  // 0061FA1E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 0061FA22 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0061FA2B);  // 0061FA26 call 0x0011EB50
    Push(c, c.ebx);  // 0061FA2B push ebx
    c.ecx = c.esp + 0x14u;  // 0061FA2C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0061FA30 push ecx
    c.eax = 0xD786B4Cu;  // 0061FA31 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0061FA36 push eax
    c.edx = c.esp + 0x18u;  // 0061FA37 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0061FA3B push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0061FA3C mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x0061FA46);  // 0061FA41 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0061FA46 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0061FA49 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0061FA4D mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0061FA56);  // 0061FA51 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0061FA56 mov ecx, [esp+0x18]
    c.eax = 0u;  // 0061FA5A xor eax, eax
    c.edi = 0u;  // 0061FA5C xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0061FA60 setnle al
    if (c.eax == c.ebx) goto loc_0061FB1D;  // 0061FA65 jz 0x0061FB1D
    goto loc_0061FA70;  // 0061FA6B jmp 0x0061FA70
loc_0061FA70:
    if (c.edi < c.ecx) {  // 0061FA72 jnb 0x0061FA7D
        c.eax = R32(c.esp + 0x10u);  // 0061FA74 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi * 4;  // 0061FA78 lea eax, [eax+edi*4]
        goto loc_0061FA95;  // 0061FA7B jmp 0x0061FA95
    }
    c.eax = c.edi + 0x1u;  // 0061FA7D lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0061FA80 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0061FA83 push ecx
    Push(c, c.eax);  // 0061FA84 push eax
    c.ecx = c.esp + 0x18u;  // 0061FA85 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0061FA8E);  // 0061FA89 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0061FA8E mov edx, [esp+0x10]
    c.eax = c.edx + c.edi * 4;  // 0061FA92 lea eax, [edx+edi*4]
loc_0061FA95:
    c.eax = R32(c.eax);  // 0061FA95 mov eax, [eax]
    Push(c, c.ebx);  // 0061FA97 push ebx
    Push(c, c.eax);  // 0061FA98 push eax
    CallAt(c, R32(0x922520u), 0x0061FA9F);  // 0061FA99 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0061FA9F add esp, 0x08
    Push(c, 0x7F6000u);  // 0061FAA2 push 0x7F6000
    Push(c, c.ecx);  // 0061FAA7 push ecx
    c.esi = c.eax;  // 0061FAA8 mov esi, eax
    c.eax = c.esp;  // 0061FAAA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0061FAAC mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0061FAB0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0061FAB7);  // 0061FAB2 call 0x0011E750
    Push(c, 0x40800000u);  // 0061FAB7 push 0x40800000
    Push(c, c.esi);  // 0061FABC push esi
    CallAt(c, R32(0x922DF4u), 0x0061FAC3);  // 0061FABD call [0x00922DF4]
    Push(c, 0x461C4000u);  // 0061FAC3 push 0x461C4000
    Push(c, c.esi);  // 0061FAC8 push esi
    CallAt(c, R32(0x922D0Cu), 0x0061FACF);  // 0061FAC9 call [0x00922D0C]
    Push(c, c.ebx);  // 0061FACF push ebx
    Push(c, c.esi);  // 0061FAD0 push esi
    CallAt(c, R32(0x922C5Cu), 0x0061FAD7);  // 0061FAD1 call [0x00922C5C]
    Push(c, 0xCu);  // 0061FAD7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061FADF);  // 0061FAD9 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0061FADF add esp, 0x24
    if (c.eax != c.ebx) {  // 0061FAE4 jz 0x0061FAF8
        W32(c.eax, 0x7F5BA0u);  // 0061FAE6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60E210u);  // 0061FAEC mov dword ptr [eax+0x04], 0x60E210
        W32(c.eax + 0x8u, c.esi);  // 0061FAF3 mov [eax+0x08], esi
        goto loc_0061FAFA;  // 0061FAF6 jmp 0x0061FAFA
    }
    c.eax = 0u;  // 0061FAF8 xor eax, eax
loc_0061FAFA:
    Push(c, c.ebx);  // 0061FAFA push ebx
    Push(c, c.eax);  // 0061FAFB push eax
    Push(c, c.esi);  // 0061FAFC push esi
    Push(c, c.ebx);  // 0061FAFD push ebx
    Push(c, c.ebx);  // 0061FAFE push ebx
    Push(c, c.ebx);  // 0061FAFF push ebx
    CallAt(c, R32(0x92216Cu), 0x0061FB06);  // 0061FB00 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0061FB06 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0061FB0A add esp, 0x18
    c.edi = c.edi + 1u;  // 0061FB0D inc edi
    c.eax = 0u;  // 0061FB0E xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0061FB12 setl al
    if (c.eax != c.ebx) goto loc_0061FA70;  // 0061FB17 jnz 0x0061FA70
loc_0061FB1D:
    c.eax = R32(c.esp + 0x10u);  // 0061FB1D mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0061FB23 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 0061FB2B jz 0x0061FB36
        Push(c, c.eax);  // 0061FB2D push eax
        CallAt(c, 0x002F5E10, 0x0061FB33);  // 0061FB2E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061FB33 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0061FB36 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0061FB3A pop edi
    c.esi = Pop(c);  // 0061FB3B pop esi
    W32(c.fs_base, c.ecx);  // 0061FB3C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061FB43 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0061FB44 add esp, 0x1C
    return Ret(c);  // 0061FB47 ret
}

// BroLvl_piano_lupo_Event5Mangin_WaitTillLoop_621350 (00621350): a piece of BroLvl_piano_lupo_Event5Mangin (+0x300); calls Scr_AddThreadImport, Scr_WaitTill; the script interface's 0x922188, 0x922AC0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_Event5Mangin_WaitTillLoop_621350(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F04u);  // 00621350 mov eax, [0x00921F04]
    c.esp = c.esp - 0x30u;  // 00621355 sub esp, 0x30
    ua = c.eax;
    Push(c, c.ebx);  // 0062135A push ebx
    Push(c, c.ebp);  // 0062135B push ebp
    Push(c, c.esi);  // 0062135C push esi
    Push(c, c.edi);  // 0062135D push edi
    if (ua != 0) {  // 0062135E jz 0x00621365
        c.eax = c.eax + 0x4u;  // 00621360 add eax, 0x04
        goto loc_00621367;  // 00621363 jmp 0x00621367
    }
    c.eax = 0u;  // 00621365 xor eax, eax
loc_00621367:
    c.eax = R32(c.eax);  // 00621367 mov eax, [eax]
    Push(c, 0x674B4D0Au);  // 00621369 push 0x674B4D0A
    Push(c, c.eax);  // 0062136E push eax
    CallAt(c, R32(0x922188u), 0x00621375);  // 0062136F call [0x00922188]
    c.eax = R32(c.esp + 0x50u);  // 00621375 mov eax, [esp+0x50]
    c.esi = R32(c.esp + 0x4Cu);  // 00621379 mov esi, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 0062137D add esp, 0x08
    c.edi = 0u;  // 00621380 xor edi, edi
    if (c.eax != 0x1u) goto loc_006213A9;  // 00621385 jnz 0x006213A9
    c.edi = R32(0x8CA01Cu);  // 00621387 mov edi, [0x008CA01C]
loc_0062138D:
    Push(c, c.ecx);  // 0062138D push ecx
    c.eax = c.esp;  // 0062138E mov eax, esp
    Push(c, 0x606FF0u);  // 00621390 push 0x606FF0
    Push(c, 0x0u);  // 00621395 push 0x00
    Push(c, 0x0u);  // 00621397 push 0x00
    Push(c, 0x0u);  // 00621399 push 0x00
    Push(c, 0x0u);  // 0062139B push 0x00
    W32(c.eax, c.esi);  // 0062139D mov [eax], esi
    CallAt(c, 0x0011A910, 0x006213A4);  // 0062139F call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006213A4 add esp, 0x18
    goto loc_006213E8;  // 006213A7 jmp 0x006213E8
loc_006213A9:
    if (c.eax == 0x2u) {  // 006213AC jnz 0x006213B6
        c.edi = R32(0x8CA028u);  // 006213AE mov edi, [0x008CA028]
        goto loc_0062138D;  // 006213B4 jmp 0x0062138D
    }
    if (c.eax == 0x3u) {  // 006213B9 jnz 0x006213C3
        c.edi = R32(0x8CA034u);  // 006213BB mov edi, [0x008CA034]
        goto loc_0062138D;  // 006213C1 jmp 0x0062138D
    }
    if (c.eax == 0x4u) {  // 006213C6 jnz 0x006213D0
        c.edi = R32(0x8CA010u);  // 006213C8 mov edi, [0x008CA010]
        goto loc_006213E8;  // 006213CE jmp 0x006213E8
    }
    if (c.eax == 0x5u) {  // 006213D3 jnz 0x006213DD
        c.edi = R32(0x8CA058u);  // 006213D5 mov edi, [0x008CA058]
        goto loc_006213E8;  // 006213DB jmp 0x006213E8
    }
    if (c.eax != 0x6u) goto loc_006213E8;  // 006213E0 jnz 0x006213E8
    c.edi = R32(0x8CA004u);  // 006213E2 mov edi, [0x008CA004]
loc_006213E8:
    c.ebp = R32(c.esp + 0x4Cu);  // 006213E8 mov ebp, [esp+0x4C]
    c.ebx = 0x54E3B2B6u;  // 006213EC mov ebx, 0x54E3B2B6
loc_006213F1:
    c.eax = c.esp + 0x28u;  // 006213F1 lea eax, [esp+0x28]
    Push(c, c.ebp);  // 006213F5 push ebp
    Push(c, c.eax);  // 006213F6 push eax
    CallAt(c, R32(0x922AC0u), 0x006213FD);  // 006213F7 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 006213FD mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 006213FF mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00621403 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00621406 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0062140A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 0062140D lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 00621411 push esi
    Push(c, c.ecx);  // 00621412 push ecx
    W32(c.esp + 0x28u, c.eax);  // 00621413 mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x0062141D);  // 00621417 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062141D mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0062141F mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00621423 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00621426 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0062142A mov edx, [eax+0x08]
    Push(c, c.edi);  // 0062142D push edi
    c.eax = c.esp + 0x24u;  // 0062142E lea eax, [esp+0x24]
    Push(c, c.eax);  // 00621432 push eax
    c.ecx = c.esp + 0x34u;  // 00621433 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00621437 push ecx
    Push(c, 0x54E3B2B6u);  // 00621438 push 0x54E3B2B6
    Push(c, c.esi);  // 0062143D push esi
    W32(c.esp + 0x48u, c.edx);  // 0062143E mov [esp+0x48], edx
    CallAt(c, R32(0x9224C0u), 0x00621448);  // 00621442 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00621448 add esp, 0x24
    Push(c, c.ebx);  // 0062144B push ebx
    Push(c, c.ecx);  // 0062144C push ecx
    c.eax = c.esp;  // 0062144D mov eax, esp
    W32(c.eax, c.esi);  // 0062144F mov [eax], esi
    CallAt(c, 0x0011E570, 0x00621456);  // 00621451 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00621456 add esp, 0x08
    goto loc_006213F1;  // 00621459 jmp 0x006213F1
}

// BroLvl_piano_lupo_RunOnLoop_625290 (00625290): the texts fire, m1_fire_world_flash, garand_fire; calls ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x922210, 0x9221DC; a loop; an SEH frame
void BroLvl_piano_lupo_RunOnLoop_625290(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00625290 push 0xFFFFFFFF
    Push(c, 0x35521Au);  // 00625292 push 0x35521A
    c.eax = R32(c.fs_base);  // 00625297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062529D push eax
    W32(c.fs_base, c.esp);  // 0062529E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006252A5 sub esp, 0x0C
    Push(c, c.ebx);  // 006252A8 push ebx
    Push(c, c.esi);  // 006252A9 push esi
    c.esi = R32(c.esp + 0x24u);  // 006252AA mov esi, [esp+0x24]
    Push(c, c.edi);  // 006252AE push edi
    Push(c, 0xA9055BAAu);  // 006252AF push 0xA9055BAA
    Push(c, c.esi);  // 006252B4 push esi
    CallAt(c, R32(0x922188u), 0x006252BB);  // 006252B5 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006252BB add esp, 0x08
    c.ebx = 0u;  // 006252BE xor ebx, ebx
    Push(c, c.ebx);  // 006252C0 push ebx
    c.ecx = c.esp + 0x2Cu;  // 006252C1 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D5D0, 0x006252CA);  // 006252C5 call 0x0011D5D0
    Push(c, c.esi);  // 006252CA push esi
    W32(c.esp + 0x24u, c.ebx);  // 006252CB mov [esp+0x24], ebx
    CallAt(c, R32(0x922210u), 0x006252D5);  // 006252CF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006252D5 add esp, 0x04
    if (c.eax == 0) goto loc_00625390;  // 006252DA jz 0x00625390
    c.edi = 0x54E3B2B6u;  // 006252E0 mov edi, 0x54E3B2B6
loc_006252E5:
    c.eax = c.esp + 0x28u;  // 006252E5 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006252E9 push eax
    Push(c, c.edi);  // 006252EA push edi
    Push(c, c.ecx);  // 006252EB push ecx
    c.eax = c.esp;  // 006252EC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006252EE mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006252F2 mov [eax], esi
    CallAt(c, 0x004B14F0, 0x006252F9);  // 006252F4 call 0x004B14F0
    c.eax = R32(c.esp + 0x34u);  // 006252F9 mov eax, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 006252FD add esp, 0x0C
    if (c.eax == c.ebx) goto loc_0062537E;  // 00625302 jz 0x0062537E
    c.ecx = c.esp + 0x28u;  // 00625304 lea ecx, [esp+0x28]
    Push(c, 0x82C09Cu);  // 00625308 push 0x82C09C
    Push(c, c.ecx);  // 0062530D push ecx
    CallAt(c, 0x0011D7C0, 0x00625313);  // 0062530E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00625313 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0062537E;  // 00625318 jz 0x0062537E
    Push(c, 0x80E364u);  // 0062531A push 0x80E364
    c.ecx = c.esp + 0x10u;  // 0062531F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00625328);  // 00625323 call 0x0011EB50
    Push(c, c.ebx);  // 00625328 push ebx
    Push(c, c.ebx);  // 00625329 push ebx
    Push(c, c.ebx);  // 0062532A push ebx
    c.edx = c.esp + 0x18u;  // 0062532B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0062532F push edx
    Push(c, c.esi);  // 00625330 push esi
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00625331 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221DCu), 0x0062533C);  // 00625336 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062533C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0062533F lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00625343 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0062534C);  // 00625347 call 0x0011D640
    Push(c, 0x80EEE0u);  // 0062534C push 0x80EEE0
    c.ecx = c.esp + 0x14u;  // 00625351 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062535A);  // 00625355 call 0x0011EB50
    Push(c, c.ebx);  // 0062535A push ebx
    Push(c, c.ebx);  // 0062535B push ebx
    Push(c, c.ebx);  // 0062535C push ebx
    c.eax = c.esp + 0x1Cu;  // 0062535D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00625361 push eax
    Push(c, c.esi);  // 00625362 push esi
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00625363 mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221DCu), 0x0062536E);  // 00625368 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062536E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00625371 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00625375 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0062537E);  // 00625379 call 0x0011D640
loc_0062537E:
    Push(c, c.esi);  // 0062537E push esi
    CallAt(c, R32(0x922210u), 0x00625385);  // 0062537F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00625385 add esp, 0x04
    if (c.eax != 0) goto loc_006252E5;  // 0062538A jnz 0x006252E5
loc_00625390:
    c.ecx = c.esp + 0x28u;  // 00625390 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00625394 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006253A1);  // 0062539C call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006253A1 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006253A5 pop edi
    c.esi = Pop(c);  // 006253A6 pop esi
    W32(c.fs_base, c.ecx);  // 006253A7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006253AE pop ebx
    c.esp = c.esp + 0x18u;  // 006253AF add esp, 0x18
    return Ret(c);  // 006253B2 ret
}

// BroLvl_piano_lupo_WaitLoop_625AD0 (00625AD0): the texts axis; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_Free; the script interface's 0x922188, 0x9223D0, 0x92220C; a loop; an SEH frame
void BroLvl_piano_lupo_WaitLoop_625AD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00625AD0 push 0xFFFFFFFF
    Push(c, 0x3552BAu);  // 00625AD2 push 0x3552BA
    c.eax = R32(c.fs_base);  // 00625AD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00625ADD push eax
    W32(c.fs_base, c.esp);  // 00625ADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00625AE5 sub esp, 0x10
    Push(c, c.ebx);  // 00625AE8 push ebx
    Push(c, c.esi);  // 00625AE9 push esi
    c.eax = R32(0x921F04u);  // 00625AEA mov eax, [0x00921F04]
    c.esi = 0u;  // 00625AEF xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x20u, c.esi);  // 00625AF3 mov [esp+0x20], esi
    if (ua != ub) {  // 00625AF7 jz 0x00625AFE
        c.eax = c.eax + 0x4u;  // 00625AF9 add eax, 0x04
        goto loc_00625B00;  // 00625AFC jmp 0x00625B00
    }
    c.eax = 0u;  // 00625AFE xor eax, eax
loc_00625B00:
    c.eax = R32(c.eax);  // 00625B00 mov eax, [eax]
    Push(c, 0xD70E427Fu);  // 00625B02 push 0xD70E427F
    Push(c, c.eax);  // 00625B07 push eax
    CallAt(c, R32(0x922188u), 0x00625B0E);  // 00625B08 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00625B0E add esp, 0x08
    W32(c.esp + 0xCu, c.esi);  // 00625B11 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 00625B15 mov [esp+0x10], esi
    W32(c.esp + 0x14u, c.esi);  // 00625B19 mov [esp+0x14], esi
    SetLow8(c.ebx, 0x1u);  // 00625B1D mov bl, 0x01
    Push(c, 0x83208Cu);  // 00625B1F push 0x83208C
    c.ecx = c.esp + 0xCu;  // 00625B24 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00625B28 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011EB50, 0x00625B31);  // 00625B2C call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00625B31 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00625B35 push eax
    c.ecx = c.esp + 0x10u;  // 00625B36 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00625B3A push ecx
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 00625B3B mov byte ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9223D0u), 0x00625B46);  // 00625B40 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00625B46 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00625B49 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00625B4D mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00625B56);  // 00625B51 call 0x0011D640
    goto loc_00625B60;  // 00625B56 jmp 0x00625B60
loc_00625B60:
    Push(c, 0x83208Cu);  // 00625B60 push 0x83208C
    c.ecx = c.esp + 0xCu;  // 00625B65 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00625B6E);  // 00625B69 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00625B6E lea edx, [esp+0x08]
    Push(c, c.edx);  // 00625B72 push edx
    c.eax = c.esp + 0x10u;  // 00625B73 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00625B77 push eax
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 00625B78 mov byte ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9223D0u), 0x00625B83);  // 00625B7D call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00625B83 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00625B86 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00625B8A mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00625B93);  // 00625B8E call 0x0011D640
    if (int32_t(R32(c.esp + 0x14u)) > int32_t(c.esi)) {  // 00625B97 jle 0x00625BA8
        Push(c, 0x3F800000u);  // 00625B99 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x00625BA3);  // 00625B9E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00625BA3 add esp, 0x04
        goto loc_00625B60;  // 00625BA6 jmp 0x00625B60
    }
    c.ecx = R32(c.esp + 0x30u);  // 00625BA8 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00625BAC push ecx
    CallAt(c, 0x0011E4F0, 0x00625BB2);  // 00625BAD call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 00625BB2 mov eax, [esp+0x2C]
    Push(c, c.esi);  // 00625BB6 push esi
    Push(c, c.esi);  // 00625BB7 push esi
    c.edx = c.esp + 0x38u;  // 00625BB8 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00625BBC push edx
    Push(c, c.eax);  // 00625BBD push eax
    CallAt(c, R32(0x92220Cu), 0x00625BC4);  // 00625BBE call [0x0092220C]
    c.eax = R32(c.esp + 0x20u);  // 00625BC4 mov eax, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 00625BC8 add esp, 0x14
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00625BCD mov byte ptr [esp+0x20], 0x00
    if (ua != ub) {  // 00625BD2 jz 0x00625BDD
        Push(c, c.eax);  // 00625BD4 push eax
        CallAt(c, 0x002F5E10, 0x00625BDA);  // 00625BD5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00625BDA add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00625BDD lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00625BE1 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00625BEE);  // 00625BE9 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00625BEE mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 00625BF2 pop esi
    W32(c.fs_base, c.ecx);  // 00625BF3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00625BFA pop ebx
    c.esp = c.esp + 0x1Cu;  // 00625BFB add esp, 0x1C
    return Ret(c);  // 00625BFE ret
}

// BroLvl_piano_lupo_WaitLoop_626750 (00626750): a piece of FUN_006266a0 (+0xB0); calls Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922B94; a loop; an SEH frame
void BroLvl_piano_lupo_WaitLoop_626750(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00626750 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00626756 push 0xFFFFFFFF
    Push(c, 0x35537Bu);  // 00626758 push 0x35537B
    Push(c, c.eax);  // 0062675D push eax
    W32(c.fs_base, c.esp);  // 0062675E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00626765 push ebx
    Push(c, c.ebp);  // 00626766 push ebp
    Push(c, c.esi);  // 00626767 push esi
    Push(c, c.edi);  // 00626768 push edi
    c.ecx = R32(c.esp + 0x34u);  // 00626769 mov ecx, [esp+0x34]
    c.ebx = 0u;  // 0062676D xor ebx, ebx
    W32(c.esp + 0x34u, c.ecx);  // 0062676F mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00626773 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00626780 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 00626784 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 00626788 jnp 0x00626793
        Push(c, c.ecx);  // 0062678A push ecx
        CallAt(c, 0x0011E4F0, 0x00626790);  // 0062678B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00626790 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00626793 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 00626797 mov ebp, [esp+0x24]
    c.eax = 0u;  // 0062679B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0062679F setnle al
    if (c.eax == c.ebx) goto loc_00626829;  // 006267A4 jz 0x00626829
    c.esi = 0x1u;  // 006267AA mov esi, 0x01
loc_006267B0:
    c.ecx = R32(c.esp + 0x2Cu);  // 006267B0 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006267B4 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006267B9 jb 0x006267CD
        c.eax = c.esi + 0x3u;  // 006267BB lea eax, [esi+0x03]
        Push(c, c.eax);  // 006267BE push eax
        Push(c, c.esi);  // 006267BF push esi
        c.ecx = c.esp + 0x2Cu;  // 006267C0 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006267C9);  // 006267C4 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006267C9 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006267CD lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006267D0 mov eax, edi
    c.eax = R32(c.eax);  // 006267D2 mov eax, [eax]
    Push(c, c.eax);  // 006267D4 push eax
    CallAt(c, R32(0x922210u), 0x006267DB);  // 006267D5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006267DB add esp, 0x04
    if (c.eax != 0) {  // 006267E0 jz 0x00626813
        c.ecx = R32(c.esp + 0x2Cu);  // 006267E2 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006267E6 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006267EB jb 0x00626802
            c.ecx = c.esi + 0x3u;  // 006267ED lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006267F0 push ecx
            Push(c, c.esi);  // 006267F1 push esi
            c.ecx = c.esp + 0x2Cu;  // 006267F2 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006267FB);  // 006267F6 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 006267FB mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006267FF lea edi, [ebx+ebp*1]
        }
        c.edx = R32(c.esp + 0x30u);  // 00626802 mov edx, [esp+0x30]
        c.eax = R32(c.edi);  // 00626806 mov eax, [edi]
        Push(c, c.edx);  // 00626808 push edx
        Push(c, c.eax);  // 00626809 push eax
        CallAt(c, R32(0x922B94u), 0x00626810);  // 0062680A call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 00626810 add esp, 0x08
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00626813 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00626817 inc esi
    c.eax = 0u;  // 00626818 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0062681A add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 0062681D lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 00626822 setl al
    if (c.eax != 0) goto loc_006267B0;  // 00626827 jnz 0x006267B0
loc_00626829:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062682B mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00626833 jz 0x0062683E
        Push(c, c.ebp);  // 00626835 push ebp
        CallAt(c, 0x002F5E10, 0x0062683B);  // 00626836 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062683B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0062683E mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00626842 pop edi
    c.esi = Pop(c);  // 00626843 pop esi
    c.ebp = Pop(c);  // 00626844 pop ebp
    W32(c.fs_base, c.ecx);  // 00626845 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062684C pop ebx
    c.esp = c.esp + 0xCu;  // 0062684D add esp, 0x0C
    return Ret(c);  // 00626850 ret
}

// BroLvl_piano_lupo_Ev4BridgeSpawners_Wait_62A360 (0062A360): a piece of BroLvl_piano_lupo_Ev4BridgeSpawners (+0x230); the texts primary, binoculars; calls Scr_Wait, Scr_WaitFrames, ScriptString_FromText, Scr_StartThread_ent_str_str_PROLOGUE, ScriptString_Release; the script interface's 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo_Ev4BridgeSpawners_Wait_62A360(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0062A360 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062A366 push 0xFFFFFFFF
    Push(c, 0x3557EFu);  // 0062A368 push 0x3557EF
    Push(c, c.eax);  // 0062A36D push eax
    W32(c.fs_base, c.esp);  // 0062A36E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0062A375 sub esp, 0x0C
    Push(c, c.esi);  // 0062A378 push esi
    Push(c, 0x3F800000u);  // 0062A379 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0062A383);  // 0062A37E call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0062A383 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x7F8u);  // 0062A388 mov esi, [eax+0x7F8]
    Push(c, 0xCu);  // 0062A38E push 0x0C
    CallAt(c, R32(0x922928u), 0x0062A396);  // 0062A390 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0062A396 add esp, 0x08
    if (c.eax != 0) {  // 0062A39B jz 0x0062A3AF
        W32(c.eax, 0x7F5BA0u);  // 0062A39D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x625CE0u);  // 0062A3A3 mov dword ptr [eax+0x04], 0x625CE0
        W32(c.eax + 0x8u, c.esi);  // 0062A3AA mov [eax+0x08], esi
        goto loc_0062A3B1;  // 0062A3AD jmp 0x0062A3B1
    }
    c.eax = 0u;  // 0062A3AF xor eax, eax
loc_0062A3B1:
    Push(c, 0x0u);  // 0062A3B1 push 0x00
    Push(c, c.eax);  // 0062A3B3 push eax
    Push(c, c.esi);  // 0062A3B4 push esi
    Push(c, 0x0u);  // 0062A3B5 push 0x00
    Push(c, 0x0u);  // 0062A3B7 push 0x00
    Push(c, 0x0u);  // 0062A3B9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062A3C1);  // 0062A3BB call [0x0092216C]
    Push(c, 0x0u);  // 0062A3C1 push 0x00
    CallAt(c, 0x0011E540, 0x0062A3C8);  // 0062A3C3 call 0x0011E540
    Push(c, 0x0u);  // 0062A3C8 push 0x00
    CallAt(c, 0x0011E540, 0x0062A3CF);  // 0062A3CA call 0x0011E540
    Push(c, 0x0u);  // 0062A3CF push 0x00
    CallAt(c, 0x0011E540, 0x0062A3D6);  // 0062A3D1 call 0x0011E540
    c.esp = c.esp + 0x24u;  // 0062A3D6 add esp, 0x24
    Push(c, 0x836830u);  // 0062A3D9 push 0x836830
    c.ecx = c.esp + 0xCu;  // 0062A3DE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062A3E7);  // 0062A3E2 call 0x0011EB50
    c.esi = c.eax;  // 0062A3E7 mov esi, eax
    Push(c, 0x810C74u);  // 0062A3E9 push 0x810C74
    c.ecx = c.esp + 0x8u;  // 0062A3EE lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 0062A3F2 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x0062A3FF);  // 0062A3FA call 0x0011EB50
    Push(c, c.esi);  // 0062A3FF push esi
    Push(c, c.eax);  // 0062A400 push eax
    Push(c, c.ecx);  // 0062A401 push ecx
    c.ecx = R32(0x921F04u);  // 0062A402 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0062A408 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 0062A40E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0062A410 mov [esp+0x18], esp
    Push(c, 0x607540u);  // 0062A414 push 0x607540
    Push(c, 0x0u);  // 0062A419 push 0x00
    Push(c, 0x0u);  // 0062A41B push 0x00
    Push(c, 0x0u);  // 0062A41D push 0x00
    Push(c, 0x0u);  // 0062A41F push 0x00
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0062A421 mov byte ptr [esp+0x38], 0x01
    W32(c.eax, c.edx);  // 0062A426 mov [eax], edx
    CallAt(c, 0x0045AFF0, 0x0062A42D);  // 0062A428 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 0062A42D add esp, 0x20
    c.ecx = c.esp + 0x4u;  // 0062A430 lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0062A434 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0062A43E);  // 0062A439 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0062A43E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062A442 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062A44F);  // 0062A44A call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062A44F mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062A456 jz 0x0062A45D
        c.eax = c.eax + 0x4u;  // 0062A458 add eax, 0x04
        goto loc_0062A45F;  // 0062A45B jmp 0x0062A45F
    }
    c.eax = 0u;  // 0062A45D xor eax, eax
loc_0062A45F:
    c.esi = R32(c.eax);  // 0062A45F mov esi, [eax]
    Push(c, 0xCu);  // 0062A461 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062A469);  // 0062A463 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062A469 add esp, 0x04
    if (c.eax != 0) {  // 0062A46E jz 0x0062A482
        W32(c.eax, 0x7F5BA0u);  // 0062A470 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x607A70u);  // 0062A476 mov dword ptr [eax+0x04], 0x607A70
        W32(c.eax + 0x8u, c.esi);  // 0062A47D mov [eax+0x08], esi
        goto loc_0062A484;  // 0062A480 jmp 0x0062A484
    }
    c.eax = 0u;  // 0062A482 xor eax, eax
loc_0062A484:
    Push(c, 0x0u);  // 0062A484 push 0x00
    Push(c, c.eax);  // 0062A486 push eax
    Push(c, c.esi);  // 0062A487 push esi
    Push(c, 0x0u);  // 0062A488 push 0x00
    Push(c, 0x0u);  // 0062A48A push 0x00
    Push(c, 0x0u);  // 0062A48C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062A494);  // 0062A48E call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 0062A494 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0062A498 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0062A49B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0062A4A2 pop esi
    c.esp = c.esp + 0x18u;  // 0062A4A3 add esp, 0x18
    return Ret(c);  // 0062A4A6 ret
}

// BroLvl_piano_lupo_WaitNotifyLoop_62ED40 (0062ED40): the texts trigger; calls ScrWait_NotifyName, ScrHandle_GetString2B48, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_piano_lupo_WaitNotifyLoop_62ED40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062ED40 push 0xFFFFFFFF
    Push(c, 0x355C4Bu);  // 0062ED42 push 0x355C4B
    c.eax = R32(c.fs_base);  // 0062ED47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062ED4D push eax
    W32(c.fs_base, c.esp);  // 0062ED4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0062ED55 sub esp, 0x10
    Push(c, c.ebx);  // 0062ED58 push ebx
    Push(c, c.esi);  // 0062ED59 push esi
    Push(c, c.edi);  // 0062ED5A push edi
    Push(c, 0x83AA58u);  // 0062ED5B push 0x83AA58
    Push(c, c.ecx);  // 0062ED60 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0062ED61 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 0062ED65 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0062ED67 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0062ED6B mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0062ED72);  // 0062ED6D call 0x0011E750
    c.ebx = 0u;  // 0062ED72 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 0062ED74 add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 0062ED77 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0062ED7B mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0062ED7F mov [esp+0x18], ebx
    c.edx = c.esp + 0xCu;  // 0062ED83 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0062ED87 push edx
    c.ecx = c.esp + 0x30u;  // 0062ED88 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, c.ebx);  // 0062ED8C mov [esp+0x28], ebx
    CallAt(c, 0x00119E50, 0x0062ED95);  // 0062ED90 call 0x00119E50
    Push(c, c.ebx);  // 0062ED95 push ebx
    c.edx = c.esp + 0x14u;  // 0062ED96 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0062ED9A push edx
    c.ecx = 0xD786B4Cu;  // 0062ED9B mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 0062EDA0 push ecx
    Push(c, c.eax);  // 0062EDA1 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0062EDA2 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x0062EDAC);  // 0062EDA7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0062EDAC add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0062EDAF lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0062EDB3 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0062EDBC);  // 0062EDB7 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0062EDBC mov ecx, [esp+0x18]
    c.eax = 0u;  // 0062EDC0 xor eax, eax
    c.esi = 0u;  // 0062EDC2 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0062EDC6 setnle al
    if (c.eax == c.ebx) goto loc_0062EE39;  // 0062EDCB jz 0x0062EE39
    c.ecx = c.ecx;  // 0062EDCD lea ecx, [ecx]
loc_0062EDD0:
    if (c.esi < c.ecx) {  // 0062EDD2 jnb 0x0062EDDD
        c.eax = R32(c.esp + 0x10u);  // 0062EDD4 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0062EDD8 lea eax, [eax+esi*4]
        goto loc_0062EDF5;  // 0062EDDB jmp 0x0062EDF5
    }
    c.eax = c.esi + 0x1u;  // 0062EDDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0062EDE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0062EDE3 push ecx
    Push(c, c.eax);  // 0062EDE4 push eax
    c.ecx = c.esp + 0x18u;  // 0062EDE5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0062EDEE);  // 0062EDE9 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0062EDEE mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 0062EDF2 lea eax, [edx+esi*4]
loc_0062EDF5:
    c.edi = R32(c.eax);  // 0062EDF5 mov edi, [eax]
    Push(c, 0xCu);  // 0062EDF7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062EDFF);  // 0062EDF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062EDFF add esp, 0x04
    if (c.eax != c.ebx) {  // 0062EE04 jz 0x0062EE18
        W32(c.eax, 0x7F5BA0u);  // 0062EE06 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x624E90u);  // 0062EE0C mov dword ptr [eax+0x04], 0x624E90
        W32(c.eax + 0x8u, c.edi);  // 0062EE13 mov [eax+0x08], edi
        goto loc_0062EE1A;  // 0062EE16 jmp 0x0062EE1A
    }
    c.eax = 0u;  // 0062EE18 xor eax, eax
loc_0062EE1A:
    Push(c, c.ebx);  // 0062EE1A push ebx
    Push(c, c.eax);  // 0062EE1B push eax
    Push(c, c.edi);  // 0062EE1C push edi
    Push(c, c.ebx);  // 0062EE1D push ebx
    Push(c, c.ebx);  // 0062EE1E push ebx
    Push(c, c.ebx);  // 0062EE1F push ebx
    CallAt(c, R32(0x92216Cu), 0x0062EE26);  // 0062EE20 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0062EE26 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0062EE2A add esp, 0x18
    c.esi = c.esi + 1u;  // 0062EE2D inc esi
    c.eax = 0u;  // 0062EE2E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0062EE32 setl al
    if (c.eax != c.ebx) goto loc_0062EDD0;  // 0062EE37 jnz 0x0062EDD0
loc_0062EE39:
    c.eax = R32(c.esp + 0x10u);  // 0062EE39 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0062EE3F mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 0062EE47 jz 0x0062EE52
        Push(c, c.eax);  // 0062EE49 push eax
        CallAt(c, 0x002F5E10, 0x0062EE4F);  // 0062EE4A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062EE4F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0062EE52 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0062EE56 pop edi
    c.esi = Pop(c);  // 0062EE57 pop esi
    W32(c.fs_base, c.ecx);  // 0062EE58 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062EE5F pop ebx
    c.esp = c.esp + 0x1Cu;  // 0062EE60 add esp, 0x1C
    return Ret(c);  // 0062EE63 ret
}

// BroLvl_piano_lupo_Ev3SkiptoVehicles_RunOnLoop_63C210 (0063C210): a piece of BroLvl_piano_lupo_Ev3SkiptoVehicles (+0xB00); the texts ev8_deadtank, PanzerIV_dead; calls ScrString_AppendInt, ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread, ScriptString_Release; the script interface's 0x9228B0; a loop; an SEH frame
void BroLvl_piano_lupo_Ev3SkiptoVehicles_RunOnLoop_63C210(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0063C210 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0063C216 push 0xFFFFFFFF
    Push(c, 0x356A81u);  // 0063C218 push 0x356A81
    Push(c, c.eax);  // 0063C21D push eax
    W32(c.fs_base, c.esp);  // 0063C21E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0063C225 sub esp, 0x18
    Push(c, c.ebx);  // 0063C228 push ebx
    Push(c, c.ebp);  // 0063C229 push ebp
    Push(c, c.esi);  // 0063C22A push esi
    Push(c, c.edi);  // 0063C22B push edi
    c.esi = 0x1u;  // 0063C22C mov esi, 0x01
    c.ebp = 0x3E8u;  // 0063C231 mov ebp, 0x3E8
    c.ebx = 0u;  // 0063C236 xor ebx, ebx
    goto loc_0063C240;  // 0063C238 jmp 0x0063C240
loc_0063C240:
    Push(c, c.esi);  // 0063C240 push esi
    c.eax = c.esp + 0x14u;  // 0063C241 lea eax, [esp+0x14]
    Push(c, 0x811BCCu);  // 0063C245 push 0x811BCC
    Push(c, c.eax);  // 0063C24A push eax
    CallAt(c, 0x0011A7D0, 0x0063C250);  // 0063C24B call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0063C250 add esp, 0x0C
    c.eax = R32(0x921F04u);  // 0063C253 mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, c.ebx);  // 0063C25A mov [esp+0x30], ebx
    if (ua != ub) {  // 0063C25E jz 0x0063C265
        c.edi = c.eax + 0x4u;  // 0063C260 lea edi, [eax+0x04]
        goto loc_0063C267;  // 0063C263 jmp 0x0063C267
    }
    c.edi = 0u;  // 0063C265 xor edi, edi
loc_0063C267:
    Push(c, c.ecx);  // 0063C267 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063C268 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063C26C mov eax, esp
    Push(c, c.ecx);  // 0063C26E push ecx
    c.ecx = c.esp;  // 0063C26F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063C271 mov [esp+0x20], esp
    Push(c, 0x811A68u);  // 0063C275 push 0x811A68
    W32(c.eax, 0x7u);  // 0063C27A mov dword ptr [eax], 0x07
    CallAt(c, 0x0011EB50, 0x0063C285);  // 0063C280 call 0x0011EB50
    c.ecx = R32(0x922EA4u);  // 0063C285 mov ecx, [0x00922EA4]
    c.edx = R32(0x922EBCu);  // 0063C28B mov edx, [0x00922EBC]
    Push(c, c.ecx);  // 0063C291 push ecx
    Push(c, c.edx);  // 0063C292 push edx
    Push(c, c.ecx);  // 0063C293 push ecx
    c.ecx = c.esp;  // 0063C294 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063C296 mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 0063C29A push 0x922E90
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0063C29F mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D5E0, 0x0063C2A9);  // 0063C2A4 call 0x0011D5E0
    c.eax = R32(0x922EA4u);  // 0063C2A9 mov eax, [0x00922EA4]
    Push(c, c.ebp);  // 0063C2AE push ebp
    Push(c, c.eax);  // 0063C2AF push eax
    Push(c, c.ecx);  // 0063C2B0 push ecx
    c.edx = c.esp + 0x30u;  // 0063C2B1 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0063C2B5 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0063C2B7 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063C2BB push edx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0063C2BC mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D5E0, 0x0063C2C6);  // 0063C2C1 call 0x0011D5E0
    Push(c, c.ecx);  // 0063C2C6 push ecx
    c.ecx = c.esp;  // 0063C2C7 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063C2C9 mov [esp+0x48], esp
    Push(c, 0x811A68u);  // 0063C2CD push 0x811A68
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0063C2D2 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x0063C2DC);  // 0063C2D7 call 0x0011EB50
    Push(c, c.ecx);  // 0063C2DC push ecx
    c.ecx = R32(c.edi);  // 0063C2DD mov ecx, [edi]
    c.eax = c.esp;  // 0063C2DF mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 0063C2E1 lea edx, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.esp);  // 0063C2E5 mov [esp+0x4C], esp
    Push(c, c.edx);  // 0063C2E9 push edx
    W32(c.eax, c.ecx);  // 0063C2EA mov [eax], ecx
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0063C2EC mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x006397F0, 0x0063C2F5);  // 0063C2F0 call 0x006397F0
    c.eax = R32(c.esp + 0x40u);  // 0063C2F5 mov eax, [esp+0x40]
    Push(c, c.eax);  // 0063C2F9 push eax
    CallAt(c, R32(0x9228B0u), 0x0063C300);  // 0063C2FA call [0x009228B0]
    c.esp = c.esp + 0x30u;  // 0063C300 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 0063C303 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0063C307 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063C314);  // 0063C30F call 0x0011D640
    c.esi = c.esi + 1u;  // 0063C314 inc esi
    if (int32_t(c.esi) < int32_t(0x9u)) goto loc_0063C240;  // 0063C318 jl 0x0063C240
    c.ecx = R32(c.esp + 0x28u);  // 0063C31E mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0063C322 pop edi
    c.esi = Pop(c);  // 0063C323 pop esi
    c.ebp = Pop(c);  // 0063C324 pop ebp
    W32(c.fs_base, c.ecx);  // 0063C325 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063C32C pop ebx
    c.esp = c.esp + 0x24u;  // 0063C32D add esp, 0x24
    return Ret(c);  // 0063C330 ret
}

// BroLvl_piano_lupo_Event6Start_WaitLoop_645A30 (00645A30): a piece of BroLvl_piano_lupo_Event6Start (+0x9B0); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrThread_StartFunctor168, Scr_Wait, Scr_AddThreadImport; the script interface's 0x9223C4; a loop
void BroLvl_piano_lupo_Event6Start_WaitLoop_645A30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00645A30 push esi
    Push(c, c.edi);  // 00645A31 push edi
    c.edi = R32(c.esp + 0xCu);  // 00645A32 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00645A36 push edi
    CallAt(c, 0x0011DB20, 0x00645A3C);  // 00645A37 call 0x0011DB20
    c.esi = c.eax;  // 00645A3C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00645A3E add esp, 0x04
    if (c.esi == 0) {  // 00645A43 jnz 0x00645A4A
        c.esi = 0x922E94u;  // 00645A45 mov esi, 0x922E94
    }
    Push(c, 0x3B40C4u);  // 00645A4A push 0x3B40C4
    c.ecx = c.esi;  // 00645A4F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00645A56);  // 00645A51 call 0x0011DB70
    if (c.eax == 0) {  // 00645A58 jnz 0x00645A6C
        c.eax = R32(0x922EC0u);  // 00645A5A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00645A5F push eax
        Push(c, 0x3B40C4u);  // 00645A60 push 0x3B40C4
        c.ecx = c.esi;  // 00645A65 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00645A6C);  // 00645A67 call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0x1u;
    c.eax = R32(0x921F04u);  // 00645A6F mov eax, [0x00921F04]
    if (ua == ub) {  // 00645A74 jnz 0x00645AAF
        Push(c, c.ecx);  // 00645A76 push ecx
        W8(c.eax + 0x884u, uint8_t(0x0u));  // 00645A77 mov byte ptr [eax+0x884], 0x00
        c.ecx = R32(0x921F04u);  // 00645A7E mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x4u);  // 00645A84 mov edx, [ecx+0x04]
        c.eax = c.esp;  // 00645A87 mov eax, esp
        Push(c, 0x612000u);  // 00645A89 push 0x612000
        Push(c, 0x0u);  // 00645A8E push 0x00
        Push(c, 0x0u);  // 00645A90 push 0x00
        Push(c, 0x0u);  // 00645A92 push 0x00
        Push(c, 0x0u);  // 00645A94 push 0x00
        W32(c.eax, c.edx);  // 00645A96 mov [eax], edx
        CallAt(c, 0x0011B4D0, 0x00645A9D);  // 00645A98 call 0x0011B4D0
        c.esp = c.esp + 0x18u;  // 00645A9D add esp, 0x18
        c.edi = Pop(c);  // 00645AA0 pop edi
        c.esi = Pop(c);  // 00645AA1 pop esi
        W32(c.esp + 0x4u, 0x3F000000u);  // 00645AA2 mov dword ptr [esp+0x04], 0x3F000000
        return Jump(c, 0x0011E4F0);  // 00645AAA jmp 0x0011E4F0
    }
    if (R32(c.eax + 0x9A4u) == 0xFFFFFFFFu) {  // 00645AB6 jnz 0x00645AD2
        Push(c, c.ecx);  // 00645AB8 push ecx
        c.eax = c.esp;  // 00645AB9 mov eax, esp
        Push(c, 0x643990u);  // 00645ABB push 0x643990
        Push(c, 0x0u);  // 00645AC0 push 0x00
        Push(c, 0x0u);  // 00645AC2 push 0x00
        Push(c, 0x0u);  // 00645AC4 push 0x00
        Push(c, 0x0u);  // 00645AC6 push 0x00
        W32(c.eax, c.edi);  // 00645AC8 mov [eax], edi
        CallAt(c, 0x0011A910, 0x00645ACF);  // 00645ACA call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00645ACF add esp, 0x18
    }
    c.ecx = R32(0x921F04u);  // 00645AD2 mov ecx, [0x00921F04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x884u)));  // 00645AD8 mov al, byte ptr [ecx+0x884]
    if ((c.eax & 0xFF) == 0) goto loc_00645B51;  // 00645AE0 jz 0x00645B51
loc_00645AE2:
    CallAt(c, R32(0x9223C4u), 0x00645AE8);  // 00645AE2 call [0x009223C4]
    c.edx = R32(0x921F04u);  // 00645AE8 mov edx, [0x00921F04]
    c.esi = c.eax;  // 00645AEE mov esi, eax
    c.eax = R32(c.edx + 0x4u);  // 00645AF0 mov eax, [edx+0x04]
    Push(c, c.eax);  // 00645AF3 push eax
    CallAt(c, 0x0011DB20, 0x00645AF9);  // 00645AF4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00645AF9 add esp, 0x04
    if (c.eax == 0) {  // 00645AFE jnz 0x00645B05
        c.eax = 0x922E94u;  // 00645B00 mov eax, 0x922E94
    }
    Push(c, 0x662486E7u);  // 00645B05 push 0x662486E7
    c.ecx = c.eax;  // 00645B0A mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00645B11);  // 00645B0C call 0x0011DB70
    if (c.eax != 0) {  // 00645B13 jz 0x00645B19
        c.eax = R32(c.eax);  // 00645B15 mov eax, [eax]
        goto loc_00645B1E;  // 00645B17 jmp 0x00645B1E
    }
    c.eax = R32(0x922EC0u);  // 00645B19 mov eax, [0x00922EC0]
loc_00645B1E:
    c.esi = c.esi + 0xFFFFFFCEu;  // 00645B1E add esi, 0xFFFFFFCE
    if (int32_t(c.eax) >= int32_t(c.esi)) {  // 00645B23 jl 0x00645B44
        Push(c, 0x3DCCCCCDu);  // 00645B25 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x00645B2F);  // 00645B2A call 0x0011E4F0
        c.ecx = R32(0x921F04u);  // 00645B2F mov ecx, [0x00921F04]
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0x884u)));  // 00645B35 mov al, byte ptr [ecx+0x884]
        c.esp = c.esp + 0x4u;  // 00645B3B add esp, 0x04
        if ((c.eax & 0xFF) != 0) goto loc_00645AE2;  // 00645B40 jnz 0x00645AE2
        goto loc_00645B51;  // 00645B42 jmp 0x00645B51
    }
    c.edx = R32(0x921F04u);  // 00645B44 mov edx, [0x00921F04]
    W8(c.edx + 0x884u, uint8_t(0x0u));  // 00645B4A mov byte ptr [edx+0x884], 0x00
loc_00645B51:
    Push(c, c.ecx);  // 00645B51 push ecx
    c.ecx = R32(0x921F04u);  // 00645B52 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x4u);  // 00645B58 mov edx, [ecx+0x04]
    c.eax = c.esp;  // 00645B5B mov eax, esp
    Push(c, 0x612000u);  // 00645B5D push 0x612000
    Push(c, 0x0u);  // 00645B62 push 0x00
    Push(c, 0x0u);  // 00645B64 push 0x00
    Push(c, 0x0u);  // 00645B66 push 0x00
    Push(c, 0x0u);  // 00645B68 push 0x00
    W32(c.eax, c.edx);  // 00645B6A mov [eax], edx
    CallAt(c, 0x0011B4D0, 0x00645B71);  // 00645B6C call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 00645B71 add esp, 0x18
    c.edi = Pop(c);  // 00645B74 pop edi
    c.esi = Pop(c);  // 00645B75 pop esi
    return Ret(c);  // 00645B76 ret
}

// BroLvl_piano_lupo_WaitTillLoop_64EB10 (0064EB10): calls Scr_WaitTill, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE; the script interface's 0x922AC0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitTillLoop_64EB10(X86Context& c) {
    Push(c, c.ebp);  // 0064EB10 push ebp
    c.ebp = c.esp;  // 0064EB11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0064EB13 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x4Cu;  // 0064EB16 sub esp, 0x4C
    Push(c, c.ebx);  // 0064EB19 push ebx
    Push(c, c.esi);  // 0064EB1A push esi
    Push(c, c.edi);  // 0064EB1B push edi
    c.eax = 0xA47B3577u;  // 0064EB1C mov eax, 0xA47B3577
    Push(c, c.eax);  // 0064EB21 push eax
    Push(c, c.ecx);  // 0064EB22 push ecx
    c.ecx = R32(0x921F04u);  // 0064EB23 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x95Cu);  // 0064EB29 mov edx, [ecx+0x95C]
    c.eax = c.esp;  // 0064EB2F mov eax, esp
    W32(c.eax, c.edx);  // 0064EB31 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0064EB38);  // 0064EB33 call 0x0011E570
    c.ebx = R32(c.ebp + 0xCu);  // 0064EB38 mov ebx, [ebp+0x0C]
    W32(c.esp + 0x1Cu, 0x9BC993AAu);  // 0064EB3B mov dword ptr [esp+0x1C], 0x9BC993AA
    W32(c.esp + 0x18u, 0xDC26914Eu);  // 0064EB43 mov dword ptr [esp+0x18], 0xDC26914E
    c.edi = 0xA47B3577u;  // 0064EB4B mov edi, 0xA47B3577
loc_0064EB50:
    c.ecx = R32(0x921F04u);  // 0064EB50 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064EB56 add esp, 0x08
    c.eax = c.esp + 0x10u;  // 0064EB59 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0064EB5D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064EB5E add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064EB69);  // 0064EB64 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0064EB69 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064EB6D push ecx
    c.esi = c.eax;  // 0064EB6E mov esi, eax
    c.edx = c.esp + 0x10u;  // 0064EB70 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0064EB74 push edx
    c.ecx = c.esi;  // 0064EB75 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0064EB7C);  // 0064EB77 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0064EB7C mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0064EB7F mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0064EB85 jnz 0x0064EBAE
        c.eax = c.esp + 0x18u;  // 0064EB87 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0064EB8B push eax
        c.ecx = c.esp + 0x24u;  // 0064EB8C lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0064EB90 push ecx
        c.ecx = c.esi;  // 0064EB91 mov ecx, esi
        W32(c.esp + 0x20u, 0x9BC993AAu);  // 0064EB93 mov dword ptr [esp+0x20], 0x9BC993AA
        W32(c.esp + 0x24u, 0x0u);  // 0064EB9B mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0064EBA8);  // 0064EBA3 call 0x004608A0
        c.eax = R32(c.eax);  // 0064EBA8 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0064EBAA mov [esp+0x0C], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 0064EBAE mov esi, [eax+0x0C]
    c.edx = c.esp + 0x40u;  // 0064EBB1 lea edx, [esp+0x40]
    Push(c, c.ebx);  // 0064EBB5 push ebx
    Push(c, c.edx);  // 0064EBB6 push edx
    CallAt(c, R32(0x922AC0u), 0x0064EBBD);  // 0064EBB7 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0064EBBD mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0064EBBF mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064EBC3 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064EBC6 mov ecx, [0x00921F04]
    W32(c.esp + 0x34u, c.edx);  // 0064EBCC mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0064EBD0 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.eax);  // 0064EBD3 mov [esp+0x38], eax
    c.edx = R32(c.ecx + 0x95Cu);  // 0064EBD7 mov edx, [ecx+0x95C]
    Push(c, c.edx);  // 0064EBDD push edx
    c.eax = c.esp + 0x58u;  // 0064EBDE lea eax, [esp+0x58]
    Push(c, c.eax);  // 0064EBE2 push eax
    CallAt(c, R32(0x922B20u), 0x0064EBE9);  // 0064EBE3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064EBE9 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0064EBEB mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064EBEF mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064EBF2 mov ecx, [0x00921F04]
    W32(c.esp + 0x48u, c.edx);  // 0064EBF8 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0064EBFC mov eax, [eax+0x08]
    Push(c, c.esi);  // 0064EBFF push esi
    W32(c.esp + 0x50u, c.eax);  // 0064EC00 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x95Cu);  // 0064EC04 mov eax, [ecx+0x95C]
    c.edx = c.esp + 0x3Cu;  // 0064EC0A lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0064EC0E push edx
    c.ecx = c.esp + 0x4Cu;  // 0064EC0F lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0064EC13 push ecx
    Push(c, 0xA47B3577u);  // 0064EC14 push 0xA47B3577
    Push(c, c.eax);  // 0064EC19 push eax
    CallAt(c, R32(0x9224C0u), 0x0064EC20);  // 0064EC1A call [0x009224C0]
    c.edx = R32(0x921F04u);  // 0064EC20 mov edx, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 0064EC26 add esp, 0x24
    Push(c, c.edi);  // 0064EC29 push edi
    Push(c, c.ecx);  // 0064EC2A push ecx
    c.ecx = R32(c.edx + 0x95Cu);  // 0064EC2B mov ecx, [edx+0x95C]
    c.eax = c.esp;  // 0064EC31 mov eax, esp
    W32(c.eax, c.ecx);  // 0064EC33 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0064EC3A);  // 0064EC35 call 0x0011E570
    goto loc_0064EB50;  // 0064EC3A jmp 0x0064EB50
}

// BroLvl_piano_lupo_WaitLoop_626860_PIANLUPO (00626860): a piece of FUN_006266a0 (+0xB0); calls Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922C5C; a loop; an SEH frame (the same code as BroLvl_piano_lupo_WaitLoop_626750, 0x00626750, of PIANLUPO)
void BroLvl_piano_lupo_WaitLoop_626860_PIANLUPO(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00626860 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00626866 push 0xFFFFFFFF
    Push(c, 0x35538Du);  // 00626868 push 0x35538D
    Push(c, c.eax);  // 0062686D push eax
    W32(c.fs_base, c.esp);  // 0062686E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00626875 push ebx
    Push(c, c.ebp);  // 00626876 push ebp
    Push(c, c.esi);  // 00626877 push esi
    Push(c, c.edi);  // 00626878 push edi
    c.ecx = R32(c.esp + 0x34u);  // 00626879 mov ecx, [esp+0x34]
    c.ebx = 0u;  // 0062687D xor ebx, ebx
    W32(c.esp + 0x34u, c.ecx);  // 0062687F mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00626883 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00626890 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 00626894 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 00626898 jnp 0x006268A3
        Push(c, c.ecx);  // 0062689A push ecx
        CallAt(c, 0x0011E4F0, 0x006268A0);  // 0062689B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006268A0 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006268A3 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 006268A7 mov ebp, [esp+0x24]
    c.eax = 0u;  // 006268AB xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006268AF setnle al
    if (c.eax == c.ebx) goto loc_00626939;  // 006268B4 jz 0x00626939
    c.esi = 0x1u;  // 006268BA mov esi, 0x01
loc_006268C0:
    c.ecx = R32(c.esp + 0x2Cu);  // 006268C0 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006268C4 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006268C9 jb 0x006268DD
        c.eax = c.esi + 0x3u;  // 006268CB lea eax, [esi+0x03]
        Push(c, c.eax);  // 006268CE push eax
        Push(c, c.esi);  // 006268CF push esi
        c.ecx = c.esp + 0x2Cu;  // 006268D0 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006268D9);  // 006268D4 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006268D9 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006268DD lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006268E0 mov eax, edi
    c.eax = R32(c.eax);  // 006268E2 mov eax, [eax]
    Push(c, c.eax);  // 006268E4 push eax
    CallAt(c, R32(0x922210u), 0x006268EB);  // 006268E5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006268EB add esp, 0x04
    if (c.eax != 0) {  // 006268F0 jz 0x00626923
        c.ecx = R32(c.esp + 0x2Cu);  // 006268F2 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006268F6 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006268FB jb 0x00626912
            c.ecx = c.esi + 0x3u;  // 006268FD lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00626900 push ecx
            Push(c, c.esi);  // 00626901 push esi
            c.ecx = c.esp + 0x2Cu;  // 00626902 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x0062690B);  // 00626906 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 0062690B mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 0062690F lea edi, [ebx+ebp*1]
        }
        c.edx = R32(c.esp + 0x30u);  // 00626912 mov edx, [esp+0x30]
        c.eax = R32(c.edi);  // 00626916 mov eax, [edi]
        Push(c, c.edx);  // 00626918 push edx
        Push(c, c.eax);  // 00626919 push eax
        CallAt(c, R32(0x922C5Cu), 0x00626920);  // 0062691A call [0x00922C5C]
        c.esp = c.esp + 0x8u;  // 00626920 add esp, 0x08
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00626923 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00626927 inc esi
    c.eax = 0u;  // 00626928 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0062692A add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 0062692D lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 00626932 setl al
    if (c.eax != 0) goto loc_006268C0;  // 00626937 jnz 0x006268C0
loc_00626939:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062693B mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00626943 jz 0x0062694E
        Push(c, c.ebp);  // 00626945 push ebp
        CallAt(c, 0x002F5E10, 0x0062694B);  // 00626946 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062694B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0062694E mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00626952 pop edi
    c.esi = Pop(c);  // 00626953 pop esi
    c.ebp = Pop(c);  // 00626954 pop ebp
    W32(c.fs_base, c.ecx);  // 00626955 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062695C pop ebx
    c.esp = c.esp + 0xCu;  // 0062695D add esp, 0x0C
    return Ret(c);  // 00626960 ret
}

// BroLvl_piano_lupo_WaitLoop_626A80_PIANLUPO (00626A80): a piece of FUN_006266a0 (+0xB0); calls Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922D0C; a loop; an SEH frame (the same code as BroLvl_piano_lupo_WaitLoop_626750, 0x00626750, of PIANLUPO)
void BroLvl_piano_lupo_WaitLoop_626A80_PIANLUPO(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00626A80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00626A86 push 0xFFFFFFFF
    Push(c, 0x3553B1u);  // 00626A88 push 0x3553B1
    Push(c, c.eax);  // 00626A8D push eax
    W32(c.fs_base, c.esp);  // 00626A8E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00626A95 push ebx
    Push(c, c.ebp);  // 00626A96 push ebp
    Push(c, c.esi);  // 00626A97 push esi
    Push(c, c.edi);  // 00626A98 push edi
    c.ecx = R32(c.esp + 0x34u);  // 00626A99 mov ecx, [esp+0x34]
    c.ebx = 0u;  // 00626A9D xor ebx, ebx
    W32(c.esp + 0x34u, c.ecx);  // 00626A9F mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00626AA3 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00626AB0 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 00626AB4 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 00626AB8 jnp 0x00626AC3
        Push(c, c.ecx);  // 00626ABA push ecx
        CallAt(c, 0x0011E4F0, 0x00626AC0);  // 00626ABB call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00626AC0 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00626AC3 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 00626AC7 mov ebp, [esp+0x24]
    c.eax = 0u;  // 00626ACB xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00626ACF setnle al
    if (c.eax == c.ebx) goto loc_00626B59;  // 00626AD4 jz 0x00626B59
    c.esi = 0x1u;  // 00626ADA mov esi, 0x01
loc_00626AE0:
    c.ecx = R32(c.esp + 0x2Cu);  // 00626AE0 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 00626AE4 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00626AE9 jb 0x00626AFD
        c.eax = c.esi + 0x3u;  // 00626AEB lea eax, [esi+0x03]
        Push(c, c.eax);  // 00626AEE push eax
        Push(c, c.esi);  // 00626AEF push esi
        c.ecx = c.esp + 0x2Cu;  // 00626AF0 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00626AF9);  // 00626AF4 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00626AF9 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 00626AFD lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 00626B00 mov eax, edi
    c.eax = R32(c.eax);  // 00626B02 mov eax, [eax]
    Push(c, c.eax);  // 00626B04 push eax
    CallAt(c, R32(0x922210u), 0x00626B0B);  // 00626B05 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00626B0B add esp, 0x04
    if (c.eax != 0) {  // 00626B10 jz 0x00626B43
        c.ecx = R32(c.esp + 0x2Cu);  // 00626B12 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 00626B16 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 00626B1B jb 0x00626B32
            c.ecx = c.esi + 0x3u;  // 00626B1D lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00626B20 push ecx
            Push(c, c.esi);  // 00626B21 push esi
            c.ecx = c.esp + 0x2Cu;  // 00626B22 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x00626B2B);  // 00626B26 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 00626B2B mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 00626B2F lea edi, [ebx+ebp*1]
        }
        c.edx = R32(c.esp + 0x30u);  // 00626B32 mov edx, [esp+0x30]
        c.eax = R32(c.edi);  // 00626B36 mov eax, [edi]
        Push(c, c.edx);  // 00626B38 push edx
        Push(c, c.eax);  // 00626B39 push eax
        CallAt(c, R32(0x922D0Cu), 0x00626B40);  // 00626B3A call [0x00922D0C]
        c.esp = c.esp + 0x8u;  // 00626B40 add esp, 0x08
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00626B43 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00626B47 inc esi
    c.eax = 0u;  // 00626B48 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 00626B4A add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 00626B4D lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 00626B52 setl al
    if (c.eax != 0) goto loc_00626AE0;  // 00626B57 jnz 0x00626AE0
loc_00626B59:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00626B5B mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00626B63 jz 0x00626B6E
        Push(c, c.ebp);  // 00626B65 push ebp
        CallAt(c, 0x002F5E10, 0x00626B6B);  // 00626B66 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00626B6B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00626B6E mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00626B72 pop edi
    c.esi = Pop(c);  // 00626B73 pop esi
    c.ebp = Pop(c);  // 00626B74 pop ebp
    W32(c.fs_base, c.ecx);  // 00626B75 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00626B7C pop ebx
    c.esp = c.esp + 0xCu;  // 00626B7D add esp, 0x0C
    return Ret(c);  // 00626B80 ret
}

// BroLvl_piano_lupo_WaitTillLoop_604130_PIANLUPO (00604130): a piece of FUN_00603f20 (+0xB0); the texts ev6_track_swicher1, BG_PIANO_EXT_2, ev6_track_swicher2, BG_Piano_Stukas; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroScr_MusicStopThenPlay; the script interface's 0x922188, 0x9221C4; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_piano_lupo_WaitTillLoop_603FD0, 0x00603FD0, of PIANLUPO)
void BroLvl_piano_lupo_WaitTillLoop_604130_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00604130 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00604136 push 0xFFFFFFFF
    Push(c, 0x3530E6u);  // 00604138 push 0x3530E6
    Push(c, c.eax);  // 0060413D push eax
    c.eax = R32(0x921F04u);  // 0060413E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00604143 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0060414A sub esp, 0x14
    ua = c.eax;
    Push(c, c.ebx);  // 0060414F push ebx
    Push(c, c.ebp);  // 00604150 push ebp
    Push(c, c.esi);  // 00604151 push esi
    Push(c, c.edi);  // 00604152 push edi
    if (ua != 0) {  // 00604153 jz 0x0060415A
        c.eax = c.eax + 0x4u;  // 00604155 add eax, 0x04
        goto loc_0060415C;  // 00604158 jmp 0x0060415C
    }
    c.eax = 0u;  // 0060415A xor eax, eax
loc_0060415C:
    c.eax = R32(c.eax);  // 0060415C mov eax, [eax]
    Push(c, 0xA7CCEF47u);  // 0060415E push 0xA7CCEF47
    Push(c, c.eax);  // 00604163 push eax
    CallAt(c, R32(0x922188u), 0x0060416A);  // 00604164 call [0x00922188]
    c.ebx = 0xE2A210CFu;  // 0060416A mov ebx, 0xE2A210CF
    c.esp = c.esp + 0x8u;  // 0060416F add esp, 0x08
    c.ebp = c.ebx;  // 00604172 mov ebp, ebx
    c.edi = c.edi | 0xFFFFFFFFu;  // 00604174 or edi, 0xFFFFFFFF
    goto loc_00604180;  // 00604177 jmp 0x00604180
loc_00604180:
    Push(c, 0x80DE88u);  // 00604180 push 0x80DE88
    c.ecx = c.esp + 0x14u;  // 00604185 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060418E);  // 00604189 call 0x0011EB50
    Push(c, 0x0u);  // 0060418E push 0x00
    Push(c, 0x0u);  // 00604190 push 0x00
    Push(c, 0x0u);  // 00604192 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00604194 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00604198 push 0xD786B4C
    Push(c, c.eax);  // 0060419D push eax
    W32(c.esp + 0x40u, 0x0u);  // 0060419E mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x006041AC);  // 006041A6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006041AC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006041AF lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006041B3 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 006041B5 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006041BE);  // 006041B9 call 0x0011D640
    Push(c, c.ebx);  // 006041BE push ebx
    Push(c, c.ecx);  // 006041BF push ecx
    c.eax = c.esp;  // 006041C0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006041C2 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006041C6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006041CD);  // 006041C8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006041CD add esp, 0x08
    Push(c, 0x80DE2Cu);  // 006041D0 push 0x80DE2C
    c.ecx = c.esp + 0x18u;  // 006041D5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006041DE);  // 006041D9 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006041DE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006041E2 push ecx
    W32(c.esp + 0x30u, 0x1u);  // 006041E3 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x00182650, 0x006041F0);  // 006041EB call 0x00182650
    c.esp = c.esp + 0x4u;  // 006041F0 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006041F3 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 006041F7 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00604200);  // 006041FB call 0x0011D640
    Push(c, 0x80DE74u);  // 00604200 push 0x80DE74
    c.ecx = c.esp + 0x1Cu;  // 00604205 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0060420E);  // 00604209 call 0x0011EB50
    Push(c, 0x0u);  // 0060420E push 0x00
    Push(c, 0x0u);  // 00604210 push 0x00
    Push(c, 0x0u);  // 00604212 push 0x00
    c.edx = c.esp + 0x24u;  // 00604214 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00604218 push 0xD786B4C
    Push(c, c.edx);  // 0060421D push edx
    W32(c.esp + 0x40u, 0x2u);  // 0060421E mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x0060422C);  // 00604226 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060422C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0060422F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00604233 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00604235 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0060423E);  // 00604239 call 0x0011D640
    Push(c, c.ebp);  // 0060423E push ebp
    Push(c, c.ecx);  // 0060423F push ecx
    c.eax = c.esp;  // 00604240 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00604242 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00604246 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060424D);  // 00604248 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060424D add esp, 0x08
    Push(c, 0x80DE50u);  // 00604250 push 0x80DE50
    c.ecx = c.esp + 0x20u;  // 00604255 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0060425E);  // 00604259 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0060425E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00604262 push eax
    W32(c.esp + 0x30u, 0x3u);  // 00604263 mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x00182650, 0x00604270);  // 0060426B call 0x00182650
    c.esp = c.esp + 0x4u;  // 00604270 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 00604273 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edi);  // 00604277 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00604280);  // 0060427B call 0x0011D640
    goto loc_00604180;  // 00604280 jmp 0x00604180
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00603FD0) { decomp::BroLvl_piano_lupo_WaitTillLoop_603FD0(ctx); }
DECOMP_FUNC(00605990) { decomp::BroLvl_piano_lupo_PanzerIVDeath_Wait_605990(ctx); }
DECOMP_FUNC(00606BE0) { decomp::BroLvl_piano_lupo_StukaTracker_WaitFramesLoop_606BE0(ctx); }
DECOMP_FUNC(0060F0A0) { decomp::BroLvl_piano_lupo_HanomagDeath_WaitTill_60F0A0(ctx); }
DECOMP_FUNC(00612FA0) { decomp::BroLvl_piano_lupo_SpawnMangin_WaitNotify_612FA0(ctx); }
DECOMP_FUNC(00616770) { decomp::BroLvl_piano_lupo_Ev8HawkinsHit_WaitTill_616770(ctx); }
DECOMP_FUNC(0061C530) { decomp::BroLvl_piano_lupo_Ev1Redshirts_RunOnLoop_61C530(ctx); }
DECOMP_FUNC(0061F9F0) { decomp::BroLvl_piano_lupo_Ev5AlliedFighters_WaitNotifyLoop_61F9F0(ctx); }
DECOMP_FUNC(00621350) { decomp::BroLvl_piano_lupo_Event5Mangin_WaitTillLoop_621350(ctx); }
DECOMP_FUNC(00625290) { decomp::BroLvl_piano_lupo_RunOnLoop_625290(ctx); }
DECOMP_FUNC(00625AD0) { decomp::BroLvl_piano_lupo_WaitLoop_625AD0(ctx); }
DECOMP_FUNC(00626750) { decomp::BroLvl_piano_lupo_WaitLoop_626750(ctx); }
DECOMP_FUNC(0062A360) { decomp::BroLvl_piano_lupo_Ev4BridgeSpawners_Wait_62A360(ctx); }
DECOMP_FUNC(0062ED40) { decomp::BroLvl_piano_lupo_WaitNotifyLoop_62ED40(ctx); }
DECOMP_FUNC(0063C210) { decomp::BroLvl_piano_lupo_Ev3SkiptoVehicles_RunOnLoop_63C210(ctx); }
DECOMP_FUNC(00645A30) { decomp::BroLvl_piano_lupo_Event6Start_WaitLoop_645A30(ctx); }
DECOMP_FUNC(0064EB10) { decomp::BroLvl_piano_lupo_WaitTillLoop_64EB10(ctx); }
DECOMP_FUNC(00626860) { decomp::BroLvl_piano_lupo_WaitLoop_626860_PIANLUPO(ctx); }
DECOMP_FUNC(00626A80) { decomp::BroLvl_piano_lupo_WaitLoop_626A80_PIANLUPO(ctx); }
DECOMP_FUNC(00604130) { decomp::BroLvl_piano_lupo_WaitTillLoop_604130_PIANLUPO(ctx); }
