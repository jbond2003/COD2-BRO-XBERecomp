// script / DRAGEETH mission section, agent 1 round 79: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_teeth_ShermanFire_Wait_790560 (00790560): the texts tag_flash, script_origin, BUC_SHERMAN_FIRE, artillery_snow; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92261C, 0x922620, 0x9222F0, 0x922B24, 0x922BA4, 0x9221DC, 0x922B20, 0x922444; an SEH frame
void BroLvl_drageeth_teeth_ShermanFire_Wait_790560(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00790560 push 0xFFFFFFFF
    Push(c, 0x369C8Du);  // 00790562 push 0x369C8D
    c.eax = R32(c.fs_base);  // 00790567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079056D push eax
    W32(c.fs_base, c.esp);  // 0079056E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00790575 sub esp, 0x40
    Push(c, c.ebx);  // 00790578 push ebx
    Push(c, c.esi);  // 00790579 push esi
    Push(c, c.edi);  // 0079057A push edi
    Push(c, 0x40400000u);  // 0079057B push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00790585);  // 00790580 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00790585 add esp, 0x04
    Push(c, 0x8389C0u);  // 00790588 push 0x8389C0
    c.ecx = c.esp + 0x10u;  // 0079058D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00790596);  // 00790591 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00790596 mov eax, [0x009220D8]
    LoadSS(c, 0, R32(0x922EB8u));  // 0079059B movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x8A4u);  // 007905A3 mov eax, [eax+0x8A4]
    c.ecx = c.esp + 0xCu;  // 007905A9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007905AD push ecx
    c.edx = c.esp + 0x14u;  // 007905AE lea edx, [esp+0x14]
    Push(c, c.edx);  // 007905B2 push edx
    Push(c, c.eax);  // 007905B3 push eax
    W32(c.esp + 0x60u, 0x0u);  // 007905B4 mov dword ptr [esp+0x60], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007905BC movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007905C2 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007905C8 movss [esp+0x24], xmm0
    CallAt(c, R32(0x92261Cu), 0x007905D4);  // 007905CE call [0x0092261C]
    c.ecx = R32(c.esp + 0x20u);  // 007905D4 mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 007905D8 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 007905DC mov edx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.ecx);  // 007905E0 mov [esp+0x2C], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 007905E4 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 007905E7 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007905EA lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 007905EE mov [esp+0x1C], eax
    W32(c.esp + 0x24u, c.edx);  // 007905F2 mov [esp+0x24], edx
    W32(c.esp + 0x54u, c.edi);  // 007905F6 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x007905FF);  // 007905FA call 0x0011D640
    Push(c, 0x8389C0u);  // 007905FF push 0x8389C0
    c.ecx = c.esp + 0x10u;  // 00790604 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0079060D);  // 00790608 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079060D mov eax, [0x009220D8]
    LoadSS(c, 0, R32(0x922EB8u));  // 00790612 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x8A4u);  // 0079061A mov eax, [eax+0x8A4]
    c.ecx = c.esp + 0xCu;  // 00790620 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00790624 push ecx
    c.edx = c.esp + 0x14u;  // 00790625 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00790629 push edx
    Push(c, c.eax);  // 0079062A push eax
    W32(c.esp + 0x60u, 0x1u);  // 0079062B mov dword ptr [esp+0x60], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00790633 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00790639 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0079063F movss [esp+0x24], xmm0
    CallAt(c, R32(0x922620u), 0x0079064B);  // 00790645 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 0079064B add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0079064E lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.edi);  // 00790652 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x0079065B);  // 00790656 call 0x0011D640
    Push(c, 0x83AB88u);  // 0079065B push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00790660 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00790669);  // 00790664 call 0x0011EB50
    Push(c, 0x0u);  // 00790669 push 0x00
    c.eax = c.esp + 0x20u;  // 0079066B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0079066F push eax
    c.ecx = c.esp + 0x14u;  // 00790670 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00790674 push ecx
    W32(c.esp + 0x60u, 0x2u);  // 00790675 mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9222F0u), 0x00790683);  // 0079067D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00790683 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00790686 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0079068A mov esi, eax
    W32(c.esp + 0x54u, c.edi);  // 0079068C mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00790695);  // 00790690 call 0x0011D640
    Push(c, 0x83AB88u);  // 00790695 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 0079069A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007906A3);  // 0079069E call 0x0011EB50
    LoadSS(c, 0, R32(0x8222D0u));  // 007906A3 movss xmm0, dword ptr [0x008222D0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007906AB movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8222CCu));  // 007906B1 movss xmm0, dword ptr [0x008222CC]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007906B9 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8222C8u));  // 007906BF movss xmm0, dword ptr [0x008222C8]
    W32(c.esp + 0x54u, 0x3u);  // 007906C7 mov dword ptr [esp+0x54], 0x03
    Push(c, 0x0u);  // 007906CF push 0x00
    c.edx = c.esp + 0x2Cu;  // 007906D1 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 007906D5 push edx
    c.eax = c.esp + 0x14u;  // 007906D6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007906DA push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007906DB movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222F0u), 0x007906E7);  // 007906E1 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 007906E7 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007906EA lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 007906EE mov ebx, eax
    W32(c.esp + 0x54u, c.edi);  // 007906F0 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x007906F9);  // 007906F4 call 0x0011D640
    c.edx = R32(c.esp + 0x1Cu);  // 007906F9 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 007906FD mov eax, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 00790701 sub esp, 0x0C
    c.ecx = c.esp;  // 00790704 mov ecx, esp
    W32(c.ecx, c.edx);  // 00790706 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 00790708 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 0079070C mov [ecx+0x04], eax
    Push(c, c.esi);  // 0079070F push esi
    W32(c.ecx + 0x8u, c.edx);  // 00790710 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x00790719);  // 00790713 call [0x00922B24]
    c.ecx = R32(c.esp + 0x20u);  // 00790719 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0079071D mov edx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00790721 add esp, 0x04
    c.eax = c.esp;  // 00790724 mov eax, esp
    W32(c.eax, c.ecx);  // 00790726 mov [eax], ecx
    c.ecx = R32(c.esp + 0x24u);  // 00790728 mov ecx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 0079072C mov [eax+0x04], edx
    Push(c, c.esi);  // 0079072F push esi
    W32(c.eax + 0x8u, c.ecx);  // 00790730 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x00790739);  // 00790733 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00790739 add esp, 0x10
    Push(c, 0x820748u);  // 0079073C push 0x820748
    c.ecx = c.esp + 0x10u;  // 00790741 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0079074A);  // 00790745 call 0x0011EB50
    Push(c, 0x0u);  // 0079074A push 0x00
    Push(c, 0x0u);  // 0079074C push 0x00
    Push(c, 0x0u);  // 0079074E push 0x00
    c.edx = c.esp + 0x18u;  // 00790750 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00790754 push edx
    Push(c, c.esi);  // 00790755 push esi
    W32(c.esp + 0x68u, 0x4u);  // 00790756 mov dword ptr [esp+0x68], 0x04
    CallAt(c, R32(0x9221DCu), 0x00790764);  // 0079075E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00790764 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00790767 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.edi);  // 0079076B mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00790774);  // 0079076F call 0x0011D640
    Push(c, 0x3F800000u);  // 00790774 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0079077E);  // 00790779 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0079077E add esp, 0x04
    Push(c, 0x821284u);  // 00790781 push 0x821284
    c.ecx = c.esp + 0x10u;  // 00790786 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0079078F);  // 0079078A call 0x0011EB50
    Push(c, 0x0u);  // 0079078F push 0x00
    Push(c, 0x0u);  // 00790791 push 0x00
    Push(c, 0x0u);  // 00790793 push 0x00
    c.eax = c.esp + 0x18u;  // 00790795 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00790799 push eax
    Push(c, c.ebx);  // 0079079A push ebx
    W32(c.esp + 0x68u, 0x5u);  // 0079079B mov dword ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221DCu), 0x007907A9);  // 007907A3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007907A9 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007907AC lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.edi);  // 007907B0 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x007907B9);  // 007907B4 call 0x0011D640
    c.ecx = R32(0x9220ECu);  // 007907B9 mov ecx, [0x009220EC]
    Push(c, c.ecx);  // 007907BF push ecx
    c.edx = c.esp + 0x44u;  // 007907C0 lea edx, [esp+0x44]
    Push(c, c.edx);  // 007907C4 push edx
    CallAt(c, R32(0x922B20u), 0x007907CB);  // 007907C5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007907CB mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 007907CD mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 007907D1 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 007907D4 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 007907D8 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 007907DB mov [esp+0x44], eax
    Push(c, 0x44BB8000u);  // 007907DF push 0x44BB8000
    c.ecx = c.esp + 0x40u;  // 007907E4 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 007907E8 push ecx
    Push(c, 0x40400000u);  // 007907E9 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 007907EE push 0x3ECCCCCD
    CallAt(c, R32(0x922444u), 0x007907F9);  // 007907F3 call [0x00922444]
    c.ecx = R32(c.esp + 0x64u);  // 007907F9 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 007907FD add esp, 0x18
    c.edi = Pop(c);  // 00790800 pop edi
    c.esi = Pop(c);  // 00790801 pop esi
    W32(c.fs_base, c.ecx);  // 00790802 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00790809 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0079080A add esp, 0x4C
    return Ret(c);  // 0079080D ret
}

// BroLvl_drageeth_WaitTill_798810 (00798810): the texts Event15_drones_start, event15_drones; calls ScriptString_FromText, ScriptString_Copy, BroLvl_drageeth_CopyEntArrayA, Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS, Scr_WaitTill, Scr_SetArgFlags, Scr_Free, ScriptString_Release; the script interface's 0x922928, 0x92216C; an SEH frame
void BroLvl_drageeth_WaitTill_798810(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00798810 push 0xFFFFFFFF
    Push(c, 0x36A607u);  // 00798812 push 0x36A607
    c.eax = R32(c.fs_base);  // 00798817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079881D push eax
    W32(c.fs_base, c.esp);  // 0079881E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00798825 sub esp, 0x30
    Push(c, c.ebx);  // 00798828 push ebx
    Push(c, c.esi);  // 00798829 push esi
    Push(c, 0x822854u);  // 0079882A push 0x822854
    c.ecx = c.esp + 0x10u;  // 0079882F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00798838);  // 00798833 call 0x0011EB50
    c.ebx = 0u;  // 00798838 xor ebx, ebx
    Push(c, 0x822844u);  // 0079883A push 0x822844
    c.ecx = c.esp + 0x14u;  // 0079883F lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 00798843 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0079884C);  // 00798847 call 0x0011EB50
    c.eax = 0xD786B4Cu;  // 0079884C mov eax, 0xD786B4C
    Push(c, c.eax);  // 00798851 push eax
    Push(c, c.ecx);  // 00798852 push ecx
    c.eax = c.esp + 0x14u;  // 00798853 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00798857 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00798859 mov [esp+0x2C], esp
    Push(c, c.eax);  // 0079885D push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0079885E mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D5E0, 0x00798868);  // 00798863 call 0x0011D5E0
    c.ecx = c.esp + 0x34u;  // 00798868 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0079886C push ecx
    CallAt(c, 0x00797DF0, 0x00798872);  // 0079886D call 0x00797DF0
    c.esp = c.esp + 0xCu;  // 00798872 add esp, 0x0C
    c.eax = R32(0x9220D8u);  // 00798875 mov eax, [0x009220D8]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0079887C mov byte ptr [esp+0x40], 0x02
    if (ua != ub) {  // 00798881 jz 0x00798888
        c.ecx = c.eax + 0x4u;  // 00798883 lea ecx, [eax+0x04]
        goto loc_0079888A;  // 00798886 jmp 0x0079888A
    }
    c.ecx = 0u;  // 00798888 xor ecx, ecx
loc_0079888A:
    LoadSS(c, 0, R32(0x83EC84u));  // 0079888A movss xmm0, dword ptr [0x0083EC84]
    c.edx = c.esp + 0xBu;  // 00798892 lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00798896 push edx
    c.eax = c.esp + 0x18u;  // 00798897 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079889B push eax
    c.edx = c.esp + 0x20u;  // 0079889C lea edx, [esp+0x20]
    Push(c, c.edx);  // 007988A0 push edx
    c.eax = c.esp + 0x28u;  // 007988A1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 007988A5 push eax
    c.edx = c.esp + 0x30u;  // 007988A6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 007988AA push edx
    c.eax = c.esp + 0x38u;  // 007988AB lea eax, [esp+0x38]
    Push(c, c.eax);  // 007988AF push eax
    c.edx = c.esp + 0x28u;  // 007988B0 lea edx, [esp+0x28]
    Push(c, c.edx);  // 007988B4 push edx
    c.eax = c.esp + 0x48u;  // 007988B5 lea eax, [esp+0x48]
    Push(c, c.eax);  // 007988B9 push eax
    Push(c, c.ecx);  // 007988BA push ecx
    c.ecx = R32(c.ecx);  // 007988BB mov ecx, [ecx]
    c.eax = c.esp;  // 007988BD mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007988BF mov [esp+0x4C], esp
    Push(c, 0x171F80u);  // 007988C3 push 0x171F80
    Push(c, c.ebx);  // 007988C8 push ebx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007988C9 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 007988CF movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebx);  // 007988D7 push ebx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 007988D8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 007988DE movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 007988E4 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebx);  // 007988EC push ebx
    Push(c, c.ebx);  // 007988ED push ebx
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 007988EE mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007988F2 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 007988F8 mov [esp+0x5C], ebx
    W32(c.eax, c.ecx);  // 007988FC mov [eax], ecx
    CallAt(c, 0x0052DCA0, 0x00798903);  // 007988FE call 0x0052DCA0
    c.eax = R32(0x9220D8u);  // 00798903 mov eax, [0x009220D8]
    c.esp = c.esp + 0x38u;  // 00798908 add esp, 0x38
    if (c.eax != c.ebx) {  // 0079890D jz 0x00798914
        c.ecx = c.eax + 0x4u;  // 0079890F lea ecx, [eax+0x04]
        goto loc_00798916;  // 00798912 jmp 0x00798916
    }
    c.ecx = 0u;  // 00798914 xor ecx, ecx
loc_00798916:
    c.edx = R32(c.ecx);  // 00798916 mov edx, [ecx]
    c.eax = 0xCEC43F41u;  // 00798918 mov eax, 0xCEC43F41
    Push(c, c.eax);  // 0079891D push eax
    Push(c, c.ecx);  // 0079891E push ecx
    c.eax = c.esp;  // 0079891F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00798921 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 00798925 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0079892C);  // 00798927 call 0x0011E570
    c.eax = R32(0x9220D8u);  // 0079892C mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00798931 add esp, 0x08
    if (c.eax != c.ebx) {  // 00798936 jz 0x0079893D
        c.eax = c.eax + 0x4u;  // 00798938 add eax, 0x04
        goto loc_0079893F;  // 0079893B jmp 0x0079893F
    }
    c.eax = 0u;  // 0079893D xor eax, eax
loc_0079893F:
    c.esi = R32(c.eax);  // 0079893F mov esi, [eax]
    Push(c, 0xCu);  // 00798941 push 0x0C
    CallAt(c, R32(0x922928u), 0x00798949);  // 00798943 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00798949 add esp, 0x04
    if (c.eax != c.ebx) {  // 0079894E jz 0x00798962
        W32(c.eax, 0x7F5BA0u);  // 00798950 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x796220u);  // 00798956 mov dword ptr [eax+0x04], 0x796220
        W32(c.eax + 0x8u, c.esi);  // 0079895D mov [eax+0x08], esi
        goto loc_00798964;  // 00798960 jmp 0x00798964
    }
    c.eax = 0u;  // 00798962 xor eax, eax
loc_00798964:
    Push(c, c.ebx);  // 00798964 push ebx
    Push(c, c.eax);  // 00798965 push eax
    Push(c, c.esi);  // 00798966 push esi
    Push(c, c.ebx);  // 00798967 push ebx
    Push(c, c.ebx);  // 00798968 push ebx
    Push(c, c.ebx);  // 00798969 push ebx
    CallAt(c, R32(0x92216Cu), 0x00798970);  // 0079896A call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 00798970 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00798975 add esp, 0x18
    if (c.eax != c.ebx) {  // 0079897A jz 0x00798981
        c.esi = c.eax + 0x4u;  // 0079897C lea esi, [eax+0x04]
        goto loc_00798983;  // 0079897F jmp 0x00798983
    }
    c.esi = 0u;  // 00798981 xor esi, esi
loc_00798983:
    Push(c, c.ecx);  // 00798983 push ecx
    c.eax = c.esp + 0x10u;  // 00798984 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 00798988 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0079898A mov [esp+0x2C], esp
    Push(c, c.eax);  // 0079898E push eax
    CallAt(c, 0x0011D5E0, 0x00798994);  // 0079898F call 0x0011D5E0
    Push(c, c.ecx);  // 00798994 push ecx
    c.ecx = R32(c.esi);  // 00798995 mov ecx, [esi]
    c.eax = c.esp;  // 00798997 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00798999 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0079899D mov [eax], ecx
    CallAt(c, 0x00135ED0, 0x007989A4);  // 0079899F call 0x00135ED0
    c.eax = R32(c.esp + 0x34u);  // 007989A4 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 007989A8 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 007989AD mov byte ptr [esp+0x40], 0x01
    if (ua != ub) {  // 007989B2 jz 0x007989BD
        Push(c, c.eax);  // 007989B4 push eax
        CallAt(c, 0x002F5E10, 0x007989BA);  // 007989B5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007989BA add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 007989BD lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 007989C1 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x007989CA);  // 007989C5 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 007989CA lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 007989CE mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007989DB);  // 007989D6 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 007989DB mov ecx, [esp+0x38]
    c.esi = Pop(c);  // 007989DF pop esi
    W32(c.fs_base, c.ecx);  // 007989E0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007989E7 pop ebx
    c.esp = c.esp + 0x3Cu;  // 007989E8 add esp, 0x3C
    return Ret(c);  // 007989EB ret
}

// BroLvl_drageeth_WaitLoop_798B90 (00798B90): a piece of FUN_007989f0 (+0x1A0); the texts DS10, DS15, DS8, TW3; calls ScriptString_FromText, BroLvl_drageeth_GetEntArrayFirst, BroLvl_drageeth_CopyEntArrayA, DynArray_Resize, Scr_Wait; the script interface's 0x922188, 0x922590, 0x922210; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_drageeth_WaitLoop_798B90(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00798B90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00798B96 push 0xFFFFFFFF
    Push(c, 0x36A643u);  // 00798B98 push 0x36A643
    Push(c, c.eax);  // 00798B9D push eax
    c.eax = R32(0x9220D8u);  // 00798B9E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 00798BA3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00798BAA sub esp, 0x24
    ua = c.eax;
    Push(c, c.ebx);  // 00798BAF push ebx
    Push(c, c.ebp);  // 00798BB0 push ebp
    Push(c, c.esi);  // 00798BB1 push esi
    Push(c, c.edi);  // 00798BB2 push edi
    if (ua != 0) {  // 00798BB3 jz 0x00798BBA
        c.eax = c.eax + 0x4u;  // 00798BB5 add eax, 0x04
        goto loc_00798BBC;  // 00798BB8 jmp 0x00798BBC
    }
    c.eax = 0u;  // 00798BBA xor eax, eax
loc_00798BBC:
    c.eax = R32(c.eax);  // 00798BBC mov eax, [eax]
    Push(c, 0x98822CD0u);  // 00798BBE push 0x98822CD0
    Push(c, c.eax);  // 00798BC3 push eax
    CallAt(c, R32(0x922188u), 0x00798BCA);  // 00798BC4 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 00798BCA add esp, 0x04
    c.ecx = c.esp;  // 00798BCD mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00798BCF mov [esp+0x18], esp
    Push(c, 0x822894u);  // 00798BD3 push 0x822894
    CallAt(c, 0x0011EB50, 0x00798BDD);  // 00798BD8 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00798BDD lea eax, [esp+0x14]
    Push(c, c.eax);  // 00798BE1 push eax
    CallAt(c, 0x007942F0, 0x00798BE7);  // 00798BE2 call 0x007942F0
    c.esp = c.esp + 0x4u;  // 00798BE7 add esp, 0x04
    c.ecx = c.esp;  // 00798BEA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00798BEC mov [esp+0x18], esp
    Push(c, 0x82288Cu);  // 00798BF0 push 0x82288C
    CallAt(c, 0x0011EB50, 0x00798BFA);  // 00798BF5 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00798BFA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00798BFE push ecx
    CallAt(c, 0x007942F0, 0x00798C04);  // 00798BFF call 0x007942F0
    c.esp = c.esp + 0x8u;  // 00798C04 add esp, 0x08
    c.eax = 0xD786B4Cu;  // 00798C07 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00798C0C push eax
    Push(c, c.ecx);  // 00798C0D push ecx
    c.ecx = c.esp;  // 00798C0E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00798C10 mov [esp+0x20], esp
    Push(c, 0x822888u);  // 00798C14 push 0x822888
    CallAt(c, 0x0011EB50, 0x00798C1E);  // 00798C19 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 00798C1E lea edx, [esp+0x24]
    Push(c, c.edx);  // 00798C22 push edx
    CallAt(c, 0x00797DF0, 0x00798C28);  // 00798C23 call 0x00797DF0
    c.esp = c.esp + 0xCu;  // 00798C28 add esp, 0x0C
    c.eax = 0xD786B4Cu;  // 00798C2B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00798C30 push eax
    Push(c, c.ecx);  // 00798C31 push ecx
    c.ecx = c.esp;  // 00798C32 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00798C34 mov [esp+0x20], esp
    Push(c, 0x822884u);  // 00798C38 push 0x822884
    W32(c.esp + 0x48u, 0x0u);  // 00798C3D mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x00798C4A);  // 00798C45 call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 00798C4A lea eax, [esp+0x30]
    Push(c, c.eax);  // 00798C4E push eax
    CallAt(c, 0x00797DF0, 0x00798C54);  // 00798C4F call 0x00797DF0
    c.esp = c.esp + 0xCu;  // 00798C54 add esp, 0x0C
    c.ebp = R32(c.esp + 0x10u);  // 00798C57 mov ebp, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00798C5B mov byte ptr [esp+0x3C], 0x01
loc_00798C60:
    c.ecx = R32(0x9220ECu);  // 00798C60 mov ecx, [0x009220EC]
    Push(c, c.ecx);  // 00798C66 push ecx
    Push(c, c.ebp);  // 00798C67 push ebp
    CallAt(c, R32(0x922590u), 0x00798C6E);  // 00798C68 call [0x00922590]
    c.edx = R32(0x9220ECu);  // 00798C6E mov edx, [0x009220EC]
    c.eax = R32(c.esp + 0x1Cu);  // 00798C74 mov eax, [esp+0x1C]
    Push(c, c.edx);  // 00798C78 push edx
    Push(c, c.eax);  // 00798C79 push eax
    CallAt(c, R32(0x922590u), 0x00798C80);  // 00798C7A call [0x00922590]
    c.eax = R32(c.esp + 0x34u);  // 00798C80 mov eax, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 00798C84 add esp, 0x10
    if (int32_t(c.eax) <= 0) goto loc_00798D0F;  // 00798C89 jle 0x00798D0F
    c.edi = 0u;  // 00798C8F xor edi, edi
    c.esi = 0x1u;  // 00798C91 mov esi, 0x01
loc_00798C96:
    c.ebx = c.esi - 0x1u;  // 00798C96 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00798C9B jnb 0x00798CA6
        c.ecx = R32(c.esp + 0x1Cu);  // 00798C9D mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 00798CA1 lea eax, [edi+ecx*1]
        goto loc_00798CBA;  // 00798CA4 jmp 0x00798CBA
    }
    c.edx = c.esi + 0x3u;  // 00798CA6 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00798CA9 push edx
    Push(c, c.esi);  // 00798CAA push esi
    c.ecx = c.esp + 0x24u;  // 00798CAB lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00798CB4);  // 00798CAF call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00798CB4 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 00798CB8 add eax, edi
loc_00798CBA:
    c.eax = R32(c.eax);  // 00798CBA mov eax, [eax]
    Push(c, c.eax);  // 00798CBC push eax
    CallAt(c, R32(0x922210u), 0x00798CC3);  // 00798CBD call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00798CC3 add esp, 0x04
    if (c.eax == 0) goto loc_00798D00;  // 00798CC8 jz 0x00798D00
    if (c.ebx < R32(c.esp + 0x24u)) {  // 00798CCE jnb 0x00798CD9
        c.ecx = R32(c.esp + 0x1Cu);  // 00798CD0 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 00798CD4 lea eax, [edi+ecx*1]
        goto loc_00798CED;  // 00798CD7 jmp 0x00798CED
    }
    c.edx = c.esi + 0x3u;  // 00798CD9 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00798CDC push edx
    Push(c, c.esi);  // 00798CDD push esi
    c.ecx = c.esp + 0x24u;  // 00798CDE lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00798CE7);  // 00798CE2 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00798CE7 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 00798CEB add eax, edi
loc_00798CED:
    c.ecx = R32(0x9220ECu);  // 00798CED mov ecx, [0x009220EC]
    c.edx = R32(c.eax);  // 00798CF3 mov edx, [eax]
    Push(c, c.ecx);  // 00798CF5 push ecx
    Push(c, c.edx);  // 00798CF6 push edx
    CallAt(c, R32(0x922590u), 0x00798CFD);  // 00798CF7 call [0x00922590]
    c.esp = c.esp + 0x8u;  // 00798CFD add esp, 0x08
loc_00798D00:
    c.eax = R32(c.esp + 0x24u);  // 00798D00 mov eax, [esp+0x24]
    c.esi = c.esi + 1u;  // 00798D04 inc esi
    c.ecx = c.esi - 0x1u;  // 00798D05 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00798D08 add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_00798C96;  // 00798D0D jl 0x00798C96
loc_00798D0F:
    c.eax = R32(c.esp + 0x30u);  // 00798D0F mov eax, [esp+0x30]
    if (int32_t(c.eax) <= 0) goto loc_00798D9D;  // 00798D15 jle 0x00798D9D
    c.edi = 0u;  // 00798D1B xor edi, edi
    c.esi = 0x1u;  // 00798D1D mov esi, 0x01
loc_00798D22:
    c.ebx = c.esi - 0x1u;  // 00798D22 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00798D27 jnb 0x00798D32
        c.edx = R32(c.esp + 0x28u);  // 00798D29 mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 00798D2D lea eax, [edi+edx*1]
        goto loc_00798D47;  // 00798D30 jmp 0x00798D47
    }
    c.eax = c.esi + 0x3u;  // 00798D32 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00798D35 push eax
    Push(c, c.esi);  // 00798D36 push esi
    c.ecx = c.esp + 0x30u;  // 00798D37 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00798D40);  // 00798D3B call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 00798D40 mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 00798D44 lea eax, [edi+ecx*1]
loc_00798D47:
    c.eax = R32(c.eax);  // 00798D47 mov eax, [eax]
    Push(c, c.eax);  // 00798D49 push eax
    CallAt(c, R32(0x922210u), 0x00798D50);  // 00798D4A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00798D50 add esp, 0x04
    if (c.eax == 0) goto loc_00798D8E;  // 00798D55 jz 0x00798D8E
    if (c.ebx < R32(c.esp + 0x30u)) {  // 00798D5B jnb 0x00798D66
        c.edx = R32(c.esp + 0x28u);  // 00798D5D mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 00798D61 lea eax, [edi+edx*1]
        goto loc_00798D7B;  // 00798D64 jmp 0x00798D7B
    }
    c.eax = c.esi + 0x3u;  // 00798D66 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00798D69 push eax
    Push(c, c.esi);  // 00798D6A push esi
    c.ecx = c.esp + 0x30u;  // 00798D6B lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00798D74);  // 00798D6F call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 00798D74 mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 00798D78 lea eax, [edi+ecx*1]
loc_00798D7B:
    c.edx = R32(0x9220ECu);  // 00798D7B mov edx, [0x009220EC]
    c.eax = R32(c.eax);  // 00798D81 mov eax, [eax]
    Push(c, c.edx);  // 00798D83 push edx
    Push(c, c.eax);  // 00798D84 push eax
    CallAt(c, R32(0x922590u), 0x00798D8B);  // 00798D85 call [0x00922590]
    c.esp = c.esp + 0x8u;  // 00798D8B add esp, 0x08
loc_00798D8E:
    c.eax = R32(c.esp + 0x30u);  // 00798D8E mov eax, [esp+0x30]
    c.esi = c.esi + 1u;  // 00798D92 inc esi
    c.ecx = c.esi - 0x1u;  // 00798D93 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00798D96 add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_00798D22;  // 00798D9B jl 0x00798D22
loc_00798D9D:
    Push(c, 0x3F000000u);  // 00798D9D push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00798DA7);  // 00798DA2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00798DA7 add esp, 0x04
    goto loc_00798C60;  // 00798DAA jmp 0x00798C60
}

// BroLvl_drageeth_teeth_anim_AtBridgeBase_WaitTillLoop_79B138 (0079B138): a piece of Bro_dragons_teeth_anim__AtBridgeBase (+0x178); the texts Sergeant, get over here!, dialogue, BUC_E18L02a_DEL_SergeantG; calls ScriptString_FromText, BroLvl_drageeth_PrintScriptMessageB, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x9223A0, 0x922B20, 0x922284, 0x9226F8, 0x92220C, 0x922BA0, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_drageeth_teeth_anim_AtBridgeBase_WaitTillLoop_79B138(X86Context& c) {
    c.esp = c.esp;  // 0079B138 lea esp, [esp]
loc_0079B140:
    c.ecx = R32(0x9220D8u);  // 0079B140 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x914u);  // 0079B146 mov eax, [ecx+0x914]
    Push(c, 0x0u);  // 0079B14C push 0x00
    Push(c, 0x1u);  // 0079B14E push 0x01
    Push(c, 0x1u);  // 0079B150 push 0x01
    Push(c, c.eax);  // 0079B152 push eax
    CallAt(c, R32(0x9223A0u), 0x0079B159);  // 0079B153 call [0x009223A0]
    c.edx = R32(0x9220ECu);  // 0079B159 mov edx, [0x009220EC]
    Push(c, c.edx);  // 0079B15F push edx
    c.eax = c.esp + 0x80u;  // 0079B160 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0079B167 push eax
    CallAt(c, R32(0x922B20u), 0x0079B16E);  // 0079B168 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079B16E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0079B170 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079B173 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 0079B176 mov [esp+0x48], ecx
    c.ecx = R32(0x9220D8u);  // 0079B17A mov ecx, [0x009220D8]
    W32(c.esp + 0x4Cu, c.edx);  // 0079B180 mov [esp+0x4C], edx
    c.edx = R32(c.ecx + 0x914u);  // 0079B184 mov edx, [ecx+0x914]
    W32(c.esp + 0x50u, c.eax);  // 0079B18A mov [esp+0x50], eax
    Push(c, c.edx);  // 0079B18E push edx
    c.eax = c.esp + 0xA0u;  // 0079B18F lea eax, [esp+0xA0]
    Push(c, c.eax);  // 0079B196 push eax
    CallAt(c, R32(0x922B20u), 0x0079B19D);  // 0079B197 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079B19D mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0079B19F movss xmm0, dword ptr [esp+0x58]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0079B1A5 movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0079B1AB movss xmm2, dword ptr [esp+0x50]
    W32(c.esp + 0x40u, c.ecx);  // 0079B1B1 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0079B1B5 mov edx, [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x40u);  // 0079B1B8 subss xmm2, [esp+0x40]
    W32(c.esp + 0x44u, c.edx);  // 0079B1BE mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0079B1C2 mov eax, [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x44u);  // 0079B1C5 subss xmm1, [esp+0x44]
    c.ecx = c.esp + 0x5Cu;  // 0079B1CB lea ecx, [esp+0x5C]
    W32(c.esp + 0x48u, c.eax);  // 0079B1CF mov [esp+0x48], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 0079B1D3 subss xmm0, [esp+0x48]
    Push(c, c.ecx);  // 0079B1D9 push ecx
    c.edx = c.esp + 0x38u;  // 0079B1DA lea edx, [esp+0x38]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0079B1DE movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0079B1E4 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0079B1EC push edx
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0079B1ED movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0079B1F3 movss [esp+0x68], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0079B1F9 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0079B1FF movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0079B205 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922284u), 0x0079B211);  // 0079B20B call [0x00922284]
    c.ecx = R32(c.esp + 0x40u);  // 0079B211 mov ecx, [esp+0x40]
    c.eax = R32(c.esp + 0x3Cu);  // 0079B215 mov eax, [esp+0x3C]
    c.edx = R32(c.esp + 0x44u);  // 0079B219 mov edx, [esp+0x44]
    W32(c.esp + 0x80u, c.ecx);  // 0079B21D mov [esp+0x80], ecx
    Push(c, 0x0u);  // 0079B224 push 0x00
    W32(c.esp + 0x80u, c.eax);  // 0079B226 mov [esp+0x80], eax
    c.eax = R32(0x9220D8u);  // 0079B22D mov eax, [0x009220D8]
    W32(c.esp + 0x88u, c.edx);  // 0079B232 mov [esp+0x88], edx
    c.eax = R32(c.eax + 0x914u);  // 0079B239 mov eax, [eax+0x914]
    c.ecx = c.esp + 0x80u;  // 0079B23F lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0079B246 push ecx
    c.edx = c.esp + 0x50u;  // 0079B247 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0079B24B push edx
    Push(c, c.eax);  // 0079B24C push eax
    CallAt(c, R32(0x9226F8u), 0x0079B253);  // 0079B24D call [0x009226F8]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079B253 movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x34u;  // 0079B25B add esp, 0x34
    W32(c.esp + 0x30u, c.esp);  // 0079B25E mov [esp+0x30], esp
    c.eax = c.esp;  // 0079B262 mov eax, esp
    Push(c, c.ecx);  // 0079B264 push ecx
    c.ecx = c.esp;  // 0079B265 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0079B267 mov [esp+0x34], esp
    Push(c, 0x822D1Cu);  // 0079B26B push 0x822D1C
    W32(c.eax, c.xmm[0].u[0]);  // 0079B270 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079B279);  // 0079B274 call 0x0011EB50
    Push(c, c.ecx);  // 0079B279 push ecx
    c.ecx = c.esp;  // 0079B27A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079B27C mov [esp+0x18], esp
    Push(c, 0x81093Cu);  // 0079B280 push 0x81093C
    W32(c.esp + 0xB4u, 0x0u);  // 0079B285 mov dword ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011EB50, 0x0079B295);  // 0079B290 call 0x0011EB50
    Push(c, c.ecx);  // 0079B295 push ecx
    c.ecx = R32(0x9220D8u);  // 0079B296 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 0079B29C mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0079B2A2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079B2A4 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0079B2A8 mov [eax], edx
    W32(c.esp + 0xB4u, c.ebx);  // 0079B2AA mov [esp+0xB4], ebx
    CallAt(c, 0x00797F50, 0x0079B2B6);  // 0079B2B1 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079B2B6 add esp, 0x10
    Push(c, 0x822D00u);  // 0079B2B9 push 0x822D00
    c.ecx = c.esp + 0x14u;  // 0079B2BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079B2C7);  // 0079B2C2 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079B2C7 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x914u);  // 0079B2CC mov eax, [eax+0x914]
    Push(c, 0x0u);  // 0079B2D2 push 0x00
    Push(c, 0xC569A492u);  // 0079B2D4 push 0xC569A492
    c.ecx = c.esp + 0x18u;  // 0079B2D9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0079B2DD push ecx
    Push(c, c.eax);  // 0079B2DE push eax
    W32(c.esp + 0xB4u, 0x1u);  // 0079B2DF mov dword ptr [esp+0xB4], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079B2F0);  // 0079B2EA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079B2F0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0079B2F3 lea ecx, [esp+0x10]
    W32(c.esp + 0xA4u, c.ebx);  // 0079B2F7 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0079B303);  // 0079B2FE call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079B303 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079B309 mov eax, [edx+0x914]
    c.esi = R32(0x8CC9B8u);  // 0079B30F mov esi, [0x008CC9B8]
    Push(c, c.eax);  // 0079B315 push eax
    c.ecx = c.esp + 0x7Cu;  // 0079B316 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0079B31A push ecx
    CallAt(c, R32(0x922BA0u), 0x0079B321);  // 0079B31B call [0x00922BA0]
    c.edx = R32(c.eax);  // 0079B321 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 0079B323 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0079B327 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0079B32A mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0079B32E mov edx, [eax+0x08]
    c.eax = R32(0x9220D8u);  // 0079B331 mov eax, [0x009220D8]
    W32(c.esp + 0x58u, c.edx);  // 0079B336 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x914u);  // 0079B33A mov ecx, [eax+0x914]
    Push(c, c.ecx);  // 0079B340 push ecx
    c.edx = c.esp + 0x9Cu;  // 0079B341 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0079B348 push edx
    CallAt(c, R32(0x922B20u), 0x0079B34F);  // 0079B349 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079B34F mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 0079B351 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 0079B355 mov edx, [eax+0x04]
    c.ecx = R32(0x9220D8u);  // 0079B358 mov ecx, [0x009220D8]
    W32(c.esp + 0x74u, c.edx);  // 0079B35E mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 0079B362 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0079B365 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 0079B366 mov [esp+0x7C], eax
    c.eax = R32(c.ecx + 0x914u);  // 0079B36A mov eax, [ecx+0x914]
    c.edx = c.esp + 0x5Cu;  // 0079B370 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0079B374 push edx
    c.ecx = c.esp + 0x78u;  // 0079B375 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0079B379 push ecx
    Push(c, 0xD8F46512u);  // 0079B37A push 0xD8F46512
    Push(c, c.eax);  // 0079B37F push eax
    CallAt(c, R32(0x9224C0u), 0x0079B386);  // 0079B380 call [0x009224C0]
    c.edx = R32(0x9220D8u);  // 0079B386 mov edx, [0x009220D8]
    c.esp = c.esp + 0x24u;  // 0079B38C add esp, 0x24
    Push(c, c.edi);  // 0079B38F push edi
    Push(c, c.ecx);  // 0079B390 push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079B391 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079B397 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079B399 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0079B39D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079B3A4);  // 0079B39F call 0x0011E570
    c.edx = R32(0x9220D8u);  // 0079B3A4 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079B3AA mov eax, [edx+0x914]
    Push(c, 0x0u);  // 0079B3B0 push 0x00
    Push(c, 0x0u);  // 0079B3B2 push 0x00
    Push(c, 0x0u);  // 0079B3B4 push 0x00
    Push(c, c.eax);  // 0079B3B6 push eax
    CallAt(c, R32(0x9223A0u), 0x0079B3BD);  // 0079B3B7 call [0x009223A0]
    Push(c, 0x41700000u);  // 0079B3BD push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0079B3C7);  // 0079B3C2 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0079B3C7 add esp, 0x1C
    goto loc_0079B140;  // 0079B3CA jmp 0x0079B140
}

// BroLvl_drageeth_WaitFramesLoop_7A3A30 (007A3A30): calls Scr_WaitFrames, BroLvl_drageeth_EntFlagD4D42A1D, ScrField_D4D42A1D_DRAGEETH, Scr_WaitTill, ScriptString_Copy, BroLvl_drageeth_MuzzleFlashShot, Scr_Wait, BroLvl_dragons_teeth_Flak88Fire; the script interface's 0x922188, 0x9221A4, 0x9228CC, 0x922B94, 0x922B20, 0x922558; a loop
void BroLvl_drageeth_WaitFramesLoop_7A3A30(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 007A3A30 sub esp, 0x18
    Push(c, c.ebx);  // 007A3A33 push ebx
    Push(c, c.ebp);  // 007A3A34 push ebp
    Push(c, c.esi);  // 007A3A35 push esi
    Push(c, c.edi);  // 007A3A36 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 007A3A37 mov edi, [esp+0x2C]
    Push(c, 0x6730AE8u);  // 007A3A3B push 0x6730AE8
    Push(c, c.edi);  // 007A3A40 push edi
    CallAt(c, R32(0x922188u), 0x007A3A47);  // 007A3A41 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 007A3A47 push 0xA79D83C5
    Push(c, c.edi);  // 007A3A4C push edi
    CallAt(c, R32(0x922188u), 0x007A3A53);  // 007A3A4D call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 007A3A53 push 0xBC55CF1E
    Push(c, c.edi);  // 007A3A58 push edi
    CallAt(c, R32(0x9221A4u), 0x007A3A5F);  // 007A3A59 call [0x009221A4]
    Push(c, 0x0u);  // 007A3A5F push 0x00
    CallAt(c, 0x0011E540, 0x007A3A66);  // 007A3A61 call 0x0011E540
    Push(c, 0xBC55CF1Eu);  // 007A3A66 push 0xBC55CF1E
    Push(c, c.edi);  // 007A3A6B push edi
    CallAt(c, R32(0x922188u), 0x007A3A72);  // 007A3A6C call [0x00922188]
    c.esp = c.esp + 0x20u;  // 007A3A72 add esp, 0x20
    c.eax = c.esp;  // 007A3A75 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 007A3A77 mov [esp+0x30], esp
    c.esi = c.esp + 0x30u;  // 007A3A7B lea esi, [esp+0x30]
    W32(c.eax, c.edi);  // 007A3A7F mov [eax], edi
    CallAt(c, 0x00794E80, 0x007A3A86);  // 007A3A81 call 0x00794E80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007A3A86 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007A3A88 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_007A3AB5;  // 007A3A8D jz 0x007A3AB5
    Push(c, c.ecx);  // 007A3A8F push ecx
    c.eax = c.esp;  // 007A3A90 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 007A3A92 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 007A3A96 mov [eax], edi
    CallAt(c, 0x00792780, 0x007A3A9D);  // 007A3A98 call 0x00792780
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007A3A9D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007A3A9F add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_007A3AB5;  // 007A3AA4 jz 0x007A3AB5
    Push(c, 0xA79D83C5u);  // 007A3AA6 push 0xA79D83C5
    Push(c, c.edi);  // 007A3AAB push edi
    CallAt(c, R32(0x9221A4u), 0x007A3AB2);  // 007A3AAC call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007A3AB2 add esp, 0x08
loc_007A3AB5:
    c.xmm[0] = X86Xmm{};  // 007A3AB5 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x30u);  // 007A3AB8 mov esi, [esp+0x30]
    c.eax = c.esp + 0x10u;  // 007A3ABC lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A3AC0 push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007A3AC1 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007A3AC7 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 007A3ACD movss xmm0, dword ptr [0x0083ECD8]
    Push(c, c.esi);  // 007A3AD5 push esi
    Push(c, c.edi);  // 007A3AD6 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A3AD7 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9228CCu), 0x007A3AE3);  // 007A3ADD call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 007A3AE3 add esp, 0x0C
    c.eax = 0x3D70A110u;  // 007A3AE6 mov eax, 0x3D70A110
    Push(c, c.eax);  // 007A3AEB push eax
    Push(c, c.ecx);  // 007A3AEC push ecx
    c.eax = c.esp;  // 007A3AED mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 007A3AEF mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 007A3AF3 mov [eax], edi
    CallAt(c, 0x0011E570, 0x007A3AFA);  // 007A3AF5 call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 007A3AFA xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007A3AFD movss [esp+0x18], xmm0
    c.ebp = R32(c.esp + 0x18u);  // 007A3B03 mov ebp, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007A3B07 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 007A3B0D movss xmm0, dword ptr [0x0083ECD8]
    c.ebx = R32(c.esp + 0x1Cu);  // 007A3B15 mov ebx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 007A3B19 add esp, 0x08
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007A3B1C movss [esp+0x18], xmm0
loc_007A3B22:
    c.edx = R32(c.esp + 0x18u);  // 007A3B22 mov edx, [esp+0x18]
    c.esp = c.esp - 0xCu;  // 007A3B26 sub esp, 0x0C
    c.ecx = c.esp;  // 007A3B29 mov ecx, esp
    W32(c.ecx, c.ebp);  // 007A3B2B mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebx);  // 007A3B2D mov [ecx+0x04], ebx
    Push(c, c.ecx);  // 007A3B30 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 007A3B31 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 007A3B34 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 007A3B36 mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 007A3B3A push 0x922E90
    CallAt(c, 0x0011D5E0, 0x007A3B44);  // 007A3B3F call 0x0011D5E0
    Push(c, c.ecx);  // 007A3B44 push ecx
    c.eax = c.esp;  // 007A3B45 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 007A3B47 mov [esp+0x44], esp
    Push(c, c.ecx);  // 007A3B4B push ecx
    W32(c.eax, c.esi);  // 007A3B4C mov [eax], esi
    c.eax = c.esp;  // 007A3B4E mov eax, esp
    W32(c.eax, c.edi);  // 007A3B50 mov [eax], edi
    c.eax = c.esp + 0x44u;  // 007A3B52 lea eax, [esp+0x44]
    W32(c.esp + 0x48u, c.esp);  // 007A3B56 mov [esp+0x48], esp
    Push(c, c.eax);  // 007A3B5A push eax
    CallAt(c, 0x00793DA0, 0x007A3B60);  // 007A3B5B call 0x00793DA0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007A3B60 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 007A3B62 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 007A3B67 jnz 0x007A3B78
        Push(c, 0x3E4CCCCDu);  // 007A3B69 push 0x3E4CCCCD
        CallAt(c, 0x0011E4F0, 0x007A3B73);  // 007A3B6E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 007A3B73 add esp, 0x04
        goto loc_007A3B22;  // 007A3B76 jmp 0x007A3B22
    }
    c.ecx = R32(c.esp + 0x34u);  // 007A3B78 mov ecx, [esp+0x34]
    if (c.ecx == R32(0x922EB4u)) goto loc_007A3BA8;  // 007A3B82 jz 0x007A3BA8
    c.eax = R32(0x9220D8u);  // 007A3B84 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007A3B8B jz 0x007A3B92
        c.eax = c.eax + 0x4u;  // 007A3B8D add eax, 0x04
        goto loc_007A3B94;  // 007A3B90 jmp 0x007A3B94
    }
    c.eax = 0u;  // 007A3B92 xor eax, eax
loc_007A3B94:
    c.edx = R32(c.eax);  // 007A3B94 mov edx, [eax]
    Push(c, c.ecx);  // 007A3B96 push ecx
    Push(c, c.ecx);  // 007A3B97 push ecx
    c.ecx = c.esp;  // 007A3B98 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 007A3B9A mov [esp+0x34], esp
    W32(c.ecx, c.edx);  // 007A3B9E mov [ecx], edx
    CallAt(c, 0x0011E570, 0x007A3BA5);  // 007A3BA0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007A3BA5 add esp, 0x08
loc_007A3BA8:
    Push(c, 0x1u);  // 007A3BA8 push 0x01
    Push(c, c.esi);  // 007A3BAA push esi
    CallAt(c, R32(0x922B94u), 0x007A3BB1);  // 007A3BAB call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 007A3BB1 add esp, 0x04
    W32(c.esp + 0x30u, c.esp);  // 007A3BB4 mov [esp+0x30], esp
    c.eax = c.esp;  // 007A3BB8 mov eax, esp
    Push(c, c.ecx);  // 007A3BBA push ecx
    W32(c.eax, c.esi);  // 007A3BBB mov [eax], esi
    c.eax = c.esp;  // 007A3BBD mov eax, esp
    W32(c.eax, c.edi);  // 007A3BBF mov [eax], edi
    c.eax = c.esp + 0x34u;  // 007A3BC1 lea eax, [esp+0x34]
    W32(c.esp + 0x34u, c.esp);  // 007A3BC5 mov [esp+0x34], esp
    Push(c, c.eax);  // 007A3BC9 push eax
    CallAt(c, 0x007A33C0, 0x007A3BCF);  // 007A3BCA call 0x007A33C0
    c.ecx = c.esp + 0x28u;  // 007A3BCF lea ecx, [esp+0x28]
    Push(c, c.esi);  // 007A3BD3 push esi
    Push(c, c.ecx);  // 007A3BD4 push ecx
    CallAt(c, R32(0x922B20u), 0x007A3BDB);  // 007A3BD5 call [0x00922B20]
    c.edx = R32(c.eax);  // 007A3BDB mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 007A3BDD mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 007A3BE1 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 007A3BE4 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 007A3BE8 mov edx, [eax+0x08]
    c.eax = c.esp + 0x24u;  // 007A3BEB lea eax, [esp+0x24]
    Push(c, c.eax);  // 007A3BEF push eax
    Push(c, 0x42480000u);  // 007A3BF0 push 0x42480000
    Push(c, c.esi);  // 007A3BF5 push esi
    W32(c.esp + 0x38u, c.edx);  // 007A3BF6 mov [esp+0x38], edx
    CallAt(c, R32(0x922558u), 0x007A3C00);  // 007A3BFA call [0x00922558]
    Push(c, 0x2F89DFA3u);  // 007A3C00 push 0x2F89DFA3
    Push(c, c.edi);  // 007A3C05 push edi
    CallAt(c, R32(0x9221A4u), 0x007A3C0C);  // 007A3C06 call [0x009221A4]
    c.esp = c.esp + 0x28u;  // 007A3C0C add esp, 0x28
    c.eax = 0x6EE43305u;  // 007A3C0F mov eax, 0x6EE43305
    Push(c, c.eax);  // 007A3C14 push eax
    Push(c, c.ecx);  // 007A3C15 push ecx
    c.eax = c.esp;  // 007A3C16 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 007A3C18 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 007A3C1C mov [eax], edi
    CallAt(c, 0x0011E570, 0x007A3C23);  // 007A3C1E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007A3C23 add esp, 0x08
    c.edi = Pop(c);  // 007A3C26 pop edi
    c.esi = Pop(c);  // 007A3C27 pop esi
    c.ebp = Pop(c);  // 007A3C28 pop ebp
    c.ebx = Pop(c);  // 007A3C29 pop ebx
    c.esp = c.esp + 0x18u;  // 007A3C2A add esp, 0x18
    return Ret(c);  // 007A3C2D ret
}

// BroLvl_drageeth_LevelScript_dragons_teeth_InternalMain_WaitLoop_7A7EA9 (007A7EA9): a piece of LevelScript_dragons_teeth_InternalMain (+0xB49); the texts BG_Drag_Snow1; calls DynArray_Resize, BroLvl_dragons_teeth_HandleSkipto, BroLvl_drageeth_RunOn_7A71B0, Scr_Wait, ScriptString_FromText, BroScr_PlayLevelMusic; the script interface's 0x922C5C, 0x922DF4, 0x922928, 0x92216C; a loop
void BroLvl_drageeth_LevelScript_dragons_teeth_InternalMain_WaitLoop_7A7EA9(X86Context& c) {
    c.esp = c.esp;  // 007A7EA9 lea esp, [esp]
loc_007A7EB0:
    c.edi = c.eax + 0x8FCu;  // 007A7EB0 lea edi, [eax+0x8FC]
    c.eax = R32(c.edi + 0x8u);  // 007A7EB6 mov eax, [edi+0x08]
    c.ebx = c.esi - 0x1u;  // 007A7EB9 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 007A7EBE jb 0x007A7ECC
        c.edx = c.esi + 0x3u;  // 007A7EC0 lea edx, [esi+0x03]
        Push(c, c.edx);  // 007A7EC3 push edx
        Push(c, c.esi);  // 007A7EC4 push esi
        c.ecx = c.edi;  // 007A7EC5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x007A7ECC);  // 007A7EC7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 007A7ECC mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 007A7ECE add eax, ebp
    c.eax = R32(c.eax);  // 007A7ED0 mov eax, [eax]
    Push(c, 0x3F000000u);  // 007A7ED2 push 0x3F000000
    Push(c, c.eax);  // 007A7ED7 push eax
    CallAt(c, R32(0x922C5Cu), 0x007A7EDE);  // 007A7ED8 call [0x00922C5C]
    c.edi = R32(0x9220D8u);  // 007A7EDE mov edi, [0x009220D8]
    c.eax = R32(c.edi + 0x904u);  // 007A7EE4 mov eax, [edi+0x904]
    c.edi = c.edi + 0x8FCu;  // 007A7EEA add edi, 0x8FC
    c.esp = c.esp + 0x8u;  // 007A7EF0 add esp, 0x08
    if (c.ebx >= c.eax) {  // 007A7EF5 jb 0x007A7F03
        c.ecx = c.esi + 0x3u;  // 007A7EF7 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 007A7EFA push ecx
        Push(c, c.esi);  // 007A7EFB push esi
        c.ecx = c.edi;  // 007A7EFC mov ecx, edi
        CallAt(c, 0x00015A90, 0x007A7F03);  // 007A7EFE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 007A7F03 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 007A7F05 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 007A7F08 add eax, ebp
    Push(c, 0x41200000u);  // 007A7F0A push 0x41200000
    Push(c, c.edx);  // 007A7F0F push edx
    CallAt(c, R32(0x922DF4u), 0x007A7F16);  // 007A7F10 call [0x00922DF4]
    c.eax = R32(0x9220D8u);  // 007A7F16 mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x904u);  // 007A7F1B mov edx, [eax+0x904]
    c.esp = c.esp + 0x8u;  // 007A7F21 add esp, 0x08
    c.esi = c.esi + 1u;  // 007A7F24 inc esi
    c.ecx = c.esi - 0x1u;  // 007A7F25 lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 007A7F28 add ebp, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_007A7EB0;  // 007A7F2D jl 0x007A7EB0
    c.edx = c.esp + 0x13u;  // 007A7F2F lea edx, [esp+0x13]
    Push(c, c.edx);  // 007A7F33 push edx
    W32(c.eax + 0x18Cu, 0x794FE0u);  // 007A7F34 mov dword ptr [eax+0x18C], 0x794FE0
    CallAt(c, 0x007A6D80, 0x007A7F43);  // 007A7F3E call 0x007A6D80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007A7F43 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007A7F45 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_007A8087;  // 007A7F4A jnz 0x007A8087
    c.eax = R32(0x9220D8u);  // 007A7F50 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007A7F57 jz 0x007A7F5E
        c.eax = c.eax + 0x4u;  // 007A7F59 add eax, 0x04
        goto loc_007A7F60;  // 007A7F5C jmp 0x007A7F60
    }
    c.eax = 0u;  // 007A7F5E xor eax, eax
loc_007A7F60:
    c.esi = R32(c.eax);  // 007A7F60 mov esi, [eax]
    Push(c, 0xCu);  // 007A7F62 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A7F6A);  // 007A7F64 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A7F6A add esp, 0x04
    if (c.eax != 0) {  // 007A7F6F jz 0x007A7F83
        W32(c.eax, 0x7F5BA0u);  // 007A7F71 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79E0B0u);  // 007A7F77 mov dword ptr [eax+0x04], 0x79E0B0
        W32(c.eax + 0x8u, c.esi);  // 007A7F7E mov [eax+0x08], esi
        goto loc_007A7F85;  // 007A7F81 jmp 0x007A7F85
    }
    c.eax = 0u;  // 007A7F83 xor eax, eax
loc_007A7F85:
    Push(c, 0x0u);  // 007A7F85 push 0x00
    Push(c, c.eax);  // 007A7F87 push eax
    Push(c, c.esi);  // 007A7F88 push esi
    Push(c, 0x0u);  // 007A7F89 push 0x00
    Push(c, 0x0u);  // 007A7F8B push 0x00
    Push(c, 0x0u);  // 007A7F8D push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A7F95);  // 007A7F8F call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A7F95 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A7F9A add esp, 0x18
    if (c.eax != 0) {  // 007A7F9F jz 0x007A7FA6
        c.eax = c.eax + 0x4u;  // 007A7FA1 add eax, 0x04
        goto loc_007A7FA8;  // 007A7FA4 jmp 0x007A7FA8
    }
    c.eax = 0u;  // 007A7FA6 xor eax, eax
loc_007A7FA8:
    c.esi = R32(c.eax);  // 007A7FA8 mov esi, [eax]
    Push(c, 0xCu);  // 007A7FAA push 0x0C
    CallAt(c, R32(0x922928u), 0x007A7FB2);  // 007A7FAC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A7FB2 add esp, 0x04
    if (c.eax != 0) {  // 007A7FB7 jz 0x007A7FCB
        W32(c.eax, 0x7F5BA0u);  // 007A7FB9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7958D0u);  // 007A7FBF mov dword ptr [eax+0x04], 0x7958D0
        W32(c.eax + 0x8u, c.esi);  // 007A7FC6 mov [eax+0x08], esi
        goto loc_007A7FCD;  // 007A7FC9 jmp 0x007A7FCD
    }
    c.eax = 0u;  // 007A7FCB xor eax, eax
loc_007A7FCD:
    Push(c, 0x0u);  // 007A7FCD push 0x00
    Push(c, c.eax);  // 007A7FCF push eax
    Push(c, c.esi);  // 007A7FD0 push esi
    Push(c, 0x0u);  // 007A7FD1 push 0x00
    Push(c, 0x0u);  // 007A7FD3 push 0x00
    Push(c, 0x0u);  // 007A7FD5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A7FDD);  // 007A7FD7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A7FDD add esp, 0x18
    CallAt(c, 0x007A71B0, 0x007A7FE5);  // 007A7FE0 call 0x007A71B0
    c.eax = R32(0x9220D8u);  // 007A7FE5 mov eax, [0x009220D8]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x844u)));  // 007A7FEA mov cl, byte ptr [eax+0x844]
    if ((c.ecx & 0xFF) != 0) goto loc_007A8055;  // 007A7FF2 jnz 0x007A8055
    LoadSS(c, 0, R32(0x83EB20u));  // 007A7FF4 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x5ACu, c.xmm[0].u[0]);  // 007A7FFC movss [eax+0x5AC], xmm0
    c.eax = R32(0x9220D8u);  // 007A8004 mov eax, [0x009220D8]
    c.esi = R32(c.eax + 0x4u);  // 007A8009 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 007A800C push 0x0C
    CallAt(c, R32(0x922928u), 0x007A8014);  // 007A800E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A8014 add esp, 0x04
    if (c.eax != 0) {  // 007A8019 jz 0x007A802D
        W32(c.eax, 0x7F5BA0u);  // 007A801B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79A2C0u);  // 007A8021 mov dword ptr [eax+0x04], 0x79A2C0
        W32(c.eax + 0x8u, c.esi);  // 007A8028 mov [eax+0x08], esi
        goto loc_007A802F;  // 007A802B jmp 0x007A802F
    }
    c.eax = 0u;  // 007A802D xor eax, eax
loc_007A802F:
    Push(c, 0x0u);  // 007A802F push 0x00
    Push(c, c.eax);  // 007A8031 push eax
    Push(c, c.esi);  // 007A8032 push esi
    Push(c, 0x0u);  // 007A8033 push 0x00
    Push(c, 0x0u);  // 007A8035 push 0x00
    Push(c, 0x0u);  // 007A8037 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A803F);  // 007A8039 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A803F add esp, 0x18
    c.ecx = R32(c.esp + 0x34u);  // 007A8042 mov ecx, [esp+0x34]
    W32(c.fs_base, c.ecx);  // 007A8046 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 007A804D pop edi
    c.esi = Pop(c);  // 007A804E pop esi
    c.ebp = Pop(c);  // 007A804F pop ebp
    c.ebx = Pop(c);  // 007A8050 pop ebx
    c.esp = c.esp + 0x30u;  // 007A8051 add esp, 0x30
    return Ret(c);  // 007A8054 ret
loc_007A8055:
    Push(c, 0x3F800000u);  // 007A8055 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007A805F);  // 007A805A call 0x0011E4F0
    c.ecx = c.esp;  // 007A805F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A8061 mov [esp+0x28], esp
    Push(c, 0x822584u);  // 007A8065 push 0x822584
    CallAt(c, 0x0011EB50, 0x007A806F);  // 007A806A call 0x0011EB50
    CallAt(c, 0x00182670, 0x007A8074);  // 007A806F call 0x00182670
    c.ecx = R32(0x9220D8u);  // 007A8074 mov ecx, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 007A807A add esp, 0x04
    W32(c.ecx + 0x8E0u, 0x0u);  // 007A807D mov dword ptr [ecx+0x8E0], 0x00
loc_007A8087:
    c.ecx = R32(c.esp + 0x34u);  // 007A8087 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 007A808B pop edi
    c.esi = Pop(c);  // 007A808C pop esi
    c.ebp = Pop(c);  // 007A808D pop ebp
    W32(c.fs_base, c.ecx);  // 007A808E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A8095 pop ebx
    c.esp = c.esp + 0x30u;  // 007A8096 add esp, 0x30
    return Ret(c);  // 007A8099 ret
}

// BroLvl_drageeth_WaitTill_79C730 (0079C730): the texts Event15_drones_start, event15_drones; calls ScriptString_FromText, ScriptString_Copy, BroLvl_drageeth_CopyEntArrayA, Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS, Scr_WaitTill, Scr_SetArgFlags, Scr_Free, ScriptString_Release; the script interface's 0x922928, 0x92216C; an SEH frame (the same code as BroLvl_drageeth_WaitTill_798810, 0x00798810, of DRAGEETH)
void BroLvl_drageeth_WaitTill_79C730(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0079C730 push 0xFFFFFFFF
    Push(c, 0x36AA36u);  // 0079C732 push 0x36AA36
    c.eax = R32(c.fs_base);  // 0079C737 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079C73D push eax
    W32(c.fs_base, c.esp);  // 0079C73E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0079C745 sub esp, 0x30
    Push(c, c.ebx);  // 0079C748 push ebx
    Push(c, c.esi);  // 0079C749 push esi
    Push(c, 0x822EF0u);  // 0079C74A push 0x822EF0
    c.ecx = c.esp + 0x10u;  // 0079C74F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0079C758);  // 0079C753 call 0x0011EB50
    c.ebx = 0u;  // 0079C758 xor ebx, ebx
    Push(c, 0x822844u);  // 0079C75A push 0x822844
    c.ecx = c.esp + 0x14u;  // 0079C75F lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 0079C763 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0079C76C);  // 0079C767 call 0x0011EB50
    c.eax = 0xD786B4Cu;  // 0079C76C mov eax, 0xD786B4C
    Push(c, c.eax);  // 0079C771 push eax
    Push(c, c.ecx);  // 0079C772 push ecx
    c.eax = c.esp + 0x14u;  // 0079C773 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0079C777 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0079C779 mov [esp+0x2C], esp
    Push(c, c.eax);  // 0079C77D push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0079C77E mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D5E0, 0x0079C788);  // 0079C783 call 0x0011D5E0
    c.ecx = c.esp + 0x34u;  // 0079C788 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0079C78C push ecx
    CallAt(c, 0x00797DF0, 0x0079C792);  // 0079C78D call 0x00797DF0
    c.esp = c.esp + 0xCu;  // 0079C792 add esp, 0x0C
    c.eax = R32(0x9220D8u);  // 0079C795 mov eax, [0x009220D8]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0079C79C mov byte ptr [esp+0x40], 0x02
    if (ua != ub) {  // 0079C7A1 jz 0x0079C7A8
        c.ecx = c.eax + 0x4u;  // 0079C7A3 lea ecx, [eax+0x04]
        goto loc_0079C7AA;  // 0079C7A6 jmp 0x0079C7AA
    }
    c.ecx = 0u;  // 0079C7A8 xor ecx, ecx
loc_0079C7AA:
    LoadSS(c, 0, R32(0x83EC84u));  // 0079C7AA movss xmm0, dword ptr [0x0083EC84]
    c.edx = c.esp + 0xBu;  // 0079C7B2 lea edx, [esp+0x0B]
    Push(c, c.edx);  // 0079C7B6 push edx
    c.eax = c.esp + 0x18u;  // 0079C7B7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079C7BB push eax
    c.edx = c.esp + 0x20u;  // 0079C7BC lea edx, [esp+0x20]
    Push(c, c.edx);  // 0079C7C0 push edx
    c.eax = c.esp + 0x28u;  // 0079C7C1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0079C7C5 push eax
    c.edx = c.esp + 0x30u;  // 0079C7C6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0079C7CA push edx
    c.eax = c.esp + 0x38u;  // 0079C7CB lea eax, [esp+0x38]
    Push(c, c.eax);  // 0079C7CF push eax
    c.edx = c.esp + 0x28u;  // 0079C7D0 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0079C7D4 push edx
    c.eax = c.esp + 0x48u;  // 0079C7D5 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0079C7D9 push eax
    Push(c, c.ecx);  // 0079C7DA push ecx
    c.ecx = R32(c.ecx);  // 0079C7DB mov ecx, [ecx]
    c.eax = c.esp;  // 0079C7DD mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0079C7DF mov [esp+0x4C], esp
    Push(c, 0x171F80u);  // 0079C7E3 push 0x171F80
    Push(c, c.ebx);  // 0079C7E8 push ebx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0079C7E9 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 0079C7EF movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebx);  // 0079C7F7 push ebx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0079C7F8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0079C7FE movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0079C804 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebx);  // 0079C80C push ebx
    Push(c, c.ebx);  // 0079C80D push ebx
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 0079C80E mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0079C812 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 0079C818 mov [esp+0x5C], ebx
    W32(c.eax, c.ecx);  // 0079C81C mov [eax], ecx
    CallAt(c, 0x0052DCA0, 0x0079C823);  // 0079C81E call 0x0052DCA0
    c.eax = R32(0x9220D8u);  // 0079C823 mov eax, [0x009220D8]
    c.esp = c.esp + 0x38u;  // 0079C828 add esp, 0x38
    if (c.eax != c.ebx) {  // 0079C82D jz 0x0079C834
        c.ecx = c.eax + 0x4u;  // 0079C82F lea ecx, [eax+0x04]
        goto loc_0079C836;  // 0079C832 jmp 0x0079C836
    }
    c.ecx = 0u;  // 0079C834 xor ecx, ecx
loc_0079C836:
    c.edx = R32(c.ecx);  // 0079C836 mov edx, [ecx]
    c.eax = 0x6D786BBDu;  // 0079C838 mov eax, 0x6D786BBD
    Push(c, c.eax);  // 0079C83D push eax
    Push(c, c.ecx);  // 0079C83E push ecx
    c.eax = c.esp;  // 0079C83F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0079C841 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 0079C845 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0079C84C);  // 0079C847 call 0x0011E570
    c.eax = R32(0x9220D8u);  // 0079C84C mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079C851 add esp, 0x08
    if (c.eax != c.ebx) {  // 0079C856 jz 0x0079C85D
        c.eax = c.eax + 0x4u;  // 0079C858 add eax, 0x04
        goto loc_0079C85F;  // 0079C85B jmp 0x0079C85F
    }
    c.eax = 0u;  // 0079C85D xor eax, eax
loc_0079C85F:
    c.esi = R32(c.eax);  // 0079C85F mov esi, [eax]
    Push(c, 0xCu);  // 0079C861 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079C869);  // 0079C863 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079C869 add esp, 0x04
    if (c.eax != c.ebx) {  // 0079C86E jz 0x0079C882
        W32(c.eax, 0x7F5BA0u);  // 0079C870 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7989F0u);  // 0079C876 mov dword ptr [eax+0x04], 0x7989F0
        W32(c.eax + 0x8u, c.esi);  // 0079C87D mov [eax+0x08], esi
        goto loc_0079C884;  // 0079C880 jmp 0x0079C884
    }
    c.eax = 0u;  // 0079C882 xor eax, eax
loc_0079C884:
    Push(c, c.ebx);  // 0079C884 push ebx
    Push(c, c.eax);  // 0079C885 push eax
    Push(c, c.esi);  // 0079C886 push esi
    Push(c, c.ebx);  // 0079C887 push ebx
    Push(c, c.ebx);  // 0079C888 push ebx
    Push(c, c.ebx);  // 0079C889 push ebx
    CallAt(c, R32(0x92216Cu), 0x0079C890);  // 0079C88A call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079C890 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079C895 add esp, 0x18
    if (c.eax != c.ebx) {  // 0079C89A jz 0x0079C8A1
        c.esi = c.eax + 0x4u;  // 0079C89C lea esi, [eax+0x04]
        goto loc_0079C8A3;  // 0079C89F jmp 0x0079C8A3
    }
    c.esi = 0u;  // 0079C8A1 xor esi, esi
loc_0079C8A3:
    Push(c, c.ecx);  // 0079C8A3 push ecx
    c.eax = c.esp + 0x10u;  // 0079C8A4 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 0079C8A8 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0079C8AA mov [esp+0x2C], esp
    Push(c, c.eax);  // 0079C8AE push eax
    CallAt(c, 0x0011D5E0, 0x0079C8B4);  // 0079C8AF call 0x0011D5E0
    Push(c, c.ecx);  // 0079C8B4 push ecx
    c.ecx = R32(c.esi);  // 0079C8B5 mov ecx, [esi]
    c.eax = c.esp;  // 0079C8B7 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0079C8B9 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0079C8BD mov [eax], ecx
    CallAt(c, 0x00135ED0, 0x0079C8C4);  // 0079C8BF call 0x00135ED0
    c.eax = R32(c.esp + 0x34u);  // 0079C8C4 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 0079C8C8 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0079C8CD mov byte ptr [esp+0x40], 0x01
    if (ua != ub) {  // 0079C8D2 jz 0x0079C8DD
        Push(c, c.eax);  // 0079C8D4 push eax
        CallAt(c, 0x002F5E10, 0x0079C8DA);  // 0079C8D5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0079C8DA add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 0079C8DD lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0079C8E1 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0079C8EA);  // 0079C8E5 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0079C8EA lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0079C8EE mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079C8FB);  // 0079C8F6 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0079C8FB mov ecx, [esp+0x38]
    c.esi = Pop(c);  // 0079C8FF pop esi
    W32(c.fs_base, c.ecx);  // 0079C900 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079C907 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0079C908 add esp, 0x3C
    return Ret(c);  // 0079C90B ret
}

// BroLvl_drageeth_WaitTillLoop_7A2D20 (007A2D20): calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, Scr_WaitTill; the script interface's 0x922188, 0x92222C, 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_tunisia_WaitTillLoop_4DBE60, 0x004DBE60, of TUNISIA)
void BroLvl_drageeth_WaitTillLoop_7A2D20(X86Context& c) {
    c.esp = c.esp - 0x58u;  // 007A2D20 sub esp, 0x58
    Push(c, c.ebx);  // 007A2D23 push ebx
    Push(c, c.ebp);  // 007A2D24 push ebp
    Push(c, c.esi);  // 007A2D25 push esi
    c.esi = R32(c.esp + 0x68u);  // 007A2D26 mov esi, [esp+0x68]
    Push(c, c.edi);  // 007A2D2A push edi
    Push(c, 0x6730AE8u);  // 007A2D2B push 0x6730AE8
    Push(c, c.esi);  // 007A2D30 push esi
    CallAt(c, R32(0x922188u), 0x007A2D37);  // 007A2D31 call [0x00922188]
    c.eax = R32(c.esp + 0x78u);  // 007A2D37 mov eax, [esp+0x78]
    Push(c, 0xA79D83C5u);  // 007A2D3B push 0xA79D83C5
    Push(c, c.eax);  // 007A2D40 push eax
    CallAt(c, R32(0x922188u), 0x007A2D47);  // 007A2D41 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 007A2D47 add esp, 0x10
    c.ebx = c.ebx;  // 007A2D4A lea ebx, [ebx]
loc_007A2D50:
    Push(c, 0x64u);  // 007A2D50 push 0x64
    CallAt(c, R32(0x92222Cu), 0x007A2D58);  // 007A2D52 call [0x0092222C]
    c.ecx = 0u;  // 007A2D58 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) <= int32_t(0x5Fu)) ? 1u : 0u);  // 007A2D5D setle cl
    Push(c, c.esi);  // 007A2D60 push esi
    c.ecx = c.ecx - 1u;  // 007A2D61 dec ecx
    c.ecx = c.ecx & 0xEF103E23u;  // 007A2D62 and ecx, 0xEF103E23
    c.ecx = c.ecx + 0x351DE5u;  // 007A2D68 add ecx, 0x351DE5
    c.ebp = c.ecx;  // 007A2D6E mov ebp, ecx
    W32(c.esp + 0x18u, c.ebp);  // 007A2D70 mov [esp+0x18], ebp
    CallAt(c, 0x0011DB20, 0x007A2D79);  // 007A2D74 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 007A2D79 add esp, 0x08
    if (c.eax == 0) {  // 007A2D7E jnz 0x007A2D85
        c.eax = 0x922E94u;  // 007A2D80 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007A2D85 push 0xCBA2ABE2
    c.ecx = c.eax;  // 007A2D8A mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007A2D91);  // 007A2D8C call 0x004E9B30
    c.edi = c.eax;  // 007A2D91 mov edi, eax
    c.edx = c.esp + 0x10u;  // 007A2D93 lea edx, [esp+0x10]
    Push(c, c.edx);  // 007A2D97 push edx
    c.eax = c.esp + 0x70u;  // 007A2D98 lea eax, [esp+0x70]
    Push(c, c.eax);  // 007A2D9C push eax
    c.ecx = c.edi;  // 007A2D9D mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007A2DA4);  // 007A2D9F call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 007A2DA4 mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x6Cu);  // 007A2DA7 mov ebx, [esp+0x6C]
    if (c.ebx == c.eax) {  // 007A2DAD jnz 0x007A2DD2
        c.ecx = c.esp + 0x18u;  // 007A2DAF lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 007A2DB3 push ecx
        c.edx = c.esp + 0x2Cu;  // 007A2DB4 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 007A2DB8 push edx
        c.ecx = c.edi;  // 007A2DB9 mov ecx, edi
        W32(c.esp + 0x20u, c.ebp);  // 007A2DBB mov [esp+0x20], ebp
        W32(c.esp + 0x24u, 0x0u);  // 007A2DBF mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x007A2DCC);  // 007A2DC7 call 0x004608A0
        c.ebx = R32(c.eax);  // 007A2DCC mov ebx, [eax]
        W32(c.esp + 0x6Cu, c.ebx);  // 007A2DCE mov [esp+0x6C], ebx
    }
    Push(c, c.esi);  // 007A2DD2 push esi
    CallAt(c, 0x0011DB20, 0x007A2DD8);  // 007A2DD3 call 0x0011DB20
    c.edi = c.eax;  // 007A2DD8 mov edi, eax
    c.esp = c.esp + 0x4u;  // 007A2DDA add esp, 0x04
    if (c.edi == 0) {  // 007A2DDF jnz 0x007A2DE6
        c.edi = 0x922E94u;  // 007A2DE1 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 007A2DE6 push 0x9AF3E4C4
    c.ecx = c.edi;  // 007A2DEB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x007A2DF2);  // 007A2DED call 0x0011DB70
    if (c.eax == 0) {  // 007A2DF4 jnz 0x007A2E03
        Push(c, c.eax);  // 007A2DF6 push eax
        Push(c, 0x9AF3E4C4u);  // 007A2DF7 push 0x9AF3E4C4
        c.ecx = c.edi;  // 007A2DFC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x007A2E03);  // 007A2DFE call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 007A2E03 mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 007A2E06 push esi
    W32(c.eax, c.ecx);  // 007A2E07 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x007A2E0E);  // 007A2E09 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A2E0E add esp, 0x04
    if (c.eax == 0) {  // 007A2E13 jnz 0x007A2E1A
        c.eax = 0x922E94u;  // 007A2E15 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 007A2E1A push 0x1B231515
    c.ecx = c.eax;  // 007A2E1F mov ecx, eax
    CallAt(c, 0x00458DA0, 0x007A2E26);  // 007A2E21 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 007A2E26 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x70u);  // 007A2E2E mov edi, [esp+0x70]
    Push(c, c.eax);  // 007A2E32 push eax
    c.edx = c.esp + 0x3Cu;  // 007A2E33 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 007A2E37 push edx
    Push(c, c.edi);  // 007A2E38 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007A2E39 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 007A2E3F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 007A2E45 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x007A2E51);  // 007A2E4B call [0x00922620]
    c.eax = R32(c.esp + 0x44u);  // 007A2E51 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 007A2E55 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 007A2E59 mov edx, [esp+0x4C]
    Push(c, c.esi);  // 007A2E5D push esi
    W32(c.esp + 0x60u, c.eax);  // 007A2E5E mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.ecx);  // 007A2E62 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 007A2E66 mov [esp+0x68], edx
    CallAt(c, 0x0011DB20, 0x007A2E6F);  // 007A2E6A call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 007A2E6F add esp, 0x10
    if (c.eax == 0) {  // 007A2E74 jnz 0x007A2E7B
        c.eax = 0x922E94u;  // 007A2E76 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 007A2E7B push 0x1B231515
    c.ecx = c.eax;  // 007A2E80 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x007A2E87);  // 007A2E82 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 007A2E87 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 007A2E8F push eax
    c.eax = c.esp + 0x48u;  // 007A2E90 lea eax, [esp+0x48]
    Push(c, c.eax);  // 007A2E94 push eax
    Push(c, c.edi);  // 007A2E95 push edi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 007A2E96 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 007A2E9C movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007A2EA2 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x007A2EAE);  // 007A2EA8 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 007A2EAE mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 007A2EB2 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 007A2EB6 mov eax, [esp+0x58]
    Push(c, c.esi);  // 007A2EBA push esi
    W32(c.esp + 0x6Cu, c.ecx);  // 007A2EBB mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 007A2EBF mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 007A2EC3 mov [esp+0x74], eax
    CallAt(c, 0x0011DB20, 0x007A2ECC);  // 007A2EC7 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 007A2ECC add esp, 0x10
    if (c.eax == 0) {  // 007A2ED1 jnz 0x007A2ED8
        c.eax = 0x922E94u;  // 007A2ED3 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007A2ED8 push 0xCBA2ABE2
    c.ecx = c.eax;  // 007A2EDD mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007A2EE4);  // 007A2EDF call 0x004E9B30
    c.ecx = c.esp + 0x10u;  // 007A2EE4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A2EE8 push ecx
    c.edi = c.eax;  // 007A2EE9 mov edi, eax
    c.edx = c.esp + 0x18u;  // 007A2EEB lea edx, [esp+0x18]
    Push(c, c.edx);  // 007A2EEF push edx
    c.ecx = c.edi;  // 007A2EF0 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007A2EF7);  // 007A2EF2 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 007A2EF7 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 007A2EFA mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 007A2F00 jnz 0x007A2F25
        c.eax = c.esp + 0x20u;  // 007A2F02 lea eax, [esp+0x20]
        Push(c, c.eax);  // 007A2F06 push eax
        c.ecx = c.esp + 0x34u;  // 007A2F07 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 007A2F0B push ecx
        c.ecx = c.edi;  // 007A2F0C mov ecx, edi
        W32(c.esp + 0x28u, c.ebp);  // 007A2F0E mov [esp+0x28], ebp
        W32(c.esp + 0x2Cu, 0x0u);  // 007A2F12 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x007A2F1F);  // 007A2F1A call 0x004608A0
        c.eax = R32(c.eax);  // 007A2F1F mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 007A2F21 mov [esp+0x14], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 007A2F25 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 007A2F28 push eax
    c.edx = c.esp + 0x54u;  // 007A2F29 lea edx, [esp+0x54]
    Push(c, c.edx);  // 007A2F2D push edx
    c.eax = c.esp + 0x64u;  // 007A2F2E lea eax, [esp+0x64]
    Push(c, c.eax);  // 007A2F32 push eax
    Push(c, 0x54E3B2B6u);  // 007A2F33 push 0x54E3B2B6
    Push(c, c.esi);  // 007A2F38 push esi
    CallAt(c, R32(0x9224C0u), 0x007A2F3F);  // 007A2F39 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 007A2F3F add esp, 0x14
    c.eax = 0x54E3B2B6u;  // 007A2F42 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 007A2F47 push eax
    Push(c, c.ecx);  // 007A2F48 push ecx
    c.eax = c.esp;  // 007A2F49 mov eax, esp
    W32(c.eax, c.esi);  // 007A2F4B mov [eax], esi
    CallAt(c, 0x0011E570, 0x007A2F52);  // 007A2F4D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007A2F52 add esp, 0x08
    goto loc_007A2D50;  // 007A2F55 jmp 0x007A2D50
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00790560) { decomp::BroLvl_drageeth_teeth_ShermanFire_Wait_790560(ctx); }
DECOMP_FUNC(00798810) { decomp::BroLvl_drageeth_WaitTill_798810(ctx); }
DECOMP_FUNC(00798B90) { decomp::BroLvl_drageeth_WaitLoop_798B90(ctx); }
DECOMP_FUNC(0079B138) { decomp::BroLvl_drageeth_teeth_anim_AtBridgeBase_WaitTillLoop_79B138(ctx); }
DECOMP_FUNC(007A3A30) { decomp::BroLvl_drageeth_WaitFramesLoop_7A3A30(ctx); }
DECOMP_FUNC(007A7EA9) { decomp::BroLvl_drageeth_LevelScript_dragons_teeth_InternalMain_WaitLoop_7A7EA9(ctx); }
DECOMP_FUNC(0079C730) { decomp::BroLvl_drageeth_WaitTill_79C730(ctx); }
DECOMP_FUNC(007A2D20) { decomp::BroLvl_drageeth_WaitTillLoop_7A2D20(ctx); }
