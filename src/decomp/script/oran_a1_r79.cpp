// script / ORAN mission section, agent 1 round 79: oran level script functions (one per code shape; the functions of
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

// BroLvl_oran_Event7FuelDepotExplosions_Wait_466720 (00466720): the texts event7_bigexplosion_a, event7_bigexplosion_b, event7_bigexplosion_c, event7_bigexplosion_d, fuel_depot_exp; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221C4, 0x9221DC; an SEH frame
void BroLvl_oran_Event7FuelDepotExplosions_Wait_466720(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00466720 push 0xFFFFFFFF
    Push(c, 0x33F258u);  // 00466722 push 0x33F258
    c.eax = R32(c.fs_base);  // 00466727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046672D push eax
    W32(c.fs_base, c.esp);  // 0046672E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00466735 sub esp, 0x0C
    Push(c, c.ebx);  // 00466738 push ebx
    Push(c, c.ebp);  // 00466739 push ebp
    Push(c, c.esi);  // 0046673A push esi
    Push(c, c.edi);  // 0046673B push edi
    Push(c, 0x7F8D20u);  // 0046673C push 0x7F8D20
    c.ecx = c.esp + 0x14u;  // 00466741 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046674A);  // 00466745 call 0x0011EB50
    Push(c, 0x0u);  // 0046674A push 0x00
    Push(c, 0x0u);  // 0046674C push 0x00
    Push(c, 0x0u);  // 0046674E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00466750 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00466754 push 0xD786B4C
    Push(c, c.eax);  // 00466759 push eax
    W32(c.esp + 0x38u, 0x0u);  // 0046675A mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x00466768);  // 00466762 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00466768 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0046676B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046676E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00466772 mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 00466774 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0046677D);  // 00466778 call 0x0011D640
    Push(c, 0x7F8D08u);  // 0046677D push 0x7F8D08
    c.ecx = c.esp + 0x14u;  // 00466782 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046678B);  // 00466786 call 0x0011EB50
    Push(c, 0x0u);  // 0046678B push 0x00
    Push(c, 0x0u);  // 0046678D push 0x00
    Push(c, 0x0u);  // 0046678F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00466791 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00466795 push 0xD786B4C
    Push(c, c.ecx);  // 0046679A push ecx
    W32(c.esp + 0x38u, 0x1u);  // 0046679B mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x004667A9);  // 004667A3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004667A9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004667AC lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 004667B0 mov ebx, eax
    W32(c.esp + 0x24u, c.esi);  // 004667B2 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004667BB);  // 004667B6 call 0x0011D640
    Push(c, 0x7F8CF0u);  // 004667BB push 0x7F8CF0
    c.ecx = c.esp + 0x14u;  // 004667C0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004667C9);  // 004667C4 call 0x0011EB50
    Push(c, 0x0u);  // 004667C9 push 0x00
    Push(c, 0x0u);  // 004667CB push 0x00
    Push(c, 0x0u);  // 004667CD push 0x00
    c.edx = c.esp + 0x1Cu;  // 004667CF lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004667D3 push 0xD786B4C
    Push(c, c.edx);  // 004667D8 push edx
    W32(c.esp + 0x38u, 0x2u);  // 004667D9 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x004667E7);  // 004667E1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004667E7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004667EA lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004667EE mov ebp, eax
    W32(c.esp + 0x24u, c.esi);  // 004667F0 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004667F9);  // 004667F4 call 0x0011D640
    Push(c, 0x7F8CD8u);  // 004667F9 push 0x7F8CD8
    c.ecx = c.esp + 0x14u;  // 004667FE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00466807);  // 00466802 call 0x0011EB50
    Push(c, 0x0u);  // 00466807 push 0x00
    Push(c, 0x0u);  // 00466809 push 0x00
    Push(c, 0x0u);  // 0046680B push 0x00
    c.eax = c.esp + 0x1Cu;  // 0046680D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00466811 push 0xD786B4C
    Push(c, c.eax);  // 00466816 push eax
    W32(c.esp + 0x38u, 0x3u);  // 00466817 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x00466825);  // 0046681F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00466825 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00466828 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0046682C mov [esp+0x18], eax
    W32(c.esp + 0x24u, c.esi);  // 00466830 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00466839);  // 00466834 call 0x0011D640
    Push(c, 0x7F8CC8u);  // 00466839 push 0x7F8CC8
    c.ecx = c.esp + 0x14u;  // 0046683E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00466847);  // 00466842 call 0x0011EB50
    Push(c, 0x0u);  // 00466847 push 0x00
    Push(c, 0x0u);  // 00466849 push 0x00
    W32(c.esp + 0x2Cu, 0x4u);  // 0046684B mov dword ptr [esp+0x2C], 0x04
    Push(c, 0x0u);  // 00466853 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00466855 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00466859 push ecx
    Push(c, c.edi);  // 0046685A push edi
    CallAt(c, R32(0x9221DCu), 0x00466861);  // 0046685B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00466861 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00466864 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 00466868 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00466871);  // 0046686C call 0x0011D640
    Push(c, 0x3F000000u);  // 00466871 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0046687B);  // 00466876 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0046687B add esp, 0x04
    Push(c, 0x7F8CC8u);  // 0046687E push 0x7F8CC8
    c.ecx = c.esp + 0x14u;  // 00466883 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046688C);  // 00466887 call 0x0011EB50
    Push(c, 0x0u);  // 0046688C push 0x00
    Push(c, 0x0u);  // 0046688E push 0x00
    Push(c, 0x0u);  // 00466890 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00466892 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00466896 push edx
    Push(c, c.ebx);  // 00466897 push ebx
    W32(c.esp + 0x38u, 0x5u);  // 00466898 mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221DCu), 0x004668A6);  // 004668A0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004668A6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004668A9 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 004668AD mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004668B6);  // 004668B1 call 0x0011D640
    Push(c, 0x3FC00000u);  // 004668B6 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004668C0);  // 004668BB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004668C0 add esp, 0x04
    Push(c, 0x7F8CC8u);  // 004668C3 push 0x7F8CC8
    c.ecx = c.esp + 0x14u;  // 004668C8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004668D1);  // 004668CC call 0x0011EB50
    Push(c, 0x0u);  // 004668D1 push 0x00
    Push(c, 0x0u);  // 004668D3 push 0x00
    Push(c, 0x0u);  // 004668D5 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004668D7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004668DB push eax
    Push(c, c.ebp);  // 004668DC push ebp
    W32(c.esp + 0x38u, 0x6u);  // 004668DD mov dword ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221DCu), 0x004668EB);  // 004668E5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004668EB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004668EE lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 004668F2 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004668FB);  // 004668F6 call 0x0011D640
    Push(c, 0x3F400000u);  // 004668FB push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x00466905);  // 00466900 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00466905 add esp, 0x04
    Push(c, 0x7F8CC8u);  // 00466908 push 0x7F8CC8
    c.ecx = c.esp + 0x18u;  // 0046690D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00466916);  // 00466911 call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 00466916 mov edx, [esp+0x18]
    Push(c, 0x0u);  // 0046691A push 0x00
    Push(c, 0x0u);  // 0046691C push 0x00
    Push(c, 0x0u);  // 0046691E push 0x00
    c.ecx = c.esp + 0x20u;  // 00466920 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00466924 push ecx
    Push(c, c.edx);  // 00466925 push edx
    W32(c.esp + 0x38u, 0x7u);  // 00466926 mov dword ptr [esp+0x38], 0x07
    CallAt(c, R32(0x9221DCu), 0x00466934);  // 0046692E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00466934 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00466937 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 0046693B mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00466944);  // 0046693F call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00466944 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00466948 pop edi
    c.esi = Pop(c);  // 00466949 pop esi
    c.ebp = Pop(c);  // 0046694A pop ebp
    c.ebx = Pop(c);  // 0046694B pop ebx
    W32(c.fs_base, c.ecx);  // 0046694C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00466953 add esp, 0x18
    return Ret(c);  // 00466956 ret
}

// BroLvl_oran_WaitTill_46AA20 (0046AA20): the texts event4_hanger4_door_1, event4_hanger4_door_2; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221C4, 0x922B20, 0x922794; an SEH frame
void BroLvl_oran_WaitTill_46AA20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046AA20 push 0xFFFFFFFF
    Push(c, 0x33F499u);  // 0046AA22 push 0x33F499
    c.eax = R32(c.fs_base);  // 0046AA27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046AA2D push eax
    W32(c.fs_base, c.esp);  // 0046AA2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 0046AA35 sub esp, 0x4C
    Push(c, c.esi);  // 0046AA38 push esi
    Push(c, c.edi);  // 0046AA39 push edi
    Push(c, 0x7F90A8u);  // 0046AA3A push 0x7F90A8
    c.ecx = c.esp + 0xCu;  // 0046AA3F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046AA48);  // 0046AA43 call 0x0011EB50
    Push(c, 0x0u);  // 0046AA48 push 0x00
    Push(c, 0x0u);  // 0046AA4A push 0x00
    Push(c, 0x0u);  // 0046AA4C push 0x00
    c.eax = c.esp + 0x14u;  // 0046AA4E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0046AA52 push 0xD786B4C
    Push(c, c.eax);  // 0046AA57 push eax
    W32(c.esp + 0x70u, 0x0u);  // 0046AA58 mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046AA66);  // 0046AA60 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046AA66 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0046AA69 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0046AA6D mov esi, eax
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0046AA6F mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046AA7C);  // 0046AA77 call 0x0011D640
    Push(c, 0x7F9090u);  // 0046AA7C push 0x7F9090
    c.ecx = c.esp + 0xCu;  // 0046AA81 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046AA8A);  // 0046AA85 call 0x0011EB50
    Push(c, 0x0u);  // 0046AA8A push 0x00
    Push(c, 0x0u);  // 0046AA8C push 0x00
    Push(c, 0x0u);  // 0046AA8E push 0x00
    c.ecx = c.esp + 0x14u;  // 0046AA90 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0046AA94 push 0xD786B4C
    Push(c, c.ecx);  // 0046AA99 push ecx
    W32(c.esp + 0x70u, 0x1u);  // 0046AA9A mov dword ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221C4u), 0x0046AAA8);  // 0046AAA2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046AAA8 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0046AAAB lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0046AAAF mov edi, eax
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0046AAB1 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046AABE);  // 0046AAB9 call 0x0011D640
    c.edx = c.esp + 0x24u;  // 0046AABE lea edx, [esp+0x24]
    Push(c, c.esi);  // 0046AAC2 push esi
    Push(c, c.edx);  // 0046AAC3 push edx
    CallAt(c, R32(0x922B20u), 0x0046AACA);  // 0046AAC4 call [0x00922B20]
    c.ecx = R32(0x921D04u);  // 0046AACA mov ecx, [0x00921D04]
    c.edx = R32(c.eax);  // 0046AAD0 mov edx, [eax]
    c.ecx = c.ecx + 0x964u;  // 0046AAD2 add ecx, 0x964
    W32(c.ecx, c.edx);  // 0046AAD8 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0046AADA mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0046AADD mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 0046AAE0 mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 0046AAE3 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x2Cu;  // 0046AAE6 lea ecx, [esp+0x2C]
    Push(c, c.edi);  // 0046AAEA push edi
    Push(c, c.ecx);  // 0046AAEB push ecx
    CallAt(c, R32(0x922B20u), 0x0046AAF2);  // 0046AAEC call [0x00922B20]
    c.edx = R32(0x921D04u);  // 0046AAF2 mov edx, [0x00921D04]
    c.ecx = R32(c.eax);  // 0046AAF8 mov ecx, [eax]
    c.edx = c.edx + 0x924u;  // 0046AAFA add edx, 0x924
    W32(c.edx, c.ecx);  // 0046AB00 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0046AB02 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0046AB05 mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 0046AB08 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 0046AB0B lea ecx, [esp+0x34]
    Push(c, c.esi);  // 0046AB0F push esi
    Push(c, c.ecx);  // 0046AB10 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0046AB11 mov [edx+0x08], eax
    CallAt(c, R32(0x922B20u), 0x0046AB1A);  // 0046AB14 call [0x00922B20]
    c.edx = R32(c.eax);  // 0046AB1A mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0046AB1C mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0046AB20 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0046AB23 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0046AB27 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0046AB2A lea eax, [esp+0x54]
    Push(c, c.edi);  // 0046AB2E push edi
    Push(c, c.eax);  // 0046AB2F push eax
    W32(c.esp + 0x58u, c.edx);  // 0046AB30 mov [esp+0x58], edx
    CallAt(c, R32(0x922B20u), 0x0046AB3A);  // 0046AB34 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046AB3A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0046AB3C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0046AB3F mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 0046AB42 mov [esp+0x44], ecx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0046AB46 movss xmm0, dword ptr [esp+0x44]
    W32(c.esp + 0x48u, c.edx);  // 0046AB4C mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0046AB50 mov [esp+0x4C], eax
    c.ecx = c.esp + 0x5Cu;  // 0046AB54 lea ecx, [esp+0x5C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0046AB58 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0046AB5E movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 0046AB66 push edi
    Push(c, c.ecx);  // 0046AB67 push ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0046AB68 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0046AB6E movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0046AB74 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0046AB7A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0046AB80 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0046AB86 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922B20u), 0x0046AB92);  // 0046AB8C call [0x00922B20]
    c.edx = R32(c.eax);  // 0046AB92 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0046AB94 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 0046AB97 mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x8u);  // 0046AB9B mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0046AB9E movss xmm2, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x83EF08u);  // 0046ABA4 subss xmm2, [0x0083EF08]
    W32(c.esp + 0x50u, c.ecx);  // 0046ABAC mov [esp+0x50], ecx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0046ABB0 movss xmm1, dword ptr [esp+0x50]
    W32(c.esp + 0x54u, c.edx);  // 0046ABB6 mov [esp+0x54], edx
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0046ABBA movss xmm0, dword ptr [esp+0x54]
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 0046ABC0 movss [esp+0x4C], xmm2
    c.eax = R32(c.esp + 0x4Cu);  // 0046ABC6 mov eax, [esp+0x4C]
    W32(c.esp + 0x40u, c.eax);  // 0046ABCA mov [esp+0x40], eax
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0046ABCE movss [esp+0x50], xmm1
    c.ecx = R32(c.esp + 0x50u);  // 0046ABD4 mov ecx, [esp+0x50]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0046ABD8 movss [esp+0x54], xmm0
    c.edx = R32(c.esp + 0x54u);  // 0046ABDE mov edx, [esp+0x54]
    c.eax = c.esp + 0x70u;  // 0046ABE2 lea eax, [esp+0x70]
    Push(c, c.esi);  // 0046ABE6 push esi
    Push(c, c.eax);  // 0046ABE7 push eax
    W32(c.esp + 0x4Cu, c.ecx);  // 0046ABE8 mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 0046ABEC mov [esp+0x50], edx
    CallAt(c, R32(0x922B20u), 0x0046ABF6);  // 0046ABF0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046ABF6 mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0046ABF8 movss xmm0, dword ptr [esp+0x48]
    Push(c, 0x0u);  // 0046ABFE push 0x00
    W32(c.esp + 0x40u, c.ecx);  // 0046AC00 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0046AC04 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 0046AC07 push 0x00
    Push(c, 0x3DCCCCCDu);  // 0046AC09 push 0x3DCCCCCD
    c.ecx = c.esp + 0x6Cu;  // 0046AC0E lea ecx, [esp+0x6C]
    W32(c.esp + 0x4Cu, c.edx);  // 0046AC12 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0046AC16 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0046AC19 push ecx
    Push(c, c.esi);  // 0046AC1A push esi
    W32(c.esp + 0x58u, c.eax);  // 0046AC1B mov [esp+0x58], eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0046AC1F movss [esp+0x50], xmm0
    CallAt(c, R32(0x922794u), 0x0046AC2B);  // 0046AC25 call [0x00922794]
    c.esp = c.esp + 0x44u;  // 0046AC2B add esp, 0x44
    c.eax = 0x2A63B2D6u;  // 0046AC2E mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0046AC33 push eax
    Push(c, c.ecx);  // 0046AC34 push ecx
    c.eax = c.esp;  // 0046AC35 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0046AC37 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0046AC3B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046AC42);  // 0046AC3D call 0x0011E570
    Push(c, 0x0u);  // 0046AC42 push 0x00
    Push(c, 0x0u);  // 0046AC44 push 0x00
    Push(c, 0x3DCCCCCDu);  // 0046AC46 push 0x3DCCCCCD
    c.edx = c.esp + 0x20u;  // 0046AC4B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0046AC4F push edx
    Push(c, c.esi);  // 0046AC50 push esi
    CallAt(c, R32(0x922794u), 0x0046AC57);  // 0046AC51 call [0x00922794]
    Push(c, 0x0u);  // 0046AC57 push 0x00
    Push(c, 0x0u);  // 0046AC59 push 0x00
    Push(c, 0x3DCCCCCDu);  // 0046AC5B push 0x3DCCCCCD
    c.eax = c.esp + 0x40u;  // 0046AC60 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0046AC64 push eax
    Push(c, c.edi);  // 0046AC65 push edi
    CallAt(c, R32(0x922794u), 0x0046AC6C);  // 0046AC66 call [0x00922794]
    c.esp = c.esp + 0x30u;  // 0046AC6C add esp, 0x30
    c.eax = 0x2A63B2D6u;  // 0046AC6F mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0046AC74 push eax
    Push(c, c.ecx);  // 0046AC75 push ecx
    c.eax = c.esp;  // 0046AC76 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0046AC78 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0046AC7C mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046AC83);  // 0046AC7E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046AC83 add esp, 0x08
    c.ecx = R32(c.esp + 0x54u);  // 0046AC86 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 0046AC8A pop edi
    W32(c.fs_base, c.ecx);  // 0046AC8B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046AC92 pop esi
    c.esp = c.esp + 0x58u;  // 0046AC93 add esp, 0x58
    return Ret(c);  // 0046AC96 ret
}

// BroLvl_oran_WaitFrames_46C3F0 (0046C3F0): the texts script_origin; calls Scr_WaitFrames, ScrField_vehicletype, Scr_HashScriptString, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x9221A4, 0x922188, 0x9228D0, 0x922BA0, 0x922290, 0x922B20, 0x9222F0, 0x9224FC, 0x9228CC, 0x922540; an SEH frame
void BroLvl_oran_WaitFrames_46C3F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0046C3F0 push 0xFFFFFFFF
    Push(c, 0x33F643u);  // 0046C3F2 push 0x33F643
    c.eax = R32(c.fs_base);  // 0046C3F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046C3FD push eax
    W32(c.fs_base, c.esp);  // 0046C3FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 0046C405 sub esp, 0x68
    Push(c, c.esi);  // 0046C408 push esi
    c.esi = R32(c.esp + 0x7Cu);  // 0046C409 mov esi, [esp+0x7C]
    Push(c, c.edi);  // 0046C40D push edi
    Push(c, 0x4C0A2EB4u);  // 0046C40E push 0x4C0A2EB4
    Push(c, c.esi);  // 0046C413 push esi
    CallAt(c, R32(0x9221A4u), 0x0046C41A);  // 0046C414 call [0x009221A4]
    Push(c, 0x0u);  // 0046C41A push 0x00
    CallAt(c, 0x0011E540, 0x0046C421);  // 0046C41C call 0x0011E540
    Push(c, 0x6730AE8u);  // 0046C421 push 0x6730AE8
    Push(c, c.esi);  // 0046C426 push esi
    CallAt(c, R32(0x922188u), 0x0046C42D);  // 0046C427 call [0x00922188]
    Push(c, 0x7FF9EBA9u);  // 0046C42D push 0x7FF9EBA9
    Push(c, c.esi);  // 0046C432 push esi
    CallAt(c, R32(0x9221A4u), 0x0046C439);  // 0046C433 call [0x009221A4]
    Push(c, c.esi);  // 0046C439 push esi
    CallAt(c, R32(0x9228D0u), 0x0046C440);  // 0046C43A call [0x009228D0]
    LoadSS(c, 0, R32(0x922EB8u));  // 0046C440 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x1Cu;  // 0046C448 add esp, 0x1C
    c.eax = c.esp;  // 0046C44B mov eax, esp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0046C44D movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0046C453 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0046C459 movss [esp+0x1C], xmm0
    W32(c.esp + 0x84u, c.esp);  // 0046C45F mov [esp+0x84], esp
    W32(c.eax, c.esi);  // 0046C466 mov [eax], esi
    CallAt(c, 0x0018EC80, 0x0046C46D);  // 0046C468 call 0x0018EC80
    Push(c, c.eax);  // 0046C46D push eax
    c.eax = c.esp + 0x10u;  // 0046C46E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0046C472 push eax
    CallAt(c, 0x0011D8B0, 0x0046C478);  // 0046C473 call 0x0011D8B0
    c.eax = R32(c.esp + 0x14u);  // 0046C478 mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 0046C47C add esp, 0x0C
    ua = c.eax; ub = 0x27EB354Du;
    Push(c, c.esi);  // 0046C484 push esi
    if (ua == ub) {  // 0046C485 jnz 0x0046C4DE
        c.ecx = c.esp + 0x5Cu;  // 0046C487 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0046C48B push ecx
        CallAt(c, R32(0x922BA0u), 0x0046C492);  // 0046C48C call [0x00922BA0]
        c.edx = R32(c.eax);  // 0046C492 mov edx, [eax]
        LoadSS(c, 0, R32(0x922EB8u));  // 0046C494 movss xmm0, dword ptr [0x00922EB8]
        W32(c.esp + 0x3Cu, c.edx);  // 0046C49C mov [esp+0x3C], edx
        c.ecx = R32(c.eax + 0x4u);  // 0046C4A0 mov ecx, [eax+0x04]
        W32(c.esp + 0x40u, c.ecx);  // 0046C4A3 mov [esp+0x40], ecx
        c.edx = R32(c.eax + 0x8u);  // 0046C4A7 mov edx, [eax+0x08]
        c.eax = c.esp + 0x3Cu;  // 0046C4AA lea eax, [esp+0x3C]
        Push(c, c.eax);  // 0046C4AE push eax
        c.ecx = c.esp + 0x28u;  // 0046C4AF lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0046C4B3 push ecx
        W32(c.esp + 0x4Cu, c.edx);  // 0046C4B4 mov [esp+0x4C], edx
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0046C4B8 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0046C4BE movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0046C4C4 movss [esp+0x34], xmm0
        CallAt(c, R32(0x922290u), 0x0046C4D0);  // 0046C4CA call [0x00922290]
        c.edx = R32(c.esp + 0x2Cu);  // 0046C4D0 mov edx, [esp+0x2C]
        W32(c.esp + 0x38u, c.edx);  // 0046C4D4 mov [esp+0x38], edx
        c.edx = c.esp + 0x74u;  // 0046C4D8 lea edx, [esp+0x74]
        goto loc_0046C533;  // 0046C4DC jmp 0x0046C533
    }
    c.ecx = c.esp + 0x68u;  // 0046C4DE lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0046C4E2 push ecx
    CallAt(c, R32(0x922BA0u), 0x0046C4E9);  // 0046C4E3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0046C4E9 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0046C4EB movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x3Cu, c.edx);  // 0046C4F3 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0046C4F7 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0046C4FA mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0046C4FE mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 0046C501 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0046C505 push eax
    c.ecx = c.esp + 0x28u;  // 0046C506 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0046C50A push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0046C50B mov [esp+0x4C], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0046C50F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0046C515 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0046C51B movss [esp+0x34], xmm0
    CallAt(c, R32(0x922290u), 0x0046C527);  // 0046C521 call [0x00922290]
    c.edx = R32(c.esp + 0x2Cu);  // 0046C527 mov edx, [esp+0x2C]
    W32(c.esp + 0x38u, c.edx);  // 0046C52B mov [esp+0x38], edx
    c.edx = c.esp + 0x68u;  // 0046C52F lea edx, [esp+0x68]
loc_0046C533:
    c.ecx = R32(c.esp + 0x34u);  // 0046C533 mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(0x83EBECu));  // 0046C537 movss xmm0, dword ptr [0x0083EBEC]
    c.eax = R32(c.esp + 0x30u);  // 0046C53F mov eax, [esp+0x30]
    W32(c.esp + 0x40u, c.ecx);  // 0046C543 mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0046C547 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0046C54D mulss xmm1, xmm0
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0046C551 movss [esp+0x90], xmm1
    W32(c.esp + 0x3Cu, c.eax);  // 0046C55A mov [esp+0x3C], eax
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0046C55E movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0046C564 mulss xmm1, xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0046C568 movss [esp+0x1C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0046C56E movss xmm1, dword ptr [esp+0x38]
    Push(c, c.esi);  // 0046C574 push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0046C575 mulss xmm1, xmm0
    Push(c, c.edx);  // 0046C579 push edx
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 0046C57A movss [esp+0x64], xmm1
    CallAt(c, R32(0x922B20u), 0x0046C586);  // 0046C580 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046C586 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0046C588 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0046C58B mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 0046C58E mov [esp+0x40], ecx
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0046C592 movss xmm2, dword ptr [esp+0x40]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x64u));  // 0046C598 addss xmm2, [esp+0x64]
    W32(c.esp + 0x44u, c.edx);  // 0046C59E mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0046C5A2 movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 0046C5A8 addss xmm1, [esp+0x24]
    W32(c.esp + 0x48u, c.eax);  // 0046C5AE mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0046C5B2 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x98u));  // 0046C5B8 addss xmm0, [esp+0x98]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0046C5C1 movss [esp+0x40], xmm2
    c.ecx = R32(c.esp + 0x40u);  // 0046C5C7 mov ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0046C5CB movss [esp+0x44], xmm1
    c.edx = R32(c.esp + 0x44u);  // 0046C5D1 mov edx, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0046C5D5 movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 0046C5DB mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 0046C5DF add esp, 0x18
    W32(c.esp + 0x10u, c.ecx);  // 0046C5E2 mov [esp+0x10], ecx
    Push(c, 0x83AB88u);  // 0046C5E6 push 0x83AB88
    c.ecx = c.esp + 0x84u;  // 0046C5EB lea ecx, [esp+0x84]
    W32(c.esp + 0x18u, c.edx);  // 0046C5F2 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 0046C5F6 mov [esp+0x1C], eax
    CallAt(c, 0x0011EB50, 0x0046C5FF);  // 0046C5FA call 0x0011EB50
    Push(c, 0x0u);  // 0046C5FF push 0x00
    c.ecx = c.esp + 0x14u;  // 0046C601 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0046C605 push ecx
    c.edx = c.esp + 0x88u;  // 0046C606 lea edx, [esp+0x88]
    Push(c, c.edx);  // 0046C60D push edx
    W32(c.esp + 0x84u, 0x0u);  // 0046C60E mov dword ptr [esp+0x84], 0x00
    CallAt(c, R32(0x9222F0u), 0x0046C61F);  // 0046C619 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0046C61F add esp, 0x0C
    c.ecx = c.esp + 0x80u;  // 0046C622 lea ecx, [esp+0x80]
    c.edi = c.eax;  // 0046C629 mov edi, eax
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0046C62B mov dword ptr [esp+0x78], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046C638);  // 0046C633 call 0x0011D640
    Push(c, c.esi);  // 0046C638 push esi
    Push(c, c.edi);  // 0046C639 push edi
    CallAt(c, R32(0x9224FCu), 0x0046C640);  // 0046C63A call [0x009224FC]
    c.xmm[0] = X86Xmm{};  // 0046C640 xorps xmm0, xmm0
    c.eax = c.esp + 0x48u;  // 0046C643 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0046C647 push eax
    Push(c, c.edi);  // 0046C648 push edi
    Push(c, c.esi);  // 0046C649 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0046C64A movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0046C650 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0046C656 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9228CCu), 0x0046C662);  // 0046C65C call [0x009228CC]
    c.esp = c.esp + 0x14u;  // 0046C662 add esp, 0x14
    c.eax = 0x3D70A110u;  // 0046C665 mov eax, 0x3D70A110
    Push(c, c.eax);  // 0046C66A push eax
    Push(c, c.ecx);  // 0046C66B push ecx
    c.eax = c.esp;  // 0046C66C mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 0046C66E mov [esp+0x88], esp
    W32(c.eax, c.esi);  // 0046C675 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046C67C);  // 0046C677 call 0x0011E570
    Push(c, c.esi);  // 0046C67C push esi
    CallAt(c, R32(0x9228D0u), 0x0046C683);  // 0046C67D call [0x009228D0]
    Push(c, 0x3DCCCCCDu);  // 0046C683 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0046C68D);  // 0046C688 call 0x0011E4F0
    Push(c, c.edi);  // 0046C68D push edi
    CallAt(c, R32(0x922540u), 0x0046C694);  // 0046C68E call [0x00922540]
    c.ecx = R32(c.esp + 0x84u);  // 0046C694 mov ecx, [esp+0x84]
    c.esp = c.esp + 0x14u;  // 0046C69B add esp, 0x14
    c.edi = Pop(c);  // 0046C69E pop edi
    W32(c.fs_base, c.ecx);  // 0046C69F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046C6A6 pop esi
    c.esp = c.esp + 0x74u;  // 0046C6A7 add esp, 0x74
    return Ret(c);  // 0046C6AA ret
}

// BroLvl_oran_WaitTillLoop_46E850 (0046E850): the texts targetname; calls ScrField_IsSet_C3F4BDFC, ScrField_Default_C3F4BDFC, BroLvl_oran_TurnAnims, ScrField_Default_EDC6DDD3, ScrHandle_GetString2AE8, ScriptString_Release, ScriptString_FromText, Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x9221A0, 0x92219C, 0x9221D0, 0x922888; a loop; an SEH frame
void BroLvl_oran_WaitTillLoop_46E850(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0046E850 push 0xFFFFFFFF
    Push(c, 0x33F935u);  // 0046E852 push 0x33F935
    c.eax = R32(c.fs_base);  // 0046E857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046E85D push eax
    W32(c.fs_base, c.esp);  // 0046E85E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0046E865 sub esp, 0x10
    Push(c, c.ebx);  // 0046E868 push ebx
    Push(c, c.ebp);  // 0046E869 push ebp
    Push(c, c.esi);  // 0046E86A push esi
    c.esi = R32(c.esp + 0x2Cu);  // 0046E86B mov esi, [esp+0x2C]
    Push(c, c.edi);  // 0046E86F push edi
    Push(c, 0x6730AE8u);  // 0046E870 push 0x6730AE8
    Push(c, c.esi);  // 0046E875 push esi
    CallAt(c, R32(0x922188u), 0x0046E87C);  // 0046E876 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0046E87C add esp, 0x04
    c.eax = c.esp;  // 0046E87F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0046E881 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0046E885 mov [eax], esi
    c.eax = c.esp + 0x34u;  // 0046E887 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0046E88B push eax
    CallAt(c, 0x0012B7D0, 0x0046E891);  // 0046E88C call 0x0012B7D0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0046E891 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0046E893 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0046E898 jz 0x0046E8B4
        Push(c, c.ecx);  // 0046E89A push ecx
        c.eax = c.esp;  // 0046E89B mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0046E89D mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 0046E8A1 mov [eax], esi
        CallAt(c, 0x0012B790, 0x0046E8A8);  // 0046E8A3 call 0x0012B790
        c.eax = R32(c.eax);  // 0046E8A8 mov eax, [eax]
        Push(c, c.eax);  // 0046E8AA push eax
        CallAt(c, R32(0x9221A0u), 0x0046E8B1);  // 0046E8AB call [0x009221A0]
        c.esp = c.esp + 0x8u;  // 0046E8B1 add esp, 0x08
    }
    Push(c, c.ecx);  // 0046E8B4 push ecx
    c.eax = c.esp;  // 0046E8B5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0046E8B7 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0046E8BB mov [eax], esi
    CallAt(c, 0x0012B790, 0x0046E8C2);  // 0046E8BD call 0x0012B790
    c.edi = c.eax;  // 0046E8C2 mov edi, eax
    CallAt(c, R32(0x92219Cu), 0x0046E8CA);  // 0046E8C4 call [0x0092219C]
    W32(c.edi, c.eax);  // 0046E8CA mov [edi], eax
    c.eax = c.esp;  // 0046E8CC mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0046E8CE mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0046E8D2 mov [eax], esi
    CallAt(c, 0x00466A20, 0x0046E8D9);  // 0046E8D4 call 0x00466A20
    c.ecx = c.esp + 0x34u;  // 0046E8D9 lea ecx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0046E8DD add esp, 0x04
    Push(c, c.ecx);  // 0046E8E0 push ecx
    Push(c, c.ecx);  // 0046E8E1 push ecx
    c.eax = c.esp;  // 0046E8E2 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0046E8E4 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0046E8E8 mov [eax], esi
    CallAt(c, 0x0012C270, 0x0046E8EF);  // 0046E8EA call 0x0012C270
    c.esp = c.esp + 0x4u;  // 0046E8EF add esp, 0x04
    c.ecx = c.eax;  // 0046E8F2 mov ecx, eax
    CallAt(c, 0x00119BE0, 0x0046E8F9);  // 0046E8F4 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x30u;  // 0046E8FC lea ecx, [esp+0x30]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0046E900 setz bl
    CallAt(c, 0x0011D640, 0x0046E908);  // 0046E903 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0046EA91;  // 0046E90A jnz 0x0046EA91
    Push(c, 0x82DDA8u);  // 0046E910 push 0x82DDA8
    c.ecx = c.esp + 0x34u;  // 0046E915 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0046E91E);  // 0046E919 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0046E91E lea edx, [esp+0x14]
    Push(c, c.edx);  // 0046E922 push edx
    Push(c, c.ecx);  // 0046E923 push ecx
    c.eax = c.esp;  // 0046E924 mov eax, esp
    W32(c.esp + 0x30u, 0x0u);  // 0046E926 mov dword ptr [esp+0x30], 0x00
    W32(c.esp + 0x24u, c.esp);  // 0046E92E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0046E932 mov [eax], esi
    CallAt(c, 0x0012C270, 0x0046E939);  // 0046E934 call 0x0012C270
    c.esp = c.esp + 0x4u;  // 0046E939 add esp, 0x04
    c.ecx = c.eax;  // 0046E93C mov ecx, eax
    CallAt(c, 0x00119BE0, 0x0046E943);  // 0046E93E call 0x00119BE0
    Push(c, 0x0u);  // 0046E943 push 0x00
    Push(c, 0x0u);  // 0046E945 push 0x00
    c.ecx = c.esp + 0x38u;  // 0046E947 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0046E94B push ecx
    Push(c, c.eax);  // 0046E94C push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0046E94D mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221D0u), 0x0046E958);  // 0046E952 call [0x009221D0]
    c.esp = c.esp + 0xCu;  // 0046E958 add esp, 0x0C
    c.edi = c.eax;  // 0046E95B mov edi, eax
    c.eax = c.esp;  // 0046E95D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0046E95F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0046E963 mov [eax], esi
    CallAt(c, 0x0012C270, 0x0046E96A);  // 0046E965 call 0x0012C270
    c.esp = c.esp + 0x4u;  // 0046E96A add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0046E96D lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 0046E971 mov [eax], edi
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0046E973 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0046E97C);  // 0046E977 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 0046E97C lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0046E980 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046E98D);  // 0046E988 call 0x0011D640
    c.ebp = 0x1EAC1477u;  // 0046E98D mov ebp, 0x1EAC1477
loc_0046E992:
    Push(c, c.ecx);  // 0046E992 push ecx
    c.eax = c.esp;  // 0046E993 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0046E995 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0046E999 mov [eax], esi
    CallAt(c, 0x0012C270, 0x0046E9A0);  // 0046E99B call 0x0012C270
    Push(c, c.eax);  // 0046E9A0 push eax
    Push(c, c.esi);  // 0046E9A1 push esi
    CallAt(c, R32(0x922888u), 0x0046E9A8);  // 0046E9A2 call [0x00922888]
    c.esp = c.esp + 0xCu;  // 0046E9A8 add esp, 0x0C
    Push(c, c.ebp);  // 0046E9AB push ebp
    Push(c, c.ecx);  // 0046E9AC push ecx
    c.eax = c.esp;  // 0046E9AD mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0046E9AF mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0046E9B3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046E9BA);  // 0046E9B5 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0046E9BA add esp, 0x04
    c.eax = c.esp;  // 0046E9BD mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0046E9BF mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0046E9C3 mov [eax], esi
    CallAt(c, 0x00466A20, 0x0046E9CA);  // 0046E9C5 call 0x00466A20
    c.esp = c.esp + 0x4u;  // 0046E9CA add esp, 0x04
    c.edx = c.esp + 0x30u;  // 0046E9CD lea edx, [esp+0x30]
    Push(c, c.edx);  // 0046E9D1 push edx
    Push(c, c.ecx);  // 0046E9D2 push ecx
    c.eax = c.esp;  // 0046E9D3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0046E9D5 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0046E9D9 mov [eax], esi
    CallAt(c, 0x0012C270, 0x0046E9E0);  // 0046E9DB call 0x0012C270
    c.esp = c.esp + 0x4u;  // 0046E9E0 add esp, 0x04
    c.ecx = c.eax;  // 0046E9E3 mov ecx, eax
    CallAt(c, 0x00119BE0, 0x0046E9EA);  // 0046E9E5 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x30u;  // 0046E9ED lea ecx, [esp+0x30]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0046E9F1 setz bl
    CallAt(c, 0x0011D640, 0x0046E9F9);  // 0046E9F4 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0046EA91;  // 0046E9FB jnz 0x0046EA91
    Push(c, 0x82DDA8u);  // 0046EA01 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0046EA06 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046EA0F);  // 0046EA0A call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0046EA0F lea eax, [esp+0x18]
    Push(c, c.eax);  // 0046EA13 push eax
    Push(c, c.ecx);  // 0046EA14 push ecx
    c.eax = c.esp;  // 0046EA15 mov eax, esp
    W32(c.esp + 0x30u, 0x2u);  // 0046EA17 mov dword ptr [esp+0x30], 0x02
    W32(c.esp + 0x24u, c.esp);  // 0046EA1F mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0046EA23 mov [eax], esi
    CallAt(c, 0x0012C270, 0x0046EA2A);  // 0046EA25 call 0x0012C270
    c.esp = c.esp + 0x4u;  // 0046EA2A add esp, 0x04
    c.ecx = c.eax;  // 0046EA2D mov ecx, eax
    CallAt(c, 0x00119BE0, 0x0046EA34);  // 0046EA2F call 0x00119BE0
    Push(c, 0x0u);  // 0046EA34 push 0x00
    Push(c, 0x0u);  // 0046EA36 push 0x00
    c.ecx = c.esp + 0x18u;  // 0046EA38 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0046EA3C push ecx
    Push(c, c.eax);  // 0046EA3D push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0046EA3E mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221D0u), 0x0046EA49);  // 0046EA43 call [0x009221D0]
    c.esp = c.esp + 0xCu;  // 0046EA49 add esp, 0x0C
    c.edi = c.eax;  // 0046EA4C mov edi, eax
    c.eax = c.esp;  // 0046EA4E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0046EA50 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0046EA54 mov [eax], esi
    CallAt(c, 0x0012C270, 0x0046EA5B);  // 0046EA56 call 0x0012C270
    c.esp = c.esp + 0x4u;  // 0046EA5B add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 0046EA5E lea ecx, [esp+0x18]
    W32(c.eax, c.edi);  // 0046EA62 mov [eax], edi
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 0046EA64 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x0046EA6E);  // 0046EA69 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0046EA6E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0046EA72 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046EA7F);  // 0046EA7A call 0x0011D640
    Push(c, 0x3D4CCCCDu);  // 0046EA7F push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0046EA89);  // 0046EA84 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0046EA89 add esp, 0x04
    goto loc_0046E992;  // 0046EA8C jmp 0x0046E992
loc_0046EA91:
    c.ecx = R32(c.esp + 0x20u);  // 0046EA91 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0046EA95 pop edi
    c.esi = Pop(c);  // 0046EA96 pop esi
    c.ebp = Pop(c);  // 0046EA97 pop ebp
    W32(c.fs_base, c.ecx);  // 0046EA98 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0046EA9F pop ebx
    c.esp = c.esp + 0x1Cu;  // 0046EAA0 add esp, 0x1C
    return Ret(c);  // 0046EAA3 ret
}

// BroLvl_oran_WaitLoop_473ADA (00473ADA): a piece of FUN_00473a20 (+0xBA); the texts red_shirt; calls DynArray_Resize, Scr_Wait, ScriptString_FromText, BroLvl_oran_SpawnSquadMember, FUN_001bc150; the script interface's 0x922214, 0x922210; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitLoop_473ADA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 00473ADA lea ebx, [ebx]
loc_00473AE0:
    c.eax = R32(0x921D04u);  // 00473AE0 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x94Cu);  // 00473AE5 mov ecx, [eax+0x94C]
    Push(c, c.ecx);  // 00473AEB push ecx
    CallAt(c, R32(0x922214u), 0x00473AF2);  // 00473AEC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473AF2 add esp, 0x04
    if (c.eax == 0) goto loc_00473CE9;  // 00473AF7 jz 0x00473CE9
    c.ebx = R32(0x921D04u);  // 00473AFD mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x8D0u);  // 00473B03 mov eax, [ebx+0x8D0]
    c.edx = 0u;  // 00473B09 xor edx, edx
    c.esi = 0u;  // 00473B0B xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00473B0F setnle dl
    c.eax = c.edx;  // 00473B12 mov eax, edx
    if (c.eax == 0) goto loc_00473CE9;  // 00473B16 jz 0x00473CE9
    c.esp = c.esp;  // 00473B1C lea esp, [esp]
loc_00473B20:
    c.eax = R32(c.ebx + 0x8D0u);  // 00473B20 mov eax, [ebx+0x8D0]
    c.ebx = c.ebx + 0x8C8u;  // 00473B26 add ebx, 0x8C8
    if (c.esi >= c.eax) {  // 00473B2E jb 0x00473B3F
        c.eax = c.esi + 0x1u;  // 00473B30 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00473B33 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00473B36 push ecx
        Push(c, c.eax);  // 00473B37 push eax
        c.ecx = c.ebx;  // 00473B38 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00473B3F);  // 00473B3A call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00473B3F mov eax, [ebx]
    c.edi = c.esi * 4;  // 00473B41 lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 00473B48 add eax, edi
    c.eax = R32(c.eax);  // 00473B4A mov eax, [eax]
    Push(c, c.eax);  // 00473B4C push eax
    CallAt(c, R32(0x922210u), 0x00473B53);  // 00473B4D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00473B53 add esp, 0x04
    if (c.eax != 0) {  // 00473B58 jz 0x00473B93
        c.ebx = R32(0x921D04u);  // 00473B5A mov ebx, [0x00921D04]
        c.eax = R32(c.ebx + 0x8D0u);  // 00473B60 mov eax, [ebx+0x8D0]
        c.ebx = c.ebx + 0x8C8u;  // 00473B66 add ebx, 0x8C8
        if (c.esi >= c.eax) {  // 00473B6E jb 0x00473B7F
            c.eax = c.esi + 0x1u;  // 00473B70 lea eax, [esi+0x01]
            c.edx = c.eax + 0x3u;  // 00473B73 lea edx, [eax+0x03]
            Push(c, c.edx);  // 00473B76 push edx
            Push(c, c.eax);  // 00473B77 push eax
            c.ecx = c.ebx;  // 00473B78 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x00473B7F);  // 00473B7A call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 00473B7F mov eax, [ebx]
        c.eax = c.eax + c.edi;  // 00473B81 add eax, edi
        c.eax = R32(c.eax);  // 00473B83 mov eax, [eax]
        Push(c, c.eax);  // 00473B85 push eax
        CallAt(c, R32(0x922214u), 0x00473B8C);  // 00473B86 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 00473B8C add esp, 0x04
        if (c.eax != 0) goto loc_00473BEE;  // 00473B91 jnz 0x00473BEE
    }
    c.ebx = R32(0x921D04u);  // 00473B93 mov ebx, [0x00921D04]
    if (int32_t(c.esi) < int32_t(R32(c.ebx + 0x980u))) goto loc_00473C15;  // 00473B9F jl 0x00473C15
    c.ecx = R32(c.ebx + 0x8D0u);  // 00473BA1 mov ecx, [ebx+0x8D0]
    ua = c.esi; ub = c.ecx;
    c.edi = c.ebx + 0x8D0u;  // 00473BA9 lea edi, [ebx+0x8D0]
    c.edx = c.esi;  // 00473BAF mov edx, esi
    if (ua >= ub) goto loc_00473BF4;  // 00473BB1 jnb 0x00473BF4
    c.eax = R32(c.ebx + 0x8C8u);  // 00473BB3 mov eax, [ebx+0x8C8]
    c.ecx = c.eax + c.ecx * 4;  // 00473BB9 lea ecx, [eax+ecx*4]
    if (c.eax == c.ecx) goto loc_00473BF4;  // 00473BBE jz 0x00473BF4
loc_00473BC0:
    if (c.edx != 0) {  // 00473BC2 jz 0x00473BCE
        c.eax = c.eax + 0x4u;  // 00473BC4 add eax, 0x04
        c.edx = c.edx - 1u;  // 00473BC7 dec edx
        if (c.eax != c.ecx) goto loc_00473BC0;  // 00473BCA jnz 0x00473BC0
        goto loc_00473BF4;  // 00473BCC jmp 0x00473BF4
    }
    if (c.eax == c.ecx) goto loc_00473BF4;  // 00473BD0 jz 0x00473BF4
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 00473BD2 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_00473BEC;  // 00473BD7 jz 0x00473BEC
    c.esp = c.esp;  // 00473BD9 lea esp, [esp]
loc_00473BE0:
    c.edx = R32(c.eax + 0x4u);  // 00473BE0 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 00473BE3 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 00473BE5 add eax, 0x04
    if (c.eax != c.ecx) goto loc_00473BE0;  // 00473BEA jnz 0x00473BE0
loc_00473BEC:
    W32(c.edi, R32(c.edi) - 1u);  // 00473BEC dec [edi]
loc_00473BEE:
    c.ebx = R32(0x921D04u);  // 00473BEE mov ebx, [0x00921D04]
loc_00473BF4:
    c.eax = R32(c.ebx + 0x8D0u);  // 00473BF4 mov eax, [ebx+0x8D0]
    c.esi = c.esi + 1u;  // 00473BFA inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00473B20;  // 00473BFD jl 0x00473B20
    Push(c, 0x40000000u);  // 00473C03 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00473C0D);  // 00473C08 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00473C0D add esp, 0x04
    goto loc_00473AE0;  // 00473C10 jmp 0x00473AE0
loc_00473C15:
    Push(c, c.ecx);  // 00473C15 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00473C16 mov [esp+0x14], esp
    c.eax = c.esp;  // 00473C1A mov eax, esp
    Push(c, c.ecx);  // 00473C1C push ecx
    c.ecx = c.esp;  // 00473C1D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00473C1F mov [esp+0x18], esp
    Push(c, 0x7F9690u);  // 00473C23 push 0x7F9690
    W8(c.eax, uint8_t(0x1u));  // 00473C28 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00473C30);  // 00473C2B call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00473C30 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00473C34 push eax
    CallAt(c, 0x00473A20, 0x00473C3A);  // 00473C35 call 0x00473A20
    c.edi = R32(0x921D04u);  // 00473C3A mov edi, [0x00921D04]
    c.edi = c.edi + 0x8C8u;  // 00473C40 add edi, 0x8C8
    c.ebp = c.eax;  // 00473C46 mov ebp, eax
    c.eax = R32(c.edi + 0x8u);  // 00473C48 mov eax, [edi+0x08]
    c.esp = c.esp + 0xCu;  // 00473C4B add esp, 0x0C
    if (c.esi >= c.eax) {  // 00473C50 jb 0x00473C61
        c.ecx = c.esi + 0x4u;  // 00473C52 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00473C55 push ecx
        c.edx = c.esi + 0x1u;  // 00473C56 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00473C59 push edx
        c.ecx = c.edi;  // 00473C5A mov ecx, edi
        CallAt(c, 0x00015A90, 0x00473C61);  // 00473C5C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00473C61 mov eax, [edi]
    c.ecx = R32(c.ebp);  // 00473C63 mov ecx, [ebp]
    c.ebx = c.esi * 4;  // 00473C66 lea ebx, [esi*4]
    c.eax = c.eax + c.ebx;  // 00473C6D add eax, ebx
    W32(c.eax, c.ecx);  // 00473C6F mov [eax], ecx
    c.edi = R32(0x921D04u);  // 00473C71 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 00473C77 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 00473C7D add edi, 0x8C8
    if (c.esi >= c.eax) {  // 00473C85 jb 0x00473C96
        c.edx = c.esi + 0x4u;  // 00473C87 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00473C8A push edx
        c.eax = c.esi + 0x1u;  // 00473C8B lea eax, [esi+0x01]
        Push(c, c.eax);  // 00473C8E push eax
        c.ecx = c.edi;  // 00473C8F mov ecx, edi
        CallAt(c, 0x00015A90, 0x00473C96);  // 00473C91 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00473C96 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00473C98 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00473C9B add eax, ebx
    Push(c, c.ecx);  // 00473C9D push ecx
    CallAt(c, R32(0x922214u), 0x00473CA4);  // 00473C9E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473CA4 add esp, 0x04
    if (c.eax == 0) goto loc_00473CE9;  // 00473CA9 jz 0x00473CE9
    c.eax = R32(0x921D04u);  // 00473CAB mov eax, [0x00921D04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x15Cu)));  // 00473CB0 mov cl, byte ptr [eax+0x15C]
    if ((c.ecx & 0xFF) == 0) goto loc_00473CE9;  // 00473CB8 jz 0x00473CE9
    c.edi = c.eax + 0x8C8u;  // 00473CBA lea edi, [eax+0x8C8]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00473CC3 jb 0x00473CD2
        c.edx = c.esi + 0x4u;  // 00473CC5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00473CC8 push edx
        c.esi = c.esi + 1u;  // 00473CC9 inc esi
        Push(c, c.esi);  // 00473CCA push esi
        c.ecx = c.edi;  // 00473CCB mov ecx, edi
        CallAt(c, 0x00015A90, 0x00473CD2);  // 00473CCD call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00473CD2 mov eax, [edi]
    Push(c, c.ecx);  // 00473CD4 push ecx
    c.eax = c.eax + c.ebx;  // 00473CD5 add eax, ebx
    c.eax = R32(c.eax);  // 00473CD7 mov eax, [eax]
    c.ecx = c.esp;  // 00473CD9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00473CDB mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00473CDF mov [ecx], eax
    CallAt(c, 0x001BC150, 0x00473CE6);  // 00473CE1 call 0x001BC150
    c.esp = c.esp + 0x4u;  // 00473CE6 add esp, 0x04
loc_00473CE9:
    Push(c, 0x40000000u);  // 00473CE9 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00473CF3);  // 00473CEE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00473CF3 add esp, 0x04
    goto loc_00473AE0;  // 00473CF6 jmp 0x00473AE0
}

// BroLvl_oran_FlakvierlingGuys_WaitFramesLoop_474080 (00474080): the texts flakvierling_guy_, finished spawning; calls ScrString_AppendInt, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScriptString_Copy, Scr_WaitFrames, ScrWait_NotifyName, Scr_Wait, Scr_Free; the script interface's 0x922214, 0x922210, 0x922520, 0x922C1C; a loop; an SEH frame
void BroLvl_oran_FlakvierlingGuys_WaitFramesLoop_474080(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00474080 push 0xFFFFFFFF
    Push(c, 0x33FFB0u);  // 00474082 push 0x33FFB0
    c.eax = R32(c.fs_base);  // 00474087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047408D push eax
    W32(c.fs_base, c.esp);  // 0047408E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00474095 sub esp, 0x18
    Push(c, c.ebx);  // 00474098 push ebx
    Push(c, c.ebp);  // 00474099 push ebp
    c.ebx = 0u;  // 0047409A xor ebx, ebx
    Push(c, c.esi);  // 0047409C push esi
    Push(c, c.edi);  // 0047409D push edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0047409E mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 004740A2 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 004740A6 mov [esp+0x24], ebx
    c.eax = R32(c.esp + 0x40u);  // 004740AA mov eax, [esp+0x40]
    Push(c, c.eax);  // 004740AE push eax
    c.ecx = c.esp + 0x18u;  // 004740AF lea ecx, [esp+0x18]
    Push(c, 0x7F96F0u);  // 004740B3 push 0x7F96F0
    Push(c, c.ecx);  // 004740B8 push ecx
    W32(c.esp + 0x3Cu, c.ebx);  // 004740B9 mov [esp+0x3C], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004740BD mov [esp+0x1C], ebx
    CallAt(c, 0x0011A7D0, 0x004740C6);  // 004740C1 call 0x0011A7D0
    Push(c, c.ebx);  // 004740C6 push ebx
    c.edx = c.esp + 0x2Cu;  // 004740C7 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004740CB push edx
    c.ecx = 0x2D36ED4Eu;  // 004740CC mov ecx, 0x2D36ED4E
    Push(c, c.ecx);  // 004740D1 push ecx
    Push(c, c.eax);  // 004740D2 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 004740D3 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x004740DD);  // 004740D8 call 0x0011F5D0
    c.esp = c.esp + 0x1Cu;  // 004740DD add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 004740E0 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004740E4 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004740ED);  // 004740E8 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 004740ED mov eax, [esp+0x24]
    c.ecx = 0u;  // 004740F1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004740F5 setnle cl
    if (c.ecx == c.ebx) goto loc_0047418E;  // 004740FA jz 0x0047418E
    c.edi = 0u;  // 00474100 xor edi, edi
    c.esi = 0x1u;  // 00474102 mov esi, 0x01
loc_00474107:
    c.ebp = c.esi - 0x1u;  // 00474107 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0047410C jnb 0x00474116
        c.eax = R32(c.esp + 0x1Cu);  // 0047410E mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 00474112 add eax, edi
        goto loc_0047412B;  // 00474114 jmp 0x0047412B
    }
    c.ecx = c.esi + 0x3u;  // 00474116 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00474119 push ecx
    Push(c, c.esi);  // 0047411A push esi
    c.ecx = c.esp + 0x24u;  // 0047411B lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00474124);  // 0047411F call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00474124 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 00474128 lea eax, [edi+edx*1]
loc_0047412B:
    c.eax = R32(c.eax);  // 0047412B mov eax, [eax]
    Push(c, c.eax);  // 0047412D push eax
    CallAt(c, R32(0x922214u), 0x00474134);  // 0047412E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00474134 add esp, 0x04
    if (c.eax == 0) goto loc_00474172;  // 00474139 jz 0x00474172
    if (c.ebp < R32(c.esp + 0x24u)) {  // 0047413F jnb 0x0047414A
        c.ecx = R32(c.esp + 0x1Cu);  // 00474141 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 00474145 lea eax, [edi+ecx*1]
        goto loc_0047415E;  // 00474148 jmp 0x0047415E
    }
    c.edx = c.esi + 0x3u;  // 0047414A lea edx, [esi+0x03]
    Push(c, c.edx);  // 0047414D push edx
    Push(c, c.esi);  // 0047414E push esi
    c.ecx = c.esp + 0x24u;  // 0047414F lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00474158);  // 00474153 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00474158 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 0047415C add eax, edi
loc_0047415E:
    c.eax = R32(c.eax);  // 0047415E mov eax, [eax]
    Push(c, c.eax);  // 00474160 push eax
    CallAt(c, R32(0x922210u), 0x00474167);  // 00474161 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00474167 add esp, 0x04
    if (c.eax == 0) goto loc_00474172;  // 0047416C jz 0x00474172
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 0047416E inc [esp+0x10]
loc_00474172:
    c.eax = R32(c.esp + 0x24u);  // 00474172 mov eax, [esp+0x24]
    c.esi = c.esi + 1u;  // 00474176 inc esi
    c.edx = 0u;  // 00474177 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 00474179 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0047417C add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00474181 setl dl
    c.ecx = c.edx;  // 00474184 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_00474107;  // 00474188 jnz 0x00474107
loc_0047418E:
    c.esi = R32(c.esp + 0x10u);  // 0047418E mov esi, [esp+0x10]
    c.ebp = 0x5u;  // 00474192 mov ebp, 0x05
    c.ebp = c.ebp - c.esi;  // 00474197 sub ebp, esi
    c.eax = 0u;  // 00474199 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 0047419D setnle al
    W32(c.esp + 0x10u, c.ebx);  // 004741A0 mov [esp+0x10], ebx
    if (c.eax == c.ebx) goto loc_0047426C;  // 004741A6 jz 0x0047426C
    c.edi = R32(c.esp + 0x3Cu);  // 004741AC mov edi, [esp+0x3C]
loc_004741B0:
    c.esi = R32(0x922E84u);  // 004741B0 mov esi, [0x00922E84]
    Push(c, c.esi);  // 004741B6 push esi
    CallAt(c, R32(0x922214u), 0x004741BD);  // 004741B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004741BD add esp, 0x04
    if (c.eax != 0) goto loc_00474221;  // 004741C2 jnz 0x00474221
loc_004741C4:
    Push(c, c.ebx);  // 004741C4 push ebx
    Push(c, c.edi);  // 004741C5 push edi
    CallAt(c, R32(0x922520u), 0x004741CC);  // 004741C6 call [0x00922520]
    c.esi = c.eax;  // 004741CC mov esi, eax
    c.eax = R32(c.esp + 0x48u);  // 004741CE mov eax, [esp+0x48]
    Push(c, c.eax);  // 004741D2 push eax
    c.ecx = c.esp + 0x20u;  // 004741D3 lea ecx, [esp+0x20]
    Push(c, 0x7F96F0u);  // 004741D7 push 0x7F96F0
    Push(c, c.ecx);  // 004741DC push ecx
    CallAt(c, 0x0011A7D0, 0x004741E2);  // 004741DD call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 004741E2 add esp, 0x10
    c.ecx = c.esp;  // 004741E5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004741E7 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004741EB push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 004741EC mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D5E0, 0x004741F6);  // 004741F1 call 0x0011D5E0
    Push(c, c.esi);  // 004741F6 push esi
    CallAt(c, R32(0x922C1Cu), 0x004741FD);  // 004741F7 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004741FD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00474200 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00474204 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0047420D);  // 00474208 call 0x0011D640
    Push(c, c.ebx);  // 0047420D push ebx
    CallAt(c, 0x0011E540, 0x00474213);  // 0047420E call 0x0011E540
    Push(c, c.esi);  // 00474213 push esi
    CallAt(c, R32(0x922214u), 0x0047421A);  // 00474214 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 0047421A add esp, 0x08
    if (c.eax == 0) goto loc_004741C4;  // 0047421F jz 0x004741C4
loc_00474221:
    Push(c, c.esi);  // 00474221 push esi
    CallAt(c, R32(0x922214u), 0x00474228);  // 00474222 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00474228 add esp, 0x04
    if (c.eax != 0) {  // 0047422D jz 0x00474245
        Push(c, 0x7F6000u);  // 0047422F push 0x7F6000
        Push(c, c.ecx);  // 00474234 push ecx
        c.eax = c.esp;  // 00474235 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00474237 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 0047423B mov [eax], esi
        CallAt(c, 0x0011E750, 0x00474242);  // 0047423D call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00474242 add esp, 0x08
    }
    Push(c, 0x3F400000u);  // 00474245 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x0047424F);  // 0047424A call 0x0011E4F0
    c.eax = R32(c.esp + 0x14u);  // 0047424F mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00474253 add esp, 0x04
    c.eax = c.eax + 1u;  // 00474256 inc eax
    c.edx = 0u;  // 00474257 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 0047425B setl dl
    W32(c.esp + 0x10u, c.eax);  // 0047425E mov [esp+0x10], eax
    c.eax = c.edx;  // 00474262 mov eax, edx
    if (c.eax != c.ebx) goto loc_004741B0;  // 00474266 jnz 0x004741B0
loc_0047426C:
    c.eax = R32(c.esp + 0x1Cu);  // 0047426C mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00474272 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 0047427A jz 0x00474285
        Push(c, c.eax);  // 0047427C push eax
        CallAt(c, 0x002F5E10, 0x00474282);  // 0047427D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00474282 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00474285 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00474289 pop edi
    c.esi = Pop(c);  // 0047428A pop esi
    c.ebp = Pop(c);  // 0047428B pop ebp
    W32(c.fs_base, c.ecx);  // 0047428C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00474293 pop ebx
    c.esp = c.esp + 0x24u;  // 00474294 add esp, 0x24
    return Ret(c);  // 00474297 ret
}

// BroLvl_oran_Event2AxisGroup2_WaitTill_476CC0 (00476CC0): the texts finished spawning, event2_axis_group2, targetname; calls ScrField_h02d62a20_IsDefined, ScrField_h02d62a20, Scr_HashName, Scr_WaitTill, ScriptString_FromText, ScrField_hce29c482, ScrString_FromIntB, ScriptString_Concat, ScriptString_Copy, ScriptString_Release, ScrHandle_GetString2B48, ScrArray_AppendEntityList, ScriptString_FromRep, DynArray_ReserveInt0_PROLOGUE, Scr_StartThread_ent_str_f_ORAN_4B0AE0, Scr_Free; the script interface's 0x922520, 0x922518, 0x922214, 0x922B54, 0x92222C; an SEH frame
void BroLvl_oran_Event2AxisGroup2_WaitTill_476CC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00476CC0 push 0xFFFFFFFF
    Push(c, 0x3402D6u);  // 00476CC2 push 0x3402D6
    c.eax = R32(c.fs_base);  // 00476CC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00476CCD push eax
    W32(c.fs_base, c.esp);  // 00476CCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00476CD5 sub esp, 0x20
    Push(c, c.ebx);  // 00476CD8 push ebx
    Push(c, c.ebp);  // 00476CD9 push ebp
    Push(c, c.esi);  // 00476CDA push esi
    Push(c, c.edi);  // 00476CDB push edi
    c.edi = R32(c.esp + 0x44u);  // 00476CDC mov edi, [esp+0x44]
    Push(c, c.ecx);  // 00476CE0 push ecx
    c.eax = c.esp;  // 00476CE1 mov eax, esp
    W32(c.eax, c.edi);  // 00476CE3 mov [eax], edi
    c.eax = c.esp + 0x17u;  // 00476CE5 lea eax, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00476CE9 mov [esp+0x20], esp
    Push(c, c.eax);  // 00476CED push eax
    CallAt(c, 0x00191380, 0x00476CF3);  // 00476CEE call 0x00191380
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00476CF3 mov al, byte ptr [eax]
    c.ebx = 0u;  // 00476CF5 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 00476CF7 add esp, 0x08
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_00476D1F;  // 00476CFC jz 0x00476D1F
    Push(c, c.ecx);  // 00476CFE push ecx
    c.eax = c.esp;  // 00476CFF mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00476D01 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00476D05 mov [eax], edi
    CallAt(c, 0x00191340, 0x00476D0C);  // 00476D07 call 0x00191340
    c.ecx = R32(c.eax);  // 00476D0C mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00476D0E add esp, 0x04
    if (c.ecx == c.ebx) goto loc_00476D1F;  // 00476D13 jz 0x00476D1F
    Push(c, c.ebx);  // 00476D15 push ebx
    Push(c, c.edi);  // 00476D16 push edi
    CallAt(c, R32(0x922520u), 0x00476D1D);  // 00476D17 call [0x00922520]
    goto loc_00476D27;  // 00476D1D jmp 0x00476D27
loc_00476D1F:
    Push(c, c.ebx);  // 00476D1F push ebx
    Push(c, c.edi);  // 00476D20 push edi
    CallAt(c, R32(0x922518u), 0x00476D27);  // 00476D21 call [0x00922518]
loc_00476D27:
    c.esi = c.eax;  // 00476D27 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00476D29 add esp, 0x08
    Push(c, c.esi);  // 00476D2C push esi
    CallAt(c, R32(0x922214u), 0x00476D33);  // 00476D2D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00476D33 add esp, 0x04
    if (c.eax == 0) goto loc_00476EE1;  // 00476D38 jz 0x00476EE1
    c.ecx = c.esp + 0x1Cu;  // 00476D3E lea ecx, [esp+0x1C]
    Push(c, 0x7F6000u);  // 00476D42 push 0x7F6000
    Push(c, c.ecx);  // 00476D47 push ecx
    CallAt(c, 0x0011D890, 0x00476D4D);  // 00476D48 call 0x0011D890
    c.edx = R32(c.eax);  // 00476D4D mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00476D4F add esp, 0x08
    Push(c, c.edx);  // 00476D52 push edx
    Push(c, c.ecx);  // 00476D53 push ecx
    c.eax = c.esp;  // 00476D54 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00476D56 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00476D5A mov [eax], esi
    CallAt(c, 0x0011E570, 0x00476D61);  // 00476D5C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00476D61 add esp, 0x08
    Push(c, 0x7F892Cu);  // 00476D64 push 0x7F892C
    c.ecx = c.esp + 0x18u;  // 00476D69 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00476D72);  // 00476D6D call 0x0011EB50
    Push(c, c.ecx);  // 00476D72 push ecx
    c.eax = c.esp;  // 00476D73 mov eax, esp
    W32(c.esp + 0x3Cu, c.ebx);  // 00476D75 mov [esp+0x3C], ebx
    W32(c.esp + 0x24u, c.esp);  // 00476D79 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00476D7D mov [eax], edi
    CallAt(c, 0x0018F890, 0x00476D84);  // 00476D7F call 0x0018F890
    c.eax = R32(c.eax);  // 00476D84 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 00476D86 add esp, 0x04
    Push(c, c.eax);  // 00476D89 push eax
    c.ecx = c.esp + 0x20u;  // 00476D8A lea ecx, [esp+0x20]
    CallAt(c, 0x0011DF90, 0x00476D93);  // 00476D8E call 0x0011DF90
    Push(c, c.eax);  // 00476D93 push eax
    c.ecx = c.esp + 0x18u;  // 00476D94 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00476D98 push ecx
    c.edx = c.esp + 0x20u;  // 00476D99 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00476D9D push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00476D9E mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011E340, 0x00476DA8);  // 00476DA3 call 0x0011E340
    c.esp = c.esp + 0x8u;  // 00476DA8 add esp, 0x08
    c.ecx = c.esp;  // 00476DAB mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00476DAD mov [esp+0x24], esp
    Push(c, c.eax);  // 00476DB1 push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00476DB2 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D5E0, 0x00476DBC);  // 00476DB7 call 0x0011D5E0
    Push(c, c.esi);  // 00476DBC push esi
    CallAt(c, R32(0x922B54u), 0x00476DC3);  // 00476DBD call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00476DC3 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00476DC6 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00476DCA mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x00476DD4);  // 00476DCF call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00476DD4 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00476DD8 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00476DE1);  // 00476DDC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00476DE1 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00476DE5 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00476DF2);  // 00476DED call 0x0011D640
    W32(c.esp + 0x24u, c.ebx);  // 00476DF2 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00476DF6 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00476DFA mov [esp+0x2C], ebx
    Push(c, 0x82DDA8u);  // 00476DFE push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00476E03 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, 0x3u);  // 00476E07 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011EB50, 0x00476E14);  // 00476E0F call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00476E14 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00476E18 push eax
    c.ecx = c.esp + 0x48u;  // 00476E19 lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00476E1D mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x00119E50, 0x00476E27);  // 00476E22 call 0x00119E50
    c.ecx = c.esp + 0x24u;  // 00476E27 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00476E2B push ecx
    c.edx = c.esp + 0x18u;  // 00476E2C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00476E30 push edx
    Push(c, c.eax);  // 00476E31 push eax
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 00476E32 mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011F1B0, 0x00476E3C);  // 00476E37 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 00476E3C add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00476E3F lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 00476E43 mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D640, 0x00476E4D);  // 00476E48 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00476E4D lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00476E51 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x00476E5B);  // 00476E56 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 00476E5B mov eax, [esp+0x2C]
    if (int32_t(c.eax) > int32_t(c.ebx)) {  // 00476E61 jle 0x00476EC8
        Push(c, c.eax);  // 00476E63 push eax
        CallAt(c, R32(0x92222Cu), 0x00476E6A);  // 00476E64 call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 00476E6A add esp, 0x04
        Push(c, c.ebx);  // 00476E6D push ebx
        c.ecx = c.esp + 0x48u;  // 00476E6E lea ecx, [esp+0x48]
        c.edi = c.eax;  // 00476E72 mov edi, eax
        CallAt(c, 0x0011D5D0, 0x00476E79);  // 00476E74 call 0x0011D5D0
        c.ebp = c.eax;  // 00476E79 mov ebp, eax
        ua = c.edi; ub = R32(c.esp + 0x2Cu);
        W8(c.esp + 0x38u, uint8_t(0x6u));  // 00476E7F mov byte ptr [esp+0x38], 0x06
        if (ua >= ub) {  // 00476E84 jb 0x00476E97
            c.ecx = c.edi + 0x4u;  // 00476E86 lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 00476E89 push ecx
            c.edx = c.edi + 0x1u;  // 00476E8A lea edx, [edi+0x01]
            Push(c, c.edx);  // 00476E8D push edx
            c.ecx = c.esp + 0x2Cu;  // 00476E8E lea ecx, [esp+0x2C]
            CallAt(c, 0x0045D480, 0x00476E97);  // 00476E92 call 0x0045D480
        }
        c.eax = R32(c.esp + 0x24u);  // 00476E97 mov eax, [esp+0x24]
        Push(c, c.ebp);  // 00476E9B push ebp
        c.eax = c.eax + c.edi * 4;  // 00476E9C lea eax, [eax+edi*4]
        Push(c, c.eax);  // 00476E9F push eax
        Push(c, c.ecx);  // 00476EA0 push ecx
        c.eax = c.esp;  // 00476EA1 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00476EA3 mov [esp+0x2C], esp
        Push(c, 0x13B880u);  // 00476EA7 push 0x13B880
        Push(c, c.ebx);  // 00476EAC push ebx
        Push(c, c.ebx);  // 00476EAD push ebx
        Push(c, c.ebx);  // 00476EAE push ebx
        Push(c, c.ebx);  // 00476EAF push ebx
        W32(c.eax, c.esi);  // 00476EB0 mov [eax], esi
        CallAt(c, 0x004B0AE0, 0x00476EB7);  // 00476EB2 call 0x004B0AE0
        c.esp = c.esp + 0x20u;  // 00476EB7 add esp, 0x20
        c.ecx = c.esp + 0x44u;  // 00476EBA lea ecx, [esp+0x44]
        W8(c.esp + 0x38u, uint8_t(0x3u));  // 00476EBE mov byte ptr [esp+0x38], 0x03
        CallAt(c, 0x0011D640, 0x00476EC8);  // 00476EC3 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x24u);  // 00476EC8 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00476ECE mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua == ub) goto loc_00476EE1;  // 00476ED6 jz 0x00476EE1
    Push(c, c.eax);  // 00476ED8 push eax
    CallAt(c, 0x002F5E10, 0x00476EDE);  // 00476ED9 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00476EDE add esp, 0x04
loc_00476EE1:
    c.ecx = R32(c.esp + 0x30u);  // 00476EE1 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00476EE5 pop edi
    c.esi = Pop(c);  // 00476EE6 pop esi
    c.ebp = Pop(c);  // 00476EE7 pop ebp
    W32(c.fs_base, c.ecx);  // 00476EE8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00476EEF pop ebx
    c.esp = c.esp + 0x2Cu;  // 00476EF0 add esp, 0x2C
    return Ret(c);  // 00476EF3 ret
}

// BroLvl_oran_Cleanup_Window_Shooters_WaitTillLoop_4786E0 (004786E0): a piece of Bro_oran_event3__Cleanup_Window_Shooters (+0x2A0); the texts trigger_event4_hanger1_moveup_4_upper, hanger1_battle_guy; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x922188, 0x9221C4, 0x922210, 0x922B90, 0x922558; a loop; an SEH frame
void BroLvl_oran_Cleanup_Window_Shooters_WaitTillLoop_4786E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004786E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004786E6 push 0xFFFFFFFF
    Push(c, 0x340452u);  // 004786E8 push 0x340452
    Push(c, c.eax);  // 004786ED push eax
    c.eax = R32(0x921D04u);  // 004786EE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 004786F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004786FA sub esp, 0x20
    Push(c, c.ebx);  // 004786FD push ebx
    Push(c, c.ebp);  // 004786FE push ebp
    c.ebp = 0u;  // 004786FF xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 00478703 push esi
    Push(c, c.edi);  // 00478704 push edi
    if (ua != ub) {  // 00478705 jz 0x0047870C
        c.eax = c.eax + 0x4u;  // 00478707 add eax, 0x04
        goto loc_0047870E;  // 0047870A jmp 0x0047870E
    }
    c.eax = 0u;  // 0047870C xor eax, eax
loc_0047870E:
    c.eax = R32(c.eax);  // 0047870E mov eax, [eax]
    Push(c, 0x45D9F160u);  // 00478710 push 0x45D9F160
    Push(c, c.eax);  // 00478715 push eax
    CallAt(c, R32(0x922188u), 0x0047871C);  // 00478716 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0047871C add esp, 0x08
    Push(c, 0x7F9F0Cu);  // 0047871F push 0x7F9F0C
    c.ecx = c.esp + 0x14u;  // 00478724 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047872D);  // 00478728 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0047872D mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00478732 push eax
    Push(c, c.ecx);  // 00478733 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00478734 mov [esp+0x1C], esp
    c.esi = c.esp;  // 00478738 mov esi, esp
    Push(c, c.ebp);  // 0047873A push ebp
    Push(c, c.ebp);  // 0047873B push ebp
    Push(c, c.ebp);  // 0047873C push ebp
    c.eax = c.esp + 0x24u;  // 0047873D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00478741 push 0xD786B4C
    Push(c, c.eax);  // 00478746 push eax
    W32(c.esp + 0x54u, c.ebp);  // 00478747 mov [esp+0x54], ebp
    CallAt(c, R32(0x9221C4u), 0x00478751);  // 0047874B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00478751 add esp, 0x14
    W32(c.esi, c.eax);  // 00478754 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0047875B);  // 00478756 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0047875B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0047875E lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00478762 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047876F);  // 0047876A call 0x0011D640
    W32(c.esp + 0x18u, c.ebp);  // 0047876F mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00478773 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00478777 mov [esp+0x20], ebp
    c.ebx = 0x1u;  // 0047877B mov ebx, 0x01
    Push(c, 0x7F9EF8u);  // 00478780 push 0x7F9EF8
    c.ecx = c.esp + 0x14u;  // 00478785 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 00478789 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x00478792);  // 0047878D call 0x0011EB50
    Push(c, c.ebp);  // 00478792 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00478793 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00478797 push ecx
    c.eax = 0xD786B4Cu;  // 00478798 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0047879D push eax
    c.edx = c.esp + 0x1Cu;  // 0047879E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004787A2 push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 004787A3 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x004787AD);  // 004787A8 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004787AD add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004787B0 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004787B4 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004787BD);  // 004787B8 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 004787BD mov eax, [esp+0x20]
    c.ecx = 0u;  // 004787C1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 004787C5 setnle cl
    if (c.ecx == c.ebp) goto loc_004788C0;  // 004787CA jz 0x004788C0
    c.edi = 0u;  // 004787D0 xor edi, edi
    c.esi = c.ebx;  // 004787D2 mov esi, ebx
loc_004787D4:
    c.ebx = c.esi - 0x1u;  // 004787D4 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 004787D9 jnb 0x004787E3
        c.eax = R32(c.esp + 0x18u);  // 004787DB mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004787DF add eax, edi
        goto loc_004787F8;  // 004787E1 jmp 0x004787F8
    }
    c.ecx = c.esi + 0x3u;  // 004787E3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004787E6 push ecx
    Push(c, c.esi);  // 004787E7 push esi
    c.ecx = c.esp + 0x20u;  // 004787E8 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004787F1);  // 004787EC call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004787F1 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004787F5 lea eax, [edi+edx*1]
loc_004787F8:
    c.eax = R32(c.eax);  // 004787F8 mov eax, [eax]
    Push(c, c.eax);  // 004787FA push eax
    CallAt(c, R32(0x922210u), 0x00478801);  // 004787FB call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00478801 add esp, 0x04
    if (c.eax == 0) goto loc_004788A4;  // 00478806 jz 0x004788A4
    c.xmm[0] = X86Xmm{};  // 0047880C xorps xmm0, xmm0
    ua = c.ebx; ub = R32(c.esp + 0x20u);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00478813 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00478819 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0047881F movss [esp+0x2C], xmm0
    if (ua < ub) {  // 00478825 jnb 0x0047882F
        c.eax = R32(c.esp + 0x18u);  // 00478827 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0047882B add eax, edi
        goto loc_00478844;  // 0047882D jmp 0x00478844
    }
    c.ecx = c.esi + 0x3u;  // 0047882F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00478832 push ecx
    Push(c, c.esi);  // 00478833 push esi
    c.ecx = c.esp + 0x20u;  // 00478834 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0047883D);  // 00478838 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0047883D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00478841 lea eax, [edi+edx*1]
loc_00478844:
    c.eax = R32(c.eax);  // 00478844 mov eax, [eax]
    Push(c, c.eax);  // 00478846 push eax
    CallAt(c, R32(0x922B90u), 0x0047884D);  // 00478847 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 0047884D add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 00478850 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x24u);  // 00478854 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00478858 add esp, 0x04
    if (c.ebx < c.eax) {  // 0047885D jnb 0x00478868
        c.ecx = R32(c.esp + 0x18u);  // 0047885F mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 00478863 lea eax, [edi+ecx*1]
        goto loc_0047887C;  // 00478866 jmp 0x0047887C
    }
    c.edx = c.esi + 0x3u;  // 00478868 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0047886B push edx
    Push(c, c.esi);  // 0047886C push esi
    c.ecx = c.esp + 0x20u;  // 0047886D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00478876);  // 00478871 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00478876 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0047887A add eax, edi
loc_0047887C:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0047887C fild [esp+0x10]
    c.eax = R32(c.eax);  // 00478880 mov eax, [eax]
    c.ecx = c.esp + 0x24u;  // 00478882 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00478886 push ecx
    FstpF(c, c.esp + 0x14u);  // 00478887 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 0047888B mov edx, [esp+0x14]
    Push(c, c.edx);  // 0047888F push edx
    Push(c, c.eax);  // 00478890 push eax
    CallAt(c, R32(0x922558u), 0x00478897);  // 00478891 call [0x00922558]
    Push(c, 0x3F800000u);  // 00478897 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004788A1);  // 0047889C call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 004788A1 add esp, 0x10
loc_004788A4:
    c.eax = R32(c.esp + 0x20u);  // 004788A4 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 004788A8 inc esi
    c.edx = 0u;  // 004788A9 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 004788AB lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004788AE add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004788B3 setl dl
    c.ecx = c.edx;  // 004788B6 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_004787D4;  // 004788BA jnz 0x004787D4
loc_004788C0:
    c.eax = R32(c.esp + 0x18u);  // 004788C0 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004788C6 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 004788CE jz 0x004788D9
        Push(c, c.eax);  // 004788D0 push eax
        CallAt(c, 0x002F5E10, 0x004788D6);  // 004788D1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004788D6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 004788D9 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 004788DD pop edi
    c.esi = Pop(c);  // 004788DE pop esi
    c.ebp = Pop(c);  // 004788DF pop ebp
    W32(c.fs_base, c.ecx);  // 004788E0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004788E7 pop ebx
    c.esp = c.esp + 0x2Cu;  // 004788E8 add esp, 0x2C
    return Ret(c);  // 004788EB ret
}

// BroLvl_oran_MotorpoolMgGuy_WaitLoop_4797B0 (004797B0): the texts motorpoll_mg_guy, targetname, node_motorpoll_mg; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x9221CC, 0x922210, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_oran_MotorpoolMgGuy_WaitLoop_4797B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004797B0 push 0xFFFFFFFF
    Push(c, 0x3405ACu);  // 004797B2 push 0x3405AC
    c.eax = R32(c.fs_base);  // 004797B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004797BD push eax
    W32(c.fs_base, c.esp);  // 004797BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004797C5 sub esp, 0x18
    Push(c, c.ebp);  // 004797C8 push ebp
    c.ebp = 0u;  // 004797C9 xor ebp, ebp
    Push(c, c.esi);  // 004797CB push esi
    Push(c, c.edi);  // 004797CC push edi
    W32(c.esp + 0x18u, c.ebp);  // 004797CD mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 004797D1 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 004797D5 mov [esp+0x20], ebp
    Push(c, 0x7FA1B0u);  // 004797D9 push 0x7FA1B0
    c.ecx = c.esp + 0x10u;  // 004797DE lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004797E2 mov [esp+0x30], ebp
    CallAt(c, 0x0011EB50, 0x004797EB);  // 004797E6 call 0x0011EB50
    Push(c, c.ebp);  // 004797EB push ebp
    c.ecx = c.esp + 0x1Cu;  // 004797EC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004797F0 push ecx
    c.eax = 0xD786B4Cu;  // 004797F1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004797F6 push eax
    c.edx = c.esp + 0x18u;  // 004797F7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004797FB push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004797FC mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x00479806);  // 00479801 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00479806 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00479809 lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0047980D mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00479817);  // 00479812 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00479817 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0047981C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00479825);  // 00479820 call 0x0011EB50
    Push(c, 0x7FA19Cu);  // 00479825 push 0x7FA19C
    c.ecx = c.esp + 0x10u;  // 0047982A lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0047982E mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011EB50, 0x00479838);  // 00479833 call 0x0011EB50
    Push(c, c.ebp);  // 00479838 push ebp
    Push(c, c.ebp);  // 00479839 push ebp
    c.eax = c.esp + 0x18u;  // 0047983A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0047983E push eax
    c.ecx = c.esp + 0x18u;  // 0047983F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00479843 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00479844 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0047984F);  // 00479849 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0047984F add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 00479855 mov [esp+0x14], eax
    if (ua == ub) {  // 00479859 jnz 0x0047985F
        W32(c.esp + 0x14u, c.ebp);  // 0047985B mov [esp+0x14], ebp
    }
    c.ecx = c.esp + 0xCu;  // 0047985F lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00479863 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D640, 0x0047986D);  // 00479868 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0047986D lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00479871 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0047987B);  // 00479876 call 0x0011D640
    c.esi = 0u;  // 0047987B xor esi, esi
    c.ecx = c.ecx;  // 0047987D lea ecx, [ecx]
loc_00479880:
    c.eax = R32(c.esp + 0x20u);  // 00479880 mov eax, [esp+0x20]
    c.ecx = 0u;  // 00479884 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00479888 setl cl
    if (c.ecx == c.ebp) goto loc_004798CC;  // 0047988D jz 0x004798CC
loc_00479890:
    if (c.esi >= c.eax) {  // 00479892 jb 0x004798A5
        c.eax = c.esi + 0x4u;  // 00479894 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00479897 push eax
        c.ecx = c.esi + 0x1u;  // 00479898 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0047989B push ecx
        c.ecx = c.esp + 0x20u;  // 0047989C lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x004798A5);  // 004798A0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 004798A5 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 004798A9 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 004798AC mov eax, [eax]
    Push(c, c.eax);  // 004798AE push eax
    CallAt(c, R32(0x922210u), 0x004798B5);  // 004798AF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004798B5 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x20u);  // 004798BA mov eax, [esp+0x20]
    if (ua != 0) goto loc_004798CC;  // 004798BE jnz 0x004798CC
    c.esi = c.esi + 1u;  // 004798C0 inc esi
    c.ecx = 0u;  // 004798C1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004798C5 setl cl
    if (c.ecx != c.ebp) goto loc_00479890;  // 004798CA jnz 0x00479890
loc_004798CC:
    if (c.esi == c.eax) goto loc_00479971;  // 004798CE jz 0x00479971
    if (c.esi >= c.eax) {  // 004798D4 jb 0x004798E7
        c.ecx = c.esi + 0x4u;  // 004798D6 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004798D9 push ecx
        c.edx = c.esi + 0x1u;  // 004798DA lea edx, [esi+0x01]
        Push(c, c.edx);  // 004798DD push edx
        c.ecx = c.esp + 0x20u;  // 004798DE lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x004798E7);  // 004798E2 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 004798E7 mov eax, [esp+0x18]
    c.edi = R32(c.eax + c.esi * 4);  // 004798EB mov edi, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 004798EE lea eax, [eax+esi*4]
    Push(c, 0x10u);  // 004798F1 push 0x10
    CallAt(c, R32(0x922928u), 0x004798F9);  // 004798F3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004798F9 add esp, 0x04
    if (c.eax != c.ebp) {  // 004798FE jz 0x00479919
        c.ecx = R32(c.esp + 0x14u);  // 00479900 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4AACu);  // 00479904 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x470DC0u);  // 0047990A mov dword ptr [eax+0x04], 0x470DC0
        W32(c.eax + 0x8u, c.edi);  // 00479911 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 00479914 mov [eax+0x0C], ecx
        goto loc_0047991B;  // 00479917 jmp 0x0047991B
    }
    c.eax = 0u;  // 00479919 xor eax, eax
loc_0047991B:
    Push(c, c.ebp);  // 0047991B push ebp
    Push(c, c.eax);  // 0047991C push eax
    Push(c, c.edi);  // 0047991D push edi
    Push(c, c.ebp);  // 0047991E push ebp
    Push(c, c.ebp);  // 0047991F push ebp
    Push(c, c.ebp);  // 00479920 push ebp
    CallAt(c, R32(0x92216Cu), 0x00479927);  // 00479921 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00479927 add esp, 0x18
    c.ebx = c.ebx;  // 0047992A lea ebx, [ebx]
loc_00479930:
    if (c.esi >= R32(c.esp + 0x20u)) {  // 00479934 jb 0x00479947
        c.eax = c.esi + 0x4u;  // 00479936 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00479939 push eax
        c.ecx = c.esi + 0x1u;  // 0047993A lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0047993D push ecx
        c.ecx = c.esp + 0x20u;  // 0047993E lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00479947);  // 00479942 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 00479947 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 0047994B lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0047994E mov eax, [eax]
    Push(c, c.eax);  // 00479950 push eax
    CallAt(c, R32(0x922210u), 0x00479957);  // 00479951 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00479957 add esp, 0x04
    if (c.eax == 0) goto loc_00479880;  // 0047995C jz 0x00479880
    Push(c, 0x3D4CCCCDu);  // 00479962 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0047996C);  // 00479967 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0047996C add esp, 0x04
    goto loc_00479930;  // 0047996F jmp 0x00479930
loc_00479971:
    c.eax = R32(c.esp + 0x18u);  // 00479971 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00479977 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 0047997F jz 0x0047998A
        Push(c, c.eax);  // 00479981 push eax
        CallAt(c, 0x002F5E10, 0x00479987);  // 00479982 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00479987 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 0047998A mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0047998E pop edi
    c.esi = Pop(c);  // 0047998F pop esi
    W32(c.fs_base, c.ecx);  // 00479990 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00479997 pop ebp
    c.esp = c.esp + 0x24u;  // 00479998 add esp, 0x24
    return Ret(c);  // 0047999B ret
}

// BroLvl_oran_DroneMuzzleFlash_RunOnLoop_47AE90 (0047AE90): the texts undefined, end, finished, fire, tag_flash, drone_muzzleflash; calls ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_SetText, ScriptString_Equals, ScriptString_FromText, ScriptString_Release; the script interface's 0x92261C, 0x922620, 0x922290, 0x9221E0, 0x922454; a loop; an SEH frame
void BroLvl_oran_DroneMuzzleFlash_RunOnLoop_47AE90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0047AE90 push 0xFFFFFFFF
    Push(c, 0x3406E0u);  // 0047AE92 push 0x3406E0
    c.eax = R32(c.fs_base);  // 0047AE97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047AE9D push eax
    W32(c.fs_base, c.esp);  // 0047AE9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x74u;  // 0047AEA5 sub esp, 0x74
    Push(c, c.ebx);  // 0047AEA8 push ebx
    Push(c, c.ebp);  // 0047AEA9 push ebp
    Push(c, c.esi);  // 0047AEAA push esi
    Push(c, c.edi);  // 0047AEAB push edi
    Push(c, 0x0u);  // 0047AEAC push 0x00
    c.ecx = c.esp + 0x14u;  // 0047AEAE lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x0047AEB7);  // 0047AEB2 call 0x0011D5D0
    c.esi = R32(c.esp + 0x94u);  // 0047AEB7 mov esi, [esp+0x94]
    W32(c.esp + 0x8Cu, 0x0u);  // 0047AEBE mov dword ptr [esp+0x8C], 0x00
    c.esp = c.esp;  // 0047AEC9 lea esp, [esp]
loc_0047AED0:
    c.ecx = R32(c.esp + 0x98u);  // 0047AED0 mov ecx, [esp+0x98]
    c.eax = c.esp + 0x10u;  // 0047AED7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0047AEDB push eax
    Push(c, c.ecx);  // 0047AEDC push ecx
    Push(c, c.ecx);  // 0047AEDD push ecx
    c.eax = c.esp;  // 0047AEDE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0047AEE0 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0047AEE4 mov [eax], esi
    CallAt(c, 0x004B14F0, 0x0047AEEB);  // 0047AEE6 call 0x004B14F0
    c.eax = R32(c.esp + 0x1Cu);  // 0047AEEB mov eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0047AEEF add esp, 0x0C
    if (c.eax == 0) {  // 0047AEF4 jnz 0x0047AF04
        Push(c, 0x7F9E88u);  // 0047AEF6 push 0x7F9E88
        c.ecx = c.esp + 0x14u;  // 0047AEFB lea ecx, [esp+0x14]
        CallAt(c, 0x0011DD20, 0x0047AF04);  // 0047AEFF call 0x0011DD20
    }
    c.edx = c.esp + 0x10u;  // 0047AF04 lea edx, [esp+0x10]
    Push(c, 0x832B28u);  // 0047AF08 push 0x832B28
    Push(c, c.edx);  // 0047AF0D push edx
    CallAt(c, 0x0011D7C0, 0x0047AF13);  // 0047AF0E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0047AF13 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0047B149;  // 0047AF18 jnz 0x0047B149
    c.eax = c.esp + 0x10u;  // 0047AF1E lea eax, [esp+0x10]
    Push(c, 0x7F9E7Cu);  // 0047AF22 push 0x7F9E7C
    Push(c, c.eax);  // 0047AF27 push eax
    CallAt(c, 0x0011D7C0, 0x0047AF2D);  // 0047AF28 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0047AF2D add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0047B149;  // 0047AF32 jnz 0x0047B149
    c.ecx = c.esp + 0x10u;  // 0047AF38 lea ecx, [esp+0x10]
    Push(c, 0x7F9E88u);  // 0047AF3C push 0x7F9E88
    Push(c, c.ecx);  // 0047AF41 push ecx
    CallAt(c, 0x0011D7C0, 0x0047AF47);  // 0047AF42 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0047AF47 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0047B149;  // 0047AF4C jnz 0x0047B149
    c.edx = c.esp + 0x10u;  // 0047AF52 lea edx, [esp+0x10]
    Push(c, 0x82C09Cu);  // 0047AF56 push 0x82C09C
    Push(c, c.edx);  // 0047AF5B push edx
    CallAt(c, 0x0011D7C0, 0x0047AF61);  // 0047AF5C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0047AF61 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0047AED0;  // 0047AF66 jz 0x0047AED0
    Push(c, 0x8389C0u);  // 0047AF6C push 0x8389C0
    c.ecx = c.esp + 0x18u;  // 0047AF71 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0047AF7A);  // 0047AF75 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047AF7A movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 0047AF82 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0047AF86 push eax
    c.ecx = c.esp + 0x28u;  // 0047AF87 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0047AF8B push ecx
    Push(c, c.esi);  // 0047AF8C push esi
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 0047AF8D mov byte ptr [esp+0x98], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0047AF95 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0047AF9B movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0047AFA1 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047AFAD);  // 0047AFA7 call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 0047AFAD mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x30u);  // 0047AFB1 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 0047AFB5 mov eax, [esp+0x34]
    W32(c.esp + 0x5Cu, c.ecx);  // 0047AFB9 mov [esp+0x5C], ecx
    c.esp = c.esp + 0xCu;  // 0047AFBD add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0047AFC0 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edx);  // 0047AFC4 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0047AFC8 mov [esp+0x4C], eax
    W8(c.esp + 0x8Cu, uint8_t(0x0u));  // 0047AFCC mov byte ptr [esp+0x8C], 0x00
    CallAt(c, 0x0011D640, 0x0047AFD9);  // 0047AFD4 call 0x0011D640
    Push(c, 0x8389C0u);  // 0047AFD9 push 0x8389C0
    c.ecx = c.esp + 0x1Cu;  // 0047AFDE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0047AFE7);  // 0047AFE2 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047AFE7 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x18u;  // 0047AFEF lea edx, [esp+0x18]
    Push(c, c.edx);  // 0047AFF3 push edx
    c.eax = c.esp + 0x34u;  // 0047AFF4 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0047AFF8 push eax
    Push(c, c.esi);  // 0047AFF9 push esi
    W8(c.esp + 0x98u, uint8_t(0x2u));  // 0047AFFA mov byte ptr [esp+0x98], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0047B002 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0047B008 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0047B00E movss [esp+0x44], xmm0
    CallAt(c, R32(0x922620u), 0x0047B01A);  // 0047B014 call [0x00922620]
    c.ecx = R32(c.esp + 0x3Cu);  // 0047B01A mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 0047B01E mov edx, [esp+0x40]
    LoadSS(c, 0, R32(0x922EB8u));  // 0047B022 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x44u);  // 0047B02A mov eax, [esp+0x44]
    W32(c.esp + 0x6Cu, c.ecx);  // 0047B02E mov [esp+0x6C], ecx
    c.ecx = c.esp + 0x6Cu;  // 0047B032 lea ecx, [esp+0x6C]
    W32(c.esp + 0x70u, c.edx);  // 0047B036 mov [esp+0x70], edx
    Push(c, c.ecx);  // 0047B03A push ecx
    c.edx = c.esp + 0x4Cu;  // 0047B03B lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0047B03F push edx
    W32(c.esp + 0x7Cu, c.eax);  // 0047B040 mov [esp+0x7C], eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0047B044 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0047B04A movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0047B050 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922290u), 0x0047B05C);  // 0047B056 call [0x00922290]
    c.edi = R32(c.esp + 0x50u);  // 0047B05C mov edi, [esp+0x50]
    c.ebp = R32(c.esp + 0x54u);  // 0047B060 mov ebp, [esp+0x54]
    c.ebx = R32(c.esp + 0x58u);  // 0047B064 mov ebx, [esp+0x58]
    c.esp = c.esp + 0x14u;  // 0047B068 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0047B06B lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.edi);  // 0047B06F mov [esp+0x54], edi
    W32(c.esp + 0x58u, c.ebp);  // 0047B073 mov [esp+0x58], ebp
    W32(c.esp + 0x5Cu, c.ebx);  // 0047B077 mov [esp+0x5C], ebx
    W8(c.esp + 0x8Cu, uint8_t(0x0u));  // 0047B07B mov byte ptr [esp+0x8C], 0x00
    CallAt(c, 0x0011D640, 0x0047B088);  // 0047B083 call 0x0011D640
    Push(c, 0x7FA2E4u);  // 0047B088 push 0x7FA2E4
    c.ecx = c.esp + 0x20u;  // 0047B08D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0047B096);  // 0047B091 call 0x0011EB50
    Push(c, 0x0u);  // 0047B096 push 0x00
    Push(c, 0x0u);  // 0047B098 push 0x00
    c.eax = c.esp + 0x74u;  // 0047B09A lea eax, [esp+0x74]
    Push(c, c.eax);  // 0047B09E push eax
    c.ecx = c.esp + 0x28u;  // 0047B09F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0047B0A3 push ecx
    Push(c, c.esi);  // 0047B0A4 push esi
    W8(c.esp + 0xA0u, uint8_t(0x3u));  // 0047B0A5 mov byte ptr [esp+0xA0], 0x03
    W32(c.esp + 0x80u, c.edi);  // 0047B0AD mov [esp+0x80], edi
    W32(c.esp + 0x84u, c.ebp);  // 0047B0B4 mov [esp+0x84], ebp
    W32(c.esp + 0x88u, c.ebx);  // 0047B0BB mov [esp+0x88], ebx
    CallAt(c, R32(0x9221E0u), 0x0047B0C8);  // 0047B0C2 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0047B0C8 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0047B0CB lea ecx, [esp+0x1C]
    W8(c.esp + 0x8Cu, uint8_t(0x0u));  // 0047B0CF mov byte ptr [esp+0x8C], 0x00
    CallAt(c, 0x0011D640, 0x0047B0DC);  // 0047B0D7 call 0x0011D640
    LoadSS(c, 3, R32(0x83ECC8u));  // 0047B0DC movss xmm3, dword ptr [0x0083ECC8]
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0047B0E4 movss xmm0, dword ptr [esp+0x54]
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 0047B0EA movss xmm1, dword ptr [esp+0x58]
    LoadSS(c, 2, R32(c.esp + 0x5Cu));  // 0047B0F0 movss xmm2, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0047B0F6 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 0047B0FA addss xmm0, [esp+0x48]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0047B100 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0047B106 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0047B10C mulss xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0047B110 addss xmm0, xmm1
    c.edx = c.esp + 0x78u;  // 0047B114 lea edx, [esp+0x78]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0047B118 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0047B11E movss xmm0, dword ptr [esp+0x50]
    Push(c, c.edx);  // 0047B124 push edx
    c.eax = c.esp + 0x4Cu;  // 0047B125 lea eax, [esp+0x4C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0047B129 mulss xmm2, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0047B12D addss xmm0, xmm2
    Push(c, c.eax);  // 0047B131 push eax
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0047B132 movss [esp+0x88], xmm0
    CallAt(c, R32(0x922454u), 0x0047B141);  // 0047B13B call [0x00922454]
    c.esp = c.esp + 0x8u;  // 0047B141 add esp, 0x08
    goto loc_0047AED0;  // 0047B144 jmp 0x0047AED0
loc_0047B149:
    c.ecx = c.esp + 0x10u;  // 0047B149 lea ecx, [esp+0x10]
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 0047B14D mov dword ptr [esp+0x8C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047B15D);  // 0047B158 call 0x0011D640
    c.ecx = R32(c.esp + 0x84u);  // 0047B15D mov ecx, [esp+0x84]
    c.edi = Pop(c);  // 0047B164 pop edi
    c.esi = Pop(c);  // 0047B165 pop esi
    c.ebp = Pop(c);  // 0047B166 pop ebp
    W32(c.fs_base, c.ecx);  // 0047B167 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047B16E pop ebx
    c.esp = c.esp + 0x80u;  // 0047B16F add esp, 0x80
    return Ret(c);  // 0047B175 ret
}

// BroLvl_oran_TableFlip_WaitFramesLoop_47D5D0 (0047D5D0): a piece of BroLvl_oran_TableFlip (+0x460); the texts flakvierling_, flak_gunner_, event6_friendly_fighters; calls ScrString_AppendInt, BroScr_FindLevelVehicleByTargetname, ScriptString_Release, ScriptString_FromText, ScrField_SetString_46861906, BroScr_SetFlakManned, BroScr_CountAliveGunners, FUN_00473d00, Mission_Call1580A0_Undef, BroScr_WaitTillNotify08D272E5, Scr_WaitFrames; the script interface's 0x922188, 0x9221C4, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_oran_TableFlip_WaitFramesLoop_47D5D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0047D5D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0047D5D6 push 0xFFFFFFFF
    Push(c, 0x34090Eu);  // 0047D5D8 push 0x34090E
    Push(c, c.eax);  // 0047D5DD push eax
    c.eax = R32(0x921D04u);  // 0047D5DE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 0047D5E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0047D5EA sub esp, 0x14
    Push(c, c.ebx);  // 0047D5ED push ebx
    Push(c, c.ebp);  // 0047D5EE push ebp
    c.ebx = 0u;  // 0047D5EF xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0047D5F3 push esi
    Push(c, c.edi);  // 0047D5F4 push edi
    if (ua != ub) {  // 0047D5F5 jz 0x0047D5FC
        c.eax = c.eax + 0x4u;  // 0047D5F7 add eax, 0x04
        goto loc_0047D5FE;  // 0047D5FA jmp 0x0047D5FE
    }
    c.eax = 0u;  // 0047D5FC xor eax, eax
loc_0047D5FE:
    c.eax = R32(c.eax);  // 0047D5FE mov eax, [eax]
    Push(c, 0xB12702B8u);  // 0047D600 push 0xB12702B8
    Push(c, c.eax);  // 0047D605 push eax
    CallAt(c, R32(0x922188u), 0x0047D60C);  // 0047D606 call [0x00922188]
    c.esi = R32(c.esp + 0x40u);  // 0047D60C mov esi, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 0047D610 add esp, 0x04
    c.eax = c.esp;  // 0047D613 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0047D615 mov [esp+0x18], esp
    Push(c, c.esi);  // 0047D619 push esi
    Push(c, 0x7F9730u);  // 0047D61A push 0x7F9730
    Push(c, c.eax);  // 0047D61F push eax
    CallAt(c, 0x0011A7D0, 0x0047D625);  // 0047D620 call 0x0011A7D0
    c.ecx = c.esp + 0x20u;  // 0047D625 lea ecx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0047D629 add esp, 0x0C
    Push(c, c.ecx);  // 0047D62C push ecx
    CallAt(c, 0x001366B0, 0x0047D632);  // 0047D62D call 0x001366B0
    W32(c.esp + 0x20u, c.ebx);  // 0047D632 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0047D636 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0047D63A mov [esp+0x28], ebx
    Push(c, c.esi);  // 0047D63E push esi
    c.edx = c.esp + 0x44u;  // 0047D63F lea edx, [esp+0x44]
    Push(c, 0x7F9720u);  // 0047D643 push 0x7F9720
    Push(c, c.edx);  // 0047D648 push edx
    W32(c.esp + 0x40u, c.ebx);  // 0047D649 mov [esp+0x40], ebx
    CallAt(c, 0x0011A7D0, 0x0047D652);  // 0047D64D call 0x0011A7D0
    Push(c, c.ebx);  // 0047D652 push ebx
    Push(c, c.ebx);  // 0047D653 push ebx
    Push(c, c.ebx);  // 0047D654 push ebx
    Push(c, 0xD786B4Cu);  // 0047D655 push 0xD786B4C
    Push(c, c.eax);  // 0047D65A push eax
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0047D65B mov byte ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221C4u), 0x0047D666);  // 0047D660 call [0x009221C4]
    c.esp = c.esp + 0x28u;  // 0047D666 add esp, 0x28
    c.ecx = c.esp + 0x38u;  // 0047D669 lea ecx, [esp+0x38]
    c.ebp = c.eax;  // 0047D66D mov ebp, eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0047D66F mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0047D678);  // 0047D673 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0047D678 mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 0047D67F jz 0x0047D686
        c.eax = c.eax + 0x4u;  // 0047D681 add eax, 0x04
        goto loc_0047D688;  // 0047D684 jmp 0x0047D688
    }
    c.eax = 0u;  // 0047D686 xor eax, eax
loc_0047D688:
    c.edi = R32(c.eax);  // 0047D688 mov edi, [eax]
    Push(c, 0x14u);  // 0047D68A push 0x14
    CallAt(c, R32(0x922928u), 0x0047D692);  // 0047D68C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0047D692 add esp, 0x04
    if (c.eax != c.ebx) {  // 0047D697 jz 0x0047D6B1
        W32(c.eax, 0x7F4AF4u);  // 0047D699 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x473E50u);  // 0047D69F mov dword ptr [eax+0x04], 0x473E50
        W32(c.eax + 0x8u, c.edi);  // 0047D6A6 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 0047D6A9 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.esi);  // 0047D6AC mov [eax+0x10], esi
        goto loc_0047D6B3;  // 0047D6AF jmp 0x0047D6B3
    }
    c.eax = 0u;  // 0047D6B1 xor eax, eax
loc_0047D6B3:
    Push(c, c.ebx);  // 0047D6B3 push ebx
    Push(c, c.eax);  // 0047D6B4 push eax
    Push(c, c.edi);  // 0047D6B5 push edi
    Push(c, c.ebx);  // 0047D6B6 push ebx
    Push(c, c.ebx);  // 0047D6B7 push ebx
    Push(c, c.ebx);  // 0047D6B8 push ebx
    CallAt(c, R32(0x92216Cu), 0x0047D6BF);  // 0047D6B9 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0047D6BF add esp, 0x14
    c.ecx = c.esp;  // 0047D6C2 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0047D6C4 mov [esp+0x3C], esp
    Push(c, 0x7F9704u);  // 0047D6C8 push 0x7F9704
    CallAt(c, 0x0011EB50, 0x0047D6D2);  // 0047D6CD call 0x0011EB50
    Push(c, c.ecx);  // 0047D6D2 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0047D6D3 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 0047D6D7 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0047D6D9 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 0047D6DD mov [eax], ecx
    CallAt(c, 0x0012F990, 0x0047D6E4);  // 0047D6DF call 0x0012F990
    c.esp = c.esp + 0x4u;  // 0047D6E4 add esp, 0x04
    c.eax = c.esp;  // 0047D6E7 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0047D6E9 mov [esp+0x3C], esp
    W8(c.eax, uint8_t(0x1u));  // 0047D6ED mov byte ptr [eax], 0x01
    c.edx = R32(c.esp + 0x14u);  // 0047D6F0 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 0047D6F4 push ecx
    c.eax = c.esp;  // 0047D6F5 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0047D6F7 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0047D6FB mov [eax], edx
    CallAt(c, 0x0015AA80, 0x0047D702);  // 0047D6FD call 0x0015AA80
    c.ecx = R32(c.esp + 0x18u);  // 0047D702 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0047D706 add esp, 0x04
    W32(c.esp + 0x3Cu, c.esp);  // 0047D709 mov [esp+0x3C], esp
    c.eax = c.esp;  // 0047D70D mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 0047D70F lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0047D713 push edx
    W32(c.eax, c.ecx);  // 0047D714 mov [eax], ecx
    CallAt(c, 0x00147C00, 0x0047D71B);  // 0047D716 call 0x00147C00
    c.eax = R32(c.eax);  // 0047D71B mov eax, [eax]
    c.ecx = 0u;  // 0047D71D xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 0047D71F add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 0047D725 setl cl
    c.eax = c.ecx;  // 0047D728 mov eax, ecx
    if (c.eax == c.ebx) goto loc_0047D753;  // 0047D72C jz 0x0047D753
    Push(c, c.ecx);  // 0047D72E push ecx
    c.edx = c.esp;  // 0047D72F mov edx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0047D731 mov [esp+0x3C], esp
    Push(c, c.esi);  // 0047D735 push esi
    Push(c, c.edx);  // 0047D736 push edx
    CallAt(c, 0x00473D00, 0x0047D73C);  // 0047D737 call 0x00473D00
    c.ecx = R32(c.esp + 0x1Cu);  // 0047D73C mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0047D740 add esp, 0x04
    c.eax = c.esp;  // 0047D743 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0047D745 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 0047D749 mov [eax], ecx
    CallAt(c, 0x00159DE0, 0x0047D750);  // 0047D74B call 0x00159DE0
    c.esp = c.esp + 0x8u;  // 0047D750 add esp, 0x08
loc_0047D753:
    c.edx = R32(c.esp + 0x10u);  // 0047D753 mov edx, [esp+0x10]
    Push(c, c.ecx);  // 0047D757 push ecx
    c.eax = c.esp;  // 0047D758 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0047D75A mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 0047D75E mov [eax], edx
    CallAt(c, 0x00120630, 0x0047D765);  // 0047D760 call 0x00120630
    c.eax = c.esp;  // 0047D765 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0047D767 mov [esp+0x3C], esp
    Push(c, c.esi);  // 0047D76B push esi
    Push(c, c.eax);  // 0047D76C push eax
    CallAt(c, 0x00473D00, 0x0047D772);  // 0047D76D call 0x00473D00
    c.ecx = R32(c.esp + 0x1Cu);  // 0047D772 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0047D776 add esp, 0x04
    c.eax = c.esp;  // 0047D779 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0047D77B mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 0047D77F mov [eax], ecx
    CallAt(c, 0x00159DE0, 0x0047D786);  // 0047D781 call 0x00159DE0
    Push(c, c.ebx);  // 0047D786 push ebx
    CallAt(c, 0x0011E540, 0x0047D78C);  // 0047D787 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0047D78C add esp, 0x0C
    goto loc_0047D753;  // 0047D78F jmp 0x0047D753
}

// BroLvl_oran_Event4StukaTaxiSound_Wait_48D870 (0048D870): the texts vehicle_hanger2_stuka, targetname, event4_stuka_taxi_start, Stuka_Taxi; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221C4, 0x9221D0, 0x922928, 0x92216C, 0x9221DC; an SEH frame
void BroLvl_oran_Event4StukaTaxiSound_Wait_48D870(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0048D870 push 0xFFFFFFFF
    Push(c, 0x34159Fu);  // 0048D872 push 0x34159F
    c.eax = R32(c.fs_base);  // 0048D877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048D87D push eax
    W32(c.fs_base, c.esp);  // 0048D87E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0048D885 sub esp, 0x08
    Push(c, c.ebx);  // 0048D888 push ebx
    Push(c, c.esi);  // 0048D889 push esi
    Push(c, c.edi);  // 0048D88A push edi
    Push(c, 0x7FA5B8u);  // 0048D88B push 0x7FA5B8
    c.ecx = c.esp + 0x10u;  // 0048D890 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0048D899);  // 0048D894 call 0x0011EB50
    Push(c, 0x0u);  // 0048D899 push 0x00
    Push(c, 0x0u);  // 0048D89B push 0x00
    Push(c, 0x0u);  // 0048D89D push 0x00
    c.eax = c.esp + 0x18u;  // 0048D89F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0048D8A3 push 0xD786B4C
    Push(c, c.eax);  // 0048D8A8 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0048D8A9 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0048D8B7);  // 0048D8B1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0048D8B7 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0048D8BA lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0048D8BE mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0048D8C0 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048D8CD);  // 0048D8C8 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0048D8CD push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0048D8D2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048D8DB);  // 0048D8D6 call 0x0011EB50
    Push(c, 0x7FA5D0u);  // 0048D8DB push 0x7FA5D0
    c.ecx = c.esp + 0x10u;  // 0048D8E0 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0x1u);  // 0048D8E4 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011EB50, 0x0048D8F1);  // 0048D8EC call 0x0011EB50
    Push(c, 0x0u);  // 0048D8F1 push 0x00
    Push(c, 0x0u);  // 0048D8F3 push 0x00
    c.ecx = c.esp + 0x18u;  // 0048D8F5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0048D8F9 push ecx
    c.edx = c.esp + 0x18u;  // 0048D8FA lea edx, [esp+0x18]
    Push(c, c.edx);  // 0048D8FE push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0048D8FF mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221D0u), 0x0048D90A);  // 0048D904 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0048D90A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0048D90D lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 0048D911 mov ebx, eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0048D913 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x0048D91D);  // 0048D918 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0048D91D lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0048D921 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048D92E);  // 0048D929 call 0x0011D640
    Push(c, 0xCu);  // 0048D92E push 0x0C
    CallAt(c, R32(0x922928u), 0x0048D936);  // 0048D930 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0048D936 add esp, 0x04
    if (c.eax != 0) {  // 0048D93B jz 0x0048D94F
        W32(c.eax, 0x7F5BA0u);  // 0048D93D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x480B90u);  // 0048D943 mov dword ptr [eax+0x04], 0x480B90
        W32(c.eax + 0x8u, c.esi);  // 0048D94A mov [eax+0x08], esi
        goto loc_0048D951;  // 0048D94D jmp 0x0048D951
    }
    c.eax = 0u;  // 0048D94F xor eax, eax
loc_0048D951:
    Push(c, 0x0u);  // 0048D951 push 0x00
    Push(c, c.eax);  // 0048D953 push eax
    Push(c, c.esi);  // 0048D954 push esi
    Push(c, 0x0u);  // 0048D955 push 0x00
    Push(c, 0x0u);  // 0048D957 push 0x00
    Push(c, 0x0u);  // 0048D959 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048D961);  // 0048D95B call [0x0092216C]
    Push(c, 0xCu);  // 0048D961 push 0x0C
    CallAt(c, R32(0x922928u), 0x0048D969);  // 0048D963 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0048D969 add esp, 0x1C
    if (c.eax != 0) {  // 0048D96E jz 0x0048D982
        W32(c.eax, 0x7F5BA0u);  // 0048D970 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46D6C0u);  // 0048D976 mov dword ptr [eax+0x04], 0x46D6C0
        W32(c.eax + 0x8u, c.esi);  // 0048D97D mov [eax+0x08], esi
        goto loc_0048D984;  // 0048D980 jmp 0x0048D984
    }
    c.eax = 0u;  // 0048D982 xor eax, eax
loc_0048D984:
    Push(c, 0x0u);  // 0048D984 push 0x00
    Push(c, c.eax);  // 0048D986 push eax
    Push(c, c.esi);  // 0048D987 push esi
    Push(c, 0x0u);  // 0048D988 push 0x00
    Push(c, 0x0u);  // 0048D98A push 0x00
    Push(c, 0x0u);  // 0048D98C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048D994);  // 0048D98E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0048D994 add esp, 0x18
    Push(c, 0x7FAC98u);  // 0048D997 push 0x7FAC98
    c.ecx = c.esp + 0x14u;  // 0048D99C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048D9A5);  // 0048D9A0 call 0x0011EB50
    Push(c, 0x0u);  // 0048D9A5 push 0x00
    Push(c, 0x0u);  // 0048D9A7 push 0x00
    Push(c, 0x0u);  // 0048D9A9 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0048D9AB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0048D9AF push eax
    Push(c, c.esi);  // 0048D9B0 push esi
    W32(c.esp + 0x30u, 0x3u);  // 0048D9B1 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221DCu), 0x0048D9BF);  // 0048D9B9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0048D9BF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0048D9C2 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0048D9C6 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048D9D3);  // 0048D9CE call 0x0011D640
    Push(c, 0x40900000u);  // 0048D9D3 push 0x40900000
    CallAt(c, 0x0011E4F0, 0x0048D9DD);  // 0048D9D8 call 0x0011E4F0
    LoadSS(c, 0, R32(0x922EACu));  // 0048D9DD movss xmm0, dword ptr [0x00922EAC]
    c.edi = R32(c.esp + 0x2Cu);  // 0048D9E5 mov edi, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0048D9E9 add esp, 0x04
    Push(c, 0x14u);  // 0048D9EC push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0048D9EE movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x0048D9FA);  // 0048D9F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0048D9FA add esp, 0x04
    if (c.edi == 0xFFFFFFFFu) {  // 0048DA00 jnz 0x0048DA22
        if (c.eax == 0) goto loc_0048DA42;  // 0048DA04 jz 0x0048DA42
        c.ecx = R32(c.esp + 0x28u);  // 0048DA06 mov ecx, [esp+0x28]
        W32(c.eax, 0x7F8FE8u);  // 0048DA0A mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048DA10 mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.esi);  // 0048DA17 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0048DA1A mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ecx);  // 0048DA1D mov [eax+0x10], ecx
        goto loc_0048DA44;  // 0048DA20 jmp 0x0048DA44
    }
    if (c.eax == 0) goto loc_0048DA42;  // 0048DA24 jz 0x0048DA42
    c.ecx = R32(c.esp + 0x28u);  // 0048DA26 mov ecx, [esp+0x28]
    W32(c.eax, 0x7F8FE8u);  // 0048DA2A mov dword ptr [eax], 0x7F8FE8
    W32(c.eax + 0x4u, 0x489870u);  // 0048DA30 mov dword ptr [eax+0x04], 0x489870
    W32(c.eax + 0x8u, c.esi);  // 0048DA37 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.edi);  // 0048DA3A mov [eax+0x0C], edi
    W32(c.eax + 0x10u, c.ecx);  // 0048DA3D mov [eax+0x10], ecx
    goto loc_0048DA44;  // 0048DA40 jmp 0x0048DA44
loc_0048DA42:
    c.eax = 0u;  // 0048DA42 xor eax, eax
loc_0048DA44:
    Push(c, 0x0u);  // 0048DA44 push 0x00
    Push(c, c.eax);  // 0048DA46 push eax
    Push(c, c.esi);  // 0048DA47 push esi
    Push(c, 0x0u);  // 0048DA48 push 0x00
    Push(c, 0x0u);  // 0048DA4A push 0x00
    Push(c, 0x0u);  // 0048DA4C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048DA54);  // 0048DA4E call [0x0092216C]
    c.edx = R32(0x921D04u);  // 0048DA54 mov edx, [0x00921D04]
    c.ecx = R32(c.esp + 0x2Cu);  // 0048DA5A mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0048DA5E add esp, 0x18
    W8(c.edx + 0x984u, uint8_t(0x1u));  // 0048DA61 mov byte ptr [edx+0x984], 0x01
    c.eax = R32(0x921D04u);  // 0048DA68 mov eax, [0x00921D04]
    c.edi = Pop(c);  // 0048DA6D pop edi
    c.esi = Pop(c);  // 0048DA6E pop esi
    W8(c.eax + 0x8F0u, uint8_t(0x0u));  // 0048DA6F mov byte ptr [eax+0x8F0], 0x00
    W32(c.fs_base, c.ecx);  // 0048DA76 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048DA7D pop ebx
    c.esp = c.esp + 0x14u;  // 0048DA7E add esp, 0x14
    return Ret(c);  // 0048DA81 ret
}

// BroLvl_oran_Block_Backward_Progression_RunOn_491380 (00491380): the texts oran_event3::Block_Backward_Progression, door_office_room2_0, targetname, node_hawkins_at_hangers, convoy0, convoy1, convoy4; calls Scr_HashName, ScriptString_FromText, FUN_004910b0, ScriptString_Release, BroLvl_oran_RemoveVehicleByName; the script interface's 0x9221C0, 0x9221C4, 0x922540, 0x9221CC, 0x922AC0, 0x922AB8, 0x9226F8, 0x922688, 0x922710, 0x9224A8; an SEH frame
void BroLvl_oran_Block_Backward_Progression_RunOn_491380(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00491380 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00491386 push 0xFFFFFFFF
    Push(c, 0x341935u);  // 00491388 push 0x341935
    Push(c, c.eax);  // 0049138D push eax
    W32(c.fs_base, c.esp);  // 0049138E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00491395 sub esp, 0x3C
    Push(c, c.esi);  // 00491398 push esi
    c.eax = c.esp + 0xCu;  // 00491399 lea eax, [esp+0x0C]
    Push(c, 0x7FAE20u);  // 0049139D push 0x7FAE20
    Push(c, c.eax);  // 004913A2 push eax
    CallAt(c, 0x0011D890, 0x004913A8);  // 004913A3 call 0x0011D890
    c.eax = R32(c.eax);  // 004913A8 mov eax, [eax]
    c.ecx = R32(c.esp + 0x58u);  // 004913AA mov ecx, [esp+0x58]
    Push(c, c.eax);  // 004913AE push eax
    Push(c, 0xE2A210CFu);  // 004913AF push 0xE2A210CF
    Push(c, c.ecx);  // 004913B4 push ecx
    CallAt(c, R32(0x9221C0u), 0x004913BB);  // 004913B5 call [0x009221C0]
    c.edx = R32(0x921D04u);  // 004913BB mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x95Cu);  // 004913C1 mov eax, [edx+0x95C]
    c.esp = c.esp + 0x14u;  // 004913C7 add esp, 0x14
    if (c.eax != 0x2u) {  // 004913CD jz 0x00491420
        Push(c, 0x7FAE0Cu);  // 004913CF push 0x7FAE0C
        c.ecx = c.esp + 0xCu;  // 004913D4 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x004913DD);  // 004913D8 call 0x0011EB50
        Push(c, c.ecx);  // 004913DD push ecx
        W32(c.esp + 0x10u, c.esp);  // 004913DE mov [esp+0x10], esp
        c.esi = c.esp;  // 004913E2 mov esi, esp
        Push(c, 0x0u);  // 004913E4 push 0x00
        Push(c, 0x0u);  // 004913E6 push 0x00
        Push(c, 0x0u);  // 004913E8 push 0x00
        c.eax = c.esp + 0x18u;  // 004913EA lea eax, [esp+0x18]
        Push(c, 0xD786B4Cu);  // 004913EE push 0xD786B4C
        Push(c, c.eax);  // 004913F3 push eax
        W32(c.esp + 0x60u, 0x0u);  // 004913F4 mov dword ptr [esp+0x60], 0x00
        CallAt(c, R32(0x9221C4u), 0x00491402);  // 004913FC call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00491402 add esp, 0x14
        W32(c.esi, c.eax);  // 00491405 mov [esi], eax
        CallAt(c, 0x004910B0, 0x0049140C);  // 00491407 call 0x004910B0
        c.esp = c.esp + 0x4u;  // 0049140C add esp, 0x04
        c.ecx = c.esp + 0x8u;  // 0049140F lea ecx, [esp+0x08]
        W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00491413 mov dword ptr [esp+0x48], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00491420);  // 0049141B call 0x0011D640
    }
    c.ecx = R32(0x921D04u);  // 00491420 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x948u);  // 00491426 mov eax, [ecx+0x948]
    Push(c, c.eax);  // 0049142C push eax
    CallAt(c, R32(0x922540u), 0x00491433);  // 0049142D call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00491433 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00491436 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0049143B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00491444);  // 0049143F call 0x0011EB50
    Push(c, 0x7FADF4u);  // 00491444 push 0x7FADF4
    c.ecx = c.esp + 0xCu;  // 00491449 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0x1u);  // 0049144D mov dword ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x0049145A);  // 00491455 call 0x0011EB50
    Push(c, 0x0u);  // 0049145A push 0x00
    Push(c, 0x0u);  // 0049145C push 0x00
    c.edx = c.esp + 0x14u;  // 0049145E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00491462 push edx
    c.eax = c.esp + 0x14u;  // 00491463 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00491467 push eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 00491468 mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221CCu), 0x00491473);  // 0049146D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00491473 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 00491479 mov [esp+0x04], eax
    if (ua == ub) {  // 0049147D jnz 0x00491487
        W32(c.esp + 0x4u, 0x0u);  // 0049147F mov dword ptr [esp+0x04], 0x00
    }
    c.ecx = c.esp + 0x8u;  // 00491487 lea ecx, [esp+0x08]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0049148B mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00491495);  // 00491490 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00491495 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00491499 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004914A6);  // 004914A1 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004914A6 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 004914AA push ecx
    c.edx = c.esp + 0x2Cu;  // 004914AB lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004914AF push edx
    CallAt(c, R32(0x922AC0u), 0x004914B6);  // 004914B0 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 004914B6 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 004914B8 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 004914BC mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0xCu);  // 004914BF mov ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 004914C3 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 004914C7 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004914CA push ecx
    c.edx = c.esp + 0x40u;  // 004914CB lea edx, [esp+0x40]
    Push(c, c.edx);  // 004914CF push edx
    W32(c.esp + 0x28u, c.eax);  // 004914D0 mov [esp+0x28], eax
    CallAt(c, R32(0x922AB8u), 0x004914DA);  // 004914D4 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 004914DA mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004914DC mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004914E0 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 004914E3 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004914E7 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 004914EA push 0x01
    W32(c.esp + 0x38u, c.eax);  // 004914EC mov [esp+0x38], eax
    c.eax = R32(0x921D04u);  // 004914F0 mov eax, [0x00921D04]
    c.ecx = c.esp + 0x24u;  // 004914F5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004914F9 push ecx
    c.ecx = R32(c.eax + 0x85Cu);  // 004914FA mov ecx, [eax+0x85C]
    c.edx = c.esp + 0x34u;  // 00491500 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00491504 push edx
    Push(c, c.ecx);  // 00491505 push ecx
    CallAt(c, R32(0x9226F8u), 0x0049150C);  // 00491506 call [0x009226F8]
    c.eax = R32(0x921D04u);  // 0049150C mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x85Cu);  // 00491511 mov ecx, [eax+0x85C]
    c.edx = c.esp + 0x24u;  // 00491517 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0049151B push edx
    Push(c, c.ecx);  // 0049151C push ecx
    CallAt(c, R32(0x922688u), 0x00491523);  // 0049151D call [0x00922688]
    c.edx = R32(0x921D04u);  // 00491523 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x85Cu);  // 00491529 mov eax, [edx+0x85C]
    Push(c, 0x70B89A4u);  // 0049152F push 0x70B89A4
    Push(c, 0x70B89A4u);  // 00491534 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 00491539 push 0x70B89A4
    Push(c, c.eax);  // 0049153E push eax
    CallAt(c, R32(0x922710u), 0x00491545);  // 0049153F call [0x00922710]
    c.esp = c.esp + 0x34u;  // 00491545 add esp, 0x34
    c.ecx = c.esp;  // 00491548 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0049154A mov [esp+0x10], esp
    Push(c, 0x7FA4C4u);  // 0049154E push 0x7FA4C4
    CallAt(c, 0x0011EB50, 0x00491558);  // 00491553 call 0x0011EB50
    CallAt(c, 0x00485F70, 0x0049155D);  // 00491558 call 0x00485F70
    c.ecx = c.esp;  // 0049155D mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0049155F mov [esp+0x10], esp
    Push(c, 0x7FA470u);  // 00491563 push 0x7FA470
    CallAt(c, 0x0011EB50, 0x0049156D);  // 00491568 call 0x0011EB50
    CallAt(c, 0x00485F70, 0x00491572);  // 0049156D call 0x00485F70
    c.ecx = c.esp;  // 00491572 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00491574 mov [esp+0x10], esp
    Push(c, 0x7F91ACu);  // 00491578 push 0x7F91AC
    CallAt(c, 0x0011EB50, 0x00491582);  // 0049157D call 0x0011EB50
    CallAt(c, 0x00485F70, 0x00491587);  // 00491582 call 0x00485F70
    c.ecx = R32(0x921D04u);  // 00491587 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x988u);  // 0049158D mov edx, [ecx+0x988]
    Push(c, c.edx);  // 00491593 push edx
    CallAt(c, R32(0x9224A8u), 0x0049159A);  // 00491594 call [0x009224A8]
    c.ecx = R32(c.esp + 0x48u);  // 0049159A mov ecx, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 0049159E add esp, 0x08
    W32(c.fs_base, c.ecx);  // 004915A1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004915A8 pop esi
    c.esp = c.esp + 0x48u;  // 004915A9 add esp, 0x48
    return Ret(c);  // 004915AC ret
}

// BroLvl_oran_Event6Flakvierling_WaitTill_4A5C00 (004A5C00): the texts flakvierling_1, ORA_E06LAU_BLO_Ithinkthat; calls BroLvl_oran_FindLevelVehicleByTargetname_SetHealth_flakvierling_0, BroLvl_oran_Event7Door, BroLvl_oran_Event7StrafePlanes, Scr_WaitTill, ScriptString_FromText, BroScr_VehicleGunnersByName, BroLvl_oran_Call_474FA0, Scr_Wait; the script interface's 0x922928, 0x92216C, 0x9221A4, 0x922364, 0x92281C
void BroLvl_oran_Event6Flakvierling_WaitTill_4A5C00(X86Context& c) {
    Push(c, c.ecx);  // 004A5C00 push ecx
    Push(c, c.esi);  // 004A5C01 push esi
    CallAt(c, 0x004A2480, 0x004A5C07);  // 004A5C02 call 0x004A2480
    c.eax = R32(0x921D04u);  // 004A5C07 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004A5C0E jz 0x004A5C15
        c.eax = c.eax + 0x4u;  // 004A5C10 add eax, 0x04
        goto loc_004A5C17;  // 004A5C13 jmp 0x004A5C17
    }
    c.eax = 0u;  // 004A5C15 xor eax, eax
loc_004A5C17:
    c.esi = R32(c.eax);  // 004A5C17 mov esi, [eax]
    Push(c, 0xCu);  // 004A5C19 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A5C21);  // 004A5C1B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A5C21 add esp, 0x04
    if (c.eax != 0) {  // 004A5C26 jz 0x004A5C3A
        W32(c.eax, 0x7F5BA0u);  // 004A5C28 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x472680u);  // 004A5C2E mov dword ptr [eax+0x04], 0x472680
        W32(c.eax + 0x8u, c.esi);  // 004A5C35 mov [eax+0x08], esi
        goto loc_004A5C3C;  // 004A5C38 jmp 0x004A5C3C
    }
    c.eax = 0u;  // 004A5C3A xor eax, eax
loc_004A5C3C:
    Push(c, 0x0u);  // 004A5C3C push 0x00
    Push(c, c.eax);  // 004A5C3E push eax
    Push(c, c.esi);  // 004A5C3F push esi
    Push(c, 0x0u);  // 004A5C40 push 0x00
    Push(c, 0x0u);  // 004A5C42 push 0x00
    Push(c, 0x0u);  // 004A5C44 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A5C4C);  // 004A5C46 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A5C4C add esp, 0x18
    CallAt(c, 0x00493090, 0x004A5C54);  // 004A5C4F call 0x00493090
    CallAt(c, 0x004885B0, 0x004A5C59);  // 004A5C54 call 0x004885B0
    c.eax = R32(0x921D04u);  // 004A5C59 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004A5C60 jz 0x004A5C67
        c.ecx = c.eax + 0x4u;  // 004A5C62 lea ecx, [eax+0x04]
        goto loc_004A5C69;  // 004A5C65 jmp 0x004A5C69
    }
    c.ecx = 0u;  // 004A5C67 xor ecx, ecx
loc_004A5C69:
    c.eax = 0x90F77CDFu;  // 004A5C69 mov eax, 0x90F77CDF
    Push(c, c.eax);  // 004A5C6E push eax
    Push(c, c.ecx);  // 004A5C6F push ecx
    c.ecx = R32(c.ecx);  // 004A5C70 mov ecx, [ecx]
    c.eax = c.esp;  // 004A5C72 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004A5C74 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004A5C78 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A5C7F);  // 004A5C7A call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004A5C7F add esp, 0x04
    c.ecx = c.esp;  // 004A5C82 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004A5C84 mov [esp+0x08], esp
    Push(c, 0x7F8CB8u);  // 004A5C88 push 0x7F8CB8
    CallAt(c, 0x0011EB50, 0x004A5C92);  // 004A5C8D call 0x0011EB50
    CallAt(c, 0x001504E0, 0x004A5C97);  // 004A5C92 call 0x001504E0
    c.ecx = c.esp;  // 004A5C97 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004A5C99 mov [esp+0x08], esp
    Push(c, 0x7FC5F4u);  // 004A5C9D push 0x7FC5F4
    CallAt(c, 0x0011EB50, 0x004A5CA7);  // 004A5CA2 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004A5CA7 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004A5CAD push ecx
    c.ecx = R32(c.edx + 0x850u);  // 004A5CAE mov ecx, [edx+0x850]
    c.eax = c.esp;  // 004A5CB4 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004A5CB6 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004A5CBA mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x004A5CC1);  // 004A5CBC call 0x00474FA0
    Push(c, 0x3E800000u);  // 004A5CC1 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x004A5CCB);  // 004A5CC6 call 0x0011E4F0
    c.edx = R32(0x921D04u);  // 004A5CCB mov edx, [0x00921D04]
    c.esi = R32(c.edx + 0x850u);  // 004A5CD1 mov esi, [edx+0x850]
    Push(c, 0xCu);  // 004A5CD7 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A5CDF);  // 004A5CD9 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 004A5CDF add esp, 0x10
    if (c.eax != 0) {  // 004A5CE4 jz 0x004A5CF8
        W32(c.eax, 0x7F5BA0u);  // 004A5CE6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x494F70u);  // 004A5CEC mov dword ptr [eax+0x04], 0x494F70
        W32(c.eax + 0x8u, c.esi);  // 004A5CF3 mov [eax+0x08], esi
        goto loc_004A5CFA;  // 004A5CF6 jmp 0x004A5CFA
    }
    c.eax = 0u;  // 004A5CF8 xor eax, eax
loc_004A5CFA:
    Push(c, 0x0u);  // 004A5CFA push 0x00
    Push(c, c.eax);  // 004A5CFC push eax
    Push(c, c.esi);  // 004A5CFD push esi
    Push(c, 0x0u);  // 004A5CFE push 0x00
    Push(c, 0x0u);  // 004A5D00 push 0x00
    Push(c, 0x0u);  // 004A5D02 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A5D0A);  // 004A5D04 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004A5D0A mov eax, [0x00921D04]
    c.esi = R32(c.eax + 0x84Cu);  // 004A5D0F mov esi, [eax+0x84C]
    Push(c, 0xCu);  // 004A5D15 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A5D1D);  // 004A5D17 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004A5D1D add esp, 0x1C
    if (c.eax != 0) {  // 004A5D22 jz 0x004A5D36
        W32(c.eax, 0x7F5BA0u);  // 004A5D24 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x494F70u);  // 004A5D2A mov dword ptr [eax+0x04], 0x494F70
        W32(c.eax + 0x8u, c.esi);  // 004A5D31 mov [eax+0x08], esi
        goto loc_004A5D38;  // 004A5D34 jmp 0x004A5D38
    }
    c.eax = 0u;  // 004A5D36 xor eax, eax
loc_004A5D38:
    Push(c, 0x0u);  // 004A5D38 push 0x00
    Push(c, c.eax);  // 004A5D3A push eax
    Push(c, c.esi);  // 004A5D3B push esi
    Push(c, 0x0u);  // 004A5D3C push 0x00
    Push(c, 0x0u);  // 004A5D3E push 0x00
    Push(c, 0x0u);  // 004A5D40 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A5D48);  // 004A5D42 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004A5D48 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004A5D4D add esp, 0x18
    if (c.eax != 0) {  // 004A5D52 jz 0x004A5D59
        c.eax = c.eax + 0x4u;  // 004A5D54 add eax, 0x04
        goto loc_004A5D5B;  // 004A5D57 jmp 0x004A5D5B
    }
    c.eax = 0u;  // 004A5D59 xor eax, eax
loc_004A5D5B:
    c.ecx = R32(c.eax);  // 004A5D5B mov ecx, [eax]
    Push(c, 0x4B5355FFu);  // 004A5D5D push 0x4B5355FF
    Push(c, c.ecx);  // 004A5D62 push ecx
    CallAt(c, R32(0x9221A4u), 0x004A5D69);  // 004A5D63 call [0x009221A4]
    Push(c, 0x40000000u);  // 004A5D69 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004A5D73);  // 004A5D6E call 0x0011E4F0
    Push(c, 0xAB23E882u);  // 004A5D73 push 0xAB23E882
    CallAt(c, R32(0x922364u), 0x004A5D7E);  // 004A5D78 call [0x00922364]
    c.edx = R32(0x921D04u);  // 004A5D7E mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 004A5D84 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 004A5D8A push 0x01
    Push(c, c.eax);  // 004A5D8C push eax
    CallAt(c, R32(0x92281Cu), 0x004A5D93);  // 004A5D8D call [0x0092281C]
    c.eax = R32(0x921D04u);  // 004A5D93 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004A5D98 add esp, 0x18
    if (c.eax != 0) {  // 004A5D9D jz 0x004A5DA4
        c.eax = c.eax + 0x4u;  // 004A5D9F add eax, 0x04
        goto loc_004A5DA6;  // 004A5DA2 jmp 0x004A5DA6
    }
    c.eax = 0u;  // 004A5DA4 xor eax, eax
loc_004A5DA6:
    c.esi = R32(c.eax);  // 004A5DA6 mov esi, [eax]
    Push(c, 0xCu);  // 004A5DA8 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A5DB0);  // 004A5DAA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A5DB0 add esp, 0x04
    if (c.eax != 0) {  // 004A5DB5 jz 0x004A5DC9
        W32(c.eax, 0x7F5BA0u);  // 004A5DB7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4666A0u);  // 004A5DBD mov dword ptr [eax+0x04], 0x4666A0
        W32(c.eax + 0x8u, c.esi);  // 004A5DC4 mov [eax+0x08], esi
        goto loc_004A5DCB;  // 004A5DC7 jmp 0x004A5DCB
    }
    c.eax = 0u;  // 004A5DC9 xor eax, eax
loc_004A5DCB:
    Push(c, 0x0u);  // 004A5DCB push 0x00
    Push(c, c.eax);  // 004A5DCD push eax
    Push(c, c.esi);  // 004A5DCE push esi
    Push(c, 0x0u);  // 004A5DCF push 0x00
    Push(c, 0x0u);  // 004A5DD1 push 0x00
    Push(c, 0x0u);  // 004A5DD3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A5DDB);  // 004A5DD5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A5DDB add esp, 0x18
    c.esi = Pop(c);  // 004A5DDE pop esi
    c.ecx = Pop(c);  // 004A5DDF pop ecx
    return Ret(c);  // 004A5DE0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00466720) { decomp::BroLvl_oran_Event7FuelDepotExplosions_Wait_466720(ctx); }
DECOMP_FUNC(0046AA20) { decomp::BroLvl_oran_WaitTill_46AA20(ctx); }
DECOMP_FUNC(0046C3F0) { decomp::BroLvl_oran_WaitFrames_46C3F0(ctx); }
DECOMP_FUNC(0046E850) { decomp::BroLvl_oran_WaitTillLoop_46E850(ctx); }
DECOMP_FUNC(00473ADA) { decomp::BroLvl_oran_WaitLoop_473ADA(ctx); }
DECOMP_FUNC(00474080) { decomp::BroLvl_oran_FlakvierlingGuys_WaitFramesLoop_474080(ctx); }
DECOMP_FUNC(00476CC0) { decomp::BroLvl_oran_Event2AxisGroup2_WaitTill_476CC0(ctx); }
DECOMP_FUNC(004786E0) { decomp::BroLvl_oran_Cleanup_Window_Shooters_WaitTillLoop_4786E0(ctx); }
DECOMP_FUNC(004797B0) { decomp::BroLvl_oran_MotorpoolMgGuy_WaitLoop_4797B0(ctx); }
DECOMP_FUNC(0047AE90) { decomp::BroLvl_oran_DroneMuzzleFlash_RunOnLoop_47AE90(ctx); }
DECOMP_FUNC(0047D5D0) { decomp::BroLvl_oran_TableFlip_WaitFramesLoop_47D5D0(ctx); }
DECOMP_FUNC(0048D870) { decomp::BroLvl_oran_Event4StukaTaxiSound_Wait_48D870(ctx); }
DECOMP_FUNC(00491380) { decomp::BroLvl_oran_Block_Backward_Progression_RunOn_491380(ctx); }
DECOMP_FUNC(004A5C00) { decomp::BroLvl_oran_Event6Flakvierling_WaitTill_4A5C00(ctx); }
