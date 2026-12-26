// script / TUNISIA mission section, agent 1 round 79: tunisia level script functions (one per code shape; the functions of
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

// BroLvl_tunisia__Event7DestroyKubel_WaitTill_4B6790 (004B6790): a piece of Bro_tunisia3__Event7DestroyKubel (+0x380); the texts TUN_ADDL24_TAN_Panzers, TUN_E07L01_TA1_TheresTheD, TUN_E07L02_TA2_LookAtThat, TUN_E07L03_TA1_AllWeHaveT, TUN_ADDL10_TAN_Moretanks; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x92220C; an SEH frame
void BroLvl_tunisia__Event7DestroyKubel_WaitTill_4B6790(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B6790 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B6796 push 0xFFFFFFFF
    Push(c, 0x34381Cu);  // 004B6798 push 0x34381C
    Push(c, c.eax);  // 004B679D push eax
    c.eax = R32(0x921D6Cu);  // 004B679E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004B67A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B67AA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 004B67AF push esi
    if (ua != 0) {  // 004B67B0 jz 0x004B67B7
        c.ecx = c.eax + 0x4u;  // 004B67B2 lea ecx, [eax+0x04]
        goto loc_004B67B9;  // 004B67B5 jmp 0x004B67B9
    }
    c.ecx = 0u;  // 004B67B7 xor ecx, ecx
loc_004B67B9:
    c.eax = 0x92F49DD0u;  // 004B67B9 mov eax, 0x92F49DD0
    Push(c, c.eax);  // 004B67BE push eax
    Push(c, c.ecx);  // 004B67BF push ecx
    c.ecx = R32(c.ecx);  // 004B67C0 mov ecx, [ecx]
    c.eax = c.esp;  // 004B67C2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004B67C4 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004B67C8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B67CF);  // 004B67CA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B67CF add esp, 0x08
    Push(c, 0x7FD478u);  // 004B67D2 push 0x7FD478
    c.ecx = c.esp + 0x8u;  // 004B67D7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B67E0);  // 004B67DB call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B67E0 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B67E5 push 0x00
    Push(c, 0x0u);  // 004B67E7 push 0x00
    c.edx = c.esp + 0xCu;  // 004B67E9 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004B67ED push edx
    Push(c, c.eax);  // 004B67EE push eax
    W32(c.esp + 0x24u, 0x0u);  // 004B67EF mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x004B67FD);  // 004B67F7 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004B67FD or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 004B6800 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004B6803 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004B6807 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004B6810);  // 004B680B call 0x0011D640
    c.ecx = R32(0x921D6Cu);  // 004B6810 mov ecx, [0x00921D6C]
    if (c.ecx != 0) {  // 004B6818 jz 0x004B681F
        c.ecx = c.ecx + 0x4u;  // 004B681A add ecx, 0x04
        goto loc_004B6821;  // 004B681D jmp 0x004B6821
    }
    c.ecx = 0u;  // 004B681F xor ecx, ecx
loc_004B6821:
    c.eax = 0xF9A6C795u;  // 004B6821 mov eax, 0xF9A6C795
    Push(c, c.eax);  // 004B6826 push eax
    Push(c, c.ecx);  // 004B6827 push ecx
    c.ecx = R32(c.ecx);  // 004B6828 mov ecx, [ecx]
    c.eax = c.esp;  // 004B682A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004B682C mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004B6830 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B6837);  // 004B6832 call 0x0011E570
    c.edx = R32(0x921D6Cu);  // 004B6837 mov edx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004B683D add esp, 0x08
    Push(c, 0x7FD45Cu);  // 004B6840 push 0x7FD45C
    c.ecx = c.esp + 0x8u;  // 004B6845 lea ecx, [esp+0x08]
    W8(c.edx + 0x888u, uint8_t(0x1u));  // 004B6849 mov byte ptr [edx+0x888], 0x01
    CallAt(c, 0x0011EB50, 0x004B6855);  // 004B6850 call 0x0011EB50
    c.ecx = R32(0x921D88u);  // 004B6855 mov ecx, [0x00921D88]
    Push(c, 0x0u);  // 004B685B push 0x00
    Push(c, 0x2E30FC2Au);  // 004B685D push 0x2E30FC2A
    c.eax = c.esp + 0xCu;  // 004B6862 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004B6866 push eax
    Push(c, c.ecx);  // 004B6867 push ecx
    W32(c.esp + 0x24u, 0x1u);  // 004B6868 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x004B6876);  // 004B6870 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B6876 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004B6879 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004B687D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004B6886);  // 004B6881 call 0x0011D640
    c.edx = R32(0x921D88u);  // 004B6886 mov edx, [0x00921D88]
    c.eax = 0x2E30FC2Au;  // 004B688C mov eax, 0x2E30FC2A
    Push(c, c.eax);  // 004B6891 push eax
    Push(c, c.ecx);  // 004B6892 push ecx
    c.eax = c.esp;  // 004B6893 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004B6895 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004B6899 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004B68A0);  // 004B689B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B68A0 add esp, 0x08
    Push(c, 0x7FD440u);  // 004B68A3 push 0x7FD440
    c.ecx = c.esp + 0x8u;  // 004B68A8 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B68B1);  // 004B68AC call 0x0011EB50
    c.ecx = R32(0x921D88u);  // 004B68B1 mov ecx, [0x00921D88]
    Push(c, 0x0u);  // 004B68B7 push 0x00
    Push(c, 0x41CEA273u);  // 004B68B9 push 0x41CEA273
    c.eax = c.esp + 0xCu;  // 004B68BE lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004B68C2 push eax
    Push(c, c.ecx);  // 004B68C3 push ecx
    W32(c.esp + 0x24u, 0x2u);  // 004B68C4 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x004B68D2);  // 004B68CC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B68D2 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004B68D5 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004B68D9 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004B68E2);  // 004B68DD call 0x0011D640
    c.edx = R32(0x921D88u);  // 004B68E2 mov edx, [0x00921D88]
    c.eax = 0x41CEA273u;  // 004B68E8 mov eax, 0x41CEA273
    Push(c, c.eax);  // 004B68ED push eax
    Push(c, c.ecx);  // 004B68EE push ecx
    c.eax = c.esp;  // 004B68EF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004B68F1 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004B68F5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004B68FC);  // 004B68F7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B68FC add esp, 0x08
    Push(c, 0x7FD424u);  // 004B68FF push 0x7FD424
    c.ecx = c.esp + 0x8u;  // 004B6904 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B690D);  // 004B6908 call 0x0011EB50
    c.ecx = R32(0x921D88u);  // 004B690D mov ecx, [0x00921D88]
    Push(c, 0x0u);  // 004B6913 push 0x00
    Push(c, 0x953458Eu);  // 004B6915 push 0x953458E
    c.eax = c.esp + 0xCu;  // 004B691A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004B691E push eax
    Push(c, c.ecx);  // 004B691F push ecx
    W32(c.esp + 0x24u, 0x3u);  // 004B6920 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x004B692E);  // 004B6928 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B692E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004B6931 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004B6935 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004B693E);  // 004B6939 call 0x0011D640
    c.eax = 0x953458Eu;  // 004B693E mov eax, 0x953458E
    Push(c, c.eax);  // 004B6943 push eax
    Push(c, c.ecx);  // 004B6944 push ecx
    W32(c.esp + 0xCu, c.esp);  // 004B6945 mov [esp+0x0C], esp
    c.edx = R32(0x921D88u);  // 004B6949 mov edx, [0x00921D88]
    c.eax = c.esp;  // 004B694F mov eax, esp
    W32(c.eax, c.edx);  // 004B6951 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004B6958);  // 004B6953 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004B6958 mov eax, [0x00921D6C]
    W8(c.eax + 0x888u, uint8_t(0x0u));  // 004B695D mov byte ptr [eax+0x888], 0x00
    c.eax = R32(0x921D6Cu);  // 004B6964 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004B6969 add esp, 0x08
    if (c.eax != 0) {  // 004B696E jz 0x004B6975
        c.eax = c.eax + 0x4u;  // 004B6970 add eax, 0x04
        goto loc_004B6977;  // 004B6973 jmp 0x004B6977
    }
    c.eax = 0u;  // 004B6975 xor eax, eax
loc_004B6977:
    c.edx = R32(c.eax);  // 004B6977 mov edx, [eax]
    c.ecx = 0xF8A4BF12u;  // 004B6979 mov ecx, 0xF8A4BF12
    Push(c, c.ecx);  // 004B697E push ecx
    Push(c, c.ecx);  // 004B697F push ecx
    c.ecx = c.esp;  // 004B6980 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004B6982 mov [esp+0x0C], esp
    W32(c.ecx, c.edx);  // 004B6986 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x004B698D);  // 004B6988 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B698D add esp, 0x08
    Push(c, 0x7FD408u);  // 004B6990 push 0x7FD408
    c.ecx = c.esp + 0xCu;  // 004B6995 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B699E);  // 004B6999 call 0x0011EB50
    c.ecx = R32(0x921D88u);  // 004B699E mov ecx, [0x00921D88]
    Push(c, 0x0u);  // 004B69A4 push 0x00
    Push(c, 0x0u);  // 004B69A6 push 0x00
    c.eax = c.esp + 0x10u;  // 004B69A8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004B69AC push eax
    Push(c, c.ecx);  // 004B69AD push ecx
    W32(c.esp + 0x24u, 0x4u);  // 004B69AE mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x004B69BC);  // 004B69B6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B69BC add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B69BF lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 004B69C3 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004B69CC);  // 004B69C7 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004B69CC mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004B69D0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B69D7 pop esi
    c.esp = c.esp + 0x14u;  // 004B69D8 add esp, 0x14
    return Ret(c);  // 004B69DB ret
}

// BroLvl_tunisia_Event3FlakSuicide_2_WaitTill_4BC9A0 (004BC9A0): the texts event3_flak2_faketarget, targetname, event3_flaksuicide_node; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait, ScrVec_Call22B20, BroLvl_tunisia_RunOn_4B84F0; the script interface's 0x922188, 0x9221C4, 0x922214, 0x922210, 0x922540, 0x922E0C, 0x922D24, 0x922D14, 0x922DF4, 0x9221CC, 0x922688; an SEH frame
void BroLvl_tunisia_Event3FlakSuicide_2_WaitTill_4BC9A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004BC9A0 push 0xFFFFFFFF
    Push(c, 0x343BD8u);  // 004BC9A2 push 0x343BD8
    c.eax = R32(c.fs_base);  // 004BC9A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BC9AD push eax
    W32(c.fs_base, c.esp);  // 004BC9AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004BC9B5 sub esp, 0x18
    Push(c, c.esi);  // 004BC9B8 push esi
    c.esi = R32(c.esp + 0x2Cu);  // 004BC9B9 mov esi, [esp+0x2C]
    Push(c, c.edi);  // 004BC9BD push edi
    Push(c, 0x6730AE8u);  // 004BC9BE push 0x6730AE8
    Push(c, c.esi);  // 004BC9C3 push esi
    CallAt(c, R32(0x922188u), 0x004BC9CA);  // 004BC9C4 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004BC9CA add esp, 0x08
    Push(c, 0x7FDB60u);  // 004BC9CD push 0x7FDB60
    c.ecx = c.esp + 0xCu;  // 004BC9D2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004BC9DB);  // 004BC9D6 call 0x0011EB50
    Push(c, 0x0u);  // 004BC9DB push 0x00
    Push(c, 0x0u);  // 004BC9DD push 0x00
    Push(c, 0x0u);  // 004BC9DF push 0x00
    c.eax = c.esp + 0x14u;  // 004BC9E1 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004BC9E5 push 0xD786B4C
    Push(c, c.eax);  // 004BC9EA push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 004BC9EB mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BC9F9);  // 004BC9F3 call [0x009221C4]
    c.edi = c.eax;  // 004BC9F9 mov edi, eax
    c.esp = c.esp + 0x14u;  // 004BC9FB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004BC9FE lea ecx, [esp+0x08]
    W32(c.esp + 0x10u, c.edi);  // 004BCA02 mov [esp+0x10], edi
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004BCA06 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BCA13);  // 004BCA0E call 0x0011D640
    Push(c, c.edi);  // 004BCA13 push edi
    CallAt(c, R32(0x922214u), 0x004BCA1A);  // 004BCA14 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BCA1A add esp, 0x04
    if (c.eax == 0) goto loc_004BCBA7;  // 004BCA1F jz 0x004BCBA7
    c.eax = R32(0x921D6Cu);  // 004BCA25 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004BCA2C jz 0x004BCA33
        c.ecx = c.eax + 0x4u;  // 004BCA2E lea ecx, [eax+0x04]
        goto loc_004BCA35;  // 004BCA31 jmp 0x004BCA35
    }
    c.ecx = 0u;  // 004BCA33 xor ecx, ecx
loc_004BCA35:
    c.eax = 0x22C35715u;  // 004BCA35 mov eax, 0x22C35715
    Push(c, c.eax);  // 004BCA3A push eax
    Push(c, c.ecx);  // 004BCA3B push ecx
    c.ecx = R32(c.ecx);  // 004BCA3C mov ecx, [ecx]
    c.eax = c.esp;  // 004BCA3E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004BCA40 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004BCA44 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BCA4B);  // 004BCA46 call 0x0011E570
    c.edx = R32(0x921D6Cu);  // 004BCA4B mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8F4u);  // 004BCA51 mov eax, [edx+0x8F4]
    Push(c, c.eax);  // 004BCA57 push eax
    CallAt(c, R32(0x922210u), 0x004BCA5E);  // 004BCA58 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 004BCA5E add esp, 0x0C
    if (c.eax == 0) {  // 004BCA63 jnz 0x004BCA80
        Push(c, c.esi);  // 004BCA65 push esi
        CallAt(c, R32(0x922540u), 0x004BCA6C);  // 004BCA66 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004BCA6C add esp, 0x04
        c.ecx = R32(c.esp + 0x20u);  // 004BCA6F mov ecx, [esp+0x20]
        W32(c.fs_base, c.ecx);  // 004BCA73 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 004BCA7A pop edi
        c.esi = Pop(c);  // 004BCA7B pop esi
        c.esp = c.esp + 0x24u;  // 004BCA7C add esp, 0x24
        return Ret(c);  // 004BCA7F ret
    }
    Push(c, 0x40400000u);  // 004BCA80 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004BCA8A);  // 004BCA85 call 0x0011E4F0
    Push(c, 0x1u);  // 004BCA8A push 0x01
    Push(c, c.esi);  // 004BCA8C push esi
    CallAt(c, R32(0x922E0Cu), 0x004BCA93);  // 004BCA8D call [0x00922E0C]
    Push(c, 0x0u);  // 004BCA93 push 0x00
    Push(c, c.esi);  // 004BCA95 push esi
    CallAt(c, R32(0x922D24u), 0x004BCA9C);  // 004BCA96 call [0x00922D24]
    Push(c, 0x1u);  // 004BCA9C push 0x01
    Push(c, c.esi);  // 004BCA9E push esi
    CallAt(c, R32(0x922D14u), 0x004BCAA5);  // 004BCA9F call [0x00922D14]
    Push(c, 0x42C00000u);  // 004BCAA5 push 0x42C00000
    Push(c, c.esi);  // 004BCAAA push esi
    CallAt(c, R32(0x922DF4u), 0x004BCAB1);  // 004BCAAB call [0x00922DF4]
    c.esp = c.esp + 0x24u;  // 004BCAB1 add esp, 0x24
    Push(c, 0x82DDA8u);  // 004BCAB4 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004BCAB9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BCAC2);  // 004BCABD call 0x0011EB50
    Push(c, 0x7FDB48u);  // 004BCAC2 push 0x7FDB48
    c.ecx = c.esp + 0xCu;  // 004BCAC7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, 0x1u);  // 004BCACB mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x004BCAD8);  // 004BCAD3 call 0x0011EB50
    Push(c, 0x0u);  // 004BCAD8 push 0x00
    Push(c, 0x0u);  // 004BCADA push 0x00
    c.eax = c.esp + 0x14u;  // 004BCADC lea eax, [esp+0x14]
    Push(c, c.eax);  // 004BCAE0 push eax
    c.ecx = c.esp + 0x14u;  // 004BCAE1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004BCAE5 push ecx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 004BCAE6 mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221CCu), 0x004BCAF1);  // 004BCAEB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004BCAF1 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x30u, c.eax);  // 004BCAF7 mov [esp+0x30], eax
    if (ua == ub) {  // 004BCAFB jnz 0x004BCB05
        W32(c.esp + 0x30u, 0x0u);  // 004BCAFD mov dword ptr [esp+0x30], 0x00
    }
    c.ecx = c.esp + 0x8u;  // 004BCB05 lea ecx, [esp+0x08]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 004BCB09 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x004BCB13);  // 004BCB0E call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004BCB13 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004BCB17 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BCB24);  // 004BCB1F call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 004BCB24 mov eax, [esp+0x30]
    if (c.eax == 0) goto loc_004BCBA7;  // 004BCB2A jz 0x004BCBA7
    if (c.eax == 0xFFFFFFFFu) goto loc_004BCBA7;  // 004BCB2F jz 0x004BCBA7
    c.edx = c.esp + 0x30u;  // 004BCB31 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004BCB35 push edx
    Push(c, c.esi);  // 004BCB36 push esi
    CallAt(c, R32(0x922688u), 0x004BCB3D);  // 004BCB37 call [0x00922688]
    c.eax = R32(0x921D6Cu);  // 004BCB3D mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BCB42 add esp, 0x08
    if (c.eax != 0) {  // 004BCB47 jz 0x004BCB4E
        c.ecx = c.eax + 0x4u;  // 004BCB49 lea ecx, [eax+0x04]
        goto loc_004BCB50;  // 004BCB4C jmp 0x004BCB50
    }
    c.ecx = 0u;  // 004BCB4E xor ecx, ecx
loc_004BCB50:
    c.eax = 0xC3EC9C1Au;  // 004BCB50 mov eax, 0xC3EC9C1A
    Push(c, c.eax);  // 004BCB55 push eax
    Push(c, c.ecx);  // 004BCB56 push ecx
    c.ecx = R32(c.ecx);  // 004BCB57 mov ecx, [ecx]
    c.eax = c.esp;  // 004BCB59 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004BCB5B mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004BCB5F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BCB66);  // 004BCB61 call 0x0011E570
    Push(c, 0x3E99999Au);  // 004BCB66 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004BCB70);  // 004BCB6B call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004BCB70 add esp, 0x0C
    c.edx = c.esp + 0x14u;  // 004BCB73 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004BCB77 push edx
    c.ecx = c.esp + 0x14u;  // 004BCB78 lea ecx, [esp+0x14]
    CallAt(c, 0x00119DA0, 0x004BCB81);  // 004BCB7C call 0x00119DA0
    c.edx = R32(c.eax);  // 004BCB81 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 004BCB83 sub esp, 0x0C
    c.ecx = c.esp;  // 004BCB86 mov ecx, esp
    W32(c.ecx, c.edx);  // 004BCB88 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004BCB8A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004BCB8D mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004BCB90 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 004BCB93 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 004BCB94 mov [ecx+0x08], eax
    c.eax = c.esp;  // 004BCB97 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004BCB99 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004BCB9D mov [eax], esi
    CallAt(c, 0x004B84F0, 0x004BCBA4);  // 004BCB9F call 0x004B84F0
    c.esp = c.esp + 0x10u;  // 004BCBA4 add esp, 0x10
loc_004BCBA7:
    c.ecx = R32(c.esp + 0x20u);  // 004BCBA7 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004BCBAB pop edi
    W32(c.fs_base, c.ecx);  // 004BCBAC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BCBB3 pop esi
    c.esp = c.esp + 0x24u;  // 004BCBB4 add esp, 0x24
    return Ret(c);  // 004BCBB7 ret
}

// BroLvl_tunisia__event4_DestroyWestBuildingWallB_WaitLoop_4C23E0 (004C23E0): the texts tunisia2::event4_DestroyWestBuildingWallB, event4_rifleinfantry; calls Scr_HashName, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, BroLvl_tunisia_RunOn_4B84F0, Scr_Wait, BroScr_Exploder, Scr_Free; the script interface's 0x9221C0, 0x922210, 0x922B20; a loop; an SEH frame
void BroLvl_tunisia__event4_DestroyWestBuildingWallB_WaitLoop_4C23E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C23E0 push 0xFFFFFFFF
    Push(c, 0x3441D5u);  // 004C23E2 push 0x3441D5
    c.eax = R32(c.fs_base);  // 004C23E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C23ED push eax
    W32(c.fs_base, c.esp);  // 004C23EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004C23F5 sub esp, 0x28
    Push(c, c.ebx);  // 004C23F8 push ebx
    Push(c, c.ebp);  // 004C23F9 push ebp
    Push(c, c.esi);  // 004C23FA push esi
    Push(c, c.edi);  // 004C23FB push edi
    c.eax = c.esp + 0x10u;  // 004C23FC lea eax, [esp+0x10]
    Push(c, 0x7FE2C4u);  // 004C2400 push 0x7FE2C4
    Push(c, c.eax);  // 004C2405 push eax
    CallAt(c, 0x0011D890, 0x004C240B);  // 004C2406 call 0x0011D890
    c.eax = R32(c.eax);  // 004C240B mov eax, [eax]
    c.ecx = R32(c.esp + 0x50u);  // 004C240D mov ecx, [esp+0x50]
    Push(c, c.eax);  // 004C2411 push eax
    Push(c, 0xE2A210CFu);  // 004C2412 push 0xE2A210CF
    Push(c, c.ecx);  // 004C2417 push ecx
    CallAt(c, R32(0x9221C0u), 0x004C241E);  // 004C2418 call [0x009221C0]
    c.ebx = 0u;  // 004C241E xor ebx, ebx
    c.esp = c.esp + 0x14u;  // 004C2420 add esp, 0x14
    W32(c.esp + 0x14u, c.ebx);  // 004C2423 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 004C2427 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004C242B mov [esp+0x1C], ebx
    Push(c, 0x7FDB78u);  // 004C242F push 0x7FDB78
    c.ecx = c.esp + 0x14u;  // 004C2434 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 004C2438 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x004C2441);  // 004C243C call 0x0011EB50
    Push(c, c.ebx);  // 004C2441 push ebx
    c.edx = c.esp + 0x18u;  // 004C2442 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C2446 push edx
    c.eax = 0x2D36ED4Eu;  // 004C2447 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C244C push eax
    c.eax = c.esp + 0x1Cu;  // 004C244D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004C2451 push eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 004C2452 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011F5D0, 0x004C245C);  // 004C2457 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C245C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004C245F lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 004C2463 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x004C246C);  // 004C2467 call 0x0011D640
    if (R32(c.esp + 0x18u) == c.ebx) goto loc_004C254B;  // 004C2470 jz 0x004C254B
    c.ecx = R32(c.esp + 0x1Cu);  // 004C2476 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 004C247A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C247E setnle al
    if (c.eax == c.ebx) goto loc_004C254B;  // 004C2483 jz 0x004C254B
    c.edi = 0u;  // 004C2489 xor edi, edi
    c.esi = 0x1u;  // 004C248B mov esi, 0x01
loc_004C2490:
    c.eax = c.esi - 0x1u;  // 004C2490 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 004C2495 jnb 0x004C24A0
        c.ecx = R32(c.esp + 0x14u);  // 004C2497 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 004C249B lea eax, [edi+ecx*1]
        goto loc_004C24B4;  // 004C249E jmp 0x004C24B4
    }
    c.edx = c.esi + 0x3u;  // 004C24A0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 004C24A3 push edx
    Push(c, c.esi);  // 004C24A4 push esi
    c.ecx = c.esp + 0x1Cu;  // 004C24A5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x004C24AE);  // 004C24A9 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 004C24AE mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 004C24B2 add eax, edi
loc_004C24B4:
    c.eax = R32(c.eax);  // 004C24B4 mov eax, [eax]
    Push(c, c.eax);  // 004C24B6 push eax
    CallAt(c, R32(0x922210u), 0x004C24BD);  // 004C24B7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C24BD add esp, 0x04
    if (c.eax == 0) goto loc_004C2531;  // 004C24C2 jz 0x004C2531
    c.ecx = R32(c.esp + 0x48u);  // 004C24C4 mov ecx, [esp+0x48]
    Push(c, c.ecx);  // 004C24C8 push ecx
    c.edx = c.esp + 0x30u;  // 004C24C9 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004C24CD push edx
    CallAt(c, R32(0x922B20u), 0x004C24D4);  // 004C24CE call [0x00922B20]
    c.ebp = R32(c.eax);  // 004C24D4 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 004C24D6 mov ebx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004C24D9 mov eax, [eax+0x08]
    c.ecx = R32(c.esp + 0x24u);  // 004C24DC mov ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.eax);  // 004C24E0 mov [esp+0x30], eax
    c.eax = c.esi - 0x1u;  // 004C24E4 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 004C24E7 add esp, 0x08
    if (c.eax < c.ecx) {  // 004C24EC jnb 0x004C24F7
        c.ecx = R32(c.esp + 0x14u);  // 004C24EE mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 004C24F2 lea eax, [edi+ecx*1]
        goto loc_004C250B;  // 004C24F5 jmp 0x004C250B
    }
    c.edx = c.esi + 0x3u;  // 004C24F7 lea edx, [esi+0x03]
    Push(c, c.edx);  // 004C24FA push edx
    Push(c, c.esi);  // 004C24FB push esi
    c.ecx = c.esp + 0x1Cu;  // 004C24FC lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x004C2505);  // 004C2500 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 004C2505 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 004C2509 add eax, edi
loc_004C250B:
    c.edx = R32(c.esp + 0x28u);  // 004C250B mov edx, [esp+0x28]
    c.eax = R32(c.eax);  // 004C250F mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004C2511 sub esp, 0x0C
    c.ecx = c.esp;  // 004C2514 mov ecx, esp
    W32(c.ecx, c.ebp);  // 004C2516 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebx);  // 004C2518 mov [ecx+0x04], ebx
    Push(c, c.ecx);  // 004C251B push ecx
    W32(c.ecx + 0x8u, c.edx);  // 004C251C mov [ecx+0x08], edx
    c.ecx = c.esp;  // 004C251F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004C2521 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 004C2525 mov [ecx], eax
    CallAt(c, 0x004B84F0, 0x004C252C);  // 004C2527 call 0x004B84F0
    c.esp = c.esp + 0x10u;  // 004C252C add esp, 0x10
    c.ebx = 0u;  // 004C252F xor ebx, ebx
loc_004C2531:
    c.ecx = R32(c.esp + 0x1Cu);  // 004C2531 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 004C2535 inc esi
    c.eax = 0u;  // 004C2536 xor eax, eax
    c.edi = c.edi + 0x4u;  // 004C2538 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004C253B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2540 setl al
    if (c.eax != c.ebx) goto loc_004C2490;  // 004C2545 jnz 0x004C2490
loc_004C254B:
    Push(c, 0x3DCCCCCDu);  // 004C254B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004C2555);  // 004C2550 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004C2555 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004C255A add esp, 0x04
    if (c.eax != c.ebx) {  // 004C255F jz 0x004C2566
        c.ecx = c.eax + 0x4u;  // 004C2561 lea ecx, [eax+0x04]
        goto loc_004C2568;  // 004C2564 jmp 0x004C2568
    }
    c.ecx = 0u;  // 004C2566 xor ecx, ecx
loc_004C2568:
    Push(c, c.ecx);  // 004C2568 push ecx
    c.eax = c.esp;  // 004C2569 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004C256B mov [esp+0x14], esp
    Push(c, c.ecx);  // 004C256F push ecx
    W32(c.eax, 0x192u);  // 004C2570 mov dword ptr [eax], 0x192
    c.ecx = R32(c.ecx);  // 004C2576 mov ecx, [ecx]
    c.eax = c.esp;  // 004C2578 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C257A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004C257E mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x004C2585);  // 004C2580 call 0x001A9BF0
    c.eax = R32(c.esp + 0x1Cu);  // 004C2585 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 004C2589 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004C258E mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 004C2596 jz 0x004C25A1
        Push(c, c.eax);  // 004C2598 push eax
        CallAt(c, 0x002F5E10, 0x004C259E);  // 004C2599 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C259E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 004C25A1 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 004C25A5 pop edi
    c.esi = Pop(c);  // 004C25A6 pop esi
    c.ebp = Pop(c);  // 004C25A7 pop ebp
    W32(c.fs_base, c.ecx);  // 004C25A8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C25AF pop ebx
    c.esp = c.esp + 0x34u;  // 004C25B0 add esp, 0x34
    return Ret(c);  // 004C25B3 ret
}

// BroLvl_tunisia_Event7Flak3Target_WaitLoop_4C3B20 (004C3B20): the texts event7_flak3, vierling_target1; calls Mission_Call157B40_Undef, ScriptString_FromText, ScriptString_Release, Mission_SpawnSetLevelName, ScrField_Default_185DADCA_12FD50, Scr_WaitTillArgsNoFlag, Scr_Wait, Scr_WaitFrames; the script interface's 0x9221C4, 0x922B94, 0x922188, 0x922928, 0x92216C, 0x922230; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_tunisia_Event7Flak3Target_WaitLoop_4C3B20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C3B20 push 0xFFFFFFFF
    Push(c, 0x3443DFu);  // 004C3B22 push 0x3443DF
    c.eax = R32(c.fs_base);  // 004C3B27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C3B2D push eax
    W32(c.fs_base, c.esp);  // 004C3B2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C3B35 push ecx
    Push(c, c.ebx);  // 004C3B36 push ebx
    Push(c, c.ebp);  // 004C3B37 push ebp
    Push(c, c.esi);  // 004C3B38 push esi
    Push(c, c.edi);  // 004C3B39 push edi
    c.ebx = 0x2u;  // 004C3B3A mov ebx, 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 004C3B3F mov [esp+0x1C], ebx
    CallAt(c, 0x00159D20, 0x004C3B48);  // 004C3B43 call 0x00159D20
    Push(c, 0x7FE660u);  // 004C3B48 push 0x7FE660
    c.ecx = c.esp + 0x14u;  // 004C3B4D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C3B56);  // 004C3B51 call 0x0011EB50
    Push(c, 0x0u);  // 004C3B56 push 0x00
    Push(c, 0x0u);  // 004C3B58 push 0x00
    Push(c, 0x0u);  // 004C3B5A push 0x00
    c.eax = c.esp + 0x1Cu;  // 004C3B5C lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C3B60 push 0xD786B4C
    Push(c, c.eax);  // 004C3B65 push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 004C3B66 mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221C4u), 0x004C3B71);  // 004C3B6B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C3B71 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C3B74 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004C3B78 mov esi, eax
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C3B7A mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C3B83);  // 004C3B7E call 0x0011D640
    Push(c, 0x4C4B40u);  // 004C3B83 push 0x4C4B40
    Push(c, c.esi);  // 004C3B88 push esi
    CallAt(c, R32(0x922B94u), 0x004C3B8F);  // 004C3B89 call [0x00922B94]
    Push(c, 0x6730AE8u);  // 004C3B8F push 0x6730AE8
    Push(c, c.esi);  // 004C3B94 push esi
    CallAt(c, R32(0x922188u), 0x004C3B9B);  // 004C3B95 call [0x00922188]
    c.esp = c.esp + 0xCu;  // 004C3B9B add esp, 0x0C
    c.ecx = c.esp;  // 004C3B9E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004C3BA0 mov [esp+0x14], esp
    Push(c, 0x7FD1ECu);  // 004C3BA4 push 0x7FD1EC
    CallAt(c, 0x0011EB50, 0x004C3BAE);  // 004C3BA9 call 0x0011EB50
    Push(c, c.ecx);  // 004C3BAE push ecx
    c.eax = c.esp;  // 004C3BAF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C3BB1 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004C3BB5 mov [eax], esi
    CallAt(c, 0x00136900, 0x004C3BBC);  // 004C3BB7 call 0x00136900
    c.esp = c.esp + 0x4u;  // 004C3BBC add esp, 0x04
    c.eax = c.esp;  // 004C3BBF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004C3BC1 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004C3BC5 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004C3BC6 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004C3BC9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C3BCB mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004C3BCF mov [eax], esi
    CallAt(c, 0x0012FD50, 0x004C3BD6);  // 004C3BD1 call 0x0012FD50
    c.eax = R32(0x921D6Cu);  // 004C3BD6 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004C3BDB add esp, 0x08
    if (c.eax != 0) {  // 004C3BE0 jz 0x004C3BE7
        c.eax = c.eax + 0x4u;  // 004C3BE2 add eax, 0x04
        goto loc_004C3BE9;  // 004C3BE5 jmp 0x004C3BE9
    }
    c.eax = 0u;  // 004C3BE7 xor eax, eax
loc_004C3BE9:
    c.edi = R32(c.eax);  // 004C3BE9 mov edi, [eax]
    Push(c, 0x10u);  // 004C3BEB push 0x10
    CallAt(c, R32(0x922928u), 0x004C3BF3);  // 004C3BED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C3BF3 add esp, 0x04
    if (c.eax != 0) {  // 004C3BF8 jz 0x004C3C0F
        W32(c.eax, 0x7F4A28u);  // 004C3BFA mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4BE480u);  // 004C3C00 mov dword ptr [eax+0x04], 0x4BE480
        W32(c.eax + 0x8u, c.edi);  // 004C3C07 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 004C3C0A mov [eax+0x0C], esi
        goto loc_004C3C11;  // 004C3C0D jmp 0x004C3C11
    }
    c.eax = 0u;  // 004C3C0F xor eax, eax
loc_004C3C11:
    Push(c, 0x0u);  // 004C3C11 push 0x00
    Push(c, c.eax);  // 004C3C13 push eax
    Push(c, c.edi);  // 004C3C14 push edi
    Push(c, 0x0u);  // 004C3C15 push 0x00
    Push(c, 0x0u);  // 004C3C17 push 0x00
    Push(c, 0x0u);  // 004C3C19 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C3C21);  // 004C3C1B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004C3C21 add esp, 0x18
    c.ebx = 0xED15DCC0u;  // 004C3C24 mov ebx, 0xED15DCC0
    c.ebp = 0xFCAAC042u;  // 004C3C29 mov ebp, 0xFCAAC042
    c.edi = c.edi;  // 004C3C2E mov edi, edi
loc_004C3C30:
    Push(c, c.ecx);  // 004C3C30 push ecx
    c.eax = c.esp;  // 004C3C31 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004C3C33 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004C3C37 push ecx
    W32(c.eax, 0x0u);  // 004C3C38 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004C3C3E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C3C40 mov [esp+0x18], esp
    Push(c, c.ebx);  // 004C3C44 push ebx
    Push(c, c.ebp);  // 004C3C45 push ebp
    Push(c, c.ecx);  // 004C3C46 push ecx
    W32(c.eax, 0x0u);  // 004C3C47 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004C3C4D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004C3C4F mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004C3C53 mov [eax], esi
    CallAt(c, 0x0011E6D0, 0x004C3C5A);  // 004C3C55 call 0x0011E6D0
    Push(c, 0x40000000u);  // 004C3C5A push 0x40000000
    CallAt(c, R32(0x922230u), 0x004C3C65);  // 004C3C5F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004C3C65 fadd [0x0083EC9C]
    c.esp = c.esp + 0x14u;  // 004C3C6B add esp, 0x14
    FstpF(c, c.esp);  // 004C3C6E fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004C3C76);  // 004C3C71 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004C3C76 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004C3C7B add esp, 0x04
    if (c.eax != 0) {  // 004C3C80 jz 0x004C3C87
        c.eax = c.eax + 0x4u;  // 004C3C82 add eax, 0x04
        goto loc_004C3C89;  // 004C3C85 jmp 0x004C3C89
    }
    c.eax = 0u;  // 004C3C87 xor eax, eax
loc_004C3C89:
    c.edi = R32(c.eax);  // 004C3C89 mov edi, [eax]
    Push(c, 0x10u);  // 004C3C8B push 0x10
    CallAt(c, R32(0x922928u), 0x004C3C93);  // 004C3C8D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C3C93 add esp, 0x04
    if (c.eax != 0) {  // 004C3C98 jz 0x004C3CAF
        W32(c.eax, 0x7F4A28u);  // 004C3C9A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4B5C60u);  // 004C3CA0 mov dword ptr [eax+0x04], 0x4B5C60
        W32(c.eax + 0x8u, c.edi);  // 004C3CA7 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 004C3CAA mov [eax+0x0C], esi
        goto loc_004C3CB1;  // 004C3CAD jmp 0x004C3CB1
    }
    c.eax = 0u;  // 004C3CAF xor eax, eax
loc_004C3CB1:
    Push(c, 0x0u);  // 004C3CB1 push 0x00
    Push(c, c.eax);  // 004C3CB3 push eax
    Push(c, c.edi);  // 004C3CB4 push edi
    Push(c, 0x0u);  // 004C3CB5 push 0x00
    Push(c, 0x0u);  // 004C3CB7 push 0x00
    Push(c, 0x0u);  // 004C3CB9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C3CC1);  // 004C3CBB call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004C3CC1 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004C3CC6 add esp, 0x18
    if (c.eax != 0) {  // 004C3CCB jz 0x004C3CD2
        c.eax = c.eax + 0x4u;  // 004C3CCD add eax, 0x04
        goto loc_004C3CD4;  // 004C3CD0 jmp 0x004C3CD4
    }
    c.eax = 0u;  // 004C3CD2 xor eax, eax
loc_004C3CD4:
    c.edi = R32(c.eax);  // 004C3CD4 mov edi, [eax]
    Push(c, 0x10u);  // 004C3CD6 push 0x10
    CallAt(c, R32(0x922928u), 0x004C3CDE);  // 004C3CD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C3CDE add esp, 0x04
    if (c.eax != 0) {  // 004C3CE3 jz 0x004C3CFA
        W32(c.eax, 0x7F4A28u);  // 004C3CE5 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4B5CC0u);  // 004C3CEB mov dword ptr [eax+0x04], 0x4B5CC0
        W32(c.eax + 0x8u, c.edi);  // 004C3CF2 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 004C3CF5 mov [eax+0x0C], esi
        goto loc_004C3CFC;  // 004C3CF8 jmp 0x004C3CFC
    }
    c.eax = 0u;  // 004C3CFA xor eax, eax
loc_004C3CFC:
    Push(c, 0x0u);  // 004C3CFC push 0x00
    Push(c, c.eax);  // 004C3CFE push eax
    Push(c, c.edi);  // 004C3CFF push edi
    Push(c, 0x0u);  // 004C3D00 push 0x00
    Push(c, 0x0u);  // 004C3D02 push 0x00
    Push(c, 0x0u);  // 004C3D04 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C3D0C);  // 004C3D06 call [0x0092216C]
    Push(c, 0x0u);  // 004C3D0C push 0x00
    CallAt(c, 0x0011E540, 0x004C3D13);  // 004C3D0E call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 004C3D13 add esp, 0x1C
    goto loc_004C3C30;  // 004C3D16 jmp 0x004C3C30
}

// BroLvl_tunisia_Event8Truck3Death_Wait_4C50F0 (004C50F0): the texts event8_truck3, flak_burst, vehicle_explode, p_sta_desert_v_opeltruck_d1; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x9221C4, 0x9221DC, 0x922548; an SEH frame
void BroLvl_tunisia_Event8Truck3Death_Wait_4C50F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C50F0 push 0xFFFFFFFF
    Push(c, 0x344621u);  // 004C50F2 push 0x344621
    c.eax = R32(c.fs_base);  // 004C50F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C50FD push eax
    W32(c.fs_base, c.esp);  // 004C50FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C5105 push ecx
    Push(c, c.ebx);  // 004C5106 push ebx
    Push(c, c.esi);  // 004C5107 push esi
    Push(c, c.edi);  // 004C5108 push edi
    c.ebx = 0u;  // 004C5109 xor ebx, ebx
    Push(c, 0x7FD2E4u);  // 004C510B push 0x7FD2E4
    c.ecx = c.esp + 0x10u;  // 004C5110 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebx);  // 004C5114 mov [esp+0x1C], ebx
    CallAt(c, 0x0011EB50, 0x004C511D);  // 004C5118 call 0x0011EB50
    Push(c, c.ebx);  // 004C511D push ebx
    Push(c, c.ebx);  // 004C511E push ebx
    Push(c, c.ebx);  // 004C511F push ebx
    c.eax = c.esp + 0x18u;  // 004C5120 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004C5124 push 0xD786B4C
    Push(c, c.eax);  // 004C5129 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 004C512A mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C5135);  // 004C512F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C5135 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C5138 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004C513C mov edi, eax
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C513E mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C5147);  // 004C5142 call 0x0011D640
    Push(c, 0x40F00000u);  // 004C5147 push 0x40F00000
    CallAt(c, 0x0011E4F0, 0x004C5151);  // 004C514C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C5151 add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C5154 push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C5159 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C5162);  // 004C515D call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0xBu;
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 004C5167 mov byte ptr [esp+0x18], 0x02
    if (ua <= ub) {  // 004C516C jnbe 0x004C517B
        Push(c, 0xFu);  // 004C516E push 0x0F
        Push(c, 0xCu);  // 004C5170 push 0x0C
        c.ecx = c.esp + 0x2Cu;  // 004C5172 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C517B);  // 004C5176 call 0x00015A90
    }
    c.esi = R32(c.esp + 0x24u);  // 004C517B mov esi, [esp+0x24]
    c.eax = R32(c.esi + 0x2Cu);  // 004C517F mov eax, [esi+0x2C]
    Push(c, c.ebx);  // 004C5182 push ebx
    Push(c, c.ebx);  // 004C5183 push ebx
    Push(c, c.ebx);  // 004C5184 push ebx
    c.ecx = c.esp + 0x18u;  // 004C5185 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C5189 push ecx
    Push(c, c.eax);  // 004C518A push eax
    CallAt(c, R32(0x9221DCu), 0x004C5191);  // 004C518B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C5191 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C5194 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C5198 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C51A1);  // 004C519C call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 004C51A1 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C51AB);  // 004C51A6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C51AB add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C51AE push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C51B3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C51BC);  // 004C51B7 call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0xCu;
    W8(c.esp + 0x18u, uint8_t(0x3u));  // 004C51C1 mov byte ptr [esp+0x18], 0x03
    if (ua <= ub) {  // 004C51C6 jnbe 0x004C51D9
        Push(c, 0x10u);  // 004C51C8 push 0x10
        Push(c, 0xDu);  // 004C51CA push 0x0D
        c.ecx = c.esp + 0x2Cu;  // 004C51CC lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C51D5);  // 004C51D0 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C51D5 mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x30u);  // 004C51D9 mov eax, [esi+0x30]
    Push(c, c.ebx);  // 004C51DC push ebx
    Push(c, c.ebx);  // 004C51DD push ebx
    Push(c, c.ebx);  // 004C51DE push ebx
    c.edx = c.esp + 0x18u;  // 004C51DF lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C51E3 push edx
    Push(c, c.eax);  // 004C51E4 push eax
    CallAt(c, R32(0x9221DCu), 0x004C51EB);  // 004C51E5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C51EB add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C51EE lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C51F2 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C51FB);  // 004C51F6 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 004C51FB push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C5205);  // 004C5200 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C5205 add esp, 0x04
    Push(c, 0x7F4E40u);  // 004C5208 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 004C520D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C5216);  // 004C5211 call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0xBu;
    W8(c.esp + 0x18u, uint8_t(0x4u));  // 004C521B mov byte ptr [esp+0x18], 0x04
    if (ua <= ub) {  // 004C5220 jnbe 0x004C5233
        Push(c, 0xFu);  // 004C5222 push 0x0F
        Push(c, 0xCu);  // 004C5224 push 0x0C
        c.ecx = c.esp + 0x2Cu;  // 004C5226 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C522F);  // 004C522A call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C522F mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x2Cu);  // 004C5233 mov eax, [esi+0x2C]
    Push(c, c.ebx);  // 004C5236 push ebx
    Push(c, c.ebx);  // 004C5237 push ebx
    Push(c, c.ebx);  // 004C5238 push ebx
    c.ecx = c.esp + 0x18u;  // 004C5239 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C523D push ecx
    Push(c, c.eax);  // 004C523E push eax
    CallAt(c, R32(0x9221DCu), 0x004C5245);  // 004C523F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C5245 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C5248 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C524C mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C5255);  // 004C5250 call 0x0011D640
    Push(c, 0x7FD07Cu);  // 004C5255 push 0x7FD07C
    c.ecx = c.esp + 0x10u;  // 004C525A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C5263);  // 004C525E call 0x0011EB50
    Push(c, c.ebx);  // 004C5263 push ebx
    c.edx = c.esp + 0x10u;  // 004C5264 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C5268 push edx
    Push(c, c.edi);  // 004C5269 push edi
    W8(c.esp + 0x24u, uint8_t(0x5u));  // 004C526A mov byte ptr [esp+0x24], 0x05
    CallAt(c, R32(0x922548u), 0x004C5275);  // 004C526F call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004C5275 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004C5278 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C527C mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C5285);  // 004C5280 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 004C5285 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C528F);  // 004C528A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C528F add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C5292 push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C5297 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C52A0);  // 004C529B call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0xCu;
    W8(c.esp + 0x18u, uint8_t(0x6u));  // 004C52A5 mov byte ptr [esp+0x18], 0x06
    if (ua <= ub) {  // 004C52AA jnbe 0x004C52BD
        Push(c, 0x10u);  // 004C52AC push 0x10
        Push(c, 0xDu);  // 004C52AE push 0x0D
        c.ecx = c.esp + 0x2Cu;  // 004C52B0 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C52B9);  // 004C52B4 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C52B9 mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x30u);  // 004C52BD mov eax, [esi+0x30]
    Push(c, c.ebx);  // 004C52C0 push ebx
    Push(c, c.ebx);  // 004C52C1 push ebx
    Push(c, c.ebx);  // 004C52C2 push ebx
    c.ecx = c.esp + 0x18u;  // 004C52C3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C52C7 push ecx
    Push(c, c.eax);  // 004C52C8 push eax
    CallAt(c, R32(0x9221DCu), 0x004C52CF);  // 004C52C9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C52CF add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C52D2 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C52D6 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C52DF);  // 004C52DA call 0x0011D640
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004C52E1 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != ub) {  // 004C52E9 jz 0x004C52F4
        Push(c, c.esi);  // 004C52EB push esi
        CallAt(c, 0x002F5E10, 0x004C52F1);  // 004C52EC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C52F1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C52F4 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004C52F8 pop edi
    c.esi = Pop(c);  // 004C52F9 pop esi
    c.ebx = Pop(c);  // 004C52FA pop ebx
    W32(c.fs_base, c.ecx);  // 004C52FB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004C5302 add esp, 0x10
    return Ret(c);  // 004C5305 ret
}

// BroLvl_tunisia_RunOnLoop_4C5B00 (004C5B00): calls BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, ScrField_script_team_IsDefined, ScrField_script_team, ScriptString_EqualsString, ScrField_hefb05f93_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922B90, 0x922B94, 0x922214, 0x922B20, 0x922428; a loop
void BroLvl_tunisia_RunOnLoop_4C5B00(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 004C5B00 sub esp, 0x2C
    c.eax = R32(0x922EC0u);  // 004C5B03 mov eax, [0x00922EC0]
    Push(c, c.ebx);  // 004C5B08 push ebx
    Push(c, c.ebp);  // 004C5B09 push ebp
    Push(c, c.esi);  // 004C5B0A push esi
    Push(c, c.edi);  // 004C5B0B push edi
    c.edi = R32(c.esp + 0x40u);  // 004C5B0C mov edi, [esp+0x40]
    Push(c, c.edi);  // 004C5B10 push edi
    W32(c.esp + 0x1Cu, c.eax);  // 004C5B11 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, 0x0u);  // 004C5B15 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922B90u), 0x004C5B23);  // 004C5B1D call [0x00922B90]
    c.eax = c.eax + 0x61A8u;  // 004C5B23 add eax, 0x61A8
    Push(c, c.eax);  // 004C5B28 push eax
    Push(c, c.edi);  // 004C5B29 push edi
    CallAt(c, R32(0x922B94u), 0x004C5B30);  // 004C5B2A call [0x00922B94]
    Push(c, c.edi);  // 004C5B30 push edi
    CallAt(c, R32(0x922B90u), 0x004C5B37);  // 004C5B31 call [0x00922B90]
    Push(c, c.edi);  // 004C5B37 push edi
    c.ebx = c.eax;  // 004C5B38 mov ebx, eax
    CallAt(c, R32(0x922B90u), 0x004C5B40);  // 004C5B3A call [0x00922B90]
    c.ecx = 0u;  // 004C5B40 xor ecx, ecx
    c.esp = c.esp + 0x14u;  // 004C5B42 add esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004C5B47 setnle cl
    c.eax = c.ecx;  // 004C5B4A mov eax, ecx
    if (c.eax == 0) goto loc_004C5CF3;  // 004C5B4E jz 0x004C5CF3
    c.ebp = 0xCE270885u;  // 004C5B54 mov ebp, 0xCE270885
    c.esp = c.esp;  // 004C5B59 lea esp, [esp]
loc_004C5B60:
    c.edx = c.esp + 0x14u;  // 004C5B60 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C5B64 push edx
    c.eax = c.esp + 0x1Cu;  // 004C5B65 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004C5B69 push eax
    Push(c, c.ebp);  // 004C5B6A push ebp
    Push(c, c.ecx);  // 004C5B6B push ecx
    c.eax = c.esp;  // 004C5B6C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004C5B6E mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 004C5B72 mov [eax], edi
    CallAt(c, 0x0045CF40, 0x004C5B79);  // 004C5B74 call 0x0045CF40
    c.esi = R32(c.esp + 0x24u);  // 004C5B79 mov esi, [esp+0x24]
    Push(c, c.esi);  // 004C5B7D push esi
    CallAt(c, R32(0x922214u), 0x004C5B84);  // 004C5B7E call [0x00922214]
    c.esp = c.esp + 0x14u;  // 004C5B84 add esp, 0x14
    if (c.eax == 0) goto loc_004C5CD0;  // 004C5B89 jz 0x004C5CD0
    c.ecx = R32(0x921D6Cu);  // 004C5B8F mov ecx, [0x00921D6C]
    if (c.esi == R32(c.ecx + 0x6ECu)) {  // 004C5B9B jnz 0x004C5BAD
        Push(c, c.ebx);  // 004C5B9D push ebx
        Push(c, c.edi);  // 004C5B9E push edi
        CallAt(c, R32(0x922B94u), 0x004C5BA5);  // 004C5B9F call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004C5BA5 add esp, 0x08
        goto loc_004C5CD0;  // 004C5BA8 jmp 0x004C5CD0
    }
    if (c.esi == c.edi) {  // 004C5BAF jnz 0x004C5BC1
        Push(c, c.ebx);  // 004C5BB1 push ebx
        Push(c, c.edi);  // 004C5BB2 push edi
        CallAt(c, R32(0x922B94u), 0x004C5BB9);  // 004C5BB3 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004C5BB9 add esp, 0x08
        goto loc_004C5CD0;  // 004C5BBC jmp 0x004C5CD0
    }
    Push(c, c.ecx);  // 004C5BC1 push ecx
    c.eax = c.esp;  // 004C5BC2 mov eax, esp
    c.edx = c.esp + 0x15u;  // 004C5BC4 lea edx, [esp+0x15]
    W32(c.esp + 0x24u, c.esp);  // 004C5BC8 mov [esp+0x24], esp
    Push(c, c.edx);  // 004C5BCC push edx
    W32(c.eax, c.esi);  // 004C5BCD mov [eax], esi
    CallAt(c, 0x001925E0, 0x004C5BD4);  // 004C5BCF call 0x001925E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004C5BD4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004C5BD6 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004C5C39;  // 004C5BDB jz 0x004C5C39
    Push(c, c.ecx);  // 004C5BDD push ecx
    c.eax = c.esp;  // 004C5BDE mov eax, esp
    W32(c.eax, c.edi);  // 004C5BE0 mov [eax], edi
    c.eax = c.esp + 0x16u;  // 004C5BE2 lea eax, [esp+0x16]
    W32(c.esp + 0x24u, c.esp);  // 004C5BE6 mov [esp+0x24], esp
    Push(c, c.eax);  // 004C5BEA push eax
    CallAt(c, 0x001925E0, 0x004C5BF0);  // 004C5BEB call 0x001925E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004C5BF0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004C5BF2 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004C5C39;  // 004C5BF7 jz 0x004C5C39
    Push(c, c.ecx);  // 004C5BF9 push ecx
    c.eax = c.esp;  // 004C5BFA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004C5BFC mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 004C5C00 mov [eax], edi
    CallAt(c, 0x001925B0, 0x004C5C07);  // 004C5C02 call 0x001925B0
    c.esp = c.esp + 0x4u;  // 004C5C07 add esp, 0x04
    Push(c, c.eax);  // 004C5C0A push eax
    Push(c, c.ecx);  // 004C5C0B push ecx
    c.eax = c.esp;  // 004C5C0C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004C5C0E mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004C5C12 mov [eax], esi
    CallAt(c, 0x001925B0, 0x004C5C19);  // 004C5C14 call 0x001925B0
    c.esp = c.esp + 0x4u;  // 004C5C19 add esp, 0x04
    Push(c, c.eax);  // 004C5C1C push eax
    CallAt(c, 0x0011D820, 0x004C5C22);  // 004C5C1D call 0x0011D820
    c.esp = c.esp + 0x8u;  // 004C5C22 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004C5C39;  // 004C5C27 jz 0x004C5C39
    Push(c, c.ebx);  // 004C5C29 push ebx
    Push(c, c.edi);  // 004C5C2A push edi
    CallAt(c, R32(0x922B94u), 0x004C5C31);  // 004C5C2B call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004C5C31 add esp, 0x08
    goto loc_004C5CD0;  // 004C5C34 jmp 0x004C5CD0
loc_004C5C39:
    Push(c, c.ecx);  // 004C5C39 push ecx
    c.eax = c.esp;  // 004C5C3A mov eax, esp
    c.esi = c.esp + 0x17u;  // 004C5C3C lea esi, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 004C5C40 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 004C5C44 mov [eax], edi
    CallAt(c, 0x004BAC20, 0x004C5C4B);  // 004C5C46 call 0x004BAC20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004C5C4B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004C5C4D add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 004C5C52 jz 0x004C5CC4
        Push(c, c.edi);  // 004C5C54 push edi
        CallAt(c, 0x0011DB20, 0x004C5C5A);  // 004C5C55 call 0x0011DB20
        c.esi = c.eax;  // 004C5C5A mov esi, eax
        c.esp = c.esp + 0x4u;  // 004C5C5C add esp, 0x04
        if (c.esi == 0) {  // 004C5C61 jnz 0x004C5C68
            c.esi = 0x922E94u;  // 004C5C63 mov esi, 0x922E94
        }
        Push(c, 0xEFB05F93u);  // 004C5C68 push 0xEFB05F93
        c.ecx = c.esi;  // 004C5C6D mov ecx, esi
        CallAt(c, 0x0011DB70, 0x004C5C74);  // 004C5C6F call 0x0011DB70
        if (c.eax == 0) {  // 004C5C76 jnz 0x004C5C97
            LoadSS(c, 0, R32(0x922EACu));  // 004C5C78 movss xmm0, dword ptr [0x00922EAC]
            W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004C5C80 movss [esp+0x1C], xmm0
            c.ecx = R32(c.esp + 0x1Cu);  // 004C5C86 mov ecx, [esp+0x1C]
            Push(c, c.ecx);  // 004C5C8A push ecx
            Push(c, 0xEFB05F93u);  // 004C5C8B push 0xEFB05F93
            c.ecx = c.esi;  // 004C5C90 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x004C5C97);  // 004C5C92 call 0x0011EA10
        }
        LoadSS(c, 0, R32(0x83EB20u));  // 004C5C97 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 004C5C9F cvtsi2ss xmm1, [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 004C5CA5 subss xmm0, [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 004C5CA9 mulss xmm0, xmm1
        c.xmm[1].f[0] = float(int32_t(c.ebx));  // 004C5CAD cvtsi2ss xmm1, ebx
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 004C5CB1 subss xmm1, xmm0
        c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 004C5CB5 cvttss2si edx, xmm1
        Push(c, c.edx);  // 004C5CB9 push edx
        Push(c, c.edi);  // 004C5CBA push edi
        CallAt(c, R32(0x922B94u), 0x004C5CC1);  // 004C5CBB call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004C5CC1 add esp, 0x08
    }
    Push(c, c.edi);  // 004C5CC4 push edi
    CallAt(c, R32(0x922B90u), 0x004C5CCB);  // 004C5CC5 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004C5CCB add esp, 0x04
    c.ebx = c.eax;  // 004C5CCE mov ebx, eax
loc_004C5CD0:
    Push(c, c.edi);  // 004C5CD0 push edi
    CallAt(c, R32(0x922B90u), 0x004C5CD7);  // 004C5CD1 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004C5CD7 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x61A8u)) goto loc_004C5CF3;  // 004C5CDF jl 0x004C5CF3
    Push(c, c.edi);  // 004C5CE1 push edi
    CallAt(c, R32(0x922B90u), 0x004C5CE8);  // 004C5CE2 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004C5CE8 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_004C5B60;  // 004C5CED jnle 0x004C5B60
loc_004C5CF3:
    c.eax = c.esp + 0x30u;  // 004C5CF3 lea eax, [esp+0x30]
    Push(c, c.edi);  // 004C5CF7 push edi
    Push(c, c.eax);  // 004C5CF8 push eax
    CallAt(c, R32(0x922B20u), 0x004C5CFF);  // 004C5CF9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C5CFF mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C5D01 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C5D05 mov edx, [eax+0x04]
    Push(c, 0x46E29000u);  // 004C5D08 push 0x46E29000
    Push(c, 0x46EA6000u);  // 004C5D0D push 0x46EA6000
    W32(c.esp + 0x38u, c.edx);  // 004C5D12 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004C5D16 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 004C5D19 lea ecx, [esp+0x34]
    Push(c, 0x40000000u);  // 004C5D1D push 0x40000000
    Push(c, c.ecx);  // 004C5D22 push ecx
    W32(c.esp + 0x44u, c.eax);  // 004C5D23 mov [esp+0x44], eax
    CallAt(c, R32(0x922428u), 0x004C5D2D);  // 004C5D27 call [0x00922428]
    c.esp = c.esp + 0x18u;  // 004C5D2D add esp, 0x18
    c.edi = Pop(c);  // 004C5D30 pop edi
    c.esi = Pop(c);  // 004C5D31 pop esi
    c.ebp = Pop(c);  // 004C5D32 pop ebp
    c.ebx = Pop(c);  // 004C5D33 pop ebx
    c.esp = c.esp + 0x2Cu;  // 004C5D34 add esp, 0x2C
    return Ret(c);  // 004C5D37 ret
}

// BroLvl_tunisia_WaitLoop_4CC0B6 (004CC0B6): a piece of FUN_004cc040 (+0x76); calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait; the script interface's 0x922214, 0x922210; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitLoop_4CC0B6(X86Context& c) {
    goto loc_004CC0B6;
loc_004CC090:
    c.edi = R32(0x921D6Cu);  // 004CC090 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8D0u);  // 004CC096 mov eax, [edi+0x8D0]
    c.ecx = 0u;  // 004CC09C xor ecx, ecx
    c.ebx = 0u;  // 004CC09E xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004CC0A2 setnle cl
    c.eax = c.ecx;  // 004CC0A5 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CC1EE;  // 004CC0A9 jz 0x004CC1EE
    c.esi = 0x1u;  // 004CC0AF mov esi, 0x01
    goto loc_004CC0C0;  // 004CC0B4 jmp 0x004CC0C0
loc_004CC0B6:
    c.esp = c.esp;  // 004CC0B6 lea esp, [esp]
    c.ecx = c.ecx;  // 004CC0BD lea ecx, [ecx]
loc_004CC0C0:
    c.eax = R32(c.edi + 0x8D0u);  // 004CC0C0 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004CC0C6 add edi, 0x8C8
    c.ebp = c.esi - 0x1u;  // 004CC0CC lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CC0D1 jb 0x004CC0DF
        c.edx = c.esi + 0x3u;  // 004CC0D3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CC0D6 push edx
        Push(c, c.esi);  // 004CC0D7 push esi
        c.ecx = c.edi;  // 004CC0D8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC0DF);  // 004CC0DA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC0DF mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CC0E1 add eax, ebx
    c.eax = R32(c.eax);  // 004CC0E3 mov eax, [eax]
    Push(c, c.eax);  // 004CC0E5 push eax
    CallAt(c, R32(0x922214u), 0x004CC0EC);  // 004CC0E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CC0EC add esp, 0x04
    if (c.eax == 0) goto loc_004CC1C2;  // 004CC0F1 jz 0x004CC1C2
    c.edi = R32(0x921D6Cu);  // 004CC0F7 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8D0u);  // 004CC0FD mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004CC103 add edi, 0x8C8
    if (c.ebp >= c.eax) {  // 004CC10B jb 0x004CC119
        c.ecx = c.esi + 0x3u;  // 004CC10D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CC110 push ecx
        Push(c, c.esi);  // 004CC111 push esi
        c.ecx = c.edi;  // 004CC112 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC119);  // 004CC114 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC119 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CC11B add eax, ebx
    c.eax = R32(c.eax);  // 004CC11D mov eax, [eax]
    Push(c, c.eax);  // 004CC11F push eax
    CallAt(c, R32(0x922210u), 0x004CC126);  // 004CC120 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CC126 add esp, 0x04
    if (c.eax == 0) goto loc_004CC1C2;  // 004CC12B jz 0x004CC1C2
    c.edi = R32(0x921D6Cu);  // 004CC131 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8D0u);  // 004CC137 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004CC13D add edi, 0x8C8
    if (c.ebp >= c.eax) {  // 004CC145 jb 0x004CC153
        c.edx = c.esi + 0x3u;  // 004CC147 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CC14A push edx
        Push(c, c.esi);  // 004CC14B push esi
        c.ecx = c.edi;  // 004CC14C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC153);  // 004CC14E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC153 mov eax, [edi]
    Push(c, c.ecx);  // 004CC155 push ecx
    c.eax = c.eax + c.ebx;  // 004CC156 add eax, ebx
    c.eax = R32(c.eax);  // 004CC158 mov eax, [eax]
    c.ecx = c.esp;  // 004CC15A mov ecx, esp
    W32(c.ecx, c.eax);  // 004CC15C mov [ecx], eax
    c.ecx = R32(c.esp + 0x44u);  // 004CC15E mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esp);  // 004CC162 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CC166 push ecx
    CallAt(c, 0x0011DB20, 0x004CC16C);  // 004CC167 call 0x0011DB20
    c.edi = c.eax;  // 004CC16C mov edi, eax
    c.ebp = 0u;  // 004CC16E xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CC170 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CC175 jnz 0x004CC17C
        c.edi = 0x922E94u;  // 004CC177 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CC17C push 0xB527D7F6
    c.ecx = c.edi;  // 004CC181 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CC188);  // 004CC183 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CC18A jnz 0x004CC1B5
        W32(c.esp + 0x1Cu, c.ebp);  // 004CC18C mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CC190 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CC194 mov [esp+0x24], ebp
        c.edx = c.esp + 0x1Cu;  // 004CC198 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004CC19C push edx
        Push(c, 0xB527D7F6u);  // 004CC19D push 0xB527D7F6
        c.ecx = c.edi;  // 004CC1A2 mov ecx, edi
        W32(c.esp + 0x44u, c.ebp);  // 004CC1A4 mov [esp+0x44], ebp
        CallAt(c, 0x0045CC80, 0x004CC1AD);  // 004CC1A8 call 0x0045CC80
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004CC1AD mov dword ptr [esp+0x3C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CC1B5 mov eax, [eax]
    Push(c, c.eax);  // 004CC1B7 push eax
    CallAt(c, 0x001A8840, 0x004CC1BD);  // 004CC1B8 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CC1BD add esp, 0x08
    goto loc_004CC1C4;  // 004CC1C0 jmp 0x004CC1C4
loc_004CC1C2:
    c.ebp = 0u;  // 004CC1C2 xor ebp, ebp
loc_004CC1C4:
    c.edi = R32(0x921D6Cu);  // 004CC1C4 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8D0u);  // 004CC1CA mov eax, [edi+0x8D0]
    c.esi = c.esi + 1u;  // 004CC1D0 inc esi
    c.edx = 0u;  // 004CC1D1 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 004CC1D3 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 004CC1D6 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CC1DB setl dl
    c.eax = c.edx;  // 004CC1DE mov eax, edx
    if (c.eax != c.ebp) goto loc_004CC0C0;  // 004CC1E2 jnz 0x004CC0C0
    c.ebp = R32(c.esp + 0x40u);  // 004CC1E8 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 004CC1EC xor ebx, ebx
loc_004CC1EE:
    Push(c, c.ebp);  // 004CC1EE push ebp
    CallAt(c, 0x0011DB20, 0x004CC1F4);  // 004CC1EF call 0x0011DB20
    c.esi = c.eax;  // 004CC1F4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CC1F6 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CC1FB jnz 0x004CC202
        c.esi = 0x922E94u;  // 004CC1FD mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CC202 push 0xB527D7F6
    c.ecx = c.esi;  // 004CC207 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CC20E);  // 004CC209 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CC210 jnz 0x004CC240
        W32(c.esp + 0x24u, c.ebx);  // 004CC212 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 004CC216 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CC21A mov [esp+0x2C], ebx
        c.eax = c.esp + 0x24u;  // 004CC21E lea eax, [esp+0x24]
        Push(c, c.eax);  // 004CC222 push eax
        Push(c, 0xB527D7F6u);  // 004CC223 push 0xB527D7F6
        c.ecx = c.esi;  // 004CC228 mov ecx, esi
        W32(c.esp + 0x40u, 0x1u);  // 004CC22A mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0045CC80, 0x004CC237);  // 004CC232 call 0x0045CC80
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CC237 mov dword ptr [esp+0x38], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CC240 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CC242 sub esp, 0x0C
    c.ecx = c.esp;  // 004CC245 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CC247 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CC24B push eax
    W32(c.ecx, c.ebx);  // 004CC24C mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CC24E mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CC251 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CC259);  // 004CC254 call 0x0045C270
    Push(c, c.ecx);  // 004CC259 push ecx
    c.eax = c.esp;  // 004CC25A mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CC25C lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CC260 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CC264 push ecx
    W32(c.eax, c.ebp);  // 004CC265 mov [eax], ebp
    CallAt(c, 0x004C6850, 0x004CC26C);  // 004CC267 call 0x004C6850
    c.esi = R32(c.eax);  // 004CC26C mov esi, [eax]
    Push(c, c.esi);  // 004CC26E push esi
    CallAt(c, R32(0x922214u), 0x004CC275);  // 004CC26F call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CC275 add esp, 0x18
    if (c.eax != 0) {  // 004CC27A jz 0x004CC296
        Push(c, c.ecx);  // 004CC27C push ecx
        c.eax = c.esp;  // 004CC27D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CC27F mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CC283 push ecx
        W32(c.eax, c.esi);  // 004CC284 mov [eax], esi
        c.eax = c.esp;  // 004CC286 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CC288 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004CC28C mov [eax], ebp
        CallAt(c, 0x004CB4F0, 0x004CC293);  // 004CC28E call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CC293 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CC296 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CC2A0);  // 004CC29B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CC2A0 add esp, 0x04
    goto loc_004CC090;  // 004CC2A3 jmp 0x004CC090
}

// BroLvl_tunisia_WaitLoop_4CE566 (004CE566): a piece of FUN_004ce4f0 (+0x76); calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait; the script interface's 0x922214, 0x922210; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitLoop_4CE566(X86Context& c) {
    goto loc_004CE566;
loc_004CE540:
    c.edi = R32(0x921D6Cu);  // 004CE540 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004CE546 mov eax, [edi+0x93C]
    c.ecx = 0u;  // 004CE54C xor ecx, ecx
    c.ebx = 0u;  // 004CE54E xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004CE552 setnle cl
    c.eax = c.ecx;  // 004CE555 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CE69E;  // 004CE559 jz 0x004CE69E
    c.esi = 0x1u;  // 004CE55F mov esi, 0x01
    goto loc_004CE570;  // 004CE564 jmp 0x004CE570
loc_004CE566:
    c.esp = c.esp;  // 004CE566 lea esp, [esp]
    c.ecx = c.ecx;  // 004CE56D lea ecx, [ecx]
loc_004CE570:
    c.eax = R32(c.edi + 0x93Cu);  // 004CE570 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004CE576 add edi, 0x934
    c.ebp = c.esi - 0x1u;  // 004CE57C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CE581 jb 0x004CE58F
        c.edx = c.esi + 0x3u;  // 004CE583 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CE586 push edx
        Push(c, c.esi);  // 004CE587 push esi
        c.ecx = c.edi;  // 004CE588 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE58F);  // 004CE58A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE58F mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CE591 add eax, ebx
    c.eax = R32(c.eax);  // 004CE593 mov eax, [eax]
    Push(c, c.eax);  // 004CE595 push eax
    CallAt(c, R32(0x922214u), 0x004CE59C);  // 004CE596 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CE59C add esp, 0x04
    if (c.eax == 0) goto loc_004CE672;  // 004CE5A1 jz 0x004CE672
    c.edi = R32(0x921D6Cu);  // 004CE5A7 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004CE5AD mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004CE5B3 add edi, 0x934
    if (c.ebp >= c.eax) {  // 004CE5BB jb 0x004CE5C9
        c.ecx = c.esi + 0x3u;  // 004CE5BD lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CE5C0 push ecx
        Push(c, c.esi);  // 004CE5C1 push esi
        c.ecx = c.edi;  // 004CE5C2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE5C9);  // 004CE5C4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE5C9 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CE5CB add eax, ebx
    c.eax = R32(c.eax);  // 004CE5CD mov eax, [eax]
    Push(c, c.eax);  // 004CE5CF push eax
    CallAt(c, R32(0x922210u), 0x004CE5D6);  // 004CE5D0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CE5D6 add esp, 0x04
    if (c.eax == 0) goto loc_004CE672;  // 004CE5DB jz 0x004CE672
    c.edi = R32(0x921D6Cu);  // 004CE5E1 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004CE5E7 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004CE5ED add edi, 0x934
    if (c.ebp >= c.eax) {  // 004CE5F5 jb 0x004CE603
        c.edx = c.esi + 0x3u;  // 004CE5F7 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CE5FA push edx
        Push(c, c.esi);  // 004CE5FB push esi
        c.ecx = c.edi;  // 004CE5FC mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE603);  // 004CE5FE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE603 mov eax, [edi]
    Push(c, c.ecx);  // 004CE605 push ecx
    c.eax = c.eax + c.ebx;  // 004CE606 add eax, ebx
    c.eax = R32(c.eax);  // 004CE608 mov eax, [eax]
    c.ecx = c.esp;  // 004CE60A mov ecx, esp
    W32(c.ecx, c.eax);  // 004CE60C mov [ecx], eax
    c.ecx = R32(c.esp + 0x44u);  // 004CE60E mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esp);  // 004CE612 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CE616 push ecx
    CallAt(c, 0x0011DB20, 0x004CE61C);  // 004CE617 call 0x0011DB20
    c.edi = c.eax;  // 004CE61C mov edi, eax
    c.ebp = 0u;  // 004CE61E xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CE620 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CE625 jnz 0x004CE62C
        c.edi = 0x922E94u;  // 004CE627 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CE62C push 0xB527D7F6
    c.ecx = c.edi;  // 004CE631 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CE638);  // 004CE633 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CE63A jnz 0x004CE665
        W32(c.esp + 0x1Cu, c.ebp);  // 004CE63C mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CE640 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CE644 mov [esp+0x24], ebp
        c.edx = c.esp + 0x1Cu;  // 004CE648 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004CE64C push edx
        Push(c, 0xB527D7F6u);  // 004CE64D push 0xB527D7F6
        c.ecx = c.edi;  // 004CE652 mov ecx, edi
        W32(c.esp + 0x44u, c.ebp);  // 004CE654 mov [esp+0x44], ebp
        CallAt(c, 0x0045CC80, 0x004CE65D);  // 004CE658 call 0x0045CC80
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004CE65D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CE665 mov eax, [eax]
    Push(c, c.eax);  // 004CE667 push eax
    CallAt(c, 0x001A8840, 0x004CE66D);  // 004CE668 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CE66D add esp, 0x08
    goto loc_004CE674;  // 004CE670 jmp 0x004CE674
loc_004CE672:
    c.ebp = 0u;  // 004CE672 xor ebp, ebp
loc_004CE674:
    c.edi = R32(0x921D6Cu);  // 004CE674 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004CE67A mov eax, [edi+0x93C]
    c.esi = c.esi + 1u;  // 004CE680 inc esi
    c.edx = 0u;  // 004CE681 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 004CE683 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 004CE686 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CE68B setl dl
    c.eax = c.edx;  // 004CE68E mov eax, edx
    if (c.eax != c.ebp) goto loc_004CE570;  // 004CE692 jnz 0x004CE570
    c.ebp = R32(c.esp + 0x40u);  // 004CE698 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 004CE69C xor ebx, ebx
loc_004CE69E:
    Push(c, c.ebp);  // 004CE69E push ebp
    CallAt(c, 0x0011DB20, 0x004CE6A4);  // 004CE69F call 0x0011DB20
    c.esi = c.eax;  // 004CE6A4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CE6A6 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CE6AB jnz 0x004CE6B2
        c.esi = 0x922E94u;  // 004CE6AD mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CE6B2 push 0xB527D7F6
    c.ecx = c.esi;  // 004CE6B7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CE6BE);  // 004CE6B9 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CE6C0 jnz 0x004CE6F0
        W32(c.esp + 0x24u, c.ebx);  // 004CE6C2 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 004CE6C6 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CE6CA mov [esp+0x2C], ebx
        c.eax = c.esp + 0x24u;  // 004CE6CE lea eax, [esp+0x24]
        Push(c, c.eax);  // 004CE6D2 push eax
        Push(c, 0xB527D7F6u);  // 004CE6D3 push 0xB527D7F6
        c.ecx = c.esi;  // 004CE6D8 mov ecx, esi
        W32(c.esp + 0x40u, 0x1u);  // 004CE6DA mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0045CC80, 0x004CE6E7);  // 004CE6E2 call 0x0045CC80
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CE6E7 mov dword ptr [esp+0x38], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CE6F0 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CE6F2 sub esp, 0x0C
    c.ecx = c.esp;  // 004CE6F5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CE6F7 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CE6FB push eax
    W32(c.ecx, c.ebx);  // 004CE6FC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CE6FE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CE701 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CE709);  // 004CE704 call 0x0045C270
    Push(c, c.ecx);  // 004CE709 push ecx
    c.eax = c.esp;  // 004CE70A mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CE70C lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CE710 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CE714 push ecx
    W32(c.eax, c.ebp);  // 004CE715 mov [eax], ebp
    CallAt(c, 0x004C6850, 0x004CE71C);  // 004CE717 call 0x004C6850
    c.esi = R32(c.eax);  // 004CE71C mov esi, [eax]
    Push(c, c.esi);  // 004CE71E push esi
    CallAt(c, R32(0x922214u), 0x004CE725);  // 004CE71F call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CE725 add esp, 0x18
    if (c.eax != 0) {  // 004CE72A jz 0x004CE746
        Push(c, c.ecx);  // 004CE72C push ecx
        c.eax = c.esp;  // 004CE72D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CE72F mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CE733 push ecx
        W32(c.eax, c.esi);  // 004CE734 mov [eax], esi
        c.eax = c.esp;  // 004CE736 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CE738 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004CE73C mov [eax], ebp
        CallAt(c, 0x004CB4F0, 0x004CE743);  // 004CE73E call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CE743 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CE746 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CE750);  // 004CE74B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CE750 add esp, 0x04
    goto loc_004CE540;  // 004CE753 jmp 0x004CE540
}

// BroLvl_tunisia_WaitLoop_4CEA46 (004CEA46): a piece of FUN_004ce9d0 (+0x76); calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait; the script interface's 0x922214, 0x922210; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitLoop_4CEA46(X86Context& c) {
    goto loc_004CEA46;
loc_004CEA20:
    c.edi = R32(0x921D6Cu);  // 004CEA20 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004CEA26 mov eax, [edi+0x8E4]
    c.ecx = 0u;  // 004CEA2C xor ecx, ecx
    c.ebx = 0u;  // 004CEA2E xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004CEA32 setnle cl
    c.eax = c.ecx;  // 004CEA35 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CEB7E;  // 004CEA39 jz 0x004CEB7E
    c.esi = 0x1u;  // 004CEA3F mov esi, 0x01
    goto loc_004CEA50;  // 004CEA44 jmp 0x004CEA50
loc_004CEA46:
    c.esp = c.esp;  // 004CEA46 lea esp, [esp]
    c.ecx = c.ecx;  // 004CEA4D lea ecx, [ecx]
loc_004CEA50:
    c.eax = R32(c.edi + 0x8E4u);  // 004CEA50 mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004CEA56 add edi, 0x8DC
    c.ebp = c.esi - 0x1u;  // 004CEA5C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CEA61 jb 0x004CEA6F
        c.edx = c.esi + 0x3u;  // 004CEA63 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CEA66 push edx
        Push(c, c.esi);  // 004CEA67 push esi
        c.ecx = c.edi;  // 004CEA68 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CEA6F);  // 004CEA6A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CEA6F mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CEA71 add eax, ebx
    c.eax = R32(c.eax);  // 004CEA73 mov eax, [eax]
    Push(c, c.eax);  // 004CEA75 push eax
    CallAt(c, R32(0x922214u), 0x004CEA7C);  // 004CEA76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CEA7C add esp, 0x04
    if (c.eax == 0) goto loc_004CEB52;  // 004CEA81 jz 0x004CEB52
    c.edi = R32(0x921D6Cu);  // 004CEA87 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004CEA8D mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004CEA93 add edi, 0x8DC
    if (c.ebp >= c.eax) {  // 004CEA9B jb 0x004CEAA9
        c.ecx = c.esi + 0x3u;  // 004CEA9D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CEAA0 push ecx
        Push(c, c.esi);  // 004CEAA1 push esi
        c.ecx = c.edi;  // 004CEAA2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CEAA9);  // 004CEAA4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CEAA9 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CEAAB add eax, ebx
    c.eax = R32(c.eax);  // 004CEAAD mov eax, [eax]
    Push(c, c.eax);  // 004CEAAF push eax
    CallAt(c, R32(0x922210u), 0x004CEAB6);  // 004CEAB0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CEAB6 add esp, 0x04
    if (c.eax == 0) goto loc_004CEB52;  // 004CEABB jz 0x004CEB52
    c.edi = R32(0x921D6Cu);  // 004CEAC1 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004CEAC7 mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004CEACD add edi, 0x8DC
    if (c.ebp >= c.eax) {  // 004CEAD5 jb 0x004CEAE3
        c.edx = c.esi + 0x3u;  // 004CEAD7 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CEADA push edx
        Push(c, c.esi);  // 004CEADB push esi
        c.ecx = c.edi;  // 004CEADC mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CEAE3);  // 004CEADE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CEAE3 mov eax, [edi]
    Push(c, c.ecx);  // 004CEAE5 push ecx
    c.eax = c.eax + c.ebx;  // 004CEAE6 add eax, ebx
    c.eax = R32(c.eax);  // 004CEAE8 mov eax, [eax]
    c.ecx = c.esp;  // 004CEAEA mov ecx, esp
    W32(c.ecx, c.eax);  // 004CEAEC mov [ecx], eax
    c.ecx = R32(c.esp + 0x44u);  // 004CEAEE mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esp);  // 004CEAF2 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CEAF6 push ecx
    CallAt(c, 0x0011DB20, 0x004CEAFC);  // 004CEAF7 call 0x0011DB20
    c.edi = c.eax;  // 004CEAFC mov edi, eax
    c.ebp = 0u;  // 004CEAFE xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CEB00 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CEB05 jnz 0x004CEB0C
        c.edi = 0x922E94u;  // 004CEB07 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CEB0C push 0xB527D7F6
    c.ecx = c.edi;  // 004CEB11 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CEB18);  // 004CEB13 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CEB1A jnz 0x004CEB45
        W32(c.esp + 0x1Cu, c.ebp);  // 004CEB1C mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CEB20 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CEB24 mov [esp+0x24], ebp
        c.edx = c.esp + 0x1Cu;  // 004CEB28 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004CEB2C push edx
        Push(c, 0xB527D7F6u);  // 004CEB2D push 0xB527D7F6
        c.ecx = c.edi;  // 004CEB32 mov ecx, edi
        W32(c.esp + 0x44u, c.ebp);  // 004CEB34 mov [esp+0x44], ebp
        CallAt(c, 0x0045CC80, 0x004CEB3D);  // 004CEB38 call 0x0045CC80
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004CEB3D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CEB45 mov eax, [eax]
    Push(c, c.eax);  // 004CEB47 push eax
    CallAt(c, 0x001A8840, 0x004CEB4D);  // 004CEB48 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CEB4D add esp, 0x08
    goto loc_004CEB54;  // 004CEB50 jmp 0x004CEB54
loc_004CEB52:
    c.ebp = 0u;  // 004CEB52 xor ebp, ebp
loc_004CEB54:
    c.edi = R32(0x921D6Cu);  // 004CEB54 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004CEB5A mov eax, [edi+0x8E4]
    c.esi = c.esi + 1u;  // 004CEB60 inc esi
    c.edx = 0u;  // 004CEB61 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 004CEB63 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 004CEB66 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CEB6B setl dl
    c.eax = c.edx;  // 004CEB6E mov eax, edx
    if (c.eax != c.ebp) goto loc_004CEA50;  // 004CEB72 jnz 0x004CEA50
    c.ebp = R32(c.esp + 0x40u);  // 004CEB78 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 004CEB7C xor ebx, ebx
loc_004CEB7E:
    Push(c, c.ebp);  // 004CEB7E push ebp
    CallAt(c, 0x0011DB20, 0x004CEB84);  // 004CEB7F call 0x0011DB20
    c.esi = c.eax;  // 004CEB84 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CEB86 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CEB8B jnz 0x004CEB92
        c.esi = 0x922E94u;  // 004CEB8D mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CEB92 push 0xB527D7F6
    c.ecx = c.esi;  // 004CEB97 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CEB9E);  // 004CEB99 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CEBA0 jnz 0x004CEBD0
        W32(c.esp + 0x24u, c.ebx);  // 004CEBA2 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 004CEBA6 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CEBAA mov [esp+0x2C], ebx
        c.eax = c.esp + 0x24u;  // 004CEBAE lea eax, [esp+0x24]
        Push(c, c.eax);  // 004CEBB2 push eax
        Push(c, 0xB527D7F6u);  // 004CEBB3 push 0xB527D7F6
        c.ecx = c.esi;  // 004CEBB8 mov ecx, esi
        W32(c.esp + 0x40u, 0x1u);  // 004CEBBA mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0045CC80, 0x004CEBC7);  // 004CEBC2 call 0x0045CC80
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CEBC7 mov dword ptr [esp+0x38], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CEBD0 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CEBD2 sub esp, 0x0C
    c.ecx = c.esp;  // 004CEBD5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CEBD7 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CEBDB push eax
    W32(c.ecx, c.ebx);  // 004CEBDC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CEBDE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CEBE1 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CEBE9);  // 004CEBE4 call 0x0045C270
    Push(c, c.ecx);  // 004CEBE9 push ecx
    c.eax = c.esp;  // 004CEBEA mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CEBEC lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CEBF0 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CEBF4 push ecx
    W32(c.eax, c.ebp);  // 004CEBF5 mov [eax], ebp
    CallAt(c, 0x004C6850, 0x004CEBFC);  // 004CEBF7 call 0x004C6850
    c.esi = R32(c.eax);  // 004CEBFC mov esi, [eax]
    Push(c, c.esi);  // 004CEBFE push esi
    CallAt(c, R32(0x922214u), 0x004CEC05);  // 004CEBFF call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CEC05 add esp, 0x18
    if (c.eax != 0) {  // 004CEC0A jz 0x004CEC26
        Push(c, c.ecx);  // 004CEC0C push ecx
        c.eax = c.esp;  // 004CEC0D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CEC0F mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CEC13 push ecx
        W32(c.eax, c.esi);  // 004CEC14 mov [eax], esi
        c.eax = c.esp;  // 004CEC16 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CEC18 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004CEC1C mov [eax], ebp
        CallAt(c, 0x004CB4F0, 0x004CEC23);  // 004CEC1E call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CEC23 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CEC26 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CEC30);  // 004CEC2B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CEC30 add esp, 0x04
    goto loc_004CEA20;  // 004CEC33 jmp 0x004CEA20
}

// BroLvl_tunisia_WaitTillLoop_4D20D0 (004D20D0): a piece of FUN_004d2080 (+0x50); the texts TUN_ADDL17_TAN_Armor; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_AppendIfValidEnt; the script interface's 0x922188, 0x92220C, 0x922214, 0x922210, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_tunisia_WaitTillLoop_4D20D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004D20D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004D20D6 push 0xFFFFFFFF
    Push(c, 0x345176u);  // 004D20D8 push 0x345176
    Push(c, c.eax);  // 004D20DD push eax
    c.eax = R32(c.esp + 0x10u);  // 004D20DE mov eax, [esp+0x10]
    W32(c.fs_base, c.esp);  // 004D20E2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004D20E9 sub esp, 0x08
    Push(c, c.ebx);  // 004D20EC push ebx
    Push(c, c.ebp);  // 004D20ED push ebp
    Push(c, c.esi);  // 004D20EE push esi
    Push(c, c.edi);  // 004D20EF push edi
    Push(c, 0x6730AE8u);  // 004D20F0 push 0x6730AE8
    Push(c, c.eax);  // 004D20F5 push eax
    CallAt(c, R32(0x922188u), 0x004D20FC);  // 004D20F6 call [0x00922188]
    c.ecx = R32(0x921D6Cu);  // 004D20FC mov ecx, [0x00921D6C]
    c.ebx = 0u;  // 004D2102 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 004D2104 add esp, 0x08
    if (c.ecx != c.ebx) {  // 004D2109 jz 0x004D2110
        c.ecx = c.ecx + 0x4u;  // 004D210B add ecx, 0x04
        goto loc_004D2112;  // 004D210E jmp 0x004D2112
    }
    c.ecx = 0u;  // 004D2110 xor ecx, ecx
loc_004D2112:
    c.eax = 0xDA7C8C8Au;  // 004D2112 mov eax, 0xDA7C8C8A
    Push(c, c.eax);  // 004D2117 push eax
    Push(c, c.ecx);  // 004D2118 push ecx
    c.ecx = R32(c.ecx);  // 004D2119 mov ecx, [ecx]
    c.eax = c.esp;  // 004D211B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D211D mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004D2121 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D2128);  // 004D2123 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004D2128 add esp, 0x08
    Push(c, 0x7FEEC4u);  // 004D212B push 0x7FEEC4
    c.ecx = c.esp + 0x14u;  // 004D2130 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D2139);  // 004D2134 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004D2139 mov eax, [0x00921D88]
    Push(c, c.ebx);  // 004D213E push ebx
    Push(c, c.ebx);  // 004D213F push ebx
    c.edx = c.esp + 0x18u;  // 004D2140 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D2144 push edx
    Push(c, c.eax);  // 004D2145 push eax
    W32(c.esp + 0x30u, c.ebx);  // 004D2146 mov [esp+0x30], ebx
    CallAt(c, R32(0x92220Cu), 0x004D2150);  // 004D214A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004D2150 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004D2153 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004D2157 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D2164);  // 004D215F call 0x0011D640
    c.edi = 0x1u;  // 004D2164 mov edi, 0x01
    W32(c.esp + 0x10u, 0x3u);  // 004D2169 mov dword ptr [esp+0x10], 0x03
loc_004D2171:
    c.esi = R32(0x921D6Cu);  // 004D2171 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D2177 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D217D add esi, 0x90C
    c.ebp = c.edi - 0x1u;  // 004D2183 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 004D2188 jb 0x004D2196
        c.ecx = c.edi + 0x3u;  // 004D218A lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 004D218D push ecx
        Push(c, c.edi);  // 004D218E push edi
        c.ecx = c.esi;  // 004D218F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D2196);  // 004D2191 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D2196 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004D2198 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004D219B add eax, ebx
    Push(c, c.edx);  // 004D219D push edx
    CallAt(c, R32(0x922214u), 0x004D21A4);  // 004D219E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D21A4 add esp, 0x04
    if (c.eax == 0) goto loc_004D22A3;  // 004D21A9 jz 0x004D22A3
    c.esi = R32(0x921D6Cu);  // 004D21AF mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D21B5 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D21BB add esi, 0x90C
    if (c.ebp >= c.eax) {  // 004D21C3 jb 0x004D21D1
        c.eax = c.edi + 0x3u;  // 004D21C5 lea eax, [edi+0x03]
        Push(c, c.eax);  // 004D21C8 push eax
        Push(c, c.edi);  // 004D21C9 push edi
        c.ecx = c.esi;  // 004D21CA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D21D1);  // 004D21CC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D21D1 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 004D21D3 add eax, ebx
    c.eax = R32(c.eax);  // 004D21D5 mov eax, [eax]
    Push(c, c.eax);  // 004D21D7 push eax
    CallAt(c, R32(0x922210u), 0x004D21DE);  // 004D21D8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D21DE add esp, 0x04
    if (c.eax == 0) goto loc_004D22A3;  // 004D21E3 jz 0x004D22A3
    c.esi = R32(0x921D6Cu);  // 004D21E9 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D21EF mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D21F5 add esi, 0x90C
    if (c.ebp >= c.eax) {  // 004D21FD jb 0x004D220B
        c.ecx = c.edi + 0x3u;  // 004D21FF lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 004D2202 push ecx
        Push(c, c.edi);  // 004D2203 push edi
        c.ecx = c.esi;  // 004D2204 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D220B);  // 004D2206 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D220B mov eax, [esi]
    c.esi = R32(c.eax + c.ebx * 1);  // 004D220D mov esi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004D2210 add eax, ebx
    Push(c, 0xCu);  // 004D2212 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D221A);  // 004D2214 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D221A add esp, 0x04
    if (c.eax != 0) {  // 004D221F jz 0x004D2233
        W32(c.eax, 0x7F5BA0u);  // 004D2221 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D2227 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.esi);  // 004D222E mov [eax+0x08], esi
        goto loc_004D2235;  // 004D2231 jmp 0x004D2235
    }
    c.eax = 0u;  // 004D2233 xor eax, eax
loc_004D2235:
    Push(c, 0x0u);  // 004D2235 push 0x00
    Push(c, c.eax);  // 004D2237 push eax
    Push(c, c.esi);  // 004D2238 push esi
    Push(c, 0x0u);  // 004D2239 push 0x00
    Push(c, 0x0u);  // 004D223B push 0x00
    Push(c, 0x0u);  // 004D223D push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D2245);  // 004D223F call [0x0092216C]
    c.edx = R32(c.esp + 0x40u);  // 004D2245 mov edx, [esp+0x40]
    c.esp = c.esp + 0x14u;  // 004D2249 add esp, 0x14
    c.eax = c.esp;  // 004D224C mov eax, esp
    W32(c.eax, c.edx);  // 004D224E mov [eax], edx
    c.esi = R32(0x921D6Cu);  // 004D2250 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D2256 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D225C add esi, 0x90C
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x18u, c.esp);  // 004D2264 mov [esp+0x18], esp
    if (ua >= ub) {  // 004D2268 jb 0x004D2276
        c.eax = c.edi + 0x3u;  // 004D226A lea eax, [edi+0x03]
        Push(c, c.eax);  // 004D226D push eax
        Push(c, c.edi);  // 004D226E push edi
        c.ecx = c.esi;  // 004D226F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D2276);  // 004D2271 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D2276 mov esi, [esi]
    c.esi = c.esi + c.ebx;  // 004D2278 add esi, ebx
    c.esi = R32(c.esi);  // 004D227A mov esi, [esi]
    Push(c, c.esi);  // 004D227C push esi
    CallAt(c, 0x0011DB20, 0x004D2282);  // 004D227D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D2282 add esp, 0x04
    if (c.eax == 0) {  // 004D2287 jnz 0x004D228E
        c.eax = 0x922E94u;  // 004D2289 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D228E push 0xB527D7F6
    c.ecx = c.eax;  // 004D2293 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004D229A);  // 004D2295 call 0x0045CD50
    Push(c, c.eax);  // 004D229A push eax
    CallAt(c, 0x001A8840, 0x004D22A0);  // 004D229B call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004D22A0 add esp, 0x08
loc_004D22A3:
    c.eax = R32(c.esp + 0x10u);  // 004D22A3 mov eax, [esp+0x10]
    c.edi = c.edi + 1u;  // 004D22A7 inc edi
    c.ebx = c.ebx + 0x4u;  // 004D22A8 add ebx, 0x04
    c.eax = c.eax - 1u;  // 004D22AB dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 004D22AC mov [esp+0x10], eax
    if (ua != 0) goto loc_004D2171;  // 004D22B0 jnz 0x004D2171
    c.ecx = R32(c.esp + 0x18u);  // 004D22B6 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004D22BA pop edi
    c.esi = Pop(c);  // 004D22BB pop esi
    c.ebp = Pop(c);  // 004D22BC pop ebp
    W32(c.fs_base, c.ecx);  // 004D22BD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D22C4 pop ebx
    c.esp = c.esp + 0x14u;  // 004D22C5 add esp, 0x14
    return Ret(c);  // 004D22C8 ret
}

// BroLvl_tunisia__event6_EnemyReinforcements_WaitTill_4D5130 (004D5130): a piece of Bro_tunisia2__event6_EnemyReinforcements (+0x8E0); calls Scr_AddThreadImport, BroLvl_tunisia_Event7Flak1, Scr_WaitTill, Scr_WaitFrames, BroLvl_tunisia_Event7Flak2, BroLvl_tunisia_Event7Flak3; the script interface's 0x9221A4
void BroLvl_tunisia__event6_EnemyReinforcements_WaitTill_4D5130(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004D5130 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D5137 jz 0x004D513E
        c.eax = c.eax + 0x4u;  // 004D5139 add eax, 0x04
        goto loc_004D5140;  // 004D513C jmp 0x004D5140
    }
    c.eax = 0u;  // 004D513E xor eax, eax
loc_004D5140:
    c.eax = R32(c.eax);  // 004D5140 mov eax, [eax]
    Push(c, 0x92F49DD0u);  // 004D5142 push 0x92F49DD0
    Push(c, c.eax);  // 004D5147 push eax
    CallAt(c, R32(0x9221A4u), 0x004D514E);  // 004D5148 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004D514E mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D5153 add esp, 0x08
    if (c.eax != 0) {  // 004D5158 jz 0x004D515F
        c.ecx = c.eax + 0x4u;  // 004D515A lea ecx, [eax+0x04]
        goto loc_004D5161;  // 004D515D jmp 0x004D5161
    }
    c.ecx = 0u;  // 004D515F xor ecx, ecx
loc_004D5161:
    Push(c, c.ecx);  // 004D5161 push ecx
    c.ecx = R32(c.ecx);  // 004D5162 mov ecx, [ecx]
    c.eax = c.esp;  // 004D5164 mov eax, esp
    Push(c, 0x4D2540u);  // 004D5166 push 0x4D2540
    Push(c, 0x0u);  // 004D516B push 0x00
    Push(c, 0x0u);  // 004D516D push 0x00
    Push(c, 0x0u);  // 004D516F push 0x00
    Push(c, 0x0u);  // 004D5171 push 0x00
    W32(c.eax, c.ecx);  // 004D5173 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004D517A);  // 004D5175 call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004D517A mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004D517F add esp, 0x18
    if (c.eax != 0) {  // 004D5184 jz 0x004D518B
        c.ecx = c.eax + 0x4u;  // 004D5186 lea ecx, [eax+0x04]
        goto loc_004D518D;  // 004D5189 jmp 0x004D518D
    }
    c.ecx = 0u;  // 004D518B xor ecx, ecx
loc_004D518D:
    c.edx = R32(c.ecx);  // 004D518D mov edx, [ecx]
    Push(c, c.ecx);  // 004D518F push ecx
    c.eax = c.esp;  // 004D5190 mov eax, esp
    W32(c.eax, c.edx);  // 004D5192 mov [eax], edx
    CallAt(c, 0x004C41F0, 0x004D5199);  // 004D5194 call 0x004C41F0
    c.eax = R32(0x921D6Cu);  // 004D5199 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8ACu);  // 004D519E mov ecx, [eax+0x8AC]
    c.esp = c.esp + 0x4u;  // 004D51A4 add esp, 0x04
    if (c.ecx == 0) {  // 004D51A9 jnz 0x004D51C3
        c.eax = R32(c.eax + 0x4u);  // 004D51AB mov eax, [eax+0x04]
        c.ecx = 0x555F606Bu;  // 004D51AE mov ecx, 0x555F606B
        Push(c, c.ecx);  // 004D51B3 push ecx
        Push(c, c.ecx);  // 004D51B4 push ecx
        c.ecx = c.esp;  // 004D51B5 mov ecx, esp
        W32(c.ecx, c.eax);  // 004D51B7 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x004D51BE);  // 004D51B9 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004D51BE add esp, 0x08
        goto loc_004D51CD;  // 004D51C1 jmp 0x004D51CD
    }
    Push(c, 0x0u);  // 004D51C3 push 0x00
    CallAt(c, 0x0011E540, 0x004D51CA);  // 004D51C5 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004D51CA add esp, 0x04
loc_004D51CD:
    c.eax = R32(0x921D6Cu);  // 004D51CD mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D51D4 jz 0x004D51DB
        c.ecx = c.eax + 0x4u;  // 004D51D6 lea ecx, [eax+0x04]
        goto loc_004D51DD;  // 004D51D9 jmp 0x004D51DD
    }
    c.ecx = 0u;  // 004D51DB xor ecx, ecx
loc_004D51DD:
    Push(c, c.ecx);  // 004D51DD push ecx
    c.ecx = R32(c.ecx);  // 004D51DE mov ecx, [ecx]
    c.eax = c.esp;  // 004D51E0 mov eax, esp
    Push(c, 0x4D27C0u);  // 004D51E2 push 0x4D27C0
    Push(c, 0x0u);  // 004D51E7 push 0x00
    Push(c, 0x0u);  // 004D51E9 push 0x00
    Push(c, 0x0u);  // 004D51EB push 0x00
    Push(c, 0x0u);  // 004D51ED push 0x00
    W32(c.eax, c.ecx);  // 004D51EF mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004D51F6);  // 004D51F1 call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004D51F6 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004D51FB add esp, 0x18
    if (c.eax != 0) {  // 004D5200 jz 0x004D5207
        c.ecx = c.eax + 0x4u;  // 004D5202 lea ecx, [eax+0x04]
        goto loc_004D5209;  // 004D5205 jmp 0x004D5209
    }
    c.ecx = 0u;  // 004D5207 xor ecx, ecx
loc_004D5209:
    c.edx = R32(c.ecx);  // 004D5209 mov edx, [ecx]
    Push(c, c.ecx);  // 004D520B push ecx
    c.eax = c.esp;  // 004D520C mov eax, esp
    W32(c.eax, c.edx);  // 004D520E mov [eax], edx
    CallAt(c, 0x004C8E70, 0x004D5215);  // 004D5210 call 0x004C8E70
    c.ecx = R32(0x921D6Cu);  // 004D5215 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x884u);  // 004D521B mov eax, [ecx+0x884]
    c.esp = c.esp + 0x4u;  // 004D5221 add esp, 0x04
    if (c.eax != 0) goto loc_004D5261;  // 004D5226 jnz 0x004D5261
    c.eax = 0x55DF606Bu;  // 004D5228 mov eax, 0x55DF606B
    Push(c, c.eax);  // 004D522D push eax
    Push(c, c.ecx);  // 004D522E push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 004D522F mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 004D5232 mov eax, esp
    W32(c.eax, c.ecx);  // 004D5234 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D523B);  // 004D5236 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D523B mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D5240 add esp, 0x08
    if (c.eax != 0) {  // 004D5245 jz 0x004D524C
        c.eax = c.eax + 0x4u;  // 004D5247 add eax, 0x04
        goto loc_004D524E;  // 004D524A jmp 0x004D524E
    }
    c.eax = 0u;  // 004D524C xor eax, eax
loc_004D524E:
    c.edx = R32(c.eax);  // 004D524E mov edx, [eax]
    Push(c, 0xF8A4BF12u);  // 004D5250 push 0xF8A4BF12
    Push(c, c.edx);  // 004D5255 push edx
    CallAt(c, R32(0x9221A4u), 0x004D525C);  // 004D5256 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D525C add esp, 0x08
    goto loc_004D526B;  // 004D525F jmp 0x004D526B
loc_004D5261:
    Push(c, 0x0u);  // 004D5261 push 0x00
    CallAt(c, 0x0011E540, 0x004D5268);  // 004D5263 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004D5268 add esp, 0x04
loc_004D526B:
    c.eax = R32(0x921D6Cu);  // 004D526B mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D5272 jz 0x004D5279
        c.ecx = c.eax + 0x4u;  // 004D5274 lea ecx, [eax+0x04]
        goto loc_004D527B;  // 004D5277 jmp 0x004D527B
    }
    c.ecx = 0u;  // 004D5279 xor ecx, ecx
loc_004D527B:
    Push(c, c.ecx);  // 004D527B push ecx
    c.ecx = R32(c.ecx);  // 004D527C mov ecx, [ecx]
    c.eax = c.esp;  // 004D527E mov eax, esp
    Push(c, 0x4D29F0u);  // 004D5280 push 0x4D29F0
    Push(c, 0x0u);  // 004D5285 push 0x00
    Push(c, 0x0u);  // 004D5287 push 0x00
    Push(c, 0x0u);  // 004D5289 push 0x00
    Push(c, 0x0u);  // 004D528B push 0x00
    W32(c.eax, c.ecx);  // 004D528D mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004D5294);  // 004D528F call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004D5294 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004D5299 add esp, 0x18
    if (c.eax != 0) {  // 004D529E jz 0x004D52B2
        c.edx = R32(c.eax + 0x4u);  // 004D52A0 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 004D52A3 add eax, 0x04
        Push(c, c.ecx);  // 004D52A6 push ecx
        c.ecx = c.esp;  // 004D52A7 mov ecx, esp
        W32(c.ecx, c.edx);  // 004D52A9 mov [ecx], edx
        CallAt(c, 0x004C9250, 0x004D52B0);  // 004D52AB call 0x004C9250
        c.ecx = Pop(c);  // 004D52B0 pop ecx
        return Ret(c);  // 004D52B1 ret
    }
    c.eax = 0u;  // 004D52B2 xor eax, eax
    c.edx = R32(c.eax);  // 004D52B4 mov edx, [eax]
    Push(c, c.ecx);  // 004D52B6 push ecx
    c.ecx = c.esp;  // 004D52B7 mov ecx, esp
    W32(c.ecx, c.edx);  // 004D52B9 mov [ecx], edx
    CallAt(c, 0x004C9250, 0x004D52C0);  // 004D52BB call 0x004C9250
    c.ecx = Pop(c);  // 004D52C0 pop ecx
    return Ret(c);  // 004D52C1 ret
}

// BroLvl_tunisia_WaitTillLoop_4DBE60 (004DBE60): calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, Scr_WaitTill; the script interface's 0x922188, 0x92222C, 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitTillLoop_4DBE60(X86Context& c) {
    c.esp = c.esp - 0x58u;  // 004DBE60 sub esp, 0x58
    Push(c, c.ebx);  // 004DBE63 push ebx
    Push(c, c.ebp);  // 004DBE64 push ebp
    Push(c, c.esi);  // 004DBE65 push esi
    c.esi = R32(c.esp + 0x68u);  // 004DBE66 mov esi, [esp+0x68]
    Push(c, c.edi);  // 004DBE6A push edi
    Push(c, 0x6730AE8u);  // 004DBE6B push 0x6730AE8
    Push(c, c.esi);  // 004DBE70 push esi
    CallAt(c, R32(0x922188u), 0x004DBE77);  // 004DBE71 call [0x00922188]
    c.eax = R32(c.esp + 0x78u);  // 004DBE77 mov eax, [esp+0x78]
    Push(c, 0xA79D83C5u);  // 004DBE7B push 0xA79D83C5
    Push(c, c.eax);  // 004DBE80 push eax
    CallAt(c, R32(0x922188u), 0x004DBE87);  // 004DBE81 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 004DBE87 add esp, 0x10
    c.ebx = c.ebx;  // 004DBE8A lea ebx, [ebx]
loc_004DBE90:
    Push(c, 0x64u);  // 004DBE90 push 0x64
    CallAt(c, R32(0x92222Cu), 0x004DBE98);  // 004DBE92 call [0x0092222C]
    c.ecx = 0u;  // 004DBE98 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) <= int32_t(0x5Fu)) ? 1u : 0u);  // 004DBE9D setle cl
    Push(c, c.esi);  // 004DBEA0 push esi
    c.ecx = c.ecx - 1u;  // 004DBEA1 dec ecx
    c.ecx = c.ecx & 0xEF103E23u;  // 004DBEA2 and ecx, 0xEF103E23
    c.ecx = c.ecx + 0x351DE5u;  // 004DBEA8 add ecx, 0x351DE5
    c.ebp = c.ecx;  // 004DBEAE mov ebp, ecx
    W32(c.esp + 0x18u, c.ebp);  // 004DBEB0 mov [esp+0x18], ebp
    CallAt(c, 0x0011DB20, 0x004DBEB9);  // 004DBEB4 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 004DBEB9 add esp, 0x08
    if (c.eax == 0) {  // 004DBEBE jnz 0x004DBEC5
        c.eax = 0x922E94u;  // 004DBEC0 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 004DBEC5 push 0xCBA2ABE2
    c.ecx = c.eax;  // 004DBECA mov ecx, eax
    CallAt(c, 0x004E9B30, 0x004DBED1);  // 004DBECC call 0x004E9B30
    c.edi = c.eax;  // 004DBED1 mov edi, eax
    c.edx = c.esp + 0x10u;  // 004DBED3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004DBED7 push edx
    c.eax = c.esp + 0x70u;  // 004DBED8 lea eax, [esp+0x70]
    Push(c, c.eax);  // 004DBEDC push eax
    c.ecx = c.edi;  // 004DBEDD mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x004DBEE4);  // 004DBEDF call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 004DBEE4 mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x6Cu);  // 004DBEE7 mov ebx, [esp+0x6C]
    if (c.ebx == c.eax) {  // 004DBEED jnz 0x004DBF12
        c.ecx = c.esp + 0x18u;  // 004DBEEF lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 004DBEF3 push ecx
        c.edx = c.esp + 0x2Cu;  // 004DBEF4 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 004DBEF8 push edx
        c.ecx = c.edi;  // 004DBEF9 mov ecx, edi
        W32(c.esp + 0x20u, c.ebp);  // 004DBEFB mov [esp+0x20], ebp
        W32(c.esp + 0x24u, 0x0u);  // 004DBEFF mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x004DBF0C);  // 004DBF07 call 0x004608A0
        c.ebx = R32(c.eax);  // 004DBF0C mov ebx, [eax]
        W32(c.esp + 0x6Cu, c.ebx);  // 004DBF0E mov [esp+0x6C], ebx
    }
    Push(c, c.esi);  // 004DBF12 push esi
    CallAt(c, 0x0011DB20, 0x004DBF18);  // 004DBF13 call 0x0011DB20
    c.edi = c.eax;  // 004DBF18 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004DBF1A add esp, 0x04
    if (c.edi == 0) {  // 004DBF1F jnz 0x004DBF26
        c.edi = 0x922E94u;  // 004DBF21 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 004DBF26 push 0x9AF3E4C4
    c.ecx = c.edi;  // 004DBF2B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004DBF32);  // 004DBF2D call 0x0011DB70
    if (c.eax == 0) {  // 004DBF34 jnz 0x004DBF43
        Push(c, c.eax);  // 004DBF36 push eax
        Push(c, 0x9AF3E4C4u);  // 004DBF37 push 0x9AF3E4C4
        c.ecx = c.edi;  // 004DBF3C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004DBF43);  // 004DBF3E call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 004DBF43 mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 004DBF46 push esi
    W32(c.eax, c.ecx);  // 004DBF47 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x004DBF4E);  // 004DBF49 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DBF4E add esp, 0x04
    if (c.eax == 0) {  // 004DBF53 jnz 0x004DBF5A
        c.eax = 0x922E94u;  // 004DBF55 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 004DBF5A push 0x1B231515
    c.ecx = c.eax;  // 004DBF5F mov ecx, eax
    CallAt(c, 0x00458DA0, 0x004DBF66);  // 004DBF61 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 004DBF66 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x70u);  // 004DBF6E mov edi, [esp+0x70]
    Push(c, c.eax);  // 004DBF72 push eax
    c.edx = c.esp + 0x3Cu;  // 004DBF73 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004DBF77 push edx
    Push(c, c.edi);  // 004DBF78 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004DBF79 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004DBF7F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004DBF85 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x004DBF91);  // 004DBF8B call [0x00922620]
    c.eax = R32(c.esp + 0x44u);  // 004DBF91 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 004DBF95 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 004DBF99 mov edx, [esp+0x4C]
    Push(c, c.esi);  // 004DBF9D push esi
    W32(c.esp + 0x60u, c.eax);  // 004DBF9E mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.ecx);  // 004DBFA2 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 004DBFA6 mov [esp+0x68], edx
    CallAt(c, 0x0011DB20, 0x004DBFAF);  // 004DBFAA call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 004DBFAF add esp, 0x10
    if (c.eax == 0) {  // 004DBFB4 jnz 0x004DBFBB
        c.eax = 0x922E94u;  // 004DBFB6 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 004DBFBB push 0x1B231515
    c.ecx = c.eax;  // 004DBFC0 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x004DBFC7);  // 004DBFC2 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 004DBFC7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 004DBFCF push eax
    c.eax = c.esp + 0x48u;  // 004DBFD0 lea eax, [esp+0x48]
    Push(c, c.eax);  // 004DBFD4 push eax
    Push(c, c.edi);  // 004DBFD5 push edi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DBFD6 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004DBFDC movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004DBFE2 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DBFEE);  // 004DBFE8 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 004DBFEE mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 004DBFF2 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 004DBFF6 mov eax, [esp+0x58]
    Push(c, c.esi);  // 004DBFFA push esi
    W32(c.esp + 0x6Cu, c.ecx);  // 004DBFFB mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 004DBFFF mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 004DC003 mov [esp+0x74], eax
    CallAt(c, 0x0011DB20, 0x004DC00C);  // 004DC007 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 004DC00C add esp, 0x10
    if (c.eax == 0) {  // 004DC011 jnz 0x004DC018
        c.eax = 0x922E94u;  // 004DC013 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 004DC018 push 0xCBA2ABE2
    c.ecx = c.eax;  // 004DC01D mov ecx, eax
    CallAt(c, 0x004E9B30, 0x004DC024);  // 004DC01F call 0x004E9B30
    c.ecx = c.esp + 0x10u;  // 004DC024 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DC028 push ecx
    c.edi = c.eax;  // 004DC029 mov edi, eax
    c.edx = c.esp + 0x18u;  // 004DC02B lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DC02F push edx
    c.ecx = c.edi;  // 004DC030 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x004DC037);  // 004DC032 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 004DC037 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004DC03A mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004DC040 jnz 0x004DC065
        c.eax = c.esp + 0x20u;  // 004DC042 lea eax, [esp+0x20]
        Push(c, c.eax);  // 004DC046 push eax
        c.ecx = c.esp + 0x34u;  // 004DC047 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 004DC04B push ecx
        c.ecx = c.edi;  // 004DC04C mov ecx, edi
        W32(c.esp + 0x28u, c.ebp);  // 004DC04E mov [esp+0x28], ebp
        W32(c.esp + 0x2Cu, 0x0u);  // 004DC052 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x004DC05F);  // 004DC05A call 0x004608A0
        c.eax = R32(c.eax);  // 004DC05F mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 004DC061 mov [esp+0x14], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 004DC065 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 004DC068 push eax
    c.edx = c.esp + 0x54u;  // 004DC069 lea edx, [esp+0x54]
    Push(c, c.edx);  // 004DC06D push edx
    c.eax = c.esp + 0x64u;  // 004DC06E lea eax, [esp+0x64]
    Push(c, c.eax);  // 004DC072 push eax
    Push(c, 0x54E3B2B6u);  // 004DC073 push 0x54E3B2B6
    Push(c, c.esi);  // 004DC078 push esi
    CallAt(c, R32(0x9224C0u), 0x004DC07F);  // 004DC079 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 004DC07F add esp, 0x14
    c.eax = 0x54E3B2B6u;  // 004DC082 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DC087 push eax
    Push(c, c.ecx);  // 004DC088 push ecx
    c.eax = c.esp;  // 004DC089 mov eax, esp
    W32(c.eax, c.esi);  // 004DC08B mov [eax], esi
    CallAt(c, 0x0011E570, 0x004DC092);  // 004DC08D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DC092 add esp, 0x08
    goto loc_004DBE90;  // 004DC095 jmp 0x004DBE90
}

// BroLvl_tunisia_Wait_4DC3F0 (004DC3F0): the texts flak_reload; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, ScrField_2E267BEB_IsDefined_TUNISIA, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x922214, 0x922238, 0x9221A4, 0x9228D4, 0x922B20, 0x922444, 0x922928, 0x92216C, 0x9221DC; an SEH frame
void BroLvl_tunisia_Wait_4DC3F0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004DC3F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004DC3F6 push 0xFFFFFFFF
    Push(c, 0x345681u);  // 004DC3F8 push 0x345681
    Push(c, c.eax);  // 004DC3FD push eax
    W32(c.fs_base, c.esp);  // 004DC3FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004DC405 sub esp, 0x1C
    Push(c, c.ebx);  // 004DC408 push ebx
    Push(c, c.esi);  // 004DC409 push esi
    Push(c, c.edi);  // 004DC40A push edi
    c.edi = R32(c.esp + 0x3Cu);  // 004DC40B mov edi, [esp+0x3C]
    Push(c, 0x6730AE8u);  // 004DC40F push 0x6730AE8
    Push(c, c.edi);  // 004DC414 push edi
    CallAt(c, R32(0x922188u), 0x004DC41B);  // 004DC415 call [0x00922188]
    c.ebx = R32(c.esp + 0x48u);  // 004DC41B mov ebx, [esp+0x48]
    Push(c, c.ebx);  // 004DC41F push ebx
    CallAt(c, R32(0x922214u), 0x004DC426);  // 004DC420 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004DC426 add esp, 0x0C
    if (c.eax != 0) {  // 004DC42B jz 0x004DC462
        Push(c, c.edi);  // 004DC42D push edi
        CallAt(c, 0x0011DB20, 0x004DC433);  // 004DC42E call 0x0011DB20
        c.esi = c.eax;  // 004DC433 mov esi, eax
        c.esp = c.esp + 0x4u;  // 004DC435 add esp, 0x04
        if (c.esi == 0) {  // 004DC43A jnz 0x004DC441
            c.esi = 0x922E94u;  // 004DC43C mov esi, 0x922E94
        }
        Push(c, 0x2E267BEBu);  // 004DC441 push 0x2E267BEB
        c.ecx = c.esi;  // 004DC446 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x004DC44D);  // 004DC448 call 0x0011DB70
        if (c.eax == 0) {  // 004DC44F jnz 0x004DC45E
            Push(c, c.eax);  // 004DC451 push eax
            Push(c, 0x2E267BEBu);  // 004DC452 push 0x2E267BEB
            c.ecx = c.esi;  // 004DC457 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x004DC45E);  // 004DC459 call 0x0011EA10
        }
        W32(c.eax, c.ebx);  // 004DC45E mov [eax], ebx
        goto loc_004DC481;  // 004DC460 jmp 0x004DC481
    }
    Push(c, 0x40000000u);  // 004DC462 push 0x40000000
    Push(c, 0x3F000000u);  // 004DC467 push 0x3F000000
    CallAt(c, R32(0x922238u), 0x004DC472);  // 004DC46C call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 004DC472 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 004DC476 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x004DC47E);  // 004DC479 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DC47E add esp, 0x04
loc_004DC481:
    Push(c, c.ecx);  // 004DC481 push ecx
    c.eax = c.esp;  // 004DC482 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004DC484 mov [esp+0x40], esp
    c.esi = c.esp + 0x40u;  // 004DC488 lea esi, [esp+0x40]
    W32(c.eax, c.edi);  // 004DC48C mov [eax], edi
    CallAt(c, 0x004BAD90, 0x004DC493);  // 004DC48E call 0x004BAD90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DC493 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004DC495 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_004DC5BC;  // 004DC49A jz 0x004DC5BC
    Push(c, 0x65544C4u);  // 004DC4A0 push 0x65544C4
    Push(c, c.edi);  // 004DC4A5 push edi
    CallAt(c, R32(0x9221A4u), 0x004DC4AC);  // 004DC4A6 call [0x009221A4]
    Push(c, c.edi);  // 004DC4AC push edi
    CallAt(c, R32(0x9228D4u), 0x004DC4B3);  // 004DC4AD call [0x009228D4]
    Push(c, c.edi);  // 004DC4B3 push edi
    CallAt(c, 0x0011DB20, 0x004DC4B9);  // 004DC4B4 call 0x0011DB20
    c.esi = c.eax;  // 004DC4B9 mov esi, eax
    c.esp = c.esp + 0x10u;  // 004DC4BB add esp, 0x10
    if (c.esi == 0) {  // 004DC4C0 jnz 0x004DC4C7
        c.esi = 0x922E94u;  // 004DC4C2 mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 004DC4C7 push 0x2E267BEB
    c.ecx = c.esi;  // 004DC4CC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004DC4D3);  // 004DC4CE call 0x0011DB70
    if (c.eax == 0) {  // 004DC4D5 jnz 0x004DC4E4
        Push(c, c.eax);  // 004DC4D7 push eax
        Push(c, 0x2E267BEBu);  // 004DC4D8 push 0x2E267BEB
        c.ecx = c.esi;  // 004DC4DD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004DC4E4);  // 004DC4DF call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 004DC4E4 mov eax, [eax]
    Push(c, c.eax);  // 004DC4E6 push eax
    c.ecx = c.esp + 0x20u;  // 004DC4E7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004DC4EB push ecx
    CallAt(c, R32(0x922B20u), 0x004DC4F2);  // 004DC4EC call [0x00922B20]
    c.edx = R32(c.eax);  // 004DC4F2 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 004DC4F4 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 004DC4F8 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 004DC4FB mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004DC4FF mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 004DC502 push 0x44834000
    c.eax = c.esp + 0x1Cu;  // 004DC507 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004DC50B push eax
    Push(c, 0x40400000u);  // 004DC50C push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 004DC511 push 0x3ECCCCCD
    W32(c.esp + 0x30u, c.edx);  // 004DC516 mov [esp+0x30], edx
    CallAt(c, R32(0x922444u), 0x004DC520);  // 004DC51A call [0x00922444]
    Push(c, 0x10u);  // 004DC520 push 0x10
    CallAt(c, R32(0x922928u), 0x004DC528);  // 004DC522 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004DC528 add esp, 0x1C
    if (c.eax != 0) {  // 004DC52D jz 0x004DC548
        W32(c.eax, 0x7F4B00u);  // 004DC52F mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x4DC320u);  // 004DC535 mov dword ptr [eax+0x04], 0x4DC320
        W32(c.eax + 0x8u, c.edi);  // 004DC53C mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x32AA25u);  // 004DC53F mov dword ptr [eax+0x0C], 0x32AA25
        goto loc_004DC54A;  // 004DC546 jmp 0x004DC54A
    }
    c.eax = 0u;  // 004DC548 xor eax, eax
loc_004DC54A:
    Push(c, 0x0u);  // 004DC54A push 0x00
    Push(c, c.eax);  // 004DC54C push eax
    Push(c, c.edi);  // 004DC54D push edi
    Push(c, 0x0u);  // 004DC54E push 0x00
    Push(c, 0x0u);  // 004DC550 push 0x00
    Push(c, 0x0u);  // 004DC552 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DC55A);  // 004DC554 call [0x0092216C]
    Push(c, 0x3F800000u);  // 004DC55A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004DC564);  // 004DC55F call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 004DC564 add esp, 0x1C
    Push(c, 0x7FF3DCu);  // 004DC567 push 0x7FF3DC
    c.ecx = c.esp + 0x10u;  // 004DC56C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004DC575);  // 004DC570 call 0x0011EB50
    Push(c, 0x0u);  // 004DC575 push 0x00
    Push(c, 0x0u);  // 004DC577 push 0x00
    Push(c, 0x0u);  // 004DC579 push 0x00
    c.ecx = c.esp + 0x18u;  // 004DC57B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004DC57F push ecx
    Push(c, c.edi);  // 004DC580 push edi
    W32(c.esp + 0x44u, 0x0u);  // 004DC581 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221DCu), 0x004DC58F);  // 004DC589 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004DC58F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004DC592 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004DC596 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004DC5A3);  // 004DC59E call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 004DC5A3 mov eax, [esp+0x38]
    W8(c.eax, uint8_t(0x1u));  // 004DC5A7 mov byte ptr [eax], 0x01
    c.ecx = R32(c.esp + 0x28u);  // 004DC5AA mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 004DC5AE mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004DC5B5 pop edi
    c.esi = Pop(c);  // 004DC5B6 pop esi
    c.ebx = Pop(c);  // 004DC5B7 pop ebx
    c.esp = c.esp + 0x28u;  // 004DC5B8 add esp, 0x28
    return Ret(c);  // 004DC5BB ret
loc_004DC5BC:
    c.eax = R32(c.esp + 0x38u);  // 004DC5BC mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x28u);  // 004DC5C0 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 004DC5C4 pop edi
    c.esi = Pop(c);  // 004DC5C5 pop esi
    W8(c.eax, uint8_t(0x0u));  // 004DC5C6 mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 004DC5C9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004DC5D0 pop ebx
    c.esp = c.esp + 0x28u;  // 004DC5D1 add esp, 0x28
    return Ret(c);  // 004DC5D4 ret
}

// BroLvl_tunisia_WaitFramesLoop_4DCEC0 (004DCEC0): calls Scr_WaitFrames, BroLvl_tunisia_EntFlagD4D42A1D, ScrField_D4D42A1D_TUNISIA, Scr_WaitTill, FUN_004dc3f0, ScriptString_Copy, BroLvl_tunisia_MuzzleFlashShot, Scr_Wait; the script interface's 0x922188, 0x9221A4, 0x9228CC, 0x922B94, 0x922B20, 0x922558; a loop
void BroLvl_tunisia_WaitFramesLoop_4DCEC0(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 004DCEC0 sub esp, 0x18
    Push(c, c.ebx);  // 004DCEC3 push ebx
    Push(c, c.ebp);  // 004DCEC4 push ebp
    Push(c, c.esi);  // 004DCEC5 push esi
    Push(c, c.edi);  // 004DCEC6 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 004DCEC7 mov edi, [esp+0x2C]
    Push(c, 0x6730AE8u);  // 004DCECB push 0x6730AE8
    Push(c, c.edi);  // 004DCED0 push edi
    CallAt(c, R32(0x922188u), 0x004DCED7);  // 004DCED1 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 004DCED7 push 0xA79D83C5
    Push(c, c.edi);  // 004DCEDC push edi
    CallAt(c, R32(0x922188u), 0x004DCEE3);  // 004DCEDD call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 004DCEE3 push 0xBC55CF1E
    Push(c, c.edi);  // 004DCEE8 push edi
    CallAt(c, R32(0x9221A4u), 0x004DCEEF);  // 004DCEE9 call [0x009221A4]
    Push(c, 0x0u);  // 004DCEEF push 0x00
    CallAt(c, 0x0011E540, 0x004DCEF6);  // 004DCEF1 call 0x0011E540
    Push(c, 0xBC55CF1Eu);  // 004DCEF6 push 0xBC55CF1E
    Push(c, c.edi);  // 004DCEFB push edi
    CallAt(c, R32(0x922188u), 0x004DCF02);  // 004DCEFC call [0x00922188]
    c.esp = c.esp + 0x20u;  // 004DCF02 add esp, 0x20
    c.eax = c.esp;  // 004DCF05 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004DCF07 mov [esp+0x30], esp
    c.esi = c.esp + 0x30u;  // 004DCF0B lea esi, [esp+0x30]
    W32(c.eax, c.edi);  // 004DCF0F mov [eax], edi
    CallAt(c, 0x004BAB20, 0x004DCF16);  // 004DCF11 call 0x004BAB20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DCF16 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004DCF18 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_004DCF45;  // 004DCF1D jz 0x004DCF45
    Push(c, c.ecx);  // 004DCF1F push ecx
    c.eax = c.esp;  // 004DCF20 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004DCF22 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 004DCF26 mov [eax], edi
    CallAt(c, 0x004BAAD0, 0x004DCF2D);  // 004DCF28 call 0x004BAAD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DCF2D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004DCF2F add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_004DCF45;  // 004DCF34 jz 0x004DCF45
    Push(c, 0xA79D83C5u);  // 004DCF36 push 0xA79D83C5
    Push(c, c.edi);  // 004DCF3B push edi
    CallAt(c, R32(0x9221A4u), 0x004DCF42);  // 004DCF3C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004DCF42 add esp, 0x08
loc_004DCF45:
    c.xmm[0] = X86Xmm{};  // 004DCF45 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x30u);  // 004DCF48 mov esi, [esp+0x30]
    c.eax = c.esp + 0x10u;  // 004DCF4C lea eax, [esp+0x10]
    Push(c, c.eax);  // 004DCF50 push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004DCF51 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004DCF57 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 004DCF5D movss xmm0, dword ptr [0x0083ECD8]
    Push(c, c.esi);  // 004DCF65 push esi
    Push(c, c.edi);  // 004DCF66 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004DCF67 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9228CCu), 0x004DCF73);  // 004DCF6D call [0x009228CC]
    c.ecx = R32(c.esp + 0x40u);  // 004DCF73 mov ecx, [esp+0x40]
    c.eax = R32(0x922EB4u);  // 004DCF77 mov eax, [0x00922EB4]
    c.esp = c.esp + 0xCu;  // 004DCF7C add esp, 0x0C
    if (c.ecx == c.eax) goto loc_004DD031;  // 004DCF81 jz 0x004DD031
    c.eax = R32(0x921D6Cu);  // 004DCF87 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004DCF8E jz 0x004DCF95
        c.eax = c.eax + 0x4u;  // 004DCF90 add eax, 0x04
        goto loc_004DCF97;  // 004DCF93 jmp 0x004DCF97
    }
    c.eax = 0u;  // 004DCF95 xor eax, eax
loc_004DCF97:
    c.edx = R32(c.eax);  // 004DCF97 mov edx, [eax]
    Push(c, c.ecx);  // 004DCF99 push ecx
    Push(c, c.ecx);  // 004DCF9A push ecx
    c.ecx = c.esp;  // 004DCF9B mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004DCF9D mov [esp+0x34], esp
    W32(c.ecx, c.edx);  // 004DCFA1 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x004DCFA8);  // 004DCFA3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DCFA8 add esp, 0x08
loc_004DCFAB:
    Push(c, 0x1u);  // 004DCFAB push 0x01
    Push(c, c.esi);  // 004DCFAD push esi
    CallAt(c, R32(0x922B94u), 0x004DCFB4);  // 004DCFAE call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 004DCFB4 add esp, 0x04
    W32(c.esp + 0x30u, c.esp);  // 004DCFB7 mov [esp+0x30], esp
    c.eax = c.esp;  // 004DCFBB mov eax, esp
    Push(c, c.ecx);  // 004DCFBD push ecx
    W32(c.eax, c.esi);  // 004DCFBE mov [eax], esi
    c.eax = c.esp;  // 004DCFC0 mov eax, esp
    W32(c.eax, c.edi);  // 004DCFC2 mov [eax], edi
    c.eax = c.esp + 0x34u;  // 004DCFC4 lea eax, [esp+0x34]
    W32(c.esp + 0x34u, c.esp);  // 004DCFC8 mov [esp+0x34], esp
    Push(c, c.eax);  // 004DCFCC push eax
    CallAt(c, 0x004DC3F0, 0x004DCFD2);  // 004DCFCD call 0x004DC3F0
    c.ecx = c.esp + 0x28u;  // 004DCFD2 lea ecx, [esp+0x28]
    Push(c, c.esi);  // 004DCFD6 push esi
    Push(c, c.ecx);  // 004DCFD7 push ecx
    CallAt(c, R32(0x922B20u), 0x004DCFDE);  // 004DCFD8 call [0x00922B20]
    c.edx = R32(c.eax);  // 004DCFDE mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 004DCFE0 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 004DCFE4 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 004DCFE7 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 004DCFEB mov edx, [eax+0x08]
    c.eax = c.esp + 0x24u;  // 004DCFEE lea eax, [esp+0x24]
    Push(c, c.eax);  // 004DCFF2 push eax
    Push(c, 0x42480000u);  // 004DCFF3 push 0x42480000
    Push(c, c.esi);  // 004DCFF8 push esi
    W32(c.esp + 0x38u, c.edx);  // 004DCFF9 mov [esp+0x38], edx
    CallAt(c, R32(0x922558u), 0x004DD003);  // 004DCFFD call [0x00922558]
    Push(c, 0x2F89DFA3u);  // 004DD003 push 0x2F89DFA3
    Push(c, c.edi);  // 004DD008 push edi
    CallAt(c, R32(0x9221A4u), 0x004DD00F);  // 004DD009 call [0x009221A4]
    c.esp = c.esp + 0x28u;  // 004DD00F add esp, 0x28
    c.eax = 0x6EE43305u;  // 004DD012 mov eax, 0x6EE43305
    Push(c, c.eax);  // 004DD017 push eax
    Push(c, c.ecx);  // 004DD018 push ecx
    c.eax = c.esp;  // 004DD019 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004DD01B mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 004DD01F mov [eax], edi
    CallAt(c, 0x0011E570, 0x004DD026);  // 004DD021 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DD026 add esp, 0x08
    c.edi = Pop(c);  // 004DD029 pop edi
    c.esi = Pop(c);  // 004DD02A pop esi
    c.ebp = Pop(c);  // 004DD02B pop ebp
    c.ebx = Pop(c);  // 004DD02C pop ebx
    c.esp = c.esp + 0x18u;  // 004DD02D add esp, 0x18
    return Ret(c);  // 004DD030 ret
loc_004DD031:
    c.eax = 0x3D70A110u;  // 004DD031 mov eax, 0x3D70A110
    Push(c, c.eax);  // 004DD036 push eax
    Push(c, c.ecx);  // 004DD037 push ecx
    c.eax = c.esp;  // 004DD038 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004DD03A mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 004DD03E mov [eax], edi
    CallAt(c, 0x0011E570, 0x004DD045);  // 004DD040 call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 004DD045 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004DD048 movss [esp+0x18], xmm0
    c.ebp = R32(c.esp + 0x18u);  // 004DD04E mov ebp, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004DD052 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 004DD058 movss xmm0, dword ptr [0x0083ECD8]
    c.ebx = R32(c.esp + 0x1Cu);  // 004DD060 mov ebx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 004DD064 add esp, 0x08
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004DD067 movss [esp+0x18], xmm0
    c.ecx = c.ecx;  // 004DD06D lea ecx, [ecx]
loc_004DD070:
    c.ecx = R32(c.esp + 0x18u);  // 004DD070 mov ecx, [esp+0x18]
    c.esp = c.esp - 0xCu;  // 004DD074 sub esp, 0x0C
    c.eax = c.esp;  // 004DD077 mov eax, esp
    W32(c.eax, c.ebp);  // 004DD079 mov [eax], ebp
    Push(c, c.ecx);  // 004DD07B push ecx
    W32(c.eax + 0x4u, c.ebx);  // 004DD07C mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ecx);  // 004DD07F mov [eax+0x08], ecx
    c.ecx = c.esp;  // 004DD082 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 004DD084 mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 004DD088 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004DD092);  // 004DD08D call 0x0011D5E0
    Push(c, c.ecx);  // 004DD092 push ecx
    c.eax = c.esp;  // 004DD093 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004DD095 mov [esp+0x44], esp
    Push(c, c.ecx);  // 004DD099 push ecx
    W32(c.eax, c.esi);  // 004DD09A mov [eax], esi
    c.eax = c.esp;  // 004DD09C mov eax, esp
    c.edx = c.esp + 0x44u;  // 004DD09E lea edx, [esp+0x44]
    W32(c.esp + 0x48u, c.esp);  // 004DD0A2 mov [esp+0x48], esp
    Push(c, c.edx);  // 004DD0A6 push edx
    W32(c.eax, c.edi);  // 004DD0A7 mov [eax], edi
    CallAt(c, 0x004B69F0, 0x004DD0AE);  // 004DD0A9 call 0x004B69F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DD0AE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 004DD0B0 add esp, 0x1C
    if ((c.ecx & 0xFF) != 0) goto loc_004DCFAB;  // 004DD0B5 jnz 0x004DCFAB
    Push(c, 0x3E4CCCCDu);  // 004DD0BB push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DD0C5);  // 004DD0C0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DD0C5 add esp, 0x04
    goto loc_004DD070;  // 004DD0C8 jmp 0x004DD070
}

// BroLvl_tunisia_WaitOnObject_4DE070 (004DE070): the texts tunisia_zone11, event7_start_trigger; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, Scr_WaitTill, BroLvl_tunisia_Event2NoBacktrackOff_4C8DB0, Scr_Wait, FUN_004d6040; the script interface's 0x922494, 0x9221C4, 0x922928, 0x92216C, 0x9221A4; an SEH frame
void BroLvl_tunisia_WaitOnObject_4DE070(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004DE070 push 0xFFFFFFFF
    Push(c, 0x34580Cu);  // 004DE072 push 0x34580C
    c.eax = R32(c.fs_base);  // 004DE077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004DE07D push eax
    W32(c.fs_base, c.esp);  // 004DE07E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004DE085 push ecx
    Push(c, c.esi);  // 004DE086 push esi
    Push(c, 0x7FEC2Cu);  // 004DE087 push 0x7FEC2C
    c.ecx = c.esp + 0x8u;  // 004DE08C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004DE095);  // 004DE090 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 004DE095 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004DE099 push eax
    W32(c.esp + 0x14u, 0x0u);  // 004DE09A mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922494u), 0x004DE0A8);  // 004DE0A2 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004DE0A8 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8D4u, c.eax);  // 004DE0AE mov [ecx+0x8D4], eax
    c.esp = c.esp + 0x4u;  // 004DE0B4 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 004DE0B7 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004DE0BB mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004DE0C8);  // 004DE0C3 call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004DE0C8 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8D4u);  // 004DE0CE mov eax, [edx+0x8D4]
    Push(c, c.eax);  // 004DE0D4 push eax
    CallAt(c, 0x0011E780, 0x004DE0DA);  // 004DE0D5 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 004DE0DA add esp, 0x04
    Push(c, 0x7FF570u);  // 004DE0DD push 0x7FF570
    c.ecx = c.esp + 0x8u;  // 004DE0E2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004DE0EB);  // 004DE0E6 call 0x0011EB50
    Push(c, 0x0u);  // 004DE0EB push 0x00
    Push(c, 0x0u);  // 004DE0ED push 0x00
    Push(c, 0x0u);  // 004DE0EF push 0x00
    c.ecx = c.esp + 0x10u;  // 004DE0F1 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004DE0F5 push 0xD786B4C
    Push(c, c.ecx);  // 004DE0FA push ecx
    W32(c.esp + 0x24u, 0x1u);  // 004DE0FB mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221C4u), 0x004DE109);  // 004DE103 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004DE109 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004DE10C lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004DE110 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004DE112 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004DE11F);  // 004DE11A call 0x0011D640
    c.eax = 0xE2A210CFu;  // 004DE11F mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004DE124 push eax
    Push(c, c.ecx);  // 004DE125 push ecx
    c.eax = c.esp;  // 004DE126 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004DE128 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004DE12C mov [eax], esi
    CallAt(c, 0x0011E570, 0x004DE133);  // 004DE12E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DE133 add esp, 0x08
    CallAt(c, 0x004C8DB0, 0x004DE13B);  // 004DE136 call 0x004C8DB0
    c.eax = R32(0x921D6Cu);  // 004DE13B mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004DE142 jz 0x004DE149
        c.eax = c.eax + 0x4u;  // 004DE144 add eax, 0x04
        goto loc_004DE14B;  // 004DE147 jmp 0x004DE14B
    }
    c.eax = 0u;  // 004DE149 xor eax, eax
loc_004DE14B:
    c.esi = R32(c.eax);  // 004DE14B mov esi, [eax]
    Push(c, 0xCu);  // 004DE14D push 0x0C
    CallAt(c, R32(0x922928u), 0x004DE155);  // 004DE14F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DE155 add esp, 0x04
    if (c.eax != 0) {  // 004DE15A jz 0x004DE16E
        W32(c.eax, 0x7F5BA0u);  // 004DE15C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4DD640u);  // 004DE162 mov dword ptr [eax+0x04], 0x4DD640
        W32(c.eax + 0x8u, c.esi);  // 004DE169 mov [eax+0x08], esi
        goto loc_004DE170;  // 004DE16C jmp 0x004DE170
    }
    c.eax = 0u;  // 004DE16E xor eax, eax
loc_004DE170:
    Push(c, 0x0u);  // 004DE170 push 0x00
    Push(c, c.eax);  // 004DE172 push eax
    Push(c, c.esi);  // 004DE173 push esi
    Push(c, 0x0u);  // 004DE174 push 0x00
    Push(c, 0x0u);  // 004DE176 push 0x00
    Push(c, 0x0u);  // 004DE178 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DE180);  // 004DE17A call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004DE180 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004DE185 add esp, 0x18
    if (c.eax != 0) {  // 004DE18A jz 0x004DE191
        c.eax = c.eax + 0x4u;  // 004DE18C add eax, 0x04
        goto loc_004DE193;  // 004DE18F jmp 0x004DE193
    }
    c.eax = 0u;  // 004DE191 xor eax, eax
loc_004DE193:
    c.esi = R32(c.eax);  // 004DE193 mov esi, [eax]
    Push(c, 0xCu);  // 004DE195 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DE19D);  // 004DE197 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DE19D add esp, 0x04
    if (c.eax != 0) {  // 004DE1A2 jz 0x004DE1B6
        W32(c.eax, 0x7F5BA0u);  // 004DE1A4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4D2C20u);  // 004DE1AA mov dword ptr [eax+0x04], 0x4D2C20
        W32(c.eax + 0x8u, c.esi);  // 004DE1B1 mov [eax+0x08], esi
        goto loc_004DE1B8;  // 004DE1B4 jmp 0x004DE1B8
    }
    c.eax = 0u;  // 004DE1B6 xor eax, eax
loc_004DE1B8:
    Push(c, 0x0u);  // 004DE1B8 push 0x00
    Push(c, c.eax);  // 004DE1BA push eax
    Push(c, c.esi);  // 004DE1BB push esi
    Push(c, 0x0u);  // 004DE1BC push 0x00
    Push(c, 0x0u);  // 004DE1BE push 0x00
    Push(c, 0x0u);  // 004DE1C0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DE1C8);  // 004DE1C2 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004DE1C8 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004DE1CD add esp, 0x18
    if (c.eax != 0) {  // 004DE1D2 jz 0x004DE1D9
        c.eax = c.eax + 0x4u;  // 004DE1D4 add eax, 0x04
        goto loc_004DE1DB;  // 004DE1D7 jmp 0x004DE1DB
    }
    c.eax = 0u;  // 004DE1D9 xor eax, eax
loc_004DE1DB:
    c.esi = R32(c.eax);  // 004DE1DB mov esi, [eax]
    Push(c, 0xCu);  // 004DE1DD push 0x0C
    CallAt(c, R32(0x922928u), 0x004DE1E5);  // 004DE1DF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DE1E5 add esp, 0x04
    if (c.eax != 0) {  // 004DE1EA jz 0x004DE1FE
        W32(c.eax, 0x7F5BA0u);  // 004DE1EC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4D3310u);  // 004DE1F2 mov dword ptr [eax+0x04], 0x4D3310
        W32(c.eax + 0x8u, c.esi);  // 004DE1F9 mov [eax+0x08], esi
        goto loc_004DE200;  // 004DE1FC jmp 0x004DE200
    }
    c.eax = 0u;  // 004DE1FE xor eax, eax
loc_004DE200:
    Push(c, 0x0u);  // 004DE200 push 0x00
    Push(c, c.eax);  // 004DE202 push eax
    Push(c, c.esi);  // 004DE203 push esi
    Push(c, 0x0u);  // 004DE204 push 0x00
    Push(c, 0x0u);  // 004DE206 push 0x00
    Push(c, 0x0u);  // 004DE208 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DE210);  // 004DE20A call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004DE210 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004DE215 add esp, 0x18
    if (c.eax != 0) {  // 004DE21A jz 0x004DE221
        c.eax = c.eax + 0x4u;  // 004DE21C add eax, 0x04
        goto loc_004DE223;  // 004DE21F jmp 0x004DE223
    }
    c.eax = 0u;  // 004DE221 xor eax, eax
loc_004DE223:
    c.esi = R32(c.eax);  // 004DE223 mov esi, [eax]
    Push(c, 0xCu);  // 004DE225 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DE22D);  // 004DE227 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DE22D add esp, 0x04
    if (c.eax != 0) {  // 004DE232 jz 0x004DE246
        W32(c.eax, 0x7F5BA0u);  // 004DE234 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4D3D20u);  // 004DE23A mov dword ptr [eax+0x04], 0x4D3D20
        W32(c.eax + 0x8u, c.esi);  // 004DE241 mov [eax+0x08], esi
        goto loc_004DE248;  // 004DE244 jmp 0x004DE248
    }
    c.eax = 0u;  // 004DE246 xor eax, eax
loc_004DE248:
    Push(c, 0x0u);  // 004DE248 push 0x00
    Push(c, c.eax);  // 004DE24A push eax
    Push(c, c.esi);  // 004DE24B push esi
    Push(c, 0x0u);  // 004DE24C push 0x00
    Push(c, 0x0u);  // 004DE24E push 0x00
    Push(c, 0x0u);  // 004DE250 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DE258);  // 004DE252 call [0x0092216C]
    Push(c, 0x3FC00000u);  // 004DE258 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004DE262);  // 004DE25D call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004DE262 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004DE267 add esp, 0x1C
    if (c.eax != 0) {  // 004DE26C jz 0x004DE273
        c.eax = c.eax + 0x4u;  // 004DE26E add eax, 0x04
        goto loc_004DE275;  // 004DE271 jmp 0x004DE275
    }
    c.eax = 0u;  // 004DE273 xor eax, eax
loc_004DE275:
    c.edx = R32(c.eax);  // 004DE275 mov edx, [eax]
    Push(c, 0x13923CC7u);  // 004DE277 push 0x13923CC7
    Push(c, c.edx);  // 004DE27C push edx
    CallAt(c, R32(0x9221A4u), 0x004DE283);  // 004DE27D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004DE283 add esp, 0x08
    CallAt(c, 0x004D6040, 0x004DE28B);  // 004DE286 call 0x004D6040
    c.ecx = R32(c.esp + 0x8u);  // 004DE28B mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004DE28F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004DE296 pop esi
    c.esp = c.esp + 0x10u;  // 004DE297 add esp, 0x10
    return Ret(c);  // 004DE29A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B6790) { decomp::BroLvl_tunisia__Event7DestroyKubel_WaitTill_4B6790(ctx); }
DECOMP_FUNC(004BC9A0) { decomp::BroLvl_tunisia_Event3FlakSuicide_2_WaitTill_4BC9A0(ctx); }
DECOMP_FUNC(004C23E0) { decomp::BroLvl_tunisia__event4_DestroyWestBuildingWallB_WaitLoop_4C23E0(ctx); }
DECOMP_FUNC(004C3B20) { decomp::BroLvl_tunisia_Event7Flak3Target_WaitLoop_4C3B20(ctx); }
DECOMP_FUNC(004C50F0) { decomp::BroLvl_tunisia_Event8Truck3Death_Wait_4C50F0(ctx); }
DECOMP_FUNC(004C5B00) { decomp::BroLvl_tunisia_RunOnLoop_4C5B00(ctx); }
DECOMP_FUNC(004CC0B6) { decomp::BroLvl_tunisia_WaitLoop_4CC0B6(ctx); }
DECOMP_FUNC(004CE566) { decomp::BroLvl_tunisia_WaitLoop_4CE566(ctx); }
DECOMP_FUNC(004CEA46) { decomp::BroLvl_tunisia_WaitLoop_4CEA46(ctx); }
DECOMP_FUNC(004D20D0) { decomp::BroLvl_tunisia_WaitTillLoop_4D20D0(ctx); }
DECOMP_FUNC(004D5130) { decomp::BroLvl_tunisia__event6_EnemyReinforcements_WaitTill_4D5130(ctx); }
DECOMP_FUNC(004DBE60) { decomp::BroLvl_tunisia_WaitTillLoop_4DBE60(ctx); }
DECOMP_FUNC(004DC3F0) { decomp::BroLvl_tunisia_Wait_4DC3F0(ctx); }
DECOMP_FUNC(004DCEC0) { decomp::BroLvl_tunisia_WaitFramesLoop_4DCEC0(ctx); }
DECOMP_FUNC(004DE070) { decomp::BroLvl_tunisia_WaitOnObject_4DE070(ctx); }
