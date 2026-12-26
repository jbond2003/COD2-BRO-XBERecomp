// script / PIANLUPO mission section, agent 1 round 69: pianlupo level script functions (one per code shape; the functions of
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

// BroLvl_piano_lupo_Ev8BunkerDestroy (0060A5E0): the texts piano_lupo_zone15, ev8_bunker1, script_model, p_lvl_bkr_destroy_4, bunker_idle_3, ev8_bunker2, ev8_bunker3, ev8_wall1_sbm, ev8_wall2_sbm; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922494, 0x9221C4, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922548, 0x9221DC, 0x922794, 0x922574; an SEH frame
void BroLvl_piano_lupo_Ev8BunkerDestroy(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060A5E0 push 0xFFFFFFFF
    Push(c, 0x35381Au);  // 0060A5E2 push 0x35381A
    c.eax = R32(c.fs_base);  // 0060A5E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060A5ED push eax
    W32(c.fs_base, c.esp);  // 0060A5EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0060A5F5 sub esp, 0x40
    Push(c, c.ebx);  // 0060A5F8 push ebx
    Push(c, c.ebp);  // 0060A5F9 push ebp
    Push(c, c.esi);  // 0060A5FA push esi
    Push(c, c.edi);  // 0060A5FB push edi
    Push(c, 0x80E648u);  // 0060A5FC push 0x80E648
    c.ecx = c.esp + 0x14u;  // 0060A601 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A60A);  // 0060A605 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0060A60A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0060A60E push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 0060A60F mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x922494u), 0x0060A61D);  // 0060A617 call [0x00922494]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0060A61D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0060A620 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0060A623 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0060A627 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 0060A629 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A632);  // 0060A62D call 0x0011D640
    Push(c, 0x80E63Cu);  // 0060A632 push 0x80E63C
    c.ecx = c.esp + 0x14u;  // 0060A637 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A640);  // 0060A63B call 0x0011EB50
    Push(c, 0x0u);  // 0060A640 push 0x00
    Push(c, 0x0u);  // 0060A642 push 0x00
    Push(c, 0x0u);  // 0060A644 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0060A646 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060A64A push 0xD786B4C
    Push(c, c.ecx);  // 0060A64F push ecx
    W32(c.esp + 0x6Cu, 0x1u);  // 0060A650 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0060A65E);  // 0060A658 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060A65E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060A661 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0060A665 mov ebp, eax
    W32(c.esp + 0x58u, c.esi);  // 0060A667 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A670);  // 0060A66B call 0x0011D640
    Push(c, 0x83AB98u);  // 0060A670 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0060A675 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A67E);  // 0060A679 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 0060A67E lea edx, [esp+0x20]
    Push(c, c.ebp);  // 0060A682 push ebp
    Push(c, c.edx);  // 0060A683 push edx
    W32(c.esp + 0x60u, 0x2u);  // 0060A684 mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x922B20u), 0x0060A692);  // 0060A68C call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060A692 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0060A694 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060A698 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0060A69B mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0060A69F mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0060A6A2 push 0x00
    c.ecx = c.esp + 0x20u;  // 0060A6A4 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060A6A8 push ecx
    c.edx = c.esp + 0x20u;  // 0060A6A9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0060A6AD push edx
    W32(c.esp + 0x30u, c.eax);  // 0060A6AE mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x0060A6B8);  // 0060A6B2 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0060A6B8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060A6BB lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0060A6BF mov ebx, eax
    W32(c.esp + 0x58u, c.esi);  // 0060A6C1 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A6CA);  // 0060A6C5 call 0x0011D640
    c.eax = c.esp + 0x20u;  // 0060A6CA lea eax, [esp+0x20]
    Push(c, c.ebp);  // 0060A6CE push ebp
    Push(c, c.eax);  // 0060A6CF push eax
    CallAt(c, R32(0x922BA0u), 0x0060A6D6);  // 0060A6D0 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0060A6D6 mov edx, [eax]
    Push(c, c.ecx);  // 0060A6D8 push ecx
    c.ecx = c.esp;  // 0060A6D9 mov ecx, esp
    W32(c.ecx, c.edx);  // 0060A6DB mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0060A6DD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0060A6E0 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0060A6E3 mov [ecx+0x04], edx
    Push(c, c.ebx);  // 0060A6E6 push ebx
    W32(c.ecx + 0x8u, c.eax);  // 0060A6E7 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0060A6F0);  // 0060A6EA call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0060A6F0 add esp, 0x10
    Push(c, 0x80E628u);  // 0060A6F3 push 0x80E628
    c.ecx = c.esp + 0x14u;  // 0060A6F8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A701);  // 0060A6FC call 0x0011EB50
    W32(c.esp + 0x58u, 0x3u);  // 0060A701 mov dword ptr [esp+0x58], 0x03
    Push(c, c.edi);  // 0060A709 push edi
    c.ecx = c.esp + 0x14u;  // 0060A70A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060A70E push ecx
    Push(c, c.ebx);  // 0060A70F push ebx
    CallAt(c, R32(0x922548u), 0x0060A716);  // 0060A710 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0060A716 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0060A719 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 0060A71D mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A726);  // 0060A721 call 0x0011D640
    Push(c, 0x80E618u);  // 0060A726 push 0x80E618
    c.ecx = c.esp + 0x14u;  // 0060A72B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A734);  // 0060A72F call 0x0011EB50
    Push(c, 0x0u);  // 0060A734 push 0x00
    Push(c, 0x0u);  // 0060A736 push 0x00
    Push(c, 0x0u);  // 0060A738 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0060A73A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0060A73E push edx
    Push(c, c.ebx);  // 0060A73F push ebx
    W32(c.esp + 0x6Cu, 0x4u);  // 0060A740 mov dword ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221DCu), 0x0060A74E);  // 0060A748 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0060A74E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060A751 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 0060A755 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A75E);  // 0060A759 call 0x0011D640
    Push(c, 0x80E60Cu);  // 0060A75E push 0x80E60C
    c.ecx = c.esp + 0x14u;  // 0060A763 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A76C);  // 0060A767 call 0x0011EB50
    Push(c, 0x0u);  // 0060A76C push 0x00
    Push(c, 0x0u);  // 0060A76E push 0x00
    Push(c, 0x0u);  // 0060A770 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060A772 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060A776 push 0xD786B4C
    Push(c, c.eax);  // 0060A77B push eax
    W32(c.esp + 0x6Cu, 0x5u);  // 0060A77C mov dword ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221C4u), 0x0060A78A);  // 0060A784 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060A78A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060A78D lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0060A791 mov ebp, eax
    W32(c.esp + 0x58u, c.esi);  // 0060A793 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A79C);  // 0060A797 call 0x0011D640
    Push(c, 0x83AB98u);  // 0060A79C push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0060A7A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A7AA);  // 0060A7A5 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 0060A7AA lea ecx, [esp+0x20]
    Push(c, c.ebp);  // 0060A7AE push ebp
    Push(c, c.ecx);  // 0060A7AF push ecx
    W32(c.esp + 0x60u, 0x6u);  // 0060A7B0 mov dword ptr [esp+0x60], 0x06
    CallAt(c, R32(0x922B20u), 0x0060A7BE);  // 0060A7B8 call [0x00922B20]
    c.edx = R32(c.eax);  // 0060A7BE mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0060A7C0 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060A7C4 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0060A7C7 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 0060A7CB mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0060A7CE push 0x00
    c.eax = c.esp + 0x20u;  // 0060A7D0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0060A7D4 push eax
    c.ecx = c.esp + 0x20u;  // 0060A7D5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060A7D9 push ecx
    W32(c.esp + 0x30u, c.edx);  // 0060A7DA mov [esp+0x30], edx
    CallAt(c, R32(0x9222F0u), 0x0060A7E4);  // 0060A7DE call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0060A7E4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060A7E7 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0060A7EB mov ebx, eax
    W32(c.esp + 0x58u, c.esi);  // 0060A7ED mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A7F6);  // 0060A7F1 call 0x0011D640
    c.edx = c.esp + 0x20u;  // 0060A7F6 lea edx, [esp+0x20]
    Push(c, c.ebp);  // 0060A7FA push ebp
    Push(c, c.edx);  // 0060A7FB push edx
    CallAt(c, R32(0x922BA0u), 0x0060A802);  // 0060A7FC call [0x00922BA0]
    c.edx = R32(c.eax);  // 0060A802 mov edx, [eax]
    Push(c, c.ecx);  // 0060A804 push ecx
    c.ecx = c.esp;  // 0060A805 mov ecx, esp
    W32(c.ecx, c.edx);  // 0060A807 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0060A809 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0060A80C mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0060A80F mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0060A812 mov [ecx+0x08], eax
    Push(c, c.ebx);  // 0060A815 push ebx
    CallAt(c, R32(0x922BA4u), 0x0060A81C);  // 0060A816 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0060A81C add esp, 0x10
    Push(c, 0x80E628u);  // 0060A81F push 0x80E628
    c.ecx = c.esp + 0x14u;  // 0060A824 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A82D);  // 0060A828 call 0x0011EB50
    Push(c, c.edi);  // 0060A82D push edi
    c.ecx = c.esp + 0x14u;  // 0060A82E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060A832 push ecx
    Push(c, c.ebx);  // 0060A833 push ebx
    W32(c.esp + 0x64u, 0x7u);  // 0060A834 mov dword ptr [esp+0x64], 0x07
    CallAt(c, R32(0x922548u), 0x0060A842);  // 0060A83C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0060A842 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0060A845 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 0060A849 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A852);  // 0060A84D call 0x0011D640
    Push(c, 0x80E618u);  // 0060A852 push 0x80E618
    c.ecx = c.esp + 0x14u;  // 0060A857 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A860);  // 0060A85B call 0x0011EB50
    Push(c, 0x0u);  // 0060A860 push 0x00
    Push(c, 0x0u);  // 0060A862 push 0x00
    Push(c, 0x0u);  // 0060A864 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0060A866 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0060A86A push edx
    Push(c, c.ebx);  // 0060A86B push ebx
    W32(c.esp + 0x6Cu, 0x8u);  // 0060A86C mov dword ptr [esp+0x6C], 0x08
    CallAt(c, R32(0x9221DCu), 0x0060A87A);  // 0060A874 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0060A87A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060A87D lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 0060A881 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A88A);  // 0060A885 call 0x0011D640
    Push(c, 0x80E600u);  // 0060A88A push 0x80E600
    c.ecx = c.esp + 0x14u;  // 0060A88F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A898);  // 0060A893 call 0x0011EB50
    Push(c, 0x0u);  // 0060A898 push 0x00
    Push(c, 0x0u);  // 0060A89A push 0x00
    Push(c, 0x0u);  // 0060A89C push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060A89E lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060A8A2 push 0xD786B4C
    Push(c, c.eax);  // 0060A8A7 push eax
    W32(c.esp + 0x6Cu, 0x9u);  // 0060A8A8 mov dword ptr [esp+0x6C], 0x09
    CallAt(c, R32(0x9221C4u), 0x0060A8B6);  // 0060A8B0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060A8B6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060A8B9 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0060A8BD mov ebp, eax
    W32(c.esp + 0x58u, c.esi);  // 0060A8BF mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A8C8);  // 0060A8C3 call 0x0011D640
    Push(c, 0x83AB98u);  // 0060A8C8 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0060A8CD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A8D6);  // 0060A8D1 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 0060A8D6 lea ecx, [esp+0x20]
    Push(c, c.ebp);  // 0060A8DA push ebp
    Push(c, c.ecx);  // 0060A8DB push ecx
    W32(c.esp + 0x60u, 0xAu);  // 0060A8DC mov dword ptr [esp+0x60], 0x0A
    CallAt(c, R32(0x922B20u), 0x0060A8EA);  // 0060A8E4 call [0x00922B20]
    c.edx = R32(c.eax);  // 0060A8EA mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0060A8EC mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060A8F0 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0060A8F3 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 0060A8F7 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0060A8FA push 0x00
    c.eax = c.esp + 0x20u;  // 0060A8FC lea eax, [esp+0x20]
    Push(c, c.eax);  // 0060A900 push eax
    c.ecx = c.esp + 0x20u;  // 0060A901 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060A905 push ecx
    W32(c.esp + 0x30u, c.edx);  // 0060A906 mov [esp+0x30], edx
    CallAt(c, R32(0x9222F0u), 0x0060A910);  // 0060A90A call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0060A910 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060A913 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0060A917 mov ebx, eax
    W32(c.esp + 0x58u, c.esi);  // 0060A919 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A922);  // 0060A91D call 0x0011D640
    c.edx = c.esp + 0x20u;  // 0060A922 lea edx, [esp+0x20]
    Push(c, c.ebp);  // 0060A926 push ebp
    Push(c, c.edx);  // 0060A927 push edx
    CallAt(c, R32(0x922BA0u), 0x0060A92E);  // 0060A928 call [0x00922BA0]
    Push(c, c.ecx);  // 0060A92E push ecx
    c.ecx = c.esp;  // 0060A92F mov ecx, esp
    c.edx = R32(c.eax);  // 0060A931 mov edx, [eax]
    W32(c.ecx, c.edx);  // 0060A933 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0060A935 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0060A938 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0060A93B mov [ecx+0x04], edx
    Push(c, c.ebx);  // 0060A93E push ebx
    W32(c.ecx + 0x8u, c.eax);  // 0060A93F mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0060A948);  // 0060A942 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0060A948 add esp, 0x10
    Push(c, 0x80E628u);  // 0060A94B push 0x80E628
    c.ecx = c.esp + 0x14u;  // 0060A950 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A959);  // 0060A954 call 0x0011EB50
    Push(c, c.edi);  // 0060A959 push edi
    c.ecx = c.esp + 0x14u;  // 0060A95A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060A95E push ecx
    Push(c, c.ebx);  // 0060A95F push ebx
    W32(c.esp + 0x64u, 0xBu);  // 0060A960 mov dword ptr [esp+0x64], 0x0B
    CallAt(c, R32(0x922548u), 0x0060A96E);  // 0060A968 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0060A96E add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0060A971 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 0060A975 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A97E);  // 0060A979 call 0x0011D640
    Push(c, 0x80E618u);  // 0060A97E push 0x80E618
    c.ecx = c.esp + 0x14u;  // 0060A983 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A98C);  // 0060A987 call 0x0011EB50
    Push(c, 0x0u);  // 0060A98C push 0x00
    Push(c, 0x0u);  // 0060A98E push 0x00
    Push(c, 0x0u);  // 0060A990 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0060A992 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0060A996 push edx
    Push(c, c.ebx);  // 0060A997 push ebx
    W32(c.esp + 0x6Cu, 0xCu);  // 0060A998 mov dword ptr [esp+0x6C], 0x0C
    CallAt(c, R32(0x9221DCu), 0x0060A9A6);  // 0060A9A0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0060A9A6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060A9A9 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 0060A9AD mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A9B6);  // 0060A9B1 call 0x0011D640
    Push(c, 0x80E5F0u);  // 0060A9B6 push 0x80E5F0
    c.ecx = c.esp + 0x14u;  // 0060A9BB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A9C4);  // 0060A9BF call 0x0011EB50
    Push(c, 0x0u);  // 0060A9C4 push 0x00
    Push(c, 0x0u);  // 0060A9C6 push 0x00
    Push(c, 0x0u);  // 0060A9C8 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060A9CA lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060A9CE push 0xD786B4C
    Push(c, c.eax);  // 0060A9D3 push eax
    W32(c.esp + 0x6Cu, 0xDu);  // 0060A9D4 mov dword ptr [esp+0x6C], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0060A9E2);  // 0060A9DC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060A9E2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060A9E5 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0060A9E9 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 0060A9EB mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060A9F4);  // 0060A9EF call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0060A9F4 lea ecx, [esp+0x38]
    Push(c, c.edi);  // 0060A9F8 push edi
    Push(c, c.ecx);  // 0060A9F9 push ecx
    CallAt(c, R32(0x922B20u), 0x0060AA00);  // 0060A9FA call [0x00922B20]
    c.edx = R32(c.eax);  // 0060AA00 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0060AA02 mov ecx, [eax+0x04]
    Push(c, 0x3DCCCCCDu);  // 0060AA05 push 0x3DCCCCCD
    W32(c.esp + 0x20u, c.edx);  // 0060AA0A mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 0060AA0E mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0060AA11 movss xmm2, dword ptr [esp+0x20]
    Push(c, 0x3DCCCCCDu);  // 0060AA17 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 0060AA1C push 0x3DCCCCCD
    c.eax = c.esp + 0x34u;  // 0060AA21 lea eax, [esp+0x34]
    W32(c.esp + 0x30u, c.edx);  // 0060AA25 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0060AA29 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x80E5ECu);  // 0060AA2F subss xmm0, [0x0080E5EC]
    Push(c, c.eax);  // 0060AA37 push eax
    W32(c.esp + 0x30u, c.ecx);  // 0060AA38 mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0060AA3C movss xmm1, dword ptr [esp+0x30]
    Push(c, c.edi);  // 0060AA42 push edi
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0060AA43 movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0060AA49 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0060AA4F movss [esp+0x44], xmm0
    CallAt(c, R32(0x922794u), 0x0060AA5B);  // 0060AA55 call [0x00922794]
    Push(c, c.edi);  // 0060AA5B push edi
    CallAt(c, R32(0x922574u), 0x0060AA62);  // 0060AA5C call [0x00922574]
    c.esp = c.esp + 0x20u;  // 0060AA62 add esp, 0x20
    Push(c, 0x80E5DCu);  // 0060AA65 push 0x80E5DC
    c.ecx = c.esp + 0x14u;  // 0060AA6A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060AA73);  // 0060AA6E call 0x0011EB50
    Push(c, 0x0u);  // 0060AA73 push 0x00
    Push(c, 0x0u);  // 0060AA75 push 0x00
    Push(c, 0x0u);  // 0060AA77 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0060AA79 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060AA7D push 0xD786B4C
    Push(c, c.ecx);  // 0060AA82 push ecx
    W32(c.esp + 0x6Cu, 0xEu);  // 0060AA83 mov dword ptr [esp+0x6C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0060AA91);  // 0060AA8B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060AA91 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060AA94 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0060AA98 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 0060AA9A mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0060AAA3);  // 0060AA9E call 0x0011D640
    c.edx = c.esp + 0x44u;  // 0060AAA3 lea edx, [esp+0x44]
    Push(c, c.edi);  // 0060AAA7 push edi
    Push(c, c.edx);  // 0060AAA8 push edx
    CallAt(c, R32(0x922B20u), 0x0060AAAF);  // 0060AAA9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060AAAF mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0060AAB1 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0060AAB4 mov eax, [eax+0x08]
    Push(c, 0x3DCCCCCDu);  // 0060AAB7 push 0x3DCCCCCD
    W32(c.esp + 0x20u, c.ecx);  // 0060AABC mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0060AAC0 movss xmm0, dword ptr [esp+0x20]
    Push(c, 0x3DCCCCCDu);  // 0060AAC6 push 0x3DCCCCCD
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0060AACB movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.edx);  // 0060AAD1 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0060AAD5 movss xmm0, dword ptr [esp+0x28]
    Push(c, 0x3DCCCCCDu);  // 0060AADB push 0x3DCCCCCD
    c.ecx = c.esp + 0x40u;  // 0060AAE0 lea ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0060AAE4 movss [esp+0x44], xmm0
    W32(c.esp + 0x30u, c.eax);  // 0060AAEA mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0060AAEE movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x80E5ECu);  // 0060AAF4 subss xmm0, [0x0080E5EC]
    Push(c, c.ecx);  // 0060AAFC push ecx
    Push(c, c.edi);  // 0060AAFD push edi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0060AAFE movss [esp+0x50], xmm0
    CallAt(c, R32(0x922794u), 0x0060AB0A);  // 0060AB04 call [0x00922794]
    Push(c, c.edi);  // 0060AB0A push edi
    CallAt(c, R32(0x922574u), 0x0060AB11);  // 0060AB0B call [0x00922574]
    c.ecx = R32(c.esp + 0x70u);  // 0060AB11 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x20u;  // 0060AB15 add esp, 0x20
    c.edi = Pop(c);  // 0060AB18 pop edi
    c.esi = Pop(c);  // 0060AB19 pop esi
    c.ebp = Pop(c);  // 0060AB1A pop ebp
    W32(c.fs_base, c.ecx);  // 0060AB1B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060AB22 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0060AB23 add esp, 0x4C
    return Ret(c);  // 0060AB26 ret
}

// BroLvl_piano_lupo_Event6FlakPuffs (00644AD0): the texts ev5_flak_puff2, ev6_flak_puff1, ev5_flak_puff4, ev6_flak_puff3, ev6_flak_puff_battle2, ev6_flak_puff_battle1; calls DynArray_Reserve12_PROLOGUE, Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO, ScriptString_FromText, Scr_StartThread_ent_str_f_f_PIANLUPO, ScriptString_Release, Scr_Free; an SEH frame
void BroLvl_piano_lupo_Event6FlakPuffs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00644AD0 push 0xFFFFFFFF
    Push(c, 0x357417u);  // 00644AD2 push 0x357417
    c.eax = R32(c.fs_base);  // 00644AD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00644ADD push eax
    W32(c.fs_base, c.esp);  // 00644ADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00644AE5 sub esp, 0x58
    Push(c, c.ebx);  // 00644AE8 push ebx
    Push(c, c.ebp);  // 00644AE9 push ebp
    c.ebx = 0u;  // 00644AEA xor ebx, ebx
    Push(c, c.esi);  // 00644AEC push esi
    Push(c, c.edi);  // 00644AED push edi
    W32(c.esp + 0x20u, c.ebx);  // 00644AEE mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00644AF2 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00644AF6 mov [esp+0x28], ebx
    W32(c.esp + 0x70u, c.ebx);  // 00644AFA mov [esp+0x70], ebx
    W32(c.esp + 0x44u, c.ebx);  // 00644AFE mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 00644B02 mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 00644B06 mov [esp+0x4C], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00644B0A mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00644B0E mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00644B12 mov [esp+0x34], ebx
    LoadSS(c, 0, R32(0x83EB24u));  // 00644B16 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EC9Cu));  // 00644B1E movss xmm1, dword ptr [0x0083EC9C]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00644B26 movss [esp+0x58], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00644B2C movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x812694u));  // 00644B32 movss xmm0, dword ptr [0x00812694]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00644B3A movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x812690u));  // 00644B40 movss xmm0, dword ptr [0x00812690]
    Push(c, 0x4u);  // 00644B48 push 0x04
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00644B4A movss [esp+0x60], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 00644B50 movss xmm1, dword ptr [0x0083EBF8]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00644B58 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x81268Cu));  // 00644B5E movss xmm0, dword ptr [0x0081268C]
    c.edi = 0x1u;  // 00644B66 mov edi, 0x01
    c.esi = 0x3u;  // 00644B6B mov esi, 0x03
    Push(c, c.edi);  // 00644B70 push edi
    c.ecx = c.esp + 0x28u;  // 00644B71 lea ecx, [esp+0x28]
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 00644B75 mov byte ptr [esp+0x78], 0x02
    W32(c.esp + 0x58u, c.esi);  // 00644B7A mov [esp+0x58], esi
    W32(c.esp + 0x5Cu, 0xDu);  // 00644B7E mov dword ptr [esp+0x5C], 0x0D
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00644B86 movss [esp+0x68], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00644B8C movss [esp+0x48], xmm0
    CallAt(c, 0x0045CDE0, 0x00644B97);  // 00644B92 call 0x0045CDE0
    c.eax = R32(c.esp + 0x20u);  // 00644B97 mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x38u);  // 00644B9B mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x812688u));  // 00644B9F movss xmm0, dword ptr [0x00812688]
    c.ecx = c.eax;  // 00644BA7 mov ecx, eax
    W32(c.ecx, c.edx);  // 00644BA9 mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00644BAB mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.edx);  // 00644BAF mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 00644BB2 mov edx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00644BB6 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x812684u));  // 00644BBC movss xmm0, dword ptr [0x00812684]
    W32(c.ecx + 0x8u, c.edx);  // 00644BC4 mov [ecx+0x08], edx
    ua = R32(c.esp + 0x28u); ub = c.edi;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00644BCB movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x812680u));  // 00644BD1 movss xmm0, dword ptr [0x00812680]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00644BD9 movss [esp+0x40], xmm0
    if (ua > ub) {  // 00644BDF jbe 0x00644BE6
        c.ecx = c.eax + 0xCu;  // 00644BE1 lea ecx, [eax+0x0C]
        goto loc_00644BFE;  // 00644BE4 jmp 0x00644BFE
    }
    Push(c, 0x5u);  // 00644BE6 push 0x05
    Push(c, 0x2u);  // 00644BE8 push 0x02
    c.ecx = c.esp + 0x28u;  // 00644BEA lea ecx, [esp+0x28]
    CallAt(c, 0x0045CDE0, 0x00644BF3);  // 00644BEE call 0x0045CDE0
    c.ecx = R32(c.esp + 0x20u);  // 00644BF3 mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x20u);  // 00644BF7 mov eax, [esp+0x20]
    c.ecx = c.ecx + 0xCu;  // 00644BFB add ecx, 0x0C
loc_00644BFE:
    c.edx = R32(c.esp + 0x38u);  // 00644BFE mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x81267Cu));  // 00644C02 movss xmm0, dword ptr [0x0081267C]
    W32(c.ecx, c.edx);  // 00644C0A mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00644C0C mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.edx);  // 00644C10 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 00644C13 mov edx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00644C17 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x812678u));  // 00644C1D movss xmm0, dword ptr [0x00812678]
    W32(c.ecx + 0x8u, c.edx);  // 00644C25 mov [ecx+0x08], edx
    ua = R32(c.esp + 0x28u); ub = 0x2u;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00644C2D movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x812674u));  // 00644C33 movss xmm0, dword ptr [0x00812674]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00644C3B movss [esp+0x40], xmm0
    if (ua > ub) {  // 00644C41 jbe 0x00644C48
        c.ecx = c.eax + 0x18u;  // 00644C43 lea ecx, [eax+0x18]
        goto loc_00644C5F;  // 00644C46 jmp 0x00644C5F
    }
    Push(c, 0x6u);  // 00644C48 push 0x06
    Push(c, c.esi);  // 00644C4A push esi
    c.ecx = c.esp + 0x28u;  // 00644C4B lea ecx, [esp+0x28]
    CallAt(c, 0x0045CDE0, 0x00644C54);  // 00644C4F call 0x0045CDE0
    c.ecx = R32(c.esp + 0x20u);  // 00644C54 mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x20u);  // 00644C58 mov eax, [esp+0x20]
    c.ecx = c.ecx + 0x18u;  // 00644C5C add ecx, 0x18
loc_00644C5F:
    c.edx = R32(c.esp + 0x38u);  // 00644C5F mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x812670u));  // 00644C63 movss xmm0, dword ptr [0x00812670]
    W32(c.ecx, c.edx);  // 00644C6B mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00644C6D mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.edx);  // 00644C71 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 00644C74 mov edx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00644C78 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81266Cu));  // 00644C7E movss xmm0, dword ptr [0x0081266C]
    W32(c.ecx + 0x8u, c.edx);  // 00644C86 mov [ecx+0x08], edx
    ua = R32(c.esp + 0x28u); ub = c.esi;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00644C8D movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F6188u));  // 00644C93 movss xmm0, dword ptr [0x007F6188]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00644C9B movss [esp+0x40], xmm0
    if (ua > ub) {  // 00644CA1 jbe 0x00644CA8
        c.ecx = c.eax + 0x24u;  // 00644CA3 lea ecx, [eax+0x24]
        goto loc_00644CC0;  // 00644CA6 jmp 0x00644CC0
    }
    Push(c, 0x7u);  // 00644CA8 push 0x07
    Push(c, 0x4u);  // 00644CAA push 0x04
    c.ecx = c.esp + 0x28u;  // 00644CAC lea ecx, [esp+0x28]
    CallAt(c, 0x0045CDE0, 0x00644CB5);  // 00644CB0 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x20u);  // 00644CB5 mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x20u);  // 00644CB9 mov eax, [esp+0x20]
    c.ecx = c.ecx + 0x24u;  // 00644CBD add ecx, 0x24
loc_00644CC0:
    c.edx = R32(c.esp + 0x38u);  // 00644CC0 mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x812668u));  // 00644CC4 movss xmm0, dword ptr [0x00812668]
    W32(c.ecx, c.edx);  // 00644CCC mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00644CCE mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.edx);  // 00644CD2 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 00644CD5 mov edx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00644CD9 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x812664u));  // 00644CDF movss xmm0, dword ptr [0x00812664]
    W32(c.ecx + 0x8u, c.edx);  // 00644CE7 mov [ecx+0x08], edx
    ua = R32(c.esp + 0x28u); ub = 0x4u;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00644CEF movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x812674u));  // 00644CF5 movss xmm0, dword ptr [0x00812674]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00644CFD movss [esp+0x40], xmm0
    if (ua > ub) {  // 00644D03 jbe 0x00644D0A
        c.ecx = c.eax + 0x30u;  // 00644D05 lea ecx, [eax+0x30]
        goto loc_00644D22;  // 00644D08 jmp 0x00644D22
    }
    Push(c, 0x8u);  // 00644D0A push 0x08
    Push(c, 0x5u);  // 00644D0C push 0x05
    c.ecx = c.esp + 0x28u;  // 00644D0E lea ecx, [esp+0x28]
    CallAt(c, 0x0045CDE0, 0x00644D17);  // 00644D12 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x20u);  // 00644D17 mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x20u);  // 00644D1B mov eax, [esp+0x20]
    c.ecx = c.ecx + 0x30u;  // 00644D1F add ecx, 0x30
loc_00644D22:
    c.edx = R32(c.esp + 0x38u);  // 00644D22 mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x812660u));  // 00644D26 movss xmm0, dword ptr [0x00812660]
    W32(c.ecx, c.edx);  // 00644D2E mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00644D30 mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.edx);  // 00644D34 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 00644D37 mov edx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00644D3B movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81265Cu));  // 00644D41 movss xmm0, dword ptr [0x0081265C]
    W32(c.ecx + 0x8u, c.edx);  // 00644D49 mov [ecx+0x08], edx
    ua = R32(c.esp + 0x28u); ub = 0x5u;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00644D51 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F66DCu));  // 00644D57 movss xmm0, dword ptr [0x007F66DC]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00644D5F movss [esp+0x40], xmm0
    if (ua <= ub) {  // 00644D65 jnbe 0x00644D78
        Push(c, 0x9u);  // 00644D67 push 0x09
        Push(c, 0x6u);  // 00644D69 push 0x06
        c.ecx = c.esp + 0x28u;  // 00644D6B lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x00644D74);  // 00644D6F call 0x0045CDE0
        c.eax = R32(c.esp + 0x20u);  // 00644D74 mov eax, [esp+0x20]
    }
    c.ecx = R32(c.esp + 0x38u);  // 00644D78 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00644D7C mov edx, [esp+0x3C]
    LoadSS(c, 0, R32(0x812658u));  // 00644D80 movss xmm0, dword ptr [0x00812658]
    c.eax = c.eax + 0x3Cu;  // 00644D88 add eax, 0x3C
    W32(c.eax, c.ecx);  // 00644D8B mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 00644D8D mov ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00644D91 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x812654u));  // 00644D97 movss xmm0, dword ptr [0x00812654]
    W32(c.eax + 0x4u, c.edx);  // 00644D9F mov [eax+0x04], edx
    Push(c, 0x4u);  // 00644DA2 push 0x04
    W32(c.eax + 0x8u, c.ecx);  // 00644DA4 mov [eax+0x08], ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00644DA7 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x812650u));  // 00644DAD movss xmm0, dword ptr [0x00812650]
    Push(c, c.edi);  // 00644DB5 push edi
    c.ecx = c.esp + 0x34u;  // 00644DB6 lea ecx, [esp+0x34]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00644DBA movss [esp+0x48], xmm0
    CallAt(c, 0x0045CDE0, 0x00644DC5);  // 00644DC0 call 0x0045CDE0
    c.eax = R32(c.esp + 0x2Cu);  // 00644DC5 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x38u);  // 00644DC9 mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x81264Cu));  // 00644DCD movss xmm0, dword ptr [0x0081264C]
    c.edx = c.eax;  // 00644DD5 mov edx, eax
    W32(c.edx, c.ecx);  // 00644DD7 mov [edx], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00644DD9 mov ecx, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 00644DDD mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x40u);  // 00644DE0 mov ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00644DE4 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x812648u));  // 00644DEA movss xmm0, dword ptr [0x00812648]
    W32(c.edx + 0x8u, c.ecx);  // 00644DF2 mov [edx+0x08], ecx
    ua = R32(c.esp + 0x34u); ub = c.edi;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00644DF9 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x812644u));  // 00644DFF movss xmm0, dword ptr [0x00812644]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00644E07 movss [esp+0x40], xmm0
    if (ua <= ub) {  // 00644E0D jnbe 0x00644E20
        Push(c, 0x5u);  // 00644E0F push 0x05
        Push(c, 0x2u);  // 00644E11 push 0x02
        c.ecx = c.esp + 0x34u;  // 00644E13 lea ecx, [esp+0x34]
        CallAt(c, 0x0045CDE0, 0x00644E1C);  // 00644E17 call 0x0045CDE0
        c.eax = R32(c.esp + 0x2Cu);  // 00644E1C mov eax, [esp+0x2C]
    }
    c.edx = R32(c.esp + 0x38u);  // 00644E20 mov edx, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00644E24 mov ecx, [esp+0x3C]
    c.eax = c.eax + 0xCu;  // 00644E28 add eax, 0x0C
    W32(c.eax, c.edx);  // 00644E2B mov [eax], edx
    c.edx = R32(c.esp + 0x40u);  // 00644E2D mov edx, [esp+0x40]
    W32(c.eax + 0x4u, c.ecx);  // 00644E31 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 00644E34 mov [eax+0x08], edx
    c.eax = R32(0x921F04u);  // 00644E37 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00644E3E jz 0x00644E45
        c.ecx = c.eax + 0x4u;  // 00644E40 lea ecx, [eax+0x04]
        goto loc_00644E47;  // 00644E43 jmp 0x00644E47
    }
    c.ecx = 0u;  // 00644E45 xor ecx, ecx
loc_00644E47:
    c.eax = c.esp + 0x10u;  // 00644E47 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00644E4B push eax
    c.edx = c.esp + 0x54u;  // 00644E4C lea edx, [esp+0x54]
    Push(c, c.edx);  // 00644E50 push edx
    c.eax = c.esp + 0x28u;  // 00644E51 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00644E55 push eax
    Push(c, c.ecx);  // 00644E56 push ecx
    c.ecx = R32(c.ecx);  // 00644E57 mov ecx, [ecx]
    c.eax = c.esp;  // 00644E59 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00644E5B mov [esp+0x28], esp
    Push(c, 0x642F10u);  // 00644E5F push 0x642F10
    Push(c, c.ebx);  // 00644E64 push ebx
    Push(c, c.ebx);  // 00644E65 push ebx
    Push(c, c.ebx);  // 00644E66 push ebx
    c.ebp = 0x60B1C519u;  // 00644E67 mov ebp, 0x60B1C519
    Push(c, c.ebx);  // 00644E6C push ebx
    W32(c.esp + 0x34u, c.ebp);  // 00644E6D mov [esp+0x34], ebp
    W32(c.eax, c.ecx);  // 00644E71 mov [eax], ecx
    CallAt(c, 0x00660BC0, 0x00644E78);  // 00644E73 call 0x00660BC0
    c.eax = R32(0x921F04u);  // 00644E78 mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 00644E7D add esp, 0x24
    if (c.eax != c.ebx) {  // 00644E82 jz 0x00644E89
        c.ecx = c.eax + 0x4u;  // 00644E84 lea ecx, [eax+0x04]
        goto loc_00644E8B;  // 00644E87 jmp 0x00644E8B
    }
    c.ecx = 0u;  // 00644E89 xor ecx, ecx
loc_00644E8B:
    c.edx = c.esp + 0x10u;  // 00644E8B lea edx, [esp+0x10]
    Push(c, c.edx);  // 00644E8F push edx
    c.eax = c.esp + 0x54u;  // 00644E90 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00644E94 push eax
    c.edx = c.esp + 0x34u;  // 00644E95 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00644E99 push edx
    Push(c, c.ecx);  // 00644E9A push ecx
    c.ecx = R32(c.ecx);  // 00644E9B mov ecx, [ecx]
    c.eax = c.esp;  // 00644E9D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00644E9F mov [esp+0x28], esp
    Push(c, 0x642F10u);  // 00644EA3 push 0x642F10
    Push(c, c.ebx);  // 00644EA8 push ebx
    Push(c, c.ebx);  // 00644EA9 push ebx
    Push(c, c.ebx);  // 00644EAA push ebx
    Push(c, c.ebx);  // 00644EAB push ebx
    W32(c.esp + 0x34u, c.ebp);  // 00644EAC mov [esp+0x34], ebp
    W32(c.eax, c.ecx);  // 00644EB0 mov [eax], ecx
    CallAt(c, 0x00660BC0, 0x00644EB7);  // 00644EB2 call 0x00660BC0
    c.eax = R32(0x921F04u);  // 00644EB7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 00644EBC add esp, 0x24
    if (c.eax != c.ebx) {  // 00644EC1 jz 0x00644EC8
        c.edi = c.eax + 0x4u;  // 00644EC3 lea edi, [eax+0x04]
        goto loc_00644ECA;  // 00644EC6 jmp 0x00644ECA
    }
    c.edi = 0u;  // 00644EC8 xor edi, edi
loc_00644ECA:
    Push(c, 0x81254Cu);  // 00644ECA push 0x81254C
    c.ecx = c.esp + 0x1Cu;  // 00644ECF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00644ED8);  // 00644ED3 call 0x0011EB50
    c.esi = c.eax;  // 00644ED8 mov esi, eax
    Push(c, 0x812634u);  // 00644EDA push 0x812634
    c.ecx = c.esp + 0x18u;  // 00644EDF lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 00644EE3 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011EB50, 0x00644EED);  // 00644EE8 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00644EED lea edx, [esp+0x10]
    Push(c, c.edx);  // 00644EF1 push edx
    Push(c, c.esi);  // 00644EF2 push esi
    Push(c, c.eax);  // 00644EF3 push eax
    Push(c, c.ecx);  // 00644EF4 push ecx
    c.ecx = R32(c.edi);  // 00644EF5 mov ecx, [edi]
    c.eax = c.esp;  // 00644EF7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00644EF9 mov [esp+0x2C], esp
    Push(c, 0x643BB0u);  // 00644EFD push 0x643BB0
    Push(c, c.ebx);  // 00644F02 push ebx
    Push(c, c.ebx);  // 00644F03 push ebx
    Push(c, c.ebx);  // 00644F04 push ebx
    Push(c, c.ebx);  // 00644F05 push ebx
    W8(c.esp + 0x94u, uint8_t(0x4u));  // 00644F06 mov byte ptr [esp+0x94], 0x04
    W32(c.esp + 0x34u, c.ebp);  // 00644F0E mov [esp+0x34], ebp
    W32(c.eax, c.ecx);  // 00644F12 mov [eax], ecx
    CallAt(c, 0x00660090, 0x00644F19);  // 00644F14 call 0x00660090
    c.esp = c.esp + 0x24u;  // 00644F19 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00644F1C lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 00644F20 mov byte ptr [esp+0x70], 0x03
    CallAt(c, 0x0011D640, 0x00644F2A);  // 00644F25 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00644F2A lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 00644F2E mov byte ptr [esp+0x70], 0x02
    CallAt(c, 0x0011D640, 0x00644F38);  // 00644F33 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00644F38 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00644F3F jz 0x00644F46
        c.edi = c.eax + 0x4u;  // 00644F41 lea edi, [eax+0x04]
        goto loc_00644F48;  // 00644F44 jmp 0x00644F48
    }
    c.edi = 0u;  // 00644F46 xor edi, edi
loc_00644F48:
    Push(c, 0x81252Cu);  // 00644F48 push 0x81252C
    c.ecx = c.esp + 0x14u;  // 00644F4D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00644F56);  // 00644F51 call 0x0011EB50
    c.esi = c.eax;  // 00644F56 mov esi, eax
    Push(c, 0x812624u);  // 00644F58 push 0x812624
    c.ecx = c.esp + 0x18u;  // 00644F5D lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 00644F61 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011EB50, 0x00644F6B);  // 00644F66 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00644F6B lea edx, [esp+0x18]
    Push(c, c.edx);  // 00644F6F push edx
    Push(c, c.esi);  // 00644F70 push esi
    Push(c, c.eax);  // 00644F71 push eax
    Push(c, c.ecx);  // 00644F72 push ecx
    c.ecx = R32(c.edi);  // 00644F73 mov ecx, [edi]
    c.eax = c.esp;  // 00644F75 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00644F77 mov [esp+0x2C], esp
    Push(c, 0x643BB0u);  // 00644F7B push 0x643BB0
    Push(c, c.ebx);  // 00644F80 push ebx
    Push(c, c.ebx);  // 00644F81 push ebx
    Push(c, c.ebx);  // 00644F82 push ebx
    Push(c, c.ebx);  // 00644F83 push ebx
    W8(c.esp + 0x94u, uint8_t(0x6u));  // 00644F84 mov byte ptr [esp+0x94], 0x06
    W32(c.esp + 0x3Cu, c.ebp);  // 00644F8C mov [esp+0x3C], ebp
    W32(c.eax, c.ecx);  // 00644F90 mov [eax], ecx
    CallAt(c, 0x00660090, 0x00644F97);  // 00644F92 call 0x00660090
    c.esp = c.esp + 0x24u;  // 00644F97 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00644F9A lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 00644F9E mov byte ptr [esp+0x70], 0x05
    CallAt(c, 0x0011D640, 0x00644FA8);  // 00644FA3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00644FA8 lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 00644FAC mov byte ptr [esp+0x70], 0x02
    CallAt(c, 0x0011D640, 0x00644FB6);  // 00644FB1 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00644FB6 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00644FBD jz 0x00644FC4
        c.edi = c.eax + 0x4u;  // 00644FBF lea edi, [eax+0x04]
        goto loc_00644FC6;  // 00644FC2 jmp 0x00644FC6
    }
    c.edi = 0u;  // 00644FC4 xor edi, edi
loc_00644FC6:
    Push(c, 0x81260Cu);  // 00644FC6 push 0x81260C
    c.ecx = c.esp + 0x14u;  // 00644FCB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00644FD4);  // 00644FCF call 0x0011EB50
    c.esi = c.eax;  // 00644FD4 mov esi, eax
    Push(c, 0x8125F4u);  // 00644FD6 push 0x8125F4
    c.ecx = c.esp + 0x18u;  // 00644FDB lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x7u));  // 00644FDF mov byte ptr [esp+0x74], 0x07
    CallAt(c, 0x0011EB50, 0x00644FE9);  // 00644FE4 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00644FE9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00644FED push edx
    Push(c, c.esi);  // 00644FEE push esi
    Push(c, c.eax);  // 00644FEF push eax
    Push(c, c.ecx);  // 00644FF0 push ecx
    c.ecx = R32(c.edi);  // 00644FF1 mov ecx, [edi]
    c.eax = c.esp;  // 00644FF3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00644FF5 mov [esp+0x2C], esp
    Push(c, 0x643BB0u);  // 00644FF9 push 0x643BB0
    Push(c, c.ebx);  // 00644FFE push ebx
    Push(c, c.ebx);  // 00644FFF push ebx
    Push(c, c.ebx);  // 00645000 push ebx
    Push(c, c.ebx);  // 00645001 push ebx
    W8(c.esp + 0x94u, uint8_t(0x8u));  // 00645002 mov byte ptr [esp+0x94], 0x08
    W32(c.esp + 0x3Cu, c.ebp);  // 0064500A mov [esp+0x3C], ebp
    W32(c.eax, c.ecx);  // 0064500E mov [eax], ecx
    CallAt(c, 0x00660090, 0x00645015);  // 00645010 call 0x00660090
    c.esp = c.esp + 0x24u;  // 00645015 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00645018 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 0064501C mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x00645026);  // 00645021 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00645026 lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 0064502A mov byte ptr [esp+0x70], 0x02
    CallAt(c, 0x0011D640, 0x00645034);  // 0064502F call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 00645034 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 0064503A mov byte ptr [esp+0x70], 0x01
    if (ua != ub) {  // 0064503F jz 0x0064504A
        Push(c, c.eax);  // 00645041 push eax
        CallAt(c, 0x002F5E10, 0x00645047);  // 00645042 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00645047 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 0064504A mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00645050 mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua != ub) {  // 00645058 jz 0x00645063
        Push(c, c.eax);  // 0064505A push eax
        CallAt(c, 0x002F5E10, 0x00645060);  // 0064505B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00645060 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 00645063 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 00645067 pop edi
    c.esi = Pop(c);  // 00645068 pop esi
    c.ebp = Pop(c);  // 00645069 pop ebp
    W32(c.fs_base, c.ecx);  // 0064506A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00645071 pop ebx
    c.esp = c.esp + 0x64u;  // 00645072 add esp, 0x64
    return Ret(c);  // 00645075 ret
}

// BroLvl_piano_lupo_Event6StartTail (006453F6): a piece of BroLvl_piano_lupo_Event6Start (+0x376); calls ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrHandle_GetString2B48, ScriptString_Release; the script interface's 0x922928, 0x922B20, 0x922268, 0x922284, 0x922290, 0x9221C4, 0x922540, 0x922214, 0x92216C; a loop
void BroLvl_piano_lupo_Event6StartTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    goto loc_006453F6;
loc_006453C8:
    Push(c, 0xCu);  // 006453C8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006453D0);  // 006453CA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006453D0 add esp, 0x04
    if (c.eax == 0) goto loc_006459FF;  // 006453D5 jz 0x006459FF
    W32(c.eax, 0x7F5BA0u);  // 006453DB mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x6436D0u);  // 006453E1 mov dword ptr [eax+0x04], 0x6436D0
    W32(c.eax + 0x8u, c.ebp);  // 006453E8 mov [eax+0x08], ebp
    goto loc_00645A01;  // 006453EB jmp 0x00645A01
loc_006453F0:
    c.ebx = R32(c.esp + 0x14u);  // 006453F0 mov ebx, [esp+0x14]
    goto loc_00645400;  // 006453F4 jmp 0x00645400
loc_006453F6:
    c.esp = c.esp;  // 006453F6 lea esp, [esp]
    c.ecx = c.ecx;  // 006453FD lea ecx, [ecx]
loc_00645400:
    c.ebp = R32(c.esp + 0xF4u);  // 00645400 mov ebp, [esp+0xF4]
    Push(c, c.ebp);  // 00645407 push ebp
    CallAt(c, 0x0011DB20, 0x0064540D);  // 00645408 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0064540D add esp, 0x04
    if (c.eax == 0) {  // 00645412 jnz 0x00645419
        c.eax = 0x922E94u;  // 00645414 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00645419 push 0x1CD93
    c.ecx = c.eax;  // 0064541E mov ecx, eax
    CallAt(c, 0x00602A40, 0x00645425);  // 00645420 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 00645425 mov esi, [eax+0x08]
    Push(c, c.ebp);  // 00645428 push ebp
    CallAt(c, 0x0011DB20, 0x0064542E);  // 00645429 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0064542E add esp, 0x04
    if (c.eax == 0) {  // 00645433 jnz 0x0064543A
        c.eax = 0x922E94u;  // 00645435 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0064543A push 0x1CD93
    c.ecx = c.eax;  // 0064543F mov ecx, eax
    CallAt(c, 0x00602A40, 0x00645446);  // 00645441 call 0x00602A40
    c.edi = c.eax;  // 00645446 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 00645448 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 0064544B dec esi
    if (c.esi < c.eax) {  // 0064544E jnb 0x0064545A
        c.edx = R32(c.edi);  // 00645450 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 00645452 lea ecx, [esi+esi*2]
        c.esi = c.edx + c.ecx * 4;  // 00645455 lea esi, [edx+ecx*4]
        goto loc_00645471;  // 00645458 jmp 0x00645471
    }
    c.eax = c.esi + 0x4u;  // 0064545A lea eax, [esi+0x04]
    Push(c, c.eax);  // 0064545D push eax
    c.ecx = c.esi + 0x1u;  // 0064545E lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 00645461 push ecx
    c.ecx = c.edi;  // 00645462 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x00645469);  // 00645464 call 0x0045CDE0
    c.eax = R32(c.edi);  // 00645469 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 0064546B lea edx, [esi+esi*2]
    c.esi = c.eax + c.edx * 4;  // 0064546E lea esi, [eax+edx*4]
loc_00645471:
    c.ecx = c.esp + 0xB4u;  // 00645471 lea ecx, [esp+0xB4]
    Push(c, c.ebx);  // 00645478 push ebx
    Push(c, c.ecx);  // 00645479 push ecx
    CallAt(c, R32(0x922B20u), 0x00645480);  // 0064547A call [0x00922B20]
    c.edx = R32(c.eax);  // 00645480 mov edx, [eax]
    W32(c.esp + 0x94u, c.edx);  // 00645482 mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x4u);  // 00645489 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.ecx);  // 0064548C mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x8u);  // 00645493 mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 00645496 lea eax, [esp+0x94]
    Push(c, c.esi);  // 0064549D push esi
    Push(c, c.eax);  // 0064549E push eax
    W32(c.esp + 0xA4u, c.edx);  // 0064549F mov [esp+0xA4], edx
    CallAt(c, R32(0x922268u), 0x006454AC);  // 006454A6 call [0x00922268]
    FstpF(c, c.esp + 0x48u);  // 006454AC fstp [esp+0x48]
    Push(c, c.ebp);  // 006454B0 push ebp
    CallAt(c, 0x0011DB20, 0x006454B6);  // 006454B1 call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 006454B6 add esp, 0x14
    if (c.eax == 0) {  // 006454BB jnz 0x006454C2
        c.eax = 0x922E94u;  // 006454BD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006454C2 push 0x1CD93
    c.ecx = c.eax;  // 006454C7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006454CE);  // 006454C9 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 006454CE mov esi, [eax+0x08]
    Push(c, c.ebp);  // 006454D1 push ebp
    CallAt(c, 0x0011DB20, 0x006454D7);  // 006454D2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006454D7 add esp, 0x04
    if (c.eax == 0) {  // 006454DC jnz 0x006454E3
        c.eax = 0x922E94u;  // 006454DE mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006454E3 push 0x1CD93
    c.ecx = c.eax;  // 006454E8 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006454EF);  // 006454EA call 0x00602A40
    c.edi = c.eax;  // 006454EF mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 006454F1 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 006454F4 dec esi
    if (c.esi < c.eax) {  // 006454F7 jnb 0x00645503
        c.edx = R32(c.edi);  // 006454F9 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 006454FB lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 006454FE lea eax, [edx+ecx*4]
        goto loc_0064551A;  // 00645501 jmp 0x0064551A
    }
    c.eax = c.esi + 0x4u;  // 00645503 lea eax, [esi+0x04]
    Push(c, c.eax);  // 00645506 push eax
    c.ecx = c.esi + 0x1u;  // 00645507 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 0064550A push ecx
    c.ecx = c.edi;  // 0064550B mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x00645512);  // 0064550D call 0x0045CDE0
    c.eax = R32(c.edi);  // 00645512 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 00645514 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 00645517 lea eax, [eax+edx*4]
loc_0064551A:
    c.ecx = R32(c.eax);  // 0064551A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0064551C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064551F mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00645522 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00645526 mov ecx, [esp+0x38]
    W32(c.esp + 0x10u, c.ecx);  // 0064552A mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0064552E movss xmm0, dword ptr [esp+0x10]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x2Cu, c.edx);  // 0064553B mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 0064553F mov [esp+0x30], eax
    if (fa > fb) {  // 00645543 jbe 0x0064554C
        c.eax = 0x1u;  // 00645545 mov eax, 0x01
        goto loc_0064554E;  // 0064554A jmp 0x0064554E
    }
    c.eax = 0u;  // 0064554C xor eax, eax
loc_0064554E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0064554E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00645559 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00645834;  // 0064555D jnp 0x00645834
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00645563 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 00645569 mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 00645571 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00645577 cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0064557D cvtsi2ss xmm0, eax
    if (ua == ub) {  // 00645581 jnz 0x0064558B
        LoadSS(c, 0, R32(0x922EACu));  // 00645583 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = c.esp + 0xCCu;  // 0064558B lea edx, [esp+0xCC]
    Push(c, c.ebx);  // 00645592 push ebx
    Push(c, c.edx);  // 00645593 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00645594 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922B20u), 0x006455A0);  // 0064559A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006455A0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006455A2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006455A5 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 006455A8 mov [esp+0x64], ecx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 006455AC movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 006455B2 subss xmm2, [esp+0x30]
    W32(c.esp + 0x68u, c.edx);  // 006455B8 mov [esp+0x68], edx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 006455BC movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 006455C2 subss xmm1, [esp+0x34]
    W32(c.esp + 0x6Cu, c.eax);  // 006455C8 mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 006455CC movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 006455D2 subss xmm0, [esp+0x38]
    c.ecx = c.esp + 0x88u;  // 006455D8 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 006455DF push ecx
    c.edx = c.esp + 0x58u;  // 006455E0 lea edx, [esp+0x58]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 006455E4 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006455ED movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006455F5 push edx
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 006455F6 movss [esp+0x90], xmm2
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 006455FF movss [esp+0x94], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00645608 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064560E movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00645614 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922284u), 0x00645620);  // 0064561A call [0x00922284]
    c.eax = R32(c.esp + 0x5Cu);  // 00645620 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 00645624 mov ecx, [esp+0x60]
    LoadSS(c, 0, R32(0x922EB8u));  // 00645628 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x64u);  // 00645630 mov edx, [esp+0x64]
    W32(c.esp + 0x28u, c.eax);  // 00645634 mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 00645638 lea eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.ecx);  // 0064563C mov [esp+0x2C], ecx
    Push(c, c.eax);  // 00645640 push eax
    c.ecx = c.esp + 0x54u;  // 00645641 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00645645 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00645646 mov [esp+0x38], edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0064564A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00645650 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00645656 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x00645662);  // 0064565C call [0x00922290]
    c.edx = R32(c.esp + 0x58u);  // 00645662 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 00645666 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 0064566A mov ecx, [esp+0x60]
    W32(c.esp + 0x30u, c.edx);  // 0064566E mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00645672 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 00645676 add esp, 0x18
    W32(c.esp + 0x1Cu, c.eax);  // 00645679 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 0064567D mov [esp+0x20], ecx
    c.ebx = 0u;  // 00645681 xor ebx, ebx
    W32(c.esp + 0x10u, c.edx);  // 00645683 mov [esp+0x10], edx
    goto loc_00645690;  // 00645687 jmp 0x00645690
loc_00645690:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00645690 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00645696 cvtsi2ss xmm0, ebx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0064569D jbe 0x006456A6
        c.eax = 0x1u;  // 0064569F mov eax, 0x01
        goto loc_006456A8;  // 006456A4 jmp 0x006456A8
    }
    c.eax = 0u;  // 006456A6 xor eax, eax
loc_006456A8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006456A8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006456B3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00645830;  // 006456B7 jnp 0x00645830
    Push(c, c.ebp);  // 006456BD push ebp
    CallAt(c, 0x0011DB20, 0x006456C3);  // 006456BE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006456C3 add esp, 0x04
    if (c.eax == 0) {  // 006456C8 jnz 0x006456CF
        c.eax = 0x922E94u;  // 006456CA mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006456CF push 0x1CD93
    c.ecx = c.eax;  // 006456D4 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006456DB);  // 006456D6 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 006456DB mov esi, [eax+0x08]
    Push(c, c.ebp);  // 006456DE push ebp
    CallAt(c, 0x0011DB20, 0x006456E4);  // 006456DF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006456E4 add esp, 0x04
    if (c.eax == 0) {  // 006456E9 jnz 0x006456F0
        c.eax = 0x922E94u;  // 006456EB mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006456F0 push 0x1CD93
    c.ecx = c.eax;  // 006456F5 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006456FC);  // 006456F7 call 0x00602A40
    c.edi = c.eax;  // 006456FC mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 006456FE mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 00645701 dec esi
    if (c.esi < c.eax) {  // 00645704 jnb 0x00645710
        c.ecx = R32(c.edi);  // 00645706 mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 00645708 lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 0064570B lea eax, [ecx+eax*4]
        goto loc_00645727;  // 0064570E jmp 0x00645727
    }
    c.edx = c.esi + 0x4u;  // 00645710 lea edx, [esi+0x04]
    Push(c, c.edx);  // 00645713 push edx
    c.eax = c.esi + 0x1u;  // 00645714 lea eax, [esi+0x01]
    Push(c, c.eax);  // 00645717 push eax
    c.ecx = c.edi;  // 00645718 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x0064571F);  // 0064571A call 0x0045CDE0
    c.edx = R32(c.edi);  // 0064571F mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 00645721 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 00645724 lea eax, [edx+ecx*4]
loc_00645727:
    c.ecx = R32(c.eax);  // 00645727 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00645729 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064572C mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 0064572F movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 00645737 push ecx
    W32(c.esp + 0x34u, c.eax);  // 00645738 mov [esp+0x34], eax
    c.eax = c.esp;  // 0064573C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0064573E movss [eax], xmm0
    c.eax = R32(c.esp + 0x20u);  // 00645742 mov eax, [esp+0x20]
    W32(c.esp + 0x2Cu, c.ecx);  // 00645746 mov [esp+0x2C], ecx
    W32(c.esp + 0xB4u, c.esp);  // 0064574A mov [esp+0xB4], esp
    W32(c.esp + 0x30u, c.edx);  // 00645751 mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00645755 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 00645759 sub esp, 0x0C
    c.ecx = c.esp;  // 0064575C mov ecx, esp
    W32(c.ecx, c.edx);  // 0064575E mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 00645760 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 00645764 mov [ecx+0x04], eax
    c.eax = c.esp + 0xD0u;  // 00645767 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 0064576E push eax
    W32(c.ecx + 0x8u, c.edx);  // 0064576F mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x00645777);  // 00645772 call 0x00182090
    LoadSS(c, 0, R32(c.eax));  // 00645777 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0064577B addss xmm0, [esp+0x3C]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00645781 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00645787 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 0064578C addss xmm0, [esp+0x40]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00645792 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0064579B movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 006457A0 addss xmm0, [esp+0x44]
    Push(c, c.ebp);  // 006457A6 push ebp
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 006457A7 movss [esp+0x88], xmm0
    CallAt(c, 0x0011DB20, 0x006457B5);  // 006457B0 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 006457B5 add esp, 0x18
    if (c.eax == 0) {  // 006457BA jnz 0x006457C1
        c.eax = 0x922E94u;  // 006457BC mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006457C1 push 0x1CD93
    c.ecx = c.eax;  // 006457C6 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006457CD);  // 006457C8 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 006457CD mov esi, [eax+0x08]
    Push(c, c.ebp);  // 006457D0 push ebp
    CallAt(c, 0x0011DB20, 0x006457D6);  // 006457D1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006457D6 add esp, 0x04
    if (c.eax == 0) {  // 006457DB jnz 0x006457E2
        c.eax = 0x922E94u;  // 006457DD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006457E2 push 0x1CD93
    c.ecx = c.eax;  // 006457E7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006457EE);  // 006457E9 call 0x00602A40
    c.edi = c.eax;  // 006457EE mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 006457F3 jnb 0x006457FF
        c.edx = R32(c.edi);  // 006457F5 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 006457F7 lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 006457FA lea eax, [edx+ecx*4]
        goto loc_00645816;  // 006457FD jmp 0x00645816
    }
    c.eax = c.esi + 0x4u;  // 006457FF lea eax, [esi+0x04]
    Push(c, c.eax);  // 00645802 push eax
    c.ecx = c.esi + 0x1u;  // 00645803 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 00645806 push ecx
    c.ecx = c.edi;  // 00645807 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x0064580E);  // 00645809 call 0x0045CDE0
    c.eax = R32(c.edi);  // 0064580E mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 00645810 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 00645813 lea eax, [eax+edx*4]
loc_00645816:
    c.ecx = R32(c.esp + 0x68u);  // 00645816 mov ecx, [esp+0x68]
    c.edx = R32(c.esp + 0x6Cu);  // 0064581A mov edx, [esp+0x6C]
    W32(c.eax, c.ecx);  // 0064581E mov [eax], ecx
    c.ecx = R32(c.esp + 0x70u);  // 00645820 mov ecx, [esp+0x70]
    W32(c.eax + 0x4u, c.edx);  // 00645824 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00645827 mov [eax+0x08], ecx
    c.ebx = c.ebx + 1u;  // 0064582A inc ebx
    goto loc_00645690;  // 0064582B jmp 0x00645690
loc_00645830:
    c.ebx = R32(c.esp + 0x14u);  // 00645830 mov ebx, [esp+0x14]
loc_00645834:
    c.edx = c.esp + 0xD8u;  // 00645834 lea edx, [esp+0xD8]
    Push(c, c.ebx);  // 0064583B push ebx
    Push(c, c.edx);  // 0064583C push edx
    CallAt(c, R32(0x922B20u), 0x00645843);  // 0064583D call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 00645843 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 00645846 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 00645849 mov ebx, [eax]
    Push(c, c.ebp);  // 0064584B push ebp
    W32(c.esp + 0x84u, c.ecx);  // 0064584C mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 00645853 mov [esp+0x88], edx
    CallAt(c, 0x0011DB20, 0x0064585F);  // 0064585A call 0x0011DB20
    c.esi = c.eax;  // 0064585F mov esi, eax
    c.edi = 0u;  // 00645861 xor edi, edi
    c.esp = c.esp + 0xCu;  // 00645863 add esp, 0x0C
    if (c.esi == c.edi) {  // 00645868 jnz 0x0064586F
        c.esi = 0x922E94u;  // 0064586A mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0064586F push 0x1CD93
    c.ecx = c.esi;  // 00645874 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064587B);  // 00645876 call 0x0011DB70
    if (c.eax == c.edi) {  // 0064587D jnz 0x006458C0
        W32(c.esp + 0xA4u, c.edi);  // 0064587F mov [esp+0xA4], edi
        W32(c.esp + 0xA8u, c.edi);  // 00645886 mov [esp+0xA8], edi
        W32(c.esp + 0xACu, c.edi);  // 0064588D mov [esp+0xAC], edi
        c.eax = c.esp + 0xA4u;  // 00645894 lea eax, [esp+0xA4]
        Push(c, c.eax);  // 0064589B push eax
        Push(c, 0x1CD93u);  // 0064589C push 0x1CD93
        c.ecx = c.esi;  // 006458A1 mov ecx, esi
        W32(c.esp + 0xF4u, 0x1u);  // 006458A3 mov dword ptr [esp+0xF4], 0x01
        CallAt(c, 0x006029C0, 0x006458B3);  // 006458AE call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 006458B3 mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.edi = c.edi;  // 006458BE mov edi, edi
    }
    c.eax = R32(c.eax);  // 006458C0 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 006458C2 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 006458C5 push ebp
    CallAt(c, 0x0011DB20, 0x006458CB);  // 006458C6 call 0x0011DB20
    c.esi = c.eax;  // 006458CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006458CD add esp, 0x04
    if (c.esi == 0) {  // 006458D2 jnz 0x006458D9
        c.esi = 0x922E94u;  // 006458D4 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006458D9 push 0x1CD93
    c.ecx = c.esi;  // 006458DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006458E5);  // 006458E0 call 0x0011DB70
    c.ecx = 0u;  // 006458E5 xor ecx, ecx
    if (c.eax == c.ecx) {  // 006458E9 jnz 0x00645930
        W32(c.esp + 0x98u, c.ecx);  // 006458EB mov [esp+0x98], ecx
        W32(c.esp + 0x9Cu, c.ecx);  // 006458F2 mov [esp+0x9C], ecx
        W32(c.esp + 0xA0u, c.ecx);  // 006458F9 mov [esp+0xA0], ecx
        c.ecx = c.esp + 0x98u;  // 00645900 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 00645907 push ecx
        Push(c, 0x1CD93u);  // 00645908 push 0x1CD93
        c.ecx = c.esi;  // 0064590D mov ecx, esi
        W32(c.esp + 0xF4u, 0x2u);  // 0064590F mov dword ptr [esp+0xF4], 0x02
        CallAt(c, 0x006029C0, 0x0064591F);  // 0064591A call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 0064591F mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.ecx = 0u;  // 0064592A xor ecx, ecx
        c.esp = c.esp;  // 0064592C lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 00645930 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 00645935 jnb 0x00645941
        c.eax = R32(c.esi);  // 00645937 mov eax, [esi]
        c.edx = c.edi + c.edi * 2;  // 00645939 lea edx, [edi+edi*2]
        c.eax = c.eax + c.edx * 4;  // 0064593C lea eax, [eax+edx*4]
        goto loc_0064595A;  // 0064593F jmp 0x0064595A
    }
    c.ecx = c.edi + 0x4u;  // 00645941 lea ecx, [edi+0x04]
    Push(c, c.ecx);  // 00645944 push ecx
    c.edx = c.edi + 0x1u;  // 00645945 lea edx, [edi+0x01]
    Push(c, c.edx);  // 00645948 push edx
    c.ecx = c.esi;  // 00645949 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x00645950);  // 0064594B call 0x0045CDE0
    c.ecx = R32(c.esi);  // 00645950 mov ecx, [esi]
    c.eax = c.edi + c.edi * 2;  // 00645952 lea eax, [edi+edi*2]
    c.eax = c.ecx + c.eax * 4;  // 00645955 lea eax, [ecx+eax*4]
    c.ecx = 0u;  // 00645958 xor ecx, ecx
loc_0064595A:
    c.edx = R32(c.esp + 0x78u);  // 0064595A mov edx, [esp+0x78]
    c.esi = R32(c.esp + 0x14u);  // 0064595E mov esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 00645962 mov [eax], ebx
    W32(c.eax + 0x4u, c.edx);  // 00645964 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x7Cu);  // 00645967 mov edx, [esp+0x7C]
    W32(c.eax + 0x8u, c.edx);  // 0064596B mov [eax+0x08], edx
    c.eax = c.esp + 0x58u;  // 0064596E lea eax, [esp+0x58]
    W32(c.esp + 0x14u, c.ecx);  // 00645972 mov [esp+0x14], ecx
    Push(c, c.eax);  // 00645976 push eax
    c.ecx = c.esp + 0x14u;  // 00645977 lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.esi);  // 0064597B mov [esp+0x14], esi
    CallAt(c, 0x00119E50, 0x00645984);  // 0064597F call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x58u;  // 00645987 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0064598B setnz bl
    CallAt(c, 0x0011D640, 0x00645993);  // 0064598E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00645995 jz 0x006459DD
        c.ecx = c.esp + 0x3Cu;  // 00645997 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0064599B push ecx
        c.ecx = c.esp + 0x14u;  // 0064599C lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x006459A5);  // 006459A0 call 0x00119E50
        Push(c, 0x0u);  // 006459A5 push 0x00
        Push(c, 0x0u);  // 006459A7 push 0x00
        Push(c, 0x0u);  // 006459A9 push 0x00
        Push(c, 0xD786B4Cu);  // 006459AB push 0xD786B4C
        Push(c, c.eax);  // 006459B0 push eax
        W32(c.esp + 0x100u, 0x3u);  // 006459B1 mov dword ptr [esp+0x100], 0x03
        CallAt(c, R32(0x9221C4u), 0x006459C2);  // 006459BC call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 006459C2 add esp, 0x14
        c.ecx = c.esp + 0x3Cu;  // 006459C5 lea ecx, [esp+0x3C]
        W32(c.esp + 0x14u, c.eax);  // 006459C9 mov [esp+0x14], eax
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 006459CD mov dword ptr [esp+0xEC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006459DD);  // 006459D8 call 0x0011D640
    }
    Push(c, c.esi);  // 006459DD push esi
    CallAt(c, R32(0x922540u), 0x006459E4);  // 006459DE call [0x00922540]
    c.edx = R32(c.esp + 0x18u);  // 006459E4 mov edx, [esp+0x18]
    Push(c, c.edx);  // 006459E8 push edx
    CallAt(c, R32(0x922214u), 0x006459EF);  // 006459E9 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 006459EF add esp, 0x08
    if (c.eax != 0) goto loc_006453F0;  // 006459F4 jnz 0x006453F0
    goto loc_006453C8;  // 006459FA jmp 0x006453C8
loc_006459FF:
    c.eax = 0u;  // 006459FF xor eax, eax
loc_00645A01:
    Push(c, 0x0u);  // 00645A01 push 0x00
    Push(c, c.eax);  // 00645A03 push eax
    Push(c, c.ebp);  // 00645A04 push ebp
    Push(c, 0x0u);  // 00645A05 push 0x00
    Push(c, 0x0u);  // 00645A07 push 0x00
    Push(c, 0x0u);  // 00645A09 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00645A11);  // 00645A0B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00645A11 add esp, 0x18
    c.ecx = R32(c.esp + 0xE4u);  // 00645A14 mov ecx, [esp+0xE4]
    c.edi = Pop(c);  // 00645A1B pop edi
    c.esi = Pop(c);  // 00645A1C pop esi
    c.ebp = Pop(c);  // 00645A1D pop ebp
    W32(c.fs_base, c.ecx);  // 00645A1E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00645A25 pop ebx
    c.esp = c.esp + 0xE0u;  // 00645A26 add esp, 0xE0
    return Ret(c);  // 00645A2C ret
}

// BroLvl_piano_lupo_SetupDrones (006524E0): the texts piano_lupo_drones, c_1stInfsic_01, worldmodel_m1, w_ge_RFL_WORLD; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_piano_lupo_SetupDrones(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 006524E0 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 006524E3 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 006524E9 push ebx
    Push(c, c.ebp);  // 006524EA push ebp
    Push(c, c.esi);  // 006524EB push esi
    Push(c, c.edi);  // 006524EC push edi
    Push(c, 0x80E500u);  // 006524ED push 0x80E500
    c.eax = c.esp + 0x14u;  // 006524F2 lea eax, [esp+0x14]
    c.edi = 0x7DEE48CFu;  // 006524F6 mov edi, 0x7DEE48CF
    Push(c, c.eax);  // 006524FB push eax
    c.ecx = c.ecx + 0x238u;  // 006524FC add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 00652502 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0065250B);  // 00652506 call 0x00461120
    c.ecx = c.eax;  // 0065250B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00652512);  // 0065250D call 0x0011DD20
    Push(c, 0x80CFF4u);  // 00652512 push 0x80CFF4
    c.ecx = c.esp + 0x14u;  // 00652517 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0065251B push ecx
    c.ecx = R32(0x921F04u);  // 0065251C mov ecx, [0x00921F04]
    c.edx = c.esp + 0x20u;  // 00652522 lea edx, [esp+0x20]
    c.esi = 0u;  // 00652526 xor esi, esi
    Push(c, c.edx);  // 00652528 push edx
    c.ecx = c.ecx + 0x814u;  // 00652529 add ecx, 0x814
    W32(c.esp + 0x1Cu, c.esi);  // 0065252F mov [esp+0x1C], esi
    W32(c.esp + 0x24u, c.edi);  // 00652533 mov [esp+0x24], edi
    CallAt(c, 0x004642B0, 0x0065253C);  // 00652537 call 0x004642B0
    c.ecx = c.eax;  // 0065253C mov ecx, eax
    CallAt(c, 0x00461230, 0x00652543);  // 0065253E call 0x00461230
    c.ecx = c.eax;  // 00652543 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065254A);  // 00652545 call 0x0011DD20
    Push(c, 0x80CFF4u);  // 0065254A push 0x80CFF4
    c.eax = c.esp + 0x1Cu;  // 0065254F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00652553 push eax
    c.ecx = c.esp + 0x18u;  // 00652554 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00652558 push ecx
    c.ecx = R32(0x921F04u);  // 00652559 mov ecx, [0x00921F04]
    c.ebp = 0x1u;  // 0065255F mov ebp, 0x01
    c.ecx = c.ecx + 0x814u;  // 00652564 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 0065256A mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0065256E mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x00652577);  // 00652572 call 0x004642B0
    c.ecx = c.eax;  // 00652577 mov ecx, eax
    CallAt(c, 0x00461230, 0x0065257E);  // 00652579 call 0x00461230
    c.ecx = c.eax;  // 0065257E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00652585);  // 00652580 call 0x0011DD20
    c.ecx = R32(0x921F04u);  // 00652585 mov ecx, [0x00921F04]
    Push(c, 0x7F8584u);  // 0065258B push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 00652590 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652594 push edx
    c.eax = c.esp + 0x18u;  // 00652595 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00652599 push eax
    c.ecx = c.ecx + 0x274u;  // 0065259A add ecx, 0x274
    W32(c.esp + 0x24u, c.esi);  // 006525A0 mov [esp+0x24], esi
    W32(c.esp + 0x1Cu, c.edi);  // 006525A4 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x006525AD);  // 006525A8 call 0x004642B0
    c.ecx = c.eax;  // 006525AD mov ecx, eax
    CallAt(c, 0x00461230, 0x006525B4);  // 006525AF call 0x00461230
    c.ecx = c.eax;  // 006525B4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006525BB);  // 006525B6 call 0x0011DD20
    Push(c, 0x804384u);  // 006525BB push 0x804384
    c.ecx = c.esp + 0x1Cu;  // 006525C0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006525C4 push ecx
    c.ecx = R32(0x921F04u);  // 006525C5 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 006525CB lea edx, [esp+0x18]
    Push(c, c.edx);  // 006525CF push edx
    c.ecx = c.ecx + 0x274u;  // 006525D0 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 006525D6 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 006525DA mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x006525E3);  // 006525DE call 0x004642B0
    c.ecx = c.eax;  // 006525E3 mov ecx, eax
    CallAt(c, 0x00461230, 0x006525EA);  // 006525E5 call 0x00461230
    c.ecx = c.eax;  // 006525EA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006525F1);  // 006525EC call 0x0011DD20
    c.esi = R32(0x921F04u);  // 006525F1 mov esi, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 006525F7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006525FB push eax
    c.ecx = c.esp + 0x14u;  // 006525FC lea ecx, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 00652600 add esi, 0x7C8
    Push(c, c.ecx);  // 00652606 push ecx
    c.ecx = c.esi;  // 00652607 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 00652609 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x00652612);  // 0065260D call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00652612 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652619 jnz 0x0065263C
        c.edx = R32(0x922EC0u);  // 0065261B mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 00652621 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652625 push eax
        c.ecx = c.esp + 0x14u;  // 00652626 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065262A push ecx
        c.ecx = c.esi;  // 0065262B mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0065262D mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 00652631 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x0065263A);  // 00652635 call 0x004608A0
        c.eax = R32(c.eax);  // 0065263A mov eax, [eax]
    }
    c.edx = R32(0x8CA250u);  // 0065263C mov edx, [0x008CA250]
    W32(c.eax + 0xCu, c.edx);  // 00652642 mov [eax+0x0C], edx
    c.eax = c.esp + 0x18u;  // 00652645 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00652649 push eax
    c.ecx = c.esp + 0x14u;  // 0065264A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0065264E push ecx
    c.ecx = R32(0x921F04u);  // 0065264F mov ecx, [0x00921F04]
    c.ebx = 0x6E28ADC5u;  // 00652655 mov ebx, 0x6E28ADC5
    c.ecx = c.ecx + 0x744u;  // 0065265A add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 00652660 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 00652664 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0065266D);  // 00652668 call 0x00464380
    c.ecx = c.eax;  // 0065266D mov ecx, eax
    CallAt(c, 0x004612F0, 0x00652674);  // 0065266F call 0x004612F0
    c.esi = c.eax;  // 00652674 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00652676 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0065267B jnbe 0x00652687
        Push(c, 0x4u);  // 0065267D push 0x04
        Push(c, c.ebp);  // 0065267F push ebp
        c.ecx = c.esi;  // 00652680 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00652687);  // 00652682 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00652687 mov esi, [esi]
    c.edx = R32(0x8CA1E4u);  // 00652689 mov edx, [0x008CA1E4]
    c.eax = c.esp + 0x18u;  // 0065268F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00652693 push eax
    c.ecx = c.esp + 0x14u;  // 00652694 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00652698 push ecx
    W32(c.esi, c.edx);  // 00652699 mov [esi], edx
    c.ecx = R32(0x921F04u);  // 0065269B mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x744u;  // 006526A1 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 006526A7 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 006526AB mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x006526B4);  // 006526AF call 0x00464380
    c.ecx = c.eax;  // 006526B4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x006526BB);  // 006526B6 call 0x004612F0
    c.esi = c.eax;  // 006526BB mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 006526C0 jnbe 0x006526CD
        Push(c, 0x5u);  // 006526C2 push 0x05
        Push(c, 0x2u);  // 006526C4 push 0x02
        c.ecx = c.esi;  // 006526C6 mov ecx, esi
        CallAt(c, 0x0045D480, 0x006526CD);  // 006526C8 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 006526CD mov eax, [esi]
    c.edx = R32(0x8CA1F0u);  // 006526CF mov edx, [0x008CA1F0]
    c.eax = c.eax + 0x4u;  // 006526D5 add eax, 0x04
    W32(c.eax, c.edx);  // 006526D8 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 006526DA lea eax, [esp+0x18]
    Push(c, c.eax);  // 006526DE push eax
    c.ecx = c.esp + 0x14u;  // 006526DF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006526E3 push ecx
    c.ecx = R32(0x921F04u);  // 006526E4 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x744u;  // 006526EA add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 006526F0 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 006526F4 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x006526FD);  // 006526F8 call 0x00464380
    c.ecx = c.eax;  // 006526FD mov ecx, eax
    CallAt(c, 0x004612F0, 0x00652704);  // 006526FF call 0x004612F0
    c.esi = c.eax;  // 00652704 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0065270A jnbe 0x00652717
        Push(c, 0x6u);  // 0065270C push 0x06
        Push(c, 0x3u);  // 0065270E push 0x03
        c.ecx = c.esi;  // 00652710 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00652717);  // 00652712 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 00652717 mov eax, [esi]
    c.edx = R32(0x8CA244u);  // 00652719 mov edx, [0x008CA244]
    c.eax = c.eax + 0x8u;  // 0065271F add eax, 0x08
    W32(c.eax, c.edx);  // 00652722 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 00652724 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00652728 push eax
    c.ecx = c.esp + 0x14u;  // 00652729 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0065272D push ecx
    c.ecx = R32(0x921F04u);  // 0065272E mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x744u;  // 00652734 add ecx, 0x744
    W32(c.esp + 0x20u, 0xD5CDD358u);  // 0065273A mov dword ptr [esp+0x20], 0xD5CDD358
    W32(c.esp + 0x18u, c.edi);  // 00652742 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0065274B);  // 00652746 call 0x00464380
    c.ecx = c.eax;  // 0065274B mov ecx, eax
    CallAt(c, 0x004612F0, 0x00652752);  // 0065274D call 0x004612F0
    c.esi = c.eax;  // 00652752 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00652754 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00652759 jnbe 0x00652765
        Push(c, 0x4u);  // 0065275B push 0x04
        Push(c, c.ebp);  // 0065275D push ebp
        c.ecx = c.esi;  // 0065275E mov ecx, esi
        CallAt(c, 0x0045D480, 0x00652765);  // 00652760 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00652765 mov esi, [esi]
    c.edx = R32(0x8CA238u);  // 00652767 mov edx, [0x008CA238]
    c.eax = c.esp + 0x18u;  // 0065276D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00652771 push eax
    c.ecx = c.esp + 0x14u;  // 00652772 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00652776 push ecx
    W32(c.esi, c.edx);  // 00652777 mov [esi], edx
    c.ecx = R32(0x921F04u);  // 00652779 mov ecx, [0x00921F04]
    c.ebx = 0xFC1193Cu;  // 0065277F mov ebx, 0xFC1193C
    c.ecx = c.ecx + 0x744u;  // 00652784 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0065278A mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0065278E mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x00652797);  // 00652792 call 0x00464380
    c.ecx = c.eax;  // 00652797 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0065279E);  // 00652799 call 0x004612F0
    c.esi = c.eax;  // 0065279E mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006527A0 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006527A5 jnbe 0x006527B1
        Push(c, 0x4u);  // 006527A7 push 0x04
        Push(c, c.ebp);  // 006527A9 push ebp
        c.ecx = c.esi;  // 006527AA mov ecx, esi
        CallAt(c, 0x0045D480, 0x006527B1);  // 006527AC call 0x0045D480
    }
    c.esi = R32(c.esi);  // 006527B1 mov esi, [esi]
    c.edx = R32(0x8CA22Cu);  // 006527B3 mov edx, [0x008CA22C]
    c.eax = c.esp + 0x18u;  // 006527B9 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006527BD push eax
    c.ecx = c.esp + 0x14u;  // 006527BE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006527C2 push ecx
    W32(c.esi, c.edx);  // 006527C3 mov [esi], edx
    c.ecx = R32(0x921F04u);  // 006527C5 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x744u;  // 006527CB add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 006527D1 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 006527D5 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x006527DE);  // 006527D9 call 0x00464380
    c.ecx = c.eax;  // 006527DE mov ecx, eax
    CallAt(c, 0x004612F0, 0x006527E5);  // 006527E0 call 0x004612F0
    c.esi = c.eax;  // 006527E5 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 006527EA jnbe 0x006527F7
        Push(c, 0x5u);  // 006527EC push 0x05
        Push(c, 0x2u);  // 006527EE push 0x02
        c.ecx = c.esi;  // 006527F0 mov ecx, esi
        CallAt(c, 0x0045D480, 0x006527F7);  // 006527F2 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 006527F7 mov eax, [esi]
    c.edx = R32(0x8CA1FCu);  // 006527F9 mov edx, [0x008CA1FC]
    c.eax = c.eax + 0x4u;  // 006527FF add eax, 0x04
    W32(c.eax, c.edx);  // 00652802 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 00652804 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00652808 push eax
    c.ecx = c.esp + 0x14u;  // 00652809 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0065280D push ecx
    c.ecx = R32(0x921F04u);  // 0065280E mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x744u;  // 00652814 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0065281A mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0065281E mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x00652827);  // 00652822 call 0x00464380
    c.ecx = c.eax;  // 00652827 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0065282E);  // 00652829 call 0x004612F0
    c.esi = c.eax;  // 0065282E mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 00652834 jnbe 0x00652841
        Push(c, 0x6u);  // 00652836 push 0x06
        Push(c, 0x3u);  // 00652838 push 0x03
        c.ecx = c.esi;  // 0065283A mov ecx, esi
        CallAt(c, 0x0045D480, 0x00652841);  // 0065283C call 0x0045D480
    }
    c.eax = R32(c.esi);  // 00652841 mov eax, [esi]
    c.edx = R32(0x8CA208u);  // 00652843 mov edx, [0x008CA208]
    c.eax = c.eax + 0x8u;  // 00652849 add eax, 0x08
    W32(c.eax, c.edx);  // 0065284C mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0065284E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00652852 push eax
    c.ecx = c.esp + 0x14u;  // 00652853 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00652857 push ecx
    c.ecx = R32(0x921F04u);  // 00652858 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x744u;  // 0065285E add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 00652864 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 00652868 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x00652871);  // 0065286C call 0x00464380
    c.ecx = c.eax;  // 00652871 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00652878);  // 00652873 call 0x004612F0
    c.esi = c.eax;  // 00652878 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 0065287E jnbe 0x0065288B
        Push(c, 0x7u);  // 00652880 push 0x07
        Push(c, 0x4u);  // 00652882 push 0x04
        c.ecx = c.esi;  // 00652884 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0065288B);  // 00652886 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0065288B mov eax, [esi]
    c.edx = R32(0x8CA214u);  // 0065288D mov edx, [0x008CA214]
    c.eax = c.eax + 0xCu;  // 00652893 add eax, 0x0C
    W32(c.eax, c.edx);  // 00652896 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 00652898 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0065289C push eax
    c.ecx = c.esp + 0x14u;  // 0065289D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006528A1 push ecx
    c.ecx = R32(0x921F04u);  // 006528A2 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x744u;  // 006528A8 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 006528AE mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 006528B2 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x006528BB);  // 006528B6 call 0x00464380
    c.ecx = c.eax;  // 006528BB mov ecx, eax
    CallAt(c, 0x004612F0, 0x006528C2);  // 006528BD call 0x004612F0
    c.esi = c.eax;  // 006528C2 mov esi, eax
    if (R32(c.esi + 0x8u) > 0x4u) {  // 006528C8 jbe 0x006528DF
        c.esi = R32(c.esi);  // 006528CA mov esi, [esi]
        c.edx = R32(0x8CA220u);  // 006528CC mov edx, [0x008CA220]
        c.esi = c.esi + 0x10u;  // 006528D2 add esi, 0x10
        c.edi = Pop(c);  // 006528D5 pop edi
        W32(c.esi, c.edx);  // 006528D6 mov [esi], edx
        c.esi = Pop(c);  // 006528D8 pop esi
        c.ebp = Pop(c);  // 006528D9 pop ebp
        c.ebx = Pop(c);  // 006528DA pop ebx
        c.esp = c.esp + 0x10u;  // 006528DB add esp, 0x10
        return Ret(c);  // 006528DE ret
    }
    Push(c, 0x8u);  // 006528DF push 0x08
    Push(c, 0x5u);  // 006528E1 push 0x05
    c.ecx = c.esi;  // 006528E3 mov ecx, esi
    CallAt(c, 0x0045D480, 0x006528EA);  // 006528E5 call 0x0045D480
    c.esi = R32(c.esi);  // 006528EA mov esi, [esi]
    c.eax = R32(0x8CA220u);  // 006528EC mov eax, [0x008CA220]
    c.esi = c.esi + 0x10u;  // 006528F1 add esi, 0x10
    c.edi = Pop(c);  // 006528F4 pop edi
    W32(c.esi, c.eax);  // 006528F5 mov [esi], eax
    c.esi = Pop(c);  // 006528F7 pop esi
    c.ebp = Pop(c);  // 006528F8 pop ebp
    c.ebx = Pop(c);  // 006528F9 pop ebx
    c.esp = c.esp + 0x10u;  // 006528FA add esp, 0x10
    return Ret(c);  // 006528FD ret
}

// BroLvl_piano_lupo_InitLevelHashTable (00652B90): fills the level object's hash map (hash to value); calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_piano_lupo_InitLevelHashTable(X86Context& c) {
    Push(c, c.ebp);  // 00652B90 push ebp
    c.ebp = c.esp;  // 00652B91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00652B93 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 00652B96 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00652B99 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 00652B9F push ebx
    Push(c, c.ebp);  // 00652BA0 push ebp
    Push(c, c.esi);  // 00652BA1 push esi
    Push(c, c.edi);  // 00652BA2 push edi
    c.eax = c.esp + 0x10u;  // 00652BA3 lea eax, [esp+0x10]
    c.ebx = 0x5EA0D02Eu;  // 00652BA7 mov ebx, 0x5EA0D02E
    c.edi = 0xCE4A5B2Cu;  // 00652BAC mov edi, 0xCE4A5B2C
    Push(c, c.eax);  // 00652BB1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652BB2 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 00652BB8 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 00652BBC mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x00652BC5);  // 00652BC0 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 00652BC5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00652BC9 push ecx
    c.esi = c.eax;  // 00652BCA mov esi, eax
    c.edx = c.esp + 0x14u;  // 00652BCC lea edx, [esp+0x14]
    Push(c, c.edx);  // 00652BD0 push edx
    c.ecx = c.esi;  // 00652BD1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652BD8);  // 00652BD3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00652BD8 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00652BDC mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00652BDF xor ebp, ebp
    if (c.eax == c.ecx) {  // 00652BE3 jnz 0x00652C00
        c.eax = c.esp + 0x18u;  // 00652BE5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652BE9 push eax
        c.ecx = c.esp + 0x14u;  // 00652BEA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652BEE push ecx
        c.ecx = c.esi;  // 00652BEF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652BF1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652BF5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652BFE);  // 00652BF9 call 0x004608A0
        c.eax = R32(c.eax);  // 00652BFE mov eax, [eax]
    }
    c.edx = R32(0x8CA07Cu);  // 00652C00 mov edx, [0x008CA07C]
    W32(c.eax + 0xCu, c.edx);  // 00652C06 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652C09 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652C0F lea eax, [esp+0x18]
    c.ebx = 0xC183B2D0u;  // 00652C13 mov ebx, 0xC183B2D0
    Push(c, c.eax);  // 00652C18 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652C19 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652C1F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652C23 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652C2C);  // 00652C27 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652C2C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652C30 push ecx
    c.esi = c.eax;  // 00652C31 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652C33 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652C37 push edx
    c.ecx = c.esi;  // 00652C38 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652C3F);  // 00652C3A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652C3F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652C46 jnz 0x00652C63
        c.eax = c.esp + 0x18u;  // 00652C48 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652C4C push eax
        c.ecx = c.esp + 0x14u;  // 00652C4D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652C51 push ecx
        c.ecx = c.esi;  // 00652C52 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652C54 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652C58 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652C61);  // 00652C5C call 0x004608A0
        c.eax = R32(c.eax);  // 00652C61 mov eax, [eax]
    }
    c.edx = R32(0x8CA0E8u);  // 00652C63 mov edx, [0x008CA0E8]
    W32(c.eax + 0xCu, c.edx);  // 00652C69 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652C6C mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652C72 lea eax, [esp+0x18]
    c.ebx = 0xB9752E02u;  // 00652C76 mov ebx, 0xB9752E02
    Push(c, c.eax);  // 00652C7B push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652C7C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652C82 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652C86 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652C8F);  // 00652C8A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652C8F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652C93 push ecx
    c.esi = c.eax;  // 00652C94 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652C96 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652C9A push edx
    c.ecx = c.esi;  // 00652C9B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652CA2);  // 00652C9D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652CA2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652CA9 jnz 0x00652CC6
        c.eax = c.esp + 0x18u;  // 00652CAB lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652CAF push eax
        c.ecx = c.esp + 0x14u;  // 00652CB0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652CB4 push ecx
        c.ecx = c.esi;  // 00652CB5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652CB7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652CBB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652CC4);  // 00652CBF call 0x004608A0
        c.eax = R32(c.eax);  // 00652CC4 mov eax, [eax]
    }
    c.edx = R32(0x8CA0DCu);  // 00652CC6 mov edx, [0x008CA0DC]
    W32(c.eax + 0xCu, c.edx);  // 00652CCC mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652CCF mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652CD5 lea eax, [esp+0x18]
    c.ebx = 0xB27E611Fu;  // 00652CD9 mov ebx, 0xB27E611F
    Push(c, c.eax);  // 00652CDE push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652CDF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652CE5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652CE9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652CF2);  // 00652CED call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652CF2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652CF6 push ecx
    c.esi = c.eax;  // 00652CF7 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652CF9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652CFD push edx
    c.ecx = c.esi;  // 00652CFE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652D05);  // 00652D00 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652D05 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652D0C jnz 0x00652D29
        c.eax = c.esp + 0x18u;  // 00652D0E lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652D12 push eax
        c.ecx = c.esp + 0x14u;  // 00652D13 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652D17 push ecx
        c.ecx = c.esi;  // 00652D18 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652D1A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652D1E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652D27);  // 00652D22 call 0x004608A0
        c.eax = R32(c.eax);  // 00652D27 mov eax, [eax]
    }
    c.edx = R32(0x8CA0F4u);  // 00652D29 mov edx, [0x008CA0F4]
    W32(c.eax + 0xCu, c.edx);  // 00652D2F mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652D32 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652D38 lea eax, [esp+0x18]
    c.ebx = 0xBD4B82E2u;  // 00652D3C mov ebx, 0xBD4B82E2
    Push(c, c.eax);  // 00652D41 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652D42 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652D48 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652D4C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652D55);  // 00652D50 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652D55 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652D59 push ecx
    c.esi = c.eax;  // 00652D5A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652D5C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652D60 push edx
    c.ecx = c.esi;  // 00652D61 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652D68);  // 00652D63 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652D68 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652D6F jnz 0x00652D8C
        c.eax = c.esp + 0x18u;  // 00652D71 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652D75 push eax
        c.ecx = c.esp + 0x14u;  // 00652D76 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652D7A push ecx
        c.ecx = c.esi;  // 00652D7B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652D7D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652D81 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652D8A);  // 00652D85 call 0x004608A0
        c.eax = R32(c.eax);  // 00652D8A mov eax, [eax]
    }
    c.edx = R32(0x8CA100u);  // 00652D8C mov edx, [0x008CA100]
    W32(c.eax + 0xCu, c.edx);  // 00652D92 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652D95 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652D9B lea eax, [esp+0x18]
    c.ebx = 0x95E17D36u;  // 00652D9F mov ebx, 0x95E17D36
    Push(c, c.eax);  // 00652DA4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652DA5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652DAB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652DAF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652DB8);  // 00652DB3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652DB8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652DBC push ecx
    c.esi = c.eax;  // 00652DBD mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652DBF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652DC3 push edx
    c.ecx = c.esi;  // 00652DC4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652DCB);  // 00652DC6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652DCB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652DD2 jnz 0x00652DEF
        c.eax = c.esp + 0x18u;  // 00652DD4 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652DD8 push eax
        c.ecx = c.esp + 0x14u;  // 00652DD9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652DDD push ecx
        c.ecx = c.esi;  // 00652DDE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652DE0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652DE4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652DED);  // 00652DE8 call 0x004608A0
        c.eax = R32(c.eax);  // 00652DED mov eax, [eax]
    }
    c.edx = R32(0x8CA0B8u);  // 00652DEF mov edx, [0x008CA0B8]
    W32(c.eax + 0xCu, c.edx);  // 00652DF5 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652DF8 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652DFE lea eax, [esp+0x18]
    c.ebx = 0x95E17D35u;  // 00652E02 mov ebx, 0x95E17D35
    Push(c, c.eax);  // 00652E07 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652E08 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652E0E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652E12 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652E1B);  // 00652E16 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652E1B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652E1F push ecx
    c.esi = c.eax;  // 00652E20 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652E22 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652E26 push edx
    c.ecx = c.esi;  // 00652E27 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652E2E);  // 00652E29 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652E2E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652E35 jnz 0x00652E52
        c.eax = c.esp + 0x18u;  // 00652E37 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652E3B push eax
        c.ecx = c.esp + 0x14u;  // 00652E3C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652E40 push ecx
        c.ecx = c.esi;  // 00652E41 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652E43 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652E47 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652E50);  // 00652E4B call 0x004608A0
        c.eax = R32(c.eax);  // 00652E50 mov eax, [eax]
    }
    c.edx = R32(0x8CA0C4u);  // 00652E52 mov edx, [0x008CA0C4]
    W32(c.eax + 0xCu, c.edx);  // 00652E58 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652E5B mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652E61 lea eax, [esp+0x18]
    c.ebx = 0x95E17D34u;  // 00652E65 mov ebx, 0x95E17D34
    Push(c, c.eax);  // 00652E6A push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652E6B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652E71 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652E75 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652E7E);  // 00652E79 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652E7E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652E82 push ecx
    c.esi = c.eax;  // 00652E83 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652E85 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652E89 push edx
    c.ecx = c.esi;  // 00652E8A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652E91);  // 00652E8C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652E91 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652E98 jnz 0x00652EB5
        c.eax = c.esp + 0x18u;  // 00652E9A lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652E9E push eax
        c.ecx = c.esp + 0x14u;  // 00652E9F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652EA3 push ecx
        c.ecx = c.esi;  // 00652EA4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652EA6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652EAA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652EB3);  // 00652EAE call 0x004608A0
        c.eax = R32(c.eax);  // 00652EB3 mov eax, [eax]
    }
    c.edx = R32(0x8CA0D0u);  // 00652EB5 mov edx, [0x008CA0D0]
    W32(c.eax + 0xCu, c.edx);  // 00652EBB mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652EBE mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652EC4 lea eax, [esp+0x18]
    c.ebx = 0x85AFAE9u;  // 00652EC8 mov ebx, 0x85AFAE9
    Push(c, c.eax);  // 00652ECD push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652ECE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652ED4 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652ED8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652EE1);  // 00652EDC call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652EE1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652EE5 push ecx
    c.esi = c.eax;  // 00652EE6 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652EE8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652EEC push edx
    c.ecx = c.esi;  // 00652EED mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652EF4);  // 00652EEF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652EF4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652EFB jnz 0x00652F18
        c.eax = c.esp + 0x18u;  // 00652EFD lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652F01 push eax
        c.ecx = c.esp + 0x14u;  // 00652F02 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652F06 push ecx
        c.ecx = c.esi;  // 00652F07 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652F09 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652F0D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652F16);  // 00652F11 call 0x004608A0
        c.eax = R32(c.eax);  // 00652F16 mov eax, [eax]
    }
    c.edx = R32(0x8CA10Cu);  // 00652F18 mov edx, [0x008CA10C]
    W32(c.eax + 0xCu, c.edx);  // 00652F1E mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652F21 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652F27 lea eax, [esp+0x18]
    c.ebx = 0xB3B0CD9Eu;  // 00652F2B mov ebx, 0xB3B0CD9E
    Push(c, c.eax);  // 00652F30 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652F31 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652F37 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652F3B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652F44);  // 00652F3F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652F44 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652F48 push ecx
    c.esi = c.eax;  // 00652F49 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652F4B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652F4F push edx
    c.ecx = c.esi;  // 00652F50 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652F57);  // 00652F52 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652F57 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652F5E jnz 0x00652F7B
        c.eax = c.esp + 0x18u;  // 00652F60 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652F64 push eax
        c.ecx = c.esp + 0x14u;  // 00652F65 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652F69 push ecx
        c.ecx = c.esi;  // 00652F6A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652F6C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652F70 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652F79);  // 00652F74 call 0x004608A0
        c.eax = R32(c.eax);  // 00652F79 mov eax, [eax]
    }
    c.edx = R32(0x8CA088u);  // 00652F7B mov edx, [0x008CA088]
    W32(c.eax + 0xCu, c.edx);  // 00652F81 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652F84 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652F8A lea eax, [esp+0x18]
    c.ebx = 0xB3B0CD9Du;  // 00652F8E mov ebx, 0xB3B0CD9D
    Push(c, c.eax);  // 00652F93 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652F94 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652F9A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652F9E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652FA7);  // 00652FA2 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652FA7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652FAB push ecx
    c.esi = c.eax;  // 00652FAC mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652FAE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652FB2 push edx
    c.ecx = c.esi;  // 00652FB3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652FBA);  // 00652FB5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652FBA mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652FC1 jnz 0x00652FDE
        c.eax = c.esp + 0x18u;  // 00652FC3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652FC7 push eax
        c.ecx = c.esp + 0x14u;  // 00652FC8 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652FCC push ecx
        c.ecx = c.esi;  // 00652FCD mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652FCF mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652FD3 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652FDC);  // 00652FD7 call 0x004608A0
        c.eax = R32(c.eax);  // 00652FDC mov eax, [eax]
    }
    c.edx = R32(0x8CA094u);  // 00652FDE mov edx, [0x008CA094]
    W32(c.eax + 0xCu, c.edx);  // 00652FE4 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652FE7 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652FED lea eax, [esp+0x18]
    c.ebx = 0xB3B0CD9Cu;  // 00652FF1 mov ebx, 0xB3B0CD9C
    Push(c, c.eax);  // 00652FF6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652FF7 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652FFD mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00653001 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0065300A);  // 00653005 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0065300A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0065300E push ecx
    c.esi = c.eax;  // 0065300F mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00653011 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00653015 push edx
    c.ecx = c.esi;  // 00653016 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065301D);  // 00653018 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0065301D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00653024 jnz 0x00653041
        c.eax = c.esp + 0x18u;  // 00653026 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0065302A push eax
        c.ecx = c.esp + 0x14u;  // 0065302B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065302F push ecx
        c.ecx = c.esi;  // 00653030 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00653032 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00653036 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0065303F);  // 0065303A call 0x004608A0
        c.eax = R32(c.eax);  // 0065303F mov eax, [eax]
    }
    c.edx = R32(0x8CA0A0u);  // 00653041 mov edx, [0x008CA0A0]
    W32(c.eax + 0xCu, c.edx);  // 00653047 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 0065304A mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00653050 lea eax, [esp+0x18]
    c.ebx = 0xB3B0CD9Bu;  // 00653054 mov ebx, 0xB3B0CD9B
    Push(c, c.eax);  // 00653059 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0065305A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00653060 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00653064 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0065306D);  // 00653068 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0065306D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00653071 push ecx
    c.esi = c.eax;  // 00653072 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00653074 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00653078 push edx
    c.ecx = c.esi;  // 00653079 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00653080);  // 0065307B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00653080 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00653087 jnz 0x006530B5
        c.eax = c.esp + 0x18u;  // 00653089 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0065308D push eax
        c.ecx = c.esp + 0x14u;  // 0065308E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00653092 push ecx
        c.ecx = c.esi;  // 00653093 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00653095 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00653099 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x006530A2);  // 0065309D call 0x004608A0
        c.eax = R32(c.eax);  // 006530A2 mov eax, [eax]
        c.edx = R32(0x8CA0ACu);  // 006530A4 mov edx, [0x008CA0AC]
        W32(c.eax + 0xCu, c.edx);  // 006530AA mov [eax+0x0C], edx
        c.edi = Pop(c);  // 006530AD pop edi
        c.esi = Pop(c);  // 006530AE pop esi
        c.ebp = Pop(c);  // 006530AF pop ebp
        c.ebx = Pop(c);  // 006530B0 pop ebx
        c.esp = c.ebp;  // 006530B1 mov esp, ebp
        c.ebp = Pop(c);  // 006530B3 pop ebp
        return Ret(c);  // 006530B4 ret
    }
    c.ecx = R32(0x8CA0ACu);  // 006530B5 mov ecx, [0x008CA0AC]
    c.edi = Pop(c);  // 006530BB pop edi
    W32(c.eax + 0xCu, c.ecx);  // 006530BC mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 006530BF pop esi
    c.ebp = Pop(c);  // 006530C0 pop ebp
    c.ebx = Pop(c);  // 006530C1 pop ebx
    c.esp = c.ebp;  // 006530C2 mov esp, ebp
    c.ebp = Pop(c);  // 006530C4 pop ebp
    return Ret(c);  // 006530C5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0060A5E0) { decomp::BroLvl_piano_lupo_Ev8BunkerDestroy(ctx); }
DECOMP_FUNC(00644AD0) { decomp::BroLvl_piano_lupo_Event6FlakPuffs(ctx); }
DECOMP_FUNC(006453F6) { decomp::BroLvl_piano_lupo_Event6StartTail(ctx); }
DECOMP_FUNC(006524E0) { decomp::BroLvl_piano_lupo_SetupDrones(ctx); }
DECOMP_FUNC(00652B90) { decomp::BroLvl_piano_lupo_InitLevelHashTable(ctx); }
