// script / ORAN mission section, agent 1 round 77: oran level script functions (one per code shape; the functions of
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

// BroLvl_oran_StukaBomberFlyby_Wait_46C7A0 (0046C7A0): the texts stuka_bomber, convoy4, Stuka_By_1; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitTill; the script interface's 0x9221C4, 0x9221DC, 0x922B20, 0x922B90, 0x922558; an SEH frame
void BroLvl_oran_StukaBomberFlyby_Wait_46C7A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046C7A0 push 0xFFFFFFFF
    Push(c, 0x33F665u);  // 0046C7A2 push 0x33F665
    c.eax = R32(c.fs_base);  // 0046C7A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046C7AD push eax
    W32(c.fs_base, c.esp);  // 0046C7AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0046C7B5 sub esp, 0x1C
    Push(c, c.esi);  // 0046C7B8 push esi
    Push(c, c.edi);  // 0046C7B9 push edi
    Push(c, 0x7F91B4u);  // 0046C7BA push 0x7F91B4
    c.ecx = c.esp + 0xCu;  // 0046C7BF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046C7C8);  // 0046C7C3 call 0x0011EB50
    Push(c, 0x0u);  // 0046C7C8 push 0x00
    Push(c, 0x0u);  // 0046C7CA push 0x00
    Push(c, 0x0u);  // 0046C7CC push 0x00
    c.eax = c.esp + 0x14u;  // 0046C7CE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0046C7D2 push 0xD786B4C
    Push(c, c.eax);  // 0046C7D7 push eax
    W32(c.esp + 0x40u, 0x0u);  // 0046C7D8 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046C7E6);  // 0046C7E0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046C7E6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0046C7E9 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0046C7ED mov edi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0046C7EF mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046C7FC);  // 0046C7F7 call 0x0011D640
    Push(c, 0x7F91ACu);  // 0046C7FC push 0x7F91AC
    c.ecx = c.esp + 0xCu;  // 0046C801 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046C80A);  // 0046C805 call 0x0011EB50
    Push(c, 0x0u);  // 0046C80A push 0x00
    Push(c, 0x0u);  // 0046C80C push 0x00
    Push(c, 0x0u);  // 0046C80E push 0x00
    c.ecx = c.esp + 0x14u;  // 0046C810 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0046C814 push 0xD786B4C
    Push(c, c.ecx);  // 0046C819 push ecx
    W32(c.esp + 0x40u, 0x1u);  // 0046C81A mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221C4u), 0x0046C828);  // 0046C822 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046C828 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0046C82B lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0046C82F mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0046C831 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046C83E);  // 0046C839 call 0x0011D640
    Push(c, 0x3FC00000u);  // 0046C83E push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0046C848);  // 0046C843 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0046C848 add esp, 0x04
    Push(c, 0x7F91A0u);  // 0046C84B push 0x7F91A0
    c.ecx = c.esp + 0xCu;  // 0046C850 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046C859);  // 0046C854 call 0x0011EB50
    Push(c, 0x0u);  // 0046C859 push 0x00
    Push(c, 0x0u);  // 0046C85B push 0x00
    Push(c, 0x0u);  // 0046C85D push 0x00
    c.edx = c.esp + 0x14u;  // 0046C85F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0046C863 push edx
    Push(c, c.edi);  // 0046C864 push edi
    W32(c.esp + 0x40u, 0x2u);  // 0046C865 mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221DCu), 0x0046C873);  // 0046C86D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046C873 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0046C876 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0046C87A mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046C887);  // 0046C882 call 0x0011D640
    c.eax = 0x3F07B70Au;  // 0046C887 mov eax, 0x3F07B70A
    Push(c, c.eax);  // 0046C88C push eax
    Push(c, c.ecx);  // 0046C88D push ecx
    c.eax = c.esp;  // 0046C88E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0046C890 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0046C894 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0046C89B);  // 0046C896 call 0x0011E570
    c.eax = c.esp + 0x20u;  // 0046C89B lea eax, [esp+0x20]
    Push(c, c.esi);  // 0046C89F push esi
    Push(c, c.eax);  // 0046C8A0 push eax
    CallAt(c, R32(0x922B20u), 0x0046C8A7);  // 0046C8A1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046C8A7 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0046C8A9 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0046C8AD mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0046C8B0 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0046C8B4 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0046C8B7 push esi
    W32(c.esp + 0x28u, c.eax);  // 0046C8B8 mov [esp+0x28], eax
    CallAt(c, R32(0x922B90u), 0x0046C8C2);  // 0046C8BC call [0x00922B90]
    c.esp = c.esp + 0x14u;  // 0046C8C2 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046C8C5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046C8C9 push ecx
    c.eax = c.eax + 0x3E8u;  // 0046C8CA add eax, 0x3E8
    Push(c, c.ecx);  // 0046C8CF push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0046C8D0 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0046C8D4 movss [esp], xmm0
    Push(c, c.esi);  // 0046C8D9 push esi
    CallAt(c, R32(0x922558u), 0x0046C8E0);  // 0046C8DA call [0x00922558]
    c.ecx = R32(c.esp + 0x30u);  // 0046C8E0 mov ecx, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 0046C8E4 add esp, 0x0C
    c.edi = Pop(c);  // 0046C8E7 pop edi
    W32(c.fs_base, c.ecx);  // 0046C8E8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046C8EF pop esi
    c.esp = c.esp + 0x28u;  // 0046C8F0 add esp, 0x28
    return Ret(c);  // 0046C8F3 ret
}

// BroLvl_oran_Event3OutsideRedNode_WaitTill_46D230 (0046D230): the texts targetname, node_event3_outside_red_, stop magic bullet shield; calls Scr_WaitTill, ScriptString_FromText, ScrString_AppendInt, ScriptString_Release, Scr_Wait, Scr_HashName; the script interface's 0x9221CC, 0x922688, 0x9221A4; an SEH frame
void BroLvl_oran_Event3OutsideRedNode_WaitTill_46D230(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0046D230 push 0xFFFFFFFF
    Push(c, 0x33F759u);  // 0046D232 push 0x33F759
    c.eax = R32(c.fs_base);  // 0046D237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046D23D push eax
    W32(c.fs_base, c.esp);  // 0046D23E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0046D245 sub esp, 0x08
    Push(c, c.esi);  // 0046D248 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0046D249 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 0046D24D push edi
    c.eax = 0x996A3647u;  // 0046D24E mov eax, 0x996A3647
    Push(c, c.eax);  // 0046D253 push eax
    Push(c, c.ecx);  // 0046D254 push ecx
    c.eax = c.esp;  // 0046D255 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0046D257 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0046D25B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046D262);  // 0046D25D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046D262 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0046D265 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0046D26A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046D273);  // 0046D26E call 0x0011EB50
    c.edi = R32(c.esp + 0x24u);  // 0046D273 mov edi, [esp+0x24]
    Push(c, c.edi);  // 0046D277 push edi
    c.eax = c.esp + 0x10u;  // 0046D278 lea eax, [esp+0x10]
    Push(c, 0x7F92BCu);  // 0046D27C push 0x7F92BC
    Push(c, c.eax);  // 0046D281 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0046D282 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011A7D0, 0x0046D28F);  // 0046D28A call 0x0011A7D0
    Push(c, 0x0u);  // 0046D28F push 0x00
    Push(c, 0x0u);  // 0046D291 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0046D293 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0046D297 push ecx
    Push(c, c.eax);  // 0046D298 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0046D299 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221CCu), 0x0046D2A4);  // 0046D29E call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 0046D2A4 add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0046D2AA mov [esp+0x20], eax
    if (ua == ub) {  // 0046D2AE jnz 0x0046D2B8
        W32(c.esp + 0x20u, 0x0u);  // 0046D2B0 mov dword ptr [esp+0x20], 0x00
    }
    c.edx = c.esp + 0x20u;  // 0046D2B8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0046D2BC push edx
    Push(c, c.esi);  // 0046D2BD push esi
    CallAt(c, R32(0x922688u), 0x0046D2C4);  // 0046D2BE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0046D2C4 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046D2C7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0046D2CB mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0046D2D5);  // 0046D2D0 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0046D2D5 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0046D2D9 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046D2E6);  // 0046D2E1 call 0x0011D640
    if (c.edi == 0x1u) {  // 0046D2E9 jnz 0x0046D2F8
        Push(c, 0x3E800000u);  // 0046D2EB push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x0046D2F5);  // 0046D2F0 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0046D2F5 add esp, 0x04
    }
    c.eax = R32(0x921D04u);  // 0046D2F8 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046D2FF jz 0x0046D306
        c.eax = c.eax + 0x4u;  // 0046D301 add eax, 0x04
        goto loc_0046D308;  // 0046D304 jmp 0x0046D308
    }
    c.eax = 0u;  // 0046D306 xor eax, eax
loc_0046D308:
    c.eax = R32(c.eax);  // 0046D308 mov eax, [eax]
    Push(c, 0x34ACF0BEu);  // 0046D30A push 0x34ACF0BE
    Push(c, c.eax);  // 0046D30F push eax
    CallAt(c, R32(0x9221A4u), 0x0046D316);  // 0046D310 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0046D316 add esp, 0x08
    c.eax = 0x32304Cu;  // 0046D319 mov eax, 0x32304C
    Push(c, c.eax);  // 0046D31E push eax
    Push(c, c.ecx);  // 0046D31F push ecx
    c.eax = c.esp;  // 0046D320 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0046D322 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0046D326 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046D32D);  // 0046D328 call 0x0011E570
    c.eax = c.esp + 0x2Cu;  // 0046D32D lea eax, [esp+0x2C]
    Push(c, 0x7F64F4u);  // 0046D331 push 0x7F64F4
    Push(c, c.eax);  // 0046D336 push eax
    CallAt(c, 0x0011D890, 0x0046D33C);  // 0046D337 call 0x0011D890
    c.ecx = R32(c.eax);  // 0046D33C mov ecx, [eax]
    Push(c, c.ecx);  // 0046D33E push ecx
    Push(c, c.esi);  // 0046D33F push esi
    CallAt(c, R32(0x9221A4u), 0x0046D346);  // 0046D340 call [0x009221A4]
    c.ecx = R32(c.esp + 0x28u);  // 0046D346 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0046D34A add esp, 0x18
    c.edi = Pop(c);  // 0046D34D pop edi
    W32(c.fs_base, c.ecx);  // 0046D34E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046D355 pop esi
    c.esp = c.esp + 0x14u;  // 0046D356 add esp, 0x14
    return Ret(c);  // 0046D359 ret
}

// BroLvl_oran_Event4Hangar3Smoke_WaitTill_46D720 (0046D720): the texts event4_hanger3_smoke_under, event4_hanger3_smoke_draft, smoke_underdoor, smoke_draft; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221C4, 0x9221DC, 0x9221F4; an SEH frame
void BroLvl_oran_Event4Hangar3Smoke_WaitTill_46D720(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046D720 push 0xFFFFFFFF
    Push(c, 0x33F7D1u);  // 0046D722 push 0x33F7D1
    c.eax = R32(c.fs_base);  // 0046D727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046D72D push eax
    W32(c.fs_base, c.esp);  // 0046D72E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0046D735 sub esp, 0x08
    Push(c, c.ebx);  // 0046D738 push ebx
    Push(c, c.esi);  // 0046D739 push esi
    Push(c, c.edi);  // 0046D73A push edi
    Push(c, 0x7F9368u);  // 0046D73B push 0x7F9368
    c.ecx = c.esp + 0x10u;  // 0046D740 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046D749);  // 0046D744 call 0x0011EB50
    Push(c, 0x0u);  // 0046D749 push 0x00
    Push(c, 0x0u);  // 0046D74B push 0x00
    Push(c, 0x0u);  // 0046D74D push 0x00
    c.eax = c.esp + 0x18u;  // 0046D74F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0046D753 push 0xD786B4C
    Push(c, c.eax);  // 0046D758 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0046D759 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046D767);  // 0046D761 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0046D767 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0046D76A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046D76D lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0046D771 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0046D773 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0046D77C);  // 0046D777 call 0x0011D640
    Push(c, 0x7F934Cu);  // 0046D77C push 0x7F934C
    c.ecx = c.esp + 0x10u;  // 0046D781 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046D78A);  // 0046D785 call 0x0011EB50
    Push(c, 0x0u);  // 0046D78A push 0x00
    Push(c, 0x0u);  // 0046D78C push 0x00
    Push(c, 0x0u);  // 0046D78E push 0x00
    c.ecx = c.esp + 0x18u;  // 0046D790 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0046D794 push 0xD786B4C
    Push(c, c.ecx);  // 0046D799 push ecx
    W32(c.esp + 0x30u, 0x1u);  // 0046D79A mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x0046D7A8);  // 0046D7A2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046D7A8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046D7AB lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 0046D7AF mov ebx, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0046D7B1 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0046D7BA);  // 0046D7B5 call 0x0011D640
    Push(c, 0x7F933Cu);  // 0046D7BA push 0x7F933C
    c.ecx = c.esp + 0x10u;  // 0046D7BF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046D7C8);  // 0046D7C3 call 0x0011EB50
    c.edx = R32(0x922EB4u);  // 0046D7C8 mov edx, [0x00922EB4]
    Push(c, 0x0u);  // 0046D7CE push 0x00
    Push(c, 0x1u);  // 0046D7D0 push 0x01
    Push(c, c.edx);  // 0046D7D2 push edx
    c.eax = c.esp + 0x18u;  // 0046D7D3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0046D7D7 push eax
    Push(c, c.esi);  // 0046D7D8 push esi
    W32(c.esp + 0x30u, 0x2u);  // 0046D7D9 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221DCu), 0x0046D7E7);  // 0046D7E1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046D7E7 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046D7EA lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0046D7EE mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0046D7F0 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0046D7F9);  // 0046D7F4 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0046D7F9 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046D800 jz 0x0046D807
        c.ecx = c.eax + 0x4u;  // 0046D802 lea ecx, [eax+0x04]
        goto loc_0046D809;  // 0046D805 jmp 0x0046D809
    }
    c.ecx = 0u;  // 0046D807 xor ecx, ecx
loc_0046D809:
    c.eax = 0xA2DE892Du;  // 0046D809 mov eax, 0xA2DE892D
    Push(c, c.eax);  // 0046D80E push eax
    Push(c, c.ecx);  // 0046D80F push ecx
    c.ecx = R32(c.ecx);  // 0046D810 mov ecx, [ecx]
    c.eax = c.esp;  // 0046D812 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0046D814 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0046D818 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0046D81F);  // 0046D81A call 0x0011E570
    Push(c, c.esi);  // 0046D81F push esi
    CallAt(c, R32(0x9221F4u), 0x0046D826);  // 0046D820 call [0x009221F4]
    c.esp = c.esp + 0xCu;  // 0046D826 add esp, 0x0C
    Push(c, 0x7F9330u);  // 0046D829 push 0x7F9330
    c.ecx = c.esp + 0x14u;  // 0046D82E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046D837);  // 0046D832 call 0x0011EB50
    Push(c, 0x0u);  // 0046D837 push 0x00
    Push(c, 0x0u);  // 0046D839 push 0x00
    Push(c, 0x0u);  // 0046D83B push 0x00
    c.edx = c.esp + 0x1Cu;  // 0046D83D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0046D841 push edx
    Push(c, c.ebx);  // 0046D842 push ebx
    W32(c.esp + 0x30u, 0x3u);  // 0046D843 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221DCu), 0x0046D851);  // 0046D84B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046D851 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046D854 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edi);  // 0046D858 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0046D861);  // 0046D85C call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0046D861 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0046D865 pop edi
    c.esi = Pop(c);  // 0046D866 pop esi
    W32(c.fs_base, c.ecx);  // 0046D867 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0046D86E pop ebx
    c.esp = c.esp + 0x14u;  // 0046D86F add esp, 0x14
    return Ret(c);  // 0046D872 ret
}

// BroLvl_oran_WaitLoop_46D9D0 (0046D9D0): the texts hanger4_fake_shot; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B48, Scr_Wait; the script interface's 0x9221C4, 0x922238, 0x922B20, 0x922454; a loop; an SEH frame
void BroLvl_oran_WaitLoop_46D9D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046D9D0 push 0xFFFFFFFF
    Push(c, 0x33F805u);  // 0046D9D2 push 0x33F805
    c.eax = R32(c.fs_base);  // 0046D9D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046D9DD push eax
    W32(c.fs_base, c.esp);  // 0046D9DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 0046D9E5 sub esp, 0x50
    Push(c, c.ebx);  // 0046D9E8 push ebx
    Push(c, c.esi);  // 0046D9E9 push esi
    Push(c, c.edi);  // 0046D9EA push edi
    Push(c, 0x7F93E4u);  // 0046D9EB push 0x7F93E4
    c.ecx = c.esp + 0x10u;  // 0046D9F0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046D9F9);  // 0046D9F4 call 0x0011EB50
    Push(c, 0x0u);  // 0046D9F9 push 0x00
    Push(c, 0x0u);  // 0046D9FB push 0x00
    Push(c, 0x0u);  // 0046D9FD push 0x00
    c.eax = c.esp + 0x18u;  // 0046D9FF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0046DA03 push 0xD786B4C
    Push(c, c.eax);  // 0046DA08 push eax
    W32(c.esp + 0x78u, 0x0u);  // 0046DA09 mov dword ptr [esp+0x78], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046DA17);  // 0046DA11 call [0x009221C4]
    c.edi = c.eax;  // 0046DA17 mov edi, eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 0046DA19 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0046DA1C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046DA1F lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.edi);  // 0046DA23 mov [esp+0x10], edi
    W32(c.esp + 0x64u, c.esi);  // 0046DA27 mov [esp+0x64], esi
    CallAt(c, 0x0011D640, 0x0046DA30);  // 0046DA2B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0046DA30 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046DA34 push ecx
    c.ecx = c.esp + 0x14u;  // 0046DA35 lea ecx, [esp+0x14]
    CallAt(c, 0x00119E50, 0x0046DA3E);  // 0046DA39 call 0x00119E50
    Push(c, 0x0u);  // 0046DA3E push 0x00
    Push(c, 0x0u);  // 0046DA40 push 0x00
    Push(c, 0x0u);  // 0046DA42 push 0x00
    Push(c, 0xD786B4Cu);  // 0046DA44 push 0xD786B4C
    Push(c, c.eax);  // 0046DA49 push eax
    W32(c.esp + 0x78u, 0x1u);  // 0046DA4A mov dword ptr [esp+0x78], 0x01
    CallAt(c, R32(0x9221C4u), 0x0046DA58);  // 0046DA52 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046DA58 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046DA5B lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 0046DA5F mov ebx, eax
    W32(c.esp + 0x64u, c.esi);  // 0046DA61 mov [esp+0x64], esi
    CallAt(c, 0x0011D640, 0x0046DA6A);  // 0046DA65 call 0x0011D640
    c.esi = 0xAu;  // 0046DA6A mov esi, 0x0A
loc_0046DA70:
    Push(c, 0x41200000u);  // 0046DA70 push 0x41200000
    Push(c, 0x0u);  // 0046DA75 push 0x00
    CallAt(c, R32(0x922238u), 0x0046DA7D);  // 0046DA77 call [0x00922238]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0046DA7D fsub [0x0083ECE8]
    Push(c, 0x41200000u);  // 0046DA83 push 0x41200000
    Push(c, 0x0u);  // 0046DA88 push 0x00
    FstpF(c, c.esp + 0x30u);  // 0046DA8A fstp [esp+0x30]
    CallAt(c, R32(0x922238u), 0x0046DA94);  // 0046DA8E call [0x00922238]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0046DA94 fsub [0x0083ECE8]
    Push(c, 0x41200000u);  // 0046DA9A push 0x41200000
    Push(c, 0x0u);  // 0046DA9F push 0x00
    FstpF(c, c.esp + 0x3Cu);  // 0046DAA1 fstp [esp+0x3C]
    CallAt(c, R32(0x922238u), 0x0046DAAB);  // 0046DAA5 call [0x00922238]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0046DAAB fsub [0x0083ECE8]
    c.edx = c.esp + 0x5Cu;  // 0046DAB1 lea edx, [esp+0x5C]
    Push(c, c.ebx);  // 0046DAB5 push ebx
    Push(c, c.edx);  // 0046DAB6 push edx
    FstpF(c, c.esp + 0x48u);  // 0046DAB7 fstp [esp+0x48]
    CallAt(c, R32(0x922B20u), 0x0046DAC1);  // 0046DABB call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046DAC1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0046DAC3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0046DAC6 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 0046DAC9 mov [esp+0x34], ecx
    x87_push(c, double(F(c.esp + 0x34u)));  // 0046DACD fld [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0046DAD1 fadd [esp+0x40]
    W32(c.esp + 0x38u, c.edx);  // 0046DAD5 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 0046DAD9 mov [esp+0x3C], eax
    c.ecx = c.esp + 0x70u;  // 0046DADD lea ecx, [esp+0x70]
    FstpF(c, c.esp + 0x4Cu);  // 0046DAE1 fstp [esp+0x4C]
    Push(c, c.edi);  // 0046DAE5 push edi
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 0046DAE6 fld [esp+0x3C]
    Push(c, c.ecx);  // 0046DAEA push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0046DAEB fadd [esp+0x4C]
    FstpF(c, c.esp + 0x58u);  // 0046DAEF fstp [esp+0x58]
    x87_push(c, double(F(c.esp + 0x44u)));  // 0046DAF3 fld [esp+0x44]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0046DAF7 fadd [esp+0x50]
    FstpF(c, c.esp + 0x5Cu);  // 0046DAFB fstp [esp+0x5C]
    CallAt(c, R32(0x922B20u), 0x0046DB05);  // 0046DAFF call [0x00922B20]
    c.edx = R32(c.eax);  // 0046DB05 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 0046DB07 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 0046DB0B mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 0046DB0E mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 0046DB12 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0046DB15 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0046DB19 push eax
    c.ecx = c.esp + 0x64u;  // 0046DB1A lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0046DB1E push ecx
    W32(c.esp + 0x70u, c.edx);  // 0046DB1F mov [esp+0x70], edx
    CallAt(c, R32(0x922454u), 0x0046DB29);  // 0046DB23 call [0x00922454]
    Push(c, 0x3DCCCCCDu);  // 0046DB29 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0046DB33);  // 0046DB2E call 0x0011E4F0
    c.esp = c.esp + 0x34u;  // 0046DB33 add esp, 0x34
    c.esi = c.esi - 1u;  // 0046DB36 dec esi
    if (c.esi != 0) goto loc_0046DA70;  // 0046DB37 jnz 0x0046DA70
    c.ecx = R32(c.esp + 0x5Cu);  // 0046DB3D mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 0046DB41 pop edi
    c.esi = Pop(c);  // 0046DB42 pop esi
    c.ebx = Pop(c);  // 0046DB43 pop ebx
    W32(c.fs_base, c.ecx);  // 0046DB44 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x5Cu;  // 0046DB4B add esp, 0x5C
    return Ret(c);  // 0046DB4E ret
}

// BroLvl_oran__MG_kill_zone_RunOnLoop_475230 (00475230): the texts oran::MG_kill_zone; calls Scr_HashName, ScrHandle_GetString2B48, ScriptString_Release, ScrField_manual_target, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40; the script interface's 0x922188, 0x9221C0, 0x922928, 0x92216C, 0x9221C4, 0x922558; a loop; an SEH frame
void BroLvl_oran__MG_kill_zone_RunOnLoop_475230(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00475230 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00475236 push 0xFFFFFFFF
    Push(c, 0x340106u);  // 00475238 push 0x340106
    Push(c, c.eax);  // 0047523D push eax
    c.eax = R32(0x921D04u);  // 0047523E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 00475243 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x7F8u);  // 0047524A mov ecx, [eax+0x7F8]
    c.esp = c.esp - 0x14u;  // 00475250 sub esp, 0x14
    Push(c, c.ebx);  // 00475253 push ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 00475254 mov ebx, [esp+0x2C]
    ua = c.ebx; ub = c.ecx;
    Push(c, c.esi);  // 0047525A push esi
    if (ua != ub) goto loc_0047538E;  // 0047525B jnz 0x0047538E
    c.eax = R32(c.eax + 0x4u);  // 00475261 mov eax, [eax+0x04]
    Push(c, 0x1BDC5C5Bu);  // 00475264 push 0x1BDC5C5B
    Push(c, c.eax);  // 00475269 push eax
    CallAt(c, R32(0x922188u), 0x00475270);  // 0047526A call [0x00922188]
    c.eax = c.esp + 0x38u;  // 00475270 lea eax, [esp+0x38]
    Push(c, 0x7F9110u);  // 00475274 push 0x7F9110
    Push(c, c.eax);  // 00475279 push eax
    CallAt(c, 0x0011D890, 0x0047527F);  // 0047527A call 0x0011D890
    c.eax = R32(c.eax);  // 0047527F mov eax, [eax]
    c.esi = R32(c.esp + 0x3Cu);  // 00475281 mov esi, [esp+0x3C]
    Push(c, c.eax);  // 00475285 push eax
    Push(c, 0xE2A210CFu);  // 00475286 push 0xE2A210CF
    Push(c, c.esi);  // 0047528B push esi
    CallAt(c, R32(0x9221C0u), 0x00475292);  // 0047528C call [0x009221C0]
    Push(c, 0xCu);  // 00475292 push 0x0C
    CallAt(c, R32(0x922928u), 0x0047529A);  // 00475294 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0047529A add esp, 0x20
    if (c.eax != 0) {  // 0047529F jz 0x004752B3
        W32(c.eax, 0x7F5BA0u);  // 004752A1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46B6F0u);  // 004752A7 mov dword ptr [eax+0x04], 0x46B6F0
        W32(c.eax + 0x8u, c.esi);  // 004752AE mov [eax+0x08], esi
        goto loc_004752B5;  // 004752B1 jmp 0x004752B5
    }
    c.eax = 0u;  // 004752B3 xor eax, eax
loc_004752B5:
    Push(c, 0x0u);  // 004752B5 push 0x00
    Push(c, c.eax);  // 004752B7 push eax
    Push(c, c.esi);  // 004752B8 push esi
    Push(c, 0x0u);  // 004752B9 push 0x00
    Push(c, 0x0u);  // 004752BB push 0x00
    Push(c, 0x0u);  // 004752BD push 0x00
    CallAt(c, R32(0x92216Cu), 0x004752C5);  // 004752BF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004752C5 add esp, 0x18
    c.ecx = c.esp + 0x30u;  // 004752C8 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004752CC push ecx
    c.ecx = c.esp + 0x30u;  // 004752CD lea ecx, [esp+0x30]
    CallAt(c, 0x00119E50, 0x004752D6);  // 004752D1 call 0x00119E50
    Push(c, 0x0u);  // 004752D6 push 0x00
    Push(c, 0x0u);  // 004752D8 push 0x00
    Push(c, 0x0u);  // 004752DA push 0x00
    Push(c, 0xD786B4Cu);  // 004752DC push 0xD786B4C
    Push(c, c.eax);  // 004752E1 push eax
    W32(c.esp + 0x38u, 0x0u);  // 004752E2 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x004752F0);  // 004752EA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004752F0 add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 004752F3 lea ecx, [esp+0x30]
    c.esi = c.eax;  // 004752F7 mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004752F9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00475306);  // 00475301 call 0x0011D640
    Push(c, c.ecx);  // 00475306 push ecx
    c.eax = c.esp;  // 00475307 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00475309 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0047530D mov [eax], esi
    CallAt(c, 0x00195E70, 0x00475314);  // 0047530F call 0x00195E70
    c.edx = R32(0x921D04u);  // 00475314 mov edx, [0x00921D04]
    c.ecx = R32(c.edx + 0x7F8u);  // 0047531A mov ecx, [edx+0x7F8]
    W32(c.eax, c.ecx);  // 00475320 mov [eax], ecx
    c.edx = R32(0x922EC0u);  // 00475322 mov edx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00475328 add esp, 0x04
    W32(c.esp + 0x30u, c.edx);  // 0047532B mov [esp+0x30], edx
    W32(c.esp + 0x8u, 0x0u);  // 0047532F mov dword ptr [esp+0x08], 0x00
    c.esi = 0xCE270885u;  // 00475337 mov esi, 0xCE270885
    c.esp = c.esp;  // 0047533C lea esp, [esp]
loc_00475340:
    c.eax = c.esp + 0x8u;  // 00475340 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00475344 push eax
    c.ecx = c.esp + 0x34u;  // 00475345 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00475349 push ecx
    Push(c, c.esi);  // 0047534A push esi
    Push(c, c.ecx);  // 0047534B push ecx
    c.eax = c.esp;  // 0047534C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0047534E mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 00475352 mov [eax], ebx
    CallAt(c, 0x0045CF40, 0x00475359);  // 00475354 call 0x0045CF40
    c.xmm[0] = X86Xmm{};  // 00475359 xorps xmm0, xmm0
    c.esp = c.esp + 0x10u;  // 0047535C add esp, 0x10
    c.edx = c.esp + 0x10u;  // 0047535F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00475363 push edx
    Push(c, c.ecx);  // 00475364 push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00475365 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0047536B movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00475371 movss [esp+0x20], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x38u)));  // 00475377 cvtsi2ss xmm0, [esp+0x38]
    W32(c.esp, c.xmm[0].u[0]);  // 0047537D movss [esp], xmm0
    Push(c, c.ebx);  // 00475382 push ebx
    CallAt(c, R32(0x922558u), 0x00475389);  // 00475383 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00475389 add esp, 0x0C
    goto loc_00475340;  // 0047538C jmp 0x00475340
loc_0047538E:
    c.ecx = R32(c.esp + 0x1Cu);  // 0047538E mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 00475392 pop esi
    W32(c.fs_base, c.ecx);  // 00475393 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047539A pop ebx
    c.esp = c.esp + 0x20u;  // 0047539B add esp, 0x20
    return Ret(c);  // 0047539E ret
}

// BroLvl_oran_airshow_Air_Show_Commentary_RunOn_475EA0 (00475EA0): the texts oran_airshow::Air_Show_Commentary, ORA_E06LAI_HAW_Niceshotpr, ORA_E06LAS_RED_Yougotthat, ORA_E06LAJ_HAW_Niceshot, ORA_E06LAT_RED_Justafewmo; calls Scr_HashName, ScrField_E3889522_ORAN, ScriptString_FromText, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_Call_474FA0; the script interface's 0x9221C0; an SEH frame
void BroLvl_oran_airshow_Air_Show_Commentary_RunOn_475EA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00475EA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00475EA6 push 0xFFFFFFFF
    Push(c, 0x3401B2u);  // 00475EA8 push 0x3401B2
    Push(c, c.eax);  // 00475EAD push eax
    W32(c.fs_base, c.esp);  // 00475EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00475EB5 sub esp, 0x08
    Push(c, c.ebx);  // 00475EB8 push ebx
    Push(c, c.esi);  // 00475EB9 push esi
    c.eax = c.esp + 0x8u;  // 00475EBA lea eax, [esp+0x08]
    Push(c, 0x7F9BA4u);  // 00475EBE push 0x7F9BA4
    Push(c, c.eax);  // 00475EC3 push eax
    CallAt(c, 0x0011D890, 0x00475EC9);  // 00475EC4 call 0x0011D890
    c.eax = R32(c.eax);  // 00475EC9 mov eax, [eax]
    c.esi = R32(c.esp + 0x28u);  // 00475ECB mov esi, [esp+0x28]
    Push(c, c.eax);  // 00475ECF push eax
    Push(c, 0x6730AE8u);  // 00475ED0 push 0x6730AE8
    Push(c, c.esi);  // 00475ED5 push esi
    CallAt(c, R32(0x9221C0u), 0x00475EDC);  // 00475ED6 call [0x009221C0]
    SetLow8(c.eax, uint32_t(R8(0x921D30u)));  // 00475EDC mov al, byte ptr [0x00921D30]
    c.ebx = 0x1u;  // 00475EE1 mov ebx, 0x01
    c.esp = c.esp + 0x14u;  // 00475EE6 add esp, 0x14
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) == 0) {  // 00475EEB jnz 0x00475EF9
        W32(0x921D30u, R32(0x921D30u) | c.ebx);  // 00475EED or [0x00921D30], ebx
        W32(0x921D2Cu, c.ebx);  // 00475EF3 mov [0x00921D2C], ebx
    }
    c.ecx = R32(0x921D04u);  // 00475EF9 mov ecx, [0x00921D04]
    if (R32(c.ecx + 0x8BCu) == 0x6u) goto loc_00476012;  // 00475F06 jz 0x00476012
    Push(c, c.ecx);  // 00475F0C push ecx
    c.eax = c.esp;  // 00475F0D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00475F0F mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00475F13 mov [eax], esi
    CallAt(c, 0x00470420, 0x00475F1A);  // 00475F15 call 0x00470420
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00475F1A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00475F1C add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00476012;  // 00475F21 jnz 0x00476012
    c.eax = R32(0x921D2Cu);  // 00475F27 mov eax, [0x00921D2C]
    c.eax = c.eax - 1u;  // 00475F2C dec eax
    c.esi = 0u;  // 00475F2D xor esi, esi
    if (c.eax > 0x3u) goto loc_00475FFC;  // 00475F32 jnbe 0x00475FFC
    switch (R32(c.eax * 4 + 0x476024u)) {  // 00475F38 jmp [eax*4+0x476024]
    case 0x475F3Fu: goto loc_00475F3F;
    case 0x475F66u: goto loc_00475F66;
    case 0x475F8Au: goto loc_00475F8A;
    case 0x475FBAu: goto loc_00475FBA;
    default: return Jump(c, R32(c.eax * 4 + 0x476024u));
    }
loc_00475F3F:
    Push(c, c.ecx);  // 00475F3F push ecx
    c.ecx = c.esp;  // 00475F40 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00475F42 mov [esp+0x10], esp
    Push(c, 0x7F9B88u);  // 00475F46 push 0x7F9B88
    CallAt(c, 0x0011EB50, 0x00475F50);  // 00475F4B call 0x0011EB50
    c.edx = R32(0x921D04u);  // 00475F50 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 00475F56 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 00475F57 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 00475F5D mov eax, esp
    W32(c.eax, c.ecx);  // 00475F5F mov [eax], ecx
    goto loc_00475FF0;  // 00475F61 jmp 0x00475FF0
loc_00475F66:
    Push(c, c.ecx);  // 00475F66 push ecx
    c.ecx = c.esp;  // 00475F67 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00475F69 mov [esp+0x10], esp
    Push(c, 0x7F9B6Cu);  // 00475F6D push 0x7F9B6C
    CallAt(c, 0x0011EB50, 0x00475F77);  // 00475F72 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 00475F77 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 00475F7D push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 00475F7E mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 00475F84 mov eax, esp
    W32(c.eax, c.ecx);  // 00475F86 mov [eax], ecx
    goto loc_00475FF0;  // 00475F88 jmp 0x00475FF0
loc_00475F8A:
    Push(c, c.ecx);  // 00475F8A push ecx
    c.ecx = c.esp;  // 00475F8B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00475F8D mov [esp+0x10], esp
    Push(c, 0x7F9B54u);  // 00475F91 push 0x7F9B54
    CallAt(c, 0x0011EB50, 0x00475F9B);  // 00475F96 call 0x0011EB50
    c.ecx = R32(0x921D04u);  // 00475F9B mov ecx, [0x00921D04]
    Push(c, c.esi);  // 00475FA1 push esi
    c.ecx = c.ecx + 0x8C8u;  // 00475FA2 add ecx, 0x8C8
    W32(c.esp + 0x20u, c.esi);  // 00475FA8 mov [esp+0x20], esi
    CallAt(c, 0x0045CB70, 0x00475FB1);  // 00475FAC call 0x0045CB70
    c.edx = R32(c.eax);  // 00475FB1 mov edx, [eax]
    Push(c, c.ecx);  // 00475FB3 push ecx
    c.ecx = c.esp;  // 00475FB4 mov ecx, esp
    W32(c.ecx, c.edx);  // 00475FB6 mov [ecx], edx
    goto loc_00475FE8;  // 00475FB8 jmp 0x00475FE8
loc_00475FBA:
    Push(c, c.ecx);  // 00475FBA push ecx
    c.ecx = c.esp;  // 00475FBB mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00475FBD mov [esp+0x10], esp
    Push(c, 0x7F9B38u);  // 00475FC1 push 0x7F9B38
    CallAt(c, 0x0011EB50, 0x00475FCB);  // 00475FC6 call 0x0011EB50
    c.ecx = R32(0x921D04u);  // 00475FCB mov ecx, [0x00921D04]
    Push(c, c.esi);  // 00475FD1 push esi
    c.ecx = c.ecx + 0x8C8u;  // 00475FD2 add ecx, 0x8C8
    W32(c.esp + 0x20u, c.ebx);  // 00475FD8 mov [esp+0x20], ebx
    CallAt(c, 0x0045CB70, 0x00475FE1);  // 00475FDC call 0x0045CB70
    c.eax = R32(c.eax);  // 00475FE1 mov eax, [eax]
    Push(c, c.ecx);  // 00475FE3 push ecx
    c.ecx = c.esp;  // 00475FE4 mov ecx, esp
    W32(c.ecx, c.eax);  // 00475FE6 mov [ecx], eax
loc_00475FE8:
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00475FE8 mov dword ptr [esp+0x20], 0xFFFFFFFF
loc_00475FF0:
    W32(c.esp + 0x14u, c.esp);  // 00475FF0 mov [esp+0x14], esp
    CallAt(c, 0x00474FA0, 0x00475FF9);  // 00475FF4 call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 00475FF9 add esp, 0x08
loc_00475FFC:
    c.eax = R32(0x921D2Cu);  // 00475FFC mov eax, [0x00921D2C]
    c.eax = c.eax + 1u;  // 00476001 inc eax
    ua = c.eax; ub = 0x4u;
    W32(0x921D2Cu, c.eax);  // 00476005 mov [0x00921D2C], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_00476012;  // 0047600A jle 0x00476012
    W32(0x921D2Cu, c.esi);  // 0047600C mov [0x00921D2C], esi
loc_00476012:
    c.ecx = R32(c.esp + 0x10u);  // 00476012 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 00476016 pop esi
    W32(c.fs_base, c.ecx);  // 00476017 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047601E pop ebx
    c.esp = c.esp + 0x14u;  // 0047601F add esp, 0x14
    return Ret(c);  // 00476022 ret
}

// BroLvl_oran_WaitOpenDoor_WaitTillLoop_478310 (00478310): the texts undefined, end, finished, open door; calls ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_SetText, ScriptString_Equals, Scr_WaitTill, ScriptString_Release; the script interface's 0x9227B0, 0x922574; a loop; an SEH frame
void BroLvl_oran_WaitOpenDoor_WaitTillLoop_478310(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00478310 push 0xFFFFFFFF
    Push(c, 0x3403FCu);  // 00478312 push 0x3403FC
    c.eax = R32(c.fs_base);  // 00478317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047831D push eax
    W32(c.fs_base, c.esp);  // 0047831E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00478325 push ecx
    Push(c, c.ebx);  // 00478326 push ebx
    Push(c, c.esi);  // 00478327 push esi
    Push(c, c.edi);  // 00478328 push edi
    Push(c, 0x0u);  // 00478329 push 0x00
    c.ecx = c.esp + 0x10u;  // 0047832B lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x00478334);  // 0047832F call 0x0011D5D0
    c.esi = R32(c.esp + 0x28u);  // 00478334 mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0x24u);  // 00478338 mov edi, [esp+0x24]
    c.ebx = R32(c.esp + 0x20u);  // 0047833C mov ebx, [esp+0x20]
    W32(c.esp + 0x18u, 0x0u);  // 00478340 mov dword ptr [esp+0x18], 0x00
loc_00478348:
    c.eax = c.esp + 0xCu;  // 00478348 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0047834C push eax
    Push(c, c.edi);  // 0047834D push edi
    Push(c, c.ecx);  // 0047834E push ecx
    c.eax = c.esp;  // 0047834F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00478351 mov [esp+0x30], esp
    W32(c.eax, c.ebx);  // 00478355 mov [eax], ebx
    CallAt(c, 0x004B14F0, 0x0047835C);  // 00478357 call 0x004B14F0
    c.eax = R32(c.esp + 0x18u);  // 0047835C mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 00478360 add esp, 0x0C
    if (c.eax == 0) {  // 00478365 jnz 0x00478375
        Push(c, 0x7F9E88u);  // 00478367 push 0x7F9E88
        c.ecx = c.esp + 0x10u;  // 0047836C lea ecx, [esp+0x10]
        CallAt(c, 0x0011DD20, 0x00478375);  // 00478370 call 0x0011DD20
    }
    c.ecx = c.esp + 0xCu;  // 00478375 lea ecx, [esp+0x0C]
    Push(c, 0x832B28u);  // 00478379 push 0x832B28
    Push(c, c.ecx);  // 0047837E push ecx
    CallAt(c, 0x0011D7C0, 0x00478384);  // 0047837F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00478384 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00478410;  // 00478389 jnz 0x00478410
    c.edx = c.esp + 0xCu;  // 0047838F lea edx, [esp+0x0C]
    Push(c, 0x7F9E7Cu);  // 00478393 push 0x7F9E7C
    Push(c, c.edx);  // 00478398 push edx
    CallAt(c, 0x0011D7C0, 0x0047839E);  // 00478399 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0047839E add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00478410;  // 004783A3 jnz 0x00478410
    c.eax = c.esp + 0xCu;  // 004783A5 lea eax, [esp+0x0C]
    Push(c, 0x7F9E88u);  // 004783A9 push 0x7F9E88
    Push(c, c.eax);  // 004783AE push eax
    CallAt(c, 0x0011D7C0, 0x004783B4);  // 004783AF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004783B4 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00478410;  // 004783B9 jnz 0x00478410
    c.ecx = c.esp + 0xCu;  // 004783BB lea ecx, [esp+0x0C]
    Push(c, 0x7F9E70u);  // 004783BF push 0x7F9E70
    Push(c, c.ecx);  // 004783C4 push ecx
    CallAt(c, 0x0011D7C0, 0x004783CA);  // 004783C5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004783CA add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00478348;  // 004783CF jz 0x00478348
    Push(c, 0x0u);  // 004783D5 push 0x00
    Push(c, 0x0u);  // 004783D7 push 0x00
    Push(c, 0x3F800000u);  // 004783D9 push 0x3F800000
    Push(c, 0x42F00000u);  // 004783DE push 0x42F00000
    Push(c, c.esi);  // 004783E3 push esi
    CallAt(c, R32(0x9227B0u), 0x004783EA);  // 004783E4 call [0x009227B0]
    c.esp = c.esp + 0x14u;  // 004783EA add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 004783ED mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 004783F2 push eax
    Push(c, c.ecx);  // 004783F3 push ecx
    c.eax = c.esp;  // 004783F4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004783F6 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 004783FA mov [eax], esi
    CallAt(c, 0x0011E570, 0x00478401);  // 004783FC call 0x0011E570
    Push(c, c.esi);  // 00478401 push esi
    CallAt(c, R32(0x922574u), 0x00478408);  // 00478402 call [0x00922574]
    c.esp = c.esp + 0xCu;  // 00478408 add esp, 0x0C
    goto loc_00478348;  // 0047840B jmp 0x00478348
loc_00478410:
    c.ecx = c.esp + 0xCu;  // 00478410 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00478414 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00478421);  // 0047841C call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00478421 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00478425 pop edi
    c.esi = Pop(c);  // 00478426 pop esi
    W32(c.fs_base, c.ecx);  // 00478427 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047842E pop ebx
    c.esp = c.esp + 0x10u;  // 0047842F add esp, 0x10
    return Ret(c);  // 00478432 ret
}

// BroLvl_oran_RunOnLoop_4788F0 (004788F0): the texts event4_hanger2_mg; calls ScriptString_FromText, ScriptString_Release, ScriptString_FromRep, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40; the script interface's 0x922188, 0x9221C4, 0x922214, 0x922B94, 0x922B90, 0x922588; a loop; an SEH frame
void BroLvl_oran_RunOnLoop_4788F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004788F0 push 0xFFFFFFFF
    Push(c, 0x34046Cu);  // 004788F2 push 0x34046C
    c.eax = R32(c.fs_base);  // 004788F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004788FD push eax
    W32(c.fs_base, c.esp);  // 004788FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00478905 sub esp, 0x0C
    Push(c, c.ebx);  // 00478908 push ebx
    Push(c, c.esi);  // 00478909 push esi
    c.esi = R32(c.esp + 0x24u);  // 0047890A mov esi, [esp+0x24]
    Push(c, c.edi);  // 0047890E push edi
    Push(c, 0x485DE552u);  // 0047890F push 0x485DE552
    Push(c, c.esi);  // 00478914 push esi
    CallAt(c, R32(0x922188u), 0x0047891B);  // 00478915 call [0x00922188]
    Push(c, 0x6730AE8u);  // 0047891B push 0x6730AE8
    Push(c, c.esi);  // 00478920 push esi
    CallAt(c, R32(0x922188u), 0x00478927);  // 00478921 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 00478927 add esp, 0x10
    Push(c, 0x7F9F34u);  // 0047892A push 0x7F9F34
    c.ecx = c.esp + 0x2Cu;  // 0047892F lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00478938);  // 00478933 call 0x0011EB50
    c.edi = 0u;  // 00478938 xor edi, edi
    Push(c, c.edi);  // 0047893A push edi
    Push(c, c.edi);  // 0047893B push edi
    Push(c, c.edi);  // 0047893C push edi
    c.eax = c.esp + 0x34u;  // 0047893D lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 00478941 push 0xD786B4C
    Push(c, c.eax);  // 00478946 push eax
    W32(c.esp + 0x34u, c.edi);  // 00478947 mov [esp+0x34], edi
    CallAt(c, R32(0x9221C4u), 0x00478951);  // 0047894B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00478951 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 00478954 lea ecx, [esp+0x28]
    c.ebx = c.eax;  // 00478958 mov ebx, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0047895A mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00478967);  // 00478962 call 0x0011D640
    Push(c, c.ebx);  // 00478967 push ebx
    CallAt(c, R32(0x922214u), 0x0047896E);  // 00478968 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047896E add esp, 0x04
    if (c.eax == 0) goto loc_00478A31;  // 00478973 jz 0x00478A31
    c.ecx = R32(0x922EC0u);  // 00478979 mov ecx, [0x00922EC0]
    W32(c.esp + 0x28u, c.ecx);  // 0047897F mov [esp+0x28], ecx
    Push(c, c.edi);  // 00478983 push edi
    c.ecx = c.esp + 0x14u;  // 00478984 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.edi);  // 00478988 mov [esp+0x10], edi
    CallAt(c, 0x0011D5D0, 0x00478991);  // 0047898C call 0x0011D5D0
    c.eax = R32(0x8C62A0u);  // 00478991 mov eax, [0x008C62A0]
    c.eax = c.eax + 0x1F4u;  // 00478996 add eax, 0x1F4
    Push(c, c.eax);  // 0047899B push eax
    Push(c, c.esi);  // 0047899C push esi
    W32(c.esp + 0x28u, 0x1u);  // 0047899D mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x922B94u), 0x004789AB);  // 004789A5 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004789AB add esp, 0x08
    c.edi = 0xCE270885u;  // 004789AE mov edi, 0xCE270885
loc_004789B3:
    c.edx = c.esp + 0xCu;  // 004789B3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004789B7 push edx
    c.eax = c.esp + 0x2Cu;  // 004789B8 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004789BC push eax
    Push(c, c.edi);  // 004789BD push edi
    Push(c, c.ecx);  // 004789BE push ecx
    c.eax = c.esp;  // 004789BF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004789C1 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004789C5 mov [eax], esi
    CallAt(c, 0x0045CF40, 0x004789CC);  // 004789C7 call 0x0045CF40
    c.edx = R32(0x921D04u);  // 004789CC mov edx, [0x00921D04]
    c.ecx = R32(c.esp + 0x1Cu);  // 004789D2 mov ecx, [esp+0x1C]
    c.eax = R32(c.edx + 0x7F8u);  // 004789D6 mov eax, [edx+0x7F8]
    c.esp = c.esp + 0x10u;  // 004789DC add esp, 0x10
    if (c.ecx != c.eax) {  // 004789E1 jz 0x004789FD
        Push(c, c.esi);  // 004789E3 push esi
        CallAt(c, R32(0x922B90u), 0x004789EA);  // 004789E4 call [0x00922B90]
        c.ecx = R32(c.esp + 0x2Cu);  // 004789EA mov ecx, [esp+0x2C]
        c.eax = c.eax + c.ecx;  // 004789EE add eax, ecx
        Push(c, c.eax);  // 004789F0 push eax
        Push(c, c.esi);  // 004789F1 push esi
        CallAt(c, R32(0x922B94u), 0x004789F8);  // 004789F2 call [0x00922B94]
        c.esp = c.esp + 0xCu;  // 004789F8 add esp, 0x0C
        goto loc_004789B3;  // 004789FB jmp 0x004789B3
    }
    Push(c, c.ebx);  // 004789FD push ebx
    CallAt(c, R32(0x922588u), 0x00478A04);  // 004789FE call [0x00922588]
    c.edx = R32(0x921D04u);  // 00478A04 mov edx, [0x00921D04]
    c.ecx = R32(c.edx + 0x7F8u);  // 00478A0A mov ecx, [edx+0x7F8]
    c.esp = c.esp + 0x4u;  // 00478A10 add esp, 0x04
    if (c.eax == c.ecx) goto loc_004789B3;  // 00478A15 jz 0x004789B3
    Push(c, c.esi);  // 00478A17 push esi
    CallAt(c, R32(0x922B90u), 0x00478A1E);  // 00478A18 call [0x00922B90]
    c.ecx = R32(c.esp + 0x2Cu);  // 00478A1E mov ecx, [esp+0x2C]
    c.eax = c.eax + c.ecx;  // 00478A22 add eax, ecx
    Push(c, c.eax);  // 00478A24 push eax
    Push(c, c.esi);  // 00478A25 push esi
    CallAt(c, R32(0x922B94u), 0x00478A2C);  // 00478A26 call [0x00922B94]
    c.esp = c.esp + 0xCu;  // 00478A2C add esp, 0x0C
    goto loc_004789B3;  // 00478A2F jmp 0x004789B3
loc_00478A31:
    c.ecx = R32(c.esp + 0x18u);  // 00478A31 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00478A35 pop edi
    c.esi = Pop(c);  // 00478A36 pop esi
    W32(c.fs_base, c.ecx);  // 00478A37 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00478A3E pop ebx
    c.esp = c.esp + 0x18u;  // 00478A3F add esp, 0x18
    return Ret(c);  // 00478A42 ret
}

// BroLvl_oran_Event1Axis_WaitFramesLoop_47E050 (0047E050): a piece of BroLvl_oran_Event1Axis (+0x180); the texts convoy1; calls ScriptString_FromText, BroLvl_oran_FindVehicleByTargetname, Scr_WaitFrames; the script interface's 0x922188, 0x922BA0, 0x922800, 0x9227FC; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_Event1Axis_WaitFramesLoop_47E050(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D04u);  // 0047E050 mov eax, [0x00921D04]
    c.esp = c.esp - 0x54u;  // 0047E055 sub esp, 0x54
    ua = c.eax;
    Push(c, c.esi);  // 0047E05A push esi
    if (ua != 0) {  // 0047E05B jz 0x0047E062
        c.eax = c.eax + 0x4u;  // 0047E05D add eax, 0x04
        goto loc_0047E064;  // 0047E060 jmp 0x0047E064
    }
    c.eax = 0u;  // 0047E062 xor eax, eax
loc_0047E064:
    c.eax = R32(c.eax);  // 0047E064 mov eax, [eax]
    Push(c, 0x5932E2F9u);  // 0047E066 push 0x5932E2F9
    Push(c, c.eax);  // 0047E06B push eax
    CallAt(c, R32(0x922188u), 0x0047E072);  // 0047E06C call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0047E072 add esp, 0x04
    c.ecx = c.esp;  // 0047E075 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0047E077 mov [esp+0x10], esp
    Push(c, 0x7FA470u);  // 0047E07B push 0x7FA470
    CallAt(c, 0x0011EB50, 0x0047E085);  // 0047E080 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0047E085 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0047E089 push eax
    CallAt(c, 0x0047CCC0, 0x0047E08F);  // 0047E08A call 0x0047CCC0
    c.esi = R32(c.esp + 0xCu);  // 0047E08F mov esi, [esp+0x0C]
    c.ecx = c.esp + 0x30u;  // 0047E093 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 0047E097 push esi
    Push(c, c.ecx);  // 0047E098 push ecx
    CallAt(c, R32(0x922BA0u), 0x0047E09F);  // 0047E099 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0047E09F mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0047E0A1 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0047E0A4 mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0047E0A8 movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x2Cu, c.edx);  // 0047E0AE mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 0047E0B2 mov edx, [eax+0x08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0047E0B5 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E0BB movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x10u;  // 0047E0C3 add esp, 0x10
    W32(c.esp + 0x24u, c.edx);  // 0047E0C6 mov [esp+0x24], edx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0047E0CA movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0047E0D0 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0047E0D6 movss [esp+0x18], xmm0
    c.esp = c.esp;  // 0047E0DC lea esp, [esp]
loc_0047E0E0:
    c.eax = c.esp + 0x34u;  // 0047E0E0 lea eax, [esp+0x34]
    Push(c, c.esi);  // 0047E0E4 push esi
    Push(c, c.eax);  // 0047E0E5 push eax
    CallAt(c, R32(0x922BA0u), 0x0047E0EC);  // 0047E0E6 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0047E0EC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0047E0EE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0047E0F1 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0047E0F4 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 0047E0F8 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0047E0FC movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 0047E102 subss xmm0, [esp+0x0C]
    c.ecx = c.esp + 0x48u;  // 0047E108 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 0047E10C push esi
    Push(c, c.ecx);  // 0047E10D push ecx
    W32(c.esp + 0x34u, c.eax);  // 0047E10E mov [esp+0x34], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0047E112 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922BA0u), 0x0047E11E);  // 0047E118 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0047E11E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0047E120 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0047E123 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0047E127 mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 0047E12A mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 0047E12F mov eax, [eax+0x7F8]
    W32(c.esp + 0x3Cu, c.ecx);  // 0047E135 mov [esp+0x3C], ecx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0047E139 movss xmm0, dword ptr [esp+0x3C]
    Push(c, c.eax);  // 0047E13F push eax
    c.ecx = c.esp + 0x60u;  // 0047E140 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0047E144 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0047E145 mov [esp+0x48], edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0047E149 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922800u), 0x0047E155);  // 0047E14F call [0x00922800]
    c.edx = R32(c.eax);  // 0047E155 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0047E157 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047E15B mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0047E15E mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047E162 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0047E165 mov eax, [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 0047E169 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0047E16D movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0047E173 addss xmm0, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 0047E179 mov [esp+0x30], edx
    c.edx = R32(0x921D04u);  // 0047E17D mov edx, [0x00921D04]
    c.ecx = c.esp + 0x28u;  // 0047E183 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0047E187 movss [esp+0x2C], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 0047E18D mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 0047E193 push ecx
    Push(c, c.eax);  // 0047E194 push eax
    CallAt(c, R32(0x9227FCu), 0x0047E19B);  // 0047E195 call [0x009227FC]
    Push(c, 0x0u);  // 0047E19B push 0x00
    CallAt(c, 0x0011E540, 0x0047E1A2);  // 0047E19D call 0x0011E540
    c.esp = c.esp + 0x24u;  // 0047E1A2 add esp, 0x24
    goto loc_0047E0E0;  // 0047E1A5 jmp 0x0047E0E0
}

// BroLvl_oran_WaitFramesLoop_4834D0 (004834D0): the texts flyby_planes; calls Scr_WaitFrames, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x9221A4, 0x922540; a loop; an SEH frame
void BroLvl_oran_WaitFramesLoop_4834D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004834D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004834D6 push 0xFFFFFFFF
    Push(c, 0x340E96u);  // 004834D8 push 0x340E96
    Push(c, c.eax);  // 004834DD push eax
    c.eax = R32(0x921D04u);  // 004834DE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 004834E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004834EA sub esp, 0x10
    Push(c, c.ebx);  // 004834ED push ebx
    c.ebx = 0u;  // 004834EE xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 004834F2 push esi
    if (ua != ub) {  // 004834F3 jz 0x004834FA
        c.eax = c.eax + 0x4u;  // 004834F5 add eax, 0x04
        goto loc_004834FC;  // 004834F8 jmp 0x004834FC
    }
    c.eax = 0u;  // 004834FA xor eax, eax
loc_004834FC:
    c.eax = R32(c.eax);  // 004834FC mov eax, [eax]
    Push(c, 0x1074CEC6u);  // 004834FE push 0x1074CEC6
    Push(c, c.eax);  // 00483503 push eax
    CallAt(c, R32(0x9221A4u), 0x0048350A);  // 00483504 call [0x009221A4]
    Push(c, c.ebx);  // 0048350A push ebx
    CallAt(c, 0x0011E540, 0x00483510);  // 0048350B call 0x0011E540
    c.esp = c.esp + 0xCu;  // 00483510 add esp, 0x0C
    W32(c.esp + 0xCu, c.ebx);  // 00483513 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00483517 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0048351B mov [esp+0x14], ebx
    Push(c, 0x7FA8A8u);  // 0048351F push 0x7FA8A8
    c.ecx = c.esp + 0xCu;  // 00483524 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00483528 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x00483531);  // 0048352C call 0x0011EB50
    Push(c, c.ebx);  // 00483531 push ebx
    c.ecx = c.esp + 0x10u;  // 00483532 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00483536 push ecx
    c.eax = 0x2D36ED4Eu;  // 00483537 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0048353C push eax
    c.edx = c.esp + 0x14u;  // 0048353D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00483541 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00483542 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x0048354C);  // 00483547 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0048354C add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0048354F lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00483553 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0048355C);  // 00483557 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0048355C mov ecx, [esp+0x14]
    c.eax = 0u;  // 00483560 xor eax, eax
    c.esi = 0u;  // 00483562 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00483566 setnle al
    if (c.eax == c.ebx) goto loc_004835B1;  // 0048356B jz 0x004835B1
    c.ecx = c.ecx;  // 0048356D lea ecx, [ecx]
loc_00483570:
    if (c.esi < c.ecx) {  // 00483572 jnb 0x0048357D
        c.eax = R32(c.esp + 0xCu);  // 00483574 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 00483578 lea eax, [eax+esi*4]
        goto loc_00483595;  // 0048357B jmp 0x00483595
    }
    c.eax = c.esi + 0x1u;  // 0048357D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00483580 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00483583 push ecx
    Push(c, c.eax);  // 00483584 push eax
    c.ecx = c.esp + 0x14u;  // 00483585 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x0048358E);  // 00483589 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 0048358E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 00483592 lea eax, [edx+esi*4]
loc_00483595:
    c.eax = R32(c.eax);  // 00483595 mov eax, [eax]
    Push(c, c.eax);  // 00483597 push eax
    CallAt(c, R32(0x922540u), 0x0048359E);  // 00483598 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 0048359E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004835A2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004835A5 inc esi
    c.eax = 0u;  // 004835A6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004835AA setl al
    if (c.eax != c.ebx) goto loc_00483570;  // 004835AF jnz 0x00483570
loc_004835B1:
    c.ecx = R32(0x921D04u);  // 004835B1 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 004835B7 push ebx
    c.ecx = c.ecx + 0x9D8u;  // 004835B8 add ecx, 0x9D8
    Push(c, c.ebx);  // 004835BE push ebx
    CallAt(c, 0x00015A90, 0x004835C4);  // 004835BF call 0x00015A90
    c.eax = R32(c.esp + 0xCu);  // 004835C4 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 004835C8 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004835CB mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004835D3 pop ebx
    if (ua != ub) {  // 004835D4 jz 0x004835DF
        Push(c, c.eax);  // 004835D6 push eax
        CallAt(c, 0x002F5E10, 0x004835DC);  // 004835D7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004835DC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004835DF mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004835E3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004835EA add esp, 0x1C
    return Ret(c);  // 004835ED ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0046C7A0) { decomp::BroLvl_oran_StukaBomberFlyby_Wait_46C7A0(ctx); }
DECOMP_FUNC(0046D230) { decomp::BroLvl_oran_Event3OutsideRedNode_WaitTill_46D230(ctx); }
DECOMP_FUNC(0046D720) { decomp::BroLvl_oran_Event4Hangar3Smoke_WaitTill_46D720(ctx); }
DECOMP_FUNC(0046D9D0) { decomp::BroLvl_oran_WaitLoop_46D9D0(ctx); }
DECOMP_FUNC(00475230) { decomp::BroLvl_oran__MG_kill_zone_RunOnLoop_475230(ctx); }
DECOMP_FUNC(00475EA0) { decomp::BroLvl_oran_airshow_Air_Show_Commentary_RunOn_475EA0(ctx); }
DECOMP_FUNC(00478310) { decomp::BroLvl_oran_WaitOpenDoor_WaitTillLoop_478310(ctx); }
DECOMP_FUNC(004788F0) { decomp::BroLvl_oran_RunOnLoop_4788F0(ctx); }
DECOMP_FUNC(0047E050) { decomp::BroLvl_oran_Event1Axis_WaitFramesLoop_47E050(ctx); }
DECOMP_FUNC(004834D0) { decomp::BroLvl_oran_WaitFramesLoop_4834D0(ctx); }
