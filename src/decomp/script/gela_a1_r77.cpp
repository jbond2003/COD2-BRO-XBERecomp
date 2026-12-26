// script / GELA mission section, agent 1 round 77: gela level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_gela_Event11ArmorLines_WaitTill_5B8BC0 (005B8BC0): the texts script_origin, SQD_HAW_SIT_01_Armor, GEL_E11L07_HAW_YouTakeOut; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x92220C; an SEH frame
void BroLvl_gela_Event11ArmorLines_WaitTill_5B8BC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B8BC0 push 0xFFFFFFFF
    Push(c, 0x34EA3Eu);  // 005B8BC2 push 0x34EA3E
    c.eax = R32(c.fs_base);  // 005B8BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B8BCD push eax
    W32(c.fs_base, c.esp);  // 005B8BCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005B8BD5 sub esp, 0x2C
    Push(c, c.esi);  // 005B8BD8 push esi
    Push(c, 0x83AB88u);  // 005B8BD9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 005B8BDE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B8BE7);  // 005B8BE2 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B8BE7 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005B8BEC mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005B8BF2 push ecx
    c.edx = c.esp + 0x28u;  // 005B8BF3 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005B8BF7 push edx
    W32(c.esp + 0x40u, 0x0u);  // 005B8BF8 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x922B20u), 0x005B8C06);  // 005B8C00 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005B8C06 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005B8C08 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005B8C0B mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 005B8C0E mov [esp+0x14], ecx
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 005B8C12 movss xmm2, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 005B8C18 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 005B8C1C movss xmm1, dword ptr [esp+0x18]
    Push(c, 0x0u);  // 005B8C22 push 0x00
    c.ecx = c.esp + 0x24u;  // 005B8C24 lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.eax);  // 005B8C28 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 005B8C2C movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECE8u));  // 005B8C32 addss xmm0, [0x0083ECE8]
    Push(c, c.ecx);  // 005B8C3A push ecx
    c.edx = c.esp + 0x14u;  // 005B8C3B lea edx, [esp+0x14]
    Push(c, c.edx);  // 005B8C3F push edx
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 005B8C40 movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 005B8C46 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005B8C4C movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x005B8C58);  // 005B8C52 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005B8C58 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005B8C5B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005B8C5F mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005B8C61 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8C6E);  // 005B8C69 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005B8C6E mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005B8C73 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 005B8C79 push eax
    Push(c, c.esi);  // 005B8C7A push esi
    CallAt(c, R32(0x9224FCu), 0x005B8C81);  // 005B8C7B call [0x009224FC]
    c.eax = R32(0x921EBCu);  // 005B8C81 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005B8C86 add esp, 0x08
    if (c.eax != 0) {  // 005B8C8B jz 0x005B8C92
        c.ecx = c.eax + 0x4u;  // 005B8C8D lea ecx, [eax+0x04]
        goto loc_005B8C94;  // 005B8C90 jmp 0x005B8C94
    }
    c.ecx = 0u;  // 005B8C92 xor ecx, ecx
loc_005B8C94:
    c.eax = 0xD413F967u;  // 005B8C94 mov eax, 0xD413F967
    Push(c, c.eax);  // 005B8C99 push eax
    Push(c, c.ecx);  // 005B8C9A push ecx
    c.ecx = R32(c.ecx);  // 005B8C9B mov ecx, [ecx]
    c.eax = c.esp;  // 005B8C9D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005B8C9F mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 005B8CA3 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B8CAA);  // 005B8CA5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B8CAA add esp, 0x08
    Push(c, 0x808850u);  // 005B8CAD push 0x808850
    c.ecx = c.esp + 0x8u;  // 005B8CB2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B8CBB);  // 005B8CB6 call 0x0011EB50
    Push(c, 0x0u);  // 005B8CBB push 0x00
    Push(c, 0x0u);  // 005B8CBD push 0x00
    c.edx = c.esp + 0xCu;  // 005B8CBF lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005B8CC3 push edx
    Push(c, c.esi);  // 005B8CC4 push esi
    W32(c.esp + 0x48u, 0x1u);  // 005B8CC5 mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x92220Cu), 0x005B8CD3);  // 005B8CCD call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8CD3 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B8CD6 lea ecx, [esp+0x04]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005B8CDA mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8CE7);  // 005B8CE2 call 0x0011D640
    Push(c, 0x40A00000u);  // 005B8CE7 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005B8CF1);  // 005B8CEC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B8CF1 add esp, 0x04
    Push(c, 0x808834u);  // 005B8CF4 push 0x808834
    c.ecx = c.esp + 0xCu;  // 005B8CF9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005B8D02);  // 005B8CFD call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B8D02 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005B8D07 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005B8D0D push 0x00
    Push(c, 0x0u);  // 005B8D0F push 0x00
    c.ecx = c.esp + 0x10u;  // 005B8D11 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005B8D15 push ecx
    Push(c, c.eax);  // 005B8D16 push eax
    W32(c.esp + 0x48u, 0x2u);  // 005B8D17 mov dword ptr [esp+0x48], 0x02
    CallAt(c, R32(0x92220Cu), 0x005B8D25);  // 005B8D1F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8D25 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005B8D28 lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005B8D2C mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8D39);  // 005B8D34 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 005B8D39 mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 005B8D3D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B8D44 pop esi
    c.esp = c.esp + 0x38u;  // 005B8D45 add esp, 0x38
    return Ret(c);  // 005B8D48 ret
}

// BroLvl_gela_Event4BanterLines_WaitTill_5BFCB0 (005BFCB0): the texts BAN_BLO_ManImgood, GEL_E04L06_HAW_WaitForThe, BAN_BLO_KEL_HaDidjasee; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C; an SEH frame
void BroLvl_gela_Event4BanterLines_WaitTill_5BFCB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BFCB0 push 0xFFFFFFFF
    Push(c, 0x34F1EBu);  // 005BFCB2 push 0x34F1EB
    c.eax = R32(c.fs_base);  // 005BFCB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BFCBD push eax
    W32(c.fs_base, c.esp);  // 005BFCBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BFCC5 sub esp, 0x08
    Push(c, 0x809020u);  // 005BFCC8 push 0x809020
    c.ecx = c.esp + 0x4u;  // 005BFCCD lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005BFCD6);  // 005BFCD1 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005BFCD6 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005BFCDB mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005BFCE1 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005BFCE3 push 0x9BCFE79F
    c.ecx = c.esp + 0x8u;  // 005BFCE8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005BFCEC push ecx
    Push(c, c.eax);  // 005BFCED push eax
    W32(c.esp + 0x20u, 0x0u);  // 005BFCEE mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x005BFCFC);  // 005BFCF6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BFCFC add esp, 0x10
    c.ecx = c.esp;  // 005BFCFF lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BFD02 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BFD0F);  // 005BFD0A call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005BFD0F mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005BFD15 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005BFD1A push eax
    Push(c, c.ecx);  // 005BFD1B push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005BFD1C mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005BFD22 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BFD24 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005BFD28 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BFD2F);  // 005BFD2A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BFD2F add esp, 0x08
    Push(c, 0x809004u);  // 005BFD32 push 0x809004
    c.ecx = c.esp + 0x4u;  // 005BFD37 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005BFD40);  // 005BFD3B call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BFD40 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005BFD46 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005BFD4C push 0x00
    Push(c, 0x9BCFE79Fu);  // 005BFD4E push 0x9BCFE79F
    c.ecx = c.esp + 0x8u;  // 005BFD53 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005BFD57 push ecx
    Push(c, c.eax);  // 005BFD58 push eax
    W32(c.esp + 0x20u, 0x1u);  // 005BFD59 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x005BFD67);  // 005BFD61 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BFD67 add esp, 0x10
    c.ecx = c.esp;  // 005BFD6A lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BFD6D mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BFD7A);  // 005BFD75 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005BFD7A mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005BFD80 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005BFD85 push eax
    Push(c, c.ecx);  // 005BFD86 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005BFD87 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005BFD8D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BFD8F mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005BFD93 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BFD9A);  // 005BFD95 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BFD9A add esp, 0x08
    Push(c, 0x808FECu);  // 005BFD9D push 0x808FEC
    c.ecx = c.esp + 0x8u;  // 005BFDA2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BFDAB);  // 005BFDA6 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BFDAB mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005BFDB1 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005BFDB7 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005BFDB9 push 0x9BCFE79F
    c.ecx = c.esp + 0xCu;  // 005BFDBE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BFDC2 push ecx
    Push(c, c.eax);  // 005BFDC3 push eax
    W32(c.esp + 0x20u, 0x2u);  // 005BFDC4 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x92220Cu), 0x005BFDD2);  // 005BFDCC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BFDD2 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BFDD5 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BFDD9 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BFDE6);  // 005BFDE1 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005BFDE6 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005BFDEC mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005BFDF1 push eax
    Push(c, c.ecx);  // 005BFDF2 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005BFDF3 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005BFDF9 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BFDFB mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005BFDFF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BFE06);  // 005BFE01 call 0x0011E570
    c.ecx = R32(c.esp + 0x10u);  // 005BFE06 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005BFE0A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005BFE11 add esp, 0x1C
    return Ret(c);  // 005BFE14 ret
}

// BroLvl_gela_Event4BanterLines_WaitNotify_5BFE40 (005BFE40): a piece of BroLvl_gela_Event4BanterLines (+0x190); the texts script_model, p_sta_sicily_v_waco_glider01, movedone; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x922B20, 0x9222F0, 0x922548, 0x922BA4, 0x922560, 0x922794, 0x922540; an SEH frame
void BroLvl_gela_Event4BanterLines_WaitNotify_5BFE40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BFE40 push 0xFFFFFFFF
    Push(c, 0x34F205u);  // 005BFE42 push 0x34F205
    c.eax = R32(c.fs_base);  // 005BFE47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BFE4D push eax
    W32(c.fs_base, c.esp);  // 005BFE4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005BFE55 sub esp, 0x34
    Push(c, c.esi);  // 005BFE58 push esi
    Push(c, 0x83AB98u);  // 005BFE59 push 0x83AB98
    c.ecx = c.esp + 0x8u;  // 005BFE5E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BFE67);  // 005BFE62 call 0x0011EB50
    c.eax = R32(c.esp + 0x48u);  // 005BFE67 mov eax, [esp+0x48]
    Push(c, c.eax);  // 005BFE6B push eax
    c.ecx = c.esp + 0x24u;  // 005BFE6C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005BFE70 push ecx
    W32(c.esp + 0x48u, 0x0u);  // 005BFE71 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922B20u), 0x005BFE7F);  // 005BFE79 call [0x00922B20]
    c.edx = R32(c.eax);  // 005BFE7F mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 005BFE81 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 005BFE85 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 005BFE88 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 005BFE8C mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005BFE8F push 0x00
    c.eax = c.esp + 0x14u;  // 005BFE91 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005BFE95 push eax
    c.ecx = c.esp + 0x14u;  // 005BFE96 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005BFE9A push ecx
    W32(c.esp + 0x24u, c.edx);  // 005BFE9B mov [esp+0x24], edx
    CallAt(c, R32(0x9222F0u), 0x005BFEA5);  // 005BFE9F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005BFEA5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005BFEA8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005BFEAC mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005BFEAE mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BFEBB);  // 005BFEB6 call 0x0011D640
    Push(c, 0x80904Cu);  // 005BFEBB push 0x80904C
    c.ecx = c.esp + 0x8u;  // 005BFEC0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BFEC9);  // 005BFEC4 call 0x0011EB50
    c.edx = R32(c.esp + 0x50u);  // 005BFEC9 mov edx, [esp+0x50]
    Push(c, c.edx);  // 005BFECD push edx
    c.eax = c.esp + 0x8u;  // 005BFECE lea eax, [esp+0x08]
    Push(c, c.eax);  // 005BFED2 push eax
    Push(c, c.esi);  // 005BFED3 push esi
    W32(c.esp + 0x4Cu, 0x1u);  // 005BFED4 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x922548u), 0x005BFEE2);  // 005BFEDC call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005BFEE2 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 005BFEE5 lea ecx, [esp+0x04]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005BFEE9 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BFEF6);  // 005BFEF1 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005BFEF6 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005BFEF9 movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp - 0xCu;  // 005BFF01 sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005BFF04 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 005BFF0A mov edx, [esp+0x14]
    c.ecx = c.esp;  // 005BFF0E mov ecx, esp
    W32(c.ecx, c.edx);  // 005BFF10 mov [ecx], edx
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 005BFF12 movss [esp+0x18], xmm1
    c.eax = R32(c.esp + 0x18u);  // 005BFF18 mov eax, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005BFF1C movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 005BFF22 mov edx, [esp+0x1C]
    W32(c.ecx + 0x4u, c.eax);  // 005BFF26 mov [ecx+0x04], eax
    Push(c, c.esi);  // 005BFF29 push esi
    W32(c.ecx + 0x8u, c.edx);  // 005BFF2A mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x005BFF33);  // 005BFF2D call [0x00922BA4]
    Push(c, 0x1u);  // 005BFF33 push 0x01
    Push(c, c.esi);  // 005BFF35 push esi
    CallAt(c, R32(0x922560u), 0x005BFF3C);  // 005BFF36 call [0x00922560]
    c.eax = R32(c.esp + 0x64u);  // 005BFF3C mov eax, [esp+0x64]
    Push(c, c.eax);  // 005BFF40 push eax
    c.ecx = c.esp + 0x48u;  // 005BFF41 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005BFF45 push ecx
    CallAt(c, R32(0x922B20u), 0x005BFF4C);  // 005BFF46 call [0x00922B20]
    c.edx = R32(c.eax);  // 005BFF4C mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 005BFF4E mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 005BFF52 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 005BFF55 push 0x00
    Push(c, 0x0u);  // 005BFF57 push 0x00
    W32(c.esp + 0x40u, c.ecx);  // 005BFF59 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 005BFF5D mov edx, [eax+0x08]
    Push(c, 0x41700000u);  // 005BFF60 push 0x41700000
    c.eax = c.esp + 0x40u;  // 005BFF65 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005BFF69 push eax
    Push(c, c.esi);  // 005BFF6A push esi
    W32(c.esp + 0x50u, c.edx);  // 005BFF6B mov [esp+0x50], edx
    CallAt(c, R32(0x922794u), 0x005BFF75);  // 005BFF6F call [0x00922794]
    c.esp = c.esp + 0x34u;  // 005BFF75 add esp, 0x34
    Push(c, 0x83AC7Cu);  // 005BFF78 push 0x83AC7C
    Push(c, c.ecx);  // 005BFF7D push ecx
    c.eax = c.esp;  // 005BFF7E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005BFF80 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005BFF84 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005BFF8B);  // 005BFF86 call 0x0011E750
    Push(c, c.esi);  // 005BFF8B push esi
    CallAt(c, R32(0x922540u), 0x005BFF92);  // 005BFF8C call [0x00922540]
    c.ecx = R32(c.esp + 0x44u);  // 005BFF92 mov ecx, [esp+0x44]
    c.esp = c.esp + 0xCu;  // 005BFF96 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 005BFF99 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BFFA0 pop esi
    c.esp = c.esp + 0x40u;  // 005BFFA1 add esp, 0x40
    return Ret(c);  // 005BFFA4 ret
}

// BroLvl_gela_Scr_StartThread_ent_GELA_3_RunOnLoop_5C4E30 (005C4E30): a piece of Scr_StartThread_ent_GELA_3 (+0x170); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromRep, BroScr_HandleNoteTracks, ScriptString_Release; the script interface's 0x922188, 0x9225E4; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_Scr_StartThread_ent_GELA_3_RunOnLoop_5C4E30(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921EBCu);  // 005C4E30 mov eax, [0x00921EBC]
    ua = c.eax;
    Push(c, c.ebx);  // 005C4E37 push ebx
    Push(c, c.ebp);  // 005C4E38 push ebp
    Push(c, c.esi);  // 005C4E39 push esi
    Push(c, c.edi);  // 005C4E3A push edi
    if (ua != 0) {  // 005C4E3B jz 0x005C4E42
        c.eax = c.eax + 0x4u;  // 005C4E3D add eax, 0x04
        goto loc_005C4E44;  // 005C4E40 jmp 0x005C4E44
    }
    c.eax = 0u;  // 005C4E42 xor eax, eax
loc_005C4E44:
    c.eax = R32(c.eax);  // 005C4E44 mov eax, [eax]
    Push(c, 0x88BCB02Du);  // 005C4E46 push 0x88BCB02D
    Push(c, c.eax);  // 005C4E4B push eax
    CallAt(c, R32(0x922188u), 0x005C4E52);  // 005C4E4C call [0x00922188]
    c.eax = R32(c.esp + 0x24u);  // 005C4E52 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005C4E56 add esp, 0x08
    c.ebx = 0u;  // 005C4E59 xor ebx, ebx
    c.ebp = 0u;  // 005C4E5B xor ebp, ebp
    if (c.eax == 0x1u) {  // 005C4E60 jnz 0x005C4E70
        c.ebx = R32(0x8C956Cu);  // 005C4E62 mov ebx, [0x008C956C]
        c.ebp = R32(0x8C9578u);  // 005C4E68 mov ebp, [0x008C9578]
        goto loc_005C4E86;  // 005C4E6E jmp 0x005C4E86
    }
    if (c.eax != 0x2u) {  // 005C4E73 jz 0x005C4E7A
        if (c.eax != 0x3u) goto loc_005C4E86;  // 005C4E78 jnz 0x005C4E86
    }
    c.ebx = R32(0x8C9554u);  // 005C4E7A mov ebx, [0x008C9554]
    c.ebp = R32(0x8C9560u);  // 005C4E80 mov ebp, [0x008C9560]
loc_005C4E86:
    c.esi = R32(c.esp + 0x14u);  // 005C4E86 mov esi, [esp+0x14]
    Push(c, c.esi);  // 005C4E8A push esi
    CallAt(c, 0x0011DB20, 0x005C4E90);  // 005C4E8B call 0x0011DB20
    c.edi = c.eax;  // 005C4E90 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005C4E92 add esp, 0x04
    if (c.edi == 0) {  // 005C4E97 jnz 0x005C4E9E
        c.edi = 0x922E94u;  // 005C4E99 mov edi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 005C4E9E push 0x408E5187
    c.ecx = c.edi;  // 005C4EA3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005C4EAA);  // 005C4EA5 call 0x0011DB70
    if (c.eax == 0) {  // 005C4EAC jnz 0x005C4EC0
        c.eax = R32(0x922EC0u);  // 005C4EAE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005C4EB3 push eax
        Push(c, 0x408E5187u);  // 005C4EB4 push 0x408E5187
        c.ecx = c.edi;  // 005C4EB9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005C4EC0);  // 005C4EBB call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 005C4EC0 mov dword ptr [eax], 0x00
    c.edi = 0xB7F3F874u;  // 005C4EC6 mov edi, 0xB7F3F874
    goto loc_005C4ED0;  // 005C4ECB jmp 0x005C4ED0
loc_005C4ED0:
    c.eax = R32(0x8C95D8u);  // 005C4ED0 mov eax, [0x008C95D8]
    Push(c, 0x1u);  // 005C4ED5 push 0x01
    Push(c, 0x3F800000u);  // 005C4ED7 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 005C4EDC push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 005C4EE1 push 0x3F800000
    Push(c, c.eax);  // 005C4EE6 push eax
    Push(c, c.ebx);  // 005C4EE7 push ebx
    Push(c, 0xB7F3F874u);  // 005C4EE8 push 0xB7F3F874
    Push(c, c.esi);  // 005C4EED push esi
    CallAt(c, R32(0x9225E4u), 0x005C4EF4);  // 005C4EEE call [0x009225E4]
    c.ecx = R32(0x8C95D8u);  // 005C4EF4 mov ecx, [0x008C95D8]
    c.edx = R32(c.esp + 0x38u);  // 005C4EFA mov edx, [esp+0x38]
    Push(c, 0x1u);  // 005C4EFE push 0x01
    Push(c, 0x3F800000u);  // 005C4F00 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 005C4F05 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 005C4F0A push 0x3F800000
    Push(c, c.ecx);  // 005C4F0F push ecx
    Push(c, c.ebp);  // 005C4F10 push ebp
    Push(c, 0xB7F3F874u);  // 005C4F11 push 0xB7F3F874
    Push(c, c.edx);  // 005C4F16 push edx
    CallAt(c, R32(0x9225E4u), 0x005C4F1D);  // 005C4F17 call [0x009225E4]
    c.esp = c.esp + 0x3Cu;  // 005C4F1D add esp, 0x3C
    c.ecx = c.esp;  // 005C4F20 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005C4F22 mov [esp+0x18], esp
    Push(c, 0x0u);  // 005C4F26 push 0x00
    CallAt(c, 0x0011D5D0, 0x005C4F2D);  // 005C4F28 call 0x0011D5D0
    Push(c, 0x0u);  // 005C4F2D push 0x00
    Push(c, c.edi);  // 005C4F2F push edi
    Push(c, c.ecx);  // 005C4F30 push ecx
    c.eax = c.esp;  // 005C4F31 mov eax, esp
    W32(c.eax, c.esi);  // 005C4F33 mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 005C4F35 lea eax, [esp+0x2C]
    W32(c.esp + 0x24u, c.esp);  // 005C4F39 mov [esp+0x24], esp
    Push(c, c.eax);  // 005C4F3D push eax
    CallAt(c, 0x001ADA20, 0x005C4F43);  // 005C4F3E call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 005C4F43 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005C4F46 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x005C4F4F);  // 005C4F4A call 0x0011D640
    goto loc_005C4ED0;  // 005C4F4F jmp 0x005C4ED0
}

// BroLvl_gela_Event11BazookaAttacker_WaitNotify_5C6410 (005C6410): the texts event11_attacker_bazooka_crap, death_by_bazooka_crap, finished spawning, event11_BLOW_up; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_WaitTill; the script interface's 0x9221C4, 0x922520, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_Event11BazookaAttacker_WaitNotify_5C6410(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C6410 push 0xFFFFFFFF
    Push(c, 0x34F875u);  // 005C6412 push 0x34F875
    c.eax = R32(c.fs_base);  // 005C6417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C641D push eax
    W32(c.fs_base, c.esp);  // 005C641E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C6425 sub esp, 0x08
    Push(c, c.esi);  // 005C6428 push esi
    Push(c, c.edi);  // 005C6429 push edi
    Push(c, 0x80A2A4u);  // 005C642A push 0x80A2A4
    c.ecx = c.esp + 0xCu;  // 005C642F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C6438);  // 005C6433 call 0x0011EB50
    Push(c, 0x0u);  // 005C6438 push 0x00
    Push(c, 0x0u);  // 005C643A push 0x00
    Push(c, 0x0u);  // 005C643C push 0x00
    c.eax = c.esp + 0x14u;  // 005C643E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005C6442 push 0xD786B4C
    Push(c, c.eax);  // 005C6447 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 005C6448 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C6456);  // 005C6450 call [0x009221C4]
    Push(c, 0x0u);  // 005C6456 push 0x00
    Push(c, c.eax);  // 005C6458 push eax
    CallAt(c, R32(0x922520u), 0x005C645F);  // 005C6459 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 005C645F add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 005C6462 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005C6466 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C6473);  // 005C646E call 0x0011D640
    Push(c, 0x808B28u);  // 005C6473 push 0x808B28
    c.ecx = c.esp + 0xCu;  // 005C6478 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C6481);  // 005C647C call 0x0011EB50
    Push(c, 0x0u);  // 005C6481 push 0x00
    Push(c, 0x0u);  // 005C6483 push 0x00
    Push(c, 0x0u);  // 005C6485 push 0x00
    c.ecx = c.esp + 0x14u;  // 005C6487 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005C648B push 0xD786B4C
    Push(c, c.ecx);  // 005C6490 push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 005C6491 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x005C649F);  // 005C6499 call [0x009221C4]
    Push(c, 0x0u);  // 005C649F push 0x00
    Push(c, c.eax);  // 005C64A1 push eax
    CallAt(c, R32(0x922520u), 0x005C64A8);  // 005C64A2 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 005C64A8 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 005C64AB lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005C64AF mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005C64B1 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C64BE);  // 005C64B9 call 0x0011D640
    Push(c, 0x7F6000u);  // 005C64BE push 0x7F6000
    Push(c, c.ecx);  // 005C64C3 push ecx
    c.eax = c.esp;  // 005C64C4 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005C64C6 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 005C64CA mov [eax], esi
    CallAt(c, 0x0011E750, 0x005C64D1);  // 005C64CC call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005C64D1 add esp, 0x08
    Push(c, 0x80A294u);  // 005C64D4 push 0x80A294
    c.ecx = c.esp + 0xCu;  // 005C64D9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C64E2);  // 005C64DD call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 005C64E2 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005C64E7 push eax
    Push(c, c.ecx);  // 005C64E8 push ecx
    W32(c.esp + 0x14u, c.esp);  // 005C64E9 mov [esp+0x14], esp
    c.edi = c.esp;  // 005C64ED mov edi, esp
    Push(c, 0x0u);  // 005C64EF push 0x00
    Push(c, 0x0u);  // 005C64F1 push 0x00
    Push(c, 0x0u);  // 005C64F3 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005C64F5 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C64F9 push 0xD786B4C
    Push(c, c.edx);  // 005C64FE push edx
    W32(c.esp + 0x34u, 0x2u);  // 005C64FF mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x005C650D);  // 005C6507 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C650D add esp, 0x14
    W32(c.edi, c.eax);  // 005C6510 mov [edi], eax
    CallAt(c, 0x0011E570, 0x005C6517);  // 005C6512 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C6517 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005C651A lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005C651E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C652B);  // 005C6526 call 0x0011D640
    Push(c, 0xCu);  // 005C652B push 0x0C
    CallAt(c, R32(0x922928u), 0x005C6533);  // 005C652D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C6533 add esp, 0x04
    if (c.eax != 0) {  // 005C6538 jz 0x005C654C
        W32(c.eax, 0x7F5BA0u);  // 005C653A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BAC90u);  // 005C6540 mov dword ptr [eax+0x04], 0x5BAC90
        W32(c.eax + 0x8u, c.esi);  // 005C6547 mov [eax+0x08], esi
        goto loc_005C654E;  // 005C654A jmp 0x005C654E
    }
    c.eax = 0u;  // 005C654C xor eax, eax
loc_005C654E:
    Push(c, 0x0u);  // 005C654E push 0x00
    Push(c, c.eax);  // 005C6550 push eax
    Push(c, c.esi);  // 005C6551 push esi
    Push(c, 0x0u);  // 005C6552 push 0x00
    Push(c, 0x0u);  // 005C6554 push 0x00
    Push(c, 0x0u);  // 005C6556 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C655E);  // 005C6558 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 005C655E mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 005C6562 add esp, 0x18
    c.edi = Pop(c);  // 005C6565 pop edi
    W32(c.fs_base, c.ecx);  // 005C6566 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C656D pop esi
    c.esp = c.esp + 0x14u;  // 005C656E add esp, 0x14
    return Ret(c);  // 005C6571 ret
}

// BroLvl_gela_WaitLoop_5C6870 (005C6870): a piece of FUN_005c6580 (+0x2F0); calls Scr_StartThread_ent_ent_PROLOGUE, Scr_Wait, BroScr_TriggerOn, BroScr_TriggerOff; the script interface's 0x922B20, 0x922524, 0x922268; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitLoop_5C6870(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x60u;  // 005C6870 sub esp, 0x60
    Push(c, c.esi);  // 005C6873 push esi
    c.esi = R32(c.esp + 0x68u);  // 005C6874 mov esi, [esp+0x68]
    Push(c, c.edi);  // 005C6878 push edi
    c.eax = c.esp + 0x70u;  // 005C6879 lea eax, [esp+0x70]
    Push(c, c.eax);  // 005C687D push eax
    Push(c, c.ecx);  // 005C687E push ecx
    c.eax = c.esp;  // 005C687F mov eax, esp
    Push(c, 0x5BAF20u);  // 005C6881 push 0x5BAF20
    Push(c, 0x0u);  // 005C6886 push 0x00
    Push(c, 0x0u);  // 005C6888 push 0x00
    Push(c, 0x0u);  // 005C688A push 0x00
    Push(c, 0x0u);  // 005C688C push 0x00
    W32(c.eax, c.esi);  // 005C688E mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x005C6895);  // 005C6890 call 0x0045A6D0
    c.edi = R32(c.esp + 0x8Cu);  // 005C6895 mov edi, [esp+0x8C]
    c.esp = c.esp + 0x1Cu;  // 005C689C add esp, 0x1C
loc_005C68A0:
    c.ecx = c.esp + 0x50u;  // 005C68A0 lea ecx, [esp+0x50]
    Push(c, c.edi);  // 005C68A4 push edi
    Push(c, c.ecx);  // 005C68A5 push ecx
    CallAt(c, R32(0x922B20u), 0x005C68AC);  // 005C68A6 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C68AC mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005C68AE movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x28u, c.edx);  // 005C68B6 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C68BA mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 005C68BD mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C68C1 mov edx, [eax+0x08]
    c.ecx = R32(0x921EBCu);  // 005C68C4 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005C68CA lea eax, [esp+0x10]
    W32(c.esp + 0x30u, c.edx);  // 005C68CE mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 005C68D2 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 005C68D8 push eax
    Push(c, c.edx);  // 005C68D9 push edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C68DA movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C68E0 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C68E6 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922524u), 0x005C68F2);  // 005C68EC call [0x00922524]
    c.eax = R32(c.esp + 0x18u);  // 005C68F2 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 005C68F6 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 005C68FA mov edx, [esp+0x20]
    W32(c.esp + 0x3Cu, c.eax);  // 005C68FE mov [esp+0x3C], eax
    c.eax = c.esp + 0x30u;  // 005C6902 lea eax, [esp+0x30]
    W32(c.esp + 0x40u, c.ecx);  // 005C6906 mov [esp+0x40], ecx
    Push(c, c.eax);  // 005C690A push eax
    c.ecx = c.esp + 0x40u;  // 005C690B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005C690F push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 005C6910 mov [esp+0x4C], edx
    CallAt(c, R32(0x922268u), 0x005C691A);  // 005C6914 call [0x00922268]
    x87_push(c, double(F(0x8061C4u)));  // 005C691A fld [0x008061C4]
    c.esp = c.esp + 0x18u;  // 005C6920 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005C6923 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005C6925 fstp st0
    if (da > db) {  // 005C6927 jbe 0x005C6941
        Push(c, 0x3F800000u);  // 005C6929 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x005C6933);  // 005C692E call 0x0011E4F0
        c.eax = c.esp;  // 005C6933 mov eax, esp
        W32(c.eax, c.esi);  // 005C6935 mov [eax], esi
        CallAt(c, 0x0019B940, 0x005C693C);  // 005C6937 call 0x0019B940
        goto loc_005C69D6;  // 005C693C jmp 0x005C69D6
    }
    c.edx = c.esp + 0x5Cu;  // 005C6941 lea edx, [esp+0x5C]
    Push(c, c.edi);  // 005C6945 push edi
    Push(c, c.edx);  // 005C6946 push edx
    CallAt(c, R32(0x922B20u), 0x005C694D);  // 005C6947 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C694D mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005C694F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.ecx);  // 005C6957 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 005C695B mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 005C695E mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 005C6962 mov eax, [eax+0x08]
    c.edx = R32(0x921EBCu);  // 005C6965 mov edx, [0x00921EBC]
    c.ecx = c.esp + 0x1Cu;  // 005C696B lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.eax);  // 005C696F mov [esp+0x48], eax
    c.eax = R32(c.edx + 0x7F8u);  // 005C6973 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 005C6979 push ecx
    Push(c, c.eax);  // 005C697A push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C697B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C6981 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005C6987 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922524u), 0x005C6993);  // 005C698D call [0x00922524]
    c.ecx = R32(c.esp + 0x24u);  // 005C6993 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 005C6997 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 005C699B mov eax, [esp+0x2C]
    W32(c.esp + 0x54u, c.ecx);  // 005C699F mov [esp+0x54], ecx
    c.ecx = c.esp + 0x48u;  // 005C69A3 lea ecx, [esp+0x48]
    W32(c.esp + 0x58u, c.edx);  // 005C69A7 mov [esp+0x58], edx
    Push(c, c.ecx);  // 005C69AB push ecx
    c.edx = c.esp + 0x58u;  // 005C69AC lea edx, [esp+0x58]
    Push(c, c.edx);  // 005C69B0 push edx
    W32(c.esp + 0x64u, c.eax);  // 005C69B1 mov [esp+0x64], eax
    CallAt(c, R32(0x922268u), 0x005C69BB);  // 005C69B5 call [0x00922268]
    x87_push(c, double(F(0x80A2C4u)));  // 005C69BB fld [0x0080A2C4]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005C69C1 fxch st1
    c.esp = c.esp + 0x18u;  // 005C69C3 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005C69C6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005C69C8 fstp st0
    if (!(da > db)) goto loc_005C69D9;  // 005C69CA jbe 0x005C69D9
    Push(c, c.ecx);  // 005C69CC push ecx
    c.eax = c.esp;  // 005C69CD mov eax, esp
    W32(c.eax, c.esi);  // 005C69CF mov [eax], esi
    CallAt(c, 0x0019B830, 0x005C69D6);  // 005C69D1 call 0x0019B830
loc_005C69D6:
    c.esp = c.esp + 0x4u;  // 005C69D6 add esp, 0x04
loc_005C69D9:
    Push(c, 0x3DCCCCCDu);  // 005C69D9 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C69E3);  // 005C69DE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C69E3 add esp, 0x04
    goto loc_005C68A0;  // 005C69E6 jmp 0x005C68A0
}

// BroLvl_gela_WaitLoop_5C7850 (005C7850): calls DynArray_Resize, Scr_Wait, BroScr_TriggerOff, ScriptString_Release, Scr_Free; the script interface's 0x9221C4, 0x922530, 0x9221A4; a loop; an SEH frame
void BroLvl_gela_WaitLoop_5C7850(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C7850 push 0xFFFFFFFF
    Push(c, 0x34F915u);  // 005C7852 push 0x34F915
    c.eax = R32(c.fs_base);  // 005C7857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C785D push eax
    W32(c.fs_base, c.esp);  // 005C785E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C7865 sub esp, 0x08
    Push(c, c.ebx);  // 005C7868 push ebx
    Push(c, c.ebp);  // 005C7869 push ebp
    Push(c, c.esi);  // 005C786A push esi
    Push(c, c.edi);  // 005C786B push edi
    c.eax = R32(c.esp + 0x2Cu);  // 005C786C mov eax, [esp+0x2C]
    ua = c.eax; ub = R32(0x922EB4u);
    Push(c, 0x0u);  // 005C7876 push 0x00
    Push(c, 0x0u);  // 005C7878 push 0x00
    W32(c.esp + 0x28u, 0x1u);  // 005C787A mov dword ptr [esp+0x28], 0x01
    Push(c, 0x0u);  // 005C7882 push 0x00
    if (ua != ub) {  // 005C7884 jz 0x005C788E
        Push(c, c.eax);  // 005C7886 push eax
        c.eax = c.esp + 0x38u;  // 005C7887 lea eax, [esp+0x38]
        Push(c, c.eax);  // 005C788B push eax
        goto loc_005C7898;  // 005C788C jmp 0x005C7898
    }
    Push(c, 0xD786B4Cu);  // 005C788E push 0xD786B4C
    c.ecx = c.esp + 0x38u;  // 005C7893 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005C7897 push ecx
loc_005C7898:
    CallAt(c, R32(0x9221C4u), 0x005C789E);  // 005C7898 call [0x009221C4]
    c.ebp = R32(c.esp + 0x4Cu);  // 005C789E mov ebp, [esp+0x4C]
    c.edi = R32(c.esp + 0x44u);  // 005C78A2 mov edi, [esp+0x44]
    c.esp = c.esp + 0x14u;  // 005C78A6 add esp, 0x14
    ua = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 005C78AB mov [esp+0x10], eax
    c.ebx = c.ebp;  // 005C78AF mov ebx, ebp
    if (ua == 0) goto loc_005C7928;  // 005C78B1 jz 0x005C7928
    c.edx = 0u;  // 005C78B3 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 005C78B7 setnle dl
    W32(c.esp + 0x14u, c.edx);  // 005C78BA mov [esp+0x14], edx
    c.edi = c.edi;  // 005C78BE mov edi, edi
loc_005C78C0:
    c.eax = R32(c.esp + 0x14u);  // 005C78C0 mov eax, [esp+0x14]
    c.esi = 0u;  // 005C78C4 xor esi, esi
    ua = c.eax;
    W32(c.esp + 0x2Cu, c.esi);  // 005C78C8 mov [esp+0x2C], esi
    if (ua == 0) goto loc_005C7913;  // 005C78CC jz 0x005C7913
    c.edi = c.edi;  // 005C78CE mov edi, edi
loc_005C78D0:
    if (c.esi >= c.ebp) {  // 005C78D2 jb 0x005C78ED
        c.eax = c.esi + 0x1u;  // 005C78D4 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005C78D7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005C78DA push ecx
        Push(c, c.eax);  // 005C78DB push eax
        c.ecx = c.esp + 0x38u;  // 005C78DC lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005C78E5);  // 005C78E0 call 0x00015A90
        c.edi = R32(c.esp + 0x30u);  // 005C78E5 mov edi, [esp+0x30]
        c.ebp = R32(c.esp + 0x38u);  // 005C78E9 mov ebp, [esp+0x38]
    }
    c.edx = R32(c.esp + 0x10u);  // 005C78ED mov edx, [esp+0x10]
    c.eax = R32(c.edi + c.esi * 4);  // 005C78F1 mov eax, [edi+esi*4]
    Push(c, c.edx);  // 005C78F4 push edx
    Push(c, c.eax);  // 005C78F5 push eax
    CallAt(c, R32(0x922530u), 0x005C78FC);  // 005C78F6 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 005C78FC add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 005C7901 jz 0x005C7907
        W32(c.esp + 0x2Cu, R32(c.esp + 0x2Cu) + 1u);  // 005C7903 inc [esp+0x2C]
    }
    c.esi = c.esi + 1u;  // 005C7907 inc esi
    c.eax = 0u;  // 005C7908 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 005C790C setl al
    if (c.eax != 0) goto loc_005C78D0;  // 005C7911 jnz 0x005C78D0
loc_005C7913:
    Push(c, 0x3DCCCCCDu);  // 005C7913 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C791D);  // 005C7918 call 0x0011E4F0
    c.eax = R32(c.esp + 0x30u);  // 005C791D mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 005C7921 add esp, 0x04
    if (c.eax != c.ebx) goto loc_005C78C0;  // 005C7926 jnz 0x005C78C0
loc_005C7928:
    Push(c, c.ecx);  // 005C7928 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 005C7929 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 005C792D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005C792F mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005C7933 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x005C793A);  // 005C7935 call 0x0019B830
    c.eax = R32(0x921EBCu);  // 005C793A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005C793F add esp, 0x04
    if (c.eax != 0) {  // 005C7944 jz 0x005C794B
        c.eax = c.eax + 0x4u;  // 005C7946 add eax, 0x04
        goto loc_005C794D;  // 005C7949 jmp 0x005C794D
    }
    c.eax = 0u;  // 005C794B xor eax, eax
loc_005C794D:
    c.eax = R32(c.eax);  // 005C794D mov eax, [eax]
    Push(c, 0x32C28E36u);  // 005C794F push 0x32C28E36
    Push(c, c.eax);  // 005C7954 push eax
    CallAt(c, R32(0x9221A4u), 0x005C795B);  // 005C7955 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005C795B add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 005C795E lea ecx, [esp+0x28]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 005C7962 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x005C796C);  // 005C7967 call 0x0011D640
    ua = c.edi;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005C796E mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != 0) {  // 005C7976 jz 0x005C7981
        Push(c, c.edi);  // 005C7978 push edi
        CallAt(c, 0x002F5E10, 0x005C797E);  // 005C7979 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C797E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 005C7981 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005C7985 pop edi
    c.esi = Pop(c);  // 005C7986 pop esi
    c.ebp = Pop(c);  // 005C7987 pop ebp
    W32(c.fs_base, c.ecx);  // 005C7988 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C798F pop ebx
    c.esp = c.esp + 0x14u;  // 005C7990 add esp, 0x14
    return Ret(c);  // 005C7993 ret
}

// BroLvl_gela_Event3TrenchBCharge_WaitLoop_5CCE80 (005CCE80): the texts trig_evnt03_trenchB_charge, ent_evnt03_trenchB_charge; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, Scr_Wait, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x92268C; a loop; an SEH frame
void BroLvl_gela_Event3TrenchBCharge_WaitLoop_5CCE80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CCE80 push 0xFFFFFFFF
    Push(c, 0x34FF53u);  // 005CCE82 push 0x34FF53
    c.eax = R32(c.fs_base);  // 005CCE87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CCE8D push eax
    W32(c.fs_base, c.esp);  // 005CCE8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005CCE95 sub esp, 0x14
    Push(c, c.ebx);  // 005CCE98 push ebx
    Push(c, c.esi);  // 005CCE99 push esi
    Push(c, c.ecx);  // 005CCE9A push ecx
    c.ecx = c.esp;  // 005CCE9B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005CCE9D mov [esp+0x10], esp
    Push(c, 0x80AA3Cu);  // 005CCEA1 push 0x80AA3C
    CallAt(c, 0x0011EB50, 0x005CCEAB);  // 005CCEA6 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CCEB0);  // 005CCEAB call 0x005BD600
    Push(c, 0x40400000u);  // 005CCEB0 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005CCEBA);  // 005CCEB5 call 0x0011E4F0
    c.ebx = 0u;  // 005CCEBA xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 005CCEBC add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 005CCEBF mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005CCEC3 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005CCEC7 mov [esp+0x18], ebx
    Push(c, 0x80AA20u);  // 005CCECB push 0x80AA20
    c.ecx = c.esp + 0xCu;  // 005CCED0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 005CCED4 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x005CCEDD);  // 005CCED8 call 0x0011EB50
    Push(c, c.ebx);  // 005CCEDD push ebx
    c.ecx = c.esp + 0x14u;  // 005CCEDE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005CCEE2 push ecx
    c.eax = 0x2D36ED4Eu;  // 005CCEE3 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CCEE8 push eax
    c.edx = c.esp + 0x14u;  // 005CCEE9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005CCEED push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005CCEEE mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x005CCEF8);  // 005CCEF3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CCEF8 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005CCEFB lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 005CCEFF mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x005CCF08);  // 005CCF03 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005CCF08 mov ecx, [esp+0x18]
    c.eax = 0u;  // 005CCF0C xor eax, eax
    c.esi = 0u;  // 005CCF0E xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005CCF12 setnle al
    if (c.eax == c.ebx) goto loc_005CCF6D;  // 005CCF17 jz 0x005CCF6D
    c.esp = c.esp;  // 005CCF19 lea esp, [esp]
loc_005CCF20:
    if (c.esi < c.ecx) {  // 005CCF22 jnb 0x005CCF2D
        c.eax = R32(c.esp + 0x10u);  // 005CCF24 mov eax, [esp+0x10]
        c.ecx = c.eax + c.esi * 4;  // 005CCF28 lea ecx, [eax+esi*4]
        goto loc_005CCF45;  // 005CCF2B jmp 0x005CCF45
    }
    c.eax = c.esi + 0x1u;  // 005CCF2D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CCF30 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CCF33 push ecx
    Push(c, c.eax);  // 005CCF34 push eax
    c.ecx = c.esp + 0x18u;  // 005CCF35 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005CCF3E);  // 005CCF39 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 005CCF3E mov edx, [esp+0x10]
    c.ecx = c.edx + c.esi * 4;  // 005CCF42 lea ecx, [edx+esi*4]
loc_005CCF45:
    c.eax = R32(0x921EBCu);  // 005CCF45 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005CCF4A mov eax, [eax+0x7F8]
    c.ecx = R32(c.ecx);  // 005CCF50 mov ecx, [ecx]
    Push(c, c.eax);  // 005CCF52 push eax
    Push(c, c.ecx);  // 005CCF53 push ecx
    CallAt(c, R32(0x92268Cu), 0x005CCF5A);  // 005CCF54 call [0x0092268C]
    c.ecx = R32(c.esp + 0x20u);  // 005CCF5A mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 005CCF5E add esp, 0x08
    c.esi = c.esi + 1u;  // 005CCF61 inc esi
    c.eax = 0u;  // 005CCF62 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CCF66 setl al
    if (c.eax != c.ebx) goto loc_005CCF20;  // 005CCF6B jnz 0x005CCF20
loc_005CCF6D:
    c.eax = R32(c.esp + 0x10u);  // 005CCF6D mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005CCF73 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 005CCF7B jz 0x005CCF86
        Push(c, c.eax);  // 005CCF7D push eax
        CallAt(c, 0x002F5E10, 0x005CCF83);  // 005CCF7E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CCF83 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 005CCF86 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 005CCF8A pop esi
    W32(c.fs_base, c.ecx);  // 005CCF8B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CCF92 pop ebx
    c.esp = c.esp + 0x20u;  // 005CCF93 add esp, 0x20
    return Ret(c);  // 005CCF96 ret
}

// BroLvl_gela_RunOnLoop_5CED20 (005CED20): the texts trig_event05_move_bridge, SQD_HAW_MVT_08_MoveMove, 500; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, BroLvl_gela_SetFriendlyChain, DynArray_Resize; the script interface's 0x9221A4, 0x92220C, 0x9223A0, 0x92268C; a loop; an SEH frame
void BroLvl_gela_RunOnLoop_5CED20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005CED20 push 0xFFFFFFFF
    Push(c, 0x35013Bu);  // 005CED22 push 0x35013B
    c.eax = R32(c.fs_base);  // 005CED27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CED2D push eax
    W32(c.fs_base, c.esp);  // 005CED2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005CED35 sub esp, 0x08
    Push(c, c.ebx);  // 005CED38 push ebx
    Push(c, c.ebp);  // 005CED39 push ebp
    Push(c, c.esi);  // 005CED3A push esi
    Push(c, c.edi);  // 005CED3B push edi
    Push(c, c.ecx);  // 005CED3C push ecx
    c.ecx = c.esp;  // 005CED3D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CED3F mov [esp+0x18], esp
    Push(c, 0x80AE10u);  // 005CED43 push 0x80AE10
    CallAt(c, 0x0011EB50, 0x005CED4D);  // 005CED48 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CED52);  // 005CED4D call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005CED52 mov eax, [0x00921EBC]
    c.ebx = 0u;  // 005CED57 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 005CED59 add esp, 0x04
    if (c.eax != c.ebx) {  // 005CED5E jz 0x005CED65
        c.eax = c.eax + 0x4u;  // 005CED60 add eax, 0x04
        goto loc_005CED67;  // 005CED63 jmp 0x005CED67
    }
    c.eax = 0u;  // 005CED65 xor eax, eax
loc_005CED67:
    c.eax = R32(c.eax);  // 005CED67 mov eax, [eax]
    Push(c, 0x5387F5F7u);  // 005CED69 push 0x5387F5F7
    Push(c, c.eax);  // 005CED6E push eax
    CallAt(c, R32(0x9221A4u), 0x005CED75);  // 005CED6F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005CED75 add esp, 0x08
    Push(c, 0x80ADF8u);  // 005CED78 push 0x80ADF8
    c.ecx = c.esp + 0x14u;  // 005CED7D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CED86);  // 005CED81 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CED86 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CED8B mov eax, [eax+0x864]
    Push(c, c.ebx);  // 005CED91 push ebx
    Push(c, 0x9BCFE79Fu);  // 005CED92 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CED97 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CED9B push ecx
    Push(c, c.eax);  // 005CED9C push eax
    W32(c.esp + 0x30u, c.ebx);  // 005CED9D mov [esp+0x30], ebx
    CallAt(c, R32(0x92220Cu), 0x005CEDA7);  // 005CEDA1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CEDA7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CEDAA lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005CEDAE mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CEDBB);  // 005CEDB6 call 0x0011D640
    Push(c, c.ecx);  // 005CEDBB push ecx
    c.ecx = c.esp;  // 005CEDBC mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CEDBE mov [esp+0x18], esp
    Push(c, 0x832FE0u);  // 005CEDC2 push 0x832FE0
    CallAt(c, 0x0011EB50, 0x005CEDCC);  // 005CEDC7 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CEDD1);  // 005CEDCC call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005CEDD1 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CEDD6 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005CEDDC add esp, 0x04
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_005CEE7C;  // 005CEDE1 jle 0x005CEE7C
    c.esi = 0x1u;  // 005CEDE7 mov esi, 0x01
    c.esp = c.esp;  // 005CEDEC lea esp, [esp]
loc_005CEDF0:
    c.edi = c.eax + 0x8ACu;  // 005CEDF0 lea edi, [eax+0x8AC]
    c.eax = R32(c.edi + 0x8u);  // 005CEDF6 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 005CEDF9 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 005CEDFE jb 0x005CEE0C
        c.edx = c.esi + 0x3u;  // 005CEE00 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005CEE03 push edx
        Push(c, c.esi);  // 005CEE04 push esi
        c.ecx = c.edi;  // 005CEE05 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CEE0C);  // 005CEE07 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005CEE0C mov eax, [edi]
    Push(c, 0x0u);  // 005CEE0E push 0x00
    c.eax = c.eax + c.ebx;  // 005CEE10 add eax, ebx
    c.eax = R32(c.eax);  // 005CEE12 mov eax, [eax]
    Push(c, 0x1u);  // 005CEE14 push 0x01
    Push(c, 0x1u);  // 005CEE16 push 0x01
    Push(c, c.eax);  // 005CEE18 push eax
    CallAt(c, R32(0x9223A0u), 0x005CEE1F);  // 005CEE19 call [0x009223A0]
    c.edi = R32(0x921EBCu);  // 005CEE1F mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x8B4u);  // 005CEE25 mov eax, [edi+0x8B4]
    c.edi = c.edi + 0x8ACu;  // 005CEE2B add edi, 0x8AC
    c.esp = c.esp + 0x10u;  // 005CEE31 add esp, 0x10
    if (c.ebp >= c.eax) {  // 005CEE36 jb 0x005CEE44
        c.ecx = c.esi + 0x3u;  // 005CEE38 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005CEE3B push ecx
        Push(c, c.esi);  // 005CEE3C push esi
        c.ecx = c.edi;  // 005CEE3D mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CEE44);  // 005CEE3F call 0x00015A90
    }
    c.edx = R32(0x921EBCu);  // 005CEE44 mov edx, [0x00921EBC]
    c.eax = R32(c.edi);  // 005CEE4A mov eax, [edi]
    c.ecx = R32(c.edx + 0x7F8u);  // 005CEE4C mov ecx, [edx+0x7F8]
    c.edx = R32(c.eax + c.ebx * 1);  // 005CEE52 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005CEE55 add eax, ebx
    Push(c, c.ecx);  // 005CEE57 push ecx
    Push(c, c.edx);  // 005CEE58 push edx
    CallAt(c, R32(0x92268Cu), 0x005CEE5F);  // 005CEE59 call [0x0092268C]
    c.eax = R32(0x921EBCu);  // 005CEE5F mov eax, [0x00921EBC]
    c.edx = R32(c.eax + 0x8B4u);  // 005CEE64 mov edx, [eax+0x8B4]
    c.esp = c.esp + 0x8u;  // 005CEE6A add esp, 0x08
    c.esi = c.esi + 1u;  // 005CEE6D inc esi
    c.ecx = c.esi - 0x1u;  // 005CEE6E lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 005CEE71 add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_005CEDF0;  // 005CEE76 jl 0x005CEDF0
loc_005CEE7C:
    c.ecx = R32(c.esp + 0x18u);  // 005CEE7C mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005CEE80 pop edi
    c.esi = Pop(c);  // 005CEE81 pop esi
    c.ebp = Pop(c);  // 005CEE82 pop ebp
    W32(c.fs_base, c.ecx);  // 005CEE83 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CEE8A pop ebx
    c.esp = c.esp + 0x14u;  // 005CEE8B add esp, 0x14
    return Ret(c);  // 005CEE8E ret
}

// BroLvl_gela_Event6Vista_RunOnLoop_5D0220 (005D0220): the texts trig_evnt06_vista, ent_event06_beach_vehc, 650; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, BroLvl_gela_SetFriendlyChain, Scr_Free; the script interface's 0x922564; a loop; an SEH frame
void BroLvl_gela_Event6Vista_RunOnLoop_5D0220(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D0220 push 0xFFFFFFFF
    Push(c, 0x35033Fu);  // 005D0222 push 0x35033F
    c.eax = R32(c.fs_base);  // 005D0227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D022D push eax
    W32(c.fs_base, c.esp);  // 005D022E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005D0235 sub esp, 0x14
    Push(c, c.ebx);  // 005D0238 push ebx
    Push(c, c.esi);  // 005D0239 push esi
    Push(c, c.ecx);  // 005D023A push ecx
    c.ecx = c.esp;  // 005D023B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005D023D mov [esp+0x10], esp
    Push(c, 0x80B0B4u);  // 005D0241 push 0x80B0B4
    CallAt(c, 0x0011EB50, 0x005D024B);  // 005D0246 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D0250);  // 005D024B call 0x005BD600
    c.ebx = 0u;  // 005D0250 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 005D0252 add esp, 0x04
    W32(c.esp + 0x10u, c.ebx);  // 005D0255 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005D0259 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005D025D mov [esp+0x18], ebx
    Push(c, 0x80B09Cu);  // 005D0261 push 0x80B09C
    c.ecx = c.esp + 0xCu;  // 005D0266 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 005D026A mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x005D0273);  // 005D026E call 0x0011EB50
    Push(c, c.ebx);  // 005D0273 push ebx
    c.ecx = c.esp + 0x14u;  // 005D0274 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005D0278 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D0279 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D027E push eax
    c.edx = c.esp + 0x14u;  // 005D027F lea edx, [esp+0x14]
    Push(c, c.edx);  // 005D0283 push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005D0284 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x005D028E);  // 005D0289 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D028E add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005D0291 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 005D0295 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x005D029E);  // 005D0299 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005D029E mov ecx, [esp+0x18]
    c.eax = 0u;  // 005D02A2 xor eax, eax
    c.esi = 0u;  // 005D02A4 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005D02A8 setnle al
    if (c.eax == c.ebx) goto loc_005D02F1;  // 005D02AD jz 0x005D02F1
loc_005D02B0:
    if (c.esi < c.ecx) {  // 005D02B2 jnb 0x005D02BD
        c.eax = R32(c.esp + 0x10u);  // 005D02B4 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 005D02B8 lea eax, [eax+esi*4]
        goto loc_005D02D5;  // 005D02BB jmp 0x005D02D5
    }
    c.eax = c.esi + 0x1u;  // 005D02BD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D02C0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D02C3 push ecx
    Push(c, c.eax);  // 005D02C4 push eax
    c.ecx = c.esp + 0x18u;  // 005D02C5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005D02CE);  // 005D02C9 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 005D02CE mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 005D02D2 lea eax, [edx+esi*4]
loc_005D02D5:
    c.eax = R32(c.eax);  // 005D02D5 mov eax, [eax]
    Push(c, c.eax);  // 005D02D7 push eax
    CallAt(c, R32(0x922564u), 0x005D02DE);  // 005D02D8 call [0x00922564]
    c.ecx = R32(c.esp + 0x1Cu);  // 005D02DE mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005D02E2 add esp, 0x04
    c.esi = c.esi + 1u;  // 005D02E5 inc esi
    c.eax = 0u;  // 005D02E6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005D02EA setl al
    if (c.eax != c.ebx) goto loc_005D02B0;  // 005D02EF jnz 0x005D02B0
loc_005D02F1:
    Push(c, c.ecx);  // 005D02F1 push ecx
    c.ecx = c.esp;  // 005D02F2 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005D02F4 mov [esp+0x10], esp
    Push(c, 0x809388u);  // 005D02F8 push 0x809388
    CallAt(c, 0x0011EB50, 0x005D0302);  // 005D02FD call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D0307);  // 005D0302 call 0x005BD570
    c.eax = R32(c.esp + 0x14u);  // 005D0307 mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 005D030B add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005D0310 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 005D0318 jz 0x005D0323
        Push(c, c.eax);  // 005D031A push eax
        CallAt(c, 0x002F5E10, 0x005D0320);  // 005D031B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D0320 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 005D0323 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 005D0327 pop esi
    W32(c.fs_base, c.ecx);  // 005D0328 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D032F pop ebx
    c.esp = c.esp + 0x20u;  // 005D0330 add esp, 0x20
    return Ret(c);  // 005D0333 ret
}

// BroLvl_gela_DukwProp_WaitLoop_5D63A0 (005D63A0): the texts reached_end_node, movedone, gela_dukw_prop; calls Scr_EndOnString, Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTillArgs; the script interface's 0x922230, 0x9225F0, 0x922928, 0x92216C, 0x9225E4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_DukwProp_WaitLoop_5D63A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D63A0 push 0xFFFFFFFF
    Push(c, 0x350A81u);  // 005D63A2 push 0x350A81
    c.eax = R32(c.fs_base);  // 005D63A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D63AD push eax
    W32(c.fs_base, c.esp);  // 005D63AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005D63B5 push ecx
    Push(c, c.ebx);  // 005D63B6 push ebx
    Push(c, c.ebp);  // 005D63B7 push ebp
    Push(c, c.esi);  // 005D63B8 push esi
    c.esi = R32(c.esp + 0x20u);  // 005D63B9 mov esi, [esp+0x20]
    Push(c, c.edi);  // 005D63BD push edi
    Push(c, 0x83ABFCu);  // 005D63BE push 0x83ABFC
    Push(c, c.ecx);  // 005D63C3 push ecx
    c.eax = c.esp;  // 005D63C4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D63C6 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005D63CA mov [eax], esi
    CallAt(c, 0x0011D930, 0x005D63D1);  // 005D63CC call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005D63D1 add esp, 0x08
    Push(c, 0x83AC7Cu);  // 005D63D4 push 0x83AC7C
    Push(c, c.ecx);  // 005D63D9 push ecx
    c.eax = c.esp;  // 005D63DA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005D63DC mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005D63E0 mov [eax], esi
    CallAt(c, 0x0011D930, 0x005D63E7);  // 005D63E2 call 0x0011D930
    Push(c, 0x3F800000u);  // 005D63E7 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005D63F2);  // 005D63EC call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 005D63F2 fstp [esp+0x08]
    c.esp = c.esp + 0x8u;  // 005D63F6 add esp, 0x08
    CallAt(c, 0x0011E4F0, 0x005D63FE);  // 005D63F9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D63FE add esp, 0x04
    Push(c, 0x808B8Cu);  // 005D6401 push 0x808B8C
    c.ecx = c.esp + 0x28u;  // 005D6406 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005D640F);  // 005D640A call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 005D640F lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D6413 push eax
    Push(c, c.esi);  // 005D6414 push esi
    W32(c.esp + 0x24u, 0x0u);  // 005D6415 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9225F0u), 0x005D6423);  // 005D641D call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005D6423 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 005D6426 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005D642A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D6437);  // 005D6432 call 0x0011D640
    c.ebp = R32(0x8C9608u);  // 005D6437 mov ebp, [0x008C9608]
    Push(c, 0xCu);  // 005D643D push 0x0C
    CallAt(c, R32(0x922928u), 0x005D6445);  // 005D643F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6445 add esp, 0x04
    if (c.eax != 0) {  // 005D644A jz 0x005D645E
        W32(c.eax, 0x7F5BA0u);  // 005D644C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C8350u);  // 005D6452 mov dword ptr [eax+0x04], 0x5C8350
        W32(c.eax + 0x8u, c.esi);  // 005D6459 mov [eax+0x08], esi
        goto loc_005D6460;  // 005D645C jmp 0x005D6460
    }
    c.eax = 0u;  // 005D645E xor eax, eax
loc_005D6460:
    Push(c, 0x0u);  // 005D6460 push 0x00
    Push(c, c.eax);  // 005D6462 push eax
    Push(c, c.esi);  // 005D6463 push esi
    Push(c, 0x0u);  // 005D6464 push 0x00
    Push(c, 0x0u);  // 005D6466 push 0x00
    Push(c, 0x0u);  // 005D6468 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D6470);  // 005D646A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D6470 add esp, 0x18
    c.edi = 0x199A4u;  // 005D6473 mov edi, 0x199A4
    c.ebx = 0xADC1542Du;  // 005D6478 mov ebx, 0xADC1542D
    c.ecx = c.ecx;  // 005D647D lea ecx, [ecx]
loc_005D6480:
    c.ecx = R32(0x8C95F0u);  // 005D6480 mov ecx, [0x008C95F0]
    Push(c, 0x1u);  // 005D6486 push 0x01
    Push(c, 0x3F800000u);  // 005D6488 push 0x3F800000
    Push(c, 0x3F800000u);  // 005D648D push 0x3F800000
    Push(c, 0x3F800000u);  // 005D6492 push 0x3F800000
    Push(c, c.ecx);  // 005D6497 push ecx
    Push(c, c.ebp);  // 005D6498 push ebp
    Push(c, 0xADC1542Du);  // 005D6499 push 0xADC1542D
    Push(c, c.esi);  // 005D649E push esi
    CallAt(c, R32(0x9225E4u), 0x005D64A5);  // 005D649F call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 005D64A5 add esp, 0x1C
    c.eax = c.esp;  // 005D64A8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005D64AA mov [esp+0x28], esp
    Push(c, c.ecx);  // 005D64AE push ecx
    W32(c.eax, 0x0u);  // 005D64AF mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005D64B5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005D64B7 mov [esp+0x2C], esp
    Push(c, c.edi);  // 005D64BB push edi
    Push(c, c.ebx);  // 005D64BC push ebx
    Push(c, c.ecx);  // 005D64BD push ecx
    W32(c.eax, 0x0u);  // 005D64BE mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005D64C4 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005D64C6 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005D64CA mov [eax], esi
    CallAt(c, 0x0011E650, 0x005D64D1);  // 005D64CC call 0x0011E650
    c.esp = c.esp + 0x14u;  // 005D64D1 add esp, 0x14
    goto loc_005D6480;  // 005D64D4 jmp 0x005D6480
}

// BroLvl_gela_Event2aModel_WaitTill_5D82B0 (005D82B0): the texts gela_e2a, gela_zone02, c_vicsic1_lod2; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, BroLvl_gela_Event2DeleteDenley; the script interface's 0x922A30, 0x922A34, 0x922548; an SEH frame
void BroLvl_gela_Event2aModel_WaitTill_5D82B0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005D82B0 push 0xFFFFFFFF
    Push(c, 0x350C63u);  // 005D82B2 push 0x350C63
    c.eax = R32(c.fs_base);  // 005D82B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D82BD push eax
    W32(c.fs_base, c.esp);  // 005D82BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005D82C5 sub esp, 0x08
    Push(c, c.esi);  // 005D82C8 push esi
    Push(c, 0x80B92Cu);  // 005D82C9 push 0x80B92C
    c.ecx = c.esp + 0x8u;  // 005D82CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005D82D7);  // 005D82D2 call 0x0011EB50
    c.eax = R32(c.esp + 0x4u);  // 005D82D7 mov eax, [esp+0x04]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 005D82DD mov dword ptr [esp+0x14], 0x00
    if (ua != 0) {  // 005D82E5 jz 0x005D82EC
        c.eax = c.eax + 0x6u;  // 005D82E7 add eax, 0x06
        goto loc_005D82EE;  // 005D82EA jmp 0x005D82EE
    }
    c.eax = 0u;  // 005D82EC xor eax, eax
loc_005D82EE:
    Push(c, 0x1u);  // 005D82EE push 0x01
    Push(c, 0x3F4CCCCDu);  // 005D82F0 push 0x3F4CCCCD
    Push(c, 0x3F000000u);  // 005D82F5 push 0x3F000000
    Push(c, 0xD493D0D7u);  // 005D82FA push 0xD493D0D7
    Push(c, c.eax);  // 005D82FF push eax
    CallAt(c, R32(0x922A30u), 0x005D8306);  // 005D8300 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 005D8306 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005D8309 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005D830D mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005D830F mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D831C);  // 005D8317 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D831C mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D8323 jz 0x005D832A
        c.ecx = c.eax + 0x4u;  // 005D8325 lea ecx, [eax+0x04]
        goto loc_005D832C;  // 005D8328 jmp 0x005D832C
    }
    c.ecx = 0u;  // 005D832A xor ecx, ecx
loc_005D832C:
    c.eax = 0xD493D0D7u;  // 005D832C mov eax, 0xD493D0D7
    Push(c, c.eax);  // 005D8331 push eax
    Push(c, c.ecx);  // 005D8332 push ecx
    c.ecx = R32(c.ecx);  // 005D8333 mov ecx, [ecx]
    c.eax = c.esp;  // 005D8335 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005D8337 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 005D833B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D8342);  // 005D833D call 0x0011E570
    Push(c, 0x0u);  // 005D8342 push 0x00
    Push(c, 0x4FFCD87u);  // 005D8344 push 0x4FFCD87
    Push(c, c.esi);  // 005D8349 push esi
    CallAt(c, R32(0x922A34u), 0x005D8350);  // 005D834A call [0x00922A34]
    c.eax = R32(0x921EBCu);  // 005D8350 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005D8355 add esp, 0x14
    if (c.eax != 0) {  // 005D835A jz 0x005D8361
        c.ecx = c.eax + 0x4u;  // 005D835C lea ecx, [eax+0x04]
        goto loc_005D8363;  // 005D835F jmp 0x005D8363
    }
    c.ecx = 0u;  // 005D8361 xor ecx, ecx
loc_005D8363:
    c.edx = R32(c.ecx);  // 005D8363 mov edx, [ecx]
    c.eax = 0x4FFCD87u;  // 005D8365 mov eax, 0x4FFCD87
    Push(c, c.eax);  // 005D836A push eax
    Push(c, c.ecx);  // 005D836B push ecx
    c.eax = c.esp;  // 005D836C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005D836E mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 005D8372 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005D8379);  // 005D8374 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005D8379 add esp, 0x04
    c.ecx = c.esp;  // 005D837C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005D837E mov [esp+0x08], esp
    Push(c, 0x80B920u);  // 005D8382 push 0x80B920
    CallAt(c, 0x0011EB50, 0x005D838C);  // 005D8387 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005D8391);  // 005D838C call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005D8391 add esp, 0x04
    Push(c, 0x80B910u);  // 005D8394 push 0x80B910
    c.ecx = c.esp + 0xCu;  // 005D8399 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005D839D mov esi, eax
    CallAt(c, 0x0011EB50, 0x005D83A4);  // 005D839F call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005D83A4 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005D83A9 mov eax, [eax+0x8B8]
    Push(c, c.esi);  // 005D83AF push esi
    c.ecx = c.esp + 0xCu;  // 005D83B0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005D83B4 push ecx
    Push(c, c.eax);  // 005D83B5 push eax
    W32(c.esp + 0x20u, 0x1u);  // 005D83B6 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922548u), 0x005D83C4);  // 005D83BE call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005D83C4 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 005D83C7 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005D83CB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D83D8);  // 005D83D3 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D83D8 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D83DF jz 0x005D83E6
        c.eax = c.eax + 0x4u;  // 005D83E1 add eax, 0x04
        goto loc_005D83E8;  // 005D83E4 jmp 0x005D83E8
    }
    c.eax = 0u;  // 005D83E6 xor eax, eax
loc_005D83E8:
    c.edx = R32(c.eax);  // 005D83E8 mov edx, [eax]
    Push(c, c.ecx);  // 005D83EA push ecx
    c.ecx = c.esp;  // 005D83EB mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005D83ED mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 005D83F1 mov [ecx], edx
    CallAt(c, 0x005CB7C0, 0x005D83F8);  // 005D83F3 call 0x005CB7C0
    c.ecx = R32(c.esp + 0x10u);  // 005D83F8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 005D83FC add esp, 0x04
    W32(c.fs_base, c.ecx);  // 005D83FF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D8406 pop esi
    c.esp = c.esp + 0x14u;  // 005D8407 add esp, 0x14
    return Ret(c);  // 005D840A ret
}

// BroLvl_gela_WaitFrames_5DA160 (005DA160): the texts clear_squad_array; calls Scr_WaitFrames, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize; the script interface's 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_WaitFrames_5DA160(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DA160 push 0xFFFFFFFF
    Push(c, 0x350E17u);  // 005DA162 push 0x350E17
    c.eax = R32(c.fs_base);  // 005DA167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DA16D push eax
    W32(c.fs_base, c.esp);  // 005DA16E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005DA175 push ecx
    Push(c, c.esi);  // 005DA176 push esi
    Push(c, 0x0u);  // 005DA177 push 0x00
    CallAt(c, 0x0011E540, 0x005DA17E);  // 005DA179 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005DA17E add esp, 0x04
    Push(c, 0x80A2ECu);  // 005DA181 push 0x80A2EC
    c.ecx = c.esp + 0x8u;  // 005DA186 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005DA18F);  // 005DA18A call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005DA18F mov ecx, [0x00921EBC]
    Push(c, 0x0u);  // 005DA195 push 0x00
    c.ecx = c.ecx + 0x8ACu;  // 005DA197 add ecx, 0x8AC
    Push(c, c.ecx);  // 005DA19D push ecx
    c.eax = 0x2D36ED4Eu;  // 005DA19E mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DA1A3 push eax
    c.edx = c.esp + 0x10u;  // 005DA1A4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005DA1A8 push edx
    W32(c.esp + 0x20u, 0x0u);  // 005DA1A9 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011F5D0, 0x005DA1B6);  // 005DA1B1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DA1B6 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005DA1B9 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005DA1BD mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DA1CA);  // 005DA1C5 call 0x0011D640
    Push(c, 0x0u);  // 005DA1CA push 0x00
    CallAt(c, 0x0011E540, 0x005DA1D1);  // 005DA1CC call 0x0011E540
    c.esi = R32(0x921EBCu);  // 005DA1D1 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005DA1D7 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005DA1DD add esi, 0x8AC
    c.esp = c.esp + 0x4u;  // 005DA1E3 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 005DA1E8 jnbe 0x005DA1F5
        Push(c, 0x4u);  // 005DA1EA push 0x04
        Push(c, 0x1u);  // 005DA1EC push 0x01
        c.ecx = c.esi;  // 005DA1EE mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DA1F5);  // 005DA1F0 call 0x00015A90
    }
    c.eax = R32(0x921EBCu);  // 005DA1F5 mov eax, [0x00921EBC]
    c.esi = R32(c.esi);  // 005DA1FA mov esi, [esi]
    c.ecx = R32(c.eax + 0x864u);  // 005DA1FC mov ecx, [eax+0x864]
    W32(c.esi, c.ecx);  // 005DA202 mov [esi], ecx
    c.esi = R32(0x921EBCu);  // 005DA204 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005DA20A mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005DA210 add esi, 0x8AC
    if (c.eax <= 0x1u) {  // 005DA219 jnbe 0x005DA226
        Push(c, 0x5u);  // 005DA21B push 0x05
        Push(c, 0x2u);  // 005DA21D push 0x02
        c.ecx = c.esi;  // 005DA21F mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DA226);  // 005DA221 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005DA226 mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005DA228 mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x848u);  // 005DA22E mov ecx, [edx+0x848]
    c.eax = c.eax + 0x4u;  // 005DA234 add eax, 0x04
    W32(c.eax, c.ecx);  // 005DA237 mov [eax], ecx
    c.esi = R32(0x921EBCu);  // 005DA239 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005DA23F mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005DA245 add esi, 0x8AC
    if (c.eax <= 0x2u) {  // 005DA24E jnbe 0x005DA25B
        Push(c, 0x6u);  // 005DA250 push 0x06
        Push(c, 0x3u);  // 005DA252 push 0x03
        c.ecx = c.esi;  // 005DA254 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DA25B);  // 005DA256 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005DA25B mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005DA25D mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x840u);  // 005DA263 mov ecx, [edx+0x840]
    c.eax = c.eax + 0x8u;  // 005DA269 add eax, 0x08
    W32(c.eax, c.ecx);  // 005DA26C mov [eax], ecx
    c.eax = R32(0x921EBCu);  // 005DA26E mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005DA275 jz 0x005DA27C
        c.eax = c.eax + 0x4u;  // 005DA277 add eax, 0x04
        goto loc_005DA27E;  // 005DA27A jmp 0x005DA27E
    }
    c.eax = 0u;  // 005DA27C xor eax, eax
loc_005DA27E:
    c.esi = R32(c.eax);  // 005DA27E mov esi, [eax]
    Push(c, 0xCu);  // 005DA280 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DA288);  // 005DA282 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DA288 add esp, 0x04
    if (c.eax != 0) {  // 005DA28D jz 0x005DA2A1
        W32(c.eax, 0x7F5BA0u);  // 005DA28F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D9FA0u);  // 005DA295 mov dword ptr [eax+0x04], 0x5D9FA0
        W32(c.eax + 0x8u, c.esi);  // 005DA29C mov [eax+0x08], esi
        goto loc_005DA2A3;  // 005DA29F jmp 0x005DA2A3
    }
    c.eax = 0u;  // 005DA2A1 xor eax, eax
loc_005DA2A3:
    Push(c, 0x0u);  // 005DA2A3 push 0x00
    Push(c, c.eax);  // 005DA2A5 push eax
    Push(c, c.esi);  // 005DA2A6 push esi
    Push(c, 0x0u);  // 005DA2A7 push 0x00
    Push(c, 0x0u);  // 005DA2A9 push 0x00
    Push(c, 0x0u);  // 005DA2AB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DA2B3);  // 005DA2AD call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 005DA2B3 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 005DA2B7 add esp, 0x18
    c.esi = Pop(c);  // 005DA2BA pop esi
    W32(c.fs_base, c.ecx);  // 005DA2BB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005DA2C2 add esp, 0x10
    return Ret(c);  // 005DA2C5 ret
}

// BroLvl_gela_Event3PillboxC_2_RunOn_5E4E00 (005E4E00): the texts trig_evnt03_pillboxC, SQD_HAW_TAC_09_MaintainYo, nod_event03_pillboxC_cover, nod_door_event03_5, door_event03_5; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, BroLvl_gela_KickDoor; the script interface's 0x92220C, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_Event3PillboxC_2_RunOn_5E4E00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005E4E00 push 0xFFFFFFFF
    Push(c, 0x35175Cu);  // 005E4E02 push 0x35175C
    c.eax = R32(c.fs_base);  // 005E4E07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E4E0D push eax
    W32(c.fs_base, c.esp);  // 005E4E0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005E4E15 sub esp, 0x18
    Push(c, c.esi);  // 005E4E18 push esi
    Push(c, c.ecx);  // 005E4E19 push ecx
    c.ecx = c.esp;  // 005E4E1A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005E4E1C mov [esp+0x08], esp
    Push(c, 0x80C98Cu);  // 005E4E20 push 0x80C98C
    CallAt(c, 0x0011EB50, 0x005E4E2A);  // 005E4E25 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005E4E2F);  // 005E4E2A call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005E4E2F add esp, 0x04
    Push(c, 0x80C970u);  // 005E4E32 push 0x80C970
    c.ecx = c.esp + 0x8u;  // 005E4E37 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005E4E40);  // 005E4E3B call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005E4E40 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005E4E45 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005E4E4B push 0x00
    Push(c, 0x9BCFE79Fu);  // 005E4E4D push 0x9BCFE79F
    c.ecx = c.esp + 0xCu;  // 005E4E52 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005E4E56 push ecx
    Push(c, c.eax);  // 005E4E57 push eax
    W32(c.esp + 0x34u, 0x0u);  // 005E4E58 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x92220Cu), 0x005E4E66);  // 005E4E60 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005E4E66 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005E4E69 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005E4E6C lea ecx, [esp+0x04]
    W32(c.esp + 0x24u, c.esi);  // 005E4E70 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x005E4E79);  // 005E4E74 call 0x0011D640
    c.eax = 0u;  // 005E4E79 xor eax, eax
    Push(c, c.eax);  // 005E4E7B push eax
    Push(c, c.ecx);  // 005E4E7C push ecx
    c.ecx = c.esp;  // 005E4E7D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005E4E7F mov [esp+0x0C], esp
    Push(c, 0x80C954u);  // 005E4E83 push 0x80C954
    CallAt(c, 0x0011EB50, 0x005E4E8D);  // 005E4E88 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E4E8D xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 005E4E90 movss xmm1, dword ptr [0x0083EFCC]
    Push(c, c.ecx);  // 005E4E98 push ecx
    c.eax = c.esp;  // 005E4E99 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E4E9B mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 005E4E9F sub esp, 0x0C
    W8(c.eax, uint8_t(0x0u));  // 005E4EA2 mov byte ptr [eax], 0x00
    c.edx = c.esp;  // 005E4EA5 mov edx, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E4EA7 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 005E4EAD mov eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 005E4EB1 movss [esp+0x2C], xmm1
    c.ecx = R32(c.esp + 0x2Cu);  // 005E4EB7 mov ecx, [esp+0x2C]
    W32(c.edx, c.eax);  // 005E4EBB mov [edx], eax
    Push(c, c.ecx);  // 005E4EBD push ecx
    W32(c.edx + 0x4u, c.ecx);  // 005E4EBE mov [edx+0x04], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005E4EC1 movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 005E4EC7 mov eax, [esp+0x34]
    c.ecx = c.esp;  // 005E4ECB mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005E4ECD mov [esp+0x24], esp
    Push(c, 0x80C940u);  // 005E4ED1 push 0x80C940
    W32(c.esp + 0x44u, 0x1u);  // 005E4ED6 mov dword ptr [esp+0x44], 0x01
    W32(c.edx + 0x8u, c.eax);  // 005E4EDE mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x005E4EE6);  // 005E4EE1 call 0x0011EB50
    Push(c, c.ecx);  // 005E4EE6 push ecx
    c.ecx = c.esp;  // 005E4EE7 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005E4EE9 mov [esp+0x2C], esp
    Push(c, 0x80BD38u);  // 005E4EED push 0x80BD38
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 005E4EF2 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x005E4EFC);  // 005E4EF7 call 0x0011EB50
    Push(c, c.ecx);  // 005E4EFC push ecx
    c.ecx = R32(0x921EBCu);  // 005E4EFD mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005E4F03 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005E4F09 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005E4F0B mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 005E4F0F mov [eax], edx
    W32(c.esp + 0x48u, c.esi);  // 005E4F11 mov [esp+0x48], esi
    CallAt(c, 0x005D5F20, 0x005E4F1A);  // 005E4F15 call 0x005D5F20
    c.eax = R32(0x921EBCu);  // 005E4F1A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x24u;  // 005E4F1F add esp, 0x24
    if (c.eax != 0) {  // 005E4F24 jz 0x005E4F2B
        c.eax = c.eax + 0x4u;  // 005E4F26 add eax, 0x04
        goto loc_005E4F2D;  // 005E4F29 jmp 0x005E4F2D
    }
    c.eax = 0u;  // 005E4F2B xor eax, eax
loc_005E4F2D:
    c.esi = R32(c.eax);  // 005E4F2D mov esi, [eax]
    Push(c, 0xCu);  // 005E4F2F push 0x0C
    CallAt(c, R32(0x922928u), 0x005E4F37);  // 005E4F31 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E4F37 add esp, 0x04
    if (c.eax != 0) {  // 005E4F3C jz 0x005E4F50
        W32(c.eax, 0x7F5BA0u);  // 005E4F3E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DFE30u);  // 005E4F44 mov dword ptr [eax+0x04], 0x5DFE30
        W32(c.eax + 0x8u, c.esi);  // 005E4F4B mov [eax+0x08], esi
        goto loc_005E4F52;  // 005E4F4E jmp 0x005E4F52
    }
    c.eax = 0u;  // 005E4F50 xor eax, eax
loc_005E4F52:
    Push(c, 0x0u);  // 005E4F52 push 0x00
    Push(c, c.eax);  // 005E4F54 push eax
    Push(c, c.esi);  // 005E4F55 push esi
    Push(c, 0x0u);  // 005E4F56 push 0x00
    Push(c, 0x0u);  // 005E4F58 push 0x00
    Push(c, 0x0u);  // 005E4F5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E4F62);  // 005E4F5C call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 005E4F62 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005E4F66 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 005E4F69 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005E4F70 pop esi
    c.esp = c.esp + 0x24u;  // 005E4F71 add esp, 0x24
    return Ret(c);  // 005E4F74 ret
}

// BroLvl_gela_Event3TrenchDPosCheck_RunOnLoop_5EBC27 (005EBC27): a piece of BroLvl_gela_Event3TrenchDPosCheck (+0xC7); the texts gela_zone05, gela_zone06, gela_zone03; calls DynArray_Resize, ScriptString_FromText, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump; the script interface's 0x9223A0, 0x922928, 0x92216C; a loop
void BroLvl_gela_Event3TrenchDPosCheck_RunOnLoop_5EBC27(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005EBC27 lea esp, [esp]
    c.edi = c.edi;  // 005EBC2E mov edi, edi
loc_005EBC30:
    c.eax = R32(c.ecx + 0x8B4u);  // 005EBC30 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005EBC38 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005EBC3E jnb 0x005EBC47
        c.eax = R32(c.edi);  // 005EBC40 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005EBC42 lea eax, [eax+esi*4]
        goto loc_005EBC5B;  // 005EBC45 jmp 0x005EBC5B
    }
    c.eax = c.esi + 0x1u;  // 005EBC47 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005EBC4A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005EBC4D push ecx
    Push(c, c.eax);  // 005EBC4E push eax
    c.ecx = c.edi;  // 005EBC4F mov ecx, edi
    CallAt(c, 0x00015A90, 0x005EBC56);  // 005EBC51 call 0x00015A90
    c.edx = R32(c.edi);  // 005EBC56 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005EBC58 lea eax, [edx+esi*4]
loc_005EBC5B:
    c.eax = R32(c.eax);  // 005EBC5B mov eax, [eax]
    Push(c, 0x0u);  // 005EBC5D push 0x00
    Push(c, 0x1u);  // 005EBC5F push 0x01
    Push(c, 0x1u);  // 005EBC61 push 0x01
    Push(c, c.eax);  // 005EBC63 push eax
    CallAt(c, R32(0x9223A0u), 0x005EBC6A);  // 005EBC64 call [0x009223A0]
    c.ecx = R32(0x921EBCu);  // 005EBC6A mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005EBC70 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005EBC76 add esp, 0x10
    c.edx = 0u;  // 005EBC79 xor edx, edx
    c.esi = c.esi + 1u;  // 005EBC7B inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005EBC7E setl dl
    c.eax = c.edx;  // 005EBC81 mov eax, edx
    if (c.eax != 0) goto loc_005EBC30;  // 005EBC85 jnz 0x005EBC30
    Push(c, c.ecx);  // 005EBC87 push ecx
    c.ecx = c.esp;  // 005EBC88 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005EBC8A mov [esp+0x0C], esp
    Push(c, 0x80BD9Cu);  // 005EBC8E push 0x80BD9C
    CallAt(c, 0x0011EB50, 0x005EBC98);  // 005EBC93 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005EBC9D);  // 005EBC98 call 0x005BD860
    c.ecx = c.esp;  // 005EBC9D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005EBC9F mov [esp+0x0C], esp
    Push(c, 0x80BCE0u);  // 005EBCA3 push 0x80BCE0
    CallAt(c, 0x0011EB50, 0x005EBCAD);  // 005EBCA8 call 0x0011EB50
    Push(c, c.ecx);  // 005EBCAD push ecx
    c.ecx = c.esp;  // 005EBCAE mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005EBCB0 mov [esp+0x14], esp
    Push(c, 0x80BDA8u);  // 005EBCB4 push 0x80BDA8
    W32(c.esp + 0x30u, 0x0u);  // 005EBCB9 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EB50, 0x005EBCC6);  // 005EBCC1 call 0x0011EB50
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005EBCC6 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x005BD8D0, 0x005EBCD3);  // 005EBCCE call 0x005BD8D0
    c.eax = R32(0x921EBCu);  // 005EBCD3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EBCD8 add esp, 0x08
    if (c.eax != 0) {  // 005EBCDD jz 0x005EBCE4
        c.eax = c.eax + 0x4u;  // 005EBCDF add eax, 0x04
        goto loc_005EBCE6;  // 005EBCE2 jmp 0x005EBCE6
    }
    c.eax = 0u;  // 005EBCE4 xor eax, eax
loc_005EBCE6:
    c.esi = R32(c.eax);  // 005EBCE6 mov esi, [eax]
    Push(c, 0xCu);  // 005EBCE8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EBCF0);  // 005EBCEA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EBCF0 add esp, 0x04
    if (c.eax != 0) {  // 005EBCF5 jz 0x005EBD09
        W32(c.eax, 0x7F5BA0u);  // 005EBCF7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EA7D0u);  // 005EBCFD mov dword ptr [eax+0x04], 0x5EA7D0
        W32(c.eax + 0x8u, c.esi);  // 005EBD04 mov [eax+0x08], esi
        goto loc_005EBD0B;  // 005EBD07 jmp 0x005EBD0B
    }
    c.eax = 0u;  // 005EBD09 xor eax, eax
loc_005EBD0B:
    Push(c, 0x0u);  // 005EBD0B push 0x00
    Push(c, c.eax);  // 005EBD0D push eax
    Push(c, c.esi);  // 005EBD0E push esi
    Push(c, 0x0u);  // 005EBD0F push 0x00
    Push(c, 0x0u);  // 005EBD11 push 0x00
    Push(c, 0x0u);  // 005EBD13 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EBD1B);  // 005EBD15 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005EBD1B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005EBD20 add esp, 0x18
    if (c.eax != 0) {  // 005EBD25 jz 0x005EBD2C
        c.eax = c.eax + 0x4u;  // 005EBD27 add eax, 0x04
        goto loc_005EBD2E;  // 005EBD2A jmp 0x005EBD2E
    }
    c.eax = 0u;  // 005EBD2C xor eax, eax
loc_005EBD2E:
    c.esi = R32(c.eax);  // 005EBD2E mov esi, [eax]
    Push(c, 0xCu);  // 005EBD30 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EBD38);  // 005EBD32 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EBD38 add esp, 0x04
    if (c.eax != 0) {  // 005EBD3D jz 0x005EBD51
        W32(c.eax, 0x7F5BA0u);  // 005EBD3F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E0120u);  // 005EBD45 mov dword ptr [eax+0x04], 0x5E0120
        W32(c.eax + 0x8u, c.esi);  // 005EBD4C mov [eax+0x08], esi
        goto loc_005EBD53;  // 005EBD4F jmp 0x005EBD53
    }
    c.eax = 0u;  // 005EBD51 xor eax, eax
loc_005EBD53:
    Push(c, 0x0u);  // 005EBD53 push 0x00
    Push(c, c.eax);  // 005EBD55 push eax
    Push(c, c.esi);  // 005EBD56 push esi
    Push(c, 0x0u);  // 005EBD57 push 0x00
    Push(c, 0x0u);  // 005EBD59 push 0x00
    Push(c, 0x0u);  // 005EBD5B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EBD63);  // 005EBD5D call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 005EBD63 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005EBD67 add esp, 0x18
    c.edi = Pop(c);  // 005EBD6A pop edi
    W32(c.fs_base, c.ecx);  // 005EBD6B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005EBD72 pop esi
    c.esp = c.esp + 0x20u;  // 005EBD73 add esp, 0x20
    return Ret(c);  // 005EBD76 ret
}

// BroLvl_gela_WaitTillLoop_5ED197 (005ED197): a piece of FUN_005ed140 (+0x57); the texts tag_gunner; calls ScriptString_FromText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill; the script interface's 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitTillLoop_5ED197(X86Context& c) {
    c.esp = c.esp;  // 005ED197 lea esp, [esp]
    c.edi = c.edi;  // 005ED19E mov edi, edi
loc_005ED1A0:
    Push(c, 0x7FA47Cu);  // 005ED1A0 push 0x7FA47C
    c.ecx = c.esp + 0x1Cu;  // 005ED1A5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005ED1AE);  // 005ED1A9 call 0x0011EB50
    Push(c, 0x7FA47Cu);  // 005ED1AE push 0x7FA47C
    c.ecx = c.esp + 0x18u;  // 005ED1B3 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, 0x0u);  // 005ED1B7 mov dword ptr [esp+0x78], 0x00
    CallAt(c, 0x0011EB50, 0x005ED1C4);  // 005ED1BF call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005ED1C4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005ED1C8 push ecx
    c.ecx = R32(0x921EBCu);  // 005ED1C9 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005ED1CF add ecx, 0x19C
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 005ED1D5 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x004641E0, 0x005ED1DF);  // 005ED1DA call 0x004641E0
    c.esi = c.eax;  // 005ED1DF mov esi, eax
    c.edx = c.esp + 0x20u;  // 005ED1E1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005ED1E5 push edx
    c.eax = c.esp + 0x14u;  // 005ED1E6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005ED1EA push eax
    c.ecx = c.esi;  // 005ED1EB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ED1F2);  // 005ED1ED call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005ED1F2 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005ED1F5 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005ED1FB jnz 0x005ED224
        c.ecx = c.esp + 0x28u;  // 005ED1FD lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 005ED201 push ecx
        c.edx = c.esp + 0x34u;  // 005ED202 lea edx, [esp+0x34]
        Push(c, c.edx);  // 005ED206 push edx
        c.ecx = c.esi;  // 005ED207 mov ecx, esi
        W32(c.esp + 0x30u, 0x7D7DA3DFu);  // 005ED209 mov dword ptr [esp+0x30], 0x7D7DA3DF
        W32(c.esp + 0x34u, 0x0u);  // 005ED211 mov dword ptr [esp+0x34], 0x00
        CallAt(c, 0x004608A0, 0x005ED21E);  // 005ED219 call 0x004608A0
        c.eax = R32(c.eax);  // 005ED21E mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 005ED220 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 005ED224 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED227 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 005ED22F lea eax, [esp+0x18]
    Push(c, c.eax);  // 005ED233 push eax
    c.ecx = c.esp + 0x3Cu;  // 005ED234 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005ED238 push ecx
    Push(c, c.ebx);  // 005ED239 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005ED23A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005ED240 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005ED246 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x005ED252);  // 005ED24C call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 005ED252 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 005ED256 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED25A movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 005ED262 mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 005ED266 mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 005ED26A lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 005ED26E mov [esp+0x60], eax
    Push(c, c.edx);  // 005ED272 push edx
    c.eax = c.esp + 0x54u;  // 005ED273 lea eax, [esp+0x54]
    Push(c, c.eax);  // 005ED277 push eax
    Push(c, c.ebx);  // 005ED278 push ebx
    W32(c.esp + 0x70u, c.ecx);  // 005ED279 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005ED27D movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005ED283 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005ED289 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x005ED295);  // 005ED28F call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 005ED295 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 005ED299 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005ED29D mov eax, [esp+0x64]
    Push(c, c.esi);  // 005ED2A1 push esi
    W32(c.esp + 0x78u, c.ecx);  // 005ED2A2 mov [esp+0x78], ecx
    c.ecx = c.esp + 0x6Cu;  // 005ED2A6 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005ED2AA push ecx
    W32(c.esp + 0x80u, c.edx);  // 005ED2AB mov [esp+0x80], edx
    c.edx = c.esp + 0x7Cu;  // 005ED2B2 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 005ED2B6 push edx
    Push(c, 0x54E3B2B6u);  // 005ED2B7 push 0x54E3B2B6
    Push(c, c.edi);  // 005ED2BC push edi
    W32(c.esp + 0x90u, c.eax);  // 005ED2BD mov [esp+0x90], eax
    CallAt(c, R32(0x9224C0u), 0x005ED2CA);  // 005ED2C4 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005ED2CA add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 005ED2CD lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 005ED2D1 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x005ED2DB);  // 005ED2D6 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005ED2DB lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005ED2DF mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ED2EC);  // 005ED2E7 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005ED2EC mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005ED2F1 push eax
    Push(c, c.ecx);  // 005ED2F2 push ecx
    c.eax = c.esp;  // 005ED2F3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005ED2F5 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 005ED2F9 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005ED300);  // 005ED2FB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005ED300 add esp, 0x08
    goto loc_005ED1A0;  // 005ED303 jmp 0x005ED1A0
}

// BroLvl_gela_WaitTill_5EEA60 (005EEA60): the texts tag_passenger2; calls ScriptString_FromText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill; the script interface's 0x922620, 0x92261C, 0x9224C0; an SEH frame
void BroLvl_gela_WaitTill_5EEA60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EEA60 push 0xFFFFFFFF
    Push(c, 0x352007u);  // 005EEA62 push 0x352007
    c.eax = R32(c.fs_base);  // 005EEA67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EEA6D push eax
    W32(c.fs_base, c.esp);  // 005EEA6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005EEA75 sub esp, 0x48
    Push(c, c.esi);  // 005EEA78 push esi
    Push(c, c.edi);  // 005EEA79 push edi
    Push(c, 0x7F5C08u);  // 005EEA7A push 0x7F5C08
    c.ecx = c.esp + 0x10u;  // 005EEA7F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EEA88);  // 005EEA83 call 0x0011EB50
    Push(c, 0x7F5C08u);  // 005EEA88 push 0x7F5C08
    c.ecx = c.esp + 0xCu;  // 005EEA8D lea ecx, [esp+0x0C]
    W32(c.esp + 0x5Cu, 0x0u);  // 005EEA91 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011EB50, 0x005EEA9E);  // 005EEA99 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EEA9E mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EEAA4 lea eax, [esp+0x10]
    c.edi = 0x2D70A8C2u;  // 005EEAA8 mov edi, 0x2D70A8C2
    Push(c, c.eax);  // 005EEAAD push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EEAAE add ecx, 0x19C
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 005EEAB4 mov byte ptr [esp+0x5C], 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 005EEAB9 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, 0x8620611Au);  // 005EEABD mov dword ptr [esp+0x14], 0x8620611A
    CallAt(c, 0x004641E0, 0x005EEACA);  // 005EEAC5 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 005EEACA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EEACE push ecx
    c.esi = c.eax;  // 005EEACF mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EEAD1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EEAD5 push edx
    c.ecx = c.esi;  // 005EEAD6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EEADD);  // 005EEAD8 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EEADD mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005EEAE0 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005EEAE6 jnz 0x005EEB07
        c.eax = c.esp + 0x18u;  // 005EEAE8 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005EEAEC push eax
        c.ecx = c.esp + 0x14u;  // 005EEAED lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005EEAF1 push ecx
        c.ecx = c.esi;  // 005EEAF2 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EEAF4 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 005EEAF8 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x005EEB05);  // 005EEB00 call 0x004608A0
        c.eax = R32(c.eax);  // 005EEB05 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 005EEB07 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EEB0A movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x60u);  // 005EEB12 mov edi, [esp+0x60]
    c.edx = c.esp + 0xCu;  // 005EEB16 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EEB1A push edx
    c.eax = c.esp + 0x24u;  // 005EEB1B lea eax, [esp+0x24]
    Push(c, c.eax);  // 005EEB1F push eax
    Push(c, c.edi);  // 005EEB20 push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EEB21 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005EEB27 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005EEB2D movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x005EEB39);  // 005EEB33 call [0x00922620]
    c.ecx = R32(c.esp + 0x2Cu);  // 005EEB39 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 005EEB3D mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EEB41 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x34u);  // 005EEB49 mov eax, [esp+0x34]
    W32(c.esp + 0x44u, c.ecx);  // 005EEB4D mov [esp+0x44], ecx
    c.ecx = c.esp + 0x14u;  // 005EEB51 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edx);  // 005EEB55 mov [esp+0x48], edx
    Push(c, c.ecx);  // 005EEB59 push ecx
    c.edx = c.esp + 0x3Cu;  // 005EEB5A lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005EEB5E push edx
    Push(c, c.edi);  // 005EEB5F push edi
    W32(c.esp + 0x58u, c.eax);  // 005EEB60 mov [esp+0x58], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EEB64 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005EEB6A movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005EEB70 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EEB7C);  // 005EEB76 call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 005EEB7C mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 005EEB80 mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x44u);  // 005EEB84 mov eax, [esp+0x44]
    W32(c.esp + 0x60u, c.ecx);  // 005EEB88 mov [esp+0x60], ecx
    Push(c, c.esi);  // 005EEB8C push esi
    W32(c.esp + 0x68u, c.edx);  // 005EEB8D mov [esp+0x68], edx
    c.ecx = c.esp + 0x54u;  // 005EEB91 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005EEB95 push ecx
    W32(c.esp + 0x64u, c.eax);  // 005EEB96 mov [esp+0x64], eax
    c.eax = R32(0x921EBCu);  // 005EEB9A mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005EEB9F mov eax, [eax+0x8B8]
    c.edx = c.esp + 0x64u;  // 005EEBA5 lea edx, [esp+0x64]
    Push(c, c.edx);  // 005EEBA9 push edx
    Push(c, 0x54E3B2B6u);  // 005EEBAA push 0x54E3B2B6
    Push(c, c.eax);  // 005EEBAF push eax
    CallAt(c, R32(0x9224C0u), 0x005EEBB6);  // 005EEBB0 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EEBB6 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 005EEBB9 lea ecx, [esp+0x08]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 005EEBBD mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x005EEBC7);  // 005EEBC2 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005EEBC7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005EEBCB mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EEBD8);  // 005EEBD3 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005EEBD8 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EEBDD push eax
    Push(c, c.ecx);  // 005EEBDE push ecx
    c.ecx = R32(0x921EBCu);  // 005EEBDF mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8B8u);  // 005EEBE5 mov edx, [ecx+0x8B8]
    c.eax = c.esp;  // 005EEBEB mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EEBED mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EEBF1 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005EEBF8);  // 005EEBF3 call 0x0011E570
    c.ecx = R32(c.esp + 0x58u);  // 005EEBF8 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 005EEBFC add esp, 0x08
    c.edi = Pop(c);  // 005EEBFF pop edi
    W32(c.fs_base, c.ecx);  // 005EEC00 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005EEC07 pop esi
    c.esp = c.esp + 0x54u;  // 005EEC08 add esp, 0x54
    return Ret(c);  // 005EEC0B ret
}

// BroLvl_gela_WaitTill_5EEDC0 (005EEDC0): the texts tag_passenger4; calls ScriptString_FromText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill; the script interface's 0x922620, 0x92261C, 0x9224C0; an SEH frame
void BroLvl_gela_WaitTill_5EEDC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EEDC0 push 0xFFFFFFFF
    Push(c, 0x35203Bu);  // 005EEDC2 push 0x35203B
    c.eax = R32(c.fs_base);  // 005EEDC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EEDCD push eax
    W32(c.fs_base, c.esp);  // 005EEDCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005EEDD5 sub esp, 0x48
    Push(c, c.esi);  // 005EEDD8 push esi
    Push(c, c.edi);  // 005EEDD9 push edi
    Push(c, 0x7F5BF8u);  // 005EEDDA push 0x7F5BF8
    c.ecx = c.esp + 0x10u;  // 005EEDDF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EEDE8);  // 005EEDE3 call 0x0011EB50
    Push(c, 0x7F5BF8u);  // 005EEDE8 push 0x7F5BF8
    c.ecx = c.esp + 0xCu;  // 005EEDED lea ecx, [esp+0x0C]
    W32(c.esp + 0x5Cu, 0x0u);  // 005EEDF1 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011EB50, 0x005EEDFE);  // 005EEDF9 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EEDFE mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EEE04 lea eax, [esp+0x10]
    c.edi = 0x2D70AEC2u;  // 005EEE08 mov edi, 0x2D70AEC2
    Push(c, c.eax);  // 005EEE0D push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EEE0E add ecx, 0x19C
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 005EEE14 mov byte ptr [esp+0x5C], 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 005EEE19 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, 0x8620611Cu);  // 005EEE1D mov dword ptr [esp+0x14], 0x8620611C
    CallAt(c, 0x004641E0, 0x005EEE2A);  // 005EEE25 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 005EEE2A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EEE2E push ecx
    c.esi = c.eax;  // 005EEE2F mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EEE31 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EEE35 push edx
    c.ecx = c.esi;  // 005EEE36 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EEE3D);  // 005EEE38 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EEE3D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005EEE40 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005EEE46 jnz 0x005EEE67
        c.eax = c.esp + 0x18u;  // 005EEE48 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005EEE4C push eax
        c.ecx = c.esp + 0x14u;  // 005EEE4D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005EEE51 push ecx
        c.ecx = c.esi;  // 005EEE52 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EEE54 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 005EEE58 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x005EEE65);  // 005EEE60 call 0x004608A0
        c.eax = R32(c.eax);  // 005EEE65 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 005EEE67 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EEE6A movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x60u);  // 005EEE72 mov edi, [esp+0x60]
    c.edx = c.esp + 0xCu;  // 005EEE76 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EEE7A push edx
    c.eax = c.esp + 0x24u;  // 005EEE7B lea eax, [esp+0x24]
    Push(c, c.eax);  // 005EEE7F push eax
    Push(c, c.edi);  // 005EEE80 push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EEE81 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005EEE87 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005EEE8D movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x005EEE99);  // 005EEE93 call [0x00922620]
    c.ecx = R32(c.esp + 0x2Cu);  // 005EEE99 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 005EEE9D mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EEEA1 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x34u);  // 005EEEA9 mov eax, [esp+0x34]
    W32(c.esp + 0x44u, c.ecx);  // 005EEEAD mov [esp+0x44], ecx
    c.ecx = c.esp + 0x14u;  // 005EEEB1 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edx);  // 005EEEB5 mov [esp+0x48], edx
    Push(c, c.ecx);  // 005EEEB9 push ecx
    c.edx = c.esp + 0x3Cu;  // 005EEEBA lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005EEEBE push edx
    Push(c, c.edi);  // 005EEEBF push edi
    W32(c.esp + 0x58u, c.eax);  // 005EEEC0 mov [esp+0x58], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EEEC4 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005EEECA movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005EEED0 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EEEDC);  // 005EEED6 call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 005EEEDC mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 005EEEE0 mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x44u);  // 005EEEE4 mov eax, [esp+0x44]
    W32(c.esp + 0x60u, c.ecx);  // 005EEEE8 mov [esp+0x60], ecx
    Push(c, c.esi);  // 005EEEEC push esi
    W32(c.esp + 0x68u, c.edx);  // 005EEEED mov [esp+0x68], edx
    c.ecx = c.esp + 0x54u;  // 005EEEF1 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005EEEF5 push ecx
    W32(c.esp + 0x64u, c.eax);  // 005EEEF6 mov [esp+0x64], eax
    c.eax = R32(0x921EBCu);  // 005EEEFA mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005EEEFF mov eax, [eax+0x840]
    c.edx = c.esp + 0x64u;  // 005EEF05 lea edx, [esp+0x64]
    Push(c, c.edx);  // 005EEF09 push edx
    Push(c, 0x54E3B2B6u);  // 005EEF0A push 0x54E3B2B6
    Push(c, c.eax);  // 005EEF0F push eax
    CallAt(c, R32(0x9224C0u), 0x005EEF16);  // 005EEF10 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EEF16 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 005EEF19 lea ecx, [esp+0x08]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 005EEF1D mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x005EEF27);  // 005EEF22 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005EEF27 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005EEF2B mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EEF38);  // 005EEF33 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005EEF38 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EEF3D push eax
    Push(c, c.ecx);  // 005EEF3E push ecx
    c.ecx = R32(0x921EBCu);  // 005EEF3F mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x840u);  // 005EEF45 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 005EEF4B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EEF4D mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EEF51 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005EEF58);  // 005EEF53 call 0x0011E570
    c.ecx = R32(c.esp + 0x58u);  // 005EEF58 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 005EEF5C add esp, 0x08
    c.edi = Pop(c);  // 005EEF5F pop edi
    W32(c.fs_base, c.ecx);  // 005EEF60 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005EEF67 pop esi
    c.esp = c.esp + 0x54u;  // 005EEF68 add esp, 0x54
    return Ret(c);  // 005EEF6B ret
}

// BroLvl_gela_Wait_5F6570 (005F6570): a piece of FUN_005f6430 (+0x140); calls Scr_Wait, Scr_WaitFrames, Scr_WaitTill, Scr_AddThreadImport; the script interface's 0x9221A4
void BroLvl_gela_Wait_5F6570(X86Context& c) {
    Push(c, 0x40A00000u);  // 005F6570 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005F657A);  // 005F6575 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F657A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F657F add esp, 0x04
    if (c.eax != 0) {  // 005F6584 jz 0x005F658B
        c.eax = c.eax + 0x4u;  // 005F6586 add eax, 0x04
        goto loc_005F658D;  // 005F6589 jmp 0x005F658D
    }
    c.eax = 0u;  // 005F658B xor eax, eax
loc_005F658D:
    c.eax = R32(c.eax);  // 005F658D mov eax, [eax]
    Push(c, 0x1DA5DB7Cu);  // 005F658F push 0x1DA5DB7C
    Push(c, c.eax);  // 005F6594 push eax
    CallAt(c, R32(0x9221A4u), 0x005F659B);  // 005F6595 call [0x009221A4]
    Push(c, 0x1u);  // 005F659B push 0x01
    CallAt(c, 0x0011E540, 0x005F65A2);  // 005F659D call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005F65A2 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005F65A7 add esp, 0x0C
    if (c.eax != 0) {  // 005F65AC jz 0x005F65B3
        c.ecx = c.eax + 0x4u;  // 005F65AE lea ecx, [eax+0x04]
        goto loc_005F65B5;  // 005F65B1 jmp 0x005F65B5
    }
    c.ecx = 0u;  // 005F65B3 xor ecx, ecx
loc_005F65B5:
    c.eax = 0x22E40067u;  // 005F65B5 mov eax, 0x22E40067
    Push(c, c.eax);  // 005F65BA push eax
    Push(c, c.ecx);  // 005F65BB push ecx
    c.ecx = R32(c.ecx);  // 005F65BC mov ecx, [ecx]
    c.eax = c.esp;  // 005F65BE mov eax, esp
    W32(c.eax, c.ecx);  // 005F65C0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005F65C7);  // 005F65C2 call 0x0011E570
    Push(c, 0x40400000u);  // 005F65C7 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005F65D1);  // 005F65CC call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F65D1 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005F65D6 add esp, 0x0C
    if (c.eax != 0) {  // 005F65DB jz 0x005F65E2
        c.ecx = c.eax + 0x4u;  // 005F65DD lea ecx, [eax+0x04]
        goto loc_005F65E4;  // 005F65E0 jmp 0x005F65E4
    }
    c.ecx = 0u;  // 005F65E2 xor ecx, ecx
loc_005F65E4:
    c.edx = R32(c.ecx);  // 005F65E4 mov edx, [ecx]
    Push(c, c.ecx);  // 005F65E6 push ecx
    c.eax = c.esp;  // 005F65E7 mov eax, esp
    Push(c, 0x5F5D70u);  // 005F65E9 push 0x5F5D70
    Push(c, 0x0u);  // 005F65EE push 0x00
    Push(c, 0x0u);  // 005F65F0 push 0x00
    Push(c, 0x0u);  // 005F65F2 push 0x00
    Push(c, 0x0u);  // 005F65F4 push 0x00
    W32(c.eax, c.edx);  // 005F65F6 mov [eax], edx
    CallAt(c, 0x0011A910, 0x005F65FD);  // 005F65F8 call 0x0011A910
    c.eax = R32(0x921EBCu);  // 005F65FD mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F6602 add esp, 0x18
    if (c.eax != 0) {  // 005F6607 jz 0x005F660E
        c.ecx = c.eax + 0x4u;  // 005F6609 lea ecx, [eax+0x04]
        goto loc_005F6610;  // 005F660C jmp 0x005F6610
    }
    c.ecx = 0u;  // 005F660E xor ecx, ecx
loc_005F6610:
    c.eax = 0x24E40067u;  // 005F6610 mov eax, 0x24E40067
    Push(c, c.eax);  // 005F6615 push eax
    Push(c, c.ecx);  // 005F6616 push ecx
    c.ecx = R32(c.ecx);  // 005F6617 mov ecx, [ecx]
    c.eax = c.esp;  // 005F6619 mov eax, esp
    W32(c.eax, c.ecx);  // 005F661B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005F6622);  // 005F661D call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005F6622 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005F6627 add esp, 0x08
    if (c.eax != 0) {  // 005F662C jz 0x005F6633
        c.ecx = c.eax + 0x4u;  // 005F662E lea ecx, [eax+0x04]
        goto loc_005F6635;  // 005F6631 jmp 0x005F6635
    }
    c.ecx = 0u;  // 005F6633 xor ecx, ecx
loc_005F6635:
    c.edx = R32(c.ecx);  // 005F6635 mov edx, [ecx]
    Push(c, c.ecx);  // 005F6637 push ecx
    c.eax = c.esp;  // 005F6638 mov eax, esp
    Push(c, 0x5B8D50u);  // 005F663A push 0x5B8D50
    Push(c, 0x0u);  // 005F663F push 0x00
    Push(c, 0x0u);  // 005F6641 push 0x00
    Push(c, 0x0u);  // 005F6643 push 0x00
    Push(c, 0x0u);  // 005F6645 push 0x00
    W32(c.eax, c.edx);  // 005F6647 mov [eax], edx
    CallAt(c, 0x0011A910, 0x005F664E);  // 005F6649 call 0x0011A910
    Push(c, 0x41200000u);  // 005F664E push 0x41200000
    CallAt(c, 0x0011E4F0, 0x005F6658);  // 005F6653 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F6658 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005F665D add esp, 0x1C
    if (c.eax != 0) {  // 005F6662 jz 0x005F6669
        c.eax = c.eax + 0x4u;  // 005F6664 add eax, 0x04
        goto loc_005F666B;  // 005F6667 jmp 0x005F666B
    }
    c.eax = 0u;  // 005F6669 xor eax, eax
loc_005F666B:
    c.eax = R32(c.eax);  // 005F666B mov eax, [eax]
    Push(c, 0x1DA5DB7Eu);  // 005F666D push 0x1DA5DB7E
    Push(c, c.eax);  // 005F6672 push eax
    CallAt(c, R32(0x9221A4u), 0x005F6679);  // 005F6673 call [0x009221A4]
    Push(c, 0x1u);  // 005F6679 push 0x01
    CallAt(c, 0x0011E540, 0x005F6680);  // 005F667B call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005F6680 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005F6685 add esp, 0x0C
    if (c.eax != 0) {  // 005F668A jz 0x005F6691
        c.eax = c.eax + 0x4u;  // 005F668C add eax, 0x04
        goto loc_005F6693;  // 005F668F jmp 0x005F6693
    }
    c.eax = 0u;  // 005F6691 xor eax, eax
loc_005F6693:
    c.eax = R32(c.eax);  // 005F6693 mov eax, [eax]
    c.ecx = 0x26E40067u;  // 005F6695 mov ecx, 0x26E40067
    Push(c, c.ecx);  // 005F669A push ecx
    Push(c, c.ecx);  // 005F669B push ecx
    c.ecx = c.esp;  // 005F669C mov ecx, esp
    W32(c.ecx, c.eax);  // 005F669E mov [ecx], eax
    CallAt(c, 0x0011E570, 0x005F66A5);  // 005F66A0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F66A5 add esp, 0x08
    return Ret(c);  // 005F66A8 ret
}

// BroLvl_gela_Event1DukwUnload_WaitTill_5FFE40 (005FFE40): the texts gela_zone01, entDukw_evnt01_A; calls Scr_WaitTill, ScriptString_FromText, BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0, Scr_StartThread_ent_GELA_6, ScriptString_Release, BroLvl_gela_CheckpointIntroEnd, BroLvl_gela_DukwUnload; the script interface's 0x9227D0, 0x9221C4, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_Event1DukwUnload_WaitTill_5FFE40(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005FFE40 push 0xFFFFFFFF
    Push(c, 0x352D15u);  // 005FFE42 push 0x352D15
    c.eax = R32(c.fs_base);  // 005FFE47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005FFE4D push eax
    W32(c.fs_base, c.esp);  // 005FFE4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005FFE55 push ecx
    c.eax = R32(0x921EBCu);  // 005FFE56 mov eax, [0x00921EBC]
    ua = c.eax;
    Push(c, c.esi);  // 005FFE5D push esi
    Push(c, c.edi);  // 005FFE5E push edi
    if (ua != 0) {  // 005FFE5F jz 0x005FFE66
        c.ecx = c.eax + 0x4u;  // 005FFE61 lea ecx, [eax+0x04]
        goto loc_005FFE68;  // 005FFE64 jmp 0x005FFE68
    }
    c.ecx = 0u;  // 005FFE66 xor ecx, ecx
loc_005FFE68:
    c.eax = 0x2EC03440u;  // 005FFE68 mov eax, 0x2EC03440
    Push(c, c.eax);  // 005FFE6D push eax
    Push(c, c.ecx);  // 005FFE6E push ecx
    c.ecx = R32(c.ecx);  // 005FFE6F mov ecx, [ecx]
    c.eax = c.esp;  // 005FFE71 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005FFE73 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005FFE77 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005FFE7E);  // 005FFE79 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005FFE7E add esp, 0x04
    c.ecx = c.esp;  // 005FFE81 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005FFE83 mov [esp+0x0C], esp
    Push(c, 0x80BBA0u);  // 005FFE87 push 0x80BBA0
    CallAt(c, 0x0011EB50, 0x005FFE91);  // 005FFE8C call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005FFE96);  // 005FFE91 call 0x005BD7B0
    c.edx = R32(0x921EBCu);  // 005FFE96 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005FFE9C mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 005FFEA2 push eax
    CallAt(c, R32(0x9227D0u), 0x005FFEA9);  // 005FFEA3 call [0x009227D0]
    c.esp = c.esp + 0x8u;  // 005FFEA9 add esp, 0x08
    CallAt(c, 0x005FD940, 0x005FFEB1);  // 005FFEAC call 0x005FD940
    Push(c, 0x80A5F4u);  // 005FFEB1 push 0x80A5F4
    c.ecx = c.esp + 0xCu;  // 005FFEB6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005FFEBF);  // 005FFEBA call 0x0011EB50
    Push(c, 0x0u);  // 005FFEBF push 0x00
    Push(c, 0x0u);  // 005FFEC1 push 0x00
    Push(c, 0x0u);  // 005FFEC3 push 0x00
    c.eax = c.esp + 0x14u;  // 005FFEC5 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005FFEC9 push 0xD786B4C
    Push(c, c.eax);  // 005FFECE push eax
    W32(c.esp + 0x28u, 0x0u);  // 005FFECF mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x005FFEDD);  // 005FFED7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005FFEDD add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005FFEE0 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005FFEE4 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005FFEE6 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005FFEF3);  // 005FFEEE call 0x0011D640
    Push(c, c.ecx);  // 005FFEF3 push ecx
    c.eax = c.esp;  // 005FFEF4 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005FFEF6 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005FFEFA mov [eax], esi
    CallAt(c, 0x005DE860, 0x005FFF01);  // 005FFEFC call 0x005DE860
    c.eax = R32(0x921EBCu);  // 005FFF01 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FFF06 add esp, 0x04
    if (c.eax != 0) {  // 005FFF0B jz 0x005FFF12
        c.eax = c.eax + 0x4u;  // 005FFF0D add eax, 0x04
        goto loc_005FFF14;  // 005FFF10 jmp 0x005FFF14
    }
    c.eax = 0u;  // 005FFF12 xor eax, eax
loc_005FFF14:
    c.edi = R32(c.eax);  // 005FFF14 mov edi, [eax]
    Push(c, 0xCu);  // 005FFF16 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FFF1E);  // 005FFF18 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FFF1E add esp, 0x04
    if (c.eax != 0) {  // 005FFF23 jz 0x005FFF37
        W32(c.eax, 0x7F5BA0u);  // 005FFF25 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C9560u);  // 005FFF2B mov dword ptr [eax+0x04], 0x5C9560
        W32(c.eax + 0x8u, c.edi);  // 005FFF32 mov [eax+0x08], edi
        goto loc_005FFF39;  // 005FFF35 jmp 0x005FFF39
    }
    c.eax = 0u;  // 005FFF37 xor eax, eax
loc_005FFF39:
    Push(c, 0x0u);  // 005FFF39 push 0x00
    Push(c, c.eax);  // 005FFF3B push eax
    Push(c, c.edi);  // 005FFF3C push edi
    Push(c, 0x0u);  // 005FFF3D push 0x00
    Push(c, 0x0u);  // 005FFF3F push 0x00
    Push(c, 0x0u);  // 005FFF41 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFF49);  // 005FFF43 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005FFF49 add esp, 0x14
    c.eax = c.esp;  // 005FFF4C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005FFF4E mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005FFF52 mov [eax], esi
    CallAt(c, 0x005F2970, 0x005FFF59);  // 005FFF54 call 0x005F2970
    c.ecx = R32(c.esp + 0x10u);  // 005FFF59 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 005FFF5D add esp, 0x04
    c.edi = Pop(c);  // 005FFF60 pop edi
    W32(c.fs_base, c.ecx);  // 005FFF61 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005FFF68 pop esi
    c.esp = c.esp + 0x10u;  // 005FFF69 add esp, 0x10
    return Ret(c);  // 005FFF6C ret
}

// BroLvl_gela_DukwProp_WaitLoop_5D64E0 (005D64E0): the texts reached_end_node, movedone, gela_dukw_prop; calls Scr_EndOnString, Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTillArgs; the script interface's 0x922230, 0x9225F0, 0x922928, 0x92216C, 0x9225E4; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_gela_DukwProp_WaitLoop_5D63A0, 0x005D63A0, of GELA)
void BroLvl_gela_DukwProp_WaitLoop_5D64E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D64E0 push 0xFFFFFFFF
    Push(c, 0x350A93u);  // 005D64E2 push 0x350A93
    c.eax = R32(c.fs_base);  // 005D64E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D64ED push eax
    W32(c.fs_base, c.esp);  // 005D64EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005D64F5 push ecx
    Push(c, c.ebx);  // 005D64F6 push ebx
    Push(c, c.ebp);  // 005D64F7 push ebp
    Push(c, c.esi);  // 005D64F8 push esi
    c.esi = R32(c.esp + 0x20u);  // 005D64F9 mov esi, [esp+0x20]
    Push(c, c.edi);  // 005D64FD push edi
    Push(c, 0x83ABFCu);  // 005D64FE push 0x83ABFC
    Push(c, c.ecx);  // 005D6503 push ecx
    c.eax = c.esp;  // 005D6504 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D6506 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005D650A mov [eax], esi
    CallAt(c, 0x0011D930, 0x005D6511);  // 005D650C call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005D6511 add esp, 0x08
    Push(c, 0x83AC7Cu);  // 005D6514 push 0x83AC7C
    Push(c, c.ecx);  // 005D6519 push ecx
    c.eax = c.esp;  // 005D651A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005D651C mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005D6520 mov [eax], esi
    CallAt(c, 0x0011D930, 0x005D6527);  // 005D6522 call 0x0011D930
    Push(c, 0x3F800000u);  // 005D6527 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005D6532);  // 005D652C call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 005D6532 fstp [esp+0x08]
    c.esp = c.esp + 0x8u;  // 005D6536 add esp, 0x08
    CallAt(c, 0x0011E4F0, 0x005D653E);  // 005D6539 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D653E add esp, 0x04
    Push(c, 0x808B8Cu);  // 005D6541 push 0x808B8C
    c.ecx = c.esp + 0x28u;  // 005D6546 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005D654F);  // 005D654A call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 005D654F lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D6553 push eax
    Push(c, c.esi);  // 005D6554 push esi
    W32(c.esp + 0x24u, 0x0u);  // 005D6555 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9225F0u), 0x005D6563);  // 005D655D call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005D6563 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 005D6566 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005D656A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D6577);  // 005D6572 call 0x0011D640
    c.ebp = R32(0x8C9614u);  // 005D6577 mov ebp, [0x008C9614]
    Push(c, 0xCu);  // 005D657D push 0x0C
    CallAt(c, R32(0x922928u), 0x005D6585);  // 005D657F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6585 add esp, 0x04
    if (c.eax != 0) {  // 005D658A jz 0x005D659E
        W32(c.eax, 0x7F5BA0u);  // 005D658C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C8420u);  // 005D6592 mov dword ptr [eax+0x04], 0x5C8420
        W32(c.eax + 0x8u, c.esi);  // 005D6599 mov [eax+0x08], esi
        goto loc_005D65A0;  // 005D659C jmp 0x005D65A0
    }
    c.eax = 0u;  // 005D659E xor eax, eax
loc_005D65A0:
    Push(c, 0x0u);  // 005D65A0 push 0x00
    Push(c, c.eax);  // 005D65A2 push eax
    Push(c, c.esi);  // 005D65A3 push esi
    Push(c, 0x0u);  // 005D65A4 push 0x00
    Push(c, 0x0u);  // 005D65A6 push 0x00
    Push(c, 0x0u);  // 005D65A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D65B0);  // 005D65AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D65B0 add esp, 0x18
    c.edi = 0x199A4u;  // 005D65B3 mov edi, 0x199A4
    c.ebx = 0xADC1542Du;  // 005D65B8 mov ebx, 0xADC1542D
    c.ecx = c.ecx;  // 005D65BD lea ecx, [ecx]
loc_005D65C0:
    c.ecx = R32(0x8C95F0u);  // 005D65C0 mov ecx, [0x008C95F0]
    Push(c, 0x1u);  // 005D65C6 push 0x01
    Push(c, 0x3F800000u);  // 005D65C8 push 0x3F800000
    Push(c, 0x3F800000u);  // 005D65CD push 0x3F800000
    Push(c, 0x3F800000u);  // 005D65D2 push 0x3F800000
    Push(c, c.ecx);  // 005D65D7 push ecx
    Push(c, c.ebp);  // 005D65D8 push ebp
    Push(c, 0xADC1542Du);  // 005D65D9 push 0xADC1542D
    Push(c, c.esi);  // 005D65DE push esi
    CallAt(c, R32(0x9225E4u), 0x005D65E5);  // 005D65DF call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 005D65E5 add esp, 0x1C
    c.eax = c.esp;  // 005D65E8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005D65EA mov [esp+0x28], esp
    Push(c, c.ecx);  // 005D65EE push ecx
    W32(c.eax, 0x0u);  // 005D65EF mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005D65F5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005D65F7 mov [esp+0x2C], esp
    Push(c, c.edi);  // 005D65FB push edi
    Push(c, c.ebx);  // 005D65FC push ebx
    Push(c, c.ecx);  // 005D65FD push ecx
    W32(c.eax, 0x0u);  // 005D65FE mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005D6604 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005D6606 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005D660A mov [eax], esi
    CallAt(c, 0x0011E650, 0x005D6611);  // 005D660C call 0x0011E650
    c.esp = c.esp + 0x14u;  // 005D6611 add esp, 0x14
    goto loc_005D65C0;  // 005D6614 jmp 0x005D65C0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B8BC0) { decomp::BroLvl_gela_Event11ArmorLines_WaitTill_5B8BC0(ctx); }
DECOMP_FUNC(005BFCB0) { decomp::BroLvl_gela_Event4BanterLines_WaitTill_5BFCB0(ctx); }
DECOMP_FUNC(005BFE40) { decomp::BroLvl_gela_Event4BanterLines_WaitNotify_5BFE40(ctx); }
DECOMP_FUNC(005C4E30) { decomp::BroLvl_gela_Scr_StartThread_ent_GELA_3_RunOnLoop_5C4E30(ctx); }
DECOMP_FUNC(005C6410) { decomp::BroLvl_gela_Event11BazookaAttacker_WaitNotify_5C6410(ctx); }
DECOMP_FUNC(005C6870) { decomp::BroLvl_gela_WaitLoop_5C6870(ctx); }
DECOMP_FUNC(005C7850) { decomp::BroLvl_gela_WaitLoop_5C7850(ctx); }
DECOMP_FUNC(005CCE80) { decomp::BroLvl_gela_Event3TrenchBCharge_WaitLoop_5CCE80(ctx); }
DECOMP_FUNC(005CED20) { decomp::BroLvl_gela_RunOnLoop_5CED20(ctx); }
DECOMP_FUNC(005D0220) { decomp::BroLvl_gela_Event6Vista_RunOnLoop_5D0220(ctx); }
DECOMP_FUNC(005D63A0) { decomp::BroLvl_gela_DukwProp_WaitLoop_5D63A0(ctx); }
DECOMP_FUNC(005D82B0) { decomp::BroLvl_gela_Event2aModel_WaitTill_5D82B0(ctx); }
DECOMP_FUNC(005DA160) { decomp::BroLvl_gela_WaitFrames_5DA160(ctx); }
DECOMP_FUNC(005E4E00) { decomp::BroLvl_gela_Event3PillboxC_2_RunOn_5E4E00(ctx); }
DECOMP_FUNC(005EBC27) { decomp::BroLvl_gela_Event3TrenchDPosCheck_RunOnLoop_5EBC27(ctx); }
DECOMP_FUNC(005ED197) { decomp::BroLvl_gela_WaitTillLoop_5ED197(ctx); }
DECOMP_FUNC(005EEA60) { decomp::BroLvl_gela_WaitTill_5EEA60(ctx); }
DECOMP_FUNC(005EEDC0) { decomp::BroLvl_gela_WaitTill_5EEDC0(ctx); }
DECOMP_FUNC(005F6570) { decomp::BroLvl_gela_Wait_5F6570(ctx); }
DECOMP_FUNC(005FFE40) { decomp::BroLvl_gela_Event1DukwUnload_WaitTill_5FFE40(ctx); }
DECOMP_FUNC(005D64E0) { decomp::BroLvl_gela_DukwProp_WaitLoop_5D64E0(ctx); }
