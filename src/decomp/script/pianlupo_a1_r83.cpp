// script / PIANLUPO mission section, agent 1 round 83: pianlupo level script functions (one per code shape; the functions of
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

// BroLvl_piano_lupo_Ev4BridgeDestroy_WaitOnObject_60C8D0 (0060C8D0): the texts piano_lupo_zone07, ev4_bridge, ev4_bridge_d, ev4_bridge_chunk1, sbm27, ev4_bridge_chunk2, sbm28, ev4_bridge_chunk3, sbm29, ev4_bridge_chunk4, sbm30, ev4_bridge_chunk5, sbm31, ev4_bridge_chunk6, sbm32, ev4_bridge_chunk7, sbm33, ev4_bridge_chunk8, sbm34, ev4_bridge_chunk9, sbm24, ev4_bridge_chunk10, sbm25, ev4_bridge_chunk11, sbm26, ev4_bridge_chunk12, sbm35, fall_in_water, animroot, ev4_bridge_exp, event4_BridgeExplosion; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, ScriptString_Copy, Scr_WaitTill, Scr_Wait; the script interface's 0x922494, 0x9221C4, 0x922C44, 0x922568, 0x922564, 0x922A30, 0x922A34, 0x922540; an SEH frame
void BroLvl_piano_lupo_Ev4BridgeDestroy_WaitOnObject_60C8D0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0060C8D0 push 0xFFFFFFFF
    Push(c, 0x353AD8u);  // 0060C8D2 push 0x353AD8
    c.eax = R32(c.fs_base);  // 0060C8D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060C8DD push eax
    W32(c.fs_base, c.esp);  // 0060C8DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0060C8E5 sub esp, 0x3C
    Push(c, c.ebx);  // 0060C8E8 push ebx
    Push(c, c.ebp);  // 0060C8E9 push ebp
    Push(c, c.esi);  // 0060C8EA push esi
    Push(c, c.edi);  // 0060C8EB push edi
    Push(c, 0x80E9B0u);  // 0060C8EC push 0x80E9B0
    c.ecx = c.esp + 0x14u;  // 0060C8F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060C8FA);  // 0060C8F5 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0060C8FA lea eax, [esp+0x10]
    Push(c, c.eax);  // 0060C8FE push eax
    W32(c.esp + 0x58u, 0x0u);  // 0060C8FF mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x922494u), 0x0060C90D);  // 0060C907 call [0x00922494]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0060C90D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0060C910 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0060C913 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0060C917 mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 0060C919 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060C922);  // 0060C91D call 0x0011D640
    Push(c, c.edi);  // 0060C922 push edi
    CallAt(c, 0x0011E780, 0x0060C928);  // 0060C923 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0060C928 add esp, 0x04
    Push(c, 0x80E9A4u);  // 0060C92B push 0x80E9A4
    c.ecx = c.esp + 0x14u;  // 0060C930 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060C939);  // 0060C934 call 0x0011EB50
    Push(c, 0x0u);  // 0060C939 push 0x00
    Push(c, 0x0u);  // 0060C93B push 0x00
    Push(c, 0x0u);  // 0060C93D push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0060C93F lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060C943 push 0xD786B4C
    Push(c, c.ecx);  // 0060C948 push ecx
    W32(c.esp + 0x68u, 0x1u);  // 0060C949 mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221C4u), 0x0060C957);  // 0060C951 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060C957 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060C95A lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 0060C95E mov [esp+0x1C], eax
    W32(c.esp + 0x54u, c.esi);  // 0060C962 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060C96B);  // 0060C966 call 0x0011D640
    Push(c, 0x80E994u);  // 0060C96B push 0x80E994
    c.ecx = c.esp + 0x14u;  // 0060C970 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060C979);  // 0060C974 call 0x0011EB50
    Push(c, 0x0u);  // 0060C979 push 0x00
    Push(c, 0x0u);  // 0060C97B push 0x00
    Push(c, 0x0u);  // 0060C97D push 0x00
    c.edx = c.esp + 0x1Cu;  // 0060C97F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060C983 push 0xD786B4C
    Push(c, c.edx);  // 0060C988 push edx
    W32(c.esp + 0x68u, 0x2u);  // 0060C989 mov dword ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221C4u), 0x0060C997);  // 0060C991 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060C997 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060C99A lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0060C99E mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 0060C9A0 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060C9A9);  // 0060C9A4 call 0x0011D640
    Push(c, 0x80E980u);  // 0060C9A9 push 0x80E980
    c.ecx = c.esp + 0x14u;  // 0060C9AE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060C9B7);  // 0060C9B2 call 0x0011EB50
    Push(c, 0x0u);  // 0060C9B7 push 0x00
    Push(c, 0x0u);  // 0060C9B9 push 0x00
    Push(c, 0x0u);  // 0060C9BB push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060C9BD lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060C9C1 push 0xD786B4C
    Push(c, c.eax);  // 0060C9C6 push eax
    W32(c.esp + 0x68u, 0x3u);  // 0060C9C7 mov dword ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221C4u), 0x0060C9D5);  // 0060C9CF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060C9D5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060C9D8 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0060C9DC mov ebp, eax
    W32(c.esp + 0x54u, c.esi);  // 0060C9DE mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060C9E7);  // 0060C9E2 call 0x0011D640
    Push(c, 0x80E978u);  // 0060C9E7 push 0x80E978
    c.ecx = c.esp + 0x14u;  // 0060C9EC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060C9F5);  // 0060C9F0 call 0x0011EB50
    Push(c, c.ecx);  // 0060C9F5 push ecx
    W32(c.esp + 0x58u, 0x4u);  // 0060C9F6 mov dword ptr [esp+0x58], 0x04
    c.ecx = c.esp;  // 0060C9FE mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0060CA00 mov [esp+0x48], esp
    c.edx = c.esp + 0x14u;  // 0060CA04 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0060CA08 push edx
    CallAt(c, 0x0011D5E0, 0x0060CA0E);  // 0060CA09 call 0x0011D5E0
    Push(c, c.ebp);  // 0060CA0E push ebp
    CallAt(c, R32(0x922C44u), 0x0060CA15);  // 0060CA0F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CA15 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CA18 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CA1C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CA25);  // 0060CA20 call 0x0011D640
    Push(c, 0x80E964u);  // 0060CA25 push 0x80E964
    c.ecx = c.esp + 0x14u;  // 0060CA2A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CA33);  // 0060CA2E call 0x0011EB50
    Push(c, 0x0u);  // 0060CA33 push 0x00
    Push(c, 0x0u);  // 0060CA35 push 0x00
    Push(c, 0x0u);  // 0060CA37 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CA39 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CA3D push 0xD786B4C
    Push(c, c.eax);  // 0060CA42 push eax
    W32(c.esp + 0x68u, 0x5u);  // 0060CA43 mov dword ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221C4u), 0x0060CA51);  // 0060CA4B call [0x009221C4]
    c.edi = c.eax;  // 0060CA51 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0060CA53 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CA56 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 0060CA5A mov [esp+0x20], edi
    W32(c.esp + 0x54u, c.esi);  // 0060CA5E mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CA67);  // 0060CA62 call 0x0011D640
    Push(c, 0x80E95Cu);  // 0060CA67 push 0x80E95C
    c.ecx = c.esp + 0x14u;  // 0060CA6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CA75);  // 0060CA70 call 0x0011EB50
    Push(c, c.ecx);  // 0060CA75 push ecx
    c.edx = c.esp + 0x14u;  // 0060CA76 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0060CA7A mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0060CA7C mov [esp+0x48], esp
    Push(c, c.edx);  // 0060CA80 push edx
    W32(c.esp + 0x5Cu, 0x6u);  // 0060CA81 mov dword ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011D5E0, 0x0060CA8E);  // 0060CA89 call 0x0011D5E0
    Push(c, c.edi);  // 0060CA8E push edi
    CallAt(c, R32(0x922C44u), 0x0060CA95);  // 0060CA8F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CA95 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CA98 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CA9C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CAA5);  // 0060CAA0 call 0x0011D640
    Push(c, 0x80E948u);  // 0060CAA5 push 0x80E948
    c.ecx = c.esp + 0x14u;  // 0060CAAA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CAB3);  // 0060CAAE call 0x0011EB50
    Push(c, 0x0u);  // 0060CAB3 push 0x00
    Push(c, 0x0u);  // 0060CAB5 push 0x00
    Push(c, 0x0u);  // 0060CAB7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CAB9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CABD push 0xD786B4C
    Push(c, c.eax);  // 0060CAC2 push eax
    W32(c.esp + 0x68u, 0x7u);  // 0060CAC3 mov dword ptr [esp+0x68], 0x07
    CallAt(c, R32(0x9221C4u), 0x0060CAD1);  // 0060CACB call [0x009221C4]
    c.edi = c.eax;  // 0060CAD1 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0060CAD3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CAD6 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 0060CADA mov [esp+0x24], edi
    W32(c.esp + 0x54u, c.esi);  // 0060CADE mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CAE7);  // 0060CAE2 call 0x0011D640
    Push(c, 0x80E940u);  // 0060CAE7 push 0x80E940
    c.ecx = c.esp + 0x14u;  // 0060CAEC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CAF5);  // 0060CAF0 call 0x0011EB50
    Push(c, c.ecx);  // 0060CAF5 push ecx
    c.edx = c.esp + 0x14u;  // 0060CAF6 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0060CAFA mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0060CAFC mov [esp+0x48], esp
    Push(c, c.edx);  // 0060CB00 push edx
    W32(c.esp + 0x5Cu, 0x8u);  // 0060CB01 mov dword ptr [esp+0x5C], 0x08
    CallAt(c, 0x0011D5E0, 0x0060CB0E);  // 0060CB09 call 0x0011D5E0
    Push(c, c.edi);  // 0060CB0E push edi
    CallAt(c, R32(0x922C44u), 0x0060CB15);  // 0060CB0F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CB15 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CB18 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CB1C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CB25);  // 0060CB20 call 0x0011D640
    Push(c, 0x80E92Cu);  // 0060CB25 push 0x80E92C
    c.ecx = c.esp + 0x14u;  // 0060CB2A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CB33);  // 0060CB2E call 0x0011EB50
    Push(c, 0x0u);  // 0060CB33 push 0x00
    Push(c, 0x0u);  // 0060CB35 push 0x00
    Push(c, 0x0u);  // 0060CB37 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CB39 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CB3D push 0xD786B4C
    Push(c, c.eax);  // 0060CB42 push eax
    W32(c.esp + 0x68u, 0x9u);  // 0060CB43 mov dword ptr [esp+0x68], 0x09
    CallAt(c, R32(0x9221C4u), 0x0060CB51);  // 0060CB4B call [0x009221C4]
    c.edi = c.eax;  // 0060CB51 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0060CB53 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CB56 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 0060CB5A mov [esp+0x28], edi
    W32(c.esp + 0x54u, c.esi);  // 0060CB5E mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CB67);  // 0060CB62 call 0x0011D640
    Push(c, 0x80E924u);  // 0060CB67 push 0x80E924
    c.ecx = c.esp + 0x14u;  // 0060CB6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CB75);  // 0060CB70 call 0x0011EB50
    Push(c, c.ecx);  // 0060CB75 push ecx
    c.edx = c.esp + 0x14u;  // 0060CB76 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0060CB7A mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0060CB7C mov [esp+0x48], esp
    Push(c, c.edx);  // 0060CB80 push edx
    W32(c.esp + 0x5Cu, 0xAu);  // 0060CB81 mov dword ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011D5E0, 0x0060CB8E);  // 0060CB89 call 0x0011D5E0
    Push(c, c.edi);  // 0060CB8E push edi
    CallAt(c, R32(0x922C44u), 0x0060CB95);  // 0060CB8F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CB95 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CB98 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CB9C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CBA5);  // 0060CBA0 call 0x0011D640
    Push(c, 0x80E910u);  // 0060CBA5 push 0x80E910
    c.ecx = c.esp + 0x14u;  // 0060CBAA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CBB3);  // 0060CBAE call 0x0011EB50
    Push(c, 0x0u);  // 0060CBB3 push 0x00
    Push(c, 0x0u);  // 0060CBB5 push 0x00
    Push(c, 0x0u);  // 0060CBB7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CBB9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CBBD push 0xD786B4C
    Push(c, c.eax);  // 0060CBC2 push eax
    W32(c.esp + 0x68u, 0xBu);  // 0060CBC3 mov dword ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x9221C4u), 0x0060CBD1);  // 0060CBCB call [0x009221C4]
    c.edi = c.eax;  // 0060CBD1 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0060CBD3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CBD6 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 0060CBDA mov [esp+0x2C], edi
    W32(c.esp + 0x54u, c.esi);  // 0060CBDE mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CBE7);  // 0060CBE2 call 0x0011D640
    Push(c, 0x80E908u);  // 0060CBE7 push 0x80E908
    c.ecx = c.esp + 0x14u;  // 0060CBEC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CBF5);  // 0060CBF0 call 0x0011EB50
    Push(c, c.ecx);  // 0060CBF5 push ecx
    c.edx = c.esp + 0x14u;  // 0060CBF6 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0060CBFA mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0060CBFC mov [esp+0x48], esp
    Push(c, c.edx);  // 0060CC00 push edx
    W32(c.esp + 0x5Cu, 0xCu);  // 0060CC01 mov dword ptr [esp+0x5C], 0x0C
    CallAt(c, 0x0011D5E0, 0x0060CC0E);  // 0060CC09 call 0x0011D5E0
    Push(c, c.edi);  // 0060CC0E push edi
    CallAt(c, R32(0x922C44u), 0x0060CC15);  // 0060CC0F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CC15 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CC18 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CC1C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CC25);  // 0060CC20 call 0x0011D640
    Push(c, 0x80E8F4u);  // 0060CC25 push 0x80E8F4
    c.ecx = c.esp + 0x14u;  // 0060CC2A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CC33);  // 0060CC2E call 0x0011EB50
    Push(c, 0x0u);  // 0060CC33 push 0x00
    Push(c, 0x0u);  // 0060CC35 push 0x00
    Push(c, 0x0u);  // 0060CC37 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CC39 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CC3D push 0xD786B4C
    Push(c, c.eax);  // 0060CC42 push eax
    W32(c.esp + 0x68u, 0xDu);  // 0060CC43 mov dword ptr [esp+0x68], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0060CC51);  // 0060CC4B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060CC51 add esp, 0x14
    c.edi = c.eax;  // 0060CC54 mov edi, eax
    c.ecx = c.esp + 0x10u;  // 0060CC56 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 0060CC5A mov [esp+0x30], edi
    W32(c.esp + 0x54u, c.esi);  // 0060CC5E mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CC67);  // 0060CC62 call 0x0011D640
    Push(c, 0x80E8ECu);  // 0060CC67 push 0x80E8EC
    c.ecx = c.esp + 0x14u;  // 0060CC6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CC75);  // 0060CC70 call 0x0011EB50
    Push(c, c.ecx);  // 0060CC75 push ecx
    c.edx = c.esp + 0x14u;  // 0060CC76 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0060CC7A mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0060CC7C mov [esp+0x48], esp
    Push(c, c.edx);  // 0060CC80 push edx
    W32(c.esp + 0x5Cu, 0xEu);  // 0060CC81 mov dword ptr [esp+0x5C], 0x0E
    CallAt(c, 0x0011D5E0, 0x0060CC8E);  // 0060CC89 call 0x0011D5E0
    Push(c, c.edi);  // 0060CC8E push edi
    CallAt(c, R32(0x922C44u), 0x0060CC95);  // 0060CC8F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CC95 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CC98 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CC9C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CCA5);  // 0060CCA0 call 0x0011D640
    Push(c, 0x80E8D8u);  // 0060CCA5 push 0x80E8D8
    c.ecx = c.esp + 0x14u;  // 0060CCAA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CCB3);  // 0060CCAE call 0x0011EB50
    Push(c, 0x0u);  // 0060CCB3 push 0x00
    Push(c, 0x0u);  // 0060CCB5 push 0x00
    Push(c, 0x0u);  // 0060CCB7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CCB9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CCBD push 0xD786B4C
    Push(c, c.eax);  // 0060CCC2 push eax
    W32(c.esp + 0x68u, 0xFu);  // 0060CCC3 mov dword ptr [esp+0x68], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0060CCD1);  // 0060CCCB call [0x009221C4]
    c.edi = c.eax;  // 0060CCD1 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0060CCD3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CCD6 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edi);  // 0060CCDA mov [esp+0x34], edi
    W32(c.esp + 0x54u, c.esi);  // 0060CCDE mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CCE7);  // 0060CCE2 call 0x0011D640
    Push(c, 0x80E8D0u);  // 0060CCE7 push 0x80E8D0
    c.ecx = c.esp + 0x14u;  // 0060CCEC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CCF5);  // 0060CCF0 call 0x0011EB50
    Push(c, c.ecx);  // 0060CCF5 push ecx
    c.edx = c.esp + 0x14u;  // 0060CCF6 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0060CCFA mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0060CCFC mov [esp+0x48], esp
    Push(c, c.edx);  // 0060CD00 push edx
    W32(c.esp + 0x5Cu, 0x10u);  // 0060CD01 mov dword ptr [esp+0x5C], 0x10
    CallAt(c, 0x0011D5E0, 0x0060CD0E);  // 0060CD09 call 0x0011D5E0
    Push(c, c.edi);  // 0060CD0E push edi
    CallAt(c, R32(0x922C44u), 0x0060CD15);  // 0060CD0F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CD15 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CD18 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CD1C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CD25);  // 0060CD20 call 0x0011D640
    Push(c, 0x80E8BCu);  // 0060CD25 push 0x80E8BC
    c.ecx = c.esp + 0x14u;  // 0060CD2A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CD33);  // 0060CD2E call 0x0011EB50
    Push(c, 0x0u);  // 0060CD33 push 0x00
    Push(c, 0x0u);  // 0060CD35 push 0x00
    Push(c, 0x0u);  // 0060CD37 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CD39 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CD3D push 0xD786B4C
    Push(c, c.eax);  // 0060CD42 push eax
    W32(c.esp + 0x68u, 0x11u);  // 0060CD43 mov dword ptr [esp+0x68], 0x11
    CallAt(c, R32(0x9221C4u), 0x0060CD51);  // 0060CD4B call [0x009221C4]
    c.edi = c.eax;  // 0060CD51 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0060CD53 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CD56 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 0060CD5A mov [esp+0x38], edi
    W32(c.esp + 0x54u, c.esi);  // 0060CD5E mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CD67);  // 0060CD62 call 0x0011D640
    Push(c, 0x80E8B4u);  // 0060CD67 push 0x80E8B4
    c.ecx = c.esp + 0x14u;  // 0060CD6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CD75);  // 0060CD70 call 0x0011EB50
    Push(c, c.ecx);  // 0060CD75 push ecx
    W32(c.esp + 0x58u, 0x12u);  // 0060CD76 mov dword ptr [esp+0x58], 0x12
    c.ecx = c.esp;  // 0060CD7E mov ecx, esp
    c.edx = c.esp + 0x14u;  // 0060CD80 lea edx, [esp+0x14]
    W32(c.esp + 0x48u, c.esp);  // 0060CD84 mov [esp+0x48], esp
    Push(c, c.edx);  // 0060CD88 push edx
    CallAt(c, 0x0011D5E0, 0x0060CD8E);  // 0060CD89 call 0x0011D5E0
    Push(c, c.edi);  // 0060CD8E push edi
    CallAt(c, R32(0x922C44u), 0x0060CD95);  // 0060CD8F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CD95 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CD98 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CD9C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CDA5);  // 0060CDA0 call 0x0011D640
    Push(c, 0x80E8A0u);  // 0060CDA5 push 0x80E8A0
    c.ecx = c.esp + 0x14u;  // 0060CDAA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CDB3);  // 0060CDAE call 0x0011EB50
    Push(c, 0x0u);  // 0060CDB3 push 0x00
    Push(c, 0x0u);  // 0060CDB5 push 0x00
    Push(c, 0x0u);  // 0060CDB7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CDB9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CDBD push 0xD786B4C
    Push(c, c.eax);  // 0060CDC2 push eax
    W32(c.esp + 0x68u, 0x13u);  // 0060CDC3 mov dword ptr [esp+0x68], 0x13
    CallAt(c, R32(0x9221C4u), 0x0060CDD1);  // 0060CDCB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060CDD1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CDD4 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0060CDD8 mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 0060CDDA mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CDE3);  // 0060CDDE call 0x0011D640
    Push(c, 0x80E898u);  // 0060CDE3 push 0x80E898
    c.ecx = c.esp + 0x14u;  // 0060CDE8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CDF1);  // 0060CDEC call 0x0011EB50
    Push(c, c.ecx);  // 0060CDF1 push ecx
    c.edx = c.esp + 0x14u;  // 0060CDF2 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0060CDF6 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0060CDF8 mov [esp+0x48], esp
    Push(c, c.edx);  // 0060CDFC push edx
    W32(c.esp + 0x5Cu, 0x14u);  // 0060CDFD mov dword ptr [esp+0x5C], 0x14
    CallAt(c, 0x0011D5E0, 0x0060CE0A);  // 0060CE05 call 0x0011D5E0
    Push(c, c.edi);  // 0060CE0A push edi
    CallAt(c, R32(0x922C44u), 0x0060CE11);  // 0060CE0B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CE11 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CE14 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CE18 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CE21);  // 0060CE1C call 0x0011D640
    Push(c, 0x80E884u);  // 0060CE21 push 0x80E884
    c.ecx = c.esp + 0x14u;  // 0060CE26 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CE2F);  // 0060CE2A call 0x0011EB50
    Push(c, 0x0u);  // 0060CE2F push 0x00
    Push(c, 0x0u);  // 0060CE31 push 0x00
    Push(c, 0x0u);  // 0060CE33 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CE35 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CE39 push 0xD786B4C
    Push(c, c.eax);  // 0060CE3E push eax
    W32(c.esp + 0x68u, 0x15u);  // 0060CE3F mov dword ptr [esp+0x68], 0x15
    CallAt(c, R32(0x9221C4u), 0x0060CE4D);  // 0060CE47 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060CE4D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CE50 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.eax);  // 0060CE54 mov [esp+0x3C], eax
    W32(c.esp + 0x54u, c.esi);  // 0060CE58 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CE61);  // 0060CE5C call 0x0011D640
    Push(c, 0x80E87Cu);  // 0060CE61 push 0x80E87C
    c.ecx = c.esp + 0x14u;  // 0060CE66 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CE6F);  // 0060CE6A call 0x0011EB50
    Push(c, c.ecx);  // 0060CE6F push ecx
    c.edx = c.esp + 0x14u;  // 0060CE70 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0060CE74 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0060CE76 mov [esp+0x48], esp
    Push(c, c.edx);  // 0060CE7A push edx
    W32(c.esp + 0x5Cu, 0x16u);  // 0060CE7B mov dword ptr [esp+0x5C], 0x16
    CallAt(c, 0x0011D5E0, 0x0060CE88);  // 0060CE83 call 0x0011D5E0
    Push(c, c.edi);  // 0060CE88 push edi
    CallAt(c, R32(0x922C44u), 0x0060CE8F);  // 0060CE89 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CE8F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CE92 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CE96 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CE9F);  // 0060CE9A call 0x0011D640
    Push(c, 0x80E868u);  // 0060CE9F push 0x80E868
    c.ecx = c.esp + 0x14u;  // 0060CEA4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CEAD);  // 0060CEA8 call 0x0011EB50
    Push(c, 0x0u);  // 0060CEAD push 0x00
    Push(c, 0x0u);  // 0060CEAF push 0x00
    Push(c, 0x0u);  // 0060CEB1 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CEB3 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CEB7 push 0xD786B4C
    Push(c, c.eax);  // 0060CEBC push eax
    W32(c.esp + 0x68u, 0x17u);  // 0060CEBD mov dword ptr [esp+0x68], 0x17
    CallAt(c, R32(0x9221C4u), 0x0060CECB);  // 0060CEC5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060CECB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CECE lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.eax);  // 0060CED2 mov [esp+0x40], eax
    W32(c.esp + 0x54u, c.esi);  // 0060CED6 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CEDF);  // 0060CEDA call 0x0011D640
    Push(c, 0x80E860u);  // 0060CEDF push 0x80E860
    c.ecx = c.esp + 0x14u;  // 0060CEE4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CEED);  // 0060CEE8 call 0x0011EB50
    Push(c, c.ecx);  // 0060CEED push ecx
    c.edx = c.esp + 0x14u;  // 0060CEEE lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0060CEF2 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0060CEF4 mov [esp+0x48], esp
    Push(c, c.edx);  // 0060CEF8 push edx
    W32(c.esp + 0x5Cu, 0x18u);  // 0060CEF9 mov dword ptr [esp+0x5C], 0x18
    CallAt(c, 0x0011D5E0, 0x0060CF06);  // 0060CF01 call 0x0011D5E0
    Push(c, c.edi);  // 0060CF06 push edi
    CallAt(c, R32(0x922C44u), 0x0060CF0D);  // 0060CF07 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CF0D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CF10 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CF14 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CF1D);  // 0060CF18 call 0x0011D640
    Push(c, 0x80E84Cu);  // 0060CF1D push 0x80E84C
    c.ecx = c.esp + 0x14u;  // 0060CF22 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CF2B);  // 0060CF26 call 0x0011EB50
    Push(c, 0x0u);  // 0060CF2B push 0x00
    Push(c, 0x0u);  // 0060CF2D push 0x00
    Push(c, 0x0u);  // 0060CF2F push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060CF31 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CF35 push 0xD786B4C
    Push(c, c.eax);  // 0060CF3A push eax
    W32(c.esp + 0x68u, 0x19u);  // 0060CF3B mov dword ptr [esp+0x68], 0x19
    CallAt(c, R32(0x9221C4u), 0x0060CF49);  // 0060CF43 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060CF49 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CF4C lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.eax);  // 0060CF50 mov [esp+0x44], eax
    W32(c.esp + 0x54u, c.esi);  // 0060CF54 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CF5D);  // 0060CF58 call 0x0011D640
    Push(c, 0x80E844u);  // 0060CF5D push 0x80E844
    c.ecx = c.esp + 0x14u;  // 0060CF62 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CF6B);  // 0060CF66 call 0x0011EB50
    Push(c, c.ecx);  // 0060CF6B push ecx
    c.edx = c.esp + 0x14u;  // 0060CF6C lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0060CF70 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0060CF72 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0060CF76 push edx
    W32(c.esp + 0x5Cu, 0x1Au);  // 0060CF77 mov dword ptr [esp+0x5C], 0x1A
    CallAt(c, 0x0011D5E0, 0x0060CF84);  // 0060CF7F call 0x0011D5E0
    Push(c, c.edi);  // 0060CF84 push edi
    CallAt(c, R32(0x922C44u), 0x0060CF8B);  // 0060CF85 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060CF8B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060CF8E lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060CF92 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060CF9B);  // 0060CF96 call 0x0011D640
    Push(c, c.ebx);  // 0060CF9B push ebx
    CallAt(c, R32(0x922568u), 0x0060CFA2);  // 0060CF9C call [0x00922568]
    c.eax = R32(0x921F04u);  // 0060CFA2 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0060CFA7 add esp, 0x04
    if (c.eax != 0) {  // 0060CFAC jz 0x0060CFB3
        c.ecx = c.eax + 0x4u;  // 0060CFAE lea ecx, [eax+0x04]
        goto loc_0060CFB5;  // 0060CFB1 jmp 0x0060CFB5
    }
    c.ecx = 0u;  // 0060CFB3 xor ecx, ecx
loc_0060CFB5:
    c.eax = 0xCE166F92u;  // 0060CFB5 mov eax, 0xCE166F92
    Push(c, c.eax);  // 0060CFBA push eax
    Push(c, c.ecx);  // 0060CFBB push ecx
    c.ecx = R32(c.ecx);  // 0060CFBC mov ecx, [ecx]
    c.eax = c.esp;  // 0060CFBE mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0060CFC0 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0060CFC4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060CFCB);  // 0060CFC6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060CFCB add esp, 0x08
    Push(c, 0x80E834u);  // 0060CFCE push 0x80E834
    c.ecx = c.esp + 0x14u;  // 0060CFD3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060CFDC);  // 0060CFD7 call 0x0011EB50
    Push(c, 0x0u);  // 0060CFDC push 0x00
    Push(c, 0x0u);  // 0060CFDE push 0x00
    Push(c, 0x0u);  // 0060CFE0 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0060CFE2 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060CFE6 push 0xD786B4C
    Push(c, c.edx);  // 0060CFEB push edx
    W32(c.esp + 0x68u, 0x1Bu);  // 0060CFEC mov dword ptr [esp+0x68], 0x1B
    CallAt(c, R32(0x9221C4u), 0x0060CFFA);  // 0060CFF4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060CFFA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060CFFD lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0060D001 mov [esp+0x18], eax
    W32(c.esp + 0x54u, c.esi);  // 0060D005 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060D00E);  // 0060D009 call 0x0011D640
    Push(c, 0x801D8Cu);  // 0060D00E push 0x801D8C
    c.ecx = c.esp + 0x14u;  // 0060D013 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060D01C);  // 0060D017 call 0x0011EB50
    Push(c, c.ecx);  // 0060D01C push ecx
    c.eax = c.esp + 0x14u;  // 0060D01D lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0060D021 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0060D023 mov [esp+0x4C], esp
    Push(c, c.eax);  // 0060D027 push eax
    W32(c.esp + 0x5Cu, 0x1Cu);  // 0060D028 mov dword ptr [esp+0x5C], 0x1C
    CallAt(c, 0x0011D5E0, 0x0060D035);  // 0060D030 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x1Cu);  // 0060D035 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0060D039 push ecx
    CallAt(c, R32(0x922C44u), 0x0060D040);  // 0060D03A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0060D040 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0060D043 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060D047 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060D050);  // 0060D04B call 0x0011D640
    Push(c, 0x41200000u);  // 0060D050 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0060D05A);  // 0060D055 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060D05A add esp, 0x04
    Push(c, 0x80E824u);  // 0060D05D push 0x80E824
    c.ecx = c.esp + 0x14u;  // 0060D062 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060D06B);  // 0060D066 call 0x0011EB50
    Push(c, 0x0u);  // 0060D06B push 0x00
    Push(c, 0x0u);  // 0060D06D push 0x00
    Push(c, 0x0u);  // 0060D06F push 0x00
    c.edx = c.esp + 0x1Cu;  // 0060D071 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060D075 push 0xD786B4C
    Push(c, c.edx);  // 0060D07A push edx
    W32(c.esp + 0x68u, 0x1Du);  // 0060D07B mov dword ptr [esp+0x68], 0x1D
    CallAt(c, R32(0x9221C4u), 0x0060D089);  // 0060D083 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060D089 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060D08C lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0060D090 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060D099);  // 0060D094 call 0x0011D640
    Push(c, c.ebx);  // 0060D099 push ebx
    CallAt(c, R32(0x922564u), 0x0060D0A0);  // 0060D09A call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0060D0A0 add esp, 0x04
    Push(c, 0x80E80Cu);  // 0060D0A3 push 0x80E80C
    c.ecx = c.esp + 0x18u;  // 0060D0A8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0060D0B1);  // 0060D0AC call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 0060D0B1 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x54u, 0x1Eu);  // 0060D0B7 mov dword ptr [esp+0x54], 0x1E
    if (ua != 0) {  // 0060D0BF jz 0x0060D0C6
        c.eax = c.eax + 0x6u;  // 0060D0C1 add eax, 0x06
        goto loc_0060D0C8;  // 0060D0C4 jmp 0x0060D0C8
    }
    c.eax = 0u;  // 0060D0C6 xor eax, eax
loc_0060D0C8:
    Push(c, 0x1u);  // 0060D0C8 push 0x01
    Push(c, 0x0u);  // 0060D0CA push 0x00
    Push(c, 0x0u);  // 0060D0CC push 0x00
    Push(c, 0x5B1AF321u);  // 0060D0CE push 0x5B1AF321
    Push(c, c.eax);  // 0060D0D3 push eax
    CallAt(c, R32(0x922A30u), 0x0060D0DA);  // 0060D0D4 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0060D0DA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0060D0DD lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0060D0E1 mov [esp+0x10], eax
    W32(c.esp + 0x54u, c.esi);  // 0060D0E5 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0060D0EE);  // 0060D0E9 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0060D0EE mov ecx, [0x00921F04]
    if (c.ecx != 0) {  // 0060D0F6 jz 0x0060D0FD
        c.ecx = c.ecx + 0x4u;  // 0060D0F8 add ecx, 0x04
        goto loc_0060D0FF;  // 0060D0FB jmp 0x0060D0FF
    }
    c.ecx = 0u;  // 0060D0FD xor ecx, ecx
loc_0060D0FF:
    c.eax = 0x5B1AF321u;  // 0060D0FF mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0060D104 push eax
    Push(c, c.ecx);  // 0060D105 push ecx
    c.ecx = R32(c.ecx);  // 0060D106 mov ecx, [ecx]
    c.eax = c.esp;  // 0060D108 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0060D10A mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 0060D10E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060D115);  // 0060D110 call 0x0011E570
    c.edx = R32(c.esp + 0x18u);  // 0060D115 mov edx, [esp+0x18]
    Push(c, 0x0u);  // 0060D119 push 0x00
    Push(c, 0xF95C2FCFu);  // 0060D11B push 0xF95C2FCF
    Push(c, c.edx);  // 0060D120 push edx
    CallAt(c, R32(0x922A34u), 0x0060D127);  // 0060D121 call [0x00922A34]
    c.esi = R32(c.esp + 0x30u);  // 0060D127 mov esi, [esp+0x30]
    Push(c, c.esi);  // 0060D12B push esi
    CallAt(c, R32(0x922568u), 0x0060D132);  // 0060D12C call [0x00922568]
    Push(c, c.ebx);  // 0060D132 push ebx
    CallAt(c, R32(0x922564u), 0x0060D139);  // 0060D133 call [0x00922564]
    c.eax = R32(0x921F04u);  // 0060D139 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0060D13E add esp, 0x1C
    if (c.eax != 0) {  // 0060D143 jz 0x0060D14A
        c.ecx = c.eax + 0x4u;  // 0060D145 lea ecx, [eax+0x04]
        goto loc_0060D14C;  // 0060D148 jmp 0x0060D14C
    }
    c.ecx = 0u;  // 0060D14A xor ecx, ecx
loc_0060D14C:
    c.eax = 0xF95C2FCFu;  // 0060D14C mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 0060D151 push eax
    Push(c, c.ecx);  // 0060D152 push ecx
    c.ecx = R32(c.ecx);  // 0060D153 mov ecx, [ecx]
    c.eax = c.esp;  // 0060D155 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0060D157 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 0060D15B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060D162);  // 0060D15D call 0x0011E570
    Push(c, c.ebp);  // 0060D162 push ebp
    CallAt(c, R32(0x922540u), 0x0060D169);  // 0060D163 call [0x00922540]
    c.edx = R32(c.esp + 0x2Cu);  // 0060D169 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 0060D16D push edx
    CallAt(c, R32(0x922540u), 0x0060D174);  // 0060D16E call [0x00922540]
    c.eax = R32(c.esp + 0x34u);  // 0060D174 mov eax, [esp+0x34]
    Push(c, c.eax);  // 0060D178 push eax
    CallAt(c, R32(0x922540u), 0x0060D17F);  // 0060D179 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 0060D17F mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0060D183 push ecx
    CallAt(c, R32(0x922540u), 0x0060D18A);  // 0060D184 call [0x00922540]
    c.edx = R32(c.esp + 0x44u);  // 0060D18A mov edx, [esp+0x44]
    Push(c, c.edx);  // 0060D18E push edx
    CallAt(c, R32(0x922540u), 0x0060D195);  // 0060D18F call [0x00922540]
    c.eax = R32(c.esp + 0x4Cu);  // 0060D195 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 0060D199 push eax
    CallAt(c, R32(0x922540u), 0x0060D1A0);  // 0060D19A call [0x00922540]
    c.ecx = R32(c.esp + 0x54u);  // 0060D1A0 mov ecx, [esp+0x54]
    Push(c, c.ecx);  // 0060D1A4 push ecx
    CallAt(c, R32(0x922540u), 0x0060D1AB);  // 0060D1A5 call [0x00922540]
    c.edx = R32(c.esp + 0x5Cu);  // 0060D1AB mov edx, [esp+0x5C]
    Push(c, c.edx);  // 0060D1AF push edx
    CallAt(c, R32(0x922540u), 0x0060D1B6);  // 0060D1B0 call [0x00922540]
    Push(c, c.edi);  // 0060D1B6 push edi
    CallAt(c, R32(0x922540u), 0x0060D1BD);  // 0060D1B7 call [0x00922540]
    c.eax = R32(c.esp + 0x68u);  // 0060D1BD mov eax, [esp+0x68]
    Push(c, c.eax);  // 0060D1C1 push eax
    CallAt(c, R32(0x922540u), 0x0060D1C8);  // 0060D1C2 call [0x00922540]
    c.ecx = R32(c.esp + 0x70u);  // 0060D1C8 mov ecx, [esp+0x70]
    Push(c, c.ecx);  // 0060D1CC push ecx
    CallAt(c, R32(0x922540u), 0x0060D1D3);  // 0060D1CD call [0x00922540]
    c.edx = R32(c.esp + 0x78u);  // 0060D1D3 mov edx, [esp+0x78]
    Push(c, c.edx);  // 0060D1D7 push edx
    CallAt(c, R32(0x922540u), 0x0060D1DE);  // 0060D1D8 call [0x00922540]
    c.eax = R32(c.esp + 0x50u);  // 0060D1DE mov eax, [esp+0x50]
    Push(c, c.eax);  // 0060D1E2 push eax
    CallAt(c, R32(0x922540u), 0x0060D1E9);  // 0060D1E3 call [0x00922540]
    Push(c, c.esi);  // 0060D1E9 push esi
    CallAt(c, R32(0x922540u), 0x0060D1F0);  // 0060D1EA call [0x00922540]
    c.ecx = R32(c.esp + 0x8Cu);  // 0060D1F0 mov ecx, [esp+0x8C]
    c.esp = c.esp + 0x40u;  // 0060D1F7 add esp, 0x40
    c.edi = Pop(c);  // 0060D1FA pop edi
    c.esi = Pop(c);  // 0060D1FB pop esi
    c.ebp = Pop(c);  // 0060D1FC pop ebp
    W32(c.fs_base, c.ecx);  // 0060D1FD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060D204 pop ebx
    c.esp = c.esp + 0x48u;  // 0060D205 add esp, 0x48
    return Ret(c);  // 0060D208 ret
}

// BroLvl_piano_lupo_WaitNotify_60E610 (0060E610): a piece of FUN_0060e570 (+0xA0); the texts ruins bombs dropped, ev5_pillar_1a, movedone, dust_area_25, ev5_pillar_1b, ev5_pillar_2, dust_area_200, ev5_pillar_3, ev5_pillar_4a, ev5_pillar_4b; calls ScrWait_NotifyName, Scr_Wait, ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release, ScriptString_FromText; the script interface's 0x922794, 0x9227AC, 0x922B20, 0x922444, 0x9221DC; an SEH frame
void BroLvl_piano_lupo_WaitNotify_60E610(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0060E610 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060E616 push 0xFFFFFFFF
    Push(c, 0x353CB6u);  // 0060E618 push 0x353CB6
    Push(c, c.eax);  // 0060E61D push eax
    c.eax = R32(0x921F04u);  // 0060E61E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060E623 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0060E62A sub esp, 0x20
    ua = c.eax;
    Push(c, c.ebx);  // 0060E62F push ebx
    Push(c, c.esi);  // 0060E630 push esi
    Push(c, c.edi);  // 0060E631 push edi
    if (ua != 0) {  // 0060E632 jz 0x0060E639
        c.ecx = c.eax + 0x4u;  // 0060E634 lea ecx, [eax+0x04]
        goto loc_0060E63B;  // 0060E637 jmp 0x0060E63B
    }
    c.ecx = 0u;  // 0060E639 xor ecx, ecx
loc_0060E63B:
    Push(c, 0x80EC9Cu);  // 0060E63B push 0x80EC9C
    Push(c, c.ecx);  // 0060E640 push ecx
    c.ecx = R32(c.ecx);  // 0060E641 mov ecx, [ecx]
    c.eax = c.esp;  // 0060E643 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0060E645 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0060E649 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0060E650);  // 0060E64B call 0x0011E750
    Push(c, 0x3FC00000u);  // 0060E650 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0060E65A);  // 0060E655 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0060E65A add esp, 0x0C
    c.edx = c.esp + 0xCu;  // 0060E65D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0060E661 push edx
    c.ecx = c.esp + 0x40u;  // 0060E662 lea ecx, [esp+0x40]
    CallAt(c, 0x00119EF0, 0x0060E66B);  // 0060E666 call 0x00119EF0
    Push(c, 0x80EC8Cu);  // 0060E66B push 0x80EC8C
    Push(c, c.eax);  // 0060E670 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0060E671 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D7C0, 0x0060E67E);  // 0060E679 call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 0060E67E or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0060E681 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0060E684 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0060E688 mov bl, al
    W32(c.esp + 0x34u, c.edi);  // 0060E68A mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0060E693);  // 0060E68E call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.esi = R32(c.esp + 0x3Cu);  // 0060E695 mov esi, [esp+0x3C]
    if (ua != 0) {  // 0060E699 jz 0x0060E7DC
        LoadSS(c, 0, R32(0x80EC88u));  // 0060E69F movss xmm0, dword ptr [0x0080EC88]
        Push(c, 0x0u);  // 0060E6A7 push 0x00
        Push(c, 0x3F000000u);  // 0060E6A9 push 0x3F000000
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0060E6AE movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x80EC84u));  // 0060E6B4 movss xmm0, dword ptr [0x0080EC84]
        Push(c, 0x3F800000u);  // 0060E6BC push 0x3F800000
        c.eax = c.esp + 0x20u;  // 0060E6C1 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0060E6C5 push eax
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0060E6C6 movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(0x80EC80u));  // 0060E6CC movss xmm0, dword ptr [0x0080EC80]
        Push(c, c.esi);  // 0060E6D4 push esi
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060E6D5 movss [esp+0x30], xmm0
        CallAt(c, R32(0x922794u), 0x0060E6E1);  // 0060E6DB call [0x00922794]
        Push(c, 0x0u);  // 0060E6E1 push 0x00
        Push(c, 0x3DCCCCCDu);  // 0060E6E3 push 0x3DCCCCCD
        Push(c, 0x3FC00000u);  // 0060E6E8 push 0x3FC00000
        Push(c, 0xC2AC0000u);  // 0060E6ED push 0xC2AC0000
        Push(c, c.esi);  // 0060E6F2 push esi
        CallAt(c, R32(0x9227ACu), 0x0060E6F9);  // 0060E6F3 call [0x009227AC]
        c.esp = c.esp + 0x28u;  // 0060E6F9 add esp, 0x28
        Push(c, 0x83AC7Cu);  // 0060E6FC push 0x83AC7C
        Push(c, c.ecx);  // 0060E701 push ecx
        c.eax = c.esp;  // 0060E702 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0060E704 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0060E708 mov [eax], esi
        CallAt(c, 0x0011E750, 0x0060E70F);  // 0060E70A call 0x0011E750
        LoadSS(c, 0, R32(0x80EC7Cu));  // 0060E70F movss xmm0, dword ptr [0x0080EC7C]
        Push(c, 0x0u);  // 0060E717 push 0x00
        Push(c, 0x3F000000u);  // 0060E719 push 0x3F000000
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0060E71E movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x80EC78u));  // 0060E724 movss xmm0, dword ptr [0x0080EC78]
        Push(c, 0x3F000000u);  // 0060E72C push 0x3F000000
        c.ecx = c.esp + 0x28u;  // 0060E731 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0060E735 push ecx
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060E736 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(0x80EC74u));  // 0060E73C movss xmm0, dword ptr [0x0080EC74]
        Push(c, c.esi);  // 0060E744 push esi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0060E745 movss [esp+0x38], xmm0
        CallAt(c, R32(0x922794u), 0x0060E751);  // 0060E74B call [0x00922794]
        c.esp = c.esp + 0x1Cu;  // 0060E751 add esp, 0x1C
        Push(c, 0x83AC7Cu);  // 0060E754 push 0x83AC7C
        Push(c, c.ecx);  // 0060E759 push ecx
        c.eax = c.esp;  // 0060E75A mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0060E75C mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0060E760 mov [eax], esi
        CallAt(c, 0x0011E750, 0x0060E767);  // 0060E762 call 0x0011E750
        c.edx = c.esp + 0x28u;  // 0060E767 lea edx, [esp+0x28]
        Push(c, c.esi);  // 0060E76B push esi
        Push(c, c.edx);  // 0060E76C push edx
        CallAt(c, R32(0x922B20u), 0x0060E773);  // 0060E76D call [0x00922B20]
        c.ecx = R32(c.eax);  // 0060E773 mov ecx, [eax]
        W32(c.esp + 0x24u, c.ecx);  // 0060E775 mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060E779 mov edx, [eax+0x04]
        Push(c, 0x457A0000u);  // 0060E77C push 0x457A0000
        c.ecx = c.esp + 0x28u;  // 0060E781 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0060E785 push ecx
        W32(c.esp + 0x30u, c.edx);  // 0060E786 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 0060E78A mov eax, [eax+0x08]
        Push(c, 0x3F4CCCCDu);  // 0060E78D push 0x3F4CCCCD
        Push(c, 0x3E4CCCCDu);  // 0060E792 push 0x3E4CCCCD
        W32(c.esp + 0x3Cu, c.eax);  // 0060E797 mov [esp+0x3C], eax
        CallAt(c, R32(0x922444u), 0x0060E7A1);  // 0060E79B call [0x00922444]
        c.esp = c.esp + 0x20u;  // 0060E7A1 add esp, 0x20
        Push(c, 0x80EC64u);  // 0060E7A4 push 0x80EC64
        c.ecx = c.esp + 0x10u;  // 0060E7A9 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0060E7B2);  // 0060E7AD call 0x0011EB50
        Push(c, 0x0u);  // 0060E7B2 push 0x00
        Push(c, 0x0u);  // 0060E7B4 push 0x00
        Push(c, 0x0u);  // 0060E7B6 push 0x00
        c.edx = c.esp + 0x18u;  // 0060E7B8 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0060E7BC push edx
        Push(c, c.esi);  // 0060E7BD push esi
        W32(c.esp + 0x48u, 0x1u);  // 0060E7BE mov dword ptr [esp+0x48], 0x01
        CallAt(c, R32(0x9221DCu), 0x0060E7CC);  // 0060E7C6 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0060E7CC add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0060E7CF lea ecx, [esp+0x0C]
        W32(c.esp + 0x34u, c.edi);  // 0060E7D3 mov [esp+0x34], edi
        CallAt(c, 0x0011D640, 0x0060E7DC);  // 0060E7D7 call 0x0011D640
    }
    c.eax = c.esp + 0xCu;  // 0060E7DC lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0060E7E0 push eax
    c.ecx = c.esp + 0x40u;  // 0060E7E1 lea ecx, [esp+0x40]
    CallAt(c, 0x00119EF0, 0x0060E7EA);  // 0060E7E5 call 0x00119EF0
    Push(c, 0x80EC54u);  // 0060E7EA push 0x80EC54
    Push(c, c.eax);  // 0060E7EF push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 0060E7F0 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D7C0, 0x0060E7FD);  // 0060E7F8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0060E7FD add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0060E800 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0060E804 mov bl, al
    W32(c.esp + 0x34u, c.edi);  // 0060E806 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0060E80F);  // 0060E80A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0060E811 jz 0x0060E8FC
        LoadSS(c, 0, R32(0x80EC50u));  // 0060E817 movss xmm0, dword ptr [0x0080EC50]
        Push(c, 0x0u);  // 0060E81F push 0x00
        Push(c, 0x3F000000u);  // 0060E821 push 0x3F000000
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0060E826 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x80EC4Cu));  // 0060E82C movss xmm0, dword ptr [0x0080EC4C]
        Push(c, 0x3F99999Au);  // 0060E834 push 0x3F99999A
        c.ecx = c.esp + 0x20u;  // 0060E839 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0060E83D push ecx
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0060E83E movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(0x80EC48u));  // 0060E844 movss xmm0, dword ptr [0x0080EC48]
        Push(c, c.esi);  // 0060E84C push esi
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060E84D movss [esp+0x30], xmm0
        CallAt(c, R32(0x922794u), 0x0060E859);  // 0060E853 call [0x00922794]
        Push(c, 0x0u);  // 0060E859 push 0x00
        Push(c, 0x3DCCCCCDu);  // 0060E85B push 0x3DCCCCCD
        Push(c, 0x3F99999Au);  // 0060E860 push 0x3F99999A
        Push(c, 0x42B40000u);  // 0060E865 push 0x42B40000
        Push(c, c.esi);  // 0060E86A push esi
        CallAt(c, R32(0x9227ACu), 0x0060E871);  // 0060E86B call [0x009227AC]
        c.esp = c.esp + 0x28u;  // 0060E871 add esp, 0x28
        Push(c, 0x83AC7Cu);  // 0060E874 push 0x83AC7C
        Push(c, c.ecx);  // 0060E879 push ecx
        c.eax = c.esp;  // 0060E87A mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0060E87C mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0060E880 mov [eax], esi
        CallAt(c, 0x0011E750, 0x0060E887);  // 0060E882 call 0x0011E750
        c.edx = c.esp + 0x28u;  // 0060E887 lea edx, [esp+0x28]
        Push(c, c.esi);  // 0060E88B push esi
        Push(c, c.edx);  // 0060E88C push edx
        CallAt(c, R32(0x922B20u), 0x0060E893);  // 0060E88D call [0x00922B20]
        c.ecx = R32(c.eax);  // 0060E893 mov ecx, [eax]
        W32(c.esp + 0x24u, c.ecx);  // 0060E895 mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060E899 mov edx, [eax+0x04]
        Push(c, 0x457A0000u);  // 0060E89C push 0x457A0000
        c.ecx = c.esp + 0x28u;  // 0060E8A1 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0060E8A5 push ecx
        W32(c.esp + 0x30u, c.edx);  // 0060E8A6 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 0060E8AA mov eax, [eax+0x08]
        Push(c, 0x3F4CCCCDu);  // 0060E8AD push 0x3F4CCCCD
        Push(c, 0x3E800000u);  // 0060E8B2 push 0x3E800000
        W32(c.esp + 0x3Cu, c.eax);  // 0060E8B7 mov [esp+0x3C], eax
        CallAt(c, R32(0x922444u), 0x0060E8C1);  // 0060E8BB call [0x00922444]
        c.esp = c.esp + 0x20u;  // 0060E8C1 add esp, 0x20
        Push(c, 0x80EC64u);  // 0060E8C4 push 0x80EC64
        c.ecx = c.esp + 0x10u;  // 0060E8C9 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0060E8D2);  // 0060E8CD call 0x0011EB50
        Push(c, 0x0u);  // 0060E8D2 push 0x00
        Push(c, 0x0u);  // 0060E8D4 push 0x00
        Push(c, 0x0u);  // 0060E8D6 push 0x00
        c.edx = c.esp + 0x18u;  // 0060E8D8 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0060E8DC push edx
        Push(c, c.esi);  // 0060E8DD push esi
        W32(c.esp + 0x48u, 0x3u);  // 0060E8DE mov dword ptr [esp+0x48], 0x03
        CallAt(c, R32(0x9221DCu), 0x0060E8EC);  // 0060E8E6 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0060E8EC add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0060E8EF lea ecx, [esp+0x0C]
        W32(c.esp + 0x34u, c.edi);  // 0060E8F3 mov [esp+0x34], edi
        CallAt(c, 0x0011D640, 0x0060E8FC);  // 0060E8F7 call 0x0011D640
    }
    c.eax = c.esp + 0xCu;  // 0060E8FC lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0060E900 push eax
    c.ecx = c.esp + 0x40u;  // 0060E901 lea ecx, [esp+0x40]
    CallAt(c, 0x00119EF0, 0x0060E90A);  // 0060E905 call 0x00119EF0
    Push(c, 0x80EC38u);  // 0060E90A push 0x80EC38
    Push(c, c.eax);  // 0060E90F push eax
    W32(c.esp + 0x3Cu, 0x4u);  // 0060E910 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D7C0, 0x0060E91D);  // 0060E918 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0060E91D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0060E920 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0060E924 mov bl, al
    W32(c.esp + 0x34u, c.edi);  // 0060E926 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0060E92F);  // 0060E92A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0060E931 jz 0x0060EA1C
        LoadSS(c, 0, R32(0x80EC34u));  // 0060E937 movss xmm0, dword ptr [0x0080EC34]
        Push(c, 0x0u);  // 0060E93F push 0x00
        Push(c, 0x3F000000u);  // 0060E941 push 0x3F000000
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0060E946 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x80EC30u));  // 0060E94C movss xmm0, dword ptr [0x0080EC30]
        Push(c, 0x3F99999Au);  // 0060E954 push 0x3F99999A
        c.ecx = c.esp + 0x20u;  // 0060E959 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0060E95D push ecx
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0060E95E movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(0x80EC2Cu));  // 0060E964 movss xmm0, dword ptr [0x0080EC2C]
        Push(c, c.esi);  // 0060E96C push esi
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060E96D movss [esp+0x30], xmm0
        CallAt(c, R32(0x922794u), 0x0060E979);  // 0060E973 call [0x00922794]
        Push(c, 0x0u);  // 0060E979 push 0x00
        Push(c, 0x3DCCCCCDu);  // 0060E97B push 0x3DCCCCCD
        Push(c, 0x3F99999Au);  // 0060E980 push 0x3F99999A
        Push(c, 0x42A80000u);  // 0060E985 push 0x42A80000
        Push(c, c.esi);  // 0060E98A push esi
        CallAt(c, R32(0x9227ACu), 0x0060E991);  // 0060E98B call [0x009227AC]
        c.esp = c.esp + 0x28u;  // 0060E991 add esp, 0x28
        Push(c, 0x83AC7Cu);  // 0060E994 push 0x83AC7C
        Push(c, c.ecx);  // 0060E999 push ecx
        c.eax = c.esp;  // 0060E99A mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0060E99C mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0060E9A0 mov [eax], esi
        CallAt(c, 0x0011E750, 0x0060E9A7);  // 0060E9A2 call 0x0011E750
        c.edx = c.esp + 0x28u;  // 0060E9A7 lea edx, [esp+0x28]
        Push(c, c.esi);  // 0060E9AB push esi
        Push(c, c.edx);  // 0060E9AC push edx
        CallAt(c, R32(0x922B20u), 0x0060E9B3);  // 0060E9AD call [0x00922B20]
        c.ecx = R32(c.eax);  // 0060E9B3 mov ecx, [eax]
        W32(c.esp + 0x24u, c.ecx);  // 0060E9B5 mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060E9B9 mov edx, [eax+0x04]
        Push(c, 0x457A0000u);  // 0060E9BC push 0x457A0000
        c.ecx = c.esp + 0x28u;  // 0060E9C1 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0060E9C5 push ecx
        W32(c.esp + 0x30u, c.edx);  // 0060E9C6 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 0060E9CA mov eax, [eax+0x08]
        Push(c, 0x3FC00000u);  // 0060E9CD push 0x3FC00000
        Push(c, 0x3F19999Au);  // 0060E9D2 push 0x3F19999A
        W32(c.esp + 0x3Cu, c.eax);  // 0060E9D7 mov [esp+0x3C], eax
        CallAt(c, R32(0x922444u), 0x0060E9E1);  // 0060E9DB call [0x00922444]
        c.esp = c.esp + 0x20u;  // 0060E9E1 add esp, 0x20
        Push(c, 0x80EC1Cu);  // 0060E9E4 push 0x80EC1C
        c.ecx = c.esp + 0x10u;  // 0060E9E9 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0060E9F2);  // 0060E9ED call 0x0011EB50
        Push(c, 0x0u);  // 0060E9F2 push 0x00
        Push(c, 0x0u);  // 0060E9F4 push 0x00
        Push(c, 0x0u);  // 0060E9F6 push 0x00
        c.edx = c.esp + 0x18u;  // 0060E9F8 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0060E9FC push edx
        Push(c, c.esi);  // 0060E9FD push esi
        W32(c.esp + 0x48u, 0x5u);  // 0060E9FE mov dword ptr [esp+0x48], 0x05
        CallAt(c, R32(0x9221DCu), 0x0060EA0C);  // 0060EA06 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0060EA0C add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0060EA0F lea ecx, [esp+0x0C]
        W32(c.esp + 0x34u, c.edi);  // 0060EA13 mov [esp+0x34], edi
        CallAt(c, 0x0011D640, 0x0060EA1C);  // 0060EA17 call 0x0011D640
    }
    c.eax = c.esp + 0xCu;  // 0060EA1C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0060EA20 push eax
    c.ecx = c.esp + 0x40u;  // 0060EA21 lea ecx, [esp+0x40]
    CallAt(c, 0x00119EF0, 0x0060EA2A);  // 0060EA25 call 0x00119EF0
    Push(c, 0x80EC0Cu);  // 0060EA2A push 0x80EC0C
    Push(c, c.eax);  // 0060EA2F push eax
    W32(c.esp + 0x3Cu, 0x6u);  // 0060EA30 mov dword ptr [esp+0x3C], 0x06
    CallAt(c, 0x0011D7C0, 0x0060EA3D);  // 0060EA38 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0060EA3D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0060EA40 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0060EA44 mov bl, al
    W32(c.esp + 0x34u, c.edi);  // 0060EA46 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0060EA4F);  // 0060EA4A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0060EA51 jz 0x0060EB3C
        LoadSS(c, 0, R32(0x80EC08u));  // 0060EA57 movss xmm0, dword ptr [0x0080EC08]
        Push(c, 0x0u);  // 0060EA5F push 0x00
        Push(c, 0x3F000000u);  // 0060EA61 push 0x3F000000
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0060EA66 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x80EC04u));  // 0060EA6C movss xmm0, dword ptr [0x0080EC04]
        Push(c, 0x3F99999Au);  // 0060EA74 push 0x3F99999A
        c.ecx = c.esp + 0x20u;  // 0060EA79 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0060EA7D push ecx
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0060EA7E movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(0x80EC74u));  // 0060EA84 movss xmm0, dword ptr [0x0080EC74]
        Push(c, c.esi);  // 0060EA8C push esi
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060EA8D movss [esp+0x30], xmm0
        CallAt(c, R32(0x922794u), 0x0060EA99);  // 0060EA93 call [0x00922794]
        Push(c, 0x0u);  // 0060EA99 push 0x00
        Push(c, 0x3DCCCCCDu);  // 0060EA9B push 0x3DCCCCCD
        Push(c, 0x3F99999Au);  // 0060EAA0 push 0x3F99999A
        Push(c, 0x42AC0000u);  // 0060EAA5 push 0x42AC0000
        Push(c, c.esi);  // 0060EAAA push esi
        CallAt(c, R32(0x9227ACu), 0x0060EAB1);  // 0060EAAB call [0x009227AC]
        c.esp = c.esp + 0x28u;  // 0060EAB1 add esp, 0x28
        Push(c, 0x83AC7Cu);  // 0060EAB4 push 0x83AC7C
        Push(c, c.ecx);  // 0060EAB9 push ecx
        c.eax = c.esp;  // 0060EABA mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0060EABC mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0060EAC0 mov [eax], esi
        CallAt(c, 0x0011E750, 0x0060EAC7);  // 0060EAC2 call 0x0011E750
        c.edx = c.esp + 0x28u;  // 0060EAC7 lea edx, [esp+0x28]
        Push(c, c.esi);  // 0060EACB push esi
        Push(c, c.edx);  // 0060EACC push edx
        CallAt(c, R32(0x922B20u), 0x0060EAD3);  // 0060EACD call [0x00922B20]
        c.ecx = R32(c.eax);  // 0060EAD3 mov ecx, [eax]
        W32(c.esp + 0x24u, c.ecx);  // 0060EAD5 mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060EAD9 mov edx, [eax+0x04]
        Push(c, 0x457A0000u);  // 0060EADC push 0x457A0000
        c.ecx = c.esp + 0x28u;  // 0060EAE1 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0060EAE5 push ecx
        W32(c.esp + 0x30u, c.edx);  // 0060EAE6 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 0060EAEA mov eax, [eax+0x08]
        Push(c, 0x3F4CCCCDu);  // 0060EAED push 0x3F4CCCCD
        Push(c, 0x3E99999Au);  // 0060EAF2 push 0x3E99999A
        W32(c.esp + 0x3Cu, c.eax);  // 0060EAF7 mov [esp+0x3C], eax
        CallAt(c, R32(0x922444u), 0x0060EB01);  // 0060EAFB call [0x00922444]
        c.esp = c.esp + 0x20u;  // 0060EB01 add esp, 0x20
        Push(c, 0x80EC64u);  // 0060EB04 push 0x80EC64
        c.ecx = c.esp + 0x10u;  // 0060EB09 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0060EB12);  // 0060EB0D call 0x0011EB50
        Push(c, 0x0u);  // 0060EB12 push 0x00
        Push(c, 0x0u);  // 0060EB14 push 0x00
        Push(c, 0x0u);  // 0060EB16 push 0x00
        c.edx = c.esp + 0x18u;  // 0060EB18 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0060EB1C push edx
        Push(c, c.esi);  // 0060EB1D push esi
        W32(c.esp + 0x48u, 0x7u);  // 0060EB1E mov dword ptr [esp+0x48], 0x07
        CallAt(c, R32(0x9221DCu), 0x0060EB2C);  // 0060EB26 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0060EB2C add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0060EB2F lea ecx, [esp+0x0C]
        W32(c.esp + 0x34u, c.edi);  // 0060EB33 mov [esp+0x34], edi
        CallAt(c, 0x0011D640, 0x0060EB3C);  // 0060EB37 call 0x0011D640
    }
    c.eax = c.esp + 0xCu;  // 0060EB3C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0060EB40 push eax
    c.ecx = c.esp + 0x40u;  // 0060EB41 lea ecx, [esp+0x40]
    CallAt(c, 0x00119EF0, 0x0060EB4A);  // 0060EB45 call 0x00119EF0
    Push(c, 0x80EBF4u);  // 0060EB4A push 0x80EBF4
    Push(c, c.eax);  // 0060EB4F push eax
    W32(c.esp + 0x3Cu, 0x8u);  // 0060EB50 mov dword ptr [esp+0x3C], 0x08
    CallAt(c, 0x0011D7C0, 0x0060EB5D);  // 0060EB58 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0060EB5D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0060EB60 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0060EB64 mov bl, al
    W32(c.esp + 0x34u, c.edi);  // 0060EB66 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0060EB6F);  // 0060EB6A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0060EB71 jz 0x0060ECBE
        Push(c, 0x3ECCCCCDu);  // 0060EB77 push 0x3ECCCCCD
        CallAt(c, 0x0011E4F0, 0x0060EB81);  // 0060EB7C call 0x0011E4F0
        LoadSS(c, 0, R32(0x80EBF0u));  // 0060EB81 movss xmm0, dword ptr [0x0080EBF0]
        Push(c, 0x0u);  // 0060EB89 push 0x00
        Push(c, 0x3F000000u);  // 0060EB8B push 0x3F000000
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0060EB90 movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x80EBECu));  // 0060EB96 movss xmm0, dword ptr [0x0080EBEC]
        Push(c, 0x3F800000u);  // 0060EB9E push 0x3F800000
        c.ecx = c.esp + 0x24u;  // 0060EBA3 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0060EBA7 push ecx
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0060EBA8 movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(0x80EBE8u));  // 0060EBAE movss xmm0, dword ptr [0x0080EBE8]
        Push(c, c.esi);  // 0060EBB6 push esi
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0060EBB7 movss [esp+0x34], xmm0
        CallAt(c, R32(0x922794u), 0x0060EBC3);  // 0060EBBD call [0x00922794]
        Push(c, 0x0u);  // 0060EBC3 push 0x00
        Push(c, 0x3DCCCCCDu);  // 0060EBC5 push 0x3DCCCCCD
        Push(c, 0x3FC00000u);  // 0060EBCA push 0x3FC00000
        Push(c, 0xC2B40000u);  // 0060EBCF push 0xC2B40000
        Push(c, c.esi);  // 0060EBD4 push esi
        CallAt(c, R32(0x9227ACu), 0x0060EBDB);  // 0060EBD5 call [0x009227AC]
        c.esp = c.esp + 0x2Cu;  // 0060EBDB add esp, 0x2C
        Push(c, 0x83AC7Cu);  // 0060EBDE push 0x83AC7C
        Push(c, c.ecx);  // 0060EBE3 push ecx
        c.eax = c.esp;  // 0060EBE4 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0060EBE6 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0060EBEA mov [eax], esi
        CallAt(c, 0x0011E750, 0x0060EBF1);  // 0060EBEC call 0x0011E750
        LoadSS(c, 0, R32(0x80EBE4u));  // 0060EBF1 movss xmm0, dword ptr [0x0080EBE4]
        Push(c, 0x0u);  // 0060EBF9 push 0x00
        Push(c, 0x3F000000u);  // 0060EBFB push 0x3F000000
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0060EC00 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x80EBE0u));  // 0060EC06 movss xmm0, dword ptr [0x0080EBE0]
        Push(c, 0x3F000000u);  // 0060EC0E push 0x3F000000
        c.edx = c.esp + 0x28u;  // 0060EC13 lea edx, [esp+0x28]
        Push(c, c.edx);  // 0060EC17 push edx
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060EC18 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(0x80EBDCu));  // 0060EC1E movss xmm0, dword ptr [0x0080EBDC]
        Push(c, c.esi);  // 0060EC26 push esi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0060EC27 movss [esp+0x38], xmm0
        CallAt(c, R32(0x922794u), 0x0060EC33);  // 0060EC2D call [0x00922794]
        c.esp = c.esp + 0x1Cu;  // 0060EC33 add esp, 0x1C
        Push(c, 0x83AC7Cu);  // 0060EC36 push 0x83AC7C
        Push(c, c.ecx);  // 0060EC3B push ecx
        c.eax = c.esp;  // 0060EC3C mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0060EC3E mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0060EC42 mov [eax], esi
        CallAt(c, 0x0011E750, 0x0060EC49);  // 0060EC44 call 0x0011E750
        c.eax = c.esp + 0x28u;  // 0060EC49 lea eax, [esp+0x28]
        Push(c, c.esi);  // 0060EC4D push esi
        Push(c, c.eax);  // 0060EC4E push eax
        CallAt(c, R32(0x922B20u), 0x0060EC55);  // 0060EC4F call [0x00922B20]
        c.ecx = R32(c.eax);  // 0060EC55 mov ecx, [eax]
        W32(c.esp + 0x24u, c.ecx);  // 0060EC57 mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060EC5B mov edx, [eax+0x04]
        Push(c, 0x457A0000u);  // 0060EC5E push 0x457A0000
        c.ecx = c.esp + 0x28u;  // 0060EC63 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0060EC67 push ecx
        W32(c.esp + 0x30u, c.edx);  // 0060EC68 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 0060EC6C mov eax, [eax+0x08]
        Push(c, 0x3F4CCCCDu);  // 0060EC6F push 0x3F4CCCCD
        Push(c, 0x3E4CCCCDu);  // 0060EC74 push 0x3E4CCCCD
        W32(c.esp + 0x3Cu, c.eax);  // 0060EC79 mov [esp+0x3C], eax
        CallAt(c, R32(0x922444u), 0x0060EC83);  // 0060EC7D call [0x00922444]
        c.esp = c.esp + 0x20u;  // 0060EC83 add esp, 0x20
        Push(c, 0x80EC64u);  // 0060EC86 push 0x80EC64
        c.ecx = c.esp + 0x10u;  // 0060EC8B lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0060EC94);  // 0060EC8F call 0x0011EB50
        Push(c, 0x0u);  // 0060EC94 push 0x00
        Push(c, 0x0u);  // 0060EC96 push 0x00
        Push(c, 0x0u);  // 0060EC98 push 0x00
        c.edx = c.esp + 0x18u;  // 0060EC9A lea edx, [esp+0x18]
        Push(c, c.edx);  // 0060EC9E push edx
        Push(c, c.esi);  // 0060EC9F push esi
        W32(c.esp + 0x48u, 0x9u);  // 0060ECA0 mov dword ptr [esp+0x48], 0x09
        CallAt(c, R32(0x9221DCu), 0x0060ECAE);  // 0060ECA8 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0060ECAE add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0060ECB1 lea ecx, [esp+0x0C]
        W32(c.esp + 0x34u, c.edi);  // 0060ECB5 mov [esp+0x34], edi
        CallAt(c, 0x0011D640, 0x0060ECBE);  // 0060ECB9 call 0x0011D640
    }
    c.eax = c.esp + 0xCu;  // 0060ECBE lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0060ECC2 push eax
    c.ecx = c.esp + 0x40u;  // 0060ECC3 lea ecx, [esp+0x40]
    CallAt(c, 0x00119EF0, 0x0060ECCC);  // 0060ECC7 call 0x00119EF0
    Push(c, 0x80EBCCu);  // 0060ECCC push 0x80EBCC
    Push(c, c.eax);  // 0060ECD1 push eax
    W32(c.esp + 0x3Cu, 0xAu);  // 0060ECD2 mov dword ptr [esp+0x3C], 0x0A
    CallAt(c, 0x0011D7C0, 0x0060ECDF);  // 0060ECDA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0060ECDF add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0060ECE2 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0060ECE6 mov bl, al
    W32(c.esp + 0x34u, c.edi);  // 0060ECE8 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0060ECF1);  // 0060ECEC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0060ECF3 jz 0x0060EDE8
        Push(c, 0x3ECCCCCDu);  // 0060ECF9 push 0x3ECCCCCD
        CallAt(c, 0x0011E4F0, 0x0060ED03);  // 0060ECFE call 0x0011E4F0
        LoadSS(c, 0, R32(0x80EBC8u));  // 0060ED03 movss xmm0, dword ptr [0x0080EBC8]
        Push(c, 0x0u);  // 0060ED0B push 0x00
        Push(c, 0x3F000000u);  // 0060ED0D push 0x3F000000
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0060ED12 movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x80EBC4u));  // 0060ED18 movss xmm0, dword ptr [0x0080EBC4]
        Push(c, 0x3F99999Au);  // 0060ED20 push 0x3F99999A
        c.ecx = c.esp + 0x24u;  // 0060ED25 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0060ED29 push ecx
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0060ED2A movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(0x80EBC0u));  // 0060ED30 movss xmm0, dword ptr [0x0080EBC0]
        Push(c, c.esi);  // 0060ED38 push esi
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0060ED39 movss [esp+0x34], xmm0
        CallAt(c, R32(0x922794u), 0x0060ED45);  // 0060ED3F call [0x00922794]
        Push(c, 0x0u);  // 0060ED45 push 0x00
        Push(c, 0x3DCCCCCDu);  // 0060ED47 push 0x3DCCCCCD
        Push(c, 0x3F99999Au);  // 0060ED4C push 0x3F99999A
        Push(c, 0x42B40000u);  // 0060ED51 push 0x42B40000
        Push(c, c.esi);  // 0060ED56 push esi
        CallAt(c, R32(0x9227ACu), 0x0060ED5D);  // 0060ED57 call [0x009227AC]
        c.esp = c.esp + 0x2Cu;  // 0060ED5D add esp, 0x2C
        Push(c, 0x83AC7Cu);  // 0060ED60 push 0x83AC7C
        Push(c, c.ecx);  // 0060ED65 push ecx
        c.eax = c.esp;  // 0060ED66 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0060ED68 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0060ED6C mov [eax], esi
        CallAt(c, 0x0011E750, 0x0060ED73);  // 0060ED6E call 0x0011E750
        c.edx = c.esp + 0x28u;  // 0060ED73 lea edx, [esp+0x28]
        Push(c, c.esi);  // 0060ED77 push esi
        Push(c, c.edx);  // 0060ED78 push edx
        CallAt(c, R32(0x922B20u), 0x0060ED7F);  // 0060ED79 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0060ED7F mov ecx, [eax]
        W32(c.esp + 0x24u, c.ecx);  // 0060ED81 mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060ED85 mov edx, [eax+0x04]
        Push(c, 0x457A0000u);  // 0060ED88 push 0x457A0000
        c.ecx = c.esp + 0x28u;  // 0060ED8D lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0060ED91 push ecx
        W32(c.esp + 0x30u, c.edx);  // 0060ED92 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 0060ED96 mov eax, [eax+0x08]
        Push(c, 0x3F4CCCCDu);  // 0060ED99 push 0x3F4CCCCD
        Push(c, 0x3E800000u);  // 0060ED9E push 0x3E800000
        W32(c.esp + 0x3Cu, c.eax);  // 0060EDA3 mov [esp+0x3C], eax
        CallAt(c, R32(0x922444u), 0x0060EDAD);  // 0060EDA7 call [0x00922444]
        c.esp = c.esp + 0x20u;  // 0060EDAD add esp, 0x20
        Push(c, 0x80EC64u);  // 0060EDB0 push 0x80EC64
        c.ecx = c.esp + 0x14u;  // 0060EDB5 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0060EDBE);  // 0060EDB9 call 0x0011EB50
        Push(c, 0x0u);  // 0060EDBE push 0x00
        Push(c, 0x0u);  // 0060EDC0 push 0x00
        Push(c, 0x0u);  // 0060EDC2 push 0x00
        c.edx = c.esp + 0x1Cu;  // 0060EDC4 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0060EDC8 push edx
        Push(c, c.esi);  // 0060EDC9 push esi
        W32(c.esp + 0x48u, 0xBu);  // 0060EDCA mov dword ptr [esp+0x48], 0x0B
        CallAt(c, R32(0x9221DCu), 0x0060EDD8);  // 0060EDD2 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0060EDD8 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 0060EDDB lea ecx, [esp+0x10]
        W32(c.esp + 0x34u, c.edi);  // 0060EDDF mov [esp+0x34], edi
        CallAt(c, 0x0011D640, 0x0060EDE8);  // 0060EDE3 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0060EDE8 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0060EDEC pop edi
    c.esi = Pop(c);  // 0060EDED pop esi
    W32(c.fs_base, c.ecx);  // 0060EDEE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060EDF5 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0060EDF6 add esp, 0x2C
    return Ret(c);  // 0060EDF9 ret
}

// BroLvl_piano_lupo_Ev8DoorOpenGoals_WaitTill_6153D0 (006153D0): the texts targetname, ev8_dooropen_goal1, ev8_dooropen_goal2, ev8_dooropen_goal3, ev8_dooropen_goal4, ev8_dooropen_goal5, naval guy move up 9b, ev8_door_decider, PIA_E08L01_HAW_GetToTheTo, goal, PIA_E07L05_HAW_DoorsJamme, PIA_E07L06_BLO_StepAsideS, piano_lupo_zone15, ev8_maindoor, gate kick done, 165, naval guy move up 10, ev8_bunker_trig2, trigger, objective 21 complete; calls ScriptString_FromText, ScriptString_Release, Scr_HashName, Scr_WaitTill, ScrWait_NotifyName, Scr_WaitOnObject, BroScr_GetFriendlyChainNode; the script interface's 0x9221CC, 0x922688, 0x922214, 0x922210, 0x9221A4, 0x9221C4, 0x92220C, 0x922DF4, 0x922AC0, 0x922B20, 0x9224C0, 0x922494, 0x922928, 0x92216C, 0x922574, 0x922618, 0x92268C, 0x9227B0, 0x922570; an SEH frame
void BroLvl_piano_lupo_Ev8DoorOpenGoals_WaitTill_6153D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006153D0 push 0xFFFFFFFF
    Push(c, 0x354380u);  // 006153D2 push 0x354380
    c.eax = R32(c.fs_base);  // 006153D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006153DD push eax
    W32(c.fs_base, c.esp);  // 006153DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006153E5 sub esp, 0x44
    Push(c, c.ebx);  // 006153E8 push ebx
    Push(c, c.ebp);  // 006153E9 push ebp
    Push(c, c.esi);  // 006153EA push esi
    Push(c, c.edi);  // 006153EB push edi
    Push(c, 0x82DDA8u);  // 006153EC push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006153F1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006153FA);  // 006153F5 call 0x0011EB50
    c.ebp = 0u;  // 006153FA xor ebp, ebp
    Push(c, 0x80F5D4u);  // 006153FC push 0x80F5D4
    c.ecx = c.esp + 0x18u;  // 00615401 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.ebp);  // 00615405 mov [esp+0x60], ebp
    CallAt(c, 0x0011EB50, 0x0061540E);  // 00615409 call 0x0011EB50
    Push(c, c.ebp);  // 0061540E push ebp
    Push(c, c.ebp);  // 0061540F push ebp
    c.eax = c.esp + 0x20u;  // 00615410 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00615414 push eax
    c.ecx = c.esp + 0x20u;  // 00615415 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00615419 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 0061541A mov byte ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00615425);  // 0061541F call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00615425 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00615428 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0061542D mov [esp+0x10], eax
    if (ua == ub) {  // 00615431 jnz 0x00615437
        W32(c.esp + 0x10u, c.ebp);  // 00615433 mov [esp+0x10], ebp
    }
    c.ecx = c.esp + 0x14u;  // 00615437 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 0061543B mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x00615445);  // 00615440 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00615445 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.esi);  // 00615449 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00615452);  // 0061544D call 0x0011D640
    Push(c, 0x82DDA8u);  // 00615452 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00615457 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00615460);  // 0061545B call 0x0011EB50
    c.ebx = 0x2u;  // 00615460 mov ebx, 0x02
    Push(c, 0x80F5C0u);  // 00615465 push 0x80F5C0
    c.ecx = c.esp + 0x18u;  // 0061546A lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.ebx);  // 0061546E mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x00615477);  // 00615472 call 0x0011EB50
    Push(c, c.ebp);  // 00615477 push ebp
    Push(c, c.ebp);  // 00615478 push ebp
    c.edx = c.esp + 0x24u;  // 00615479 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0061547D push edx
    c.eax = c.esp + 0x20u;  // 0061547E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00615482 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 00615483 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0061548E);  // 00615488 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061548E add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00615493 mov [esp+0x18], eax
    if (ua == ub) {  // 00615497 jnz 0x0061549D
        W32(c.esp + 0x18u, c.ebp);  // 00615499 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F04u);  // 0061549D mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 006154A3 mov eax, [ecx+0x880]
    c.edx = c.esp + 0x18u;  // 006154A9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006154AD push edx
    Push(c, c.eax);  // 006154AE push eax
    CallAt(c, R32(0x922688u), 0x006154B5);  // 006154AF call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006154B5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006154B8 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006154BC mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x006154C5);  // 006154C0 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006154C5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.esi);  // 006154C9 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x006154D2);  // 006154CD call 0x0011D640
    Push(c, 0x82DDA8u);  // 006154D2 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006154D7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006154E0);  // 006154DB call 0x0011EB50
    c.ebx = 0x4u;  // 006154E0 mov ebx, 0x04
    Push(c, 0x80F5ACu);  // 006154E5 push 0x80F5AC
    c.ecx = c.esp + 0x1Cu;  // 006154EA lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.ebx);  // 006154EE mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x006154F7);  // 006154F2 call 0x0011EB50
    Push(c, c.ebp);  // 006154F7 push ebp
    Push(c, c.ebp);  // 006154F8 push ebp
    c.eax = c.esp + 0x1Cu;  // 006154F9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006154FD push eax
    c.ecx = c.esp + 0x24u;  // 006154FE lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00615502 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 00615503 mov byte ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0061550E);  // 00615508 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061550E add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.eax);  // 00615513 mov [esp+0x1C], eax
    if (ua == ub) {  // 00615517 jnz 0x0061551D
        W32(c.esp + 0x1Cu, c.ebp);  // 00615519 mov [esp+0x1C], ebp
    }
    c.edx = R32(0x921F04u);  // 0061551D mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00615523 mov eax, [edx+0x854]
    c.ecx = c.esp + 0x1Cu;  // 00615529 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0061552D push ecx
    Push(c, c.eax);  // 0061552E push eax
    CallAt(c, R32(0x922688u), 0x00615535);  // 0061552F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00615535 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00615538 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0061553C mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00615545);  // 00615540 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00615545 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00615549 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00615552);  // 0061554D call 0x0011D640
    Push(c, 0x82DDA8u);  // 00615552 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00615557 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00615560);  // 0061555B call 0x0011EB50
    c.ebx = 0x6u;  // 00615560 mov ebx, 0x06
    Push(c, 0x80F598u);  // 00615565 push 0x80F598
    c.ecx = c.esp + 0x1Cu;  // 0061556A lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.ebx);  // 0061556E mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x00615577);  // 00615572 call 0x0011EB50
    Push(c, c.ebp);  // 00615577 push ebp
    Push(c, c.ebp);  // 00615578 push ebp
    c.edx = c.esp + 0x1Cu;  // 00615579 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0061557D push edx
    c.eax = c.esp + 0x24u;  // 0061557E lea eax, [esp+0x24]
    Push(c, c.eax);  // 00615582 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 00615583 mov byte ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221CCu), 0x0061558E);  // 00615588 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061558E add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.eax);  // 00615593 mov [esp+0x1C], eax
    if (ua == ub) {  // 00615597 jnz 0x0061559D
        W32(c.esp + 0x1Cu, c.ebp);  // 00615599 mov [esp+0x1C], ebp
    }
    c.ecx = R32(0x921F04u);  // 0061559D mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x960u);  // 006155A3 mov eax, [ecx+0x960]
    c.edx = c.esp + 0x1Cu;  // 006155A9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006155AD push edx
    Push(c, c.eax);  // 006155AE push eax
    CallAt(c, R32(0x922688u), 0x006155B5);  // 006155AF call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006155B5 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006155B8 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006155BC mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x006155C5);  // 006155C0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006155C5 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 006155C9 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x006155D2);  // 006155CD call 0x0011D640
    c.eax = R32(0x921F04u);  // 006155D2 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 006155D7 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 006155DD push ecx
    CallAt(c, R32(0x922214u), 0x006155E4);  // 006155DE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006155E4 add esp, 0x04
    if (c.eax == 0) goto loc_0061568D;  // 006155E9 jz 0x0061568D
    c.edx = R32(0x921F04u);  // 006155EF mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 006155F5 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 006155FB push eax
    CallAt(c, R32(0x922210u), 0x00615602);  // 006155FC call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00615602 add esp, 0x04
    if (c.eax == 0) goto loc_0061568D;  // 00615607 jz 0x0061568D
    Push(c, 0x82DDA8u);  // 0061560D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00615612 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061561B);  // 00615616 call 0x0011EB50
    c.ebx = 0x8u;  // 0061561B mov ebx, 0x08
    Push(c, 0x80F584u);  // 00615620 push 0x80F584
    c.ecx = c.esp + 0x1Cu;  // 00615625 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.ebx);  // 00615629 mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x00615632);  // 0061562D call 0x0011EB50
    Push(c, c.ebp);  // 00615632 push ebp
    Push(c, c.ebp);  // 00615633 push ebp
    c.eax = c.esp + 0x1Cu;  // 00615634 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00615638 push eax
    c.ecx = c.esp + 0x24u;  // 00615639 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0061563D push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 0061563E mov byte ptr [esp+0x6C], 0x09
    CallAt(c, R32(0x9221CCu), 0x00615649);  // 00615643 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00615649 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.eax);  // 0061564E mov [esp+0x1C], eax
    if (ua == ub) {  // 00615652 jnz 0x00615658
        W32(c.esp + 0x1Cu, c.ebp);  // 00615654 mov [esp+0x1C], ebp
    }
    c.edx = R32(0x921F04u);  // 00615658 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 0061565E mov eax, [edx+0x8B8]
    c.ecx = c.esp + 0x1Cu;  // 00615664 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00615668 push ecx
    Push(c, c.eax);  // 00615669 push eax
    CallAt(c, R32(0x922688u), 0x00615670);  // 0061566A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00615670 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00615673 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00615677 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00615680);  // 0061567B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00615680 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00615684 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x0061568D);  // 00615688 call 0x0011D640
loc_0061568D:
    c.eax = R32(0x921F04u);  // 0061568D mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00615694 jz 0x0061569B
        c.edi = c.eax + 0x4u;  // 00615696 lea edi, [eax+0x04]
        goto loc_0061569D;  // 00615699 jmp 0x0061569D
    }
    c.edi = 0u;  // 0061569B xor edi, edi
loc_0061569D:
    c.edx = c.esp + 0x1Cu;  // 0061569D lea edx, [esp+0x1C]
    Push(c, 0x80E158u);  // 006156A1 push 0x80E158
    Push(c, c.edx);  // 006156A6 push edx
    CallAt(c, 0x0011D890, 0x006156AC);  // 006156A7 call 0x0011D890
    c.eax = R32(c.eax);  // 006156AC mov eax, [eax]
    c.ecx = R32(c.edi);  // 006156AE mov ecx, [edi]
    Push(c, c.eax);  // 006156B0 push eax
    Push(c, c.ecx);  // 006156B1 push ecx
    CallAt(c, R32(0x9221A4u), 0x006156B8);  // 006156B2 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006156B8 add esp, 0x10
    Push(c, 0x80F570u);  // 006156BB push 0x80F570
    c.ecx = c.esp + 0x20u;  // 006156C0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006156C9);  // 006156C4 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006156C9 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006156CE push eax
    Push(c, c.ecx);  // 006156CF push ecx
    W32(c.esp + 0x20u, c.esp);  // 006156D0 mov [esp+0x20], esp
    c.edi = c.esp;  // 006156D4 mov edi, esp
    Push(c, c.ebp);  // 006156D6 push ebp
    Push(c, c.ebp);  // 006156D7 push ebp
    Push(c, c.ebp);  // 006156D8 push ebp
    c.eax = c.esp + 0x30u;  // 006156D9 lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 006156DD push 0xD786B4C
    Push(c, c.eax);  // 006156E2 push eax
    W32(c.esp + 0x78u, 0xAu);  // 006156E3 mov dword ptr [esp+0x78], 0x0A
    CallAt(c, R32(0x9221C4u), 0x006156F1);  // 006156EB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006156F1 add esp, 0x14
    W32(c.edi, c.eax);  // 006156F4 mov [edi], eax
    CallAt(c, 0x0011E570, 0x006156FB);  // 006156F6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006156FB add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006156FE lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.esi);  // 00615702 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x0061570B);  // 00615706 call 0x0011D640
    Push(c, 0x80F554u);  // 0061570B push 0x80F554
    c.ecx = c.esp + 0x20u;  // 00615710 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00615719);  // 00615714 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 00615719 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 0061571F mov eax, [ecx+0x880]
    Push(c, c.ebp);  // 00615725 push ebp
    Push(c, c.ebp);  // 00615726 push ebp
    c.edx = c.esp + 0x24u;  // 00615727 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0061572B push edx
    Push(c, c.eax);  // 0061572C push eax
    W32(c.esp + 0x6Cu, 0xBu);  // 0061572D mov dword ptr [esp+0x6C], 0x0B
    CallAt(c, R32(0x92220Cu), 0x0061573B);  // 00615735 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061573B add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0061573E lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.esi);  // 00615742 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x0061574B);  // 00615746 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061574B mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 00615750 mov ecx, [eax+0x880]
    Push(c, 0x40800000u);  // 00615756 push 0x40800000
    Push(c, c.ecx);  // 0061575B push ecx
    CallAt(c, R32(0x922DF4u), 0x00615762);  // 0061575C call [0x00922DF4]
    c.edx = R32(0x921F04u);  // 00615762 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00615768 mov eax, [edx+0x880]
    c.ecx = c.esp + 0x18u;  // 0061576E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00615772 push ecx
    Push(c, c.eax);  // 00615773 push eax
    CallAt(c, R32(0x922688u), 0x0061577A);  // 00615774 call [0x00922688]
    c.edx = R32(0x921F04u);  // 0061577A mov edx, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00615780 add esp, 0x10
    Push(c, 0x83AD18u);  // 00615783 push 0x83AD18
    Push(c, c.ecx);  // 00615788 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 00615789 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0061578F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00615791 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00615795 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0061579C);  // 00615797 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0061579C add esp, 0x08
    Push(c, 0x80F538u);  // 0061579F push 0x80F538
    c.ecx = c.esp + 0x20u;  // 006157A4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006157AD);  // 006157A8 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006157AD mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006157B3 mov eax, [edx+0x880]
    Push(c, c.ebp);  // 006157B9 push ebp
    W32(c.esp + 0x60u, 0xCu);  // 006157BA mov dword ptr [esp+0x60], 0x0C
    Push(c, 0x87C3B29Fu);  // 006157C2 push 0x87C3B29F
    c.ecx = c.esp + 0x24u;  // 006157C7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006157CB push ecx
    Push(c, c.eax);  // 006157CC push eax
    CallAt(c, R32(0x92220Cu), 0x006157D3);  // 006157CD call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006157D3 add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0x1Cu;  // 006157D8 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006157DC setnz bl
    W32(c.esp + 0x5Cu, c.esi);  // 006157DF mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x006157E8);  // 006157E3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006157EA jz 0x0061580F
        c.edx = R32(0x921F04u);  // 006157EC mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 006157F2 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 006157F7 push eax
        Push(c, c.ecx);  // 006157F8 push ecx
        c.ecx = R32(c.edx + 0x880u);  // 006157F9 mov ecx, [edx+0x880]
        c.eax = c.esp;  // 006157FF mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00615801 mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 00615805 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0061580C);  // 00615807 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0061580C add esp, 0x08
    }
    Push(c, 0x80F51Cu);  // 0061580F push 0x80F51C
    c.ecx = c.esp + 0x20u;  // 00615814 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0061581D);  // 00615818 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0061581D mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00615823 mov eax, [edx+0x854]
    Push(c, c.ebp);  // 00615829 push ebp
    Push(c, 0x87C3B29Fu);  // 0061582A push 0x87C3B29F
    c.ecx = c.esp + 0x24u;  // 0061582F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00615833 push ecx
    Push(c, c.eax);  // 00615834 push eax
    W32(c.esp + 0x6Cu, 0xDu);  // 00615835 mov dword ptr [esp+0x6C], 0x0D
    CallAt(c, R32(0x92220Cu), 0x00615843);  // 0061583D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00615843 add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0x1Cu;  // 00615848 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0061584C setnz bl
    W32(c.esp + 0x5Cu, c.esi);  // 0061584F mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00615858);  // 00615853 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0061585A jz 0x0061587F
        c.edx = R32(0x921F04u);  // 0061585C mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 00615862 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 00615867 push eax
        Push(c, c.ecx);  // 00615868 push ecx
        c.ecx = R32(c.edx + 0x854u);  // 00615869 mov ecx, [edx+0x854]
        c.eax = c.esp;  // 0061586F mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00615871 mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 00615875 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0061587C);  // 00615877 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0061587C add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0061587F push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00615884 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061588D);  // 00615888 call 0x0011EB50
    c.ebx = 0xEu;  // 0061588D mov ebx, 0x0E
    Push(c, 0x80F5C0u);  // 00615892 push 0x80F5C0
    c.ecx = c.esp + 0x1Cu;  // 00615897 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.ebx);  // 0061589B mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x006158A4);  // 0061589F call 0x0011EB50
    Push(c, c.ebp);  // 006158A4 push ebp
    Push(c, c.ebp);  // 006158A5 push ebp
    c.edx = c.esp + 0x1Cu;  // 006158A6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006158AA push edx
    c.eax = c.esp + 0x24u;  // 006158AB lea eax, [esp+0x24]
    Push(c, c.eax);  // 006158AF push eax
    W8(c.esp + 0x6Cu, uint8_t(0xFu));  // 006158B0 mov byte ptr [esp+0x6C], 0x0F
    CallAt(c, R32(0x9221CCu), 0x006158BB);  // 006158B5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006158BB add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.eax);  // 006158C0 mov [esp+0x1C], eax
    if (ua == ub) {  // 006158C4 jnz 0x006158CA
        W32(c.esp + 0x1Cu, c.ebp);  // 006158C6 mov [esp+0x1C], ebp
    }
    c.ecx = R32(0x921F04u);  // 006158CA mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 006158D0 mov eax, [ecx+0x880]
    c.edx = c.esp + 0x1Cu;  // 006158D6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006158DA push edx
    Push(c, c.eax);  // 006158DB push eax
    CallAt(c, R32(0x922688u), 0x006158E2);  // 006158DC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006158E2 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006158E5 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006158E9 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x006158F2);  // 006158ED call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006158F2 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 006158F6 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x006158FF);  // 006158FA call 0x0011D640
    c.eax = R32(0x921F04u);  // 006158FF mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x854u);  // 00615904 mov ecx, [eax+0x854]
    Push(c, 0x40800000u);  // 0061590A push 0x40800000
    Push(c, c.ecx);  // 0061590F push ecx
    CallAt(c, R32(0x922DF4u), 0x00615916);  // 00615910 call [0x00922DF4]
    c.edx = R32(0x921F04u);  // 00615916 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0061591C mov eax, [edx+0x854]
    c.ecx = c.esp + 0x18u;  // 00615922 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00615926 push ecx
    Push(c, c.eax);  // 00615927 push eax
    CallAt(c, R32(0x922688u), 0x0061592E);  // 00615928 call [0x00922688]
    c.edx = R32(0x921F04u);  // 0061592E mov edx, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00615934 add esp, 0x10
    Push(c, 0x83AD18u);  // 00615937 push 0x83AD18
    Push(c, c.ecx);  // 0061593C push ecx
    c.ecx = R32(c.edx + 0x854u);  // 0061593D mov ecx, [edx+0x854]
    c.eax = c.esp;  // 00615943 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00615945 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00615949 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00615950);  // 0061594B call 0x0011E750
    c.edx = R32(c.esp + 0x18u);  // 00615950 mov edx, [esp+0x18]
    Push(c, c.edx);  // 00615954 push edx
    c.eax = c.esp + 0x48u;  // 00615955 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00615959 push eax
    CallAt(c, R32(0x922AC0u), 0x00615960);  // 0061595A call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00615960 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00615962 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00615966 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00615969 mov ecx, [0x00921F04]
    W32(c.esp + 0x38u, c.edx);  // 0061596F mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00615973 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.eax);  // 00615976 mov [esp+0x3C], eax
    c.edx = R32(c.ecx + 0x854u);  // 0061597A mov edx, [ecx+0x854]
    Push(c, c.edx);  // 00615980 push edx
    c.eax = c.esp + 0x5Cu;  // 00615981 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00615985 push eax
    CallAt(c, R32(0x922B20u), 0x0061598C);  // 00615986 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061598C mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0061598E mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00615992 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00615995 mov ecx, [0x00921F04]
    W32(c.esp + 0x4Cu, c.edx);  // 0061599B mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0061599F mov eax, [eax+0x08]
    c.edx = R32(0x8C9F44u);  // 006159A2 mov edx, [0x008C9F44]
    Push(c, c.edx);  // 006159A8 push edx
    W32(c.esp + 0x54u, c.eax);  // 006159A9 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x854u);  // 006159AD mov eax, [ecx+0x854]
    c.ecx = c.esp + 0x40u;  // 006159B3 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006159B7 push ecx
    c.edx = c.esp + 0x50u;  // 006159B8 lea edx, [esp+0x50]
    Push(c, c.edx);  // 006159BC push edx
    Push(c, 0x54E3B2B6u);  // 006159BD push 0x54E3B2B6
    Push(c, c.eax);  // 006159C2 push eax
    CallAt(c, R32(0x9224C0u), 0x006159C9);  // 006159C3 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 006159C9 add esp, 0x2C
    Push(c, 0x80E648u);  // 006159CC push 0x80E648
    c.ecx = c.esp + 0x20u;  // 006159D1 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006159DA);  // 006159D5 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 006159DA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006159DE push eax
    W32(c.esp + 0x60u, 0x10u);  // 006159DF mov dword ptr [esp+0x60], 0x10
    CallAt(c, R32(0x922494u), 0x006159ED);  // 006159E7 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006159ED add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 006159F0 lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 006159F4 mov edi, eax
    W32(c.esp + 0x5Cu, c.esi);  // 006159F6 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x006159FF);  // 006159FA call 0x0011D640
    Push(c, c.edi);  // 006159FF push edi
    CallAt(c, 0x0011E780, 0x00615A05);  // 00615A00 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00615A05 add esp, 0x04
    Push(c, 0x80F50Cu);  // 00615A08 push 0x80F50C
    c.ecx = c.esp + 0x20u;  // 00615A0D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00615A16);  // 00615A11 call 0x0011EB50
    Push(c, c.ebp);  // 00615A16 push ebp
    Push(c, c.ebp);  // 00615A17 push ebp
    Push(c, c.ebp);  // 00615A18 push ebp
    c.ecx = c.esp + 0x28u;  // 00615A19 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00615A1D push 0xD786B4C
    Push(c, c.ecx);  // 00615A22 push ecx
    W32(c.esp + 0x70u, 0x11u);  // 00615A23 mov dword ptr [esp+0x70], 0x11
    CallAt(c, R32(0x9221C4u), 0x00615A31);  // 00615A2B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00615A31 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00615A34 lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 00615A38 mov edi, eax
    W32(c.esp + 0x5Cu, c.esi);  // 00615A3A mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00615A43);  // 00615A3E call 0x0011D640
    c.ebx = R32(0x921F04u);  // 00615A43 mov ebx, [0x00921F04]
    Push(c, 0x10u);  // 00615A49 push 0x10
    c.ebx = c.ebx + 0x854u;  // 00615A4B add ebx, 0x854
    CallAt(c, R32(0x922928u), 0x00615A57);  // 00615A51 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00615A57 add esp, 0x04
    if (c.eax != c.ebp) {  // 00615A5C jz 0x00615A75
        W32(c.eax, 0x7F4A28u);  // 00615A5E mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x604460u);  // 00615A64 mov dword ptr [eax+0x04], 0x604460
        W32(c.eax + 0x8u, c.edi);  // 00615A6B mov [eax+0x08], edi
        c.edx = R32(c.ebx);  // 00615A6E mov edx, [ebx]
        W32(c.eax + 0xCu, c.edx);  // 00615A70 mov [eax+0x0C], edx
        goto loc_00615A77;  // 00615A73 jmp 0x00615A77
    }
    c.eax = 0u;  // 00615A75 xor eax, eax
loc_00615A77:
    Push(c, c.ebp);  // 00615A77 push ebp
    Push(c, c.eax);  // 00615A78 push eax
    Push(c, c.edi);  // 00615A79 push edi
    Push(c, c.ebp);  // 00615A7A push ebp
    Push(c, c.ebp);  // 00615A7B push ebp
    Push(c, c.ebp);  // 00615A7C push ebp
    CallAt(c, R32(0x92216Cu), 0x00615A83);  // 00615A7D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00615A83 add esp, 0x18
    c.eax = 0x54E3B2B6u;  // 00615A86 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00615A8B push eax
    Push(c, c.ecx);  // 00615A8C push ecx
    c.ecx = R32(0x921F04u);  // 00615A8D mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x854u);  // 00615A93 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 00615A99 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00615A9B mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00615A9F mov [eax], edx
    CallAt(c, 0x0011E570, 0x00615AA6);  // 00615AA1 call 0x0011E570
    c.eax = R32(0x921F04u);  // 00615AA6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00615AAB add esp, 0x08
    if (c.eax != c.ebp) {  // 00615AB0 jz 0x00615AB7
        c.ebx = c.eax + 0x4u;  // 00615AB2 lea ebx, [eax+0x04]
        goto loc_00615AB9;  // 00615AB5 jmp 0x00615AB9
    }
    c.ebx = 0u;  // 00615AB7 xor ebx, ebx
loc_00615AB9:
    c.eax = c.esp + 0x1Cu;  // 00615AB9 lea eax, [esp+0x1C]
    Push(c, 0x80E728u);  // 00615ABD push 0x80E728
    Push(c, c.eax);  // 00615AC2 push eax
    CallAt(c, 0x0011D890, 0x00615AC8);  // 00615AC3 call 0x0011D890
    c.eax = R32(c.eax);  // 00615AC8 mov eax, [eax]
    c.ecx = R32(c.ebx);  // 00615ACA mov ecx, [ebx]
    Push(c, c.eax);  // 00615ACC push eax
    Push(c, c.ecx);  // 00615ACD push ecx
    CallAt(c, R32(0x9221A4u), 0x00615AD4);  // 00615ACE call [0x009221A4]
    Push(c, c.edi);  // 00615AD4 push edi
    CallAt(c, R32(0x922574u), 0x00615ADB);  // 00615AD5 call [0x00922574]
    c.esp = c.esp + 0x10u;  // 00615ADB add esp, 0x10
    c.ecx = c.esp;  // 00615ADE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00615AE0 mov [esp+0x20], esp
    Push(c, 0x80F508u);  // 00615AE4 push 0x80F508
    CallAt(c, 0x0011EB50, 0x00615AEE);  // 00615AE9 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 00615AEE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00615AF2 push ecx
    CallAt(c, 0x001AA3B0, 0x00615AF8);  // 00615AF3 call 0x001AA3B0
    c.edx = R32(0x921F04u);  // 00615AF8 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 00615AFE mov ecx, [edx+0x7F8]
    Push(c, c.eax);  // 00615B04 push eax
    Push(c, c.ecx);  // 00615B05 push ecx
    CallAt(c, R32(0x922618u), 0x00615B0C);  // 00615B06 call [0x00922618]
    c.eax = R32(0x921F04u);  // 00615B0C mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00615B11 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00615B17 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 00615B1D push ecx
    Push(c, c.eax);  // 00615B1E push eax
    CallAt(c, R32(0x92268Cu), 0x00615B25);  // 00615B1F call [0x0092268C]
    c.eax = R32(0x921F04u);  // 00615B25 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00615B2A mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 00615B30 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 00615B36 push ecx
    Push(c, c.eax);  // 00615B37 push eax
    CallAt(c, R32(0x92268Cu), 0x00615B3E);  // 00615B38 call [0x0092268C]
    c.eax = R32(0x921F04u);  // 00615B3E mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00615B43 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 00615B49 mov eax, [eax+0x960]
    Push(c, c.ecx);  // 00615B4F push ecx
    Push(c, c.eax);  // 00615B50 push eax
    CallAt(c, R32(0x92268Cu), 0x00615B57);  // 00615B51 call [0x0092268C]
    c.eax = R32(0x921F04u);  // 00615B57 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00615B5C mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 00615B62 push ecx
    CallAt(c, R32(0x922214u), 0x00615B69);  // 00615B63 call [0x00922214]
    c.esp = c.esp + 0x2Cu;  // 00615B69 add esp, 0x2C
    if (c.eax == 0) goto loc_00615BA6;  // 00615B6E jz 0x00615BA6
    c.edx = R32(0x921F04u);  // 00615B70 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00615B76 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00615B7C push eax
    CallAt(c, R32(0x922210u), 0x00615B83);  // 00615B7D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00615B83 add esp, 0x04
    if (c.eax == 0) goto loc_00615BA6;  // 00615B88 jz 0x00615BA6
    c.eax = R32(0x921F04u);  // 00615B8A mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00615B8F mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8B8u);  // 00615B95 mov eax, [eax+0x8B8]
    Push(c, c.ecx);  // 00615B9B push ecx
    Push(c, c.eax);  // 00615B9C push eax
    CallAt(c, R32(0x92268Cu), 0x00615BA3);  // 00615B9D call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 00615BA3 add esp, 0x08
loc_00615BA6:
    c.eax = R32(0x921F04u);  // 00615BA6 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00615BAD jz 0x00615BB4
        c.ebx = c.eax + 0x4u;  // 00615BAF lea ebx, [eax+0x04]
        goto loc_00615BB6;  // 00615BB2 jmp 0x00615BB6
    }
    c.ebx = 0u;  // 00615BB4 xor ebx, ebx
loc_00615BB6:
    c.eax = c.esp + 0x1Cu;  // 00615BB6 lea eax, [esp+0x1C]
    Push(c, 0x80E12Cu);  // 00615BBA push 0x80E12C
    Push(c, c.eax);  // 00615BBF push eax
    CallAt(c, 0x0011D890, 0x00615BC5);  // 00615BC0 call 0x0011D890
    c.eax = R32(c.eax);  // 00615BC5 mov eax, [eax]
    c.ecx = R32(c.ebx);  // 00615BC7 mov ecx, [ebx]
    Push(c, c.eax);  // 00615BC9 push eax
    Push(c, c.ecx);  // 00615BCA push ecx
    CallAt(c, R32(0x9221A4u), 0x00615BD1);  // 00615BCB call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00615BD1 add esp, 0x10
    Push(c, 0x80F4F4u);  // 00615BD4 push 0x80F4F4
    c.ecx = c.esp + 0x20u;  // 00615BD9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00615BE2);  // 00615BDD call 0x0011EB50
    Push(c, 0x83AA58u);  // 00615BE2 push 0x83AA58
    Push(c, c.ecx);  // 00615BE7 push ecx
    W32(c.esp + 0x20u, c.esp);  // 00615BE8 mov [esp+0x20], esp
    c.ebx = c.esp;  // 00615BEC mov ebx, esp
    Push(c, c.ebp);  // 00615BEE push ebp
    Push(c, c.ebp);  // 00615BEF push ebp
    Push(c, c.ebp);  // 00615BF0 push ebp
    c.ecx = c.esp + 0x30u;  // 00615BF1 lea ecx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 00615BF5 push 0xD786B4C
    Push(c, c.ecx);  // 00615BFA push ecx
    W32(c.esp + 0x78u, 0x12u);  // 00615BFB mov dword ptr [esp+0x78], 0x12
    CallAt(c, R32(0x9221C4u), 0x00615C09);  // 00615C03 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00615C09 add esp, 0x14
    W32(c.ebx, c.eax);  // 00615C0C mov [ebx], eax
    CallAt(c, 0x0011E750, 0x00615C13);  // 00615C0E call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00615C13 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00615C16 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.esi);  // 00615C1A mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00615C23);  // 00615C1E call 0x0011D640
    c.eax = R32(0x921F04u);  // 00615C23 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00615C2A jz 0x00615C31
        c.esi = c.eax + 0x4u;  // 00615C2C lea esi, [eax+0x04]
        goto loc_00615C33;  // 00615C2F jmp 0x00615C33
    }
    c.esi = 0u;  // 00615C31 xor esi, esi
loc_00615C33:
    c.edx = c.esp + 0x20u;  // 00615C33 lea edx, [esp+0x20]
    Push(c, 0x80F4DCu);  // 00615C37 push 0x80F4DC
    Push(c, c.edx);  // 00615C3C push edx
    CallAt(c, 0x0011D890, 0x00615C42);  // 00615C3D call 0x0011D890
    c.eax = R32(c.eax);  // 00615C42 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00615C44 mov ecx, [esi]
    Push(c, c.eax);  // 00615C46 push eax
    Push(c, c.ecx);  // 00615C47 push ecx
    CallAt(c, R32(0x9221A4u), 0x00615C4E);  // 00615C48 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00615C4E push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 00615C53 push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 00615C58 push 0x3F000000
    Push(c, 0xC2B40000u);  // 00615C5D push 0xC2B40000
    Push(c, c.edi);  // 00615C62 push edi
    CallAt(c, R32(0x9227B0u), 0x00615C69);  // 00615C63 call [0x009227B0]
    Push(c, c.edi);  // 00615C69 push edi
    CallAt(c, R32(0x922570u), 0x00615C70);  // 00615C6A call [0x00922570]
    c.ecx = R32(c.esp + 0x7Cu);  // 00615C70 mov ecx, [esp+0x7C]
    c.esp = c.esp + 0x28u;  // 00615C74 add esp, 0x28
    c.edi = Pop(c);  // 00615C77 pop edi
    c.esi = Pop(c);  // 00615C78 pop esi
    c.ebp = Pop(c);  // 00615C79 pop ebp
    W32(c.fs_base, c.ecx);  // 00615C7A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00615C81 pop ebx
    c.esp = c.esp + 0x50u;  // 00615C82 add esp, 0x50
    return Ret(c);  // 00615C85 ret
}

// BroLvl_piano_lupo_Ev1Redshirts_WaitNotifyLoop_61B300 (0061B300): the texts ev1_redshirts_runner, ev1_redshirts_1, ev1_redshirts_2, ev1_redshirts_3, finished spawning, targetname, ev1_runner_node, ev1_redshirts_2_goal, ev1_redshirts_3_goal; calls ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, ScrWait_NotifyName, ScrHandle_GetString2B48, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x9221C4, 0x922520, 0x922928, 0x92216C, 0x922DF4, 0x9221CC, 0x92222C, 0x922710, 0x922688; a loop; an SEH frame
void BroLvl_piano_lupo_Ev1Redshirts_WaitNotifyLoop_61B300(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0061B300 push 0xFFFFFFFF
    Push(c, 0x3549ECu);  // 0061B302 push 0x3549EC
    c.eax = R32(c.fs_base);  // 0061B307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061B30D push eax
    W32(c.fs_base, c.esp);  // 0061B30E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0061B315 sub esp, 0x60
    Push(c, c.ebx);  // 0061B318 push ebx
    Push(c, c.ebp);  // 0061B319 push ebp
    Push(c, c.esi);  // 0061B31A push esi
    Push(c, c.edi);  // 0061B31B push edi
    Push(c, 0x80FB24u);  // 0061B31C push 0x80FB24
    c.ecx = c.esp + 0x18u;  // 0061B321 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061B32A);  // 0061B325 call 0x0011EB50
    c.ebx = 0u;  // 0061B32A xor ebx, ebx
    Push(c, c.ebx);  // 0061B32C push ebx
    Push(c, c.ebx);  // 0061B32D push ebx
    Push(c, c.ebx);  // 0061B32E push ebx
    c.eax = c.esp + 0x20u;  // 0061B32F lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0061B333 push 0xD786B4C
    Push(c, c.eax);  // 0061B338 push eax
    W32(c.esp + 0x8Cu, c.ebx);  // 0061B339 mov [esp+0x8C], ebx
    CallAt(c, R32(0x9221C4u), 0x0061B346);  // 0061B340 call [0x009221C4]
    c.esi = c.eax;  // 0061B346 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0061B348 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0061B34B lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 0061B34F mov [esp+0x20], esi
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0061B353 mov dword ptr [esp+0x78], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061B360);  // 0061B35B call 0x0011D640
    W32(c.esp + 0x64u, c.ebx);  // 0061B360 mov [esp+0x64], ebx
    W32(c.esp + 0x68u, c.ebx);  // 0061B364 mov [esp+0x68], ebx
    W32(c.esp + 0x6Cu, c.ebx);  // 0061B368 mov [esp+0x6C], ebx
    W32(c.esp + 0x78u, 0x1u);  // 0061B36C mov dword ptr [esp+0x78], 0x01
    W32(c.esp + 0x40u, c.ebx);  // 0061B374 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 0061B378 mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 0061B37C mov [esp+0x48], ebx
    W32(c.esp + 0x58u, c.ebx);  // 0061B380 mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.ebx);  // 0061B384 mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.ebx);  // 0061B388 mov [esp+0x60], ebx
    W32(c.esp + 0x34u, c.ebx);  // 0061B38C mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0061B390 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 0061B394 mov [esp+0x3C], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 0061B398 mov [esp+0x4C], ebx
    W32(c.esp + 0x50u, c.ebx);  // 0061B39C mov [esp+0x50], ebx
    W32(c.esp + 0x54u, c.ebx);  // 0061B3A0 mov [esp+0x54], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0061B3A4 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0061B3A8 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0061B3AC mov [esp+0x30], ebx
    Push(c, 0x80FB14u);  // 0061B3B0 push 0x80FB14
    c.ecx = c.esp + 0x18u;  // 0061B3B5 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 0061B3B9 mov byte ptr [esp+0x7C], 0x06
    CallAt(c, 0x0011EB50, 0x0061B3C3);  // 0061B3BE call 0x0011EB50
    Push(c, c.ebx);  // 0061B3C3 push ebx
    c.ecx = c.esp + 0x68u;  // 0061B3C4 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0061B3C8 push ecx
    c.eax = 0xD786B4Cu;  // 0061B3C9 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0061B3CE push eax
    c.edx = c.esp + 0x20u;  // 0061B3CF lea edx, [esp+0x20]
    Push(c, c.edx);  // 0061B3D3 push edx
    W8(c.esp + 0x88u, uint8_t(0x7u));  // 0061B3D4 mov byte ptr [esp+0x88], 0x07
    CallAt(c, 0x0011F5D0, 0x0061B3E1);  // 0061B3DC call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0061B3E1 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0061B3E4 lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 0061B3E8 mov byte ptr [esp+0x78], 0x06
    CallAt(c, 0x0011D640, 0x0061B3F2);  // 0061B3ED call 0x0011D640
    Push(c, 0x80FB04u);  // 0061B3F2 push 0x80FB04
    c.ecx = c.esp + 0x18u;  // 0061B3F7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061B400);  // 0061B3FB call 0x0011EB50
    Push(c, c.ebx);  // 0061B400 push ebx
    c.ecx = c.esp + 0x5Cu;  // 0061B401 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0061B405 push ecx
    c.eax = 0xD786B4Cu;  // 0061B406 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0061B40B push eax
    c.edx = c.esp + 0x20u;  // 0061B40C lea edx, [esp+0x20]
    Push(c, c.edx);  // 0061B410 push edx
    W8(c.esp + 0x88u, uint8_t(0x8u));  // 0061B411 mov byte ptr [esp+0x88], 0x08
    CallAt(c, 0x0011F5D0, 0x0061B41E);  // 0061B419 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0061B41E add esp, 0x10
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 0061B421 mov byte ptr [esp+0x78], 0x06
    c.ecx = c.esp + 0x14u;  // 0061B426 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0061B42F);  // 0061B42A call 0x0011D640
    Push(c, 0x80FAF4u);  // 0061B42F push 0x80FAF4
    c.ecx = c.esp + 0x18u;  // 0061B434 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061B43D);  // 0061B438 call 0x0011EB50
    Push(c, c.ebx);  // 0061B43D push ebx
    c.ecx = c.esp + 0x50u;  // 0061B43E lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0061B442 push ecx
    c.eax = 0xD786B4Cu;  // 0061B443 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0061B448 push eax
    c.edx = c.esp + 0x20u;  // 0061B449 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0061B44D push edx
    W8(c.esp + 0x88u, uint8_t(0x9u));  // 0061B44E mov byte ptr [esp+0x88], 0x09
    CallAt(c, 0x0011F5D0, 0x0061B45B);  // 0061B456 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0061B45B add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0061B45E lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 0061B462 mov byte ptr [esp+0x78], 0x06
    CallAt(c, 0x0011D640, 0x0061B46C);  // 0061B467 call 0x0011D640
    Push(c, c.ebx);  // 0061B46C push ebx
    Push(c, c.esi);  // 0061B46D push esi
    CallAt(c, R32(0x922520u), 0x0061B474);  // 0061B46E call [0x00922520]
    c.ecx = c.eax;  // 0061B474 mov ecx, eax
    c.esp = c.esp + 0x8u;  // 0061B476 add esp, 0x08
    Push(c, 0x7F6000u);  // 0061B479 push 0x7F6000
    Push(c, c.ecx);  // 0061B47E push ecx
    c.eax = c.esp;  // 0061B47F mov eax, esp
    W32(c.esp + 0x1Cu, c.ecx);  // 0061B481 mov [esp+0x1C], ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0061B485 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0061B489 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0061B490);  // 0061B48B call 0x0011E750
    c.eax = R32(0x922EC0u);  // 0061B490 mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 0061B495 movss xmm0, dword ptr [0x00922EAC]
    Push(c, 0x1Cu);  // 0061B49D push 0x1C
    c.esi = c.eax;  // 0061B49F mov esi, eax
    c.edi = c.eax;  // 0061B4A1 mov edi, eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0061B4A3 movss [esp+0x28], xmm0
    c.ebp = c.eax;  // 0061B4A9 mov ebp, eax
    CallAt(c, R32(0x922928u), 0x0061B4B1);  // 0061B4AB call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0061B4B1 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0061B4B6 jz 0x0061B4DE
        c.ecx = R32(c.esp + 0x14u);  // 0061B4B8 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x1Cu);  // 0061B4BC mov edx, [esp+0x1C]
        W32(c.eax, 0x7F49F8u);  // 0061B4C0 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0061B4C6 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.ecx);  // 0061B4CD mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ebp);  // 0061B4D0 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 0061B4D3 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.edi);  // 0061B4D6 mov [eax+0x14], edi
        W32(c.eax + 0x18u, c.esi);  // 0061B4D9 mov [eax+0x18], esi
        goto loc_0061B4E0;  // 0061B4DC jmp 0x0061B4E0
    }
    c.eax = 0u;  // 0061B4DE xor eax, eax
loc_0061B4E0:
    c.esi = R32(c.esp + 0x14u);  // 0061B4E0 mov esi, [esp+0x14]
    Push(c, c.ebx);  // 0061B4E4 push ebx
    Push(c, c.eax);  // 0061B4E5 push eax
    Push(c, c.esi);  // 0061B4E6 push esi
    Push(c, c.ebx);  // 0061B4E7 push ebx
    Push(c, c.ebx);  // 0061B4E8 push ebx
    Push(c, c.ebx);  // 0061B4E9 push ebx
    CallAt(c, R32(0x92216Cu), 0x0061B4F0);  // 0061B4EA call [0x0092216C]
    Push(c, 0x40800000u);  // 0061B4F0 push 0x40800000
    Push(c, c.esi);  // 0061B4F5 push esi
    CallAt(c, R32(0x922DF4u), 0x0061B4FC);  // 0061B4F6 call [0x00922DF4]
    c.esp = c.esp + 0x20u;  // 0061B4FC add esp, 0x20
    Push(c, 0x82DDA8u);  // 0061B4FF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0061B504 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0061B50D);  // 0061B508 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0061B50D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0061B511 push eax
    c.ecx = c.esp + 0x24u;  // 0061B512 lea ecx, [esp+0x24]
    W8(c.esp + 0x7Cu, uint8_t(0xAu));  // 0061B516 mov byte ptr [esp+0x7C], 0x0A
    CallAt(c, 0x00119E50, 0x0061B520);  // 0061B51B call 0x00119E50
    Push(c, c.ebx);  // 0061B520 push ebx
    Push(c, c.ebx);  // 0061B521 push ebx
    c.ecx = c.esp + 0x20u;  // 0061B522 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0061B526 push ecx
    Push(c, c.eax);  // 0061B527 push eax
    W8(c.esp + 0x88u, uint8_t(0xBu));  // 0061B528 mov byte ptr [esp+0x88], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0061B536);  // 0061B530 call [0x009221CC]
    c.edi = c.eax;  // 0061B536 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0061B538 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0061B53E lea ecx, [esp+0x1C]
    if (c.edi == 0xFFFFFFFFu) c.edi = c.ebx;  // 0061B542 cmovz edi, ebx (flags of 0061B53B cmp edi, 0xFFFFFFFF)
    W8(c.esp + 0x78u, uint8_t(0xAu));  // 0061B545 mov byte ptr [esp+0x78], 0x0A
    CallAt(c, 0x0011D640, 0x0061B54F);  // 0061B54A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0061B54F lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 0061B553 mov byte ptr [esp+0x78], 0x06
    CallAt(c, 0x0011D640, 0x0061B55D);  // 0061B558 call 0x0011D640
    Push(c, 0x10u);  // 0061B55D push 0x10
    CallAt(c, R32(0x922928u), 0x0061B565);  // 0061B55F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061B565 add esp, 0x04
    if (c.eax != c.ebx) {  // 0061B56A jz 0x0061B581
        W32(c.eax, 0x7F4AACu);  // 0061B56C mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x60AF90u);  // 0061B572 mov dword ptr [eax+0x04], 0x60AF90
        W32(c.eax + 0x8u, c.esi);  // 0061B579 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0061B57C mov [eax+0x0C], edi
        goto loc_0061B583;  // 0061B57F jmp 0x0061B583
    }
    c.eax = 0u;  // 0061B581 xor eax, eax
loc_0061B583:
    Push(c, c.ebx);  // 0061B583 push ebx
    Push(c, c.eax);  // 0061B584 push eax
    Push(c, c.esi);  // 0061B585 push esi
    Push(c, c.ebx);  // 0061B586 push ebx
    Push(c, c.ebx);  // 0061B587 push ebx
    Push(c, c.ebx);  // 0061B588 push ebx
    CallAt(c, R32(0x92216Cu), 0x0061B58F);  // 0061B589 call [0x0092216C]
    Push(c, 0xCu);  // 0061B58F push 0x0C
    CallAt(c, R32(0x922928u), 0x0061B597);  // 0061B591 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0061B597 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0061B59C jz 0x0061B5B0
        W32(c.eax, 0x7F5BA0u);  // 0061B59E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60AE10u);  // 0061B5A4 mov dword ptr [eax+0x04], 0x60AE10
        W32(c.eax + 0x8u, c.esi);  // 0061B5AB mov [eax+0x08], esi
        goto loc_0061B5B2;  // 0061B5AE jmp 0x0061B5B2
    }
    c.eax = 0u;  // 0061B5B0 xor eax, eax
loc_0061B5B2:
    Push(c, c.ebx);  // 0061B5B2 push ebx
    Push(c, c.eax);  // 0061B5B3 push eax
    Push(c, c.esi);  // 0061B5B4 push esi
    Push(c, c.ebx);  // 0061B5B5 push ebx
    Push(c, c.ebx);  // 0061B5B6 push ebx
    Push(c, c.ebx);  // 0061B5B7 push ebx
    CallAt(c, R32(0x92216Cu), 0x0061B5BE);  // 0061B5B8 call [0x0092216C]
    c.edx = R32(c.esp + 0x84u);  // 0061B5BE mov edx, [esp+0x84]
    c.eax = 0u;  // 0061B5C5 xor eax, eax
    c.esp = c.esp + 0x18u;  // 0061B5C7 add esp, 0x18
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0061B5CC setnle al
    if (c.eax == c.ebx) goto loc_0061B7D3;  // 0061B5D1 jz 0x0061B7D3
    c.ebx = 0u;  // 0061B5D7 xor ebx, ebx
    c.esi = 0x1u;  // 0061B5D9 mov esi, 0x01
    c.edi = c.edi;  // 0061B5DE mov edi, edi
loc_0061B5E0:
    Push(c, 0x2u);  // 0061B5E0 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0061B5E8);  // 0061B5E2 call [0x0092222C]
    W32(c.esp + 0x24u, c.eax);  // 0061B5E8 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x70u);  // 0061B5EC mov eax, [esp+0x70]
    c.edi = c.esi - 0x1u;  // 0061B5F0 lea edi, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 0061B5F3 add esp, 0x04
    if (c.edi < c.eax) {  // 0061B5F8 jnb 0x0061B603
        c.edx = R32(c.esp + 0x64u);  // 0061B5FA mov edx, [esp+0x64]
        c.eax = c.ebx + c.edx * 1;  // 0061B5FE lea eax, [ebx+edx*1]
        goto loc_0061B618;  // 0061B601 jmp 0x0061B618
    }
    c.eax = c.esi + 0x3u;  // 0061B603 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061B606 push eax
    Push(c, c.esi);  // 0061B607 push esi
    c.ecx = c.esp + 0x6Cu;  // 0061B608 lea ecx, [esp+0x6C]
    CallAt(c, 0x00015A90, 0x0061B611);  // 0061B60C call 0x00015A90
    c.ecx = R32(c.esp + 0x64u);  // 0061B611 mov ecx, [esp+0x64]
    c.eax = c.ebx + c.ecx * 1;  // 0061B615 lea eax, [ebx+ecx*1]
loc_0061B618:
    c.eax = R32(c.eax);  // 0061B618 mov eax, [eax]
    Push(c, 0x0u);  // 0061B61A push 0x00
    Push(c, c.eax);  // 0061B61C push eax
    CallAt(c, R32(0x922520u), 0x0061B623);  // 0061B61D call [0x00922520]
    c.ebp = c.eax;  // 0061B623 mov ebp, eax
    c.eax = R32(c.esp + 0x50u);  // 0061B625 mov eax, [esp+0x50]
    c.esp = c.esp + 0x8u;  // 0061B629 add esp, 0x08
    if (c.edi < c.eax) {  // 0061B62E jnb 0x0061B639
        c.edx = R32(c.esp + 0x40u);  // 0061B630 mov edx, [esp+0x40]
        c.edi = c.ebx + c.edx * 1;  // 0061B634 lea edi, [ebx+edx*1]
        goto loc_0061B64E;  // 0061B637 jmp 0x0061B64E
    }
    c.eax = c.esi + 0x3u;  // 0061B639 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061B63C push eax
    Push(c, c.esi);  // 0061B63D push esi
    c.ecx = c.esp + 0x48u;  // 0061B63E lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0061B647);  // 0061B642 call 0x00015A90
    c.ecx = R32(c.esp + 0x40u);  // 0061B647 mov ecx, [esp+0x40]
    c.edi = c.ebx + c.ecx * 1;  // 0061B64B lea edi, [ebx+ecx*1]
loc_0061B64E:
    c.ecx = R32(c.esp + 0x48u);  // 0061B64E mov ecx, [esp+0x48]
    c.eax = c.esi - 0x1u;  // 0061B652 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.edi, c.ebp);  // 0061B657 mov [edi], ebp
    if (ua >= ub) {  // 0061B659 jb 0x0061B670
        c.edx = c.esi + 0x3u;  // 0061B65B lea edx, [esi+0x03]
        Push(c, c.edx);  // 0061B65E push edx
        Push(c, c.esi);  // 0061B65F push esi
        c.ecx = c.esp + 0x48u;  // 0061B660 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0061B669);  // 0061B664 call 0x00015A90
        c.eax = R32(c.esp + 0x40u);  // 0061B669 mov eax, [esp+0x40]
        c.edi = c.ebx + c.eax * 1;  // 0061B66D lea edi, [ebx+eax*1]
    }
    Push(c, 0x7F6000u);  // 0061B670 push 0x7F6000
    Push(c, c.ecx);  // 0061B675 push ecx
    c.ecx = R32(c.edi);  // 0061B676 mov ecx, [edi]
    c.eax = c.esp;  // 0061B678 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0061B67A mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0061B67E mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0061B685);  // 0061B680 call 0x0011E750
    c.eax = R32(c.esp + 0x28u);  // 0061B685 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0061B689 add esp, 0x08
    if (c.eax == 0) {  // 0061B68E jnz 0x0061B6CB
        c.ecx = R32(c.esp + 0x48u);  // 0061B690 mov ecx, [esp+0x48]
        c.eax = c.esi - 0x1u;  // 0061B694 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 0061B699 jb 0x0061B6B0
            c.edx = c.esi + 0x3u;  // 0061B69B lea edx, [esi+0x03]
            Push(c, c.edx);  // 0061B69E push edx
            Push(c, c.esi);  // 0061B69F push esi
            c.ecx = c.esp + 0x48u;  // 0061B6A0 lea ecx, [esp+0x48]
            CallAt(c, 0x00015A90, 0x0061B6A9);  // 0061B6A4 call 0x00015A90
            c.eax = R32(c.esp + 0x40u);  // 0061B6A9 mov eax, [esp+0x40]
            c.edi = c.ebx + c.eax * 1;  // 0061B6AD lea edi, [ebx+eax*1]
        }
        c.eax = R32(c.edi);  // 0061B6B0 mov eax, [edi]
        Push(c, 0xC1165808u);  // 0061B6B2 push 0xC1165808
        Push(c, 0xC1165808u);  // 0061B6B7 push 0xC1165808
        Push(c, 0xC1165808u);  // 0061B6BC push 0xC1165808
        Push(c, c.eax);  // 0061B6C1 push eax
        CallAt(c, R32(0x922710u), 0x0061B6C8);  // 0061B6C2 call [0x00922710]
        c.esp = c.esp + 0x10u;  // 0061B6C8 add esp, 0x10
    }
    c.eax = R32(0x922EC0u);  // 0061B6CB mov eax, [0x00922EC0]
    c.ecx = R32(c.esp + 0x48u);  // 0061B6D0 mov ecx, [esp+0x48]
    LoadSS(c, 0, R32(0x922EACu));  // 0061B6D4 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x24u, c.eax);  // 0061B6DC mov [esp+0x24], eax
    W32(c.esp + 0x18u, c.eax);  // 0061B6E0 mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.eax);  // 0061B6E4 mov [esp+0x20], eax
    c.eax = c.esi - 0x1u;  // 0061B6E8 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0061B6ED movss [esp+0x1C], xmm0
    if (ua >= ub) {  // 0061B6F3 jb 0x0061B70A
        c.ecx = c.esi + 0x3u;  // 0061B6F5 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0061B6F8 push ecx
        Push(c, c.esi);  // 0061B6F9 push esi
        c.ecx = c.esp + 0x48u;  // 0061B6FA lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0061B703);  // 0061B6FE call 0x00015A90
        c.edx = R32(c.esp + 0x40u);  // 0061B703 mov edx, [esp+0x40]
        c.edi = c.ebx + c.edx * 1;  // 0061B707 lea edi, [ebx+edx*1]
    }
    c.ebp = R32(c.edi);  // 0061B70A mov ebp, [edi]
    Push(c, 0x1Cu);  // 0061B70C push 0x1C
    CallAt(c, R32(0x922928u), 0x0061B714);  // 0061B70E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061B714 add esp, 0x04
    if (c.eax != 0) {  // 0061B719 jz 0x0061B749
        c.ecx = R32(c.esp + 0x20u);  // 0061B71B mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x1Cu);  // 0061B71F mov edx, [esp+0x1C]
        W32(c.eax, 0x7F49F8u);  // 0061B723 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0061B729 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.ebp);  // 0061B730 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 0061B733 mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x18u);  // 0061B736 mov ecx, [esp+0x18]
        W32(c.eax + 0x10u, c.edx);  // 0061B73A mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0061B73D mov edx, [esp+0x24]
        W32(c.eax + 0x14u, c.ecx);  // 0061B741 mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.edx);  // 0061B744 mov [eax+0x18], edx
        goto loc_0061B74B;  // 0061B747 jmp 0x0061B74B
    }
    c.eax = 0u;  // 0061B749 xor eax, eax
loc_0061B74B:
    Push(c, 0x0u);  // 0061B74B push 0x00
    Push(c, c.eax);  // 0061B74D push eax
    Push(c, c.ebp);  // 0061B74E push ebp
    Push(c, 0x0u);  // 0061B74F push 0x00
    Push(c, 0x0u);  // 0061B751 push 0x00
    Push(c, 0x0u);  // 0061B753 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061B75B);  // 0061B755 call [0x0092216C]
    c.ecx = R32(c.esp + 0x60u);  // 0061B75B mov ecx, [esp+0x60]
    c.eax = c.esi - 0x1u;  // 0061B75F lea eax, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 0061B762 add esp, 0x18
    if (c.eax >= c.ecx) {  // 0061B767 jb 0x0061B77E
        c.eax = c.esi + 0x3u;  // 0061B769 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0061B76C push eax
        Push(c, c.esi);  // 0061B76D push esi
        c.ecx = c.esp + 0x48u;  // 0061B76E lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0061B777);  // 0061B772 call 0x00015A90
        c.ecx = R32(c.esp + 0x40u);  // 0061B777 mov ecx, [esp+0x40]
        c.edi = c.ebx + c.ecx * 1;  // 0061B77B lea edi, [ebx+ecx*1]
    }
    c.edi = R32(c.edi);  // 0061B77E mov edi, [edi]
    Push(c, 0xCu);  // 0061B780 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061B788);  // 0061B782 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061B788 add esp, 0x04
    if (c.eax != 0) {  // 0061B78D jz 0x0061B7A1
        W32(c.eax, 0x7F5BA0u);  // 0061B78F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60AE10u);  // 0061B795 mov dword ptr [eax+0x04], 0x60AE10
        W32(c.eax + 0x8u, c.edi);  // 0061B79C mov [eax+0x08], edi
        goto loc_0061B7A3;  // 0061B79F jmp 0x0061B7A3
    }
    c.eax = 0u;  // 0061B7A1 xor eax, eax
loc_0061B7A3:
    Push(c, 0x0u);  // 0061B7A3 push 0x00
    Push(c, c.eax);  // 0061B7A5 push eax
    Push(c, c.edi);  // 0061B7A6 push edi
    Push(c, 0x0u);  // 0061B7A7 push 0x00
    Push(c, 0x0u);  // 0061B7A9 push 0x00
    Push(c, 0x0u);  // 0061B7AB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061B7B3);  // 0061B7AD call [0x0092216C]
    c.edi = R32(c.esp + 0x84u);  // 0061B7B3 mov edi, [esp+0x84]
    c.esp = c.esp + 0x18u;  // 0061B7BA add esp, 0x18
    c.esi = c.esi + 1u;  // 0061B7BD inc esi
    c.eax = 0u;  // 0061B7BE xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0061B7C0 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 0061B7C3 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 0061B7C8 setl al
    if (c.eax != 0) goto loc_0061B5E0;  // 0061B7CD jnz 0x0061B5E0
loc_0061B7D3:
    c.edx = R32(c.esp + 0x60u);  // 0061B7D3 mov edx, [esp+0x60]
    c.eax = 0u;  // 0061B7D7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0061B7DB setnle al
    if (c.eax == 0) goto loc_0061B983;  // 0061B7E0 jz 0x0061B983
    c.ebp = 0u;  // 0061B7E6 xor ebp, ebp
    c.esi = 0x1u;  // 0061B7E8 mov esi, 0x01
    c.ecx = c.ecx;  // 0061B7ED lea ecx, [ecx]
loc_0061B7F0:
    Push(c, 0x2u);  // 0061B7F0 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0061B7F8);  // 0061B7F2 call [0x0092222C]
    W32(c.esp + 0x28u, c.eax);  // 0061B7F8 mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x64u);  // 0061B7FC mov eax, [esp+0x64]
    c.edi = c.esi - 0x1u;  // 0061B800 lea edi, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 0061B803 add esp, 0x04
    if (c.edi < c.eax) {  // 0061B808 jnb 0x0061B812
        c.eax = R32(c.esp + 0x58u);  // 0061B80A mov eax, [esp+0x58]
        c.eax = c.eax + c.ebp;  // 0061B80E add eax, ebp
        goto loc_0061B827;  // 0061B810 jmp 0x0061B827
    }
    c.ecx = c.esi + 0x3u;  // 0061B812 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0061B815 push ecx
    Push(c, c.esi);  // 0061B816 push esi
    c.ecx = c.esp + 0x60u;  // 0061B817 lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x0061B820);  // 0061B81B call 0x00015A90
    c.edx = R32(c.esp + 0x58u);  // 0061B820 mov edx, [esp+0x58]
    c.eax = c.edx + c.ebp * 1;  // 0061B824 lea eax, [edx+ebp*1]
loc_0061B827:
    c.eax = R32(c.eax);  // 0061B827 mov eax, [eax]
    Push(c, 0x0u);  // 0061B829 push 0x00
    Push(c, c.eax);  // 0061B82B push eax
    CallAt(c, R32(0x922520u), 0x0061B832);  // 0061B82C call [0x00922520]
    c.ebx = c.eax;  // 0061B832 mov ebx, eax
    c.eax = R32(c.esp + 0x44u);  // 0061B834 mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 0061B838 add esp, 0x08
    if (c.edi < c.eax) {  // 0061B83D jnb 0x0061B848
        c.eax = R32(c.esp + 0x34u);  // 0061B83F mov eax, [esp+0x34]
        c.edi = c.eax + c.ebp * 1;  // 0061B843 lea edi, [eax+ebp*1]
        goto loc_0061B85D;  // 0061B846 jmp 0x0061B85D
    }
    c.ecx = c.esi + 0x3u;  // 0061B848 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0061B84B push ecx
    Push(c, c.esi);  // 0061B84C push esi
    c.ecx = c.esp + 0x3Cu;  // 0061B84D lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0061B856);  // 0061B851 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 0061B856 mov edx, [esp+0x34]
    c.edi = c.edx + c.ebp * 1;  // 0061B85A lea edi, [edx+ebp*1]
loc_0061B85D:
    c.ecx = R32(c.esp + 0x3Cu);  // 0061B85D mov ecx, [esp+0x3C]
    c.eax = c.edi;  // 0061B861 mov eax, edi
    W32(c.eax, c.ebx);  // 0061B863 mov [eax], ebx
    c.eax = c.esi - 0x1u;  // 0061B865 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0061B86A jb 0x0061B881
        c.eax = c.esi + 0x3u;  // 0061B86C lea eax, [esi+0x03]
        Push(c, c.eax);  // 0061B86F push eax
        Push(c, c.esi);  // 0061B870 push esi
        c.ecx = c.esp + 0x3Cu;  // 0061B871 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0061B87A);  // 0061B875 call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0061B87A mov ecx, [esp+0x34]
        c.edi = c.ecx + c.ebp * 1;  // 0061B87E lea edi, [ecx+ebp*1]
    }
    c.edx = R32(c.edi);  // 0061B881 mov edx, [edi]
    Push(c, 0x7F6000u);  // 0061B883 push 0x7F6000
    Push(c, c.ecx);  // 0061B888 push ecx
    c.eax = c.esp;  // 0061B889 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0061B88B mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0061B88F mov [eax], edx
    CallAt(c, 0x0011E750, 0x0061B896);  // 0061B891 call 0x0011E750
    c.eax = R32(c.esp + 0x2Cu);  // 0061B896 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0061B89A add esp, 0x08
    if (c.eax == 0) {  // 0061B89F jnz 0x0061B8DC
        c.ecx = R32(c.esp + 0x3Cu);  // 0061B8A1 mov ecx, [esp+0x3C]
        c.eax = c.esi - 0x1u;  // 0061B8A5 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 0061B8AA jb 0x0061B8C1
            c.eax = c.esi + 0x3u;  // 0061B8AC lea eax, [esi+0x03]
            Push(c, c.eax);  // 0061B8AF push eax
            Push(c, c.esi);  // 0061B8B0 push esi
            c.ecx = c.esp + 0x3Cu;  // 0061B8B1 lea ecx, [esp+0x3C]
            CallAt(c, 0x00015A90, 0x0061B8BA);  // 0061B8B5 call 0x00015A90
            c.ecx = R32(c.esp + 0x34u);  // 0061B8BA mov ecx, [esp+0x34]
            c.edi = c.ecx + c.ebp * 1;  // 0061B8BE lea edi, [ecx+ebp*1]
        }
        c.eax = R32(c.edi);  // 0061B8C1 mov eax, [edi]
        Push(c, 0xC1165808u);  // 0061B8C3 push 0xC1165808
        Push(c, 0xC1165808u);  // 0061B8C8 push 0xC1165808
        Push(c, 0xC1165808u);  // 0061B8CD push 0xC1165808
        Push(c, c.eax);  // 0061B8D2 push eax
        CallAt(c, R32(0x922710u), 0x0061B8D9);  // 0061B8D3 call [0x00922710]
        c.esp = c.esp + 0x10u;  // 0061B8D9 add esp, 0x10
    }
    c.eax = R32(0x922EC0u);  // 0061B8DC mov eax, [0x00922EC0]
    c.ecx = R32(c.esp + 0x3Cu);  // 0061B8E1 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EACu));  // 0061B8E5 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = c.eax;  // 0061B8ED mov ebx, eax
    W32(c.esp + 0x1Cu, c.eax);  // 0061B8EF mov [esp+0x1C], eax
    W32(c.esp + 0x24u, c.eax);  // 0061B8F3 mov [esp+0x24], eax
    c.eax = c.esi - 0x1u;  // 0061B8F7 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0061B8FC movss [esp+0x20], xmm0
    if (ua >= ub) {  // 0061B902 jb 0x0061B919
        c.edx = c.esi + 0x3u;  // 0061B904 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0061B907 push edx
        Push(c, c.esi);  // 0061B908 push esi
        c.ecx = c.esp + 0x3Cu;  // 0061B909 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0061B912);  // 0061B90D call 0x00015A90
        c.eax = R32(c.esp + 0x34u);  // 0061B912 mov eax, [esp+0x34]
        c.edi = c.eax + c.ebp * 1;  // 0061B916 lea edi, [eax+ebp*1]
    }
    c.edi = R32(c.edi);  // 0061B919 mov edi, [edi]
    Push(c, 0x1Cu);  // 0061B91B push 0x1C
    CallAt(c, R32(0x922928u), 0x0061B923);  // 0061B91D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061B923 add esp, 0x04
    if (c.eax != 0) {  // 0061B928 jz 0x0061B954
        c.ecx = R32(c.esp + 0x24u);  // 0061B92A mov ecx, [esp+0x24]
        c.edx = R32(c.esp + 0x20u);  // 0061B92E mov edx, [esp+0x20]
        W32(c.eax, 0x7F49F8u);  // 0061B932 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0061B938 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 0061B93F mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0061B942 mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 0061B945 mov ecx, [esp+0x1C]
        W32(c.eax + 0x10u, c.edx);  // 0061B949 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 0061B94C mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.ebx);  // 0061B94F mov [eax+0x18], ebx
        goto loc_0061B956;  // 0061B952 jmp 0x0061B956
    }
    c.eax = 0u;  // 0061B954 xor eax, eax
loc_0061B956:
    Push(c, 0x0u);  // 0061B956 push 0x00
    Push(c, c.eax);  // 0061B958 push eax
    Push(c, c.edi);  // 0061B959 push edi
    Push(c, 0x0u);  // 0061B95A push 0x00
    Push(c, 0x0u);  // 0061B95C push 0x00
    Push(c, 0x0u);  // 0061B95E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061B966);  // 0061B960 call [0x0092216C]
    c.edi = R32(c.esp + 0x78u);  // 0061B966 mov edi, [esp+0x78]
    c.esp = c.esp + 0x18u;  // 0061B96A add esp, 0x18
    c.esi = c.esi + 1u;  // 0061B96D inc esi
    c.eax = 0u;  // 0061B96E xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0061B970 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0061B973 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 0061B978 setl al
    if (c.eax != 0) goto loc_0061B7F0;  // 0061B97D jnz 0x0061B7F0
loc_0061B983:
    c.edx = R32(c.esp + 0x54u);  // 0061B983 mov edx, [esp+0x54]
    c.eax = 0u;  // 0061B987 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0061B98B setnle al
    if (c.eax == 0) goto loc_0061BB33;  // 0061B990 jz 0x0061BB33
    c.ebp = 0u;  // 0061B996 xor ebp, ebp
    c.esi = 0x1u;  // 0061B998 mov esi, 0x01
    c.ecx = c.ecx;  // 0061B99D lea ecx, [ecx]
loc_0061B9A0:
    Push(c, 0x2u);  // 0061B9A0 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0061B9A8);  // 0061B9A2 call [0x0092222C]
    W32(c.esp + 0x28u, c.eax);  // 0061B9A8 mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x58u);  // 0061B9AC mov eax, [esp+0x58]
    c.edi = c.esi - 0x1u;  // 0061B9B0 lea edi, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 0061B9B3 add esp, 0x04
    if (c.edi < c.eax) {  // 0061B9B8 jnb 0x0061B9C2
        c.eax = R32(c.esp + 0x4Cu);  // 0061B9BA mov eax, [esp+0x4C]
        c.eax = c.eax + c.ebp;  // 0061B9BE add eax, ebp
        goto loc_0061B9D7;  // 0061B9C0 jmp 0x0061B9D7
    }
    c.ecx = c.esi + 0x3u;  // 0061B9C2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0061B9C5 push ecx
    Push(c, c.esi);  // 0061B9C6 push esi
    c.ecx = c.esp + 0x54u;  // 0061B9C7 lea ecx, [esp+0x54]
    CallAt(c, 0x00015A90, 0x0061B9D0);  // 0061B9CB call 0x00015A90
    c.edx = R32(c.esp + 0x4Cu);  // 0061B9D0 mov edx, [esp+0x4C]
    c.eax = c.edx + c.ebp * 1;  // 0061B9D4 lea eax, [edx+ebp*1]
loc_0061B9D7:
    c.eax = R32(c.eax);  // 0061B9D7 mov eax, [eax]
    Push(c, 0x0u);  // 0061B9D9 push 0x00
    Push(c, c.eax);  // 0061B9DB push eax
    CallAt(c, R32(0x922520u), 0x0061B9E2);  // 0061B9DC call [0x00922520]
    c.ebx = c.eax;  // 0061B9E2 mov ebx, eax
    c.eax = R32(c.esp + 0x38u);  // 0061B9E4 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 0061B9E8 add esp, 0x08
    if (c.edi < c.eax) {  // 0061B9ED jnb 0x0061B9F8
        c.eax = R32(c.esp + 0x28u);  // 0061B9EF mov eax, [esp+0x28]
        c.edi = c.eax + c.ebp * 1;  // 0061B9F3 lea edi, [eax+ebp*1]
        goto loc_0061BA0D;  // 0061B9F6 jmp 0x0061BA0D
    }
    c.ecx = c.esi + 0x3u;  // 0061B9F8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0061B9FB push ecx
    Push(c, c.esi);  // 0061B9FC push esi
    c.ecx = c.esp + 0x30u;  // 0061B9FD lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0061BA06);  // 0061BA01 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0061BA06 mov edx, [esp+0x28]
    c.edi = c.edx + c.ebp * 1;  // 0061BA0A lea edi, [edx+ebp*1]
loc_0061BA0D:
    c.ecx = R32(c.esp + 0x30u);  // 0061BA0D mov ecx, [esp+0x30]
    c.eax = c.edi;  // 0061BA11 mov eax, edi
    W32(c.eax, c.ebx);  // 0061BA13 mov [eax], ebx
    c.eax = c.esi - 0x1u;  // 0061BA15 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0061BA1A jb 0x0061BA31
        c.eax = c.esi + 0x3u;  // 0061BA1C lea eax, [esi+0x03]
        Push(c, c.eax);  // 0061BA1F push eax
        Push(c, c.esi);  // 0061BA20 push esi
        c.ecx = c.esp + 0x30u;  // 0061BA21 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0061BA2A);  // 0061BA25 call 0x00015A90
        c.ecx = R32(c.esp + 0x28u);  // 0061BA2A mov ecx, [esp+0x28]
        c.edi = c.ecx + c.ebp * 1;  // 0061BA2E lea edi, [ecx+ebp*1]
    }
    c.edx = R32(c.edi);  // 0061BA31 mov edx, [edi]
    Push(c, 0x7F6000u);  // 0061BA33 push 0x7F6000
    Push(c, c.ecx);  // 0061BA38 push ecx
    c.eax = c.esp;  // 0061BA39 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0061BA3B mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0061BA3F mov [eax], edx
    CallAt(c, 0x0011E750, 0x0061BA46);  // 0061BA41 call 0x0011E750
    c.eax = R32(c.esp + 0x2Cu);  // 0061BA46 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0061BA4A add esp, 0x08
    if (c.eax == 0) {  // 0061BA4F jnz 0x0061BA8C
        c.ecx = R32(c.esp + 0x30u);  // 0061BA51 mov ecx, [esp+0x30]
        c.eax = c.esi - 0x1u;  // 0061BA55 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 0061BA5A jb 0x0061BA71
            c.eax = c.esi + 0x3u;  // 0061BA5C lea eax, [esi+0x03]
            Push(c, c.eax);  // 0061BA5F push eax
            Push(c, c.esi);  // 0061BA60 push esi
            c.ecx = c.esp + 0x30u;  // 0061BA61 lea ecx, [esp+0x30]
            CallAt(c, 0x00015A90, 0x0061BA6A);  // 0061BA65 call 0x00015A90
            c.ecx = R32(c.esp + 0x28u);  // 0061BA6A mov ecx, [esp+0x28]
            c.edi = c.ecx + c.ebp * 1;  // 0061BA6E lea edi, [ecx+ebp*1]
        }
        c.eax = R32(c.edi);  // 0061BA71 mov eax, [edi]
        Push(c, 0xC1165808u);  // 0061BA73 push 0xC1165808
        Push(c, 0xC1165808u);  // 0061BA78 push 0xC1165808
        Push(c, 0xC1165808u);  // 0061BA7D push 0xC1165808
        Push(c, c.eax);  // 0061BA82 push eax
        CallAt(c, R32(0x922710u), 0x0061BA89);  // 0061BA83 call [0x00922710]
        c.esp = c.esp + 0x10u;  // 0061BA89 add esp, 0x10
    }
    c.eax = R32(0x922EC0u);  // 0061BA8C mov eax, [0x00922EC0]
    c.ecx = R32(c.esp + 0x30u);  // 0061BA91 mov ecx, [esp+0x30]
    LoadSS(c, 0, R32(0x922EACu));  // 0061BA95 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = c.eax;  // 0061BA9D mov ebx, eax
    W32(c.esp + 0x1Cu, c.eax);  // 0061BA9F mov [esp+0x1C], eax
    W32(c.esp + 0x24u, c.eax);  // 0061BAA3 mov [esp+0x24], eax
    c.eax = c.esi - 0x1u;  // 0061BAA7 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0061BAAC movss [esp+0x20], xmm0
    if (ua >= ub) {  // 0061BAB2 jb 0x0061BAC9
        c.edx = c.esi + 0x3u;  // 0061BAB4 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0061BAB7 push edx
        Push(c, c.esi);  // 0061BAB8 push esi
        c.ecx = c.esp + 0x30u;  // 0061BAB9 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0061BAC2);  // 0061BABD call 0x00015A90
        c.eax = R32(c.esp + 0x28u);  // 0061BAC2 mov eax, [esp+0x28]
        c.edi = c.eax + c.ebp * 1;  // 0061BAC6 lea edi, [eax+ebp*1]
    }
    c.edi = R32(c.edi);  // 0061BAC9 mov edi, [edi]
    Push(c, 0x1Cu);  // 0061BACB push 0x1C
    CallAt(c, R32(0x922928u), 0x0061BAD3);  // 0061BACD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061BAD3 add esp, 0x04
    if (c.eax != 0) {  // 0061BAD8 jz 0x0061BB04
        c.ecx = R32(c.esp + 0x24u);  // 0061BADA mov ecx, [esp+0x24]
        c.edx = R32(c.esp + 0x20u);  // 0061BADE mov edx, [esp+0x20]
        W32(c.eax, 0x7F49F8u);  // 0061BAE2 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0061BAE8 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 0061BAEF mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0061BAF2 mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 0061BAF5 mov ecx, [esp+0x1C]
        W32(c.eax + 0x10u, c.edx);  // 0061BAF9 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 0061BAFC mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.ebx);  // 0061BAFF mov [eax+0x18], ebx
        goto loc_0061BB06;  // 0061BB02 jmp 0x0061BB06
    }
    c.eax = 0u;  // 0061BB04 xor eax, eax
loc_0061BB06:
    Push(c, 0x0u);  // 0061BB06 push 0x00
    Push(c, c.eax);  // 0061BB08 push eax
    Push(c, c.edi);  // 0061BB09 push edi
    Push(c, 0x0u);  // 0061BB0A push 0x00
    Push(c, 0x0u);  // 0061BB0C push 0x00
    Push(c, 0x0u);  // 0061BB0E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061BB16);  // 0061BB10 call [0x0092216C]
    c.edi = R32(c.esp + 0x6Cu);  // 0061BB16 mov edi, [esp+0x6C]
    c.esp = c.esp + 0x18u;  // 0061BB1A add esp, 0x18
    c.esi = c.esi + 1u;  // 0061BB1D inc esi
    c.eax = 0u;  // 0061BB1E xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0061BB20 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0061BB23 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 0061BB28 setl al
    if (c.eax != 0) goto loc_0061B9A0;  // 0061BB2D jnz 0x0061B9A0
loc_0061BB33:
    Push(c, 0x41A80000u);  // 0061BB33 push 0x41A80000
    CallAt(c, 0x0011E4F0, 0x0061BB3D);  // 0061BB38 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0061BB3D add esp, 0x04
    Push(c, 0x82DDA8u);  // 0061BB40 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0061BB45 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0061BB4E);  // 0061BB49 call 0x0011EB50
    Push(c, 0x80FAE4u);  // 0061BB4E push 0x80FAE4
    c.ecx = c.esp + 0x1Cu;  // 0061BB53 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0xCu));  // 0061BB57 mov byte ptr [esp+0x7C], 0x0C
    CallAt(c, 0x0011EB50, 0x0061BB61);  // 0061BB5C call 0x0011EB50
    c.ebp = 0u;  // 0061BB61 xor ebp, ebp
    Push(c, c.ebp);  // 0061BB63 push ebp
    Push(c, c.ebp);  // 0061BB64 push ebp
    c.eax = c.esp + 0x24u;  // 0061BB65 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0061BB69 push eax
    c.ecx = c.esp + 0x24u;  // 0061BB6A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0061BB6E push ecx
    W8(c.esp + 0x88u, uint8_t(0xDu));  // 0061BB6F mov byte ptr [esp+0x88], 0x0D
    CallAt(c, R32(0x9221CCu), 0x0061BB7D);  // 0061BB77 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061BB7D add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0061BB83 mov [esp+0x10], eax
    if (ua == ub) {  // 0061BB87 jnz 0x0061BB8D
        W32(c.esp + 0x10u, c.ebp);  // 0061BB89 mov [esp+0x10], ebp
    }
    c.ecx = c.esp + 0x18u;  // 0061BB8D lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0xCu));  // 0061BB91 mov byte ptr [esp+0x78], 0x0C
    CallAt(c, 0x0011D640, 0x0061BB9B);  // 0061BB96 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0061BB9B lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 0061BB9F mov byte ptr [esp+0x78], 0x06
    CallAt(c, 0x0011D640, 0x0061BBA9);  // 0061BBA4 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 0061BBA9 mov eax, [esp+0x14]
    c.edx = c.esp + 0x10u;  // 0061BBAD lea edx, [esp+0x10]
    Push(c, c.edx);  // 0061BBB1 push edx
    Push(c, c.eax);  // 0061BBB2 push eax
    CallAt(c, R32(0x922688u), 0x0061BBB9);  // 0061BBB3 call [0x00922688]
    Push(c, 0x41A00000u);  // 0061BBB9 push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x0061BBC3);  // 0061BBBE call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0061BBC3 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0061BBC6 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0061BBCB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0061BBD4);  // 0061BBCF call 0x0011EB50
    SetLow8(c.ebx, 0xEu);  // 0061BBD4 mov bl, 0x0E
    Push(c, 0x80FACCu);  // 0061BBD6 push 0x80FACC
    c.ecx = c.esp + 0x20u;  // 0061BBDB lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 0061BBDF mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011EB50, 0x0061BBE8);  // 0061BBE3 call 0x0011EB50
    Push(c, c.ebp);  // 0061BBE8 push ebp
    Push(c, c.ebp);  // 0061BBE9 push ebp
    c.ecx = c.esp + 0x20u;  // 0061BBEA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0061BBEE push ecx
    c.edx = c.esp + 0x28u;  // 0061BBEF lea edx, [esp+0x28]
    Push(c, c.edx);  // 0061BBF3 push edx
    W8(c.esp + 0x88u, uint8_t(0xFu));  // 0061BBF4 mov byte ptr [esp+0x88], 0x0F
    CallAt(c, R32(0x9221CCu), 0x0061BC02);  // 0061BBFC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061BC02 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebp;  // 0061BC08 cmovz eax, ebp (flags of 0061BC05 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x1Cu;  // 0061BC0B lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0061BC0F mov [esp+0x10], eax
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0061BC13 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0061BC1C);  // 0061BC17 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0061BC1C lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 0061BC20 mov byte ptr [esp+0x78], 0x06
    CallAt(c, 0x0011D640, 0x0061BC2A);  // 0061BC25 call 0x0011D640
    c.edx = R32(c.esp + 0x3Cu);  // 0061BC2A mov edx, [esp+0x3C]
    c.eax = 0u;  // 0061BC2E xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 0061BC32 setnle al
    if (c.eax == c.ebp) goto loc_0061BCED;  // 0061BC37 jz 0x0061BCED
    c.esi = 0x1u;  // 0061BC3D mov esi, 0x01
loc_0061BC42:
    c.eax = R32(c.esp + 0x3Cu);  // 0061BC42 mov eax, [esp+0x3C]
    c.ebx = c.esi - 0x1u;  // 0061BC46 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0061BC4B jnb 0x0061BC56
        c.eax = R32(c.esp + 0x34u);  // 0061BC4D mov eax, [esp+0x34]
        c.edi = c.eax + c.ebp * 1;  // 0061BC51 lea edi, [eax+ebp*1]
        goto loc_0061BC6B;  // 0061BC54 jmp 0x0061BC6B
    }
    c.ecx = c.esi + 0x3u;  // 0061BC56 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0061BC59 push ecx
    Push(c, c.esi);  // 0061BC5A push esi
    c.ecx = c.esp + 0x3Cu;  // 0061BC5B lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0061BC64);  // 0061BC5F call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 0061BC64 mov edx, [esp+0x34]
    c.edi = c.edx + c.ebp * 1;  // 0061BC68 lea edi, [edx+ebp*1]
loc_0061BC6B:
    c.ecx = c.esp + 0x10u;  // 0061BC6B lea ecx, [esp+0x10]
    c.eax = c.edi;  // 0061BC6F mov eax, edi
    c.eax = R32(c.eax);  // 0061BC71 mov eax, [eax]
    Push(c, c.ecx);  // 0061BC73 push ecx
    Push(c, c.eax);  // 0061BC74 push eax
    CallAt(c, R32(0x922688u), 0x0061BC7B);  // 0061BC75 call [0x00922688]
    c.eax = R32(c.esp + 0x44u);  // 0061BC7B mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 0061BC7F add esp, 0x08
    if (c.ebx >= c.eax) {  // 0061BC84 jb 0x0061BC9B
        c.edx = c.esi + 0x3u;  // 0061BC86 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0061BC89 push edx
        Push(c, c.esi);  // 0061BC8A push esi
        c.ecx = c.esp + 0x3Cu;  // 0061BC8B lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0061BC94);  // 0061BC8F call 0x00015A90
        c.eax = R32(c.esp + 0x34u);  // 0061BC94 mov eax, [esp+0x34]
        c.edi = c.eax + c.ebp * 1;  // 0061BC98 lea edi, [eax+ebp*1]
    }
    c.edi = R32(c.edi);  // 0061BC9B mov edi, [edi]
    Push(c, 0xCu);  // 0061BC9D push 0x0C
    CallAt(c, R32(0x922928u), 0x0061BCA5);  // 0061BC9F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061BCA5 add esp, 0x04
    if (c.eax != 0) {  // 0061BCAA jz 0x0061BCBE
        W32(c.eax, 0x7F5BA0u);  // 0061BCAC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60AF70u);  // 0061BCB2 mov dword ptr [eax+0x04], 0x60AF70
        W32(c.eax + 0x8u, c.edi);  // 0061BCB9 mov [eax+0x08], edi
        goto loc_0061BCC0;  // 0061BCBC jmp 0x0061BCC0
    }
    c.eax = 0u;  // 0061BCBE xor eax, eax
loc_0061BCC0:
    Push(c, 0x0u);  // 0061BCC0 push 0x00
    Push(c, c.eax);  // 0061BCC2 push eax
    Push(c, c.edi);  // 0061BCC3 push edi
    Push(c, 0x0u);  // 0061BCC4 push 0x00
    Push(c, 0x0u);  // 0061BCC6 push 0x00
    Push(c, 0x0u);  // 0061BCC8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061BCD0);  // 0061BCCA call [0x0092216C]
    c.edx = R32(c.esp + 0x54u);  // 0061BCD0 mov edx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 0061BCD4 add esp, 0x18
    c.esi = c.esi + 1u;  // 0061BCD7 inc esi
    c.eax = 0u;  // 0061BCD8 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0061BCDA add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 0061BCDD lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 0061BCE2 setl al
    if (c.eax != 0) goto loc_0061BC42;  // 0061BCE7 jnz 0x0061BC42
loc_0061BCED:
    Push(c, 0x3F800000u);  // 0061BCED push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0061BCF7);  // 0061BCF2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0061BCF7 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0061BCFA push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0061BCFF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0061BD08);  // 0061BD03 call 0x0011EB50
    Push(c, 0x80FAB4u);  // 0061BD08 push 0x80FAB4
    c.ecx = c.esp + 0x20u;  // 0061BD0D lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t(0x10u));  // 0061BD11 mov byte ptr [esp+0x7C], 0x10
    CallAt(c, 0x0011EB50, 0x0061BD1B);  // 0061BD16 call 0x0011EB50
    Push(c, 0x0u);  // 0061BD1B push 0x00
    Push(c, 0x0u);  // 0061BD1D push 0x00
    c.edx = c.esp + 0x20u;  // 0061BD1F lea edx, [esp+0x20]
    Push(c, c.edx);  // 0061BD23 push edx
    c.eax = c.esp + 0x28u;  // 0061BD24 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0061BD28 push eax
    W8(c.esp + 0x88u, uint8_t(0x11u));  // 0061BD29 mov byte ptr [esp+0x88], 0x11
    CallAt(c, R32(0x9221CCu), 0x0061BD37);  // 0061BD31 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061BD37 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0061BD3D jnz 0x0061BD41
        c.eax = 0u;  // 0061BD3F xor eax, eax
    }
    c.ecx = c.esp + 0x1Cu;  // 0061BD41 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0061BD45 mov [esp+0x10], eax
    W8(c.esp + 0x78u, uint8_t(0x10u));  // 0061BD49 mov byte ptr [esp+0x78], 0x10
    CallAt(c, 0x0011D640, 0x0061BD53);  // 0061BD4E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0061BD53 lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 0061BD57 mov byte ptr [esp+0x78], 0x06
    CallAt(c, 0x0011D640, 0x0061BD61);  // 0061BD5C call 0x0011D640
    c.edx = R32(c.esp + 0x30u);  // 0061BD61 mov edx, [esp+0x30]
    c.eax = 0u;  // 0061BD65 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0061BD69 setnle al
    if (c.eax == 0) goto loc_0061BE2B;  // 0061BD6E jz 0x0061BE2B
    c.ebp = 0u;  // 0061BD74 xor ebp, ebp
    c.esi = 0x1u;  // 0061BD76 mov esi, 0x01
    goto loc_0061BD80;  // 0061BD7B jmp 0x0061BD80
loc_0061BD80:
    c.eax = R32(c.esp + 0x30u);  // 0061BD80 mov eax, [esp+0x30]
    c.ebx = c.esi - 0x1u;  // 0061BD84 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0061BD89 jnb 0x0061BD94
        c.ecx = R32(c.esp + 0x28u);  // 0061BD8B mov ecx, [esp+0x28]
        c.edi = c.ecx + c.ebp * 1;  // 0061BD8F lea edi, [ecx+ebp*1]
        goto loc_0061BDA9;  // 0061BD92 jmp 0x0061BDA9
    }
    c.edx = c.esi + 0x3u;  // 0061BD94 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0061BD97 push edx
    Push(c, c.esi);  // 0061BD98 push esi
    c.ecx = c.esp + 0x30u;  // 0061BD99 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0061BDA2);  // 0061BD9D call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0061BDA2 mov eax, [esp+0x28]
    c.edi = c.eax + c.ebp * 1;  // 0061BDA6 lea edi, [eax+ebp*1]
loc_0061BDA9:
    c.ecx = c.esp + 0x10u;  // 0061BDA9 lea ecx, [esp+0x10]
    c.eax = c.edi;  // 0061BDAD mov eax, edi
    c.eax = R32(c.eax);  // 0061BDAF mov eax, [eax]
    Push(c, c.ecx);  // 0061BDB1 push ecx
    Push(c, c.eax);  // 0061BDB2 push eax
    CallAt(c, R32(0x922688u), 0x0061BDB9);  // 0061BDB3 call [0x00922688]
    c.eax = R32(c.esp + 0x38u);  // 0061BDB9 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 0061BDBD add esp, 0x08
    if (c.ebx >= c.eax) {  // 0061BDC2 jb 0x0061BDD9
        c.edx = c.esi + 0x3u;  // 0061BDC4 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0061BDC7 push edx
        Push(c, c.esi);  // 0061BDC8 push esi
        c.ecx = c.esp + 0x30u;  // 0061BDC9 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0061BDD2);  // 0061BDCD call 0x00015A90
        c.eax = R32(c.esp + 0x28u);  // 0061BDD2 mov eax, [esp+0x28]
        c.edi = c.eax + c.ebp * 1;  // 0061BDD6 lea edi, [eax+ebp*1]
    }
    c.edi = R32(c.edi);  // 0061BDD9 mov edi, [edi]
    Push(c, 0xCu);  // 0061BDDB push 0x0C
    CallAt(c, R32(0x922928u), 0x0061BDE3);  // 0061BDDD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061BDE3 add esp, 0x04
    if (c.eax != 0) {  // 0061BDE8 jz 0x0061BDFC
        W32(c.eax, 0x7F5BA0u);  // 0061BDEA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60AF70u);  // 0061BDF0 mov dword ptr [eax+0x04], 0x60AF70
        W32(c.eax + 0x8u, c.edi);  // 0061BDF7 mov [eax+0x08], edi
        goto loc_0061BDFE;  // 0061BDFA jmp 0x0061BDFE
    }
    c.eax = 0u;  // 0061BDFC xor eax, eax
loc_0061BDFE:
    Push(c, 0x0u);  // 0061BDFE push 0x00
    Push(c, c.eax);  // 0061BE00 push eax
    Push(c, c.edi);  // 0061BE01 push edi
    Push(c, 0x0u);  // 0061BE02 push 0x00
    Push(c, 0x0u);  // 0061BE04 push 0x00
    Push(c, 0x0u);  // 0061BE06 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061BE0E);  // 0061BE08 call [0x0092216C]
    c.edx = R32(c.esp + 0x48u);  // 0061BE0E mov edx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 0061BE12 add esp, 0x18
    c.esi = c.esi + 1u;  // 0061BE15 inc esi
    c.eax = 0u;  // 0061BE16 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0061BE18 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 0061BE1B lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 0061BE20 setl al
    if (c.eax != 0) goto loc_0061BD80;  // 0061BE25 jnz 0x0061BD80
loc_0061BE2B:
    c.eax = R32(c.esp + 0x28u);  // 0061BE2B mov eax, [esp+0x28]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 0061BE31 mov byte ptr [esp+0x78], 0x05
    if (ua != 0) {  // 0061BE36 jz 0x0061BE41
        Push(c, c.eax);  // 0061BE38 push eax
        CallAt(c, 0x002F5E10, 0x0061BE3E);  // 0061BE39 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BE3E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x4Cu);  // 0061BE41 mov eax, [esp+0x4C]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 0061BE47 mov byte ptr [esp+0x78], 0x04
    if (ua != 0) {  // 0061BE4C jz 0x0061BE57
        Push(c, c.eax);  // 0061BE4E push eax
        CallAt(c, 0x002F5E10, 0x0061BE54);  // 0061BE4F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BE54 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 0061BE57 mov eax, [esp+0x34]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0061BE5D mov byte ptr [esp+0x78], 0x03
    if (ua != 0) {  // 0061BE62 jz 0x0061BE6D
        Push(c, c.eax);  // 0061BE64 push eax
        CallAt(c, 0x002F5E10, 0x0061BE6A);  // 0061BE65 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BE6A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x58u);  // 0061BE6D mov eax, [esp+0x58]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 0061BE73 mov byte ptr [esp+0x78], 0x02
    if (ua != 0) {  // 0061BE78 jz 0x0061BE83
        Push(c, c.eax);  // 0061BE7A push eax
        CallAt(c, 0x002F5E10, 0x0061BE80);  // 0061BE7B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BE80 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x40u);  // 0061BE83 mov eax, [esp+0x40]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0061BE89 mov byte ptr [esp+0x78], 0x01
    if (ua != 0) {  // 0061BE8E jz 0x0061BE99
        Push(c, c.eax);  // 0061BE90 push eax
        CallAt(c, 0x002F5E10, 0x0061BE96);  // 0061BE91 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BE96 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x64u);  // 0061BE99 mov eax, [esp+0x64]
    ua = c.eax;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0061BE9F mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != 0) {  // 0061BEA7 jz 0x0061BEB2
        Push(c, c.eax);  // 0061BEA9 push eax
        CallAt(c, 0x002F5E10, 0x0061BEAF);  // 0061BEAA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BEAF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 0061BEB2 mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 0061BEB6 pop edi
    c.esi = Pop(c);  // 0061BEB7 pop esi
    c.ebp = Pop(c);  // 0061BEB8 pop ebp
    W32(c.fs_base, c.ecx);  // 0061BEB9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061BEC0 pop ebx
    c.esp = c.esp + 0x6Cu;  // 0061BEC1 add esp, 0x6C
    return Ret(c);  // 0061BEC4 ret
}

// BroLvl_piano_lupo_Ev8BunkerTouchTriggers_WaitLoop_622F80 (00622F80): the texts death, ev8_bunker1_touch_trig, ev8_bunker2_touch_trig, ev8_bunker3_touch_trig, ev8_bunker1, ev8_bunker2, ev8_bunker3; calls Scr_EndOnString, Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, DynArray_Resize; the script interface's 0x9221C4, 0x92222C, 0x922530, 0x922234, 0x9228CC, 0x9228D4, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_Ev8BunkerTouchTriggers_WaitLoop_622F80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00622F80 push 0xFFFFFFFF
    Push(c, 0x3550DAu);  // 00622F82 push 0x3550DA
    c.eax = R32(c.fs_base);  // 00622F87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00622F8D push eax
    W32(c.fs_base, c.esp);  // 00622F8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x94u;  // 00622F95 sub esp, 0x94
    Push(c, c.ebx);  // 00622F9B push ebx
    c.ebx = R32(c.esp + 0xA8u);  // 00622F9C mov ebx, [esp+0xA8]
    Push(c, c.ebp);  // 00622FA3 push ebp
    Push(c, c.esi);  // 00622FA4 push esi
    Push(c, c.edi);  // 00622FA5 push edi
    Push(c, 0x831F60u);  // 00622FA6 push 0x831F60
    Push(c, c.ecx);  // 00622FAB push ecx
    c.eax = c.esp;  // 00622FAC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00622FAE mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 00622FB2 mov [eax], ebx
    CallAt(c, 0x0011D930, 0x00622FB9);  // 00622FB4 call 0x0011D930
    Push(c, 0x41700000u);  // 00622FB9 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x00622FC3);  // 00622FBE call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00622FC3 add esp, 0x0C
    Push(c, 0x810734u);  // 00622FC6 push 0x810734
    c.ecx = c.esp + 0x14u;  // 00622FCB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00622FD4);  // 00622FCF call 0x0011EB50
    c.ebp = 0u;  // 00622FD4 xor ebp, ebp
    Push(c, c.ebp);  // 00622FD6 push ebp
    Push(c, c.ebp);  // 00622FD7 push ebp
    Push(c, c.ebp);  // 00622FD8 push ebp
    c.eax = c.esp + 0x1Cu;  // 00622FD9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00622FDD push 0xD786B4C
    Push(c, c.eax);  // 00622FE2 push eax
    W32(c.esp + 0xC0u, c.ebp);  // 00622FE3 mov [esp+0xC0], ebp
    CallAt(c, R32(0x9221C4u), 0x00622FF0);  // 00622FEA call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00622FF0 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00622FF3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00622FF6 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00622FFA mov [esp+0x18], eax
    W32(c.esp + 0xACu, c.esi);  // 00622FFE mov [esp+0xAC], esi
    CallAt(c, 0x0011D640, 0x0062300A);  // 00623005 call 0x0011D640
    Push(c, 0x8106BCu);  // 0062300A push 0x8106BC
    c.ecx = c.esp + 0x14u;  // 0062300F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00623018);  // 00623013 call 0x0011EB50
    Push(c, c.ebp);  // 00623018 push ebp
    Push(c, c.ebp);  // 00623019 push ebp
    Push(c, c.ebp);  // 0062301A push ebp
    c.ecx = c.esp + 0x1Cu;  // 0062301B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0062301F push 0xD786B4C
    Push(c, c.ecx);  // 00623024 push ecx
    W32(c.esp + 0xC0u, 0x1u);  // 00623025 mov dword ptr [esp+0xC0], 0x01
    CallAt(c, R32(0x9221C4u), 0x00623036);  // 00623030 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00623036 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00623039 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 0062303D mov [esp+0x1C], eax
    W32(c.esp + 0xACu, c.esi);  // 00623041 mov [esp+0xAC], esi
    CallAt(c, 0x0011D640, 0x0062304D);  // 00623048 call 0x0011D640
    Push(c, 0x810644u);  // 0062304D push 0x810644
    c.ecx = c.esp + 0x14u;  // 00623052 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062305B);  // 00623056 call 0x0011EB50
    Push(c, c.ebp);  // 0062305B push ebp
    Push(c, c.ebp);  // 0062305C push ebp
    Push(c, c.ebp);  // 0062305D push ebp
    c.edx = c.esp + 0x1Cu;  // 0062305E lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00623062 push 0xD786B4C
    Push(c, c.edx);  // 00623067 push edx
    W32(c.esp + 0xC0u, 0x2u);  // 00623068 mov dword ptr [esp+0xC0], 0x02
    CallAt(c, R32(0x9221C4u), 0x00623079);  // 00623073 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00623079 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0062307C lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 00623080 mov [esp+0x14], eax
    W32(c.esp + 0xACu, c.esi);  // 00623084 mov [esp+0xAC], esi
    CallAt(c, 0x0011D640, 0x00623090);  // 0062308B call 0x0011D640
    Push(c, 0x80E63Cu);  // 00623090 push 0x80E63C
    c.ecx = c.esp + 0x14u;  // 00623095 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062309E);  // 00623099 call 0x0011EB50
    Push(c, c.ebp);  // 0062309E push ebp
    Push(c, c.ebp);  // 0062309F push ebp
    Push(c, c.ebp);  // 006230A0 push ebp
    c.eax = c.esp + 0x1Cu;  // 006230A1 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006230A5 push 0xD786B4C
    Push(c, c.eax);  // 006230AA push eax
    W32(c.esp + 0xC0u, 0x3u);  // 006230AB mov dword ptr [esp+0xC0], 0x03
    CallAt(c, R32(0x9221C4u), 0x006230BC);  // 006230B6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006230BC add esp, 0x14
    W32(c.esp + 0xACu, c.esi);  // 006230BF mov [esp+0xAC], esi
    c.ecx = c.esp + 0x10u;  // 006230C6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x006230CF);  // 006230CA call 0x0011D640
    Push(c, 0x80E60Cu);  // 006230CF push 0x80E60C
    c.ecx = c.esp + 0x14u;  // 006230D4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006230DD);  // 006230D8 call 0x0011EB50
    Push(c, c.ebp);  // 006230DD push ebp
    Push(c, c.ebp);  // 006230DE push ebp
    Push(c, c.ebp);  // 006230DF push ebp
    c.ecx = c.esp + 0x1Cu;  // 006230E0 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006230E4 push 0xD786B4C
    Push(c, c.ecx);  // 006230E9 push ecx
    W32(c.esp + 0xC0u, 0x4u);  // 006230EA mov dword ptr [esp+0xC0], 0x04
    CallAt(c, R32(0x9221C4u), 0x006230FB);  // 006230F5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006230FB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006230FE lea ecx, [esp+0x10]
    W32(c.esp + 0xACu, c.esi);  // 00623102 mov [esp+0xAC], esi
    CallAt(c, 0x0011D640, 0x0062310E);  // 00623109 call 0x0011D640
    Push(c, 0x80E600u);  // 0062310E push 0x80E600
    c.ecx = c.esp + 0x14u;  // 00623113 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062311C);  // 00623117 call 0x0011EB50
    Push(c, c.ebp);  // 0062311C push ebp
    Push(c, c.ebp);  // 0062311D push ebp
    Push(c, c.ebp);  // 0062311E push ebp
    c.edx = c.esp + 0x1Cu;  // 0062311F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00623123 push 0xD786B4C
    Push(c, c.edx);  // 00623128 push edx
    W32(c.esp + 0xC0u, 0x5u);  // 00623129 mov dword ptr [esp+0xC0], 0x05
    CallAt(c, R32(0x9221C4u), 0x0062313A);  // 00623134 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062313A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0062313D lea ecx, [esp+0x10]
    W32(c.esp + 0xACu, c.esi);  // 00623141 mov [esp+0xAC], esi
    CallAt(c, 0x0011D640, 0x0062314D);  // 00623148 call 0x0011D640
    c.ecx = c.ecx;  // 0062314D lea ecx, [ecx]
loc_00623150:
    Push(c, 0x64u);  // 00623150 push 0x64
    CallAt(c, R32(0x92222Cu), 0x00623158);  // 00623152 call [0x0092222C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00623158 mov ecx, [esp+0x1C]
    c.edi = c.eax;  // 0062315C mov edi, eax
    c.eax = R32(0x921F04u);  // 0062315E mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x7F8u);  // 00623163 mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 00623169 push ecx
    Push(c, c.eax);  // 0062316A push eax
    CallAt(c, R32(0x922530u), 0x00623171);  // 0062316B call [0x00922530]
    c.esp = c.esp + 0xCu;  // 00623171 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_00623302;  // 00623176 jz 0x00623302
    c.edx = R32(0x921F04u);  // 0062317C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x9B8u);  // 00623182 mov eax, [edx+0x9B8]
    Push(c, c.eax);  // 00623188 push eax
    CallAt(c, 0x0011DB20, 0x0062318E);  // 00623189 call 0x0011DB20
    c.esi = c.eax;  // 0062318E mov esi, eax
    c.esp = c.esp + 0x4u;  // 00623190 add esp, 0x04
    if (c.esi == 0) {  // 00623195 jnz 0x0062319C
        c.esi = 0x922E94u;  // 00623197 mov esi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062319C push 0x9D222D1
    c.ecx = c.esi;  // 006231A1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006231A8);  // 006231A3 call 0x0011DB70
    if (c.eax == 0) {  // 006231AA jnz 0x006231BE
        c.eax = R32(0x922EC0u);  // 006231AC mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006231B1 push eax
        Push(c, 0x9D222D1u);  // 006231B2 push 0x9D222D1
        c.ecx = c.esi;  // 006231B7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006231BE);  // 006231B9 call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) >= int32_t(0x3u)) goto loc_00623302;  // 006231C1 jnl 0x00623302
    c.ebp = 0u;  // 006231C7 xor ebp, ebp
    if (int32_t(c.edi) <= int32_t(0x14u)) goto loc_00623294;  // 006231CC jle 0x00623294
    Push(c, 0x20u);  // 006231D2 push 0x20
    CallAt(c, R32(0x92222Cu), 0x006231DA);  // 006231D4 call [0x0092222C]
    Push(c, 0x20u);  // 006231DA push 0x20
    c.esi = c.eax;  // 006231DC mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x006231E4);  // 006231DE call [0x0092222C]
    Push(c, 0x64u);  // 006231E4 push 0x64
    Push(c, 0x32u);  // 006231E6 push 0x32
    c.edi = c.eax;  // 006231E8 mov edi, eax
    CallAt(c, R32(0x922234u), 0x006231F0);  // 006231EA call [0x00922234]
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 006231F0 cvtsi2ss xmm1, edi
    W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 006231F4 movss [esp+0x84], xmm1
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 006231FD cvtsi2ss xmm1, esi
    c.esi = R32(0x921F04u);  // 00623201 mov esi, [0x00921F04]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00623207 cvtsi2ss xmm0, eax
    c.esi = c.esi + 0x8A4u;  // 0062320B add esi, 0x8A4
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 00623211 movss [esp+0x88], xmm1
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0062321A movss [esp+0x8C], xmm0
    c.eax = R32(c.esi + 0x8u);  // 00623223 mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 00623226 add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 0062322B jnbe 0x00623238
        Push(c, 0x4u);  // 0062322D push 0x04
        Push(c, 0x1u);  // 0062322F push 0x01
        c.ecx = c.esi;  // 00623231 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00623238);  // 00623233 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00623238 mov esi, [esi]
    c.ecx = R32(c.esi);  // 0062323A mov ecx, [esi]
    c.eax = c.esp + 0x74u;  // 0062323C lea eax, [esp+0x74]
    Push(c, c.eax);  // 00623240 push eax
    Push(c, c.ecx);  // 00623241 push ecx
loc_00623242:
    Push(c, c.ebx);  // 00623242 push ebx
    CallAt(c, R32(0x9228CCu), 0x00623249);  // 00623243 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 00623249 add esp, 0x0C
loc_0062324C:
    Push(c, 0x2u);  // 0062324C push 0x02
    Push(c, 0x1u);  // 0062324E push 0x01
    CallAt(c, R32(0x922234u), 0x00623256);  // 00623250 call [0x00922234]
    c.esp = c.esp + 0x4u;  // 00623256 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00623259 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0062325D movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00623267);  // 00623262 call 0x0011E4F0
    Push(c, c.ebx);  // 00623267 push ebx
    CallAt(c, R32(0x9228D4u), 0x0062326E);  // 00623268 call [0x009228D4]
    c.esp = c.esp + 0x8u;  // 0062326E add esp, 0x08
loc_00623271:
    Push(c, 0xAu);  // 00623271 push 0x0A
    Push(c, 0x8u);  // 00623273 push 0x08
    CallAt(c, R32(0x922234u), 0x0062327B);  // 00623275 call [0x00922234]
    c.esp = c.esp + 0x4u;  // 0062327B add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0062327E cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00623282 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0062328C);  // 00623287 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062328C add esp, 0x04
    goto loc_00623150;  // 0062328F jmp 0x00623150
loc_00623294:
    c.xmm[0] = X86Xmm{};  // 00623294 xorps xmm0, xmm0
    c.edx = R32(0x921F04u);  // 00623297 mov edx, [0x00921F04]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0062329D movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 006232A6 movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 006232AF movss [esp+0x94], xmm0
    c.eax = R32(c.edx + 0x8ACu);  // 006232B8 mov eax, [edx+0x8AC]
    Push(c, c.eax);  // 006232BE push eax
    CallAt(c, R32(0x92222Cu), 0x006232C5);  // 006232BF call [0x0092222C]
    c.edi = R32(0x921F04u);  // 006232C5 mov edi, [0x00921F04]
    c.edi = c.edi + 0x8A4u;  // 006232CB add edi, 0x8A4
    c.esi = c.eax;  // 006232D1 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 006232D3 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 006232D6 add esp, 0x04
    if (c.esi >= c.eax) {  // 006232DB jb 0x006232EC
        c.ecx = c.esi + 0x4u;  // 006232DD lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006232E0 push ecx
        c.edx = c.esi + 0x1u;  // 006232E1 lea edx, [esi+0x01]
        Push(c, c.edx);  // 006232E4 push edx
        c.ecx = c.edi;  // 006232E5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006232EC);  // 006232E7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006232EC mov eax, [edi]
    c.edx = R32(c.eax + c.esi * 4);  // 006232EE mov edx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 006232F1 lea eax, [eax+esi*4]
    c.ecx = c.esp + 0x8Cu;  // 006232F4 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 006232FB push ecx
    Push(c, c.edx);  // 006232FC push edx
    goto loc_00623242;  // 006232FD jmp 0x00623242
loc_00623302:
    c.eax = R32(0x921F04u);  // 00623302 mov eax, [0x00921F04]
    c.ecx = R32(c.esp + 0x18u);  // 00623307 mov ecx, [esp+0x18]
    c.eax = R32(c.eax + 0x7F8u);  // 0062330B mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 00623311 push ecx
    Push(c, c.eax);  // 00623312 push eax
    CallAt(c, R32(0x922530u), 0x00623319);  // 00623313 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00623319 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006233C8;  // 0062331E jz 0x006233C8
    c.edx = R32(0x921F04u);  // 00623324 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x9B8u);  // 0062332A mov eax, [edx+0x9B8]
    Push(c, c.eax);  // 00623330 push eax
    CallAt(c, 0x0011DB20, 0x00623336);  // 00623331 call 0x0011DB20
    c.esi = c.eax;  // 00623336 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00623338 add esp, 0x04
    if (c.esi == 0) {  // 0062333D jnz 0x00623344
        c.esi = 0x922E94u;  // 0062333F mov esi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 00623344 push 0x9D222D1
    c.ecx = c.esi;  // 00623349 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00623350);  // 0062334B call 0x0011DB70
    if (c.eax == 0) {  // 00623352 jnz 0x00623366
        c.eax = R32(0x922EC0u);  // 00623354 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00623359 push eax
        Push(c, 0x9D222D1u);  // 0062335A push 0x9D222D1
        c.ecx = c.esi;  // 0062335F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00623366);  // 00623361 call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) < int32_t(0x3u)) goto loc_006233C8;  // 00623369 jl 0x006233C8
    Push(c, 0x20u);  // 0062336B push 0x20
    CallAt(c, R32(0x92222Cu), 0x00623373);  // 0062336D call [0x0092222C]
    Push(c, 0x20u);  // 00623373 push 0x20
    c.esi = c.eax;  // 00623375 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x0062337D);  // 00623377 call [0x0092222C]
    Push(c, 0x64u);  // 0062337D push 0x64
    Push(c, 0x32u);  // 0062337F push 0x32
    c.edi = c.eax;  // 00623381 mov edi, eax
    CallAt(c, R32(0x922234u), 0x00623389);  // 00623383 call [0x00922234]
    c.ecx = R32(0x921F04u);  // 00623389 mov ecx, [0x00921F04]
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 0062338F cvtsi2ss xmm1, edi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00623393 cvtsi2ss xmm0, eax
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00623397 movss [esp+0x54], xmm1
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 0062339D cvtsi2ss xmm1, esi
    c.eax = c.esp + 0x54u;  // 006233A1 lea eax, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 006233A5 movss [esp+0x58], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006233AB movss [esp+0x5C], xmm0
    c.edx = R32(c.ecx + 0x7F8u);  // 006233B1 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 006233B7 push eax
    Push(c, c.edx);  // 006233B8 push edx
    Push(c, c.ebx);  // 006233B9 push ebx
    CallAt(c, R32(0x9228CCu), 0x006233C0);  // 006233BA call [0x009228CC]
    c.esp = c.esp + 0x1Cu;  // 006233C0 add esp, 0x1C
    goto loc_006237FF;  // 006233C3 jmp 0x006237FF
loc_006233C8:
    c.eax = R32(0x921F04u);  // 006233C8 mov eax, [0x00921F04]
    c.ecx = R32(c.esp + 0x1Cu);  // 006233CD mov ecx, [esp+0x1C]
    c.eax = R32(c.eax + 0x7F8u);  // 006233D1 mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 006233D7 push ecx
    Push(c, c.eax);  // 006233D8 push eax
    CallAt(c, R32(0x922530u), 0x006233DF);  // 006233D9 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 006233DF add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006234F0;  // 006233E4 jz 0x006234F0
    c.edx = R32(0x921F04u);  // 006233EA mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x868u);  // 006233F0 mov eax, [edx+0x868]
    Push(c, c.eax);  // 006233F6 push eax
    CallAt(c, 0x0011DB20, 0x006233FC);  // 006233F7 call 0x0011DB20
    c.esi = c.eax;  // 006233FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006233FE add esp, 0x04
    if (c.esi == 0) {  // 00623403 jnz 0x0062340A
        c.esi = 0x922E94u;  // 00623405 mov esi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062340A push 0x9D222D1
    c.ecx = c.esi;  // 0062340F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00623416);  // 00623411 call 0x0011DB70
    if (c.eax == 0) {  // 00623418 jnz 0x0062342C
        c.eax = R32(0x922EC0u);  // 0062341A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062341F push eax
        Push(c, 0x9D222D1u);  // 00623420 push 0x9D222D1
        c.ecx = c.esi;  // 00623425 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0062342C);  // 00623427 call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) >= int32_t(0x3u)) goto loc_006234F0;  // 0062342F jnl 0x006234F0
    ua = c.edi; ub = 0x14u;
    c.xmm[0] = X86Xmm{};  // 00623438 xorps xmm0, xmm0
    if (int32_t(ua) > int32_t(ub)) {  // 0062343B jle 0x00623489
        c.esi = R32(0x921F04u);  // 0062343D mov esi, [0x00921F04]
        c.esi = c.esi + 0x8A4u;  // 00623443 add esi, 0x8A4
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00623449 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0062344F movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00623455 movss [esp+0x28], xmm0
        if (R32(c.esi + 0x8u) <= 0x1u) {  // 0062345F jnbe 0x0062346C
            Push(c, 0x5u);  // 00623461 push 0x05
            Push(c, 0x2u);  // 00623463 push 0x02
            c.ecx = c.esi;  // 00623465 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0062346C);  // 00623467 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0062346C mov eax, [esi]
        c.edx = R32(c.eax + 0x4u);  // 0062346E mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00623471 add eax, 0x04
        c.ecx = c.esp + 0x20u;  // 00623474 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00623478 push ecx
        Push(c, c.edx);  // 00623479 push edx
        Push(c, c.ebx);  // 0062347A push ebx
        CallAt(c, R32(0x9228CCu), 0x00623481);  // 0062347B call [0x009228CC]
        c.esp = c.esp + 0xCu;  // 00623481 add esp, 0x0C
        goto loc_006237FF;  // 00623484 jmp 0x006237FF
    }
    c.eax = R32(0x921F04u);  // 00623489 mov eax, [0x00921F04]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0062348E movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00623494 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0062349A movss [esp+0x64], xmm0
    c.eax = R32(c.eax + 0x8ACu);  // 006234A0 mov eax, [eax+0x8AC]
    Push(c, c.eax);  // 006234A6 push eax
    CallAt(c, R32(0x92222Cu), 0x006234AD);  // 006234A7 call [0x0092222C]
    c.edi = R32(0x921F04u);  // 006234AD mov edi, [0x00921F04]
    c.edi = c.edi + 0x8A4u;  // 006234B3 add edi, 0x8A4
    c.esi = c.eax;  // 006234B9 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 006234BB mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 006234BE add esp, 0x04
    if (c.esi >= c.eax) {  // 006234C3 jb 0x006234D4
        c.edx = c.esi + 0x4u;  // 006234C5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 006234C8 push edx
        c.eax = c.esi + 0x1u;  // 006234C9 lea eax, [esi+0x01]
        Push(c, c.eax);  // 006234CC push eax
        c.ecx = c.edi;  // 006234CD mov ecx, edi
        CallAt(c, 0x00015A90, 0x006234D4);  // 006234CF call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 006234D4 mov ecx, [edi]
    c.eax = c.ecx + c.esi * 4;  // 006234D6 lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 006234D9 mov eax, [eax]
    c.edx = c.esp + 0x5Cu;  // 006234DB lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006234DF push edx
    Push(c, c.eax);  // 006234E0 push eax
    Push(c, c.ebx);  // 006234E1 push ebx
    CallAt(c, R32(0x9228CCu), 0x006234E8);  // 006234E2 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 006234E8 add esp, 0x0C
    goto loc_006237FF;  // 006234EB jmp 0x006237FF
loc_006234F0:
    c.ecx = R32(0x921F04u);  // 006234F0 mov ecx, [0x00921F04]
    c.edx = R32(c.esp + 0x1Cu);  // 006234F6 mov edx, [esp+0x1C]
    c.eax = R32(c.ecx + 0x7F8u);  // 006234FA mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 00623500 push edx
    Push(c, c.eax);  // 00623501 push eax
    CallAt(c, R32(0x922530u), 0x00623508);  // 00623502 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00623508 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0062358B;  // 0062350D jz 0x0062358B
    c.eax = R32(0x921F04u);  // 0062350F mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x868u);  // 00623514 mov eax, [eax+0x868]
    Push(c, c.eax);  // 0062351A push eax
    CallAt(c, 0x0011DB20, 0x00623520);  // 0062351B call 0x0011DB20
    c.esi = c.eax;  // 00623520 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00623522 add esp, 0x04
    if (c.esi == 0) {  // 00623527 jnz 0x0062352E
        c.esi = 0x922E94u;  // 00623529 mov esi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062352E push 0x9D222D1
    c.ecx = c.esi;  // 00623533 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0062353A);  // 00623535 call 0x0011DB70
    if (c.eax == 0) {  // 0062353C jnz 0x00623550
        c.eax = R32(0x922EC0u);  // 0062353E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00623543 push eax
        Push(c, 0x9D222D1u);  // 00623544 push 0x9D222D1
        c.ecx = c.esi;  // 00623549 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00623550);  // 0062354B call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) < int32_t(0x3u)) goto loc_0062358B;  // 00623553 jl 0x0062358B
    c.xmm[0] = X86Xmm{};  // 00623555 xorps xmm0, xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00623558 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0062355E movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00623564 movss [esp+0x34], xmm0
    c.ecx = c.esp + 0x2Cu;  // 0062356A lea ecx, [esp+0x2C]
loc_0062356E:
    c.edx = R32(0x921F04u);  // 0062356E mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 00623574 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 0062357A push ecx
    Push(c, c.eax);  // 0062357B push eax
    Push(c, c.ebx);  // 0062357C push ebx
    CallAt(c, R32(0x9228CCu), 0x00623583);  // 0062357D call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 00623583 add esp, 0x0C
    goto loc_006237FF;  // 00623586 jmp 0x006237FF
loc_0062358B:
    c.ecx = R32(0x921F04u);  // 0062358B mov ecx, [0x00921F04]
    c.edx = R32(c.esp + 0x14u);  // 00623591 mov edx, [esp+0x14]
    c.eax = R32(c.ecx + 0x7F8u);  // 00623595 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 0062359B push edx
    Push(c, c.eax);  // 0062359C push eax
    CallAt(c, R32(0x922530u), 0x006235A3);  // 0062359D call [0x00922530]
    c.esp = c.esp + 0x8u;  // 006235A3 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006236E2;  // 006235A8 jz 0x006236E2
    c.eax = R32(0x921F04u);  // 006235AE mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x978u);  // 006235B3 mov eax, [eax+0x978]
    Push(c, c.eax);  // 006235B9 push eax
    CallAt(c, 0x0011DB20, 0x006235BF);  // 006235BA call 0x0011DB20
    c.esi = c.eax;  // 006235BF mov esi, eax
    c.esp = c.esp + 0x4u;  // 006235C1 add esp, 0x04
    if (c.esi == 0) {  // 006235C6 jnz 0x006235CD
        c.esi = 0x922E94u;  // 006235C8 mov esi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 006235CD push 0x9D222D1
    c.ecx = c.esi;  // 006235D2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006235D9);  // 006235D4 call 0x0011DB70
    if (c.eax == 0) {  // 006235DB jnz 0x006235EF
        c.eax = R32(0x922EC0u);  // 006235DD mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006235E2 push eax
        Push(c, 0x9D222D1u);  // 006235E3 push 0x9D222D1
        c.ecx = c.esi;  // 006235E8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006235EF);  // 006235EA call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) >= int32_t(0x3u)) goto loc_006236E2;  // 006235F2 jnl 0x006236E2
    if (int32_t(c.edi) > int32_t(0x14u)) {  // 006235FB jle 0x00623678
        Push(c, 0x20u);  // 006235FD push 0x20
        CallAt(c, R32(0x92222Cu), 0x00623605);  // 006235FF call [0x0092222C]
        Push(c, 0x20u);  // 00623605 push 0x20
        c.esi = c.eax;  // 00623607 mov esi, eax
        CallAt(c, R32(0x92222Cu), 0x0062360F);  // 00623609 call [0x0092222C]
        Push(c, 0x64u);  // 0062360F push 0x64
        Push(c, 0x32u);  // 00623611 push 0x32
        c.edi = c.eax;  // 00623613 mov edi, eax
        CallAt(c, R32(0x922234u), 0x0062361B);  // 00623615 call [0x00922234]
        c.xmm[1].f[0] = float(int32_t(c.edi));  // 0062361B cvtsi2ss xmm1, edi
        W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0062361F movss [esp+0x48], xmm1
        c.xmm[1].f[0] = float(int32_t(c.esi));  // 00623625 cvtsi2ss xmm1, esi
        c.esi = R32(0x921F04u);  // 00623629 mov esi, [0x00921F04]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0062362F cvtsi2ss xmm0, eax
        c.esi = c.esi + 0x8A4u;  // 00623633 add esi, 0x8A4
        W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00623639 movss [esp+0x4C], xmm1
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0062363F movss [esp+0x50], xmm0
        c.eax = R32(c.esi + 0x8u);  // 00623645 mov eax, [esi+0x08]
        c.esp = c.esp + 0x10u;  // 00623648 add esp, 0x10
        if (c.eax <= 0x2u) {  // 0062364E jnbe 0x0062365B
            Push(c, 0x6u);  // 00623650 push 0x06
            Push(c, 0x3u);  // 00623652 push 0x03
            c.ecx = c.esi;  // 00623654 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0062365B);  // 00623656 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0062365B mov esi, [esi]
        c.edx = R32(c.esi + 0x8u);  // 0062365D mov edx, [esi+0x08]
        c.ecx = c.esp + 0x38u;  // 00623660 lea ecx, [esp+0x38]
        c.esi = c.esi + 0x8u;  // 00623664 add esi, 0x08
        Push(c, c.ecx);  // 00623667 push ecx
        Push(c, c.edx);  // 00623668 push edx
        Push(c, c.ebx);  // 00623669 push ebx
        CallAt(c, R32(0x9228CCu), 0x00623670);  // 0062366A call [0x009228CC]
        c.esp = c.esp + 0xCu;  // 00623670 add esp, 0x0C
        goto loc_006237FF;  // 00623673 jmp 0x006237FF
    }
    c.xmm[0] = X86Xmm{};  // 00623678 xorps xmm0, xmm0
    c.eax = R32(0x921F04u);  // 0062367B mov eax, [0x00921F04]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00623680 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00623686 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0062368C movss [esp+0x58], xmm0
    c.eax = R32(c.eax + 0x8ACu);  // 00623692 mov eax, [eax+0x8AC]
    Push(c, c.eax);  // 00623698 push eax
    CallAt(c, R32(0x92222Cu), 0x0062369F);  // 00623699 call [0x0092222C]
    c.edi = R32(0x921F04u);  // 0062369F mov edi, [0x00921F04]
    c.edi = c.edi + 0x8A4u;  // 006236A5 add edi, 0x8A4
    c.esi = c.eax;  // 006236AB mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 006236AD mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 006236B0 add esp, 0x04
    if (c.esi >= c.eax) {  // 006236B5 jb 0x006236C6
        c.edx = c.esi + 0x4u;  // 006236B7 lea edx, [esi+0x04]
        Push(c, c.edx);  // 006236BA push edx
        c.eax = c.esi + 0x1u;  // 006236BB lea eax, [esi+0x01]
        Push(c, c.eax);  // 006236BE push eax
        c.ecx = c.edi;  // 006236BF mov ecx, edi
        CallAt(c, 0x00015A90, 0x006236C6);  // 006236C1 call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 006236C6 mov ecx, [edi]
    c.eax = c.ecx + c.esi * 4;  // 006236C8 lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 006236CB mov eax, [eax]
    c.edx = c.esp + 0x50u;  // 006236CD lea edx, [esp+0x50]
    Push(c, c.edx);  // 006236D1 push edx
    Push(c, c.eax);  // 006236D2 push eax
    Push(c, c.ebx);  // 006236D3 push ebx
    CallAt(c, R32(0x9228CCu), 0x006236DA);  // 006236D4 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 006236DA add esp, 0x0C
    goto loc_006237FF;  // 006236DD jmp 0x006237FF
loc_006236E2:
    c.ecx = R32(0x921F04u);  // 006236E2 mov ecx, [0x00921F04]
    c.edx = R32(c.esp + 0x14u);  // 006236E8 mov edx, [esp+0x14]
    c.eax = R32(c.ecx + 0x7F8u);  // 006236EC mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 006236F2 push edx
    Push(c, c.eax);  // 006236F3 push eax
    CallAt(c, R32(0x922530u), 0x006236FA);  // 006236F4 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 006236FA add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00623765;  // 006236FF jz 0x00623765
    c.eax = R32(0x921F04u);  // 00623701 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x978u);  // 00623706 mov eax, [eax+0x978]
    Push(c, c.eax);  // 0062370C push eax
    CallAt(c, 0x0011DB20, 0x00623712);  // 0062370D call 0x0011DB20
    c.esi = c.eax;  // 00623712 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00623714 add esp, 0x04
    if (c.esi == 0) {  // 00623719 jnz 0x00623720
        c.esi = 0x922E94u;  // 0062371B mov esi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 00623720 push 0x9D222D1
    c.ecx = c.esi;  // 00623725 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0062372C);  // 00623727 call 0x0011DB70
    if (c.eax == 0) {  // 0062372E jnz 0x00623742
        c.eax = R32(0x922EC0u);  // 00623730 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00623735 push eax
        Push(c, 0x9D222D1u);  // 00623736 push 0x9D222D1
        c.ecx = c.esi;  // 0062373B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00623742);  // 0062373D call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) < int32_t(0x3u)) goto loc_00623765;  // 00623745 jl 0x00623765
    c.xmm[0] = X86Xmm{};  // 00623747 xorps xmm0, xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0062374A movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00623750 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00623756 movss [esp+0x70], xmm0
    c.ecx = c.esp + 0x68u;  // 0062375C lea ecx, [esp+0x68]
    goto loc_0062356E;  // 00623760 jmp 0x0062356E
loc_00623765:
    Push(c, 0x20u);  // 00623765 push 0x20
    CallAt(c, R32(0x92222Cu), 0x0062376D);  // 00623767 call [0x0092222C]
    Push(c, 0x20u);  // 0062376D push 0x20
    c.esi = c.eax;  // 0062376F mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x00623777);  // 00623771 call [0x0092222C]
    Push(c, 0x64u);  // 00623777 push 0x64
    Push(c, 0x32u);  // 00623779 push 0x32
    c.edi = c.eax;  // 0062377B mov edi, eax
    CallAt(c, R32(0x922234u), 0x00623783);  // 0062377D call [0x00922234]
    c.ecx = R32(0x921F04u);  // 00623783 mov ecx, [0x00921F04]
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 00623789 cvtsi2ss xmm1, edi
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0062378D movss [esp+0x90], xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00623796 cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 0062379A cvtsi2ss xmm1, esi
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 0062379E movss [esp+0x94], xmm1
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 006237A7 movss [esp+0x98], xmm0
    c.eax = R32(c.ecx + 0x8ACu);  // 006237B0 mov eax, [ecx+0x8AC]
    Push(c, c.eax);  // 006237B6 push eax
    CallAt(c, R32(0x92222Cu), 0x006237BD);  // 006237B7 call [0x0092222C]
    c.edi = R32(0x921F04u);  // 006237BD mov edi, [0x00921F04]
    c.edi = c.edi + 0x8A4u;  // 006237C3 add edi, 0x8A4
    c.esi = c.eax;  // 006237C9 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 006237CB mov eax, [edi+0x08]
    c.esp = c.esp + 0x14u;  // 006237CE add esp, 0x14
    if (c.esi >= c.eax) {  // 006237D3 jb 0x006237E4
        c.eax = c.esi + 0x4u;  // 006237D5 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006237D8 push eax
        c.ecx = c.esi + 0x1u;  // 006237D9 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006237DC push ecx
        c.ecx = c.edi;  // 006237DD mov ecx, edi
        CallAt(c, 0x00015A90, 0x006237E4);  // 006237DF call 0x00015A90
    }
    c.edx = R32(c.edi);  // 006237E4 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 006237E6 lea eax, [edx+esi*4]
    c.edx = R32(c.eax);  // 006237E9 mov edx, [eax]
    c.ecx = c.esp + 0x80u;  // 006237EB lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 006237F2 push ecx
    Push(c, c.edx);  // 006237F3 push edx
    Push(c, c.ebx);  // 006237F4 push ebx
    CallAt(c, R32(0x9228CCu), 0x006237FB);  // 006237F5 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 006237FB add esp, 0x0C
    c.ebp = c.ebp + 1u;  // 006237FE inc ebp
loc_006237FF:
    if (int32_t(c.ebp) <= int32_t(0xAu)) goto loc_0062324C;  // 00623802 jle 0x0062324C
    c.xmm[0] = X86Xmm{};  // 00623808 xorps xmm0, xmm0
    c.ecx = R32(0x921F04u);  // 0062380B mov ecx, [0x00921F04]
    c.eax = c.esp + 0x98u;  // 00623811 lea eax, [esp+0x98]
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00623818 movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00623821 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 0062382A movss [esp+0xA0], xmm0
    c.edx = R32(c.ecx + 0x7F8u);  // 00623833 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 00623839 push eax
    Push(c, c.edx);  // 0062383A push edx
    Push(c, c.ebx);  // 0062383B push ebx
    CallAt(c, R32(0x9228CCu), 0x00623842);  // 0062383C call [0x009228CC]
    Push(c, 0x2u);  // 00623842 push 0x02
    Push(c, 0x1u);  // 00623844 push 0x01
    CallAt(c, R32(0x922234u), 0x0062384C);  // 00623846 call [0x00922234]
    c.esp = c.esp + 0x10u;  // 0062384C add esp, 0x10
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0062384F cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00623853 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0062385D);  // 00623858 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0062385D mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00623862 add esp, 0x04
    if (c.eax != 0) {  // 00623867 jz 0x0062386E
        c.eax = c.eax + 0x4u;  // 00623869 add eax, 0x04
        goto loc_00623870;  // 0062386C jmp 0x00623870
    }
    c.eax = 0u;  // 0062386E xor eax, eax
loc_00623870:
    c.eax = R32(c.eax);  // 00623870 mov eax, [eax]
    Push(c, 0x275FB965u);  // 00623872 push 0x275FB965
    Push(c, c.eax);  // 00623877 push eax
    CallAt(c, R32(0x9221A4u), 0x0062387E);  // 00623878 call [0x009221A4]
    Push(c, c.ebx);  // 0062387E push ebx
    CallAt(c, R32(0x9228D4u), 0x00623885);  // 0062387F call [0x009228D4]
    c.esp = c.esp + 0xCu;  // 00623885 add esp, 0x0C
    goto loc_00623271;  // 00623888 jmp 0x00623271
}

// BroLvl_piano_lupo_StukaBreakApart_RunOn_6241A0 (006241A0): the texts done, stop mg42s, script_model, v_stuka_nose_d1, v_stuka_wingL_d1, v_stuka_wingr_d1, v_stuka_tail_d1, plane_explode_a_effect, plane_hit; calls Scr_WaitTillOutputEnt_ORAN, ScriptString_FromText, ScriptString_Release, Scr_HashName, ScrField_bomb_count, ScrField_bomb, DynArray_Resize, BroLvl_pianlupo_PlaneFallWithFireTrail; the script interface's 0x922928, 0x92216C, 0x9222BC, 0x9221A4, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922548, 0x922560, 0x9224FC, 0x9221DC, 0x922568, 0x922290, 0x92222C, 0x922230, 0x922B38, 0x922238, 0x92250C; an SEH frame
void BroLvl_piano_lupo_StukaBreakApart_RunOn_6241A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006241A0 push 0xFFFFFFFF
    Push(c, 0x355168u);  // 006241A2 push 0x355168
    c.eax = R32(c.fs_base);  // 006241A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006241AD push eax
    W32(c.fs_base, c.esp);  // 006241AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006241B5 sub esp, 0x3C
    Push(c, c.ebx);  // 006241B8 push ebx
    Push(c, c.ebp);  // 006241B9 push ebp
    Push(c, c.esi);  // 006241BA push esi
    Push(c, c.edi);  // 006241BB push edi
    c.ebx = 0u;  // 006241BC xor ebx, ebx
    Push(c, 0x10u);  // 006241BE push 0x10
    W32(c.esp + 0x14u, c.ebx);  // 006241C0 mov [esp+0x14], ebx
    CallAt(c, R32(0x922928u), 0x006241CA);  // 006241C4 call [0x00922928]
    c.edi = R32(c.esp + 0x64u);  // 006241CA mov edi, [esp+0x64]
    c.esi = R32(c.esp + 0x60u);  // 006241CE mov esi, [esp+0x60]
    c.esp = c.esp + 0x4u;  // 006241D2 add esp, 0x04
    if (c.eax != c.ebx) {  // 006241D7 jz 0x006241EE
        W32(c.eax, 0x7F4A1Cu);  // 006241D9 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x606BE0u);  // 006241DF mov dword ptr [eax+0x04], 0x606BE0
        W32(c.eax + 0x8u, c.esi);  // 006241E6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 006241E9 mov [eax+0x0C], edi
        goto loc_006241F0;  // 006241EC jmp 0x006241F0
    }
    c.eax = 0u;  // 006241EE xor eax, eax
loc_006241F0:
    Push(c, c.ebx);  // 006241F0 push ebx
    Push(c, c.eax);  // 006241F1 push eax
    Push(c, c.esi);  // 006241F2 push esi
    Push(c, c.ebx);  // 006241F3 push ebx
    Push(c, c.ebx);  // 006241F4 push ebx
    Push(c, c.ebx);  // 006241F5 push ebx
    CallAt(c, R32(0x92216Cu), 0x006241FC);  // 006241F6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006241FC add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006241FF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00624203 push ecx
    c.eax = 0x6730AE8u;  // 00624204 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00624209 push eax
    Push(c, c.ecx);  // 0062420A push ecx
    c.eax = c.esp;  // 0062420B mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0062420D mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 00624211 mov [eax], esi
    CallAt(c, 0x004B1590, 0x00624218);  // 00624213 call 0x004B1590
    c.esp = c.esp + 0xCu;  // 00624218 add esp, 0x0C
    Push(c, 0x83AE34u);  // 0062421B push 0x83AE34
    c.ecx = c.esp + 0x64u;  // 00624220 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x00624229);  // 00624224 call 0x0011EB50
    c.edx = c.esp + 0x60u;  // 00624229 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0062422D push edx
    Push(c, c.edi);  // 0062422E push edi
    W32(c.esp + 0x5Cu, c.ebx);  // 0062422F mov [esp+0x5C], ebx
    CallAt(c, R32(0x9222BCu), 0x00624239);  // 00624233 call [0x009222BC]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00624239 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0062423C add esp, 0x08
    c.ecx = c.esp + 0x60u;  // 0062423F lea ecx, [esp+0x60]
    W32(c.esp + 0x54u, c.ebx);  // 00624243 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x0062424C);  // 00624247 call 0x0011D640
    c.eax = c.esp + 0x60u;  // 0062424C lea eax, [esp+0x60]
    Push(c, 0x80F744u);  // 00624250 push 0x80F744
    Push(c, c.eax);  // 00624255 push eax
    CallAt(c, 0x0011D890, 0x0062425B);  // 00624256 call 0x0011D890
    c.eax = R32(c.eax);  // 0062425B mov eax, [eax]
    Push(c, c.eax);  // 0062425D push eax
    Push(c, c.esi);  // 0062425E push esi
    CallAt(c, R32(0x9221A4u), 0x00624265);  // 0062425F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00624265 add esp, 0x10
    Push(c, 0x83AB98u);  // 00624268 push 0x83AB98
    c.ecx = c.esp + 0x64u;  // 0062426D lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x00624276);  // 00624271 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 00624276 lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 0062427A push esi
    Push(c, c.ecx);  // 0062427B push ecx
    W32(c.esp + 0x5Cu, 0x1u);  // 0062427C mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x922B20u), 0x0062428A);  // 00624284 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062428A mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0062428C mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00624290 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00624293 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00624297 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0062429A mov eax, [0x00921F04]
    W32(c.esp + 0x38u, c.edx);  // 0062429F mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x844u);  // 006242A3 mov eax, [eax+0x844]
    Push(c, c.eax);  // 006242A9 push eax
    c.ecx = c.esp + 0x34u;  // 006242AA lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006242AE push ecx
    c.edx = c.esp + 0x70u;  // 006242AF lea edx, [esp+0x70]
    Push(c, c.edx);  // 006242B3 push edx
    CallAt(c, R32(0x9222F0u), 0x006242BA);  // 006242B4 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006242BA add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 006242BD lea ecx, [esp+0x60]
    c.edi = c.eax;  // 006242C1 mov edi, eax
    W32(c.esp + 0x54u, c.ebx);  // 006242C3 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x006242CC);  // 006242C7 call 0x0011D640
    Push(c, 0x83AB98u);  // 006242CC push 0x83AB98
    c.ecx = c.esp + 0x64u;  // 006242D1 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x006242DA);  // 006242D5 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 006242DA lea eax, [esp+0x1C]
    Push(c, c.esi);  // 006242DE push esi
    Push(c, c.eax);  // 006242DF push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 006242E0 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x922B20u), 0x006242EE);  // 006242E8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006242EE mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006242F0 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006242F4 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006242F7 mov ecx, [0x00921F04]
    W32(c.esp + 0x34u, c.edx);  // 006242FD mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00624301 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.eax);  // 00624304 mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x844u);  // 00624308 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 0062430E push eax
    c.edx = c.esp + 0x34u;  // 0062430F lea edx, [esp+0x34]
    Push(c, c.edx);  // 00624313 push edx
    c.eax = c.esp + 0x70u;  // 00624314 lea eax, [esp+0x70]
    Push(c, c.eax);  // 00624318 push eax
    CallAt(c, R32(0x9222F0u), 0x0062431F);  // 00624319 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0062431F add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 00624322 lea ecx, [esp+0x60]
    c.ebp = c.eax;  // 00624326 mov ebp, eax
    W32(c.esp + 0x54u, c.ebx);  // 00624328 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00624331);  // 0062432C call 0x0011D640
    Push(c, 0x83AB98u);  // 00624331 push 0x83AB98
    c.ecx = c.esp + 0x60u;  // 00624336 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x0062433F);  // 0062433A call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 0062433F lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 00624343 push esi
    Push(c, c.ecx);  // 00624344 push ecx
    W32(c.esp + 0x5Cu, 0x3u);  // 00624345 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x922B20u), 0x00624353);  // 0062434D call [0x00922B20]
    c.edx = R32(c.eax);  // 00624353 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00624355 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00624359 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0062435C mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00624360 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00624363 mov eax, [0x00921F04]
    W32(c.esp + 0x38u, c.edx);  // 00624368 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x844u);  // 0062436C mov eax, [eax+0x844]
    Push(c, c.eax);  // 00624372 push eax
    c.ecx = c.esp + 0x34u;  // 00624373 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00624377 push ecx
    c.edx = c.esp + 0x6Cu;  // 00624378 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0062437C push edx
    CallAt(c, R32(0x9222F0u), 0x00624383);  // 0062437D call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00624383 add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 00624386 lea ecx, [esp+0x5C]
    W32(c.esp + 0x60u, c.eax);  // 0062438A mov [esp+0x60], eax
    W32(c.esp + 0x54u, c.ebx);  // 0062438E mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00624397);  // 00624392 call 0x0011D640
    Push(c, 0x83AB98u);  // 00624397 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0062439C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006243A5);  // 006243A0 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 006243A5 lea eax, [esp+0x1C]
    Push(c, c.esi);  // 006243A9 push esi
    Push(c, c.eax);  // 006243AA push eax
    W32(c.esp + 0x5Cu, 0x4u);  // 006243AB mov dword ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x922B20u), 0x006243B9);  // 006243B3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006243B9 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006243BB mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006243BF mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006243C2 mov ecx, [0x00921F04]
    W32(c.esp + 0x34u, c.edx);  // 006243C8 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006243CC mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.eax);  // 006243CF mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x844u);  // 006243D3 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 006243D9 push eax
    c.edx = c.esp + 0x34u;  // 006243DA lea edx, [esp+0x34]
    Push(c, c.edx);  // 006243DE push edx
    c.eax = c.esp + 0x20u;  // 006243DF lea eax, [esp+0x20]
    Push(c, c.eax);  // 006243E3 push eax
    CallAt(c, R32(0x9222F0u), 0x006243EA);  // 006243E4 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006243EA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006243ED lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.eax);  // 006243F1 mov [esp+0x5C], eax
    W32(c.esp + 0x54u, c.ebx);  // 006243F5 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x006243FE);  // 006243F9 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 006243FE lea ecx, [esp+0x28]
    Push(c, c.esi);  // 00624402 push esi
    Push(c, c.ecx);  // 00624403 push ecx
    CallAt(c, R32(0x922BA0u), 0x0062440A);  // 00624404 call [0x00922BA0]
    Push(c, c.ecx);  // 0062440A push ecx
    c.ecx = R32(c.eax);  // 0062440B mov ecx, [eax]
    c.edx = c.esp;  // 0062440D mov edx, esp
    W32(c.edx, c.ecx);  // 0062440F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00624411 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00624414 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00624417 mov [edx+0x04], ecx
    Push(c, c.edi);  // 0062441A push edi
    W32(c.edx + 0x8u, c.eax);  // 0062441B mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00624424);  // 0062441E call [0x00922BA4]
    c.ecx = c.esp + 0x38u;  // 00624424 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00624428 push esi
    Push(c, c.ecx);  // 00624429 push ecx
    CallAt(c, R32(0x922BA0u), 0x00624430);  // 0062442A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00624430 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 00624432 add esp, 0x0C
    c.edx = c.esp;  // 00624435 mov edx, esp
    W32(c.edx, c.ecx);  // 00624437 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00624439 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0062443C mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0062443F mov [edx+0x04], ecx
    Push(c, c.ebp);  // 00624442 push ebp
    W32(c.edx + 0x8u, c.eax);  // 00624443 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0062444C);  // 00624446 call [0x00922BA4]
    c.ecx = c.esp + 0x38u;  // 0062444C lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00624450 push esi
    Push(c, c.ecx);  // 00624451 push ecx
    CallAt(c, R32(0x922BA0u), 0x00624458);  // 00624452 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00624458 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 0062445A add esp, 0x0C
    c.edx = c.esp;  // 0062445D mov edx, esp
    W32(c.edx, c.ecx);  // 0062445F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00624461 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00624464 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00624467 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 0062446A mov ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0062446E push ecx
    W32(c.edx + 0x8u, c.eax);  // 0062446F mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00624478);  // 00624472 call [0x00922BA4]
    c.edx = c.esp + 0x38u;  // 00624478 lea edx, [esp+0x38]
    Push(c, c.esi);  // 0062447C push esi
    Push(c, c.edx);  // 0062447D push edx
    CallAt(c, R32(0x922BA0u), 0x00624484);  // 0062447E call [0x00922BA0]
    c.edx = R32(c.eax);  // 00624484 mov edx, [eax]
    c.esp = c.esp + 0xCu;  // 00624486 add esp, 0x0C
    c.ecx = c.esp;  // 00624489 mov ecx, esp
    W32(c.ecx, c.edx);  // 0062448B mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0062448D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00624490 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00624493 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00624496 mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x68u);  // 00624499 mov ecx, [esp+0x68]
    Push(c, c.ecx);  // 0062449D push ecx
    CallAt(c, R32(0x922BA4u), 0x006244A4);  // 0062449E call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 006244A4 add esp, 0x10
    Push(c, 0x7FA360u);  // 006244A7 push 0x7FA360
    c.ecx = c.esp + 0x14u;  // 006244AC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006244B5);  // 006244B0 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006244B5 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x844u);  // 006244BB mov eax, [edx+0x844]
    Push(c, c.eax);  // 006244C1 push eax
    c.eax = c.esp + 0x14u;  // 006244C2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006244C6 push eax
    Push(c, c.edi);  // 006244C7 push edi
    W32(c.esp + 0x60u, 0x5u);  // 006244C8 mov dword ptr [esp+0x60], 0x05
    CallAt(c, R32(0x922548u), 0x006244D6);  // 006244D0 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006244D6 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006244D9 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 006244DD mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x006244E6);  // 006244E1 call 0x0011D640
    Push(c, 0x7FA34Cu);  // 006244E6 push 0x7FA34C
    c.ecx = c.esp + 0x14u;  // 006244EB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006244F4);  // 006244EF call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 006244F4 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x844u);  // 006244FA mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00624500 push eax
    c.edx = c.esp + 0x14u;  // 00624501 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00624505 push edx
    Push(c, c.ebp);  // 00624506 push ebp
    W32(c.esp + 0x60u, 0x6u);  // 00624507 mov dword ptr [esp+0x60], 0x06
    CallAt(c, R32(0x922548u), 0x00624515);  // 0062450F call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00624515 add esp, 0x0C
    W32(c.esp + 0x54u, c.ebx);  // 00624518 mov [esp+0x54], ebx
    c.ecx = c.esp + 0x10u;  // 0062451C lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00624525);  // 00624520 call 0x0011D640
    Push(c, 0x7FA338u);  // 00624525 push 0x7FA338
    c.ecx = c.esp + 0x14u;  // 0062452A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00624533);  // 0062452E call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00624533 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x844u);  // 00624538 mov eax, [eax+0x844]
    c.edx = R32(c.esp + 0x60u);  // 0062453E mov edx, [esp+0x60]
    Push(c, c.eax);  // 00624542 push eax
    c.ecx = c.esp + 0x14u;  // 00624543 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00624547 push ecx
    Push(c, c.edx);  // 00624548 push edx
    W32(c.esp + 0x60u, 0x7u);  // 00624549 mov dword ptr [esp+0x60], 0x07
    CallAt(c, R32(0x922548u), 0x00624557);  // 00624551 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00624557 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0062455A lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 0062455E mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00624567);  // 00624562 call 0x0011D640
    Push(c, 0x7FA328u);  // 00624567 push 0x7FA328
    c.ecx = c.esp + 0x14u;  // 0062456C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00624575);  // 00624570 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00624575 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x844u);  // 0062457A mov eax, [eax+0x844]
    c.edx = R32(c.esp + 0x5Cu);  // 00624580 mov edx, [esp+0x5C]
    Push(c, c.eax);  // 00624584 push eax
    c.ecx = c.esp + 0x14u;  // 00624585 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00624589 push ecx
    Push(c, c.edx);  // 0062458A push edx
    W32(c.esp + 0x60u, 0x8u);  // 0062458B mov dword ptr [esp+0x60], 0x08
    CallAt(c, R32(0x922548u), 0x00624599);  // 00624593 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00624599 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0062459C lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 006245A0 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x006245A9);  // 006245A4 call 0x0011D640
    Push(c, 0x1u);  // 006245A9 push 0x01
    Push(c, c.edi);  // 006245AB push edi
    CallAt(c, R32(0x922560u), 0x006245B2);  // 006245AC call [0x00922560]
    Push(c, 0x1u);  // 006245B2 push 0x01
    Push(c, c.ebp);  // 006245B4 push ebp
    CallAt(c, R32(0x922560u), 0x006245BB);  // 006245B5 call [0x00922560]
    Push(c, 0x1u);  // 006245BB push 0x01
    Push(c, c.ebp);  // 006245BD push ebp
    CallAt(c, R32(0x922560u), 0x006245C4);  // 006245BE call [0x00922560]
    c.eax = R32(c.esp + 0x78u);  // 006245C4 mov eax, [esp+0x78]
    Push(c, 0x1u);  // 006245C8 push 0x01
    Push(c, c.eax);  // 006245CA push eax
    CallAt(c, R32(0x922560u), 0x006245D1);  // 006245CB call [0x00922560]
    Push(c, 0x14u);  // 006245D1 push 0x14
    CallAt(c, R32(0x922928u), 0x006245D9);  // 006245D3 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 006245D9 add esp, 0x24
    if (c.eax != 0) {  // 006245DE jz 0x006245F9
        W32(c.eax, 0x80E56Cu);  // 006245E0 mov dword ptr [eax], 0x80E56C
        W32(c.eax + 0x4u, 0x6069C0u);  // 006245E6 mov dword ptr [eax+0x04], 0x6069C0
        W32(c.eax + 0x8u, c.edi);  // 006245ED mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 006245F0 mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.esi);  // 006245F4 mov [eax+0x10], esi
        goto loc_006245FB;  // 006245F7 jmp 0x006245FB
    }
    c.eax = 0u;  // 006245F9 xor eax, eax
loc_006245FB:
    Push(c, 0x0u);  // 006245FB push 0x00
    Push(c, c.eax);  // 006245FD push eax
    Push(c, c.edi);  // 006245FE push edi
    Push(c, 0x0u);  // 006245FF push 0x00
    Push(c, 0x0u);  // 00624601 push 0x00
    Push(c, 0x0u);  // 00624603 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062460B);  // 00624605 call [0x0092216C]
    Push(c, 0x14u);  // 0062460B push 0x14
    CallAt(c, R32(0x922928u), 0x00624613);  // 0062460D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00624613 add esp, 0x1C
    if (c.eax != 0) {  // 00624618 jz 0x00624633
        W32(c.eax, 0x80E56Cu);  // 0062461A mov dword ptr [eax], 0x80E56C
        W32(c.eax + 0x4u, 0x6069C0u);  // 00624620 mov dword ptr [eax+0x04], 0x6069C0
        W32(c.eax + 0x8u, c.ebp);  // 00624627 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 0062462A mov byte ptr [eax+0x0C], 0x00
        W32(c.eax + 0x10u, c.esi);  // 0062462E mov [eax+0x10], esi
        goto loc_00624635;  // 00624631 jmp 0x00624635
    }
    c.eax = 0u;  // 00624633 xor eax, eax
loc_00624635:
    Push(c, 0x0u);  // 00624635 push 0x00
    Push(c, c.eax);  // 00624637 push eax
    Push(c, c.ebp);  // 00624638 push ebp
    Push(c, 0x0u);  // 00624639 push 0x00
    Push(c, 0x0u);  // 0062463B push 0x00
    Push(c, 0x0u);  // 0062463D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00624645);  // 0062463F call [0x0092216C]
    Push(c, 0x14u);  // 00624645 push 0x14
    CallAt(c, R32(0x922928u), 0x0062464D);  // 00624647 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0062464D add esp, 0x1C
    if (c.eax != 0) {  // 00624652 jz 0x00624671
        c.ecx = R32(c.esp + 0x60u);  // 00624654 mov ecx, [esp+0x60]
        W32(c.eax, 0x80E56Cu);  // 00624658 mov dword ptr [eax], 0x80E56C
        W32(c.eax + 0x4u, 0x6069C0u);  // 0062465E mov dword ptr [eax+0x04], 0x6069C0
        W32(c.eax + 0x8u, c.ecx);  // 00624665 mov [eax+0x08], ecx
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00624668 mov byte ptr [eax+0x0C], 0x00
        W32(c.eax + 0x10u, c.esi);  // 0062466C mov [eax+0x10], esi
        goto loc_00624673;  // 0062466F jmp 0x00624673
    }
    c.eax = 0u;  // 00624671 xor eax, eax
loc_00624673:
    c.edx = R32(c.esp + 0x60u);  // 00624673 mov edx, [esp+0x60]
    Push(c, 0x0u);  // 00624677 push 0x00
    Push(c, c.eax);  // 00624679 push eax
    Push(c, c.edx);  // 0062467A push edx
    Push(c, 0x0u);  // 0062467B push 0x00
    Push(c, 0x0u);  // 0062467D push 0x00
    Push(c, 0x0u);  // 0062467F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00624687);  // 00624681 call [0x0092216C]
    Push(c, 0x14u);  // 00624687 push 0x14
    CallAt(c, R32(0x922928u), 0x0062468F);  // 00624689 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0062468F add esp, 0x1C
    if (c.eax != 0) {  // 00624694 jz 0x006246B3
        c.ecx = R32(c.esp + 0x5Cu);  // 00624696 mov ecx, [esp+0x5C]
        W32(c.eax, 0x80E56Cu);  // 0062469A mov dword ptr [eax], 0x80E56C
        W32(c.eax + 0x4u, 0x6069C0u);  // 006246A0 mov dword ptr [eax+0x04], 0x6069C0
        W32(c.eax + 0x8u, c.ecx);  // 006246A7 mov [eax+0x08], ecx
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 006246AA mov byte ptr [eax+0x0C], 0x00
        W32(c.eax + 0x10u, c.esi);  // 006246AE mov [eax+0x10], esi
        goto loc_006246B5;  // 006246B1 jmp 0x006246B5
    }
    c.eax = 0u;  // 006246B3 xor eax, eax
loc_006246B5:
    c.edx = R32(c.esp + 0x5Cu);  // 006246B5 mov edx, [esp+0x5C]
    Push(c, 0x0u);  // 006246B9 push 0x00
    Push(c, c.eax);  // 006246BB push eax
    Push(c, c.edx);  // 006246BC push edx
    Push(c, 0x0u);  // 006246BD push 0x00
    Push(c, 0x0u);  // 006246BF push 0x00
    Push(c, 0x0u);  // 006246C1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006246C9);  // 006246C3 call [0x0092216C]
    Push(c, c.edi);  // 006246C9 push edi
    Push(c, c.ebp);  // 006246CA push ebp
    CallAt(c, R32(0x9224FCu), 0x006246D1);  // 006246CB call [0x009224FC]
    c.eax = R32(c.esp + 0x80u);  // 006246D1 mov eax, [esp+0x80]
    Push(c, c.edi);  // 006246D8 push edi
    Push(c, c.eax);  // 006246D9 push eax
    CallAt(c, R32(0x9224FCu), 0x006246E0);  // 006246DA call [0x009224FC]
    c.ecx = R32(c.esp + 0x84u);  // 006246E0 mov ecx, [esp+0x84]
    Push(c, c.edi);  // 006246E7 push edi
    Push(c, c.ecx);  // 006246E8 push ecx
    CallAt(c, R32(0x9224FCu), 0x006246EF);  // 006246E9 call [0x009224FC]
    c.esp = c.esp + 0x30u;  // 006246EF add esp, 0x30
    Push(c, 0x7F6A48u);  // 006246F2 push 0x7F6A48
    c.ecx = c.esp + 0x14u;  // 006246F7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00624700);  // 006246FB call 0x0011EB50
    Push(c, 0x0u);  // 00624700 push 0x00
    Push(c, 0x0u);  // 00624702 push 0x00
    Push(c, 0x0u);  // 00624704 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00624706 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062470A push edx
    Push(c, c.edi);  // 0062470B push edi
    W32(c.esp + 0x68u, 0x9u);  // 0062470C mov dword ptr [esp+0x68], 0x09
    CallAt(c, R32(0x9221DCu), 0x0062471A);  // 00624714 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062471A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0062471D lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 00624721 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x0062472A);  // 00624725 call 0x0011D640
    Push(c, 0x7FA2F8u);  // 0062472A push 0x7FA2F8
    c.ecx = c.esp + 0x14u;  // 0062472F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00624738);  // 00624733 call 0x0011EB50
    Push(c, 0x0u);  // 00624738 push 0x00
    Push(c, 0x0u);  // 0062473A push 0x00
    Push(c, 0x0u);  // 0062473C push 0x00
    c.eax = c.esp + 0x1Cu;  // 0062473E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00624742 push eax
    Push(c, c.edi);  // 00624743 push edi
    W32(c.esp + 0x68u, 0xAu);  // 00624744 mov dword ptr [esp+0x68], 0x0A
    CallAt(c, R32(0x9221DCu), 0x00624752);  // 0062474C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00624752 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00624755 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 00624759 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00624762);  // 0062475D call 0x0011D640
    Push(c, 0x0u);  // 00624762 push 0x00
    Push(c, c.esi);  // 00624764 push esi
    CallAt(c, R32(0x922560u), 0x0062476B);  // 00624765 call [0x00922560]
    c.esp = c.esp + 0x4u;  // 0062476B add esp, 0x04
    c.eax = c.esp;  // 0062476E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00624770 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00624774 mov [eax], esi
    CallAt(c, 0x0012BE10, 0x0062477B);  // 00624776 call 0x0012BE10
    c.eax = R32(c.eax);  // 0062477B mov eax, [eax]
    c.ecx = 0u;  // 0062477D xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0062477F add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00624784 setnle cl
    c.eax = c.ecx;  // 00624787 mov eax, ecx
    if (c.eax != 0) {  // 0062478B jz 0x006247F3
        Push(c, c.ecx);  // 0062478D push ecx
        c.eax = c.esp;  // 0062478E mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00624790 mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 00624794 mov [eax], esi
        CallAt(c, 0x001469C0, 0x0062479B);  // 00624796 call 0x001469C0
        c.ebx = c.eax;  // 0062479B mov ebx, eax
        c.eax = R32(c.ebx + 0x8u);  // 0062479D mov eax, [ebx+0x08]
        c.esp = c.esp + 0x4u;  // 006247A0 add esp, 0x04
        if (int32_t(c.eax) == 0) {  // 006247A5 jnbe 0x006247B2
            Push(c, 0x4u);  // 006247A7 push 0x04
            Push(c, 0x1u);  // 006247A9 push 0x01
            c.ecx = c.ebx;  // 006247AB mov ecx, ebx
            CallAt(c, 0x00015A90, 0x006247B2);  // 006247AD call 0x00015A90
        }
        c.ebx = R32(c.ebx);  // 006247B2 mov ebx, [ebx]
        c.eax = R32(c.ebx);  // 006247B4 mov eax, [ebx]
        Push(c, c.eax);  // 006247B6 push eax
        CallAt(c, R32(0x922568u), 0x006247BD);  // 006247B7 call [0x00922568]
        c.eax = c.esp;  // 006247BD mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 006247BF mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 006247C3 mov [eax], esi
        CallAt(c, 0x001469C0, 0x006247CA);  // 006247C5 call 0x001469C0
        c.ebx = c.eax;  // 006247CA mov ebx, eax
        c.eax = R32(c.ebx + 0x8u);  // 006247CC mov eax, [ebx+0x08]
        c.esp = c.esp + 0x4u;  // 006247CF add esp, 0x04
        if (c.eax <= 0x1u) {  // 006247D5 jnbe 0x006247E2
            Push(c, 0x5u);  // 006247D7 push 0x05
            Push(c, 0x2u);  // 006247D9 push 0x02
            c.ecx = c.ebx;  // 006247DB mov ecx, ebx
            CallAt(c, 0x00015A90, 0x006247E2);  // 006247DD call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 006247E2 mov eax, [ebx]
        c.eax = c.eax + 0x4u;  // 006247E4 add eax, 0x04
        c.eax = R32(c.eax);  // 006247E7 mov eax, [eax]
        Push(c, c.eax);  // 006247E9 push eax
        CallAt(c, R32(0x922568u), 0x006247F0);  // 006247EA call [0x00922568]
        c.esp = c.esp + 0x4u;  // 006247F0 add esp, 0x04
    }
    c.edx = c.esp + 0x34u;  // 006247F3 lea edx, [esp+0x34]
    Push(c, c.esi);  // 006247F7 push esi
    Push(c, c.edx);  // 006247F8 push edx
    CallAt(c, R32(0x922BA0u), 0x006247FF);  // 006247F9 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006247FF mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00624801 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x30u, c.ecx);  // 00624809 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062480D mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00624810 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00624814 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 00624817 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0062481B push ecx
    c.edx = c.esp + 0x28u;  // 0062481C lea edx, [esp+0x28]
    Push(c, c.edx);  // 00624820 push edx
    W32(c.esp + 0x40u, c.eax);  // 00624821 mov [esp+0x40], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00624825 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0062482B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00624831 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922290u), 0x0062483D);  // 00624837 call [0x00922290]
    Push(c, 0x64u);  // 0062483D push 0x64
    CallAt(c, R32(0x92222Cu), 0x00624845);  // 0062483F call [0x0092222C]
    Push(c, 0x64u);  // 00624845 push 0x64
    c.ebx = c.eax;  // 00624847 mov ebx, eax
    CallAt(c, R32(0x92222Cu), 0x0062484F);  // 00624849 call [0x0092222C]
    Push(c, 0x64u);  // 0062484F push 0x64
    W32(c.esp + 0x34u, c.eax);  // 00624851 mov [esp+0x34], eax
    CallAt(c, R32(0x92222Cu), 0x0062485B);  // 00624855 call [0x0092222C]
    Push(c, 0x41F00000u);  // 0062485B push 0x41F00000
    CallAt(c, R32(0x922230u), 0x00624866);  // 00624860 call [0x00922230]
    FstpF(c, c.esp + 0x34u);  // 00624866 fstp [esp+0x34]
    Push(c, 0x41200000u);  // 0062486A push 0x41200000
    CallAt(c, R32(0x922230u), 0x00624875);  // 0062486F call [0x00922230]
    FstpF(c, c.esp + 0x34u);  // 00624875 fstp [esp+0x34]
    Push(c, 0x43340000u);  // 00624879 push 0x43340000
    CallAt(c, R32(0x922230u), 0x00624884);  // 0062487E call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00624884 fsub [0x0083EB64]
    x87_push(c, double(F(c.esp + 0x38u)));  // 0062488A fld [esp+0x38]
    c.esp = c.esp + 0x24u;  // 0062488E add esp, 0x24
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00624891 fadd [0x0083ECE8]
    c.eax = c.esp;  // 00624897 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00624899 mov byte ptr [eax], 0x01
    FstpF(c, c.esp + 0x2Cu);  // 0062489C fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x18u)));  // 006248A0 fld [esp+0x18]
    W32(c.esp + 0x18u, c.esp);  // 006248A4 mov [esp+0x18], esp
    { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006248A8 fsub [0x0083EF10]
    Push(c, c.esi);  // 006248AE push esi
    FstpF(c, c.esp + 0x34u);  // 006248AF fstp [esp+0x34]
    FstpF(c, c.esp + 0x38u);  // 006248B3 fstp [esp+0x38]
    CallAt(c, R32(0x922B38u), 0x006248BD);  // 006248B7 call [0x00922B38]
    Push(c, 0x40A00000u);  // 006248BD push 0x40A00000
    FstpF(c, c.esp + 0x1Cu);  // 006248C2 fstp [esp+0x1C]
    Push(c, 0x3DCCCCCDu);  // 006248C6 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x006248D1);  // 006248CB call [0x00922238]
    c.eax = c.esp + 0x44u;  // 006248D1 lea eax, [esp+0x44]
    Push(c, c.esi);  // 006248D5 push esi
    FstpF(c, c.esp + 0x28u);  // 006248D6 fstp [esp+0x28]
    Push(c, c.eax);  // 006248DA push eax
    CallAt(c, R32(0x922BA0u), 0x006248E1);  // 006248DB call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006248E1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006248E3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006248E6 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 006248E9 mov [esp+0x34], ecx
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 006248ED movss xmm2, dword ptr [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 006248F3 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x40u);  // 006248F7 mov edx, [esp+0x40]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006248FB movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 00624901 subss xmm0, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00624907 add esp, 0x08
    W32(c.esp + 0x34u, c.eax);  // 0062490A mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x3Cu);  // 0062490E mov eax, [esp+0x3C]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 00624912 movss xmm1, dword ptr [esp+0x34]
    c.ecx = c.esp;  // 00624918 mov ecx, esp
    W32(c.ecx, c.edx);  // 0062491A mov [ecx], edx
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0062491C movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00624922 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00624928 movss [esp+0x34], xmm1
    W32(c.ecx + 0x4u, c.eax);  // 0062492E mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00624931 mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x40u);  // 00624935 mov edx, [esp+0x40]
    Push(c, c.eax);  // 00624939 push eax
    c.eax = R32(c.esp + 0x34u);  // 0062493A mov eax, [esp+0x34]
    W32(c.ecx + 0x8u, c.edx);  // 0062493E mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x30u);  // 00624941 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 00624945 sub esp, 0x0C
    c.ecx = c.esp;  // 00624948 mov ecx, esp
    W32(c.ecx, c.edx);  // 0062494A mov [ecx], edx
    c.edx = R32(c.esp + 0x44u);  // 0062494C mov edx, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 00624950 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00624953 push ecx
    c.eax = c.esp;  // 00624954 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 00624956 mov [ecx+0x08], edx
    W32(c.esp + 0x38u, c.esp);  // 00624959 mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 0062495D mov [eax], edi
    CallAt(c, 0x006068A0, 0x00624964);  // 0062495F call 0x006068A0
    c.eax = 0u;  // 00624964 xor eax, eax
    c.esp = c.esp + 0x24u;  // 00624966 add esp, 0x24
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(0x1Eu)) ? 1u : 0u);  // 0062496C setnle al
    if (c.eax != 0) {  // 00624971 jz 0x00624A90
        Push(c, c.ebp);  // 00624977 push ebp
        CallAt(c, R32(0x92250Cu), 0x0062497E);  // 00624978 call [0x0092250C]
        Push(c, 0x43340000u);  // 0062497E push 0x43340000
        CallAt(c, R32(0x922230u), 0x00624989);  // 00624983 call [0x00922230]
        FstpF(c, c.esp + 0x18u);  // 00624989 fstp [esp+0x18]
        Push(c, 0x42200000u);  // 0062498D push 0x42200000
        CallAt(c, R32(0x922230u), 0x00624998);  // 00624992 call [0x00922230]
        FstpF(c, c.esp + 0x20u);  // 00624998 fstp [esp+0x20]
        Push(c, 0x43340000u);  // 0062499C push 0x43340000
        CallAt(c, R32(0x922230u), 0x006249A7);  // 006249A1 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006249A7 fsub [0x0083EB64]
        x87_push(c, double(F(c.esp + 0x24u)));  // 006249AD fld [esp+0x24]
        c.esp = c.esp + 0xCu;  // 006249B1 add esp, 0x0C
        { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006249B4 fsub [0x0083EB5C]
        c.eax = c.esp;  // 006249BA mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 006249BC mov [esp+0x18], esp
        Push(c, c.esi);  // 006249C0 push esi
        FstpF(c, c.esp + 0x24u);  // 006249C1 fstp [esp+0x24]
        W8(c.eax, uint8_t(0x0u));  // 006249C5 mov byte ptr [eax], 0x00
        x87_push(c, double(F(c.esp + 0x18u)));  // 006249C8 fld [esp+0x18]
        { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006249CC fsub [0x0083EB64]
        FstpF(c, c.esp + 0x28u);  // 006249D2 fstp [esp+0x28]
        FstpF(c, c.esp + 0x2Cu);  // 006249D6 fstp [esp+0x2C]
        CallAt(c, R32(0x922B38u), 0x006249E0);  // 006249DA call [0x00922B38]
        { uint32_t ea = (uint32_t)(0x83EC18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006249E0 fmul [0x0083EC18]
        Push(c, 0x41A00000u);  // 006249E6 push 0x41A00000
        Push(c, 0x40A00000u);  // 006249EB push 0x40A00000
        FstpF(c, c.esp + 0x20u);  // 006249F0 fstp [esp+0x20]
        CallAt(c, R32(0x922238u), 0x006249FA);  // 006249F4 call [0x00922238]
        c.eax = c.esp + 0x44u;  // 006249FA lea eax, [esp+0x44]
        Push(c, c.esi);  // 006249FE push esi
        FstpF(c, c.esp + 0x28u);  // 006249FF fstp [esp+0x28]
        Push(c, c.eax);  // 00624A03 push eax
        CallAt(c, R32(0x922BA0u), 0x00624A0A);  // 00624A04 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00624A0A mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00624A0C mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00624A0F mov eax, [eax+0x08]
        W32(c.esp + 0x40u, c.ecx);  // 00624A12 mov [esp+0x40], ecx
        LoadSS(c, 2, R32(c.esp + 0x40u));  // 00624A16 movss xmm2, dword ptr [esp+0x40]
        W32(c.esp + 0x44u, c.edx);  // 00624A1C mov [esp+0x44], edx
        c.edx = R32(c.esp + 0x34u);  // 00624A20 mov edx, [esp+0x34]
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 00624A24 movss xmm0, dword ptr [esp+0x44]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 00624A2A addss xmm0, [esp+0x2C]
        W32(c.esp + 0x48u, c.eax);  // 00624A30 mov [esp+0x48], eax
        c.eax = R32(c.esp + 0x38u);  // 00624A34 mov eax, [esp+0x38]
        LoadSS(c, 1, R32(c.esp + 0x48u));  // 00624A38 movss xmm1, dword ptr [esp+0x48]
        c.esp = c.esp + 0x8u;  // 00624A3E add esp, 0x08
        c.ecx = c.esp;  // 00624A41 mov ecx, esp
        W32(c.ecx, c.edx);  // 00624A43 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 00624A45 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.eax);  // 00624A49 mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x20u);  // 00624A4C mov eax, [esp+0x20]
        Push(c, c.eax);  // 00624A50 push eax
        W32(c.ecx + 0x8u, c.edx);  // 00624A51 mov [ecx+0x08], edx
        c.esp = c.esp - 0xCu;  // 00624A54 sub esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00624A57 movss [esp+0x48], xmm2
        c.edx = R32(c.esp + 0x48u);  // 00624A5D mov edx, [esp+0x48]
        c.ecx = c.esp;  // 00624A61 mov ecx, esp
        W32(c.ecx, c.edx);  // 00624A63 mov [ecx], edx
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00624A65 movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 00624A6B mov eax, [esp+0x4C]
        W32(c.ecx + 0x4u, c.eax);  // 00624A6F mov [ecx+0x04], eax
        Push(c, c.ecx);  // 00624A72 push ecx
        W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00624A73 movss [esp+0x54], xmm1
        c.edx = R32(c.esp + 0x54u);  // 00624A79 mov edx, [esp+0x54]
        c.eax = c.esp;  // 00624A7D mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 00624A7F mov [ecx+0x08], edx
        W32(c.esp + 0x38u, c.esp);  // 00624A82 mov [esp+0x38], esp
        W32(c.eax, c.ebp);  // 00624A86 mov [eax], ebp
        CallAt(c, 0x006068A0, 0x00624A8D);  // 00624A88 call 0x006068A0
        c.esp = c.esp + 0x24u;  // 00624A8D add esp, 0x24
    }
    c.ebx = R32(c.esp + 0x18u);  // 00624A90 mov ebx, [esp+0x18]
    c.eax = 0u;  // 00624A94 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(0x1Eu)) ? 1u : 0u);  // 00624A99 setnle al
    if (c.eax != 0) {  // 00624A9E jz 0x00624BC4
        c.edi = R32(c.esp + 0x60u);  // 00624AA4 mov edi, [esp+0x60]
        Push(c, c.edi);  // 00624AA8 push edi
        CallAt(c, R32(0x92250Cu), 0x00624AAF);  // 00624AA9 call [0x0092250C]
        Push(c, 0x43340000u);  // 00624AAF push 0x43340000
        CallAt(c, R32(0x922230u), 0x00624ABA);  // 00624AB4 call [0x00922230]
        FstpF(c, c.esp + 0x20u);  // 00624ABA fstp [esp+0x20]
        Push(c, 0x42200000u);  // 00624ABE push 0x42200000
        CallAt(c, R32(0x922230u), 0x00624AC9);  // 00624AC3 call [0x00922230]
        FstpF(c, c.esp + 0x6Cu);  // 00624AC9 fstp [esp+0x6C]
        Push(c, 0x43340000u);  // 00624ACD push 0x43340000
        CallAt(c, R32(0x922230u), 0x00624AD8);  // 00624AD2 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00624AD8 fsub [0x0083EB64]
        x87_push(c, double(F(c.esp + 0x70u)));  // 00624ADE fld [esp+0x70]
        c.esp = c.esp + 0xCu;  // 00624AE2 add esp, 0x0C
        { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00624AE5 fadd [0x0083EB5C]
        c.eax = c.esp;  // 00624AEB mov eax, esp
        W32(c.esp + 0x64u, c.esp);  // 00624AED mov [esp+0x64], esp
        Push(c, c.esi);  // 00624AF1 push esi
        FstpF(c, c.esp + 0x24u);  // 00624AF2 fstp [esp+0x24]
        W8(c.eax, uint8_t(0x0u));  // 00624AF6 mov byte ptr [eax], 0x00
        x87_push(c, double(F(c.esp + 0x20u)));  // 00624AF9 fld [esp+0x20]
        { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00624AFD fsub [0x0083EB64]
        FstpF(c, c.esp + 0x28u);  // 00624B03 fstp [esp+0x28]
        FstpF(c, c.esp + 0x2Cu);  // 00624B07 fstp [esp+0x2C]
        CallAt(c, R32(0x922B38u), 0x00624B11);  // 00624B0B call [0x00922B38]
        { uint32_t ea = (uint32_t)(0x83EC18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00624B11 fmul [0x0083EC18]
        Push(c, 0x41A00000u);  // 00624B17 push 0x41A00000
        Push(c, 0x40A00000u);  // 00624B1C push 0x40A00000
        FstpF(c, c.esp + 0x28u);  // 00624B21 fstp [esp+0x28]
        CallAt(c, R32(0x922238u), 0x00624B2B);  // 00624B25 call [0x00922238]
        c.eax = c.esp + 0x44u;  // 00624B2B lea eax, [esp+0x44]
        Push(c, c.esi);  // 00624B2F push esi
        FstpF(c, c.esp + 0x74u);  // 00624B30 fstp [esp+0x74]
        Push(c, c.eax);  // 00624B34 push eax
        CallAt(c, R32(0x922BA0u), 0x00624B3B);  // 00624B35 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00624B3B mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00624B3D mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00624B40 mov eax, [eax+0x08]
        W32(c.esp + 0x40u, c.ecx);  // 00624B43 mov [esp+0x40], ecx
        LoadSS(c, 2, R32(c.esp + 0x40u));  // 00624B47 movss xmm2, dword ptr [esp+0x40]
        W32(c.esp + 0x44u, c.edx);  // 00624B4D mov [esp+0x44], edx
        c.edx = R32(c.esp + 0x34u);  // 00624B51 mov edx, [esp+0x34]
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 00624B55 movss xmm0, dword ptr [esp+0x44]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x78u);  // 00624B5B subss xmm0, [esp+0x78]
        W32(c.esp + 0x48u, c.eax);  // 00624B61 mov [esp+0x48], eax
        c.eax = R32(c.esp + 0x38u);  // 00624B65 mov eax, [esp+0x38]
        LoadSS(c, 1, R32(c.esp + 0x48u));  // 00624B69 movss xmm1, dword ptr [esp+0x48]
        c.esp = c.esp + 0x8u;  // 00624B6F add esp, 0x08
        c.ecx = c.esp;  // 00624B72 mov ecx, esp
        W32(c.ecx, c.edx);  // 00624B74 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 00624B76 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.eax);  // 00624B7A mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x28u);  // 00624B7D mov eax, [esp+0x28]
        Push(c, c.eax);  // 00624B81 push eax
        W32(c.ecx + 0x8u, c.edx);  // 00624B82 mov [ecx+0x08], edx
        c.esp = c.esp - 0xCu;  // 00624B85 sub esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00624B88 movss [esp+0x48], xmm2
        c.edx = R32(c.esp + 0x48u);  // 00624B8E mov edx, [esp+0x48]
        c.ecx = c.esp;  // 00624B92 mov ecx, esp
        W32(c.ecx, c.edx);  // 00624B94 mov [ecx], edx
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00624B96 movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 00624B9C mov eax, [esp+0x4C]
        W32(c.ecx + 0x4u, c.eax);  // 00624BA0 mov [ecx+0x04], eax
        Push(c, c.ecx);  // 00624BA3 push ecx
        W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00624BA4 movss [esp+0x54], xmm1
        c.edx = R32(c.esp + 0x54u);  // 00624BAA mov edx, [esp+0x54]
        c.eax = c.esp;  // 00624BAE mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 00624BB0 mov [ecx+0x08], edx
        W32(c.esp + 0x84u, c.esp);  // 00624BB3 mov [esp+0x84], esp
        W32(c.eax, c.edi);  // 00624BBA mov [eax], edi
        CallAt(c, 0x006068A0, 0x00624BC1);  // 00624BBC call 0x006068A0
        c.esp = c.esp + 0x24u;  // 00624BC1 add esp, 0x24
    }
    c.eax = 0u;  // 00624BC4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(0x32u)) ? 1u : 0u);  // 00624BC9 setnle al
    if (c.eax != 0) {  // 00624BCE jz 0x00624CEE
        c.edi = R32(c.esp + 0x5Cu);  // 00624BD4 mov edi, [esp+0x5C]
        Push(c, c.edi);  // 00624BD8 push edi
        CallAt(c, R32(0x92250Cu), 0x00624BDF);  // 00624BD9 call [0x0092250C]
        Push(c, 0x41F00000u);  // 00624BDF push 0x41F00000
        CallAt(c, R32(0x922230u), 0x00624BEA);  // 00624BE4 call [0x00922230]
        FstpF(c, c.esp + 0x64u);  // 00624BEA fstp [esp+0x64]
        Push(c, 0x41200000u);  // 00624BEE push 0x41200000
        CallAt(c, R32(0x922230u), 0x00624BF9);  // 00624BF3 call [0x00922230]
        FstpF(c, c.esp + 0x6Cu);  // 00624BF9 fstp [esp+0x6C]
        Push(c, 0x43340000u);  // 00624BFD push 0x43340000
        CallAt(c, R32(0x922230u), 0x00624C08);  // 00624C02 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00624C08 fsub [0x0083EB64]
        x87_push(c, double(F(c.esp + 0x70u)));  // 00624C0E fld [esp+0x70]
        c.esp = c.esp + 0xCu;  // 00624C12 add esp, 0x0C
        { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00624C15 fadd [0x0083ECE8]
        c.eax = c.esp;  // 00624C1B mov eax, esp
        W32(c.esp + 0x64u, c.esp);  // 00624C1D mov [esp+0x64], esp
        Push(c, c.esi);  // 00624C21 push esi
        FstpF(c, c.esp + 0x24u);  // 00624C22 fstp [esp+0x24]
        W8(c.eax, uint8_t(0x1u));  // 00624C26 mov byte ptr [eax], 0x01
        x87_push(c, double(F(c.esp + 0x64u)));  // 00624C29 fld [esp+0x64]
        { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00624C2D fsub [0x0083EF10]
        FstpF(c, c.esp + 0x28u);  // 00624C33 fstp [esp+0x28]
        FstpF(c, c.esp + 0x2Cu);  // 00624C37 fstp [esp+0x2C]
        CallAt(c, R32(0x922B38u), 0x00624C41);  // 00624C3B call [0x00922B38]
        Push(c, 0x40A00000u);  // 00624C41 push 0x40A00000
        FstpF(c, c.esp + 0x68u);  // 00624C46 fstp [esp+0x68]
        Push(c, 0x3DCCCCCDu);  // 00624C4A push 0x3DCCCCCD
        CallAt(c, R32(0x922238u), 0x00624C55);  // 00624C4F call [0x00922238]
        c.eax = c.esp + 0x50u;  // 00624C55 lea eax, [esp+0x50]
        Push(c, c.esi);  // 00624C59 push esi
        FstpF(c, c.esp + 0x74u);  // 00624C5A fstp [esp+0x74]
        Push(c, c.eax);  // 00624C5E push eax
        CallAt(c, R32(0x922BA0u), 0x00624C65);  // 00624C5F call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00624C65 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00624C67 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00624C6A mov eax, [eax+0x08]
        W32(c.esp + 0x40u, c.ecx);  // 00624C6D mov [esp+0x40], ecx
        LoadSS(c, 2, R32(c.esp + 0x40u));  // 00624C71 movss xmm2, dword ptr [esp+0x40]
        W32(c.esp + 0x44u, c.edx);  // 00624C77 mov [esp+0x44], edx
        c.edx = R32(c.esp + 0x34u);  // 00624C7B mov edx, [esp+0x34]
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 00624C7F movss xmm0, dword ptr [esp+0x44]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x78u);  // 00624C85 subss xmm0, [esp+0x78]
        W32(c.esp + 0x48u, c.eax);  // 00624C8B mov [esp+0x48], eax
        c.eax = R32(c.esp + 0x38u);  // 00624C8F mov eax, [esp+0x38]
        LoadSS(c, 1, R32(c.esp + 0x48u));  // 00624C93 movss xmm1, dword ptr [esp+0x48]
        c.esp = c.esp + 0x8u;  // 00624C99 add esp, 0x08
        c.ecx = c.esp;  // 00624C9C mov ecx, esp
        W32(c.ecx, c.edx);  // 00624C9E mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 00624CA0 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.eax);  // 00624CA4 mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x6Cu);  // 00624CA7 mov eax, [esp+0x6C]
        Push(c, c.eax);  // 00624CAB push eax
        W32(c.ecx + 0x8u, c.edx);  // 00624CAC mov [ecx+0x08], edx
        c.esp = c.esp - 0xCu;  // 00624CAF sub esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00624CB2 movss [esp+0x48], xmm2
        c.edx = R32(c.esp + 0x48u);  // 00624CB8 mov edx, [esp+0x48]
        c.ecx = c.esp;  // 00624CBC mov ecx, esp
        W32(c.ecx, c.edx);  // 00624CBE mov [ecx], edx
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00624CC0 movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 00624CC6 mov eax, [esp+0x4C]
        W32(c.ecx + 0x4u, c.eax);  // 00624CCA mov [ecx+0x04], eax
        Push(c, c.ecx);  // 00624CCD push ecx
        W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00624CCE movss [esp+0x54], xmm1
        c.edx = R32(c.esp + 0x54u);  // 00624CD4 mov edx, [esp+0x54]
        c.eax = c.esp;  // 00624CD8 mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 00624CDA mov [ecx+0x08], edx
        W32(c.esp + 0x84u, c.esp);  // 00624CDD mov [esp+0x84], esp
        W32(c.eax, c.edi);  // 00624CE4 mov [eax], edi
        CallAt(c, 0x006068A0, 0x00624CEB);  // 00624CE6 call 0x006068A0
        c.esp = c.esp + 0x24u;  // 00624CEB add esp, 0x24
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00624CEE mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00624CF2 pop edi
    c.esi = Pop(c);  // 00624CF3 pop esi
    c.ebp = Pop(c);  // 00624CF4 pop ebp
    W32(c.fs_base, c.ecx);  // 00624CF5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00624CFC pop ebx
    c.esp = c.esp + 0x48u;  // 00624CFD add esp, 0x48
    return Ret(c);  // 00624D00 ret
}

// BroLvl_piano_lupo__event3_wave2_Wait_629980 (00629980): the texts ev3_wave2_start, piano_lupo::event3_wave2, SQD_BLO_TAC_10_SpreadOut, JM1, event3_wave2 end, event3_wave2, event3_wave2b, event3_wave2mg, SQD_DEN_SIT_07_Machinegun, BG_PIANO_EXT_2, PIA_E03L03_HAW_DontLetEmF, BAN_BLO_Ievenimpressmys, BAN_BLO_HAW_Onyourleft, BAN_DEN_BLO_Cantyouhit, BAN_BLO_DEN_HaDidjasee, SQD_BLO_TAC_05_FireAndMan, SQD_BLO_ALC_06_Clea, SQD_DEN_ALC_01_AllClearSa; calls ScriptString_FromText, Scr_HashName, ScriptString_Release, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO, Scr_Wait, BroScr_MusicStopThenPlay, Scr_StartThread_ent_str_f_PROLOGUE; the script interface's 0x9221C4, 0x9221C0, 0x9221A4, 0x92220C, 0x922570, 0x922D54, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo__event3_wave2_Wait_629980(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00629980 push 0xFFFFFFFF
    Push(c, 0x3557B3u);  // 00629982 push 0x3557B3
    c.eax = R32(c.fs_base);  // 00629987 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062998D push eax
    W32(c.fs_base, c.esp);  // 0062998E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00629995 sub esp, 0x20
    Push(c, c.ebx);  // 00629998 push ebx
    Push(c, c.ebp);  // 00629999 push ebp
    Push(c, c.esi);  // 0062999A push esi
    Push(c, c.edi);  // 0062999B push edi
    Push(c, 0x810C50u);  // 0062999C push 0x810C50
    c.ecx = c.esp + 0x14u;  // 006299A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006299AA);  // 006299A5 call 0x0011EB50
    c.ebx = 0u;  // 006299AA xor ebx, ebx
    Push(c, c.ebx);  // 006299AC push ebx
    Push(c, c.ebx);  // 006299AD push ebx
    Push(c, c.ebx);  // 006299AE push ebx
    c.eax = c.esp + 0x1Cu;  // 006299AF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006299B3 push 0xD786B4C
    Push(c, c.eax);  // 006299B8 push eax
    W32(c.esp + 0x4Cu, c.ebx);  // 006299B9 mov [esp+0x4C], ebx
    CallAt(c, R32(0x9221C4u), 0x006299C3);  // 006299BD call [0x009221C4]
    c.ecx = c.esp + 0x3Cu;  // 006299C3 lea ecx, [esp+0x3C]
    Push(c, 0x810C34u);  // 006299C7 push 0x810C34
    Push(c, c.ecx);  // 006299CC push ecx
    c.esi = c.eax;  // 006299CD mov esi, eax
    CallAt(c, 0x0011D890, 0x006299D4);  // 006299CF call 0x0011D890
    c.eax = R32(c.eax);  // 006299D4 mov eax, [eax]
    Push(c, c.eax);  // 006299D6 push eax
    Push(c, 0xE2A210CFu);  // 006299D7 push 0xE2A210CF
    Push(c, c.esi);  // 006299DC push esi
    CallAt(c, R32(0x9221C0u), 0x006299E3);  // 006299DD call [0x009221C0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006299E3 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 006299E6 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 006299E9 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 006299ED mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006299F6);  // 006299F1 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006299F6 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 006299FD jz 0x00629A04
        c.eax = c.eax + 0x4u;  // 006299FF add eax, 0x04
        goto loc_00629A06;  // 00629A02 jmp 0x00629A06
    }
    c.eax = 0u;  // 00629A04 xor eax, eax
loc_00629A06:
    c.eax = R32(c.eax);  // 00629A06 mov eax, [eax]
    Push(c, 0xCFB85D70u);  // 00629A08 push 0xCFB85D70
    Push(c, c.eax);  // 00629A0D push eax
    CallAt(c, R32(0x9221A4u), 0x00629A14);  // 00629A0E call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00629A14 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00629A19 add esp, 0x08
    if (c.eax != c.ebx) {  // 00629A1E jz 0x00629A25
        c.eax = c.eax + 0x4u;  // 00629A20 add eax, 0x04
        goto loc_00629A27;  // 00629A23 jmp 0x00629A27
    }
    c.eax = 0u;  // 00629A25 xor eax, eax
loc_00629A27:
    c.eax = R32(c.eax);  // 00629A27 mov eax, [eax]
    Push(c, 0xD70E427Fu);  // 00629A29 push 0xD70E427F
    Push(c, c.eax);  // 00629A2E push eax
    CallAt(c, R32(0x9221A4u), 0x00629A35);  // 00629A2F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00629A35 add esp, 0x08
    Push(c, 0x7F57D4u);  // 00629A38 push 0x7F57D4
    c.ecx = c.esp + 0x14u;  // 00629A3D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00629A46);  // 00629A41 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00629A46 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00629A4C mov eax, [edx+0x880]
    Push(c, c.ebx);  // 00629A52 push ebx
    Push(c, c.ebx);  // 00629A53 push ebx
    c.ecx = c.esp + 0x18u;  // 00629A54 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00629A58 push ecx
    c.ebp = 0x1u;  // 00629A59 mov ebp, 0x01
    Push(c, c.eax);  // 00629A5E push eax
    W32(c.esp + 0x48u, c.ebp);  // 00629A5F mov [esp+0x48], ebp
    CallAt(c, R32(0x92220Cu), 0x00629A69);  // 00629A63 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00629A69 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00629A6C lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00629A70 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629A79);  // 00629A74 call 0x0011D640
    Push(c, 0x80E708u);  // 00629A79 push 0x80E708
    c.ecx = c.esp + 0x14u;  // 00629A7E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00629A87);  // 00629A82 call 0x0011EB50
    Push(c, c.ebx);  // 00629A87 push ebx
    Push(c, c.ebx);  // 00629A88 push ebx
    Push(c, c.ebx);  // 00629A89 push ebx
    c.edx = c.esp + 0x1Cu;  // 00629A8A lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00629A8E push 0xD786B4C
    Push(c, c.edx);  // 00629A93 push edx
    W32(c.esp + 0x4Cu, 0x2u);  // 00629A94 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00629AA2);  // 00629A9C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00629AA2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00629AA5 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00629AA9 mov edi, eax
    W32(c.esp + 0x38u, c.esi);  // 00629AAB mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629AB4);  // 00629AAF call 0x0011D640
    Push(c, c.edi);  // 00629AB4 push edi
    CallAt(c, R32(0x922570u), 0x00629ABB);  // 00629AB5 call [0x00922570]
    c.eax = R32(0x921F04u);  // 00629ABB mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 00629AC0 mov ecx, [eax+0x880]
    Push(c, c.ebx);  // 00629AC6 push ebx
    Push(c, c.ecx);  // 00629AC7 push ecx
    CallAt(c, R32(0x922D54u), 0x00629ACE);  // 00629AC8 call [0x00922D54]
    c.edx = R32(0x921F04u);  // 00629ACE mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00629AD4 mov eax, [edx+0x854]
    Push(c, c.ebx);  // 00629ADA push ebx
    Push(c, c.eax);  // 00629ADB push eax
    CallAt(c, R32(0x922D54u), 0x00629AE2);  // 00629ADC call [0x00922D54]
    c.ecx = R32(0x921F04u);  // 00629AE2 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 00629AE8 mov edx, [ecx+0x960]
    Push(c, c.ebx);  // 00629AEE push ebx
    Push(c, c.edx);  // 00629AEF push edx
    CallAt(c, R32(0x922D54u), 0x00629AF6);  // 00629AF0 call [0x00922D54]
    c.eax = R32(0x921F04u);  // 00629AF6 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00629AFB mov ecx, [eax+0x8B8]
    Push(c, c.ebx);  // 00629B01 push ebx
    Push(c, c.ecx);  // 00629B02 push ecx
    CallAt(c, R32(0x922D54u), 0x00629B09);  // 00629B03 call [0x00922D54]
    c.eax = R32(0x921F04u);  // 00629B09 mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 00629B0E add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x10u, 0x60BAE0u);  // 00629B13 mov dword ptr [esp+0x10], 0x60BAE0
    if (ua != ub) {  // 00629B1B jz 0x00629B20
        c.ebx = c.eax + 0x4u;  // 00629B1D lea ebx, [eax+0x04]
    }
    Push(c, 0x80E710u);  // 00629B20 push 0x80E710
    c.ecx = c.esp + 0x2Cu;  // 00629B25 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00629B2E);  // 00629B29 call 0x0011EB50
    c.edi = c.eax;  // 00629B2E mov edi, eax
    Push(c, 0x810C24u);  // 00629B30 push 0x810C24
    c.ecx = c.esp + 0x28u;  // 00629B35 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, 0x3u);  // 00629B39 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011EB50, 0x00629B46);  // 00629B41 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 00629B46 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x10u;  // 00629B4E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00629B52 push edx
    c.ecx = c.esp + 0x1Cu;  // 00629B53 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00629B57 push ecx
    Push(c, c.edi);  // 00629B58 push edi
    c.edx = c.esp + 0x28u;  // 00629B59 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00629B5D push edx
    c.edx = R32(c.ebx);  // 00629B5E mov edx, [ebx]
    c.ecx = c.esp + 0x30u;  // 00629B60 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00629B64 push ecx
    Push(c, c.eax);  // 00629B65 push eax
    Push(c, c.ecx);  // 00629B66 push ecx
    c.eax = c.esp;  // 00629B67 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00629B69 mov [esp+0x48], esp
    Push(c, 0x14C5A0u);  // 00629B6D push 0x14C5A0
    Push(c, 0x0u);  // 00629B72 push 0x00
    Push(c, 0x0u);  // 00629B74 push 0x00
    Push(c, 0x0u);  // 00629B76 push 0x00
    Push(c, 0x0u);  // 00629B78 push 0x00
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 00629B7A mov byte ptr [esp+0x68], 0x04
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00629B7F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, 0x2u);  // 00629B85 mov dword ptr [esp+0x4C], 0x02
    W32(c.esp + 0x50u, c.ebp);  // 00629B8D mov [esp+0x50], ebp
    W32(c.eax, c.edx);  // 00629B91 mov [eax], edx
    CallAt(c, 0x00660320, 0x00629B98);  // 00629B93 call 0x00660320
    c.esp = c.esp + 0x30u;  // 00629B98 add esp, 0x30
    c.ecx = c.esp + 0x24u;  // 00629B9B lea ecx, [esp+0x24]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00629B9F mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x00629BA9);  // 00629BA4 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00629BA9 lea ecx, [esp+0x28]
    W32(c.esp + 0x38u, c.esi);  // 00629BAD mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629BB6);  // 00629BB1 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00629BB6 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00629BBD jz 0x00629BC4
        c.ebx = c.eax + 0x4u;  // 00629BBF lea ebx, [eax+0x04]
        goto loc_00629BC6;  // 00629BC2 jmp 0x00629BC6
    }
    c.ebx = 0u;  // 00629BC4 xor ebx, ebx
loc_00629BC6:
    Push(c, 0x80E710u);  // 00629BC6 push 0x80E710
    c.ecx = c.esp + 0x1Cu;  // 00629BCB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00629BD4);  // 00629BCF call 0x0011EB50
    c.edi = c.eax;  // 00629BD4 mov edi, eax
    Push(c, 0x810C14u);  // 00629BD6 push 0x810C14
    c.ecx = c.esp + 0x20u;  // 00629BDB lea ecx, [esp+0x20]
    W32(c.esp + 0x3Cu, 0x5u);  // 00629BDF mov dword ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011EB50, 0x00629BEC);  // 00629BE7 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 00629BEC movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x10u;  // 00629BF4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00629BF8 push ecx
    c.edx = c.esp + 0x2Cu;  // 00629BF9 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00629BFD push edx
    Push(c, c.edi);  // 00629BFE push edi
    c.ecx = c.esp + 0x30u;  // 00629BFF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00629C03 push ecx
    c.edx = c.esp + 0x30u;  // 00629C04 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00629C08 push edx
    Push(c, c.eax);  // 00629C09 push eax
    Push(c, c.ecx);  // 00629C0A push ecx
    c.ecx = R32(c.ebx);  // 00629C0B mov ecx, [ebx]
    c.eax = c.esp;  // 00629C0D mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00629C0F mov [esp+0x48], esp
    Push(c, 0x14C5A0u);  // 00629C13 push 0x14C5A0
    Push(c, 0x0u);  // 00629C18 push 0x00
    Push(c, 0x0u);  // 00629C1A push 0x00
    Push(c, 0x0u);  // 00629C1C push 0x00
    Push(c, 0x0u);  // 00629C1E push 0x00
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 00629C20 mov byte ptr [esp+0x68], 0x06
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00629C25 movss [esp+0x58], xmm0
    W32(c.esp + 0x54u, 0x3u);  // 00629C2B mov dword ptr [esp+0x54], 0x03
    W32(c.esp + 0x50u, c.ebp);  // 00629C33 mov [esp+0x50], ebp
    W32(c.eax, c.ecx);  // 00629C37 mov [eax], ecx
    CallAt(c, 0x00660320, 0x00629C3E);  // 00629C39 call 0x00660320
    c.esp = c.esp + 0x30u;  // 00629C3E add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 00629C41 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 00629C45 mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011D640, 0x00629C4F);  // 00629C4A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00629C4F lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.esi);  // 00629C53 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629C5C);  // 00629C57 call 0x0011D640
    c.ebx = R32(0x921F04u);  // 00629C5C mov ebx, [0x00921F04]
    if (c.ebx != 0) {  // 00629C64 jz 0x00629C6B
        c.ebx = c.ebx + 0x4u;  // 00629C66 add ebx, 0x04
        goto loc_00629C6D;  // 00629C69 jmp 0x00629C6D
    }
    c.ebx = 0u;  // 00629C6B xor ebx, ebx
loc_00629C6D:
    Push(c, 0x80E710u);  // 00629C6D push 0x80E710
    c.ecx = c.esp + 0x1Cu;  // 00629C72 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00629C7B);  // 00629C76 call 0x0011EB50
    c.edi = c.eax;  // 00629C7B mov edi, eax
    Push(c, 0x810C04u);  // 00629C7D push 0x810C04
    c.ecx = c.esp + 0x20u;  // 00629C82 lea ecx, [esp+0x20]
    W32(c.esp + 0x3Cu, 0x7u);  // 00629C86 mov dword ptr [esp+0x3C], 0x07
    CallAt(c, 0x0011EB50, 0x00629C93);  // 00629C8E call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00629C93 movss xmm0, dword ptr [0x0083EB5C]
    c.edx = c.esp + 0x10u;  // 00629C9B lea edx, [esp+0x10]
    Push(c, c.edx);  // 00629C9F push edx
    c.ecx = c.esp + 0x2Cu;  // 00629CA0 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00629CA4 push ecx
    Push(c, c.edi);  // 00629CA5 push edi
    c.edx = c.esp + 0x30u;  // 00629CA6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00629CAA push edx
    c.edx = R32(c.ebx);  // 00629CAB mov edx, [ebx]
    c.ecx = c.esp + 0x30u;  // 00629CAD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00629CB1 push ecx
    Push(c, c.eax);  // 00629CB2 push eax
    Push(c, c.ecx);  // 00629CB3 push ecx
    c.eax = c.esp;  // 00629CB4 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00629CB6 mov [esp+0x48], esp
    Push(c, 0x14C5A0u);  // 00629CBA push 0x14C5A0
    Push(c, 0x0u);  // 00629CBF push 0x00
    Push(c, 0x0u);  // 00629CC1 push 0x00
    Push(c, 0x0u);  // 00629CC3 push 0x00
    Push(c, 0x0u);  // 00629CC5 push 0x00
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 00629CC7 mov byte ptr [esp+0x68], 0x08
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00629CCC movss [esp+0x58], xmm0
    W32(c.esp + 0x54u, c.ebp);  // 00629CD2 mov [esp+0x54], ebp
    W32(c.esp + 0x50u, c.ebp);  // 00629CD6 mov [esp+0x50], ebp
    W32(c.eax, c.edx);  // 00629CDA mov [eax], edx
    CallAt(c, 0x00660320, 0x00629CE1);  // 00629CDC call 0x00660320
    c.esp = c.esp + 0x30u;  // 00629CE1 add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 00629CE4 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 00629CE8 mov byte ptr [esp+0x38], 0x07
    CallAt(c, 0x0011D640, 0x00629CF2);  // 00629CED call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00629CF2 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.esi);  // 00629CF6 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629CFF);  // 00629CFA call 0x0011D640
    Push(c, 0x40A00000u);  // 00629CFF push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00629D09);  // 00629D04 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00629D09 add esp, 0x04
    Push(c, 0x810BE8u);  // 00629D0C push 0x810BE8
    c.ecx = c.esp + 0x14u;  // 00629D11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00629D1A);  // 00629D15 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00629D1A mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 00629D1F mov eax, [eax+0x880]
    Push(c, 0x0u);  // 00629D25 push 0x00
    Push(c, 0x0u);  // 00629D27 push 0x00
    c.ecx = c.esp + 0x18u;  // 00629D29 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00629D2D push ecx
    Push(c, c.eax);  // 00629D2E push eax
    W32(c.esp + 0x48u, 0x9u);  // 00629D2F mov dword ptr [esp+0x48], 0x09
    CallAt(c, R32(0x92220Cu), 0x00629D3D);  // 00629D37 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00629D3D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00629D40 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00629D44 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629D4D);  // 00629D48 call 0x0011D640
    Push(c, 0x40A00000u);  // 00629D4D push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00629D57);  // 00629D52 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00629D57 add esp, 0x04
    Push(c, 0x80DE50u);  // 00629D5A push 0x80DE50
    c.ecx = c.esp + 0x14u;  // 00629D5F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00629D68);  // 00629D63 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00629D68 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00629D6C push edx
    W32(c.esp + 0x3Cu, 0xAu);  // 00629D6D mov dword ptr [esp+0x3C], 0x0A
    CallAt(c, 0x00182650, 0x00629D7A);  // 00629D75 call 0x00182650
    c.esp = c.esp + 0x4u;  // 00629D7A add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00629D7D lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00629D81 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629D8A);  // 00629D85 call 0x0011D640
    Push(c, 0x810BCCu);  // 00629D8A push 0x810BCC
    c.ecx = c.esp + 0x14u;  // 00629D8F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00629D98);  // 00629D93 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00629D98 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 00629D9D mov eax, [eax+0x880]
    Push(c, 0x0u);  // 00629DA3 push 0x00
    Push(c, 0x0u);  // 00629DA5 push 0x00
    c.ecx = c.esp + 0x18u;  // 00629DA7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00629DAB push ecx
    Push(c, c.eax);  // 00629DAC push eax
    W32(c.esp + 0x48u, 0xBu);  // 00629DAD mov dword ptr [esp+0x48], 0x0B
    CallAt(c, R32(0x92220Cu), 0x00629DBB);  // 00629DB5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00629DBB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00629DBE lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00629DC2 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629DCB);  // 00629DC6 call 0x0011D640
    Push(c, 0x40A00000u);  // 00629DCB push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00629DD5);  // 00629DD0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00629DD5 add esp, 0x04
    Push(c, 0x810BB4u);  // 00629DD8 push 0x810BB4
    c.ecx = c.esp + 0x14u;  // 00629DDD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00629DE6);  // 00629DE1 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00629DE6 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00629DEC mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00629DF2 push 0x00
    Push(c, 0x0u);  // 00629DF4 push 0x00
    c.ecx = c.esp + 0x18u;  // 00629DF6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00629DFA push ecx
    Push(c, c.eax);  // 00629DFB push eax
    W32(c.esp + 0x48u, 0xCu);  // 00629DFC mov dword ptr [esp+0x48], 0x0C
    CallAt(c, R32(0x92220Cu), 0x00629E0A);  // 00629E04 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00629E0A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00629E0D lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00629E11 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629E1A);  // 00629E15 call 0x0011D640
    Push(c, 0x40A00000u);  // 00629E1A push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00629E24);  // 00629E1F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00629E24 add esp, 0x04
    Push(c, 0x810B9Cu);  // 00629E27 push 0x810B9C
    c.ecx = c.esp + 0x14u;  // 00629E2C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00629E35);  // 00629E30 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00629E35 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00629E3B mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00629E41 push 0x00
    Push(c, 0x0u);  // 00629E43 push 0x00
    c.ecx = c.esp + 0x18u;  // 00629E45 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00629E49 push ecx
    Push(c, c.eax);  // 00629E4A push eax
    W32(c.esp + 0x48u, 0xDu);  // 00629E4B mov dword ptr [esp+0x48], 0x0D
    CallAt(c, R32(0x92220Cu), 0x00629E59);  // 00629E53 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00629E59 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00629E5C lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00629E60 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629E69);  // 00629E64 call 0x0011D640
    Push(c, 0x41200000u);  // 00629E69 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00629E73);  // 00629E6E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00629E73 add esp, 0x04
    Push(c, 0x810B84u);  // 00629E76 push 0x810B84
    c.ecx = c.esp + 0x14u;  // 00629E7B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00629E84);  // 00629E7F call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00629E84 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00629E8A mov eax, [edx+0x960]
    Push(c, 0x0u);  // 00629E90 push 0x00
    Push(c, 0x0u);  // 00629E92 push 0x00
    c.ecx = c.esp + 0x18u;  // 00629E94 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00629E98 push ecx
    Push(c, c.eax);  // 00629E99 push eax
    W32(c.esp + 0x48u, 0xEu);  // 00629E9A mov dword ptr [esp+0x48], 0x0E
    CallAt(c, R32(0x92220Cu), 0x00629EA8);  // 00629EA2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00629EA8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00629EAB lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00629EAF mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629EB8);  // 00629EB3 call 0x0011D640
    Push(c, 0x40A00000u);  // 00629EB8 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00629EC2);  // 00629EBD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00629EC2 add esp, 0x04
    Push(c, 0x80A6F0u);  // 00629EC5 push 0x80A6F0
    c.ecx = c.esp + 0x14u;  // 00629ECA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00629ED3);  // 00629ECE call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00629ED3 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00629ED9 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00629EDF push 0x00
    Push(c, 0x0u);  // 00629EE1 push 0x00
    c.ecx = c.esp + 0x18u;  // 00629EE3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00629EE7 push ecx
    Push(c, c.eax);  // 00629EE8 push eax
    W32(c.esp + 0x48u, 0xFu);  // 00629EE9 mov dword ptr [esp+0x48], 0x0F
    CallAt(c, R32(0x92220Cu), 0x00629EF7);  // 00629EF1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00629EF7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00629EFA lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00629EFE mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629F07);  // 00629F02 call 0x0011D640
    Push(c, 0x40A00000u);  // 00629F07 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00629F11);  // 00629F0C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00629F11 add esp, 0x04
    Push(c, 0x7F5828u);  // 00629F14 push 0x7F5828
    c.ecx = c.esp + 0x14u;  // 00629F19 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00629F22);  // 00629F1D call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00629F22 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00629F28 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00629F2E push 0x00
    Push(c, 0x0u);  // 00629F30 push 0x00
    c.ecx = c.esp + 0x18u;  // 00629F32 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00629F36 push ecx
    Push(c, c.eax);  // 00629F37 push eax
    W32(c.esp + 0x48u, 0x10u);  // 00629F38 mov dword ptr [esp+0x48], 0x10
    CallAt(c, R32(0x92220Cu), 0x00629F46);  // 00629F40 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00629F46 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00629F49 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00629F4D mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629F56);  // 00629F51 call 0x0011D640
    Push(c, 0x41200000u);  // 00629F56 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00629F60);  // 00629F5B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00629F60 add esp, 0x04
    Push(c, 0x810B70u);  // 00629F63 push 0x810B70
    c.ecx = c.esp + 0x28u;  // 00629F68 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00629F71);  // 00629F6C call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00629F71 xorps xmm0, xmm0
    c.edx = c.esp + 0x28u;  // 00629F74 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00629F78 push edx
    Push(c, c.eax);  // 00629F79 push eax
    Push(c, c.ecx);  // 00629F7A push ecx
    c.ecx = R32(0x921F04u);  // 00629F7B mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x854u);  // 00629F81 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 00629F87 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00629F89 mov [esp+0x38], esp
    Push(c, 0x625AD0u);  // 00629F8D push 0x625AD0
    Push(c, 0x0u);  // 00629F92 push 0x00
    Push(c, 0x0u);  // 00629F94 push 0x00
    Push(c, 0x0u);  // 00629F96 push 0x00
    Push(c, 0x0u);  // 00629F98 push 0x00
    W32(c.esp + 0x58u, 0x11u);  // 00629F9A mov dword ptr [esp+0x58], 0x11
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00629FA2 movss [esp+0x48], xmm0
    W32(c.eax, c.edx);  // 00629FA8 mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00629FAF);  // 00629FAA call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00629FAF add esp, 0x20
    c.ecx = c.esp + 0x24u;  // 00629FB2 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.esi);  // 00629FB6 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00629FBF);  // 00629FBA call 0x0011D640
    Push(c, 0x80A620u);  // 00629FBF push 0x80A620
    c.ecx = c.esp + 0x28u;  // 00629FC4 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00629FCD);  // 00629FC8 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00629FCD mov edx, [0x00921F04]
    LoadSS(c, 0, R32(0x83EB20u));  // 00629FD3 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x28u;  // 00629FDB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00629FDF push ecx
    Push(c, c.eax);  // 00629FE0 push eax
    Push(c, c.ecx);  // 00629FE1 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 00629FE2 mov ecx, [edx+0x960]
    c.eax = c.esp;  // 00629FE8 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00629FEA mov [esp+0x38], esp
    Push(c, 0x625AD0u);  // 00629FEE push 0x625AD0
    Push(c, 0x0u);  // 00629FF3 push 0x00
    W32(c.esp + 0x4Cu, 0x12u);  // 00629FF5 mov dword ptr [esp+0x4C], 0x12
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00629FFD movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 0062A003 mov [eax], ecx
    Push(c, 0x0u);  // 0062A005 push 0x00
    Push(c, 0x0u);  // 0062A007 push 0x00
    Push(c, 0x0u);  // 0062A009 push 0x00
    CallAt(c, 0x0045AC20, 0x0062A010);  // 0062A00B call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0062A010 add esp, 0x20
    c.ecx = c.esp + 0x24u;  // 0062A013 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.esi);  // 0062A017 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0062A020);  // 0062A01B call 0x0011D640
    Push(c, 0x41200000u);  // 0062A020 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0062A02A);  // 0062A025 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0062A02A mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0062A02F add esp, 0x04
    if (c.eax != 0) {  // 0062A034 jz 0x0062A03B
        c.edi = c.eax + 0x4u;  // 0062A036 lea edi, [eax+0x04]
        goto loc_0062A03D;  // 0062A039 jmp 0x0062A03D
    }
    c.edi = 0u;  // 0062A03B xor edi, edi
loc_0062A03D:
    c.edx = c.esp + 0x2Cu;  // 0062A03D lea edx, [esp+0x2C]
    Push(c, 0x80E710u);  // 0062A041 push 0x80E710
    Push(c, c.edx);  // 0062A046 push edx
    CallAt(c, 0x0011D890, 0x0062A04C);  // 0062A047 call 0x0011D890
    c.eax = R32(c.eax);  // 0062A04C mov eax, [eax]
    c.ecx = R32(c.edi);  // 0062A04E mov ecx, [edi]
    Push(c, c.eax);  // 0062A050 push eax
    Push(c, c.ecx);  // 0062A051 push ecx
    CallAt(c, R32(0x9221A4u), 0x0062A058);  // 0062A052 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0062A058 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0062A05D add esp, 0x10
    if (c.eax != 0) {  // 0062A062 jz 0x0062A069
        c.eax = c.eax + 0x4u;  // 0062A064 add eax, 0x04
        goto loc_0062A06B;  // 0062A067 jmp 0x0062A06B
    }
    c.eax = 0u;  // 0062A069 xor eax, eax
loc_0062A06B:
    c.edi = R32(c.eax);  // 0062A06B mov edi, [eax]
    Push(c, 0xCu);  // 0062A06D push 0x0C
    CallAt(c, R32(0x922928u), 0x0062A075);  // 0062A06F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062A075 add esp, 0x04
    if (c.eax != 0) {  // 0062A07A jz 0x0062A08E
        W32(c.eax, 0x7F5BA0u);  // 0062A07C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61DB20u);  // 0062A082 mov dword ptr [eax+0x04], 0x61DB20
        W32(c.eax + 0x8u, c.edi);  // 0062A089 mov [eax+0x08], edi
        goto loc_0062A090;  // 0062A08C jmp 0x0062A090
    }
    c.eax = 0u;  // 0062A08E xor eax, eax
loc_0062A090:
    Push(c, 0x0u);  // 0062A090 push 0x00
    Push(c, c.eax);  // 0062A092 push eax
    Push(c, c.edi);  // 0062A093 push edi
    Push(c, 0x0u);  // 0062A094 push 0x00
    Push(c, 0x0u);  // 0062A096 push 0x00
    Push(c, 0x0u);  // 0062A098 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062A0A0);  // 0062A09A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062A0A0 add esp, 0x18
    Push(c, 0x810C50u);  // 0062A0A3 push 0x810C50
    c.ecx = c.esp + 0x18u;  // 0062A0A8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062A0B1);  // 0062A0AC call 0x0011EB50
    Push(c, 0x0u);  // 0062A0B1 push 0x00
    Push(c, 0x0u);  // 0062A0B3 push 0x00
    Push(c, 0x0u);  // 0062A0B5 push 0x00
    c.eax = c.esp + 0x20u;  // 0062A0B7 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0062A0BB push 0xD786B4C
    Push(c, c.eax);  // 0062A0C0 push eax
    W32(c.esp + 0x4Cu, 0x13u);  // 0062A0C1 mov dword ptr [esp+0x4C], 0x13
    CallAt(c, R32(0x9221C4u), 0x0062A0CF);  // 0062A0C9 call [0x009221C4]
    Push(c, 0xCu);  // 0062A0CF push 0x0C
    c.edi = c.eax;  // 0062A0D1 mov edi, eax
    CallAt(c, R32(0x922928u), 0x0062A0D9);  // 0062A0D3 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0062A0D9 add esp, 0x18
    if (c.eax != 0) {  // 0062A0DE jz 0x0062A0F2
        W32(c.eax, 0x7F5BA0u);  // 0062A0E0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0062A0E6 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.edi);  // 0062A0ED mov [eax+0x08], edi
        goto loc_0062A0F4;  // 0062A0F0 jmp 0x0062A0F4
    }
    c.eax = 0u;  // 0062A0F2 xor eax, eax
loc_0062A0F4:
    Push(c, 0x0u);  // 0062A0F4 push 0x00
    Push(c, c.eax);  // 0062A0F6 push eax
    Push(c, c.edi);  // 0062A0F7 push edi
    Push(c, 0x0u);  // 0062A0F8 push 0x00
    Push(c, 0x0u);  // 0062A0FA push 0x00
    Push(c, 0x0u);  // 0062A0FC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062A104);  // 0062A0FE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062A104 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0062A107 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.esi);  // 0062A10B mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0062A114);  // 0062A10F call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0062A114 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0062A118 pop edi
    c.esi = Pop(c);  // 0062A119 pop esi
    c.ebp = Pop(c);  // 0062A11A pop ebp
    W32(c.fs_base, c.ecx);  // 0062A11B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062A122 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0062A123 add esp, 0x2C
    return Ret(c);  // 0062A126 ret
}

// BroLvl_piano_lupo_Event6CampAi_WaitNotifyLoop_62C100 (0062C100): the texts event6_camp_ai, finished spawning, targetname, james, capt_james, wounded1, wounded2, wounded3, wounded4, wounded5, wounded6, ev6_delete_camp, trigger; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrWait_NotifyName, ScrHandle_GetString2C28, ScrHandle_GetString2B48, ScriptString_Equals, ScriptString_Copy, BroLvl_prologue_DynArray_At_Resize, Scr_StartThread_ent_ent_ent_PIANLUPO, Scr_Free; the script interface's 0x922520, 0x9221CC, 0x922928, 0x92216C, 0x922C44, 0x922B54, 0x9221C4, 0x9221A4, 0x922210, 0x922540; a loop; an SEH frame
void BroLvl_piano_lupo_Event6CampAi_WaitNotifyLoop_62C100(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062C100 push 0xFFFFFFFF
    Push(c, 0x3559D9u);  // 0062C102 push 0x3559D9
    c.eax = R32(c.fs_base);  // 0062C107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062C10D push eax
    W32(c.fs_base, c.esp);  // 0062C10E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0062C115 sub esp, 0x60
    Push(c, c.ebx);  // 0062C118 push ebx
    Push(c, c.ebp);  // 0062C119 push ebp
    c.ebp = 0u;  // 0062C11A xor ebp, ebp
    Push(c, c.esi);  // 0062C11C push esi
    c.ebx = 0u;  // 0062C11D xor ebx, ebx
    Push(c, c.edi);  // 0062C11F push edi
    W32(c.esp + 0x64u, c.ebp);  // 0062C120 mov [esp+0x64], ebp
    W32(c.esp + 0x68u, c.ebp);  // 0062C124 mov [esp+0x68], ebp
    W32(c.esp + 0x6Cu, c.ebx);  // 0062C128 mov [esp+0x6C], ebx
    W32(c.esp + 0x78u, c.ebp);  // 0062C12C mov [esp+0x78], ebp
    W32(c.esp + 0x58u, c.ebp);  // 0062C130 mov [esp+0x58], ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 0062C134 mov [esp+0x5C], ebp
    W32(c.esp + 0x60u, c.ebp);  // 0062C138 mov [esp+0x60], ebp
    Push(c, 0x810E74u);  // 0062C13C push 0x810E74
    c.ecx = c.esp + 0x20u;  // 0062C141 lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 0062C145 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011EB50, 0x0062C14F);  // 0062C14A call 0x0011EB50
    Push(c, c.ebp);  // 0062C14F push ebp
    c.ecx = c.esp + 0x5Cu;  // 0062C150 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0062C154 push ecx
    c.eax = 0xD786B4Cu;  // 0062C155 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062C15A push eax
    c.edx = c.esp + 0x28u;  // 0062C15B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0062C15F push edx
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 0062C160 mov byte ptr [esp+0x88], 0x02
    CallAt(c, 0x0011F5D0, 0x0062C16D);  // 0062C168 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0062C16D add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0062C170 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C174 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C17E);  // 0062C179 call 0x0011D640
    c.ecx = R32(c.esp + 0x60u);  // 0062C17E mov ecx, [esp+0x60]
    c.eax = 0u;  // 0062C182 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0062C186 setnle al
    if (c.eax == c.ebp) goto loc_0062C6F0;  // 0062C18B jz 0x0062C6F0
    c.esi = 0u;  // 0062C191 xor esi, esi
    c.edi = 0x1u;  // 0062C193 mov edi, 0x01
    W32(c.esp + 0x14u, c.esi);  // 0062C198 mov [esp+0x14], esi
    W32(c.esp + 0x10u, c.edi);  // 0062C19C mov [esp+0x10], edi
    goto loc_0062C1A6;  // 0062C1A0 jmp 0x0062C1A6
loc_0062C1A2:
    c.esi = R32(c.esp + 0x14u);  // 0062C1A2 mov esi, [esp+0x14]
loc_0062C1A6:
    c.ebp = c.edi - 0x1u;  // 0062C1A6 lea ebp, [edi-0x01]
    if (c.ebp < c.ecx) {  // 0062C1AB jnb 0x0062C1B5
        c.eax = R32(c.esp + 0x58u);  // 0062C1AD mov eax, [esp+0x58]
        c.eax = c.eax + c.esi;  // 0062C1B1 add eax, esi
        goto loc_0062C1CA;  // 0062C1B3 jmp 0x0062C1CA
    }
    c.ecx = c.edi + 0x3u;  // 0062C1B5 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0062C1B8 push ecx
    Push(c, c.edi);  // 0062C1B9 push edi
    c.ecx = c.esp + 0x60u;  // 0062C1BA lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x0062C1C3);  // 0062C1BE call 0x00015A90
    c.edx = R32(c.esp + 0x58u);  // 0062C1C3 mov edx, [esp+0x58]
    c.eax = c.esi + c.edx * 1;  // 0062C1C7 lea eax, [esi+edx*1]
loc_0062C1CA:
    c.eax = R32(c.eax);  // 0062C1CA mov eax, [eax]
    Push(c, 0x0u);  // 0062C1CC push 0x00
    Push(c, c.eax);  // 0062C1CE push eax
    CallAt(c, R32(0x922520u), 0x0062C1D5);  // 0062C1CF call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062C1D5 add esp, 0x08
    Push(c, 0x7F6000u);  // 0062C1D8 push 0x7F6000
    Push(c, c.ecx);  // 0062C1DD push ecx
    c.esi = c.eax;  // 0062C1DE mov esi, eax
    c.eax = c.esp;  // 0062C1E0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0062C1E2 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0062C1E6 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0062C1ED);  // 0062C1E8 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0062C1ED add esp, 0x08
    if (c.ebp < c.ebx) {  // 0062C1F2 jnb 0x0062C200
        c.ebx = R32(c.esp + 0x14u);  // 0062C1F4 mov ebx, [esp+0x14]
        c.eax = R32(c.esp + 0x64u);  // 0062C1F8 mov eax, [esp+0x64]
        c.eax = c.eax + c.ebx;  // 0062C1FC add eax, ebx
        goto loc_0062C21C;  // 0062C1FE jmp 0x0062C21C
    }
    c.ecx = c.edi + 0x3u;  // 0062C200 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0062C203 push ecx
    Push(c, c.edi);  // 0062C204 push edi
    c.ecx = c.esp + 0x6Cu;  // 0062C205 lea ecx, [esp+0x6C]
    CallAt(c, 0x00015A90, 0x0062C20E);  // 0062C209 call 0x00015A90
    c.edx = R32(c.esp + 0x64u);  // 0062C20E mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x14u);  // 0062C212 mov eax, [esp+0x14]
    c.ebx = R32(c.esp + 0x14u);  // 0062C216 mov ebx, [esp+0x14]
    c.eax = c.eax + c.edx;  // 0062C21A add eax, edx
loc_0062C21C:
    W32(c.eax, c.esi);  // 0062C21C mov [eax], esi
    if (c.ebp < R32(c.esp + 0x60u)) {  // 0062C222 jnb 0x0062C22C
        c.ecx = R32(c.esp + 0x58u);  // 0062C224 mov ecx, [esp+0x58]
        c.ecx = c.ecx + c.ebx;  // 0062C228 add ecx, ebx
        goto loc_0062C241;  // 0062C22A jmp 0x0062C241
    }
    c.edx = c.edi + 0x3u;  // 0062C22C lea edx, [edi+0x03]
    Push(c, c.edx);  // 0062C22F push edx
    Push(c, c.edi);  // 0062C230 push edi
    c.ecx = c.esp + 0x60u;  // 0062C231 lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x0062C23A);  // 0062C235 call 0x00015A90
    c.eax = R32(c.esp + 0x58u);  // 0062C23A mov eax, [esp+0x58]
    c.ecx = c.ebx + c.eax * 1;  // 0062C23E lea ecx, [ebx+eax*1]
loc_0062C241:
    c.edx = c.esp + 0x2Cu;  // 0062C241 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0062C245 push edx
    CallAt(c, 0x0011A0D0, 0x0062C24B);  // 0062C246 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x2Cu;  // 0062C24E lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0062C252 setnz bl
    CallAt(c, 0x0011D640, 0x0062C25A);  // 0062C255 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0062C6C4;  // 0062C25C jz 0x0062C6C4
    Push(c, 0x82DDA8u);  // 0062C262 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0062C267 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0062C270);  // 0062C26B call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x60u);
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0062C274 mov byte ptr [esp+0x78], 0x03
    if (ua >= ub) {  // 0062C279 jb 0x0062C289
        c.edx = c.edi + 0x3u;  // 0062C27B lea edx, [edi+0x03]
        Push(c, c.edx);  // 0062C27E push edx
        Push(c, c.edi);  // 0062C27F push edi
        c.ecx = c.esp + 0x60u;  // 0062C280 lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x0062C289);  // 0062C284 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x58u);  // 0062C289 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x14u);  // 0062C28D mov ecx, [esp+0x14]
    c.edx = c.esp + 0x30u;  // 0062C291 lea edx, [esp+0x30]
    c.ecx = c.ecx + c.eax;  // 0062C295 add ecx, eax
    Push(c, c.edx);  // 0062C297 push edx
    CallAt(c, 0x00119E50, 0x0062C29D);  // 0062C298 call 0x00119E50
    Push(c, 0x0u);  // 0062C29D push 0x00
    Push(c, 0x0u);  // 0062C29F push 0x00
    c.ecx = c.esp + 0x28u;  // 0062C2A1 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0062C2A5 push ecx
    Push(c, c.eax);  // 0062C2A6 push eax
    W8(c.esp + 0x88u, uint8_t(0x4u));  // 0062C2A7 mov byte ptr [esp+0x88], 0x04
    CallAt(c, R32(0x9221CCu), 0x0062C2B5);  // 0062C2AF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0062C2B5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0062C2BB mov [esp+0x18], eax
    if (ua == ub) {  // 0062C2BF jnz 0x0062C2C9
        W32(c.esp + 0x18u, 0x0u);  // 0062C2C1 mov dword ptr [esp+0x18], 0x00
    }
    c.ecx = c.esp + 0x30u;  // 0062C2C9 lea ecx, [esp+0x30]
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0062C2CD mov byte ptr [esp+0x78], 0x03
    CallAt(c, 0x0011D640, 0x0062C2D7);  // 0062C2D2 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0062C2D7 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C2DB mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C2E5);  // 0062C2E0 call 0x0011D640
    c.eax = R32(0x922EC0u);  // 0062C2E5 mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 0062C2EA movss xmm0, dword ptr [0x00922EAC]
    Push(c, 0x1Cu);  // 0062C2F2 push 0x1C
    c.edi = c.eax;  // 0062C2F4 mov edi, eax
    c.ebp = c.eax;  // 0062C2F6 mov ebp, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0062C2F8 movss [esp+0x38], xmm0
    c.ebx = c.eax;  // 0062C2FE mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0062C306);  // 0062C300 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062C306 add esp, 0x04
    if (c.eax != 0) {  // 0062C30B jz 0x0062C32F
        c.edx = R32(c.esp + 0x34u);  // 0062C30D mov edx, [esp+0x34]
        W32(c.eax, 0x7F49F8u);  // 0062C311 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0062C317 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0062C31E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0062C321 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edx);  // 0062C324 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebp);  // 0062C327 mov [eax+0x14], ebp
        W32(c.eax + 0x18u, c.edi);  // 0062C32A mov [eax+0x18], edi
        goto loc_0062C331;  // 0062C32D jmp 0x0062C331
    }
    c.eax = 0u;  // 0062C32F xor eax, eax
loc_0062C331:
    Push(c, 0x0u);  // 0062C331 push 0x00
    Push(c, c.eax);  // 0062C333 push eax
    Push(c, c.esi);  // 0062C334 push esi
    Push(c, 0x0u);  // 0062C335 push 0x00
    Push(c, 0x0u);  // 0062C337 push 0x00
    Push(c, 0x0u);  // 0062C339 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062C341);  // 0062C33B call [0x0092216C]
    c.eax = R32(c.esp + 0x28u);  // 0062C341 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x78u);  // 0062C345 mov ecx, [esp+0x78]
    c.edi = R32(c.esp + 0x28u);  // 0062C349 mov edi, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0062C34D add esp, 0x18
    c.eax = c.eax - 1u;  // 0062C350 dec eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 0062C353 mov [esp+0x1C], eax
    if (ua < ub) {  // 0062C357 jnb 0x0062C366
        c.eax = R32(c.esp + 0x58u);  // 0062C359 mov eax, [esp+0x58]
        c.ebp = R32(c.esp + 0x14u);  // 0062C35D mov ebp, [esp+0x14]
        c.ecx = c.eax + c.ebp * 1;  // 0062C361 lea ecx, [eax+ebp*1]
        goto loc_0062C381;  // 0062C364 jmp 0x0062C381
    }
    c.ecx = c.edi + 0x3u;  // 0062C366 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0062C369 push ecx
    Push(c, c.edi);  // 0062C36A push edi
    c.ecx = c.esp + 0x60u;  // 0062C36B lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x0062C374);  // 0062C36F call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0062C374 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x58u);  // 0062C378 mov edx, [esp+0x58]
    c.ecx = c.eax + c.edx * 1;  // 0062C37C lea ecx, [eax+edx*1]
    c.ebp = c.eax;  // 0062C37F mov ebp, eax
loc_0062C381:
    c.edx = c.esp + 0x38u;  // 0062C381 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0062C385 push edx
    CallAt(c, 0x0011A0D0, 0x0062C38B);  // 0062C386 call 0x0011A0D0
    Push(c, 0x810E6Cu);  // 0062C38B push 0x810E6C
    Push(c, c.eax);  // 0062C390 push eax
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 0062C391 mov byte ptr [esp+0x80], 0x05
    CallAt(c, 0x0011D7C0, 0x0062C39E);  // 0062C399 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0062C39E add esp, 0x08
    c.ecx = c.esp + 0x38u;  // 0062C3A1 lea ecx, [esp+0x38]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0062C3A5 mov bl, al
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C3A7 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C3B1);  // 0062C3AC call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0062C472;  // 0062C3B3 jz 0x0062C472
    Push(c, 0x810E6Cu);  // 0062C3B9 push 0x810E6C
    c.ecx = c.esp + 0x28u;  // 0062C3BE lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0062C3C7);  // 0062C3C2 call 0x0011EB50
    Push(c, c.ecx);  // 0062C3C7 push ecx
    c.eax = c.esp + 0x28u;  // 0062C3C8 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0062C3CC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0062C3CE mov [esp+0x20], esp
    Push(c, c.eax);  // 0062C3D2 push eax
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 0062C3D3 mov byte ptr [esp+0x80], 0x06
    CallAt(c, 0x0011D5E0, 0x0062C3E0);  // 0062C3DB call 0x0011D5E0
    Push(c, c.esi);  // 0062C3E0 push esi
    CallAt(c, R32(0x922C44u), 0x0062C3E7);  // 0062C3E1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0062C3E7 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0062C3EA lea ecx, [esp+0x24]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C3EE mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C3F8);  // 0062C3F3 call 0x0011D640
    Push(c, 0xCu);  // 0062C3F8 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062C400);  // 0062C3FA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062C400 add esp, 0x04
    if (c.eax != 0) {  // 0062C405 jz 0x0062C419
        W32(c.eax, 0x7F5BA0u);  // 0062C407 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x606FF0u);  // 0062C40D mov dword ptr [eax+0x04], 0x606FF0
        W32(c.eax + 0x8u, c.esi);  // 0062C414 mov [eax+0x08], esi
        goto loc_0062C41B;  // 0062C417 jmp 0x0062C41B
    }
    c.eax = 0u;  // 0062C419 xor eax, eax
loc_0062C41B:
    Push(c, 0x0u);  // 0062C41B push 0x00
    Push(c, c.eax);  // 0062C41D push eax
    Push(c, c.esi);  // 0062C41E push esi
    Push(c, 0x0u);  // 0062C41F push 0x00
    Push(c, 0x0u);  // 0062C421 push 0x00
    Push(c, 0x0u);  // 0062C423 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062C42B);  // 0062C425 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062C42B add esp, 0x18
    Push(c, 0x810E60u);  // 0062C42E push 0x810E60
    c.ecx = c.esp + 0x2Cu;  // 0062C433 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0062C43C);  // 0062C437 call 0x0011EB50
    Push(c, c.ecx);  // 0062C43C push ecx
    c.edx = c.esp + 0x2Cu;  // 0062C43D lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 0062C441 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0062C443 mov [esp+0x20], esp
    Push(c, c.edx);  // 0062C447 push edx
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 0062C448 mov byte ptr [esp+0x80], 0x07
    CallAt(c, 0x0011D5E0, 0x0062C455);  // 0062C450 call 0x0011D5E0
    Push(c, c.esi);  // 0062C455 push esi
    CallAt(c, R32(0x922B54u), 0x0062C45C);  // 0062C456 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0062C45C add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0062C45F lea ecx, [esp+0x28]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C463 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C46D);  // 0062C468 call 0x0011D640
    goto loc_0062C6C0;  // 0062C46D jmp 0x0062C6C0
loc_0062C472:
    c.eax = R32(c.esp + 0x1Cu);  // 0062C472 mov eax, [esp+0x1C]
    if (c.eax < R32(c.esp + 0x60u)) {  // 0062C47A jnb 0x0062C484
        c.ecx = R32(c.esp + 0x58u);  // 0062C47C mov ecx, [esp+0x58]
        c.ecx = c.ecx + c.ebp;  // 0062C480 add ecx, ebp
        goto loc_0062C499;  // 0062C482 jmp 0x0062C499
    }
    c.edx = c.edi + 0x3u;  // 0062C484 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0062C487 push edx
    Push(c, c.edi);  // 0062C488 push edi
    c.ecx = c.esp + 0x60u;  // 0062C489 lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x0062C492);  // 0062C48D call 0x00015A90
    c.eax = R32(c.esp + 0x58u);  // 0062C492 mov eax, [esp+0x58]
    c.ecx = c.eax + c.ebp * 1;  // 0062C496 lea ecx, [eax+ebp*1]
loc_0062C499:
    c.edx = c.esp + 0x3Cu;  // 0062C499 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0062C49D push edx
    CallAt(c, 0x0011A0D0, 0x0062C4A3);  // 0062C49E call 0x0011A0D0
    Push(c, 0x810E54u);  // 0062C4A3 push 0x810E54
    Push(c, c.eax);  // 0062C4A8 push eax
    W8(c.esp + 0x80u, uint8_t(0x8u));  // 0062C4A9 mov byte ptr [esp+0x80], 0x08
    CallAt(c, 0x0011D7C0, 0x0062C4B6);  // 0062C4B1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0062C4B6 add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 0062C4B9 lea ecx, [esp+0x3C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0062C4BD mov bl, al
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C4BF mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C4C9);  // 0062C4C4 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062C4CB jz 0x0062C4DA
        W32(c.esp + 0x1Cu, 0x1u);  // 0062C4CD mov dword ptr [esp+0x1C], 0x01
        goto loc_0062C698;  // 0062C4D5 jmp 0x0062C698
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0062C4DA mov edx, [esp+0x1C]
    if (c.edx < R32(c.esp + 0x60u)) {  // 0062C4E2 jnb 0x0062C4ED
        c.eax = R32(c.esp + 0x58u);  // 0062C4E4 mov eax, [esp+0x58]
        c.ecx = c.eax + c.ebp * 1;  // 0062C4E8 lea ecx, [eax+ebp*1]
        goto loc_0062C502;  // 0062C4EB jmp 0x0062C502
    }
    c.ecx = c.edi + 0x3u;  // 0062C4ED lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0062C4F0 push ecx
    Push(c, c.edi);  // 0062C4F1 push edi
    c.ecx = c.esp + 0x60u;  // 0062C4F2 lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x0062C4FB);  // 0062C4F6 call 0x00015A90
    c.edx = R32(c.esp + 0x58u);  // 0062C4FB mov edx, [esp+0x58]
    c.ecx = c.edx + c.ebp * 1;  // 0062C4FF lea ecx, [edx+ebp*1]
loc_0062C502:
    c.eax = c.esp + 0x40u;  // 0062C502 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0062C506 push eax
    CallAt(c, 0x0011A0D0, 0x0062C50C);  // 0062C507 call 0x0011A0D0
    Push(c, 0x810E48u);  // 0062C50C push 0x810E48
    Push(c, c.eax);  // 0062C511 push eax
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 0062C512 mov byte ptr [esp+0x80], 0x09
    CallAt(c, 0x0011D7C0, 0x0062C51F);  // 0062C51A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0062C51F add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 0062C522 lea ecx, [esp+0x40]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0062C526 mov bl, al
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C528 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C532);  // 0062C52D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062C534 jz 0x0062C54D
        c.ecx = c.esp + 0x18u;  // 0062C536 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0062C53A push ecx
        c.edx = c.esp + 0x20u;  // 0062C53B lea edx, [esp+0x20]
        W32(c.esp + 0x20u, 0x2u);  // 0062C53F mov dword ptr [esp+0x20], 0x02
        Push(c, c.edx);  // 0062C547 push edx
        goto loc_0062C6A2;  // 0062C548 jmp 0x0062C6A2
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0062C54D mov eax, [esp+0x1C]
    if (c.eax < R32(c.esp + 0x60u)) {  // 0062C555 jnb 0x0062C55F
        c.ecx = R32(c.esp + 0x58u);  // 0062C557 mov ecx, [esp+0x58]
        c.ecx = c.ecx + c.ebp;  // 0062C55B add ecx, ebp
        goto loc_0062C574;  // 0062C55D jmp 0x0062C574
    }
    c.edx = c.edi + 0x3u;  // 0062C55F lea edx, [edi+0x03]
    Push(c, c.edx);  // 0062C562 push edx
    Push(c, c.edi);  // 0062C563 push edi
    c.ecx = c.esp + 0x60u;  // 0062C564 lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x0062C56D);  // 0062C568 call 0x00015A90
    c.eax = R32(c.esp + 0x58u);  // 0062C56D mov eax, [esp+0x58]
    c.ecx = c.eax + c.ebp * 1;  // 0062C571 lea ecx, [eax+ebp*1]
loc_0062C574:
    c.edx = c.esp + 0x44u;  // 0062C574 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0062C578 push edx
    CallAt(c, 0x0011A0D0, 0x0062C57E);  // 0062C579 call 0x0011A0D0
    Push(c, 0x810E3Cu);  // 0062C57E push 0x810E3C
    Push(c, c.eax);  // 0062C583 push eax
    W8(c.esp + 0x80u, uint8_t(0xAu));  // 0062C584 mov byte ptr [esp+0x80], 0x0A
    CallAt(c, 0x0011D7C0, 0x0062C591);  // 0062C58C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0062C591 add esp, 0x08
    c.ecx = c.esp + 0x44u;  // 0062C594 lea ecx, [esp+0x44]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0062C598 mov bl, al
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C59A mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C5A4);  // 0062C59F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062C5A6 jz 0x0062C5B5
        W32(c.esp + 0x1Cu, 0x3u);  // 0062C5A8 mov dword ptr [esp+0x1C], 0x03
        goto loc_0062C698;  // 0062C5B0 jmp 0x0062C698
    }
    c.edi = R32(c.esp + 0x1Cu);  // 0062C5B5 mov edi, [esp+0x1C]
    c.edx = c.esp + 0x48u;  // 0062C5B9 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0062C5BD push edx
    Push(c, c.edi);  // 0062C5BE push edi
    c.ecx = c.esp + 0x60u;  // 0062C5BF lea ecx, [esp+0x60]
    CallAt(c, 0x0045CB70, 0x0062C5C8);  // 0062C5C3 call 0x0045CB70
    c.ecx = c.eax;  // 0062C5C8 mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x0062C5CF);  // 0062C5CA call 0x0011A0D0
    Push(c, 0x810E30u);  // 0062C5CF push 0x810E30
    Push(c, c.eax);  // 0062C5D4 push eax
    W8(c.esp + 0x80u, uint8_t(0xBu));  // 0062C5D5 mov byte ptr [esp+0x80], 0x0B
    CallAt(c, 0x0011D7C0, 0x0062C5E2);  // 0062C5DD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0062C5E2 add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 0062C5E5 lea ecx, [esp+0x48]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0062C5E9 mov bl, al
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C5EB mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C5F5);  // 0062C5F0 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062C5F7 jz 0x0062C606
        W32(c.esp + 0x1Cu, 0x4u);  // 0062C5F9 mov dword ptr [esp+0x1C], 0x04
        goto loc_0062C698;  // 0062C601 jmp 0x0062C698
    }
    c.edx = c.esp + 0x4Cu;  // 0062C606 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0062C60A push edx
    Push(c, c.edi);  // 0062C60B push edi
    c.ecx = c.esp + 0x60u;  // 0062C60C lea ecx, [esp+0x60]
    CallAt(c, 0x0045CB70, 0x0062C615);  // 0062C610 call 0x0045CB70
    c.ecx = c.eax;  // 0062C615 mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x0062C61C);  // 0062C617 call 0x0011A0D0
    Push(c, 0x810E24u);  // 0062C61C push 0x810E24
    Push(c, c.eax);  // 0062C621 push eax
    W8(c.esp + 0x80u, uint8_t(0xCu));  // 0062C622 mov byte ptr [esp+0x80], 0x0C
    CallAt(c, 0x0011D7C0, 0x0062C62F);  // 0062C62A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0062C62F add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 0062C632 lea ecx, [esp+0x4C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0062C636 mov bl, al
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C638 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C642);  // 0062C63D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062C644 jz 0x0062C650
        W32(c.esp + 0x1Cu, 0x5u);  // 0062C646 mov dword ptr [esp+0x1C], 0x05
        goto loc_0062C698;  // 0062C64E jmp 0x0062C698
    }
    c.edx = c.esp + 0x50u;  // 0062C650 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0062C654 push edx
    Push(c, c.edi);  // 0062C655 push edi
    c.ecx = c.esp + 0x60u;  // 0062C656 lea ecx, [esp+0x60]
    CallAt(c, 0x0045CB70, 0x0062C65F);  // 0062C65A call 0x0045CB70
    c.ecx = c.eax;  // 0062C65F mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x0062C666);  // 0062C661 call 0x0011A0D0
    Push(c, 0x810E18u);  // 0062C666 push 0x810E18
    Push(c, c.eax);  // 0062C66B push eax
    W8(c.esp + 0x80u, uint8_t(0xDu));  // 0062C66C mov byte ptr [esp+0x80], 0x0D
    CallAt(c, 0x0011D7C0, 0x0062C679);  // 0062C674 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0062C679 add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 0062C67C lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0062C680 mov bl, al
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C682 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C68C);  // 0062C687 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0062C6C0;  // 0062C68E jz 0x0062C6C0
    W32(c.esp + 0x1Cu, 0x6u);  // 0062C690 mov dword ptr [esp+0x1C], 0x06
loc_0062C698:
    c.eax = c.esp + 0x18u;  // 0062C698 lea eax, [esp+0x18]
    c.ecx = c.esp + 0x1Cu;  // 0062C69C lea ecx, [esp+0x1C]
    Push(c, c.eax);  // 0062C6A0 push eax
    Push(c, c.ecx);  // 0062C6A1 push ecx
loc_0062C6A2:
    Push(c, c.ecx);  // 0062C6A2 push ecx
    c.eax = c.esp;  // 0062C6A3 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 0062C6A5 mov [esp+0x60], esp
    Push(c, 0x621350u);  // 0062C6A9 push 0x621350
    Push(c, 0x0u);  // 0062C6AE push 0x00
    Push(c, 0x0u);  // 0062C6B0 push 0x00
    Push(c, 0x0u);  // 0062C6B2 push 0x00
    Push(c, 0x0u);  // 0062C6B4 push 0x00
    W32(c.eax, c.esi);  // 0062C6B6 mov [eax], esi
    CallAt(c, 0x00660450, 0x0062C6BD);  // 0062C6B8 call 0x00660450
    c.esp = c.esp + 0x20u;  // 0062C6BD add esp, 0x20
loc_0062C6C0:
    c.edi = R32(c.esp + 0x10u);  // 0062C6C0 mov edi, [esp+0x10]
loc_0062C6C4:
    c.ebx = R32(c.esp + 0x14u);  // 0062C6C4 mov ebx, [esp+0x14]
    c.ecx = R32(c.esp + 0x60u);  // 0062C6C8 mov ecx, [esp+0x60]
    c.edi = c.edi + 1u;  // 0062C6CC inc edi
    c.ebx = c.ebx + 0x4u;  // 0062C6CD add ebx, 0x04
    c.eax = 0u;  // 0062C6D0 xor eax, eax
    c.edx = c.edi - 0x1u;  // 0062C6D2 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0062C6D7 setl al
    W32(c.esp + 0x14u, c.ebx);  // 0062C6DA mov [esp+0x14], ebx
    c.ebx = R32(c.esp + 0x6Cu);  // 0062C6DE mov ebx, [esp+0x6C]
    W32(c.esp + 0x10u, c.edi);  // 0062C6E2 mov [esp+0x10], edi
    if (c.eax != 0) goto loc_0062C1A2;  // 0062C6E8 jnz 0x0062C1A2
    c.ebp = 0u;  // 0062C6EE xor ebp, ebp
loc_0062C6F0:
    Push(c, 0x810E08u);  // 0062C6F0 push 0x810E08
    c.ecx = c.esp + 0x2Cu;  // 0062C6F5 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0062C6FE);  // 0062C6F9 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0062C6FE push 0x83AA58
    Push(c, c.ecx);  // 0062C703 push ecx
    W32(c.esp + 0x5Cu, c.esp);  // 0062C704 mov [esp+0x5C], esp
    c.esi = c.esp;  // 0062C708 mov esi, esp
    Push(c, c.ebp);  // 0062C70A push ebp
    Push(c, c.ebp);  // 0062C70B push ebp
    Push(c, c.ebp);  // 0062C70C push ebp
    c.eax = c.esp + 0x3Cu;  // 0062C70D lea eax, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 0062C711 push 0xD786B4C
    Push(c, c.eax);  // 0062C716 push eax
    W8(c.esp + 0x94u, uint8_t(0xEu));  // 0062C717 mov byte ptr [esp+0x94], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0062C725);  // 0062C71F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062C725 add esp, 0x14
    W32(c.esi, c.eax);  // 0062C728 mov [esi], eax
    CallAt(c, 0x0011E750, 0x0062C72F);  // 0062C72A call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0062C72F add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0062C732 lea ecx, [esp+0x28]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0062C736 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0062C740);  // 0062C73B call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062C740 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0062C747 jz 0x0062C74E
        c.eax = c.eax + 0x4u;  // 0062C749 add eax, 0x04
        goto loc_0062C750;  // 0062C74C jmp 0x0062C750
    }
    c.eax = 0u;  // 0062C74E xor eax, eax
loc_0062C750:
    c.eax = R32(c.eax);  // 0062C750 mov eax, [eax]
    Push(c, 0x674B4D0Au);  // 0062C752 push 0x674B4D0A
    Push(c, c.eax);  // 0062C757 push eax
    CallAt(c, R32(0x9221A4u), 0x0062C75E);  // 0062C758 call [0x009221A4]
    c.eax = 0u;  // 0062C75E xor eax, eax
    c.esp = c.esp + 0x8u;  // 0062C760 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 0062C765 setnle al
    if (c.eax == c.ebp) goto loc_0062C7F0;  // 0062C76A jz 0x0062C7F0
    c.esi = 0x1u;  // 0062C770 mov esi, 0x01
loc_0062C775:
    c.eax = c.esi - 0x1u;  // 0062C775 lea eax, [esi-0x01]
    if (c.eax < c.ebx) {  // 0062C77A jnb 0x0062C785
        c.ecx = R32(c.esp + 0x64u);  // 0062C77C mov ecx, [esp+0x64]
        c.edi = c.ecx + c.ebp * 1;  // 0062C780 lea edi, [ecx+ebp*1]
        goto loc_0062C79E;  // 0062C783 jmp 0x0062C79E
    }
    c.edx = c.esi + 0x3u;  // 0062C785 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0062C788 push edx
    Push(c, c.esi);  // 0062C789 push esi
    c.ecx = c.esp + 0x6Cu;  // 0062C78A lea ecx, [esp+0x6C]
    CallAt(c, 0x00015A90, 0x0062C793);  // 0062C78E call 0x00015A90
    c.eax = R32(c.esp + 0x64u);  // 0062C793 mov eax, [esp+0x64]
    c.ebx = R32(c.esp + 0x6Cu);  // 0062C797 mov ebx, [esp+0x6C]
    c.edi = c.eax + c.ebp * 1;  // 0062C79B lea edi, [eax+ebp*1]
loc_0062C79E:
    c.eax = R32(c.edi);  // 0062C79E mov eax, [edi]
    Push(c, c.eax);  // 0062C7A0 push eax
    CallAt(c, R32(0x922210u), 0x0062C7A7);  // 0062C7A1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0062C7A7 add esp, 0x04
    if (c.eax != 0) {  // 0062C7AC jz 0x0062C7DA
        c.eax = c.esi - 0x1u;  // 0062C7AE lea eax, [esi-0x01]
        if (c.eax >= c.ebx) {  // 0062C7B3 jb 0x0062C7CE
            c.ecx = c.esi + 0x3u;  // 0062C7B5 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 0062C7B8 push ecx
            Push(c, c.esi);  // 0062C7B9 push esi
            c.ecx = c.esp + 0x6Cu;  // 0062C7BA lea ecx, [esp+0x6C]
            CallAt(c, 0x00015A90, 0x0062C7C3);  // 0062C7BE call 0x00015A90
            c.edx = R32(c.esp + 0x64u);  // 0062C7C3 mov edx, [esp+0x64]
            c.ebx = R32(c.esp + 0x6Cu);  // 0062C7C7 mov ebx, [esp+0x6C]
            c.edi = c.edx + c.ebp * 1;  // 0062C7CB lea edi, [edx+ebp*1]
        }
        c.edi = R32(c.edi);  // 0062C7CE mov edi, [edi]
        Push(c, c.edi);  // 0062C7D0 push edi
        CallAt(c, R32(0x922540u), 0x0062C7D7);  // 0062C7D1 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0062C7D7 add esp, 0x04
    }
    c.esi = c.esi + 1u;  // 0062C7DA inc esi
    c.ecx = 0u;  // 0062C7DB xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0062C7DD lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0062C7E0 add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0062C7E5 setl cl
    c.eax = c.ecx;  // 0062C7E8 mov eax, ecx
    if (c.eax != 0) goto loc_0062C775;  // 0062C7EC jnz 0x0062C775
    c.ebp = 0u;  // 0062C7EE xor ebp, ebp
loc_0062C7F0:
    c.edx = R32(0x921F04u);  // 0062C7F0 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 0062C7F6 mov eax, [edx+0x958]
    Push(c, c.eax);  // 0062C7FC push eax
    CallAt(c, R32(0x922210u), 0x0062C803);  // 0062C7FD call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0062C803 add esp, 0x04
    if (c.eax != 0) {  // 0062C808 jz 0x0062C81F
        c.eax = R32(0x921F04u);  // 0062C80A mov eax, [0x00921F04]
        c.eax = R32(c.eax + 0x958u);  // 0062C80F mov eax, [eax+0x958]
        Push(c, c.eax);  // 0062C815 push eax
        CallAt(c, R32(0x922540u), 0x0062C81C);  // 0062C816 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0062C81C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x58u);  // 0062C81F mov eax, [esp+0x58]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 0062C825 mov byte ptr [esp+0x78], 0x00
    if (ua != ub) {  // 0062C82A jz 0x0062C835
        Push(c, c.eax);  // 0062C82C push eax
        CallAt(c, 0x002F5E10, 0x0062C832);  // 0062C82D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062C832 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x64u);  // 0062C835 mov eax, [esp+0x64]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0062C83B mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != ub) {  // 0062C843 jz 0x0062C84E
        Push(c, c.eax);  // 0062C845 push eax
        CallAt(c, 0x002F5E10, 0x0062C84B);  // 0062C846 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062C84B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 0062C84E mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 0062C852 pop edi
    c.esi = Pop(c);  // 0062C853 pop esi
    c.ebp = Pop(c);  // 0062C854 pop ebp
    W32(c.fs_base, c.ecx);  // 0062C855 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062C85C pop ebx
    c.esp = c.esp + 0x6Cu;  // 0062C85D add esp, 0x6C
    return Ret(c);  // 0062C860 ret
}

// BroLvl_piano_lupo_BunkerDestroy_WaitOnObjectLoop_62D830 (0062D830): the texts piano_lupo_zone15, script_model, p_lvl_bkr_destroy_1, bunker_exp_1, bunker_idle_1, bunker_bust, p_lvl_bkr_destroy_2, bunker_exp_2, bunker_idle_2, p_lvl_bkr_destroy_3, bunker_exp_3, bunker_idle_3, p_lvl_bkr_destroy_4; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, ScrHandle_GetString2B48, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40; the script interface's 0x922494, 0x9221C4, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922548, 0x922444, 0x9221DC, 0x922928, 0x9221F4, 0x92216C; a loop; an SEH frame
void BroLvl_piano_lupo_BunkerDestroy_WaitOnObjectLoop_62D830(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0062D830 push 0xFFFFFFFF
    Push(c, 0x355B3Du);  // 0062D832 push 0x355B3D
    c.eax = R32(c.fs_base);  // 0062D837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062D83D push eax
    W32(c.fs_base, c.esp);  // 0062D83E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8Cu;  // 0062D845 sub esp, 0x8C
    c.eax = R32(0x922EC0u);  // 0062D84B mov eax, [0x00922EC0]
    Push(c, c.ebx);  // 0062D850 push ebx
    Push(c, c.ebp);  // 0062D851 push ebp
    Push(c, c.esi);  // 0062D852 push esi
    Push(c, c.edi);  // 0062D853 push edi
    c.ebp = 0u;  // 0062D854 xor ebp, ebp
    Push(c, 0x80E648u);  // 0062D856 push 0x80E648
    c.ecx = c.esp + 0x14u;  // 0062D85B lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebp);  // 0062D85F mov [esp+0x34], ebp
    W32(c.esp + 0x5Cu, c.eax);  // 0062D863 mov [esp+0x5C], eax
    CallAt(c, 0x0011EB50, 0x0062D86C);  // 0062D867 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0062D86C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0062D870 push ecx
    W32(c.esp + 0xA8u, c.ebp);  // 0062D871 mov [esp+0xA8], ebp
    CallAt(c, R32(0x922494u), 0x0062D87E);  // 0062D878 call [0x00922494]
    c.esi = c.eax;  // 0062D87E mov esi, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0062D880 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0062D883 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0062D886 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.esi);  // 0062D88A mov [esp+0x18], esi
    W32(c.esp + 0xA4u, c.ebx);  // 0062D88E mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062D89A);  // 0062D895 call 0x0011D640
    Push(c, c.esi);  // 0062D89A push esi
    CallAt(c, 0x0011E780, 0x0062D8A0);  // 0062D89B call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0062D8A0 add esp, 0x04
    c.edx = c.esp + 0x1Cu;  // 0062D8A3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062D8A7 push edx
    c.ecx = c.esp + 0xB0u;  // 0062D8A8 lea ecx, [esp+0xB0]
    CallAt(c, 0x00119E50, 0x0062D8B4);  // 0062D8AF call 0x00119E50
    Push(c, c.ebp);  // 0062D8B4 push ebp
    Push(c, c.ebp);  // 0062D8B5 push ebp
    Push(c, c.ebp);  // 0062D8B6 push ebp
    Push(c, 0xD786B4Cu);  // 0062D8B7 push 0xD786B4C
    Push(c, c.eax);  // 0062D8BC push eax
    W32(c.esp + 0xB8u, 0x1u);  // 0062D8BD mov dword ptr [esp+0xB8], 0x01
    CallAt(c, R32(0x9221C4u), 0x0062D8CE);  // 0062D8C8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062D8CE add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0062D8D1 lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 0062D8D5 mov edi, eax
    W32(c.esp + 0xA4u, c.ebx);  // 0062D8D7 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062D8E3);  // 0062D8DE call 0x0011D640
    Push(c, 0x83AB98u);  // 0062D8E3 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0062D8E8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062D8F1);  // 0062D8EC call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 0062D8F1 lea eax, [esp+0x5C]
    Push(c, c.edi);  // 0062D8F5 push edi
    Push(c, c.eax);  // 0062D8F6 push eax
    W32(c.esp + 0xACu, 0x2u);  // 0062D8F7 mov dword ptr [esp+0xAC], 0x02
    CallAt(c, R32(0x922B20u), 0x0062D908);  // 0062D902 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062D908 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 0062D90A mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062D90E mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 0062D911 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0062D915 mov eax, [eax+0x08]
    Push(c, c.ebp);  // 0062D918 push ebp
    c.ecx = c.esp + 0x58u;  // 0062D919 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0062D91D push ecx
    c.edx = c.esp + 0x20u;  // 0062D91E lea edx, [esp+0x20]
    Push(c, c.edx);  // 0062D922 push edx
    W32(c.esp + 0x68u, c.eax);  // 0062D923 mov [esp+0x68], eax
    CallAt(c, R32(0x9222F0u), 0x0062D92D);  // 0062D927 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0062D92D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0062D930 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0062D934 mov esi, eax
    W32(c.esp + 0xA4u, c.ebx);  // 0062D936 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062D942);  // 0062D93D call 0x0011D640
    c.eax = c.esp + 0x5Cu;  // 0062D942 lea eax, [esp+0x5C]
    Push(c, c.edi);  // 0062D946 push edi
    Push(c, c.eax);  // 0062D947 push eax
    CallAt(c, R32(0x922BA0u), 0x0062D94E);  // 0062D948 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0062D94E mov edx, [eax]
    Push(c, c.ecx);  // 0062D950 push ecx
    c.ecx = c.esp;  // 0062D951 mov ecx, esp
    W32(c.ecx, c.edx);  // 0062D953 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0062D955 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0062D958 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0062D95B mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0062D95E mov [ecx+0x08], eax
    Push(c, c.esi);  // 0062D961 push esi
    CallAt(c, R32(0x922BA4u), 0x0062D968);  // 0062D962 call [0x00922BA4]
    c.eax = R32(c.esp + 0xC0u);  // 0062D968 mov eax, [esp+0xC0]
    c.esp = c.esp + 0x10u;  // 0062D96F add esp, 0x10
    if (c.eax == 0x1u) {  // 0062D975 jnz 0x0062D985
        c.ecx = R32(0x921F04u);  // 0062D977 mov ecx, [0x00921F04]
        W32(c.ecx + 0x9B8u, c.esi);  // 0062D97D mov [ecx+0x9B8], esi
        goto loc_0062D9A8;  // 0062D983 jmp 0x0062D9A8
    }
    if (c.eax == 0x2u) {  // 0062D988 jnz 0x0062D998
        c.edx = R32(0x921F04u);  // 0062D98A mov edx, [0x00921F04]
        W32(c.edx + 0x868u, c.esi);  // 0062D990 mov [edx+0x868], esi
        goto loc_0062D9A8;  // 0062D996 jmp 0x0062D9A8
    }
    if (c.eax != 0x3u) goto loc_0062D9A8;  // 0062D99B jnz 0x0062D9A8
    c.eax = R32(0x921F04u);  // 0062D99D mov eax, [0x00921F04]
    W32(c.eax + 0x978u, c.esi);  // 0062D9A2 mov [eax+0x978], esi
loc_0062D9A8:
    Push(c, c.esi);  // 0062D9A8 push esi
    CallAt(c, 0x0011DB20, 0x0062D9AE);  // 0062D9A9 call 0x0011DB20
    c.edi = c.eax;  // 0062D9AE mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062D9B0 add esp, 0x04
    if (c.edi == c.ebp) {  // 0062D9B5 jnz 0x0062D9BC
        c.edi = 0x922E94u;  // 0062D9B7 mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062D9BC push 0x9D222D1
    c.ecx = c.edi;  // 0062D9C1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062D9C8);  // 0062D9C3 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0062D9CA jnz 0x0062D9DE
        c.eax = R32(0x922EC0u);  // 0062D9CC mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062D9D1 push eax
        Push(c, 0x9D222D1u);  // 0062D9D2 push 0x9D222D1
        c.ecx = c.edi;  // 0062D9D7 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062D9DE);  // 0062D9D9 call 0x0011EA10
    }
    Push(c, 0x810FE4u);  // 0062D9DE push 0x810FE4
    c.ecx = c.esp + 0x18u;  // 0062D9E3 lea ecx, [esp+0x18]
    W32(c.eax, c.ebp);  // 0062D9E7 mov [eax], ebp
    W32(c.esp + 0x14u, 0x0u);  // 0062D9E9 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011EB50, 0x0062D9F6);  // 0062D9F1 call 0x0011EB50
    c.ecx = R32(c.esp + 0x18u);  // 0062D9F6 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062D9FA push ecx
    c.edx = c.esp + 0x18u;  // 0062D9FB lea edx, [esp+0x18]
    Push(c, c.edx);  // 0062D9FF push edx
    Push(c, c.esi);  // 0062DA00 push esi
    W32(c.esp + 0xB0u, 0x3u);  // 0062DA01 mov dword ptr [esp+0xB0], 0x03
    CallAt(c, R32(0x922548u), 0x0062DA12);  // 0062DA0C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0062DA12 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0062DA15 lea ecx, [esp+0x14]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DA19 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DA25);  // 0062DA20 call 0x0011D640
    goto loc_0062DA30;  // 0062DA25 jmp 0x0062DA30
loc_0062DA30:
    c.edx = R32(c.esp + 0xACu);  // 0062DA30 mov edx, [esp+0xAC]
    c.eax = c.esp + 0x30u;  // 0062DA37 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0062DA3B push eax
    c.ecx = c.esp + 0x5Cu;  // 0062DA3C lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0062DA40 push ecx
    c.eax = 0xE2A210CFu;  // 0062DA41 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0062DA46 push eax
    Push(c, c.ecx);  // 0062DA47 push ecx
    c.eax = c.esp;  // 0062DA48 mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 0062DA4A mov [esp+0x84], esp
    W32(c.eax, c.edx);  // 0062DA51 mov [eax], edx
    CallAt(c, 0x0045CF40, 0x0062DA58);  // 0062DA53 call 0x0045CF40
    c.eax = R32(0x921F04u);  // 0062DA58 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x7F8u);  // 0062DA5D mov eax, [eax+0x7F8]
    c.ecx = R32(c.esp + 0x40u);  // 0062DA63 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 0062DA67 add esp, 0x10
    if (c.ecx == c.eax) goto loc_0062DA30;  // 0062DA6C jz 0x0062DA30
    c.edi = R32(c.esp + 0x10u);  // 0062DA6E mov edi, [esp+0x10]
    c.edi = c.edi + 1u;  // 0062DA72 inc edi
    Push(c, c.esi);  // 0062DA73 push esi
    W32(c.esp + 0x14u, c.edi);  // 0062DA74 mov [esp+0x14], edi
    CallAt(c, 0x0011DB20, 0x0062DA7D);  // 0062DA78 call 0x0011DB20
    c.edi = c.eax;  // 0062DA7D mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062DA7F add esp, 0x04
    if (c.edi == 0) {  // 0062DA84 jnz 0x0062DA8B
        c.edi = 0x922E94u;  // 0062DA86 mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062DA8B push 0x9D222D1
    c.ecx = c.edi;  // 0062DA90 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062DA97);  // 0062DA92 call 0x0011DB70
    if (c.eax == 0) {  // 0062DA99 jnz 0x0062DAAD
        c.eax = R32(0x922EC0u);  // 0062DA9B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062DAA0 push eax
        Push(c, 0x9D222D1u);  // 0062DAA1 push 0x9D222D1
        c.ecx = c.edi;  // 0062DAA6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062DAAD);  // 0062DAA8 call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) goto loc_0062DC6D;  // 0062DAB0 jnz 0x0062DC6D
    c.edx = R32(c.esp + 0x10u);  // 0062DAB6 mov edx, [esp+0x10]
    c.eax = 0u;  // 0062DABA xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x3u)) ? 1u : 0u);  // 0062DABF setnle al
    if (c.eax == 0) goto loc_0062DC6D;  // 0062DAC4 jz 0x0062DC6D
    c.ecx = c.esp + 0x78u;  // 0062DACA lea ecx, [esp+0x78]
    Push(c, c.esi);  // 0062DACE push esi
    Push(c, c.ecx);  // 0062DACF push ecx
    CallAt(c, R32(0x922B20u), 0x0062DAD6);  // 0062DAD0 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062DAD6 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0062DAD8 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0062DADC mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0062DADF mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0062DAE3 mov edx, [eax+0x08]
    Push(c, 0x44FA0000u);  // 0062DAE6 push 0x44FA0000
    c.eax = c.esp + 0x58u;  // 0062DAEB lea eax, [esp+0x58]
    Push(c, c.eax);  // 0062DAEF push eax
    Push(c, 0x3FC00000u);  // 0062DAF0 push 0x3FC00000
    Push(c, 0x3E99999Au);  // 0062DAF5 push 0x3E99999A
    W32(c.esp + 0x6Cu, c.edx);  // 0062DAFA mov [esp+0x6C], edx
    CallAt(c, R32(0x922444u), 0x0062DB04);  // 0062DAFE call [0x00922444]
    c.esp = c.esp + 0x18u;  // 0062DB04 add esp, 0x18
    Push(c, 0x810FD4u);  // 0062DB07 push 0x810FD4
    c.ecx = c.esp + 0x18u;  // 0062DB0C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062DB15);  // 0062DB10 call 0x0011EB50
    Push(c, 0x0u);  // 0062DB15 push 0x00
    Push(c, 0x0u);  // 0062DB17 push 0x00
    Push(c, 0x0u);  // 0062DB19 push 0x00
    c.ecx = c.esp + 0x20u;  // 0062DB1B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0062DB1F push ecx
    Push(c, c.esi);  // 0062DB20 push esi
    W32(c.esp + 0xB8u, 0x4u);  // 0062DB21 mov dword ptr [esp+0xB8], 0x04
    CallAt(c, R32(0x9221DCu), 0x0062DB32);  // 0062DB2C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DB32 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0062DB35 lea ecx, [esp+0x14]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DB39 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DB45);  // 0062DB40 call 0x0011D640
    Push(c, 0x810FC4u);  // 0062DB45 push 0x810FC4
    c.ecx = c.esp + 0x2Cu;  // 0062DB4A lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0062DB53);  // 0062DB4E call 0x0011EB50
    Push(c, 0x0u);  // 0062DB53 push 0x00
    Push(c, 0x0u);  // 0062DB55 push 0x00
    Push(c, 0x0u);  // 0062DB57 push 0x00
    c.edx = c.esp + 0x34u;  // 0062DB59 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0062DB5D push edx
    Push(c, c.esi);  // 0062DB5E push esi
    W32(c.esp + 0xB8u, 0x5u);  // 0062DB5F mov dword ptr [esp+0xB8], 0x05
    CallAt(c, R32(0x9221DCu), 0x0062DB70);  // 0062DB6A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DB70 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0062DB73 lea ecx, [esp+0x28]
    c.ebp = c.eax;  // 0062DB77 mov ebp, eax
    W32(c.esp + 0xA4u, c.ebx);  // 0062DB79 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DB85);  // 0062DB80 call 0x0011D640
    Push(c, 0x810FB8u);  // 0062DB85 push 0x810FB8
    c.ecx = c.esp + 0x40u;  // 0062DB8A lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0062DB93);  // 0062DB8E call 0x0011EB50
    Push(c, 0x0u);  // 0062DB93 push 0x00
    Push(c, 0x0u);  // 0062DB95 push 0x00
    Push(c, 0x0u);  // 0062DB97 push 0x00
    c.eax = c.esp + 0x48u;  // 0062DB99 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0062DB9D push eax
    Push(c, c.esi);  // 0062DB9E push esi
    W32(c.esp + 0xB8u, 0x6u);  // 0062DB9F mov dword ptr [esp+0xB8], 0x06
    CallAt(c, R32(0x9221DCu), 0x0062DBB0);  // 0062DBAA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DBB0 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 0062DBB3 lea ecx, [esp+0x3C]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DBB7 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DBC3);  // 0062DBBE call 0x0011D640
    Push(c, 0x810FA4u);  // 0062DBC3 push 0x810FA4
    c.ecx = c.esp + 0x30u;  // 0062DBC8 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0062DBD1);  // 0062DBCC call 0x0011EB50
    c.ecx = R32(c.esp + 0x18u);  // 0062DBD1 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062DBD5 push ecx
    c.edx = c.esp + 0x30u;  // 0062DBD6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0062DBDA push edx
    Push(c, c.esi);  // 0062DBDB push esi
    W32(c.esp + 0xB0u, 0x7u);  // 0062DBDC mov dword ptr [esp+0xB0], 0x07
    CallAt(c, R32(0x922548u), 0x0062DBED);  // 0062DBE7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0062DBED add esp, 0x0C
    c.ecx = c.esp + 0x2Cu;  // 0062DBF0 lea ecx, [esp+0x2C]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DBF4 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DC00);  // 0062DBFB call 0x0011D640
    Push(c, c.esi);  // 0062DC00 push esi
    CallAt(c, 0x0011DB20, 0x0062DC06);  // 0062DC01 call 0x0011DB20
    c.edi = c.eax;  // 0062DC06 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062DC08 add esp, 0x04
    if (c.edi == 0) {  // 0062DC0D jnz 0x0062DC14
        c.edi = 0x922E94u;  // 0062DC0F mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062DC14 push 0x9D222D1
    c.ecx = c.edi;  // 0062DC19 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062DC20);  // 0062DC1B call 0x0011DB70
    if (c.eax == 0) {  // 0062DC22 jnz 0x0062DC36
        c.eax = R32(0x922EC0u);  // 0062DC24 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062DC29 push eax
        Push(c, 0x9D222D1u);  // 0062DC2A push 0x9D222D1
        c.ecx = c.edi;  // 0062DC2F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062DC36);  // 0062DC31 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0062DC36 mov ecx, [eax]
    c.ecx = c.ecx + 1u;  // 0062DC38 inc ecx
    Push(c, 0x10u);  // 0062DC39 push 0x10
    W32(c.eax, c.ecx);  // 0062DC3B mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x0062DC43);  // 0062DC3D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062DC43 add esp, 0x04
    if (c.eax == 0) goto loc_0062E069;  // 0062DC48 jz 0x0062E069
    c.ecx = R32(c.esp + 0xB0u);  // 0062DC4E mov ecx, [esp+0xB0]
    W32(c.eax, 0x7F4A1Cu);  // 0062DC55 mov dword ptr [eax], 0x7F4A1C
    W32(c.eax + 0x4u, 0x621CB0u);  // 0062DC5B mov dword ptr [eax+0x04], 0x621CB0
    W32(c.eax + 0x8u, c.esi);  // 0062DC62 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ecx);  // 0062DC65 mov [eax+0x0C], ecx
    goto loc_0062E06B;  // 0062DC68 jmp 0x0062E06B
loc_0062DC6D:
    Push(c, c.esi);  // 0062DC6D push esi
    CallAt(c, 0x0011DB20, 0x0062DC73);  // 0062DC6E call 0x0011DB20
    c.edi = c.eax;  // 0062DC73 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062DC75 add esp, 0x04
    if (c.edi == 0) {  // 0062DC7A jnz 0x0062DC81
        c.edi = 0x922E94u;  // 0062DC7C mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062DC81 push 0x9D222D1
    c.ecx = c.edi;  // 0062DC86 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062DC8D);  // 0062DC88 call 0x0011DB70
    if (c.eax == 0) {  // 0062DC8F jnz 0x0062DCA3
        c.eax = R32(0x922EC0u);  // 0062DC91 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062DC96 push eax
        Push(c, 0x9D222D1u);  // 0062DC97 push 0x9D222D1
        c.ecx = c.edi;  // 0062DC9C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062DCA3);  // 0062DC9E call 0x0011EA10
    }
    if (R32(c.eax) != 0x1u) goto loc_0062DE70;  // 0062DCA6 jnz 0x0062DE70
    c.edx = R32(c.esp + 0x10u);  // 0062DCAC mov edx, [esp+0x10]
    c.eax = 0u;  // 0062DCB0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x6u)) ? 1u : 0u);  // 0062DCB5 setnle al
    if (c.eax == 0) goto loc_0062DE70;  // 0062DCBA jz 0x0062DE70
    c.edx = c.esp + 0x84u;  // 0062DCC0 lea edx, [esp+0x84]
    Push(c, c.esi);  // 0062DCC7 push esi
    Push(c, c.edx);  // 0062DCC8 push edx
    CallAt(c, R32(0x922B20u), 0x0062DCCF);  // 0062DCC9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062DCCF mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 0062DCD1 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062DCD5 mov edx, [eax+0x04]
    Push(c, 0x44FA0000u);  // 0062DCD8 push 0x44FA0000
    c.ecx = c.esp + 0x74u;  // 0062DCDD lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0062DCE1 push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 0062DCE2 mov [esp+0x7C], edx
    c.eax = R32(c.eax + 0x8u);  // 0062DCE6 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 0062DCE9 push 0x40000000
    Push(c, 0x3F000000u);  // 0062DCEE push 0x3F000000
    W32(c.esp + 0x88u, c.eax);  // 0062DCF3 mov [esp+0x88], eax
    CallAt(c, R32(0x922444u), 0x0062DD00);  // 0062DCFA call [0x00922444]
    Push(c, c.ebp);  // 0062DD00 push ebp
    CallAt(c, R32(0x9221F4u), 0x0062DD07);  // 0062DD01 call [0x009221F4]
    c.esp = c.esp + 0x1Cu;  // 0062DD07 add esp, 0x1C
    Push(c, 0x810F94u);  // 0062DD0A push 0x810F94
    c.ecx = c.esp + 0x4Cu;  // 0062DD0F lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x0062DD18);  // 0062DD13 call 0x0011EB50
    Push(c, 0x0u);  // 0062DD18 push 0x00
    Push(c, 0x0u);  // 0062DD1A push 0x00
    Push(c, 0x0u);  // 0062DD1C push 0x00
    c.edx = c.esp + 0x54u;  // 0062DD1E lea edx, [esp+0x54]
    Push(c, c.edx);  // 0062DD22 push edx
    Push(c, c.esi);  // 0062DD23 push esi
    W32(c.esp + 0xB8u, 0x8u);  // 0062DD24 mov dword ptr [esp+0xB8], 0x08
    CallAt(c, R32(0x9221DCu), 0x0062DD35);  // 0062DD2F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DD35 add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 0062DD38 lea ecx, [esp+0x48]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DD3C mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DD48);  // 0062DD43 call 0x0011D640
    Push(c, 0x810F84u);  // 0062DD48 push 0x810F84
    c.ecx = c.esp + 0x48u;  // 0062DD4D lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0062DD56);  // 0062DD51 call 0x0011EB50
    Push(c, 0x0u);  // 0062DD56 push 0x00
    Push(c, 0x0u);  // 0062DD58 push 0x00
    Push(c, 0x0u);  // 0062DD5A push 0x00
    c.eax = c.esp + 0x50u;  // 0062DD5C lea eax, [esp+0x50]
    Push(c, c.eax);  // 0062DD60 push eax
    Push(c, c.esi);  // 0062DD61 push esi
    W32(c.esp + 0xB8u, 0x9u);  // 0062DD62 mov dword ptr [esp+0xB8], 0x09
    CallAt(c, R32(0x9221DCu), 0x0062DD73);  // 0062DD6D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DD73 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0062DD76 lea ecx, [esp+0x44]
    c.ebp = c.eax;  // 0062DD7A mov ebp, eax
    W32(c.esp + 0xA4u, c.ebx);  // 0062DD7C mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DD88);  // 0062DD83 call 0x0011D640
    Push(c, 0x810FB8u);  // 0062DD88 push 0x810FB8
    c.ecx = c.esp + 0x3Cu;  // 0062DD8D lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0062DD96);  // 0062DD91 call 0x0011EB50
    Push(c, 0x0u);  // 0062DD96 push 0x00
    Push(c, 0x0u);  // 0062DD98 push 0x00
    Push(c, 0x0u);  // 0062DD9A push 0x00
    c.ecx = c.esp + 0x44u;  // 0062DD9C lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0062DDA0 push ecx
    Push(c, c.esi);  // 0062DDA1 push esi
    W32(c.esp + 0xB8u, 0xAu);  // 0062DDA2 mov dword ptr [esp+0xB8], 0x0A
    CallAt(c, R32(0x9221DCu), 0x0062DDB3);  // 0062DDAD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DDB3 add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 0062DDB6 lea ecx, [esp+0x38]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DDBA mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DDC6);  // 0062DDC1 call 0x0011D640
    Push(c, 0x810F70u);  // 0062DDC6 push 0x810F70
    c.ecx = c.esp + 0x44u;  // 0062DDCB lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0062DDD4);  // 0062DDCF call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 0062DDD4 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0062DDD8 push edx
    c.eax = c.esp + 0x44u;  // 0062DDD9 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0062DDDD push eax
    Push(c, c.esi);  // 0062DDDE push esi
    W32(c.esp + 0xB0u, 0xBu);  // 0062DDDF mov dword ptr [esp+0xB0], 0x0B
    CallAt(c, R32(0x922548u), 0x0062DDF0);  // 0062DDEA call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0062DDF0 add esp, 0x0C
    W32(c.esp + 0xA4u, c.ebx);  // 0062DDF3 mov [esp+0xA4], ebx
    c.ecx = c.esp + 0x40u;  // 0062DDFA lea ecx, [esp+0x40]
    CallAt(c, 0x0011D640, 0x0062DE03);  // 0062DDFE call 0x0011D640
    Push(c, c.esi);  // 0062DE03 push esi
    CallAt(c, 0x0011DB20, 0x0062DE09);  // 0062DE04 call 0x0011DB20
    c.edi = c.eax;  // 0062DE09 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062DE0B add esp, 0x04
    if (c.edi == 0) {  // 0062DE10 jnz 0x0062DE17
        c.edi = 0x922E94u;  // 0062DE12 mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062DE17 push 0x9D222D1
    c.ecx = c.edi;  // 0062DE1C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062DE23);  // 0062DE1E call 0x0011DB70
    if (c.eax == 0) {  // 0062DE25 jnz 0x0062DE39
        c.eax = R32(0x922EC0u);  // 0062DE27 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062DE2C push eax
        Push(c, 0x9D222D1u);  // 0062DE2D push 0x9D222D1
        c.ecx = c.edi;  // 0062DE32 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062DE39);  // 0062DE34 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0062DE39 mov ecx, [eax]
    c.ecx = c.ecx + 1u;  // 0062DE3B inc ecx
    Push(c, 0x10u);  // 0062DE3C push 0x10
    W32(c.eax, c.ecx);  // 0062DE3E mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x0062DE46);  // 0062DE40 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062DE46 add esp, 0x04
    if (c.eax == 0) goto loc_0062E069;  // 0062DE4B jz 0x0062E069
    c.ecx = R32(c.esp + 0xB0u);  // 0062DE51 mov ecx, [esp+0xB0]
    W32(c.eax, 0x7F4A1Cu);  // 0062DE58 mov dword ptr [eax], 0x7F4A1C
    W32(c.eax + 0x4u, 0x621CB0u);  // 0062DE5E mov dword ptr [eax+0x04], 0x621CB0
    W32(c.eax + 0x8u, c.esi);  // 0062DE65 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ecx);  // 0062DE68 mov [eax+0x0C], ecx
    goto loc_0062E06B;  // 0062DE6B jmp 0x0062E06B
loc_0062DE70:
    Push(c, c.esi);  // 0062DE70 push esi
    CallAt(c, 0x0011DB20, 0x0062DE76);  // 0062DE71 call 0x0011DB20
    c.edi = c.eax;  // 0062DE76 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062DE78 add esp, 0x04
    if (c.edi == 0) {  // 0062DE7D jnz 0x0062DE84
        c.edi = 0x922E94u;  // 0062DE7F mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062DE84 push 0x9D222D1
    c.ecx = c.edi;  // 0062DE89 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062DE90);  // 0062DE8B call 0x0011DB70
    if (c.eax == 0) {  // 0062DE92 jnz 0x0062DEA6
        c.eax = R32(0x922EC0u);  // 0062DE94 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062DE99 push eax
        Push(c, 0x9D222D1u);  // 0062DE9A push 0x9D222D1
        c.ecx = c.edi;  // 0062DE9F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062DEA6);  // 0062DEA1 call 0x0011EA10
    }
    if (R32(c.eax) != 0x2u) goto loc_0062E083;  // 0062DEA9 jnz 0x0062E083
    c.edx = R32(c.esp + 0x10u);  // 0062DEAF mov edx, [esp+0x10]
    c.eax = 0u;  // 0062DEB3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x9u)) ? 1u : 0u);  // 0062DEB8 setnle al
    if (c.eax == 0) goto loc_0062E083;  // 0062DEBD jz 0x0062E083
    c.edx = c.esp + 0x90u;  // 0062DEC3 lea edx, [esp+0x90]
    Push(c, c.esi);  // 0062DECA push esi
    Push(c, c.edx);  // 0062DECB push edx
    CallAt(c, R32(0x922B20u), 0x0062DED2);  // 0062DECC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062DED2 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 0062DED4 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062DED8 mov edx, [eax+0x04]
    Push(c, 0x44FA0000u);  // 0062DEDB push 0x44FA0000
    c.ecx = c.esp + 0x68u;  // 0062DEE0 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0062DEE4 push ecx
    W32(c.esp + 0x70u, c.edx);  // 0062DEE5 mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 0062DEE9 mov eax, [eax+0x08]
    Push(c, 0x40200000u);  // 0062DEEC push 0x40200000
    Push(c, 0x3F333333u);  // 0062DEF1 push 0x3F333333
    W32(c.esp + 0x7Cu, c.eax);  // 0062DEF6 mov [esp+0x7C], eax
    CallAt(c, R32(0x922444u), 0x0062DF00);  // 0062DEFA call [0x00922444]
    Push(c, c.ebp);  // 0062DF00 push ebp
    CallAt(c, R32(0x9221F4u), 0x0062DF07);  // 0062DF01 call [0x009221F4]
    c.esp = c.esp + 0x1Cu;  // 0062DF07 add esp, 0x1C
    Push(c, 0x810F60u);  // 0062DF0A push 0x810F60
    c.ecx = c.esp + 0x24u;  // 0062DF0F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0062DF18);  // 0062DF13 call 0x0011EB50
    Push(c, 0x0u);  // 0062DF18 push 0x00
    Push(c, 0x0u);  // 0062DF1A push 0x00
    Push(c, 0x0u);  // 0062DF1C push 0x00
    c.edx = c.esp + 0x2Cu;  // 0062DF1E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0062DF22 push edx
    Push(c, c.esi);  // 0062DF23 push esi
    W32(c.esp + 0xB8u, 0xCu);  // 0062DF24 mov dword ptr [esp+0xB8], 0x0C
    CallAt(c, R32(0x9221DCu), 0x0062DF35);  // 0062DF2F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DF35 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0062DF38 lea ecx, [esp+0x20]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DF3C mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DF48);  // 0062DF43 call 0x0011D640
    Push(c, 0x80E618u);  // 0062DF48 push 0x80E618
    c.ecx = c.esp + 0x38u;  // 0062DF4D lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0062DF56);  // 0062DF51 call 0x0011EB50
    Push(c, 0x0u);  // 0062DF56 push 0x00
    Push(c, 0x0u);  // 0062DF58 push 0x00
    Push(c, 0x0u);  // 0062DF5A push 0x00
    c.eax = c.esp + 0x40u;  // 0062DF5C lea eax, [esp+0x40]
    Push(c, c.eax);  // 0062DF60 push eax
    Push(c, c.esi);  // 0062DF61 push esi
    W32(c.esp + 0xB8u, 0xDu);  // 0062DF62 mov dword ptr [esp+0xB8], 0x0D
    CallAt(c, R32(0x9221DCu), 0x0062DF73);  // 0062DF6D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DF73 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 0062DF76 lea ecx, [esp+0x34]
    c.ebp = c.eax;  // 0062DF7A mov ebp, eax
    W32(c.esp + 0xA4u, c.ebx);  // 0062DF7C mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DF88);  // 0062DF83 call 0x0011D640
    Push(c, 0x810FB8u);  // 0062DF88 push 0x810FB8
    c.ecx = c.esp + 0x28u;  // 0062DF8D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0062DF96);  // 0062DF91 call 0x0011EB50
    Push(c, 0x0u);  // 0062DF96 push 0x00
    Push(c, 0x0u);  // 0062DF98 push 0x00
    Push(c, 0x0u);  // 0062DF9A push 0x00
    c.ecx = c.esp + 0x30u;  // 0062DF9C lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0062DFA0 push ecx
    Push(c, c.esi);  // 0062DFA1 push esi
    W32(c.esp + 0xB8u, 0xEu);  // 0062DFA2 mov dword ptr [esp+0xB8], 0x0E
    CallAt(c, R32(0x9221DCu), 0x0062DFB3);  // 0062DFAD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DFB3 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0062DFB6 lea ecx, [esp+0x24]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DFBA mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DFC6);  // 0062DFC1 call 0x0011D640
    Push(c, 0x80E628u);  // 0062DFC6 push 0x80E628
    c.ecx = c.esp + 0x20u;  // 0062DFCB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0062DFD4);  // 0062DFCF call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 0062DFD4 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0062DFD8 push edx
    c.eax = c.esp + 0x20u;  // 0062DFD9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0062DFDD push eax
    Push(c, c.esi);  // 0062DFDE push esi
    W32(c.esp + 0xB0u, 0xFu);  // 0062DFDF mov dword ptr [esp+0xB0], 0x0F
    CallAt(c, R32(0x922548u), 0x0062DFF0);  // 0062DFEA call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0062DFF0 add esp, 0x0C
    W32(c.esp + 0xA4u, c.ebx);  // 0062DFF3 mov [esp+0xA4], ebx
    c.ecx = c.esp + 0x1Cu;  // 0062DFFA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x0062E003);  // 0062DFFE call 0x0011D640
    Push(c, c.esi);  // 0062E003 push esi
    CallAt(c, 0x0011DB20, 0x0062E009);  // 0062E004 call 0x0011DB20
    c.edi = c.eax;  // 0062E009 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062E00B add esp, 0x04
    if (c.edi == 0) {  // 0062E010 jnz 0x0062E017
        c.edi = 0x922E94u;  // 0062E012 mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062E017 push 0x9D222D1
    c.ecx = c.edi;  // 0062E01C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062E023);  // 0062E01E call 0x0011DB70
    if (c.eax == 0) {  // 0062E025 jnz 0x0062E039
        c.eax = R32(0x922EC0u);  // 0062E027 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062E02C push eax
        Push(c, 0x9D222D1u);  // 0062E02D push 0x9D222D1
        c.ecx = c.edi;  // 0062E032 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062E039);  // 0062E034 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0062E039 mov ecx, [eax]
    c.ecx = c.ecx + 1u;  // 0062E03B inc ecx
    Push(c, 0x10u);  // 0062E03C push 0x10
    W32(c.eax, c.ecx);  // 0062E03E mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x0062E046);  // 0062E040 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062E046 add esp, 0x04
    if (c.eax == 0) goto loc_0062E069;  // 0062E04B jz 0x0062E069
    c.ecx = R32(c.esp + 0xB0u);  // 0062E04D mov ecx, [esp+0xB0]
    W32(c.eax, 0x7F4A1Cu);  // 0062E054 mov dword ptr [eax], 0x7F4A1C
    W32(c.eax + 0x4u, 0x621CB0u);  // 0062E05A mov dword ptr [eax+0x04], 0x621CB0
    W32(c.eax + 0x8u, c.esi);  // 0062E061 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ecx);  // 0062E064 mov [eax+0x0C], ecx
    goto loc_0062E06B;  // 0062E067 jmp 0x0062E06B
loc_0062E069:
    c.eax = 0u;  // 0062E069 xor eax, eax
loc_0062E06B:
    Push(c, 0x0u);  // 0062E06B push 0x00
    Push(c, c.eax);  // 0062E06D push eax
    Push(c, c.esi);  // 0062E06E push esi
    Push(c, 0x0u);  // 0062E06F push 0x00
    Push(c, 0x0u);  // 0062E071 push 0x00
    Push(c, 0x0u);  // 0062E073 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062E07B);  // 0062E075 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062E07B add esp, 0x18
    goto loc_0062DA30;  // 0062E07E jmp 0x0062DA30
loc_0062E083:
    Push(c, c.esi);  // 0062E083 push esi
    CallAt(c, 0x0011DB20, 0x0062E089);  // 0062E084 call 0x0011DB20
    c.edi = c.eax;  // 0062E089 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062E08B add esp, 0x04
    if (c.edi == 0) {  // 0062E090 jnz 0x0062E097
        c.edi = 0x922E94u;  // 0062E092 mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062E097 push 0x9D222D1
    c.ecx = c.edi;  // 0062E09C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062E0A3);  // 0062E09E call 0x0011DB70
    if (c.eax == 0) {  // 0062E0A5 jnz 0x0062E0B9
        c.eax = R32(0x922EC0u);  // 0062E0A7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062E0AC push eax
        Push(c, 0x9D222D1u);  // 0062E0AD push 0x9D222D1
        c.ecx = c.edi;  // 0062E0B2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062E0B9);  // 0062E0B4 call 0x0011EA10
    }
    if (R32(c.eax) != 0x3u) goto loc_0062DA30;  // 0062E0BC jnz 0x0062DA30
    c.ecx = R32(c.esp + 0x9Cu);  // 0062E0C2 mov ecx, [esp+0x9C]
    c.edi = Pop(c);  // 0062E0C9 pop edi
    c.esi = Pop(c);  // 0062E0CA pop esi
    c.ebp = Pop(c);  // 0062E0CB pop ebp
    W32(c.fs_base, c.ecx);  // 0062E0CC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062E0D3 pop ebx
    c.esp = c.esp + 0x98u;  // 0062E0D4 add esp, 0x98
    return Ret(c);  // 0062E0DA ret
}

// BroLvl_piano_lupo__event2_house_esplode_WaitTillLoop_630230 (00630230): the texts ev2_house_esplode1_setup_trig, piano_lupo::event2_house_esplode, ev2_house_esplode1, ev2_wave2_house1, ev2_wave2_house1_d, ev1_truck_blowup1, ev1_truck_blowup2, script_model, v_gmctruck_cover, ev2_house_esplode1_damage_trig, vehicle_explode, ev2_fuel_fires, ev2_barrels1, ev2_barrels2, ev2_barrels3, v_GMCtruck_cover_d1, cant_lose, PIANO_LUPO_DEPOT_FAIL; calls ScriptString_FromText, Scr_HashName, ScriptString_Release, Scr_WaitTill, Scr_Wait, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9221C4, 0x9221C0, 0x922928, 0x92216C, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922548, 0x922568, 0x9221A4, 0x922564, 0x9221DC, 0x9222C4, 0x922364, 0x9222DC, 0x922438; a loop; an SEH frame
void BroLvl_piano_lupo__event2_house_esplode_WaitTillLoop_630230(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00630230 push 0xFFFFFFFF
    Push(c, 0x355ED9u);  // 00630232 push 0x355ED9
    c.eax = R32(c.fs_base);  // 00630237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063023D push eax
    W32(c.fs_base, c.esp);  // 0063023E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00630245 sub esp, 0x38
    Push(c, c.ebx);  // 00630248 push ebx
    Push(c, c.ebp);  // 00630249 push ebp
    Push(c, c.esi);  // 0063024A push esi
    Push(c, c.edi);  // 0063024B push edi
    Push(c, 0x811294u);  // 0063024C push 0x811294
    c.ecx = c.esp + 0x14u;  // 00630251 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063025A);  // 00630255 call 0x0011EB50
    Push(c, 0x0u);  // 0063025A push 0x00
    Push(c, 0x0u);  // 0063025C push 0x00
    Push(c, 0x0u);  // 0063025E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00630260 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00630264 push 0xD786B4C
    Push(c, c.eax);  // 00630269 push eax
    W32(c.esp + 0x64u, 0x0u);  // 0063026A mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x00630278);  // 00630272 call [0x009221C4]
    c.ecx = c.esp + 0x34u;  // 00630278 lea ecx, [esp+0x34]
    Push(c, 0x811270u);  // 0063027C push 0x811270
    Push(c, c.ecx);  // 00630281 push ecx
    c.esi = c.eax;  // 00630282 mov esi, eax
    CallAt(c, 0x0011D890, 0x00630289);  // 00630284 call 0x0011D890
    c.eax = R32(c.eax);  // 00630289 mov eax, [eax]
    Push(c, c.eax);  // 0063028B push eax
    Push(c, 0xE2A210CFu);  // 0063028C push 0xE2A210CF
    Push(c, c.esi);  // 00630291 push esi
    CallAt(c, R32(0x9221C0u), 0x00630298);  // 00630292 call [0x009221C0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00630298 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0063029B add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0063029E lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 006302A2 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006302AB);  // 006302A6 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006302AB mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006302B2 jz 0x006302B9
        c.eax = c.eax + 0x4u;  // 006302B4 add eax, 0x04
        goto loc_006302BB;  // 006302B7 jmp 0x006302BB
    }
    c.eax = 0u;  // 006302B9 xor eax, eax
loc_006302BB:
    c.esi = R32(c.eax);  // 006302BB mov esi, [eax]
    Push(c, 0xCu);  // 006302BD push 0x0C
    CallAt(c, R32(0x922928u), 0x006302C5);  // 006302BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006302C5 add esp, 0x04
    if (c.eax != 0) {  // 006302CA jz 0x006302DE
        W32(c.eax, 0x7F5BA0u);  // 006302CC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62FCB0u);  // 006302D2 mov dword ptr [eax+0x04], 0x62FCB0
        W32(c.eax + 0x8u, c.esi);  // 006302D9 mov [eax+0x08], esi
        goto loc_006302E0;  // 006302DC jmp 0x006302E0
    }
    c.eax = 0u;  // 006302DE xor eax, eax
loc_006302E0:
    Push(c, 0x0u);  // 006302E0 push 0x00
    Push(c, c.eax);  // 006302E2 push eax
    Push(c, c.esi);  // 006302E3 push esi
    Push(c, 0x0u);  // 006302E4 push 0x00
    Push(c, 0x0u);  // 006302E6 push 0x00
    Push(c, 0x0u);  // 006302E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006302F0);  // 006302EA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006302F0 add esp, 0x18
    Push(c, 0x81125Cu);  // 006302F3 push 0x81125C
    c.ecx = c.esp + 0x14u;  // 006302F8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630301);  // 006302FC call 0x0011EB50
    Push(c, 0x0u);  // 00630301 push 0x00
    Push(c, 0x0u);  // 00630303 push 0x00
    Push(c, 0x0u);  // 00630305 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00630307 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063030B push 0xD786B4C
    Push(c, c.edx);  // 00630310 push edx
    W32(c.esp + 0x64u, 0x1u);  // 00630311 mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x0063031F);  // 00630319 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063031F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00630322 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 00630326 mov [esp+0x20], eax
    W32(c.esp + 0x50u, c.ebx);  // 0063032A mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00630333);  // 0063032E call 0x0011D640
    Push(c, 0x811248u);  // 00630333 push 0x811248
    c.ecx = c.esp + 0x14u;  // 00630338 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630341);  // 0063033C call 0x0011EB50
    Push(c, 0x0u);  // 00630341 push 0x00
    Push(c, 0x0u);  // 00630343 push 0x00
    Push(c, 0x0u);  // 00630345 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00630347 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063034B push 0xD786B4C
    Push(c, c.eax);  // 00630350 push eax
    W32(c.esp + 0x64u, 0x2u);  // 00630351 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x0063035F);  // 00630359 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063035F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00630362 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 00630366 mov [esp+0x1C], eax
    W32(c.esp + 0x50u, c.ebx);  // 0063036A mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00630373);  // 0063036E call 0x0011D640
    Push(c, 0x811234u);  // 00630373 push 0x811234
    c.ecx = c.esp + 0x14u;  // 00630378 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630381);  // 0063037C call 0x0011EB50
    Push(c, 0x0u);  // 00630381 push 0x00
    Push(c, 0x0u);  // 00630383 push 0x00
    Push(c, 0x0u);  // 00630385 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00630387 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063038B push 0xD786B4C
    Push(c, c.ecx);  // 00630390 push ecx
    W32(c.esp + 0x64u, 0x3u);  // 00630391 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x0063039F);  // 00630399 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063039F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006303A2 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006303A6 mov [esp+0x18], eax
    W32(c.esp + 0x50u, c.ebx);  // 006303AA mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006303B3);  // 006303AE call 0x0011D640
    Push(c, 0x811220u);  // 006303B3 push 0x811220
    c.ecx = c.esp + 0x14u;  // 006303B8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006303C1);  // 006303BC call 0x0011EB50
    Push(c, 0x0u);  // 006303C1 push 0x00
    Push(c, 0x0u);  // 006303C3 push 0x00
    Push(c, 0x0u);  // 006303C5 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006303C7 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006303CB push 0xD786B4C
    Push(c, c.edx);  // 006303D0 push edx
    W32(c.esp + 0x64u, 0x4u);  // 006303D1 mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x006303DF);  // 006303D9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006303DF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006303E2 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006303E6 mov esi, eax
    W32(c.esp + 0x50u, c.ebx);  // 006303E8 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006303F1);  // 006303EC call 0x0011D640
    Push(c, 0x81120Cu);  // 006303F1 push 0x81120C
    c.ecx = c.esp + 0x14u;  // 006303F6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006303FF);  // 006303FA call 0x0011EB50
    W32(c.esp + 0x50u, 0x5u);  // 006303FF mov dword ptr [esp+0x50], 0x05
    Push(c, 0x0u);  // 00630407 push 0x00
    Push(c, 0x0u);  // 00630409 push 0x00
    Push(c, 0x0u);  // 0063040B push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063040D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00630411 push 0xD786B4C
    Push(c, c.eax);  // 00630416 push eax
    CallAt(c, R32(0x9221C4u), 0x0063041D);  // 00630417 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063041D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00630420 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00630424 mov edi, eax
    W32(c.esp + 0x50u, c.ebx);  // 00630426 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x0063042F);  // 0063042A call 0x0011D640
    Push(c, 0x83AB98u);  // 0063042F push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00630434 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063043D);  // 00630438 call 0x0011EB50
    c.ecx = c.esp + 0x3Cu;  // 0063043D lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 00630441 push esi
    Push(c, c.ecx);  // 00630442 push ecx
    W32(c.esp + 0x58u, 0x6u);  // 00630443 mov dword ptr [esp+0x58], 0x06
    CallAt(c, R32(0x922B20u), 0x00630451);  // 0063044B call [0x00922B20]
    c.edx = R32(c.eax);  // 00630451 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00630453 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00630457 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0063045A mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0063045E mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00630461 mov eax, [0x00921F04]
    W32(c.esp + 0x40u, c.edx);  // 00630466 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x844u);  // 0063046A mov eax, [eax+0x844]
    Push(c, c.eax);  // 00630470 push eax
    c.ecx = c.esp + 0x3Cu;  // 00630471 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00630475 push ecx
    c.edx = c.esp + 0x20u;  // 00630476 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0063047A push edx
    CallAt(c, R32(0x9222F0u), 0x00630481);  // 0063047B call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00630481 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00630484 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00630488 mov ebp, eax
    W32(c.esp + 0x50u, c.ebx);  // 0063048A mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00630493);  // 0063048E call 0x0011D640
    Push(c, 0x83AB98u);  // 00630493 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00630498 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006304A1);  // 0063049C call 0x0011EB50
    c.eax = c.esp + 0x3Cu;  // 006304A1 lea eax, [esp+0x3C]
    Push(c, c.edi);  // 006304A5 push edi
    Push(c, c.eax);  // 006304A6 push eax
    W32(c.esp + 0x58u, 0x7u);  // 006304A7 mov dword ptr [esp+0x58], 0x07
    CallAt(c, R32(0x922B20u), 0x006304B5);  // 006304AF call [0x00922B20]
    c.ecx = R32(c.eax);  // 006304B5 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 006304B7 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 006304BB mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006304BE mov ecx, [0x00921F04]
    W32(c.esp + 0x3Cu, c.edx);  // 006304C4 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 006304C8 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 006304CB mov [esp+0x40], eax
    c.eax = R32(c.ecx + 0x844u);  // 006304CF mov eax, [ecx+0x844]
    Push(c, c.eax);  // 006304D5 push eax
    c.edx = c.esp + 0x3Cu;  // 006304D6 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006304DA push edx
    c.eax = c.esp + 0x20u;  // 006304DB lea eax, [esp+0x20]
    Push(c, c.eax);  // 006304DF push eax
    CallAt(c, R32(0x9222F0u), 0x006304E6);  // 006304E0 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006304E6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006304E9 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006304ED mov ebx, eax
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006304EF mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006304FC);  // 006304F7 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 006304FC lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 00630500 push esi
    Push(c, c.ecx);  // 00630501 push ecx
    CallAt(c, R32(0x922BA0u), 0x00630508);  // 00630502 call [0x00922BA0]
    Push(c, c.ecx);  // 00630508 push ecx
    c.ecx = R32(c.eax);  // 00630509 mov ecx, [eax]
    c.edx = c.esp;  // 0063050B mov edx, esp
    W32(c.edx, c.ecx);  // 0063050D mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0063050F mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00630512 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00630515 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 00630518 mov [edx+0x08], eax
    Push(c, c.ebp);  // 0063051B push ebp
    CallAt(c, R32(0x922BA4u), 0x00630522);  // 0063051C call [0x00922BA4]
    c.ecx = c.esp + 0x4Cu;  // 00630522 lea ecx, [esp+0x4C]
    Push(c, c.edi);  // 00630526 push edi
    Push(c, c.ecx);  // 00630527 push ecx
    CallAt(c, R32(0x922BA0u), 0x0063052E);  // 00630528 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0063052E mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 00630530 add esp, 0x0C
    c.edx = c.esp;  // 00630533 mov edx, esp
    W32(c.edx, c.ecx);  // 00630535 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00630537 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0063053A mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0063053D mov [edx+0x04], ecx
    Push(c, c.ebx);  // 00630540 push ebx
    W32(c.edx + 0x8u, c.eax);  // 00630541 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0063054A);  // 00630544 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0063054A add esp, 0x10
    Push(c, 0x80434Cu);  // 0063054D push 0x80434C
    c.ecx = c.esp + 0x14u;  // 00630552 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063055B);  // 00630556 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0063055B mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x844u);  // 00630561 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00630567 push eax
    c.edx = c.esp + 0x14u;  // 00630568 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0063056C push edx
    Push(c, c.ebp);  // 0063056D push ebp
    W32(c.esp + 0x5Cu, 0x8u);  // 0063056E mov dword ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x922548u), 0x0063057C);  // 00630576 call [0x00922548]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0063057C or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0063057F add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00630582 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00630586 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0063058F);  // 0063058A call 0x0011D640
    Push(c, 0x80434Cu);  // 0063058F push 0x80434C
    c.ecx = c.esp + 0x14u;  // 00630594 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063059D);  // 00630598 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0063059D mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x844u);  // 006305A2 mov eax, [eax+0x844]
    Push(c, c.eax);  // 006305A8 push eax
    c.ecx = c.esp + 0x14u;  // 006305A9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006305AD push ecx
    Push(c, c.ebx);  // 006305AE push ebx
    W32(c.esp + 0x5Cu, 0x9u);  // 006305AF mov dword ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x922548u), 0x006305BD);  // 006305B7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006305BD add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006305C0 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 006305C4 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006305CD);  // 006305C8 call 0x0011D640
    c.esi = R32(c.esp + 0x18u);  // 006305CD mov esi, [esp+0x18]
    Push(c, c.esi);  // 006305D1 push esi
    CallAt(c, R32(0x922568u), 0x006305D8);  // 006305D2 call [0x00922568]
    c.eax = R32(0x921F04u);  // 006305D8 mov eax, [0x00921F04]
    c.ebp = 0u;  // 006305DD xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 006305DF add esp, 0x04
    if (c.eax != c.ebp) {  // 006305E4 jz 0x006305EB
        c.eax = c.eax + 0x4u;  // 006305E6 add eax, 0x04
        goto loc_006305ED;  // 006305E9 jmp 0x006305ED
    }
    c.eax = 0u;  // 006305EB xor eax, eax
loc_006305ED:
    c.eax = R32(c.eax);  // 006305ED mov eax, [eax]
    Push(c, 0xD981F7EBu);  // 006305EF push 0xD981F7EB
    Push(c, c.eax);  // 006305F4 push eax
    CallAt(c, R32(0x9221A4u), 0x006305FB);  // 006305F5 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 006305FB mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00630600 add esp, 0x08
    if (c.eax != c.ebp) {  // 00630605 jz 0x0063060C
        c.ecx = c.eax + 0x4u;  // 00630607 lea ecx, [eax+0x04]
        goto loc_0063060E;  // 0063060A jmp 0x0063060E
    }
    c.ecx = 0u;  // 0063060C xor ecx, ecx
loc_0063060E:
    c.edx = R32(c.ecx);  // 0063060E mov edx, [ecx]
    c.eax = 0xF8B232B1u;  // 00630610 mov eax, 0xF8B232B1
    Push(c, c.eax);  // 00630615 push eax
    Push(c, c.ecx);  // 00630616 push ecx
    c.eax = c.esp;  // 00630617 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00630619 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0063061D mov [eax], edx
    CallAt(c, 0x0011E570, 0x00630624);  // 0063061F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00630624 add esp, 0x08
    Push(c, 0x8111ECu);  // 00630627 push 0x8111EC
    c.ecx = c.esp + 0x14u;  // 0063062C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630635);  // 00630630 call 0x0011EB50
    Push(c, c.ebp);  // 00630635 push ebp
    Push(c, c.ebp);  // 00630636 push ebp
    Push(c, c.ebp);  // 00630637 push ebp
    c.eax = c.esp + 0x1Cu;  // 00630638 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063063C push 0xD786B4C
    Push(c, c.eax);  // 00630641 push eax
    W32(c.esp + 0x64u, 0xAu);  // 00630642 mov dword ptr [esp+0x64], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00630650);  // 0063064A call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00630650 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00630653 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00630656 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063065A mov edi, eax
    W32(c.esp + 0x50u, c.ebx);  // 0063065C mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00630665);  // 00630660 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00630665 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0063066A push eax
    Push(c, c.ecx);  // 0063066B push ecx
    c.eax = c.esp;  // 0063066C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0063066E mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00630672 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00630679);  // 00630674 call 0x0011E570
    c.ecx = R32(c.esp + 0x24u);  // 00630679 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0063067D push ecx
    CallAt(c, R32(0x922568u), 0x00630684);  // 0063067E call [0x00922568]
    Push(c, c.esi);  // 00630684 push esi
    CallAt(c, R32(0x922564u), 0x0063068B);  // 00630685 call [0x00922564]
    c.esp = c.esp + 0x10u;  // 0063068B add esp, 0x10
    Push(c, 0x7F4E40u);  // 0063068E push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 00630693 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063069C);  // 00630697 call 0x0011EB50
    c.eax = R32(c.esp + 0x20u);  // 0063069C mov eax, [esp+0x20]
    Push(c, c.ebp);  // 006306A0 push ebp
    Push(c, c.ebp);  // 006306A1 push ebp
    Push(c, c.ebp);  // 006306A2 push ebp
    c.edx = c.esp + 0x1Cu;  // 006306A3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006306A7 push edx
    Push(c, c.eax);  // 006306A8 push eax
    W32(c.esp + 0x64u, 0xBu);  // 006306A9 mov dword ptr [esp+0x64], 0x0B
    CallAt(c, R32(0x9221DCu), 0x006306B7);  // 006306B1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006306B7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006306BA lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 006306BE mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006306C7);  // 006306C2 call 0x0011D640
    Push(c, c.ebp);  // 006306C7 push ebp
    Push(c, 0xFD719613u);  // 006306C8 push 0xFD719613
    Push(c, 0x2u);  // 006306CD push 0x02
    CallAt(c, R32(0x9222C4u), 0x006306D5);  // 006306CF call [0x009222C4]
    Push(c, 0x611189CDu);  // 006306D5 push 0x611189CD
    CallAt(c, R32(0x922364u), 0x006306E0);  // 006306DA call [0x00922364]
    Push(c, 0x40A00000u);  // 006306E0 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006306EA);  // 006306E5 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 006306EA add esp, 0x14
    c.eax = 0xE2A210CFu;  // 006306ED mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006306F2 push eax
    Push(c, c.ecx);  // 006306F3 push ecx
    c.eax = c.esp;  // 006306F4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006306F6 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 006306FA mov [eax], edi
    CallAt(c, 0x0011E570, 0x00630701);  // 006306FC call 0x0011E570
    Push(c, 0x40A00000u);  // 00630701 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0063070B);  // 00630706 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0063070B add esp, 0x0C
    c.eax = 0xE2A210CFu;  // 0063070E mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00630713 push eax
    Push(c, c.ecx);  // 00630714 push ecx
    W32(c.esp + 0x28u, c.esp);  // 00630715 mov [esp+0x28], esp
    c.eax = c.esp;  // 00630719 mov eax, esp
    W32(c.eax, c.edi);  // 0063071B mov [eax], edi
    CallAt(c, 0x0011E570, 0x00630722);  // 0063071D call 0x0011E570
    Push(c, c.ebp);  // 00630722 push ebp
    Push(c, 0xFD719614u);  // 00630723 push 0xFD719614
    Push(c, 0x2u);  // 00630728 push 0x02
    CallAt(c, R32(0x9222C4u), 0x00630730);  // 0063072A call [0x009222C4]
    Push(c, 0x616189CDu);  // 00630730 push 0x616189CD
    CallAt(c, R32(0x922364u), 0x0063073B);  // 00630735 call [0x00922364]
    c.esp = c.esp + 0x18u;  // 0063073B add esp, 0x18
    W32(c.esp + 0x24u, c.ebp);  // 0063073E mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00630742 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00630746 mov [esp+0x2C], ebp
    Push(c, 0x8111DCu);  // 0063074A push 0x8111DC
    c.ecx = c.esp + 0x14u;  // 0063074F lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0xCu);  // 00630753 mov dword ptr [esp+0x54], 0x0C
    CallAt(c, 0x0011EB50, 0x00630760);  // 0063075B call 0x0011EB50
    Push(c, c.ebp);  // 00630760 push ebp
    c.ecx = c.esp + 0x28u;  // 00630761 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00630765 push ecx
    c.eax = 0xD786B4Cu;  // 00630766 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0063076B push eax
    c.edx = c.esp + 0x1Cu;  // 0063076C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00630770 push edx
    W8(c.esp + 0x60u, uint8_t(0xDu));  // 00630771 mov byte ptr [esp+0x60], 0x0D
    CallAt(c, 0x0011F5D0, 0x0063077B);  // 00630776 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0063077B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0063077E lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 00630782 mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x0063078C);  // 00630787 call 0x0011D640
    c.edx = R32(c.esp + 0x2Cu);  // 0063078C mov edx, [esp+0x2C]
    c.eax = 0u;  // 00630790 xor eax, eax
    c.esi = 0u;  // 00630792 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00630796 setnle al
    if (c.eax == c.ebp) goto loc_006308EA;  // 0063079B jz 0x006308EA
loc_006307A1:
    if (c.esi != c.ebp) {  // 006307A3 jz 0x006307AA
        if (c.esi != 0x2u) goto loc_00630806;  // 006307A8 jnz 0x00630806
    }
    Push(c, 0x7F4E40u);  // 006307AA push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 006307AF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006307B8);  // 006307B3 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x50u, uint8_t(0xEu));  // 006307BC mov byte ptr [esp+0x50], 0x0E
    if (ua < ub) {  // 006307C1 jnb 0x006307CC
        c.eax = R32(c.esp + 0x24u);  // 006307C3 mov eax, [esp+0x24]
        c.eax = c.eax + c.esi * 4;  // 006307C7 lea eax, [eax+esi*4]
        goto loc_006307E4;  // 006307CA jmp 0x006307E4
    }
    c.eax = c.esi + 0x1u;  // 006307CC lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006307CF lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006307D2 push ecx
    Push(c, c.eax);  // 006307D3 push eax
    c.ecx = c.esp + 0x2Cu;  // 006307D4 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006307DD);  // 006307D8 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 006307DD mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 006307E1 lea eax, [edx+esi*4]
loc_006307E4:
    c.eax = R32(c.eax);  // 006307E4 mov eax, [eax]
    Push(c, c.ebp);  // 006307E6 push ebp
    Push(c, c.ebp);  // 006307E7 push ebp
    Push(c, c.ebp);  // 006307E8 push ebp
    c.ecx = c.esp + 0x1Cu;  // 006307E9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006307ED push ecx
    Push(c, c.eax);  // 006307EE push eax
    CallAt(c, R32(0x9221DCu), 0x006307F5);  // 006307EF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006307F5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006307F8 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 006307FC mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x00630806);  // 00630801 call 0x0011D640
loc_00630806:
    c.eax = 0u;  // 00630806 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x3u)) ? 1u : 0u);  // 0063080B setl al
    if (c.eax == c.ebp) goto loc_006308C6;  // 00630810 jz 0x006308C6
    if (c.esi >= R32(c.esp + 0x2Cu)) {  // 0063081A jb 0x0063082D
        c.eax = c.esi + 0x1u;  // 0063081C lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0063081F lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00630822 push ecx
        Push(c, c.eax);  // 00630823 push eax
        c.ecx = c.esp + 0x2Cu;  // 00630824 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0063082D);  // 00630828 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 0063082D mov edx, [esp+0x24]
    c.ebx = R32(c.edx + c.esi * 4);  // 00630831 mov ebx, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 00630834 lea eax, [edx+esi*4]
    Push(c, 0xCu);  // 00630837 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063083F);  // 00630839 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063083F add esp, 0x04
    if (c.eax != c.ebp) {  // 00630844 jz 0x00630858
        W32(c.eax, 0x7F5BA0u);  // 00630846 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60B390u);  // 0063084C mov dword ptr [eax+0x04], 0x60B390
        W32(c.eax + 0x8u, c.ebx);  // 00630853 mov [eax+0x08], ebx
        goto loc_0063085A;  // 00630856 jmp 0x0063085A
    }
    c.eax = 0u;  // 00630858 xor eax, eax
loc_0063085A:
    Push(c, c.ebp);  // 0063085A push ebp
    Push(c, c.eax);  // 0063085B push eax
    Push(c, c.ebx);  // 0063085C push ebx
    Push(c, c.ebp);  // 0063085D push ebp
    Push(c, c.ebp);  // 0063085E push ebp
    Push(c, c.ebp);  // 0063085F push ebp
    CallAt(c, R32(0x92216Cu), 0x00630866);  // 00630860 call [0x0092216C]
    c.eax = R32(c.esp + 0x44u);  // 00630866 mov eax, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0063086A add esp, 0x18
    if (c.esi < c.eax) {  // 0063086F jnb 0x0063087A
        c.eax = R32(c.esp + 0x24u);  // 00630871 mov eax, [esp+0x24]
        c.eax = c.eax + c.esi * 4;  // 00630875 lea eax, [eax+esi*4]
        goto loc_00630892;  // 00630878 jmp 0x00630892
    }
    c.eax = c.esi + 0x1u;  // 0063087A lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0063087D lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00630880 push ecx
    Push(c, c.eax);  // 00630881 push eax
    c.ecx = c.esp + 0x2Cu;  // 00630882 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0063088B);  // 00630886 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0063088B mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 0063088F lea eax, [edx+esi*4]
loc_00630892:
    c.ebx = R32(c.eax);  // 00630892 mov ebx, [eax]
    Push(c, 0xCu);  // 00630894 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063089C);  // 00630896 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063089C add esp, 0x04
    if (c.eax != c.ebp) {  // 006308A1 jz 0x006308B5
        W32(c.eax, 0x7F5BA0u);  // 006308A3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60B390u);  // 006308A9 mov dword ptr [eax+0x04], 0x60B390
        W32(c.eax + 0x8u, c.ebx);  // 006308B0 mov [eax+0x08], ebx
        goto loc_006308B7;  // 006308B3 jmp 0x006308B7
    }
    c.eax = 0u;  // 006308B5 xor eax, eax
loc_006308B7:
    Push(c, c.ebp);  // 006308B7 push ebp
    Push(c, c.eax);  // 006308B8 push eax
    Push(c, c.ebx);  // 006308B9 push ebx
    Push(c, c.ebp);  // 006308BA push ebp
    Push(c, c.ebp);  // 006308BB push ebp
    Push(c, c.ebp);  // 006308BC push ebp
    CallAt(c, R32(0x92216Cu), 0x006308C3);  // 006308BD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006308C3 add esp, 0x18
loc_006308C6:
    Push(c, 0x3DCCCCCDu);  // 006308C6 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006308D0);  // 006308CB call 0x0011E4F0
    c.edx = R32(c.esp + 0x30u);  // 006308D0 mov edx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 006308D4 add esp, 0x04
    c.esi = c.esi + 1u;  // 006308D7 inc esi
    c.eax = 0u;  // 006308D8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006308DC setl al
    if (c.eax != c.ebp) goto loc_006307A1;  // 006308E1 jnz 0x006307A1
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006308E7 or ebx, 0xFFFFFFFF
loc_006308EA:
    Push(c, 0x8111CCu);  // 006308EA push 0x8111CC
    c.ecx = c.esp + 0x14u;  // 006308EF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006308F8);  // 006308F3 call 0x0011EB50
    Push(c, c.ebp);  // 006308F8 push ebp
    Push(c, c.ebp);  // 006308F9 push ebp
    Push(c, c.ebp);  // 006308FA push ebp
    c.eax = c.esp + 0x1Cu;  // 006308FB lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006308FF push 0xD786B4C
    Push(c, c.eax);  // 00630904 push eax
    W8(c.esp + 0x64u, uint8_t(0xFu));  // 00630905 mov byte ptr [esp+0x64], 0x0F
    CallAt(c, R32(0x9221C4u), 0x00630910);  // 0063090A call [0x009221C4]
    Push(c, c.eax);  // 00630910 push eax
    CallAt(c, R32(0x922568u), 0x00630917);  // 00630911 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00630917 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0063091A lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 0063091E mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x00630928);  // 00630923 call 0x0011D640
    Push(c, 0x8111BCu);  // 00630928 push 0x8111BC
    c.ecx = c.esp + 0x14u;  // 0063092D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630936);  // 00630931 call 0x0011EB50
    Push(c, c.ebp);  // 00630936 push ebp
    Push(c, c.ebp);  // 00630937 push ebp
    Push(c, c.ebp);  // 00630938 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00630939 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063093D push 0xD786B4C
    Push(c, c.ecx);  // 00630942 push ecx
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 00630943 mov byte ptr [esp+0x64], 0x10
    CallAt(c, R32(0x9221C4u), 0x0063094E);  // 00630948 call [0x009221C4]
    Push(c, c.eax);  // 0063094E push eax
    CallAt(c, R32(0x922568u), 0x00630955);  // 0063094F call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00630955 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00630958 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 0063095C mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x00630966);  // 00630961 call 0x0011D640
    Push(c, 0x8111ACu);  // 00630966 push 0x8111AC
    c.ecx = c.esp + 0x14u;  // 0063096B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630974);  // 0063096F call 0x0011EB50
    Push(c, c.ebp);  // 00630974 push ebp
    Push(c, c.ebp);  // 00630975 push ebp
    Push(c, c.ebp);  // 00630976 push ebp
    c.edx = c.esp + 0x1Cu;  // 00630977 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063097B push 0xD786B4C
    Push(c, c.edx);  // 00630980 push edx
    W8(c.esp + 0x64u, uint8_t(0x11u));  // 00630981 mov byte ptr [esp+0x64], 0x11
    CallAt(c, R32(0x9221C4u), 0x0063098C);  // 00630986 call [0x009221C4]
    Push(c, c.eax);  // 0063098C push eax
    CallAt(c, R32(0x922568u), 0x00630993);  // 0063098D call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00630993 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00630996 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 0063099A mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x006309A4);  // 0063099F call 0x0011D640
    Push(c, 0x40A00000u);  // 006309A4 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006309AE);  // 006309A9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006309AE add esp, 0x04
    c.eax = 0xE2A210CFu;  // 006309B1 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006309B6 push eax
    Push(c, c.ecx);  // 006309B7 push ecx
    c.eax = c.esp;  // 006309B8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006309BA mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 006309BE mov [eax], edi
    CallAt(c, 0x0011E570, 0x006309C5);  // 006309C0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006309C5 add esp, 0x08
    Push(c, 0x81120Cu);  // 006309C8 push 0x81120C
    c.ecx = c.esp + 0x14u;  // 006309CD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006309D6);  // 006309D1 call 0x0011EB50
    Push(c, c.ebp);  // 006309D6 push ebp
    Push(c, c.ebp);  // 006309D7 push ebp
    Push(c, c.ebp);  // 006309D8 push ebp
    c.eax = c.esp + 0x1Cu;  // 006309D9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006309DD push 0xD786B4C
    Push(c, c.eax);  // 006309E2 push eax
    W8(c.esp + 0x64u, uint8_t(0x12u));  // 006309E3 mov byte ptr [esp+0x64], 0x12
    CallAt(c, R32(0x9221C4u), 0x006309EE);  // 006309E8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006309EE add esp, 0x14
    c.esi = c.eax;  // 006309F1 mov esi, eax
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 006309F3 mov byte ptr [esp+0x50], 0x0C
    c.ecx = c.esp + 0x10u;  // 006309F8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00630A01);  // 006309FC call 0x0011D640
    Push(c, 0x811220u);  // 00630A01 push 0x811220
    c.ecx = c.esp + 0x14u;  // 00630A06 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630A0F);  // 00630A0A call 0x0011EB50
    Push(c, c.ebp);  // 00630A0F push ebp
    Push(c, c.ebp);  // 00630A10 push ebp
    Push(c, c.ebp);  // 00630A11 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00630A12 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00630A16 push 0xD786B4C
    Push(c, c.ecx);  // 00630A1B push ecx
    W8(c.esp + 0x64u, uint8_t(0x13u));  // 00630A1C mov byte ptr [esp+0x64], 0x13
    CallAt(c, R32(0x9221C4u), 0x00630A27);  // 00630A21 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00630A27 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00630A2A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00630A2E mov edi, eax
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 00630A30 mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x00630A3A);  // 00630A35 call 0x0011D640
    Push(c, 0x811198u);  // 00630A3A push 0x811198
    c.ecx = c.esp + 0x14u;  // 00630A3F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630A48);  // 00630A43 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00630A48 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x844u);  // 00630A4E mov eax, [edx+0x844]
    Push(c, c.eax);  // 00630A54 push eax
    c.eax = c.esp + 0x14u;  // 00630A55 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00630A59 push eax
    Push(c, c.esi);  // 00630A5A push esi
    W8(c.esp + 0x5Cu, uint8_t(0x14u));  // 00630A5B mov byte ptr [esp+0x5C], 0x14
    CallAt(c, R32(0x922548u), 0x00630A66);  // 00630A60 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00630A66 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00630A69 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 00630A6D mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x00630A77);  // 00630A72 call 0x0011D640
    Push(c, 0x811198u);  // 00630A77 push 0x811198
    c.ecx = c.esp + 0x14u;  // 00630A7C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630A85);  // 00630A80 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 00630A85 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x844u);  // 00630A8B mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00630A91 push eax
    c.edx = c.esp + 0x14u;  // 00630A92 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00630A96 push edx
    Push(c, c.edi);  // 00630A97 push edi
    W8(c.esp + 0x5Cu, uint8_t(0x15u));  // 00630A98 mov byte ptr [esp+0x5C], 0x15
    CallAt(c, R32(0x922548u), 0x00630AA3);  // 00630A9D call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00630AA3 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00630AA6 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 00630AAA mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x00630AB4);  // 00630AAF call 0x0011D640
    Push(c, 0x7F4E40u);  // 00630AB4 push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 00630AB9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630AC2);  // 00630ABD call 0x0011EB50
    Push(c, c.ebp);  // 00630AC2 push ebp
    Push(c, c.ebp);  // 00630AC3 push ebp
    Push(c, c.ebp);  // 00630AC4 push ebp
    c.eax = c.esp + 0x1Cu;  // 00630AC5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00630AC9 push eax
    Push(c, c.esi);  // 00630ACA push esi
    W8(c.esp + 0x64u, uint8_t(0x16u));  // 00630ACB mov byte ptr [esp+0x64], 0x16
    CallAt(c, R32(0x9221DCu), 0x00630AD6);  // 00630AD0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00630AD6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00630AD9 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 00630ADD mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x00630AE7);  // 00630AE2 call 0x0011D640
    Push(c, 0x7F4E40u);  // 00630AE7 push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 00630AEC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630AF5);  // 00630AF0 call 0x0011EB50
    Push(c, c.ebp);  // 00630AF5 push ebp
    Push(c, c.ebp);  // 00630AF6 push ebp
    Push(c, c.ebp);  // 00630AF7 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00630AF8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00630AFC push ecx
    Push(c, c.edi);  // 00630AFD push edi
    W8(c.esp + 0x64u, uint8_t(0x17u));  // 00630AFE mov byte ptr [esp+0x64], 0x17
    CallAt(c, R32(0x9221DCu), 0x00630B09);  // 00630B03 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00630B09 add esp, 0x14
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 00630B0C mov byte ptr [esp+0x50], 0x0C
    c.ecx = c.esp + 0x10u;  // 00630B11 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00630B1A);  // 00630B15 call 0x0011D640
    Push(c, c.ebp);  // 00630B1A push ebp
    Push(c, 0xFD719615u);  // 00630B1B push 0xFD719615
    Push(c, 0x2u);  // 00630B20 push 0x02
    CallAt(c, R32(0x9222C4u), 0x00630B28);  // 00630B22 call [0x009222C4]
    Push(c, 0x617189CDu);  // 00630B28 push 0x617189CD
    CallAt(c, R32(0x922364u), 0x00630B33);  // 00630B2D call [0x00922364]
    Push(c, 0x40A00000u);  // 00630B33 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00630B3D);  // 00630B38 call 0x0011E4F0
    Push(c, 0x81118Cu);  // 00630B3D push 0x81118C
    CallAt(c, R32(0x9222DCu), 0x00630B48);  // 00630B42 call [0x009222DC]
    c.esp = c.esp + 0x18u;  // 00630B48 add esp, 0x18
    if (c.eax == 0) {  // 00630B4D jnz 0x00630B7E
        Push(c, 0x811174u);  // 00630B4F push 0x811174
        c.ecx = c.esp + 0x14u;  // 00630B54 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00630B5D);  // 00630B58 call 0x0011EB50
        c.edx = c.esp + 0x10u;  // 00630B5D lea edx, [esp+0x10]
        Push(c, c.edx);  // 00630B61 push edx
        W8(c.esp + 0x54u, uint8_t(0x18u));  // 00630B62 mov byte ptr [esp+0x54], 0x18
        CallAt(c, R32(0x922438u), 0x00630B6D);  // 00630B67 call [0x00922438]
        c.esp = c.esp + 0x4u;  // 00630B6D add esp, 0x04
        c.ecx = c.esp + 0x10u;  // 00630B70 lea ecx, [esp+0x10]
        W8(c.esp + 0x50u, uint8_t(0xCu));  // 00630B74 mov byte ptr [esp+0x50], 0x0C
        CallAt(c, 0x0011D640, 0x00630B7E);  // 00630B79 call 0x0011D640
    }
    Push(c, 0x811294u);  // 00630B7E push 0x811294
    c.ecx = c.esp + 0x18u;  // 00630B83 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00630B8C);  // 00630B87 call 0x0011EB50
    Push(c, c.ebp);  // 00630B8C push ebp
    Push(c, c.ebp);  // 00630B8D push ebp
    Push(c, c.ebp);  // 00630B8E push ebp
    c.eax = c.esp + 0x20u;  // 00630B8F lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00630B93 push 0xD786B4C
    Push(c, c.eax);  // 00630B98 push eax
    W8(c.esp + 0x64u, uint8_t(0x19u));  // 00630B99 mov byte ptr [esp+0x64], 0x19
    CallAt(c, R32(0x9221C4u), 0x00630BA4);  // 00630B9E call [0x009221C4]
    Push(c, 0xCu);  // 00630BA4 push 0x0C
    c.esi = c.eax;  // 00630BA6 mov esi, eax
    CallAt(c, R32(0x922928u), 0x00630BAE);  // 00630BA8 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00630BAE add esp, 0x18
    if (c.eax != c.ebp) {  // 00630BB3 jz 0x00630BC7
        W32(c.eax, 0x7F5BA0u);  // 00630BB5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00630BBB mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00630BC2 mov [eax+0x08], esi
        goto loc_00630BC9;  // 00630BC5 jmp 0x00630BC9
    }
    c.eax = 0u;  // 00630BC7 xor eax, eax
loc_00630BC9:
    Push(c, c.ebp);  // 00630BC9 push ebp
    Push(c, c.eax);  // 00630BCA push eax
    Push(c, c.esi);  // 00630BCB push esi
    Push(c, c.ebp);  // 00630BCC push ebp
    Push(c, c.ebp);  // 00630BCD push ebp
    Push(c, c.ebp);  // 00630BCE push ebp
    CallAt(c, R32(0x92216Cu), 0x00630BD5);  // 00630BCF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00630BD5 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00630BD8 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 00630BDC mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x00630BE6);  // 00630BE1 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00630BE6 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x50u, c.ebx);  // 00630BEC mov [esp+0x50], ebx
    if (ua != ub) {  // 00630BF0 jz 0x00630BFB
        Push(c, c.eax);  // 00630BF2 push eax
        CallAt(c, 0x002F5E10, 0x00630BF8);  // 00630BF3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00630BF8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 00630BFB mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00630BFF pop edi
    c.esi = Pop(c);  // 00630C00 pop esi
    c.ebp = Pop(c);  // 00630C01 pop ebp
    W32(c.fs_base, c.ecx);  // 00630C02 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00630C09 pop ebx
    c.esp = c.esp + 0x44u;  // 00630C0A add esp, 0x44
    return Ret(c);  // 00630C0D ret
}

// BroLvl_piano_lupo_Event2BombdropWave2_Wait_637DA0 (00637DA0): the texts done, ev2_plane_bombdrop_trig2, ev2_plane_bombdrop_trig2a, ev2_plane_bombdrop_trig2b, wave2, wave2_1a, stuka, wave2_2a, wave2_2b, wave2_3a, wave2_3b, wave2_3c, wave2_4a, wave2_4b, wave2_5a, wave2_5b, wave2_5c; calls ScriptString_FromText, ScriptString_Release, ScrCall_SendGameMessageBoldCStr_PIANLUPO, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread, Scr_Wait; the script interface's 0x9222BC, 0x9221A4, 0x9221C4, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo_Event2BombdropWave2_Wait_637DA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00637DA0 push 0xFFFFFFFF
    Push(c, 0x3565B9u);  // 00637DA2 push 0x3565B9
    c.eax = R32(c.fs_base);  // 00637DA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00637DAD push eax
    W32(c.fs_base, c.esp);  // 00637DAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00637DB5 sub esp, 0x14
    Push(c, c.esi);  // 00637DB8 push esi
    Push(c, c.edi);  // 00637DB9 push edi
    Push(c, 0x83AE34u);  // 00637DBA push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00637DBF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00637DC8);  // 00637DC3 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00637DC8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00637DCC push eax
    Push(c, 0x3u);  // 00637DCD push 0x03
    W32(c.esp + 0x2Cu, 0x0u);  // 00637DCF mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9222BCu), 0x00637DDD);  // 00637DD7 call [0x009222BC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00637DDD or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00637DE0 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00637DE3 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00637DE7 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00637DF0);  // 00637DEB call 0x0011D640
    Push(c, 0x83AE34u);  // 00637DF0 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00637DF5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00637DFE);  // 00637DF9 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 00637DFE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00637E02 push ecx
    Push(c, 0x4u);  // 00637E03 push 0x04
    W32(c.esp + 0x2Cu, 0x1u);  // 00637E05 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9222BCu), 0x00637E13);  // 00637E0D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00637E13 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00637E16 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00637E1A mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00637E23);  // 00637E1E call 0x0011D640
    Push(c, 0x83AE34u);  // 00637E23 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00637E28 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00637E31);  // 00637E2C call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00637E31 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00637E35 push edx
    Push(c, 0x5u);  // 00637E36 push 0x05
    W32(c.esp + 0x2Cu, 0x2u);  // 00637E38 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9222BCu), 0x00637E46);  // 00637E40 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00637E46 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00637E49 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00637E4D mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00637E56);  // 00637E51 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00637E56 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00637E5D jz 0x00637E64
        c.eax = c.eax + 0x4u;  // 00637E5F add eax, 0x04
        goto loc_00637E66;  // 00637E62 jmp 0x00637E66
    }
    c.eax = 0u;  // 00637E64 xor eax, eax
loc_00637E66:
    c.eax = R32(c.eax);  // 00637E66 mov eax, [eax]
    Push(c, 0xF8B232B1u);  // 00637E68 push 0xF8B232B1
    Push(c, c.eax);  // 00637E6D push eax
    CallAt(c, R32(0x9221A4u), 0x00637E74);  // 00637E6E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00637E74 add esp, 0x08
    Push(c, 0x811828u);  // 00637E77 push 0x811828
    c.ecx = c.esp + 0xCu;  // 00637E7C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00637E85);  // 00637E80 call 0x0011EB50
    Push(c, 0x0u);  // 00637E85 push 0x00
    Push(c, 0x0u);  // 00637E87 push 0x00
    Push(c, 0x0u);  // 00637E89 push 0x00
    c.eax = c.esp + 0x14u;  // 00637E8B lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00637E8F push 0xD786B4C
    Push(c, c.eax);  // 00637E94 push eax
    W32(c.esp + 0x38u, 0x3u);  // 00637E95 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x00637EA3);  // 00637E9D call [0x009221C4]
    Push(c, 0xCu);  // 00637EA3 push 0x0C
    c.edi = c.eax;  // 00637EA5 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00637EAD);  // 00637EA7 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00637EAD add esp, 0x18
    if (c.eax != 0) {  // 00637EB2 jz 0x00637EC6
        W32(c.eax, 0x7F5BA0u);  // 00637EB4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61C530u);  // 00637EBA mov dword ptr [eax+0x04], 0x61C530
        W32(c.eax + 0x8u, c.edi);  // 00637EC1 mov [eax+0x08], edi
        goto loc_00637EC8;  // 00637EC4 jmp 0x00637EC8
    }
    c.eax = 0u;  // 00637EC6 xor eax, eax
loc_00637EC8:
    Push(c, 0x0u);  // 00637EC8 push 0x00
    Push(c, c.eax);  // 00637ECA push eax
    Push(c, c.edi);  // 00637ECB push edi
    Push(c, 0x0u);  // 00637ECC push 0x00
    Push(c, 0x0u);  // 00637ECE push 0x00
    Push(c, 0x0u);  // 00637ED0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00637ED8);  // 00637ED2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00637ED8 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00637EDB lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00637EDF mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00637EE8);  // 00637EE3 call 0x0011D640
    Push(c, 0x81180Cu);  // 00637EE8 push 0x81180C
    c.ecx = c.esp + 0xCu;  // 00637EED lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00637EF6);  // 00637EF1 call 0x0011EB50
    Push(c, 0x0u);  // 00637EF6 push 0x00
    Push(c, 0x0u);  // 00637EF8 push 0x00
    Push(c, 0x0u);  // 00637EFA push 0x00
    c.ecx = c.esp + 0x14u;  // 00637EFC lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00637F00 push 0xD786B4C
    Push(c, c.ecx);  // 00637F05 push ecx
    W32(c.esp + 0x38u, 0x4u);  // 00637F06 mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221C4u), 0x00637F14);  // 00637F0E call [0x009221C4]
    Push(c, 0xCu);  // 00637F14 push 0x0C
    c.edi = c.eax;  // 00637F16 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00637F1E);  // 00637F18 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00637F1E add esp, 0x18
    if (c.eax != 0) {  // 00637F23 jz 0x00637F37
        W32(c.eax, 0x7F5BA0u);  // 00637F25 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61C530u);  // 00637F2B mov dword ptr [eax+0x04], 0x61C530
        W32(c.eax + 0x8u, c.edi);  // 00637F32 mov [eax+0x08], edi
        goto loc_00637F39;  // 00637F35 jmp 0x00637F39
    }
    c.eax = 0u;  // 00637F37 xor eax, eax
loc_00637F39:
    Push(c, 0x0u);  // 00637F39 push 0x00
    Push(c, c.eax);  // 00637F3B push eax
    Push(c, c.edi);  // 00637F3C push edi
    Push(c, 0x0u);  // 00637F3D push 0x00
    Push(c, 0x0u);  // 00637F3F push 0x00
    Push(c, 0x0u);  // 00637F41 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00637F49);  // 00637F43 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00637F49 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00637F4C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00637F50 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00637F59);  // 00637F54 call 0x0011D640
    Push(c, 0x8117F0u);  // 00637F59 push 0x8117F0
    c.ecx = c.esp + 0xCu;  // 00637F5E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00637F67);  // 00637F62 call 0x0011EB50
    Push(c, 0x0u);  // 00637F67 push 0x00
    Push(c, 0x0u);  // 00637F69 push 0x00
    Push(c, 0x0u);  // 00637F6B push 0x00
    c.edx = c.esp + 0x14u;  // 00637F6D lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00637F71 push 0xD786B4C
    Push(c, c.edx);  // 00637F76 push edx
    W32(c.esp + 0x38u, 0x5u);  // 00637F77 mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221C4u), 0x00637F85);  // 00637F7F call [0x009221C4]
    Push(c, 0xCu);  // 00637F85 push 0x0C
    c.edi = c.eax;  // 00637F87 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00637F8F);  // 00637F89 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00637F8F add esp, 0x18
    if (c.eax != 0) {  // 00637F94 jz 0x00637FA8
        W32(c.eax, 0x7F5BA0u);  // 00637F96 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61C530u);  // 00637F9C mov dword ptr [eax+0x04], 0x61C530
        W32(c.eax + 0x8u, c.edi);  // 00637FA3 mov [eax+0x08], edi
        goto loc_00637FAA;  // 00637FA6 jmp 0x00637FAA
    }
    c.eax = 0u;  // 00637FA8 xor eax, eax
loc_00637FAA:
    Push(c, 0x0u);  // 00637FAA push 0x00
    Push(c, c.eax);  // 00637FAC push eax
    Push(c, c.edi);  // 00637FAD push edi
    Push(c, 0x0u);  // 00637FAE push 0x00
    Push(c, 0x0u);  // 00637FB0 push 0x00
    Push(c, 0x0u);  // 00637FB2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00637FBA);  // 00637FB4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00637FBA add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00637FBD lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00637FC1 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00637FCA);  // 00637FC5 call 0x0011D640
    Push(c, 0x82E058u);  // 00637FCA push 0x82E058
    CallAt(c, 0x006602B0, 0x00637FD4);  // 00637FCF call 0x006602B0
    c.eax = R32(0x921F04u);  // 00637FD4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00637FD9 add esp, 0x04
    if (c.eax != 0) {  // 00637FDE jz 0x00637FE5
        c.edi = c.eax + 0x4u;  // 00637FE0 lea edi, [eax+0x04]
        goto loc_00637FE7;  // 00637FE3 jmp 0x00637FE7
    }
    c.edi = 0u;  // 00637FE5 xor edi, edi
loc_00637FE7:
    Push(c, c.ecx);  // 00637FE7 push ecx
    W32(c.esp + 0xCu, c.esp);  // 00637FE8 mov [esp+0x0C], esp
    c.eax = c.esp;  // 00637FEC mov eax, esp
    Push(c, c.ecx);  // 00637FEE push ecx
    c.ecx = c.esp;  // 00637FEF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00637FF1 mov [esp+0x10], esp
    Push(c, 0x810828u);  // 00637FF5 push 0x810828
    W32(c.eax, 0x1u);  // 00637FFA mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00638005);  // 00638000 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00638005 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0063800A push eax
    Push(c, c.ecx);  // 0063800B push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063800C mov [esp+0x1C], esp
    c.eax = c.esp;  // 00638010 mov eax, esp
    Push(c, c.ecx);  // 00638012 push ecx
    c.ecx = c.esp;  // 00638013 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00638015 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 00638019 push 0x922E90
    W32(c.esp + 0x3Cu, 0x6u);  // 0063801E mov dword ptr [esp+0x3C], 0x06
    W32(c.eax, 0x3u);  // 00638026 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x00638031);  // 0063802C call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 00638031 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 00638039 mov eax, 0x1770
    Push(c, c.eax);  // 0063803E push eax
    Push(c, c.ecx);  // 0063803F push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 00638040 mov [esp+0x2C], esp
    c.eax = c.esp;  // 00638044 mov eax, esp
    Push(c, c.ecx);  // 00638046 push ecx
    c.ecx = c.esp;  // 00638047 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00638049 mov [esp+0x30], esp
    Push(c, 0x8117E4u);  // 0063804D push 0x8117E4
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 00638052 mov byte ptr [esp+0x48], 0x07
    W32(c.eax, c.xmm[0].u[0]);  // 00638057 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00638060);  // 0063805B call 0x0011EB50
    Push(c, c.ecx);  // 00638060 push ecx
    c.ecx = c.esp;  // 00638061 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00638063 mov [esp+0x38], esp
    Push(c, 0x7F4970u);  // 00638067 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 0063806C mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011EB50, 0x00638076);  // 00638071 call 0x0011EB50
    Push(c, c.ecx);  // 00638076 push ecx
    c.ecx = R32(c.edi);  // 00638077 mov ecx, [edi]
    c.eax = c.esp;  // 00638079 mov eax, esp
    c.edx = c.esp + 0x40u;  // 0063807B lea edx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.esp);  // 0063807F mov [esp+0x3C], esp
    Push(c, c.edx);  // 00638083 push edx
    W32(c.eax, c.ecx);  // 00638084 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 00638086 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063808F);  // 0063808A call 0x006397F0
    Push(c, 0x40C00000u);  // 0063808F push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x00638099);  // 00638094 call 0x0011E4F0
    Push(c, 0x8351BCu);  // 00638099 push 0x8351BC
    CallAt(c, 0x006602B0, 0x006380A3);  // 0063809E call 0x006602B0
    c.eax = R32(0x921F04u);  // 006380A3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 006380A8 add esp, 0x34
    if (c.eax != 0) {  // 006380AD jz 0x006380B4
        c.edi = c.eax + 0x4u;  // 006380AF lea edi, [eax+0x04]
        goto loc_006380B6;  // 006380B2 jmp 0x006380B6
    }
    c.edi = 0u;  // 006380B4 xor edi, edi
loc_006380B6:
    Push(c, c.ecx);  // 006380B6 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006380B7 mov [esp+0x1C], esp
    c.eax = c.esp;  // 006380BB mov eax, esp
    Push(c, c.ecx);  // 006380BD push ecx
    c.ecx = c.esp;  // 006380BE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006380C0 mov [esp+0x20], esp
    Push(c, 0x810828u);  // 006380C4 push 0x810828
    W32(c.eax, 0x1u);  // 006380C9 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006380D4);  // 006380CF call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006380D4 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006380D9 push eax
    Push(c, c.ecx);  // 006380DA push ecx
    W32(c.esp + 0x24u, c.esp);  // 006380DB mov [esp+0x24], esp
    c.eax = c.esp;  // 006380DF mov eax, esp
    Push(c, c.ecx);  // 006380E1 push ecx
    c.ecx = c.esp;  // 006380E2 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006380E4 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 006380E8 push 0x922E90
    W32(c.esp + 0x3Cu, 0x9u);  // 006380ED mov dword ptr [esp+0x3C], 0x09
    W32(c.eax, 0x3u);  // 006380F5 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x00638100);  // 006380FB call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 00638100 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 00638108 mov eax, 0x1770
    Push(c, c.eax);  // 0063810D push eax
    Push(c, c.ecx);  // 0063810E push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0063810F mov [esp+0x2C], esp
    c.eax = c.esp;  // 00638113 mov eax, esp
    Push(c, c.ecx);  // 00638115 push ecx
    c.ecx = c.esp;  // 00638116 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00638118 mov [esp+0x30], esp
    Push(c, 0x8117D8u);  // 0063811C push 0x8117D8
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 00638121 mov byte ptr [esp+0x48], 0x0A
    W32(c.eax, c.xmm[0].u[0]);  // 00638126 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063812F);  // 0063812A call 0x0011EB50
    Push(c, c.ecx);  // 0063812F push ecx
    c.ecx = c.esp;  // 00638130 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00638132 mov [esp+0x30], esp
    Push(c, 0x7F4970u);  // 00638136 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0xBu));  // 0063813B mov byte ptr [esp+0x4C], 0x0B
    CallAt(c, 0x0011EB50, 0x00638145);  // 00638140 call 0x0011EB50
    Push(c, c.ecx);  // 00638145 push ecx
    c.ecx = R32(c.edi);  // 00638146 mov ecx, [edi]
    c.eax = c.esp;  // 00638148 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063814A lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063814E mov [esp+0x40], esp
    Push(c, c.edx);  // 00638152 push edx
    W32(c.eax, c.ecx);  // 00638153 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 00638155 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063815E);  // 00638159 call 0x006397F0
    Push(c, 0x3F800000u);  // 0063815E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00638168);  // 00638163 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00638168 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0063816D add esp, 0x30
    if (c.eax != 0) {  // 00638172 jz 0x00638179
        c.edi = c.eax + 0x4u;  // 00638174 lea edi, [eax+0x04]
        goto loc_0063817B;  // 00638177 jmp 0x0063817B
    }
    c.edi = 0u;  // 00638179 xor edi, edi
loc_0063817B:
    Push(c, c.ecx);  // 0063817B push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063817C mov [esp+0x1C], esp
    c.eax = c.esp;  // 00638180 mov eax, esp
    Push(c, c.ecx);  // 00638182 push ecx
    c.ecx = c.esp;  // 00638183 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00638185 mov [esp+0x20], esp
    Push(c, 0x810828u);  // 00638189 push 0x810828
    W32(c.eax, 0x1u);  // 0063818E mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00638199);  // 00638194 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00638199 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0063819E push eax
    Push(c, c.ecx);  // 0063819F push ecx
    W32(c.esp + 0x24u, c.esp);  // 006381A0 mov [esp+0x24], esp
    c.eax = c.esp;  // 006381A4 mov eax, esp
    Push(c, c.ecx);  // 006381A6 push ecx
    c.ecx = c.esp;  // 006381A7 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006381A9 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 006381AD push 0x922E90
    W32(c.esp + 0x3Cu, 0xCu);  // 006381B2 mov dword ptr [esp+0x3C], 0x0C
    W32(c.eax, 0x4u);  // 006381BA mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x006381C5);  // 006381C0 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 006381C5 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 006381CD mov eax, 0x1770
    Push(c, c.eax);  // 006381D2 push eax
    Push(c, c.ecx);  // 006381D3 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 006381D4 mov [esp+0x2C], esp
    c.eax = c.esp;  // 006381D8 mov eax, esp
    Push(c, c.ecx);  // 006381DA push ecx
    c.ecx = c.esp;  // 006381DB mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006381DD mov [esp+0x30], esp
    Push(c, 0x8117CCu);  // 006381E1 push 0x8117CC
    W8(c.esp + 0x48u, uint8_t(0xDu));  // 006381E6 mov byte ptr [esp+0x48], 0x0D
    W32(c.eax, c.xmm[0].u[0]);  // 006381EB movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x006381F4);  // 006381EF call 0x0011EB50
    Push(c, c.ecx);  // 006381F4 push ecx
    c.ecx = c.esp;  // 006381F5 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006381F7 mov [esp+0x30], esp
    Push(c, 0x7F4970u);  // 006381FB push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 00638200 mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, 0x0011EB50, 0x0063820A);  // 00638205 call 0x0011EB50
    Push(c, c.ecx);  // 0063820A push ecx
    c.ecx = R32(c.edi);  // 0063820B mov ecx, [edi]
    c.eax = c.esp;  // 0063820D mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063820F lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 00638213 mov [esp+0x40], esp
    Push(c, c.edx);  // 00638217 push edx
    W32(c.eax, c.ecx);  // 00638218 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063821A mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x00638223);  // 0063821E call 0x006397F0
    Push(c, 0x41400000u);  // 00638223 push 0x41400000
    CallAt(c, 0x0011E4F0, 0x0063822D);  // 00638228 call 0x0011E4F0
    Push(c, 0x8398E0u);  // 0063822D push 0x8398E0
    CallAt(c, 0x006602B0, 0x00638237);  // 00638232 call 0x006602B0
    c.eax = R32(0x921F04u);  // 00638237 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 0063823C add esp, 0x34
    if (c.eax != 0) {  // 00638241 jz 0x00638248
        c.edi = c.eax + 0x4u;  // 00638243 lea edi, [eax+0x04]
        goto loc_0063824A;  // 00638246 jmp 0x0063824A
    }
    c.edi = 0u;  // 00638248 xor edi, edi
loc_0063824A:
    Push(c, c.ecx);  // 0063824A push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063824B mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063824F mov eax, esp
    Push(c, c.ecx);  // 00638251 push ecx
    c.ecx = c.esp;  // 00638252 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00638254 mov [esp+0x20], esp
    Push(c, 0x810828u);  // 00638258 push 0x810828
    W32(c.eax, 0x1u);  // 0063825D mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00638268);  // 00638263 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00638268 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0063826D push eax
    Push(c, c.ecx);  // 0063826E push ecx
    W32(c.esp + 0x24u, c.esp);  // 0063826F mov [esp+0x24], esp
    c.eax = c.esp;  // 00638273 mov eax, esp
    Push(c, c.ecx);  // 00638275 push ecx
    c.ecx = c.esp;  // 00638276 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00638278 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063827C push 0x922E90
    W32(c.esp + 0x3Cu, 0xFu);  // 00638281 mov dword ptr [esp+0x3C], 0x0F
    W32(c.eax, 0x3u);  // 00638289 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x00638294);  // 0063828F call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ECD0u));  // 00638294 movss xmm0, dword ptr [0x0083ECD0]
    c.eax = 0x1770u;  // 0063829C mov eax, 0x1770
    Push(c, c.eax);  // 006382A1 push eax
    Push(c, c.ecx);  // 006382A2 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 006382A3 mov [esp+0x2C], esp
    c.eax = c.esp;  // 006382A7 mov eax, esp
    Push(c, c.ecx);  // 006382A9 push ecx
    c.ecx = c.esp;  // 006382AA mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006382AC mov [esp+0x30], esp
    Push(c, 0x8117C0u);  // 006382B0 push 0x8117C0
    W8(c.esp + 0x48u, uint8_t(0x10u));  // 006382B5 mov byte ptr [esp+0x48], 0x10
    W32(c.eax, c.xmm[0].u[0]);  // 006382BA movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x006382C3);  // 006382BE call 0x0011EB50
    Push(c, c.ecx);  // 006382C3 push ecx
    c.ecx = c.esp;  // 006382C4 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006382C6 mov [esp+0x30], esp
    Push(c, 0x7F4970u);  // 006382CA push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x11u));  // 006382CF mov byte ptr [esp+0x4C], 0x11
    CallAt(c, 0x0011EB50, 0x006382D9);  // 006382D4 call 0x0011EB50
    Push(c, c.ecx);  // 006382D9 push ecx
    c.ecx = R32(c.edi);  // 006382DA mov ecx, [edi]
    c.eax = c.esp;  // 006382DC mov eax, esp
    c.edx = c.esp + 0x30u;  // 006382DE lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 006382E2 mov [esp+0x40], esp
    Push(c, c.edx);  // 006382E6 push edx
    W32(c.eax, c.ecx);  // 006382E7 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 006382E9 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x006382F2);  // 006382ED call 0x006397F0
    Push(c, 0x40A00000u);  // 006382F2 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006382FC);  // 006382F7 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006382FC mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 00638301 add esp, 0x30
    if (c.eax != 0) {  // 00638306 jz 0x0063830D
        c.edi = c.eax + 0x4u;  // 00638308 lea edi, [eax+0x04]
        goto loc_0063830F;  // 0063830B jmp 0x0063830F
    }
    c.edi = 0u;  // 0063830D xor edi, edi
loc_0063830F:
    Push(c, c.ecx);  // 0063830F push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00638310 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00638314 mov eax, esp
    Push(c, c.ecx);  // 00638316 push ecx
    c.ecx = c.esp;  // 00638317 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00638319 mov [esp+0x20], esp
    Push(c, 0x810828u);  // 0063831D push 0x810828
    W32(c.eax, 0x1u);  // 00638322 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0063832D);  // 00638328 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063832D mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00638332 push eax
    Push(c, c.ecx);  // 00638333 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00638334 mov [esp+0x24], esp
    c.eax = c.esp;  // 00638338 mov eax, esp
    Push(c, c.ecx);  // 0063833A push ecx
    c.ecx = c.esp;  // 0063833B mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063833D mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 00638341 push 0x922E90
    W32(c.esp + 0x3Cu, 0x12u);  // 00638346 mov dword ptr [esp+0x3C], 0x12
    W32(c.eax, 0x4u);  // 0063834E mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x00638359);  // 00638354 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ECD0u));  // 00638359 movss xmm0, dword ptr [0x0083ECD0]
    c.eax = 0x1770u;  // 00638361 mov eax, 0x1770
    Push(c, c.eax);  // 00638366 push eax
    Push(c, c.ecx);  // 00638367 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 00638368 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0063836C mov eax, esp
    Push(c, c.ecx);  // 0063836E push ecx
    c.ecx = c.esp;  // 0063836F mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00638371 mov [esp+0x30], esp
    Push(c, 0x8117B4u);  // 00638375 push 0x8117B4
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 0063837A mov byte ptr [esp+0x48], 0x13
    W32(c.eax, c.xmm[0].u[0]);  // 0063837F movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00638388);  // 00638383 call 0x0011EB50
    Push(c, c.ecx);  // 00638388 push ecx
    c.ecx = c.esp;  // 00638389 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063838B mov [esp+0x30], esp
    Push(c, 0x7F4970u);  // 0063838F push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x14u));  // 00638394 mov byte ptr [esp+0x4C], 0x14
    CallAt(c, 0x0011EB50, 0x0063839E);  // 00638399 call 0x0011EB50
    Push(c, c.ecx);  // 0063839E push ecx
    c.ecx = R32(c.edi);  // 0063839F mov ecx, [edi]
    c.eax = c.esp;  // 006383A1 mov eax, esp
    c.edx = c.esp + 0x30u;  // 006383A3 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 006383A7 mov [esp+0x40], esp
    Push(c, c.edx);  // 006383AB push edx
    W32(c.eax, c.ecx);  // 006383AC mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 006383AE mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x006383B7);  // 006383B2 call 0x006397F0
    Push(c, 0x40A00000u);  // 006383B7 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006383C1);  // 006383BC call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006383C1 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 006383C6 add esp, 0x30
    if (c.eax != 0) {  // 006383CB jz 0x006383D2
        c.edi = c.eax + 0x4u;  // 006383CD lea edi, [eax+0x04]
        goto loc_006383D4;  // 006383D0 jmp 0x006383D4
    }
    c.edi = 0u;  // 006383D2 xor edi, edi
loc_006383D4:
    Push(c, c.ecx);  // 006383D4 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006383D5 mov [esp+0x1C], esp
    c.eax = c.esp;  // 006383D9 mov eax, esp
    Push(c, c.ecx);  // 006383DB push ecx
    c.ecx = c.esp;  // 006383DC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006383DE mov [esp+0x20], esp
    Push(c, 0x810828u);  // 006383E2 push 0x810828
    W32(c.eax, 0x1u);  // 006383E7 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006383F2);  // 006383ED call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006383F2 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006383F7 push eax
    Push(c, c.ecx);  // 006383F8 push ecx
    W32(c.esp + 0x24u, c.esp);  // 006383F9 mov [esp+0x24], esp
    c.eax = c.esp;  // 006383FD mov eax, esp
    Push(c, c.ecx);  // 006383FF push ecx
    c.ecx = c.esp;  // 00638400 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00638402 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 00638406 push 0x922E90
    W32(c.esp + 0x3Cu, 0x15u);  // 0063840B mov dword ptr [esp+0x3C], 0x15
    W32(c.eax, 0x5u);  // 00638413 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011D5E0, 0x0063841E);  // 00638419 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ECD0u));  // 0063841E movss xmm0, dword ptr [0x0083ECD0]
    c.eax = 0x1770u;  // 00638426 mov eax, 0x1770
    Push(c, c.eax);  // 0063842B push eax
    Push(c, c.ecx);  // 0063842C push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0063842D mov [esp+0x2C], esp
    c.eax = c.esp;  // 00638431 mov eax, esp
    Push(c, c.ecx);  // 00638433 push ecx
    c.ecx = c.esp;  // 00638434 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00638436 mov [esp+0x30], esp
    Push(c, 0x8117A8u);  // 0063843A push 0x8117A8
    W8(c.esp + 0x48u, uint8_t(0x16u));  // 0063843F mov byte ptr [esp+0x48], 0x16
    W32(c.eax, c.xmm[0].u[0]);  // 00638444 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063844D);  // 00638448 call 0x0011EB50
    Push(c, c.ecx);  // 0063844D push ecx
    c.ecx = c.esp;  // 0063844E mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00638450 mov [esp+0x30], esp
    Push(c, 0x7F4970u);  // 00638454 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x17u));  // 00638459 mov byte ptr [esp+0x4C], 0x17
    CallAt(c, 0x0011EB50, 0x00638463);  // 0063845E call 0x0011EB50
    Push(c, c.ecx);  // 00638463 push ecx
    c.ecx = R32(c.edi);  // 00638464 mov ecx, [edi]
    c.eax = c.esp;  // 00638466 mov eax, esp
    c.edx = c.esp + 0x30u;  // 00638468 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063846C mov [esp+0x40], esp
    Push(c, c.edx);  // 00638470 push edx
    W32(c.eax, c.ecx);  // 00638471 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 00638473 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063847C);  // 00638477 call 0x006397F0
    Push(c, 0x41400000u);  // 0063847C push 0x41400000
    CallAt(c, 0x0011E4F0, 0x00638486);  // 00638481 call 0x0011E4F0
    Push(c, 0x83B43Cu);  // 00638486 push 0x83B43C
    CallAt(c, 0x006602B0, 0x00638490);  // 0063848B call 0x006602B0
    c.eax = R32(0x921F04u);  // 00638490 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 00638495 add esp, 0x34
    if (c.eax != 0) {  // 0063849A jz 0x006384A1
        c.edi = c.eax + 0x4u;  // 0063849C lea edi, [eax+0x04]
        goto loc_006384A3;  // 0063849F jmp 0x006384A3
    }
    c.edi = 0u;  // 006384A1 xor edi, edi
loc_006384A3:
    Push(c, c.ecx);  // 006384A3 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006384A4 mov [esp+0x1C], esp
    c.eax = c.esp;  // 006384A8 mov eax, esp
    Push(c, c.ecx);  // 006384AA push ecx
    c.ecx = c.esp;  // 006384AB mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006384AD mov [esp+0x20], esp
    Push(c, 0x810828u);  // 006384B1 push 0x810828
    W32(c.eax, 0x1u);  // 006384B6 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006384C1);  // 006384BC call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006384C1 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006384C6 push eax
    Push(c, c.ecx);  // 006384C7 push ecx
    W32(c.esp + 0x24u, c.esp);  // 006384C8 mov [esp+0x24], esp
    c.eax = c.esp;  // 006384CC mov eax, esp
    Push(c, c.ecx);  // 006384CE push ecx
    c.ecx = c.esp;  // 006384CF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006384D1 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 006384D5 push 0x922E90
    W32(c.esp + 0x3Cu, 0x18u);  // 006384DA mov dword ptr [esp+0x3C], 0x18
    W32(c.eax, 0x3u);  // 006384E2 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x006384ED);  // 006384E8 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 006384ED movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 006384F5 mov eax, 0x1770
    Push(c, c.eax);  // 006384FA push eax
    Push(c, c.ecx);  // 006384FB push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 006384FC mov [esp+0x2C], esp
    c.eax = c.esp;  // 00638500 mov eax, esp
    Push(c, c.ecx);  // 00638502 push ecx
    c.ecx = c.esp;  // 00638503 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00638505 mov [esp+0x30], esp
    Push(c, 0x81179Cu);  // 00638509 push 0x81179C
    W8(c.esp + 0x48u, uint8_t(0x19u));  // 0063850E mov byte ptr [esp+0x48], 0x19
    W32(c.eax, c.xmm[0].u[0]);  // 00638513 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063851C);  // 00638517 call 0x0011EB50
    Push(c, c.ecx);  // 0063851C push ecx
    c.ecx = c.esp;  // 0063851D mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063851F mov [esp+0x30], esp
    Push(c, 0x7F4970u);  // 00638523 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x1Au));  // 00638528 mov byte ptr [esp+0x4C], 0x1A
    CallAt(c, 0x0011EB50, 0x00638532);  // 0063852D call 0x0011EB50
    Push(c, c.ecx);  // 00638532 push ecx
    c.ecx = R32(c.edi);  // 00638533 mov ecx, [edi]
    c.eax = c.esp;  // 00638535 mov eax, esp
    c.edx = c.esp + 0x30u;  // 00638537 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063853B mov [esp+0x40], esp
    Push(c, c.edx);  // 0063853F push edx
    W32(c.eax, c.ecx);  // 00638540 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 00638542 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063854B);  // 00638546 call 0x006397F0
    Push(c, 0x3F800000u);  // 0063854B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00638555);  // 00638550 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00638555 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0063855A add esp, 0x30
    if (c.eax != 0) {  // 0063855F jz 0x00638566
        c.edi = c.eax + 0x4u;  // 00638561 lea edi, [eax+0x04]
        goto loc_00638568;  // 00638564 jmp 0x00638568
    }
    c.edi = 0u;  // 00638566 xor edi, edi
loc_00638568:
    Push(c, c.ecx);  // 00638568 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00638569 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063856D mov eax, esp
    Push(c, c.ecx);  // 0063856F push ecx
    c.ecx = c.esp;  // 00638570 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00638572 mov [esp+0x20], esp
    Push(c, 0x810828u);  // 00638576 push 0x810828
    W32(c.eax, 0x1u);  // 0063857B mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00638586);  // 00638581 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00638586 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0063858B push eax
    Push(c, c.ecx);  // 0063858C push ecx
    W32(c.esp + 0x24u, c.esp);  // 0063858D mov [esp+0x24], esp
    c.eax = c.esp;  // 00638591 mov eax, esp
    Push(c, c.ecx);  // 00638593 push ecx
    c.ecx = c.esp;  // 00638594 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00638596 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063859A push 0x922E90
    W32(c.esp + 0x3Cu, 0x1Bu);  // 0063859F mov dword ptr [esp+0x3C], 0x1B
    W32(c.eax, 0x4u);  // 006385A7 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x006385B2);  // 006385AD call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 006385B2 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 006385BA mov eax, 0x1770
    Push(c, c.eax);  // 006385BF push eax
    Push(c, c.ecx);  // 006385C0 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 006385C1 mov [esp+0x2C], esp
    c.eax = c.esp;  // 006385C5 mov eax, esp
    Push(c, c.ecx);  // 006385C7 push ecx
    c.ecx = c.esp;  // 006385C8 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006385CA mov [esp+0x30], esp
    Push(c, 0x811790u);  // 006385CE push 0x811790
    W8(c.esp + 0x48u, uint8_t(0x1Cu));  // 006385D3 mov byte ptr [esp+0x48], 0x1C
    W32(c.eax, c.xmm[0].u[0]);  // 006385D8 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x006385E1);  // 006385DC call 0x0011EB50
    Push(c, c.ecx);  // 006385E1 push ecx
    c.ecx = c.esp;  // 006385E2 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006385E4 mov [esp+0x30], esp
    Push(c, 0x7F4970u);  // 006385E8 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x1Du));  // 006385ED mov byte ptr [esp+0x4C], 0x1D
    CallAt(c, 0x0011EB50, 0x006385F7);  // 006385F2 call 0x0011EB50
    Push(c, c.ecx);  // 006385F7 push ecx
    c.ecx = R32(c.edi);  // 006385F8 mov ecx, [edi]
    c.eax = c.esp;  // 006385FA mov eax, esp
    c.edx = c.esp + 0x30u;  // 006385FC lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 00638600 mov [esp+0x40], esp
    Push(c, c.edx);  // 00638604 push edx
    W32(c.eax, c.ecx);  // 00638605 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 00638607 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x00638610);  // 0063860B call 0x006397F0
    Push(c, 0x41400000u);  // 00638610 push 0x41400000
    CallAt(c, 0x0011E4F0, 0x0063861A);  // 00638615 call 0x0011E4F0
    Push(c, 0x83B5E0u);  // 0063861A push 0x83B5E0
    CallAt(c, 0x006602B0, 0x00638624);  // 0063861F call 0x006602B0
    c.eax = R32(0x921F04u);  // 00638624 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 00638629 add esp, 0x34
    if (c.eax != 0) {  // 0063862E jz 0x00638635
        c.edi = c.eax + 0x4u;  // 00638630 lea edi, [eax+0x04]
        goto loc_00638637;  // 00638633 jmp 0x00638637
    }
    c.edi = 0u;  // 00638635 xor edi, edi
loc_00638637:
    Push(c, c.ecx);  // 00638637 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00638638 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063863C mov eax, esp
    Push(c, c.ecx);  // 0063863E push ecx
    c.ecx = c.esp;  // 0063863F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00638641 mov [esp+0x20], esp
    Push(c, 0x810828u);  // 00638645 push 0x810828
    W32(c.eax, 0x1u);  // 0063864A mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00638655);  // 00638650 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00638655 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0063865A push eax
    Push(c, c.ecx);  // 0063865B push ecx
    W32(c.esp + 0x24u, c.esp);  // 0063865C mov [esp+0x24], esp
    c.eax = c.esp;  // 00638660 mov eax, esp
    Push(c, c.ecx);  // 00638662 push ecx
    c.ecx = c.esp;  // 00638663 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00638665 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 00638669 push 0x922E90
    W32(c.esp + 0x3Cu, 0x1Eu);  // 0063866E mov dword ptr [esp+0x3C], 0x1E
    W32(c.eax, 0x3u);  // 00638676 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x00638681);  // 0063867C call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EBB8u));  // 00638681 movss xmm0, dword ptr [0x0083EBB8]
    c.eax = 0x1770u;  // 00638689 mov eax, 0x1770
    Push(c, c.eax);  // 0063868E push eax
    Push(c, c.ecx);  // 0063868F push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 00638690 mov [esp+0x2C], esp
    c.eax = c.esp;  // 00638694 mov eax, esp
    Push(c, c.ecx);  // 00638696 push ecx
    c.ecx = c.esp;  // 00638697 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00638699 mov [esp+0x30], esp
    Push(c, 0x811784u);  // 0063869D push 0x811784
    W8(c.esp + 0x48u, uint8_t(0x1Fu));  // 006386A2 mov byte ptr [esp+0x48], 0x1F
    W32(c.eax, c.xmm[0].u[0]);  // 006386A7 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x006386B0);  // 006386AB call 0x0011EB50
    Push(c, c.ecx);  // 006386B0 push ecx
    c.ecx = c.esp;  // 006386B1 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006386B3 mov [esp+0x30], esp
    Push(c, 0x7F4970u);  // 006386B7 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x20u));  // 006386BC mov byte ptr [esp+0x4C], 0x20
    CallAt(c, 0x0011EB50, 0x006386C6);  // 006386C1 call 0x0011EB50
    Push(c, c.ecx);  // 006386C6 push ecx
    c.ecx = R32(c.edi);  // 006386C7 mov ecx, [edi]
    c.eax = c.esp;  // 006386C9 mov eax, esp
    c.edx = c.esp + 0x30u;  // 006386CB lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 006386CF mov [esp+0x40], esp
    Push(c, c.edx);  // 006386D3 push edx
    W32(c.eax, c.ecx);  // 006386D4 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 006386D6 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x006386DF);  // 006386DA call 0x006397F0
    Push(c, 0x40A00000u);  // 006386DF push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006386E9);  // 006386E4 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006386E9 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 006386EE add esp, 0x30
    if (c.eax != 0) {  // 006386F3 jz 0x006386FA
        c.edi = c.eax + 0x4u;  // 006386F5 lea edi, [eax+0x04]
        goto loc_006386FC;  // 006386F8 jmp 0x006386FC
    }
    c.edi = 0u;  // 006386FA xor edi, edi
loc_006386FC:
    Push(c, c.ecx);  // 006386FC push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006386FD mov [esp+0x1C], esp
    c.eax = c.esp;  // 00638701 mov eax, esp
    Push(c, c.ecx);  // 00638703 push ecx
    c.ecx = c.esp;  // 00638704 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00638706 mov [esp+0x20], esp
    Push(c, 0x810828u);  // 0063870A push 0x810828
    W32(c.eax, 0x1u);  // 0063870F mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0063871A);  // 00638715 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063871A mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0063871F push eax
    Push(c, c.ecx);  // 00638720 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00638721 mov [esp+0x24], esp
    c.eax = c.esp;  // 00638725 mov eax, esp
    Push(c, c.ecx);  // 00638727 push ecx
    c.ecx = c.esp;  // 00638728 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063872A mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063872E push 0x922E90
    W32(c.esp + 0x3Cu, 0x21u);  // 00638733 mov dword ptr [esp+0x3C], 0x21
    W32(c.eax, 0x4u);  // 0063873B mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x00638746);  // 00638741 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EBB8u));  // 00638746 movss xmm0, dword ptr [0x0083EBB8]
    c.eax = 0x1770u;  // 0063874E mov eax, 0x1770
    Push(c, c.eax);  // 00638753 push eax
    Push(c, c.ecx);  // 00638754 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 00638755 mov [esp+0x2C], esp
    c.eax = c.esp;  // 00638759 mov eax, esp
    Push(c, c.ecx);  // 0063875B push ecx
    c.ecx = c.esp;  // 0063875C mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063875E mov [esp+0x30], esp
    Push(c, 0x811778u);  // 00638762 push 0x811778
    W8(c.esp + 0x48u, uint8_t(0x22u));  // 00638767 mov byte ptr [esp+0x48], 0x22
    W32(c.eax, c.xmm[0].u[0]);  // 0063876C movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00638775);  // 00638770 call 0x0011EB50
    Push(c, c.ecx);  // 00638775 push ecx
    c.ecx = c.esp;  // 00638776 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00638778 mov [esp+0x30], esp
    Push(c, 0x7F4970u);  // 0063877C push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x23u));  // 00638781 mov byte ptr [esp+0x4C], 0x23
    CallAt(c, 0x0011EB50, 0x0063878B);  // 00638786 call 0x0011EB50
    Push(c, c.ecx);  // 0063878B push ecx
    c.ecx = R32(c.edi);  // 0063878C mov ecx, [edi]
    c.eax = c.esp;  // 0063878E mov eax, esp
    c.edx = c.esp + 0x30u;  // 00638790 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 00638794 mov [esp+0x40], esp
    Push(c, c.edx);  // 00638798 push edx
    W32(c.eax, c.ecx);  // 00638799 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063879B mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x006387A4);  // 0063879F call 0x006397F0
    Push(c, 0x40A00000u);  // 006387A4 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006387AE);  // 006387A9 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006387AE mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 006387B3 add esp, 0x30
    if (c.eax != 0) {  // 006387B8 jz 0x006387BF
        c.edi = c.eax + 0x4u;  // 006387BA lea edi, [eax+0x04]
        goto loc_006387C1;  // 006387BD jmp 0x006387C1
    }
    c.edi = 0u;  // 006387BF xor edi, edi
loc_006387C1:
    Push(c, c.ecx);  // 006387C1 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006387C2 mov [esp+0x1C], esp
    c.eax = c.esp;  // 006387C6 mov eax, esp
    Push(c, c.ecx);  // 006387C8 push ecx
    c.ecx = c.esp;  // 006387C9 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006387CB mov [esp+0x20], esp
    Push(c, 0x810828u);  // 006387CF push 0x810828
    W32(c.eax, 0x1u);  // 006387D4 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006387DF);  // 006387DA call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006387DF mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006387E4 push eax
    Push(c, c.ecx);  // 006387E5 push ecx
    W32(c.esp + 0x24u, c.esp);  // 006387E6 mov [esp+0x24], esp
    c.eax = c.esp;  // 006387EA mov eax, esp
    Push(c, c.ecx);  // 006387EC push ecx
    c.ecx = c.esp;  // 006387ED mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006387EF mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 006387F3 push 0x922E90
    W32(c.esp + 0x3Cu, 0x24u);  // 006387F8 mov dword ptr [esp+0x3C], 0x24
    W32(c.eax, 0x5u);  // 00638800 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011D5E0, 0x0063880B);  // 00638806 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EBB8u));  // 0063880B movss xmm0, dword ptr [0x0083EBB8]
    c.eax = 0x1770u;  // 00638813 mov eax, 0x1770
    Push(c, c.eax);  // 00638818 push eax
    Push(c, c.ecx);  // 00638819 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0063881A mov [esp+0x2C], esp
    c.eax = c.esp;  // 0063881E mov eax, esp
    Push(c, c.ecx);  // 00638820 push ecx
    c.ecx = c.esp;  // 00638821 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00638823 mov [esp+0x30], esp
    Push(c, 0x81176Cu);  // 00638827 push 0x81176C
    W8(c.esp + 0x48u, uint8_t(0x25u));  // 0063882C mov byte ptr [esp+0x48], 0x25
    W32(c.eax, c.xmm[0].u[0]);  // 00638831 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063883A);  // 00638835 call 0x0011EB50
    Push(c, c.ecx);  // 0063883A push ecx
    c.ecx = c.esp;  // 0063883B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063883D mov [esp+0x30], esp
    Push(c, 0x7F4970u);  // 00638841 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x26u));  // 00638846 mov byte ptr [esp+0x4C], 0x26
    CallAt(c, 0x0011EB50, 0x00638850);  // 0063884B call 0x0011EB50
    Push(c, c.ecx);  // 00638850 push ecx
    c.ecx = R32(c.edi);  // 00638851 mov ecx, [edi]
    c.eax = c.esp;  // 00638853 mov eax, esp
    c.edx = c.esp + 0x30u;  // 00638855 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 00638859 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063885D push edx
    W32(c.eax, c.ecx);  // 0063885E mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 00638860 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x00638869);  // 00638864 call 0x006397F0
    Push(c, 0x41700000u);  // 00638869 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x00638873);  // 0063886E call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00638873 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 00638878 add esp, 0x30
    if (c.eax != 0) {  // 0063887D jz 0x00638884
        c.eax = c.eax + 0x4u;  // 0063887F add eax, 0x04
        goto loc_00638886;  // 00638882 jmp 0x00638886
    }
    c.eax = 0u;  // 00638884 xor eax, eax
loc_00638886:
    c.eax = R32(c.eax);  // 00638886 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00638888 push 0xD52CC6B7
    Push(c, c.eax);  // 0063888D push eax
    CallAt(c, R32(0x9221A4u), 0x00638894);  // 0063888E call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00638894 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00638899 add esp, 0x08
    if (c.eax != 0) {  // 0063889E jz 0x006388A5
        c.eax = c.eax + 0x4u;  // 006388A0 add eax, 0x04
        goto loc_006388A7;  // 006388A3 jmp 0x006388A7
    }
    c.eax = 0u;  // 006388A5 xor eax, eax
loc_006388A7:
    c.eax = R32(c.eax);  // 006388A7 mov eax, [eax]
    Push(c, 0x9CB8657Au);  // 006388A9 push 0x9CB8657A
    Push(c, c.eax);  // 006388AE push eax
    CallAt(c, R32(0x9221A4u), 0x006388B5);  // 006388AF call [0x009221A4]
    c.eax = R32(0x921F04u);  // 006388B5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006388BA add esp, 0x08
    if (c.eax != 0) {  // 006388BF jz 0x006388C6
        c.eax = c.eax + 0x4u;  // 006388C1 add eax, 0x04
        goto loc_006388C8;  // 006388C4 jmp 0x006388C8
    }
    c.eax = 0u;  // 006388C6 xor eax, eax
loc_006388C8:
    c.edi = R32(c.eax);  // 006388C8 mov edi, [eax]
    Push(c, 0xCu);  // 006388CA push 0x0C
    CallAt(c, R32(0x922928u), 0x006388D2);  // 006388CC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006388D2 add esp, 0x04
    if (c.eax != 0) {  // 006388D7 jz 0x006388EB
        W32(c.eax, 0x7F5BA0u);  // 006388D9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60B1D0u);  // 006388DF mov dword ptr [eax+0x04], 0x60B1D0
        W32(c.eax + 0x8u, c.edi);  // 006388E6 mov [eax+0x08], edi
        goto loc_006388ED;  // 006388E9 jmp 0x006388ED
    }
    c.eax = 0u;  // 006388EB xor eax, eax
loc_006388ED:
    Push(c, 0x0u);  // 006388ED push 0x00
    Push(c, c.eax);  // 006388EF push eax
    Push(c, c.edi);  // 006388F0 push edi
    Push(c, 0x0u);  // 006388F1 push 0x00
    Push(c, 0x0u);  // 006388F3 push 0x00
    Push(c, 0x0u);  // 006388F5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006388FD);  // 006388F7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006388FD add esp, 0x18
    Push(c, 0x83AE34u);  // 00638900 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00638905 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063890E);  // 00638909 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0063890E lea eax, [esp+0x08]
    Push(c, c.eax);  // 00638912 push eax
    Push(c, 0x3u);  // 00638913 push 0x03
    W32(c.esp + 0x2Cu, 0x27u);  // 00638915 mov dword ptr [esp+0x2C], 0x27
    CallAt(c, R32(0x9222BCu), 0x00638923);  // 0063891D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00638923 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00638926 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 0063892A mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00638933);  // 0063892E call 0x0011D640
    Push(c, 0x83AE34u);  // 00638933 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00638938 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00638941);  // 0063893C call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 00638941 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00638945 push ecx
    Push(c, 0x4u);  // 00638946 push 0x04
    W32(c.esp + 0x2Cu, 0x28u);  // 00638948 mov dword ptr [esp+0x2C], 0x28
    CallAt(c, R32(0x9222BCu), 0x00638956);  // 00638950 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00638956 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00638959 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 0063895D mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00638966);  // 00638961 call 0x0011D640
    Push(c, 0x83AE34u);  // 00638966 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0063896B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00638974);  // 0063896F call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00638974 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00638978 push edx
    Push(c, 0x5u);  // 00638979 push 0x05
    W32(c.esp + 0x2Cu, 0x29u);  // 0063897B mov dword ptr [esp+0x2C], 0x29
    CallAt(c, R32(0x9222BCu), 0x00638989);  // 00638983 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00638989 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0063898C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00638990 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00638999);  // 00638994 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00638999 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006389A0 jz 0x006389A7
        c.eax = c.eax + 0x4u;  // 006389A2 add eax, 0x04
        goto loc_006389A9;  // 006389A5 jmp 0x006389A9
    }
    c.eax = 0u;  // 006389A7 xor eax, eax
loc_006389A9:
    c.esi = R32(c.eax);  // 006389A9 mov esi, [eax]
    Push(c, 0xCu);  // 006389AB push 0x0C
    CallAt(c, R32(0x922928u), 0x006389B3);  // 006389AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006389B3 add esp, 0x04
    if (c.eax != 0) {  // 006389B8 jz 0x006389CC
        W32(c.eax, 0x7F5BA0u);  // 006389BA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6370E0u);  // 006389C0 mov dword ptr [eax+0x04], 0x6370E0
        W32(c.eax + 0x8u, c.esi);  // 006389C7 mov [eax+0x08], esi
        goto loc_006389CE;  // 006389CA jmp 0x006389CE
    }
    c.eax = 0u;  // 006389CC xor eax, eax
loc_006389CE:
    Push(c, 0x0u);  // 006389CE push 0x00
    Push(c, c.eax);  // 006389D0 push eax
    Push(c, c.esi);  // 006389D1 push esi
    Push(c, 0x0u);  // 006389D2 push 0x00
    Push(c, 0x0u);  // 006389D4 push 0x00
    Push(c, 0x0u);  // 006389D6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006389DE);  // 006389D8 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 006389DE mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006389E2 add esp, 0x18
    c.edi = Pop(c);  // 006389E5 pop edi
    W32(c.fs_base, c.ecx);  // 006389E6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006389ED pop esi
    c.esp = c.esp + 0x20u;  // 006389EE add esp, 0x20
    return Ret(c);  // 006389F1 ret
}

// BroLvl_piano_lupo_Ev3SkiptoVehicles_RunOn_63B9D0 (0063B9D0): a piece of BroLvl_piano_lupo_Ev3SkiptoVehicles (+0x2C0); the texts convoy1, convoy1_st, opel_dead, convoy3, convoy3_st, m13_d, convoy4, convoy4_st, convoy5, convoy5_st, kubel, ev4_bridge, ev4_bridge_d, ev4_bridge_chunk1, ev4_bridge_chunk2, ev4_bridge_chunk3, ev4_bridge_chunk4, ev4_bridge_chunk5, ev4_bridge_chunk6, ev4_bridge_chunk7, ev4_bridge_chunk8, ev4_bridge_chunk9; calls ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922540, 0x922564; an SEH frame
void BroLvl_piano_lupo_Ev3SkiptoVehicles_RunOn_63B9D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0063B9D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0063B9D6 push 0xFFFFFFFF
    Push(c, 0x356A35u);  // 0063B9D8 push 0x356A35
    Push(c, c.eax);  // 0063B9DD push eax
    c.eax = R32(0x921F04u);  // 0063B9DE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0063B9E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0063B9EA sub esp, 0x24
    ua = c.eax;
    Push(c, c.ebx);  // 0063B9EF push ebx
    Push(c, c.ebp);  // 0063B9F0 push ebp
    Push(c, c.esi);  // 0063B9F1 push esi
    Push(c, c.edi);  // 0063B9F2 push edi
    if (ua != 0) {  // 0063B9F3 jz 0x0063B9FA
        c.esi = c.eax + 0x4u;  // 0063B9F5 lea esi, [eax+0x04]
        goto loc_0063B9FC;  // 0063B9F8 jmp 0x0063B9FC
    }
    c.esi = 0u;  // 0063B9FA xor esi, esi
loc_0063B9FC:
    Push(c, c.ecx);  // 0063B9FC push ecx
    W32(c.esp + 0x34u, c.esp);  // 0063B9FD mov [esp+0x34], esp
    c.eax = c.esp;  // 0063BA01 mov eax, esp
    Push(c, c.ecx);  // 0063BA03 push ecx
    c.ecx = c.esp;  // 0063BA04 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0063BA06 mov [esp+0x38], esp
    Push(c, 0x7FA470u);  // 0063BA0A push 0x7FA470
    W32(c.eax, 0x3u);  // 0063BA0F mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0063BA1A);  // 0063BA15 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063BA1A mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063BA1F mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063BA25 push eax
    Push(c, c.ecx);  // 0063BA26 push ecx
    Push(c, c.ecx);  // 0063BA27 push ecx
    c.ecx = c.esp;  // 0063BA28 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0063BA2A mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 0063BA2E push 0x922E90
    W32(c.esp + 0x54u, 0x0u);  // 0063BA33 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D5E0, 0x0063BA40);  // 0063BA3B call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063BA40 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063BA43 push ecx
    c.eax = c.esp;  // 0063BA44 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063BA46 mov [esp+0x40], esp
    Push(c, c.ecx);  // 0063BA4A push ecx
    W32(c.eax, 0x12Cu);  // 0063BA4B mov dword ptr [eax], 0x12C
    W32(c.esp + 0x44u, c.esp);  // 0063BA51 mov [esp+0x44], esp
    c.eax = c.esp;  // 0063BA55 mov eax, esp
    Push(c, c.ecx);  // 0063BA57 push ecx
    c.ecx = c.esp;  // 0063BA58 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063BA5A mov [esp+0x48], esp
    Push(c, 0x811BA0u);  // 0063BA5E push 0x811BA0
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 0063BA63 mov byte ptr [esp+0x60], 0x01
    W32(c.eax, c.xmm[0].u[0]);  // 0063BA68 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063BA71);  // 0063BA6C call 0x0011EB50
    Push(c, c.ecx);  // 0063BA71 push ecx
    c.ecx = c.esp;  // 0063BA72 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063BA74 mov [esp+0x48], esp
    Push(c, 0x811A38u);  // 0063BA78 push 0x811A38
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0063BA7D mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011EB50, 0x0063BA87);  // 0063BA82 call 0x0011EB50
    c.edx = R32(c.esi);  // 0063BA87 mov edx, [esi]
    Push(c, c.ecx);  // 0063BA89 push ecx
    c.eax = c.esp;  // 0063BA8A mov eax, esp
    W32(c.eax, c.edx);  // 0063BA8C mov [eax], edx
    c.eax = c.esp + 0x38u;  // 0063BA8E lea eax, [esp+0x38]
    W32(c.esp + 0x58u, c.esp);  // 0063BA92 mov [esp+0x58], esp
    c.esi = c.esi | 0xFFFFFFFFu;  // 0063BA96 or esi, 0xFFFFFFFF
    Push(c, c.eax);  // 0063BA99 push eax
    W32(c.esp + 0x68u, c.esi);  // 0063BA9A mov [esp+0x68], esi
    CallAt(c, 0x006397F0, 0x0063BAA3);  // 0063BA9E call 0x006397F0
    Push(c, 0xCu);  // 0063BAA3 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063BAAB);  // 0063BAA5 call [0x00922928]
    c.ecx = R32(c.esp + 0x40u);  // 0063BAAB mov ecx, [esp+0x40]
    c.esp = c.esp + 0x30u;  // 0063BAAF add esp, 0x30
    ua = c.eax;
    c.ebx = 0x60A510u;  // 0063BAB4 mov ebx, 0x60A510
    if (ua != 0) {  // 0063BAB9 jz 0x0063BAC9
        W32(c.eax, 0x7F5BA0u);  // 0063BABB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0063BAC1 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ecx);  // 0063BAC4 mov [eax+0x08], ecx
        goto loc_0063BACB;  // 0063BAC7 jmp 0x0063BACB
    }
    c.eax = 0u;  // 0063BAC9 xor eax, eax
loc_0063BACB:
    Push(c, 0x0u);  // 0063BACB push 0x00
    Push(c, c.eax);  // 0063BACD push eax
    Push(c, c.ecx);  // 0063BACE push ecx
    Push(c, 0x0u);  // 0063BACF push 0x00
    Push(c, 0x0u);  // 0063BAD1 push 0x00
    Push(c, 0x0u);  // 0063BAD3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063BADB);  // 0063BAD5 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063BADB mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063BAE0 add esp, 0x18
    if (c.eax != 0) {  // 0063BAE5 jz 0x0063BAEC
        c.edi = c.eax + 0x4u;  // 0063BAE7 lea edi, [eax+0x04]
        goto loc_0063BAEE;  // 0063BAEA jmp 0x0063BAEE
    }
    c.edi = 0u;  // 0063BAEC xor edi, edi
loc_0063BAEE:
    Push(c, c.ecx);  // 0063BAEE push ecx
    W32(c.esp + 0x34u, c.esp);  // 0063BAEF mov [esp+0x34], esp
    c.eax = c.esp;  // 0063BAF3 mov eax, esp
    Push(c, c.ecx);  // 0063BAF5 push ecx
    c.ecx = c.esp;  // 0063BAF6 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0063BAF8 mov [esp+0x38], esp
    Push(c, 0x7FA63Cu);  // 0063BAFC push 0x7FA63C
    W32(c.eax, 0x3u);  // 0063BB01 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0063BB0C);  // 0063BB07 call 0x0011EB50
    c.ecx = R32(0x922EA4u);  // 0063BB0C mov ecx, [0x00922EA4]
    c.edx = R32(0x922EBCu);  // 0063BB12 mov edx, [0x00922EBC]
    Push(c, c.ecx);  // 0063BB18 push ecx
    Push(c, c.edx);  // 0063BB19 push edx
    Push(c, c.ecx);  // 0063BB1A push ecx
    c.ecx = c.esp;  // 0063BB1B mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0063BB1D mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 0063BB21 push 0x922E90
    W32(c.esp + 0x54u, 0x3u);  // 0063BB26 mov dword ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D5E0, 0x0063BB33);  // 0063BB2E call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063BB33 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063BB36 push ecx
    c.eax = c.esp;  // 0063BB37 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063BB39 mov [esp+0x40], esp
    Push(c, c.ecx);  // 0063BB3D push ecx
    W32(c.eax, 0x1F4u);  // 0063BB3E mov dword ptr [eax], 0x1F4
    W32(c.esp + 0x44u, c.esp);  // 0063BB44 mov [esp+0x44], esp
    c.eax = c.esp;  // 0063BB48 mov eax, esp
    Push(c, c.ecx);  // 0063BB4A push ecx
    c.ecx = c.esp;  // 0063BB4B mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063BB4D mov [esp+0x48], esp
    Push(c, 0x811B94u);  // 0063BB51 push 0x811B94
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 0063BB56 mov byte ptr [esp+0x60], 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 0063BB5B movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063BB64);  // 0063BB5F call 0x0011EB50
    Push(c, c.ecx);  // 0063BB64 push ecx
    c.ecx = c.esp;  // 0063BB65 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063BB67 mov [esp+0x48], esp
    Push(c, 0x811950u);  // 0063BB6B push 0x811950
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 0063BB70 mov byte ptr [esp+0x64], 0x05
    CallAt(c, 0x0011EB50, 0x0063BB7A);  // 0063BB75 call 0x0011EB50
    Push(c, c.ecx);  // 0063BB7A push ecx
    c.ecx = R32(c.edi);  // 0063BB7B mov ecx, [edi]
    c.eax = c.esp;  // 0063BB7D mov eax, esp
    c.edx = c.esp + 0x38u;  // 0063BB7F lea edx, [esp+0x38]
    W32(c.esp + 0x58u, c.esp);  // 0063BB83 mov [esp+0x58], esp
    Push(c, c.edx);  // 0063BB87 push edx
    W32(c.eax, c.ecx);  // 0063BB88 mov [eax], ecx
    W32(c.esp + 0x68u, c.esi);  // 0063BB8A mov [esp+0x68], esi
    CallAt(c, 0x006397F0, 0x0063BB93);  // 0063BB8E call 0x006397F0
    Push(c, 0xCu);  // 0063BB93 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063BB9B);  // 0063BB95 call [0x00922928]
    c.ecx = R32(c.esp + 0x40u);  // 0063BB9B mov ecx, [esp+0x40]
    c.esp = c.esp + 0x30u;  // 0063BB9F add esp, 0x30
    if (c.eax != 0) {  // 0063BBA4 jz 0x0063BBB4
        W32(c.eax, 0x7F5BA0u);  // 0063BBA6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0063BBAC mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ecx);  // 0063BBAF mov [eax+0x08], ecx
        goto loc_0063BBB6;  // 0063BBB2 jmp 0x0063BBB6
    }
    c.eax = 0u;  // 0063BBB4 xor eax, eax
loc_0063BBB6:
    Push(c, 0x0u);  // 0063BBB6 push 0x00
    Push(c, c.eax);  // 0063BBB8 push eax
    Push(c, c.ecx);  // 0063BBB9 push ecx
    Push(c, 0x0u);  // 0063BBBA push 0x00
    Push(c, 0x0u);  // 0063BBBC push 0x00
    Push(c, 0x0u);  // 0063BBBE push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063BBC6);  // 0063BBC0 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063BBC6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063BBCB add esp, 0x18
    if (c.eax != 0) {  // 0063BBD0 jz 0x0063BBD7
        c.edi = c.eax + 0x4u;  // 0063BBD2 lea edi, [eax+0x04]
        goto loc_0063BBD9;  // 0063BBD5 jmp 0x0063BBD9
    }
    c.edi = 0u;  // 0063BBD7 xor edi, edi
loc_0063BBD9:
    Push(c, c.ecx);  // 0063BBD9 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0063BBDA mov [esp+0x34], esp
    c.eax = c.esp;  // 0063BBDE mov eax, esp
    Push(c, c.ecx);  // 0063BBE0 push ecx
    c.ecx = c.esp;  // 0063BBE1 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0063BBE3 mov [esp+0x38], esp
    Push(c, 0x7F91ACu);  // 0063BBE7 push 0x7F91AC
    W32(c.eax, 0x3u);  // 0063BBEC mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0063BBF7);  // 0063BBF2 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063BBF7 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063BBFC mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063BC02 push eax
    Push(c, c.ecx);  // 0063BC03 push ecx
    Push(c, c.ecx);  // 0063BC04 push ecx
    c.ecx = c.esp;  // 0063BC05 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0063BC07 mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 0063BC0B push 0x922E90
    W32(c.esp + 0x54u, 0x6u);  // 0063BC10 mov dword ptr [esp+0x54], 0x06
    CallAt(c, 0x0011D5E0, 0x0063BC1D);  // 0063BC18 call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063BC1D xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063BC20 push ecx
    c.eax = c.esp;  // 0063BC21 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063BC23 mov [esp+0x40], esp
    Push(c, c.ecx);  // 0063BC27 push ecx
    W32(c.eax, 0x12Cu);  // 0063BC28 mov dword ptr [eax], 0x12C
    W32(c.esp + 0x44u, c.esp);  // 0063BC2E mov [esp+0x44], esp
    c.eax = c.esp;  // 0063BC32 mov eax, esp
    Push(c, c.ecx);  // 0063BC34 push ecx
    c.ecx = c.esp;  // 0063BC35 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063BC37 mov [esp+0x48], esp
    Push(c, 0x811B88u);  // 0063BC3B push 0x811B88
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 0063BC40 mov byte ptr [esp+0x60], 0x07
    W32(c.eax, c.xmm[0].u[0]);  // 0063BC45 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063BC4E);  // 0063BC49 call 0x0011EB50
    Push(c, c.ecx);  // 0063BC4E push ecx
    c.ecx = c.esp;  // 0063BC4F mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063BC51 mov [esp+0x48], esp
    Push(c, 0x811A38u);  // 0063BC55 push 0x811A38
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 0063BC5A mov byte ptr [esp+0x64], 0x08
    CallAt(c, 0x0011EB50, 0x0063BC64);  // 0063BC5F call 0x0011EB50
    c.edx = R32(c.edi);  // 0063BC64 mov edx, [edi]
    Push(c, c.ecx);  // 0063BC66 push ecx
    c.eax = c.esp;  // 0063BC67 mov eax, esp
    W32(c.eax, c.edx);  // 0063BC69 mov [eax], edx
    c.eax = c.esp + 0x38u;  // 0063BC6B lea eax, [esp+0x38]
    W32(c.esp + 0x58u, c.esp);  // 0063BC6F mov [esp+0x58], esp
    Push(c, c.eax);  // 0063BC73 push eax
    W32(c.esp + 0x68u, c.esi);  // 0063BC74 mov [esp+0x68], esi
    CallAt(c, 0x006397F0, 0x0063BC7D);  // 0063BC78 call 0x006397F0
    Push(c, 0xCu);  // 0063BC7D push 0x0C
    CallAt(c, R32(0x922928u), 0x0063BC85);  // 0063BC7F call [0x00922928]
    c.ecx = R32(c.esp + 0x40u);  // 0063BC85 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x30u;  // 0063BC89 add esp, 0x30
    if (c.eax != 0) {  // 0063BC8E jz 0x0063BC9E
        W32(c.eax, 0x7F5BA0u);  // 0063BC90 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0063BC96 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ecx);  // 0063BC99 mov [eax+0x08], ecx
        goto loc_0063BCA0;  // 0063BC9C jmp 0x0063BCA0
    }
    c.eax = 0u;  // 0063BC9E xor eax, eax
loc_0063BCA0:
    Push(c, 0x0u);  // 0063BCA0 push 0x00
    Push(c, c.eax);  // 0063BCA2 push eax
    Push(c, c.ecx);  // 0063BCA3 push ecx
    Push(c, 0x0u);  // 0063BCA4 push 0x00
    Push(c, 0x0u);  // 0063BCA6 push 0x00
    Push(c, 0x0u);  // 0063BCA8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063BCB0);  // 0063BCAA call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063BCB0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063BCB5 add esp, 0x18
    if (c.eax != 0) {  // 0063BCBA jz 0x0063BCC1
        c.edi = c.eax + 0x4u;  // 0063BCBC lea edi, [eax+0x04]
        goto loc_0063BCC3;  // 0063BCBF jmp 0x0063BCC3
    }
    c.edi = 0u;  // 0063BCC1 xor edi, edi
loc_0063BCC3:
    Push(c, c.ecx);  // 0063BCC3 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0063BCC4 mov [esp+0x34], esp
    c.eax = c.esp;  // 0063BCC8 mov eax, esp
    Push(c, c.ecx);  // 0063BCCA push ecx
    c.ecx = c.esp;  // 0063BCCB mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0063BCCD mov [esp+0x38], esp
    Push(c, 0x811B80u);  // 0063BCD1 push 0x811B80
    W32(c.eax, 0x3u);  // 0063BCD6 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0063BCE1);  // 0063BCDC call 0x0011EB50
    c.ecx = R32(0x922EA4u);  // 0063BCE1 mov ecx, [0x00922EA4]
    c.edx = R32(0x922EBCu);  // 0063BCE7 mov edx, [0x00922EBC]
    Push(c, c.ecx);  // 0063BCED push ecx
    Push(c, c.edx);  // 0063BCEE push edx
    Push(c, c.ecx);  // 0063BCEF push ecx
    c.ecx = c.esp;  // 0063BCF0 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0063BCF2 mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 0063BCF6 push 0x922E90
    W32(c.esp + 0x54u, 0x9u);  // 0063BCFB mov dword ptr [esp+0x54], 0x09
    CallAt(c, 0x0011D5E0, 0x0063BD08);  // 0063BD03 call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063BD08 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063BD0B push ecx
    c.eax = c.esp;  // 0063BD0C mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0063BD0E mov [esp+0x40], esp
    Push(c, c.ecx);  // 0063BD12 push ecx
    W32(c.eax, 0x1F4u);  // 0063BD13 mov dword ptr [eax], 0x1F4
    W32(c.esp + 0x44u, c.esp);  // 0063BD19 mov [esp+0x44], esp
    c.eax = c.esp;  // 0063BD1D mov eax, esp
    Push(c, c.ecx);  // 0063BD1F push ecx
    c.ecx = c.esp;  // 0063BD20 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063BD22 mov [esp+0x48], esp
    Push(c, 0x811B74u);  // 0063BD26 push 0x811B74
    W8(c.esp + 0x60u, uint8_t(0xAu));  // 0063BD2B mov byte ptr [esp+0x60], 0x0A
    W32(c.eax, c.xmm[0].u[0]);  // 0063BD30 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063BD39);  // 0063BD34 call 0x0011EB50
    Push(c, c.ecx);  // 0063BD39 push ecx
    c.ecx = c.esp;  // 0063BD3A mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063BD3C mov [esp+0x48], esp
    Push(c, 0x811950u);  // 0063BD40 push 0x811950
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 0063BD45 mov byte ptr [esp+0x64], 0x0B
    CallAt(c, 0x0011EB50, 0x0063BD4F);  // 0063BD4A call 0x0011EB50
    Push(c, c.ecx);  // 0063BD4F push ecx
    c.ecx = R32(c.edi);  // 0063BD50 mov ecx, [edi]
    c.eax = c.esp;  // 0063BD52 mov eax, esp
    c.edx = c.esp + 0x38u;  // 0063BD54 lea edx, [esp+0x38]
    W32(c.esp + 0x58u, c.esp);  // 0063BD58 mov [esp+0x58], esp
    Push(c, c.edx);  // 0063BD5C push edx
    W32(c.eax, c.ecx);  // 0063BD5D mov [eax], ecx
    W32(c.esp + 0x68u, c.esi);  // 0063BD5F mov [esp+0x68], esi
    CallAt(c, 0x006397F0, 0x0063BD68);  // 0063BD63 call 0x006397F0
    Push(c, 0xCu);  // 0063BD68 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063BD70);  // 0063BD6A call [0x00922928]
    c.ecx = R32(c.esp + 0x40u);  // 0063BD70 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x30u;  // 0063BD74 add esp, 0x30
    if (c.eax != 0) {  // 0063BD79 jz 0x0063BD89
        W32(c.eax, 0x7F5BA0u);  // 0063BD7B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0063BD81 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ecx);  // 0063BD84 mov [eax+0x08], ecx
        goto loc_0063BD8B;  // 0063BD87 jmp 0x0063BD8B
    }
    c.eax = 0u;  // 0063BD89 xor eax, eax
loc_0063BD8B:
    Push(c, 0x0u);  // 0063BD8B push 0x00
    Push(c, c.eax);  // 0063BD8D push eax
    Push(c, c.ecx);  // 0063BD8E push ecx
    Push(c, 0x0u);  // 0063BD8F push 0x00
    Push(c, 0x0u);  // 0063BD91 push 0x00
    Push(c, 0x0u);  // 0063BD93 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063BD9B);  // 0063BD95 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063BD9B add esp, 0x18
    Push(c, 0x80E738u);  // 0063BD9E push 0x80E738
    c.ecx = c.esp + 0x14u;  // 0063BDA3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063BDAC);  // 0063BDA7 call 0x0011EB50
    Push(c, 0x0u);  // 0063BDAC push 0x00
    Push(c, 0x0u);  // 0063BDAE push 0x00
    Push(c, 0x0u);  // 0063BDB0 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063BDB2 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063BDB6 push 0xD786B4C
    Push(c, c.eax);  // 0063BDBB push eax
    W32(c.esp + 0x50u, 0xCu);  // 0063BDBC mov dword ptr [esp+0x50], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0063BDCA);  // 0063BDC4 call [0x009221C4]
    Push(c, c.eax);  // 0063BDCA push eax
    CallAt(c, R32(0x922540u), 0x0063BDD1);  // 0063BDCB call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0063BDD1 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0063BDD4 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.esi);  // 0063BDD8 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063BDE1);  // 0063BDDC call 0x0011D640
    Push(c, 0x80E9A4u);  // 0063BDE1 push 0x80E9A4
    c.ecx = c.esp + 0x14u;  // 0063BDE6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063BDEF);  // 0063BDEA call 0x0011EB50
    Push(c, 0x0u);  // 0063BDEF push 0x00
    Push(c, 0x0u);  // 0063BDF1 push 0x00
    Push(c, 0x0u);  // 0063BDF3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063BDF5 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063BDF9 push 0xD786B4C
    Push(c, c.ecx);  // 0063BDFE push ecx
    W32(c.esp + 0x50u, 0xDu);  // 0063BDFF mov dword ptr [esp+0x50], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0063BE0D);  // 0063BE07 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063BE0D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063BE10 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063BE14 mov edi, eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063BE16 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063BE1F);  // 0063BE1A call 0x0011D640
    Push(c, 0x80E994u);  // 0063BE1F push 0x80E994
    c.ecx = c.esp + 0x14u;  // 0063BE24 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063BE2D);  // 0063BE28 call 0x0011EB50
    Push(c, 0x0u);  // 0063BE2D push 0x00
    Push(c, 0x0u);  // 0063BE2F push 0x00
    Push(c, 0x0u);  // 0063BE31 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0063BE33 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063BE37 push 0xD786B4C
    Push(c, c.edx);  // 0063BE3C push edx
    W32(c.esp + 0x50u, 0xEu);  // 0063BE3D mov dword ptr [esp+0x50], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0063BE4B);  // 0063BE45 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063BE4B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063BE4E lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0063BE52 mov ebx, eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063BE54 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063BE5D);  // 0063BE58 call 0x0011D640
    Push(c, 0x80E980u);  // 0063BE5D push 0x80E980
    c.ecx = c.esp + 0x14u;  // 0063BE62 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063BE6B);  // 0063BE66 call 0x0011EB50
    Push(c, 0x0u);  // 0063BE6B push 0x00
    Push(c, 0x0u);  // 0063BE6D push 0x00
    Push(c, 0x0u);  // 0063BE6F push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063BE71 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063BE75 push 0xD786B4C
    Push(c, c.eax);  // 0063BE7A push eax
    W32(c.esp + 0x50u, 0xFu);  // 0063BE7B mov dword ptr [esp+0x50], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0063BE89);  // 0063BE83 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063BE89 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063BE8C lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0063BE90 mov ebp, eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063BE92 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063BE9B);  // 0063BE96 call 0x0011D640
    Push(c, 0x80E964u);  // 0063BE9B push 0x80E964
    c.ecx = c.esp + 0x14u;  // 0063BEA0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063BEA9);  // 0063BEA4 call 0x0011EB50
    Push(c, 0x0u);  // 0063BEA9 push 0x00
    Push(c, 0x0u);  // 0063BEAB push 0x00
    Push(c, 0x0u);  // 0063BEAD push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063BEAF lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063BEB3 push 0xD786B4C
    Push(c, c.ecx);  // 0063BEB8 push ecx
    W32(c.esp + 0x50u, 0x10u);  // 0063BEB9 mov dword ptr [esp+0x50], 0x10
    CallAt(c, R32(0x9221C4u), 0x0063BEC7);  // 0063BEC1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063BEC7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063BECA lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0063BECE mov [esp+0x18], eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063BED2 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063BEDB);  // 0063BED6 call 0x0011D640
    Push(c, 0x80E948u);  // 0063BEDB push 0x80E948
    c.ecx = c.esp + 0x14u;  // 0063BEE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063BEE9);  // 0063BEE4 call 0x0011EB50
    Push(c, 0x0u);  // 0063BEE9 push 0x00
    Push(c, 0x0u);  // 0063BEEB push 0x00
    Push(c, 0x0u);  // 0063BEED push 0x00
    c.edx = c.esp + 0x1Cu;  // 0063BEEF lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063BEF3 push 0xD786B4C
    Push(c, c.edx);  // 0063BEF8 push edx
    W32(c.esp + 0x50u, 0x11u);  // 0063BEF9 mov dword ptr [esp+0x50], 0x11
    CallAt(c, R32(0x9221C4u), 0x0063BF07);  // 0063BF01 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063BF07 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063BF0A lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 0063BF0E mov [esp+0x1C], eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063BF12 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063BF1B);  // 0063BF16 call 0x0011D640
    Push(c, 0x80E92Cu);  // 0063BF1B push 0x80E92C
    c.ecx = c.esp + 0x14u;  // 0063BF20 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063BF29);  // 0063BF24 call 0x0011EB50
    Push(c, 0x0u);  // 0063BF29 push 0x00
    Push(c, 0x0u);  // 0063BF2B push 0x00
    Push(c, 0x0u);  // 0063BF2D push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063BF2F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063BF33 push 0xD786B4C
    Push(c, c.eax);  // 0063BF38 push eax
    W32(c.esp + 0x50u, 0x12u);  // 0063BF39 mov dword ptr [esp+0x50], 0x12
    CallAt(c, R32(0x9221C4u), 0x0063BF47);  // 0063BF41 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063BF47 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063BF4A lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 0063BF4E mov [esp+0x20], eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063BF52 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063BF5B);  // 0063BF56 call 0x0011D640
    Push(c, 0x80E910u);  // 0063BF5B push 0x80E910
    c.ecx = c.esp + 0x14u;  // 0063BF60 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063BF69);  // 0063BF64 call 0x0011EB50
    Push(c, 0x0u);  // 0063BF69 push 0x00
    Push(c, 0x0u);  // 0063BF6B push 0x00
    Push(c, 0x0u);  // 0063BF6D push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063BF6F lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063BF73 push 0xD786B4C
    Push(c, c.ecx);  // 0063BF78 push ecx
    W32(c.esp + 0x50u, 0x13u);  // 0063BF79 mov dword ptr [esp+0x50], 0x13
    CallAt(c, R32(0x9221C4u), 0x0063BF87);  // 0063BF81 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063BF87 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063BF8A lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.eax);  // 0063BF8E mov [esp+0x24], eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063BF92 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063BF9B);  // 0063BF96 call 0x0011D640
    Push(c, 0x80E8F4u);  // 0063BF9B push 0x80E8F4
    c.ecx = c.esp + 0x14u;  // 0063BFA0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063BFA9);  // 0063BFA4 call 0x0011EB50
    Push(c, 0x0u);  // 0063BFA9 push 0x00
    Push(c, 0x0u);  // 0063BFAB push 0x00
    Push(c, 0x0u);  // 0063BFAD push 0x00
    c.edx = c.esp + 0x1Cu;  // 0063BFAF lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063BFB3 push 0xD786B4C
    Push(c, c.edx);  // 0063BFB8 push edx
    W32(c.esp + 0x50u, 0x14u);  // 0063BFB9 mov dword ptr [esp+0x50], 0x14
    CallAt(c, R32(0x9221C4u), 0x0063BFC7);  // 0063BFC1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063BFC7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063BFCA lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 0063BFCE mov [esp+0x28], eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063BFD2 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063BFDB);  // 0063BFD6 call 0x0011D640
    Push(c, 0x80E8D8u);  // 0063BFDB push 0x80E8D8
    c.ecx = c.esp + 0x14u;  // 0063BFE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063BFE9);  // 0063BFE4 call 0x0011EB50
    Push(c, 0x0u);  // 0063BFE9 push 0x00
    Push(c, 0x0u);  // 0063BFEB push 0x00
    Push(c, 0x0u);  // 0063BFED push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063BFEF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063BFF3 push 0xD786B4C
    Push(c, c.eax);  // 0063BFF8 push eax
    W32(c.esp + 0x50u, 0x15u);  // 0063BFF9 mov dword ptr [esp+0x50], 0x15
    CallAt(c, R32(0x9221C4u), 0x0063C007);  // 0063C001 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063C007 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063C00A lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 0063C00E mov [esp+0x2C], eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063C012 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063C01B);  // 0063C016 call 0x0011D640
    Push(c, 0x80E8BCu);  // 0063C01B push 0x80E8BC
    c.ecx = c.esp + 0x14u;  // 0063C020 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063C029);  // 0063C024 call 0x0011EB50
    Push(c, 0x0u);  // 0063C029 push 0x00
    Push(c, 0x0u);  // 0063C02B push 0x00
    Push(c, 0x0u);  // 0063C02D push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063C02F lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063C033 push 0xD786B4C
    Push(c, c.ecx);  // 0063C038 push ecx
    W32(c.esp + 0x50u, 0x16u);  // 0063C039 mov dword ptr [esp+0x50], 0x16
    CallAt(c, R32(0x9221C4u), 0x0063C047);  // 0063C041 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063C047 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063C04A lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.eax);  // 0063C04E mov [esp+0x30], eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063C052 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063C05B);  // 0063C056 call 0x0011D640
    Push(c, 0x80E8A0u);  // 0063C05B push 0x80E8A0
    c.ecx = c.esp + 0x18u;  // 0063C060 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063C069);  // 0063C064 call 0x0011EB50
    Push(c, 0x0u);  // 0063C069 push 0x00
    Push(c, 0x0u);  // 0063C06B push 0x00
    Push(c, 0x0u);  // 0063C06D push 0x00
    c.edx = c.esp + 0x20u;  // 0063C06F lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0063C073 push 0xD786B4C
    Push(c, c.edx);  // 0063C078 push edx
    W32(c.esp + 0x50u, 0x17u);  // 0063C079 mov dword ptr [esp+0x50], 0x17
    CallAt(c, R32(0x9221C4u), 0x0063C087);  // 0063C081 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063C087 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063C08A lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0063C08E mov [esp+0x10], eax
    W32(c.esp + 0x3Cu, c.esi);  // 0063C092 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0063C09B);  // 0063C096 call 0x0011D640
    Push(c, c.ebx);  // 0063C09B push ebx
    CallAt(c, R32(0x922564u), 0x0063C0A2);  // 0063C09C call [0x00922564]
    Push(c, c.edi);  // 0063C0A2 push edi
    CallAt(c, R32(0x922540u), 0x0063C0A9);  // 0063C0A3 call [0x00922540]
    Push(c, c.ebp);  // 0063C0A9 push ebp
    CallAt(c, R32(0x922540u), 0x0063C0B0);  // 0063C0AA call [0x00922540]
    c.eax = R32(c.esp + 0x24u);  // 0063C0B0 mov eax, [esp+0x24]
    Push(c, c.eax);  // 0063C0B4 push eax
    CallAt(c, R32(0x922540u), 0x0063C0BB);  // 0063C0B5 call [0x00922540]
    c.ecx = R32(c.esp + 0x2Cu);  // 0063C0BB mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0063C0BF push ecx
    CallAt(c, R32(0x922540u), 0x0063C0C6);  // 0063C0C0 call [0x00922540]
    c.edx = R32(c.esp + 0x34u);  // 0063C0C6 mov edx, [esp+0x34]
    Push(c, c.edx);  // 0063C0CA push edx
    CallAt(c, R32(0x922540u), 0x0063C0D1);  // 0063C0CB call [0x00922540]
    c.eax = R32(c.esp + 0x3Cu);  // 0063C0D1 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 0063C0D5 push eax
    CallAt(c, R32(0x922540u), 0x0063C0DC);  // 0063C0D6 call [0x00922540]
    c.ecx = R32(c.esp + 0x44u);  // 0063C0DC mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 0063C0E0 push ecx
    CallAt(c, R32(0x922540u), 0x0063C0E7);  // 0063C0E1 call [0x00922540]
    c.edx = R32(c.esp + 0x4Cu);  // 0063C0E7 mov edx, [esp+0x4C]
    Push(c, c.edx);  // 0063C0EB push edx
    CallAt(c, R32(0x922540u), 0x0063C0F2);  // 0063C0EC call [0x00922540]
    c.eax = R32(c.esp + 0x54u);  // 0063C0F2 mov eax, [esp+0x54]
    Push(c, c.eax);  // 0063C0F6 push eax
    CallAt(c, R32(0x922540u), 0x0063C0FD);  // 0063C0F7 call [0x00922540]
    c.ecx = R32(c.esp + 0x38u);  // 0063C0FD mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0063C101 push ecx
    CallAt(c, R32(0x922540u), 0x0063C108);  // 0063C102 call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 0063C108 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x2Cu;  // 0063C10C add esp, 0x2C
    c.edi = Pop(c);  // 0063C10F pop edi
    c.esi = Pop(c);  // 0063C110 pop esi
    c.ebp = Pop(c);  // 0063C111 pop ebp
    W32(c.fs_base, c.ecx);  // 0063C112 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063C119 pop ebx
    c.esp = c.esp + 0x30u;  // 0063C11A add esp, 0x30
    return Ret(c);  // 0063C11D ret
}

// BroLvl_piano_lupo__event5_falling_ruins_WaitTill_63CCE0 (0063CCE0): the texts ev5_ruins_falling_trig, piano_lupo::event5_falling_ruins, BAN_BLO_IthinkImightact, ev5_pillar_1a, sbm17, ev5_pillar_1b, sbm18, ev5_pillar_2, sbm14, ev5_pillar_3, sbm15, ev5_pillar_top, sbm16, ev5_pillar_4a, sbm20, ev5_pillar_4b, sbm19, stuka_ruins_bomber, event5_stukabomb_ruins, stuka, ev5_ruins_org, Ruins_Fall, ruins bombs dropped, ev5_column_org, Column_Fall, colmn_ex; calls ScriptString_FromText, Scr_HashName, ScriptString_Release, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread, Scr_WaitTill, ScrWait_NotifyName, Scr_Wait; the script interface's 0x9221C4, 0x9221C0, 0x92220C, 0x922C44, 0x922928, 0x92216C, 0x9221E4, 0x9221EC, 0x922A30, 0x922A34, 0x922A3C; an SEH frame
void BroLvl_piano_lupo__event5_falling_ruins_WaitTill_63CCE0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0063CCE0 push 0xFFFFFFFF
    Push(c, 0x356C61u);  // 0063CCE2 push 0x356C61
    c.eax = R32(c.fs_base);  // 0063CCE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063CCED push eax
    W32(c.fs_base, c.esp);  // 0063CCEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0063CCF5 sub esp, 0x14
    Push(c, c.ebx);  // 0063CCF8 push ebx
    Push(c, c.ebp);  // 0063CCF9 push ebp
    Push(c, c.esi);  // 0063CCFA push esi
    Push(c, c.edi);  // 0063CCFB push edi
    Push(c, 0x811D74u);  // 0063CCFC push 0x811D74
    c.ecx = c.esp + 0x14u;  // 0063CD01 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CD0A);  // 0063CD05 call 0x0011EB50
    Push(c, 0x0u);  // 0063CD0A push 0x00
    Push(c, 0x0u);  // 0063CD0C push 0x00
    Push(c, 0x0u);  // 0063CD0E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063CD10 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063CD14 push 0xD786B4C
    Push(c, c.eax);  // 0063CD19 push eax
    W32(c.esp + 0x40u, 0x0u);  // 0063CD1A mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x0063CD28);  // 0063CD22 call [0x009221C4]
    c.ecx = c.esp + 0x2Cu;  // 0063CD28 lea ecx, [esp+0x2C]
    Push(c, 0x811D50u);  // 0063CD2C push 0x811D50
    Push(c, c.ecx);  // 0063CD31 push ecx
    c.esi = c.eax;  // 0063CD32 mov esi, eax
    CallAt(c, 0x0011D890, 0x0063CD39);  // 0063CD34 call 0x0011D890
    c.eax = R32(c.eax);  // 0063CD39 mov eax, [eax]
    Push(c, c.eax);  // 0063CD3B push eax
    Push(c, 0xE2A210CFu);  // 0063CD3C push 0xE2A210CF
    Push(c, c.esi);  // 0063CD41 push esi
    CallAt(c, R32(0x9221C0u), 0x0063CD48);  // 0063CD42 call [0x009221C0]
    c.eax = (c.eax & 0xFF);  // 0063CD48 movzx eax, al
    c.esp = c.esp + 0x28u;  // 0063CD4B add esp, 0x28
    SetLow8(c.ebx, (c.eax != 0) ? 1u : 0u);  // 0063CD50 setnz bl
    c.esi = c.esi | 0xFFFFFFFFu;  // 0063CD53 or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0063CD56 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0063CD5A mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CD63);  // 0063CD5E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0063D482;  // 0063CD65 jz 0x0063D482
    Push(c, 0x8031E4u);  // 0063CD6B push 0x8031E4
    c.ecx = c.esp + 0x14u;  // 0063CD70 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CD79);  // 0063CD74 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063CD79 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0063CD7F mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0063CD85 push 0x00
    Push(c, 0x0u);  // 0063CD87 push 0x00
    c.ecx = c.esp + 0x18u;  // 0063CD89 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0063CD8D push ecx
    Push(c, c.eax);  // 0063CD8E push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0063CD8F mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x92220Cu), 0x0063CD9D);  // 0063CD97 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063CD9D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0063CDA0 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0063CDA4 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CDAD);  // 0063CDA8 call 0x0011D640
    Push(c, 0x80EC8Cu);  // 0063CDAD push 0x80EC8C
    c.ecx = c.esp + 0x14u;  // 0063CDB2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CDBB);  // 0063CDB6 call 0x0011EB50
    Push(c, 0x0u);  // 0063CDBB push 0x00
    Push(c, 0x0u);  // 0063CDBD push 0x00
    Push(c, 0x0u);  // 0063CDBF push 0x00
    c.edx = c.esp + 0x1Cu;  // 0063CDC1 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063CDC5 push 0xD786B4C
    Push(c, c.edx);  // 0063CDCA push edx
    W32(c.esp + 0x40u, 0x2u);  // 0063CDCB mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x0063CDD9);  // 0063CDD3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063CDD9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063CDDC lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063CDE0 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063CDE2 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CDEB);  // 0063CDE6 call 0x0011D640
    Push(c, 0x811D48u);  // 0063CDEB push 0x811D48
    c.ecx = c.esp + 0x14u;  // 0063CDF0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CDF9);  // 0063CDF4 call 0x0011EB50
    Push(c, c.ecx);  // 0063CDF9 push ecx
    c.eax = c.esp + 0x14u;  // 0063CDFA lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0063CDFE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063CE00 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0063CE04 push eax
    W32(c.esp + 0x34u, 0x3u);  // 0063CE05 mov dword ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D5E0, 0x0063CE12);  // 0063CE0D call 0x0011D5E0
    Push(c, c.edi);  // 0063CE12 push edi
    CallAt(c, R32(0x922C44u), 0x0063CE19);  // 0063CE13 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0063CE19 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063CE1C lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0063CE20 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CE29);  // 0063CE24 call 0x0011D640
    Push(c, 0x80EC54u);  // 0063CE29 push 0x80EC54
    c.ecx = c.esp + 0x14u;  // 0063CE2E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CE37);  // 0063CE32 call 0x0011EB50
    Push(c, 0x0u);  // 0063CE37 push 0x00
    Push(c, 0x0u);  // 0063CE39 push 0x00
    Push(c, 0x0u);  // 0063CE3B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063CE3D lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063CE41 push 0xD786B4C
    Push(c, c.ecx);  // 0063CE46 push ecx
    W32(c.esp + 0x40u, 0x4u);  // 0063CE47 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x0063CE55);  // 0063CE4F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063CE55 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063CE58 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063CE5C mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063CE5E mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CE67);  // 0063CE62 call 0x0011D640
    Push(c, 0x811D40u);  // 0063CE67 push 0x811D40
    c.ecx = c.esp + 0x14u;  // 0063CE6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CE75);  // 0063CE70 call 0x0011EB50
    Push(c, c.ecx);  // 0063CE75 push ecx
    c.edx = c.esp + 0x14u;  // 0063CE76 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0063CE7A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063CE7C mov [esp+0x1C], esp
    Push(c, c.edx);  // 0063CE80 push edx
    W32(c.esp + 0x34u, 0x5u);  // 0063CE81 mov dword ptr [esp+0x34], 0x05
    CallAt(c, 0x0011D5E0, 0x0063CE8E);  // 0063CE89 call 0x0011D5E0
    Push(c, c.edi);  // 0063CE8E push edi
    CallAt(c, R32(0x922C44u), 0x0063CE95);  // 0063CE8F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0063CE95 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063CE98 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0063CE9C mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CEA5);  // 0063CEA0 call 0x0011D640
    Push(c, 0x80EC38u);  // 0063CEA5 push 0x80EC38
    c.ecx = c.esp + 0x14u;  // 0063CEAA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CEB3);  // 0063CEAE call 0x0011EB50
    Push(c, 0x0u);  // 0063CEB3 push 0x00
    Push(c, 0x0u);  // 0063CEB5 push 0x00
    Push(c, 0x0u);  // 0063CEB7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063CEB9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063CEBD push 0xD786B4C
    Push(c, c.eax);  // 0063CEC2 push eax
    W32(c.esp + 0x40u, 0x6u);  // 0063CEC3 mov dword ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221C4u), 0x0063CED1);  // 0063CECB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063CED1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063CED4 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063CED8 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063CEDA mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CEE3);  // 0063CEDE call 0x0011D640
    Push(c, 0x811D38u);  // 0063CEE3 push 0x811D38
    c.ecx = c.esp + 0x14u;  // 0063CEE8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CEF1);  // 0063CEEC call 0x0011EB50
    Push(c, c.ecx);  // 0063CEF1 push ecx
    c.edx = c.esp + 0x14u;  // 0063CEF2 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0063CEF6 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063CEF8 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0063CEFC push edx
    W32(c.esp + 0x34u, 0x7u);  // 0063CEFD mov dword ptr [esp+0x34], 0x07
    CallAt(c, 0x0011D5E0, 0x0063CF0A);  // 0063CF05 call 0x0011D5E0
    Push(c, c.edi);  // 0063CF0A push edi
    CallAt(c, R32(0x922C44u), 0x0063CF11);  // 0063CF0B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0063CF11 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063CF14 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0063CF18 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CF21);  // 0063CF1C call 0x0011D640
    Push(c, 0x80EC0Cu);  // 0063CF21 push 0x80EC0C
    c.ecx = c.esp + 0x14u;  // 0063CF26 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CF2F);  // 0063CF2A call 0x0011EB50
    Push(c, 0x0u);  // 0063CF2F push 0x00
    Push(c, 0x0u);  // 0063CF31 push 0x00
    Push(c, 0x0u);  // 0063CF33 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063CF35 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063CF39 push 0xD786B4C
    Push(c, c.eax);  // 0063CF3E push eax
    W32(c.esp + 0x40u, 0x8u);  // 0063CF3F mov dword ptr [esp+0x40], 0x08
    CallAt(c, R32(0x9221C4u), 0x0063CF4D);  // 0063CF47 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063CF4D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063CF50 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063CF54 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063CF56 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CF5F);  // 0063CF5A call 0x0011D640
    Push(c, 0x811D30u);  // 0063CF5F push 0x811D30
    c.ecx = c.esp + 0x14u;  // 0063CF64 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CF6D);  // 0063CF68 call 0x0011EB50
    Push(c, c.ecx);  // 0063CF6D push ecx
    c.edx = c.esp + 0x14u;  // 0063CF6E lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0063CF72 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063CF74 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0063CF78 push edx
    W32(c.esp + 0x34u, 0x9u);  // 0063CF79 mov dword ptr [esp+0x34], 0x09
    CallAt(c, 0x0011D5E0, 0x0063CF86);  // 0063CF81 call 0x0011D5E0
    Push(c, c.edi);  // 0063CF86 push edi
    CallAt(c, R32(0x922C44u), 0x0063CF8D);  // 0063CF87 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0063CF8D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063CF90 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0063CF94 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CF9D);  // 0063CF98 call 0x0011D640
    Push(c, 0x811D20u);  // 0063CF9D push 0x811D20
    c.ecx = c.esp + 0x14u;  // 0063CFA2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CFAB);  // 0063CFA6 call 0x0011EB50
    Push(c, 0x0u);  // 0063CFAB push 0x00
    Push(c, 0x0u);  // 0063CFAD push 0x00
    Push(c, 0x0u);  // 0063CFAF push 0x00
    W32(c.esp + 0x38u, 0xAu);  // 0063CFB1 mov dword ptr [esp+0x38], 0x0A
    Push(c, 0xD786B4Cu);  // 0063CFB9 push 0xD786B4C
    c.eax = c.esp + 0x20u;  // 0063CFBE lea eax, [esp+0x20]
    Push(c, c.eax);  // 0063CFC2 push eax
    CallAt(c, R32(0x9221C4u), 0x0063CFC9);  // 0063CFC3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063CFC9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063CFCC lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063CFD0 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063CFD2 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063CFDB);  // 0063CFD6 call 0x0011D640
    Push(c, 0x811D18u);  // 0063CFDB push 0x811D18
    c.ecx = c.esp + 0x14u;  // 0063CFE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CFE9);  // 0063CFE4 call 0x0011EB50
    Push(c, c.ecx);  // 0063CFE9 push ecx
    c.edx = c.esp + 0x14u;  // 0063CFEA lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0063CFEE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063CFF0 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0063CFF4 push edx
    W32(c.esp + 0x34u, 0xBu);  // 0063CFF5 mov dword ptr [esp+0x34], 0x0B
    CallAt(c, 0x0011D5E0, 0x0063D002);  // 0063CFFD call 0x0011D5E0
    Push(c, c.edi);  // 0063D002 push edi
    CallAt(c, R32(0x922C44u), 0x0063D009);  // 0063D003 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0063D009 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063D00C lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0063D010 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D019);  // 0063D014 call 0x0011D640
    Push(c, 0x80EBF4u);  // 0063D019 push 0x80EBF4
    c.ecx = c.esp + 0x14u;  // 0063D01E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063D027);  // 0063D022 call 0x0011EB50
    Push(c, 0x0u);  // 0063D027 push 0x00
    Push(c, 0x0u);  // 0063D029 push 0x00
    Push(c, 0x0u);  // 0063D02B push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063D02D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063D031 push 0xD786B4C
    Push(c, c.eax);  // 0063D036 push eax
    W32(c.esp + 0x40u, 0xCu);  // 0063D037 mov dword ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0063D045);  // 0063D03F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063D045 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063D048 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063D04C mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063D04E mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D057);  // 0063D052 call 0x0011D640
    Push(c, 0x811D10u);  // 0063D057 push 0x811D10
    c.ecx = c.esp + 0x14u;  // 0063D05C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063D065);  // 0063D060 call 0x0011EB50
    Push(c, c.ecx);  // 0063D065 push ecx
    c.edx = c.esp + 0x14u;  // 0063D066 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0063D06A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063D06C mov [esp+0x1C], esp
    Push(c, c.edx);  // 0063D070 push edx
    W32(c.esp + 0x34u, 0xDu);  // 0063D071 mov dword ptr [esp+0x34], 0x0D
    CallAt(c, 0x0011D5E0, 0x0063D07E);  // 0063D079 call 0x0011D5E0
    Push(c, c.edi);  // 0063D07E push edi
    CallAt(c, R32(0x922C44u), 0x0063D085);  // 0063D07F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0063D085 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063D088 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0063D08C mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D095);  // 0063D090 call 0x0011D640
    Push(c, 0x80EBCCu);  // 0063D095 push 0x80EBCC
    c.ecx = c.esp + 0x14u;  // 0063D09A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063D0A3);  // 0063D09E call 0x0011EB50
    Push(c, 0x0u);  // 0063D0A3 push 0x00
    Push(c, 0x0u);  // 0063D0A5 push 0x00
    Push(c, 0x0u);  // 0063D0A7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063D0A9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063D0AD push 0xD786B4C
    Push(c, c.eax);  // 0063D0B2 push eax
    W32(c.esp + 0x40u, 0xEu);  // 0063D0B3 mov dword ptr [esp+0x40], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0063D0C1);  // 0063D0BB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063D0C1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063D0C4 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063D0C8 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063D0CA mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D0D3);  // 0063D0CE call 0x0011D640
    Push(c, 0x811D08u);  // 0063D0D3 push 0x811D08
    c.ecx = c.esp + 0x14u;  // 0063D0D8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063D0E1);  // 0063D0DC call 0x0011EB50
    W32(c.esp + 0x2Cu, 0xFu);  // 0063D0E1 mov dword ptr [esp+0x2C], 0x0F
    Push(c, c.ecx);  // 0063D0E9 push ecx
    c.edx = c.esp + 0x14u;  // 0063D0EA lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0063D0EE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063D0F0 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0063D0F4 push edx
    CallAt(c, 0x0011D5E0, 0x0063D0FA);  // 0063D0F5 call 0x0011D5E0
    Push(c, c.edi);  // 0063D0FA push edi
    CallAt(c, R32(0x922C44u), 0x0063D101);  // 0063D0FB call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0063D101 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063D104 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0063D108 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D111);  // 0063D10C call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063D111 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063D118 jz 0x0063D11F
        c.edi = c.eax + 0x4u;  // 0063D11A lea edi, [eax+0x04]
        goto loc_0063D121;  // 0063D11D jmp 0x0063D121
    }
    c.edi = 0u;  // 0063D11F xor edi, edi
loc_0063D121:
    Push(c, c.ecx);  // 0063D121 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063D122 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063D126 mov eax, esp
    Push(c, c.ecx);  // 0063D128 push ecx
    c.ecx = c.esp;  // 0063D129 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063D12B mov [esp+0x20], esp
    Push(c, 0x8107ECu);  // 0063D12F push 0x8107EC
    W32(c.eax, 0x4u);  // 0063D134 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x0063D13F);  // 0063D13A call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063D13F mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063D144 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063D14A push eax
    Push(c, c.ecx);  // 0063D14B push ecx
    Push(c, c.ecx);  // 0063D14C push ecx
    c.ecx = c.esp;  // 0063D14D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0063D14F mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0063D153 push 0x922E90
    W32(c.esp + 0x44u, 0x10u);  // 0063D158 mov dword ptr [esp+0x44], 0x10
    CallAt(c, 0x0011D5E0, 0x0063D165);  // 0063D160 call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063D165 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063D168 push ecx
    c.eax = c.esp;  // 0063D169 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0063D16B mov [esp+0x34], esp
    Push(c, c.ecx);  // 0063D16F push ecx
    W32(c.eax, 0x2710u);  // 0063D170 mov dword ptr [eax], 0x2710
    W32(c.esp + 0x38u, c.esp);  // 0063D176 mov [esp+0x38], esp
    c.eax = c.esp;  // 0063D17A mov eax, esp
    Push(c, c.ecx);  // 0063D17C push ecx
    c.ecx = c.esp;  // 0063D17D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0063D17F mov [esp+0x3C], esp
    Push(c, 0x811CF0u);  // 0063D183 push 0x811CF0
    W8(c.esp + 0x50u, uint8_t(0x11u));  // 0063D188 mov byte ptr [esp+0x50], 0x11
    W32(c.eax, c.xmm[0].u[0]);  // 0063D18D movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063D196);  // 0063D191 call 0x0011EB50
    Push(c, c.ecx);  // 0063D196 push ecx
    c.ecx = c.esp;  // 0063D197 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0063D199 mov [esp+0x44], esp
    Push(c, 0x7F4970u);  // 0063D19D push 0x7F4970
    W8(c.esp + 0x54u, uint8_t(0x12u));  // 0063D1A2 mov byte ptr [esp+0x54], 0x12
    CallAt(c, 0x0011EB50, 0x0063D1AC);  // 0063D1A7 call 0x0011EB50
    c.edx = R32(c.edi);  // 0063D1AC mov edx, [edi]
    Push(c, c.ecx);  // 0063D1AE push ecx
    c.eax = c.esp;  // 0063D1AF mov eax, esp
    W32(c.eax, c.edx);  // 0063D1B1 mov [eax], edx
    c.eax = c.esp + 0x48u;  // 0063D1B3 lea eax, [esp+0x48]
    W32(c.esp + 0x48u, c.esp);  // 0063D1B7 mov [esp+0x48], esp
    Push(c, c.eax);  // 0063D1BB push eax
    W32(c.esp + 0x58u, c.esi);  // 0063D1BC mov [esp+0x58], esi
    CallAt(c, 0x006397F0, 0x0063D1C5);  // 0063D1C0 call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063D1C5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063D1CA add esp, 0x2C
    if (c.eax != 0) {  // 0063D1CF jz 0x0063D1D6
        c.eax = c.eax + 0x4u;  // 0063D1D1 add eax, 0x04
        goto loc_0063D1D8;  // 0063D1D4 jmp 0x0063D1D8
    }
    c.eax = 0u;  // 0063D1D6 xor eax, eax
loc_0063D1D8:
    c.edi = R32(c.eax);  // 0063D1D8 mov edi, [eax]
    Push(c, 0xCu);  // 0063D1DA push 0x0C
    CallAt(c, R32(0x922928u), 0x0063D1E2);  // 0063D1DC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063D1E2 add esp, 0x04
    if (c.eax != 0) {  // 0063D1E7 jz 0x0063D1FB
        W32(c.eax, 0x7F5BA0u);  // 0063D1E9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x632330u);  // 0063D1EF mov dword ptr [eax+0x04], 0x632330
        W32(c.eax + 0x8u, c.edi);  // 0063D1F6 mov [eax+0x08], edi
        goto loc_0063D1FD;  // 0063D1F9 jmp 0x0063D1FD
    }
    c.eax = 0u;  // 0063D1FB xor eax, eax
loc_0063D1FD:
    Push(c, 0x0u);  // 0063D1FD push 0x00
    Push(c, c.eax);  // 0063D1FF push eax
    Push(c, c.edi);  // 0063D200 push edi
    Push(c, 0x0u);  // 0063D201 push 0x00
    Push(c, 0x0u);  // 0063D203 push 0x00
    Push(c, 0x0u);  // 0063D205 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063D20D);  // 0063D207 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063D20D add esp, 0x18
    Push(c, 0x811CE0u);  // 0063D210 push 0x811CE0
    c.ecx = c.esp + 0x14u;  // 0063D215 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063D21E);  // 0063D219 call 0x0011EB50
    Push(c, 0x0u);  // 0063D21E push 0x00
    Push(c, 0x0u);  // 0063D220 push 0x00
    Push(c, 0x0u);  // 0063D222 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063D224 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063D228 push 0xD786B4C
    Push(c, c.ecx);  // 0063D22D push ecx
    W32(c.esp + 0x40u, 0x13u);  // 0063D22E mov dword ptr [esp+0x40], 0x13
    CallAt(c, R32(0x9221C4u), 0x0063D23C);  // 0063D236 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063D23C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063D23F lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063D243 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063D245 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D24E);  // 0063D249 call 0x0011D640
    Push(c, 0x811CD4u);  // 0063D24E push 0x811CD4
    c.ecx = c.esp + 0x14u;  // 0063D253 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063D25C);  // 0063D257 call 0x0011EB50
    Push(c, 0x0u);  // 0063D25C push 0x00
    Push(c, 0x0u);  // 0063D25E push 0x00
    Push(c, 0x25635B90u);  // 0063D260 push 0x25635B90
    c.edx = c.esp + 0x1Cu;  // 0063D265 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0063D269 push edx
    Push(c, c.edi);  // 0063D26A push edi
    W32(c.esp + 0x40u, 0x14u);  // 0063D26B mov dword ptr [esp+0x40], 0x14
    CallAt(c, R32(0x9221E4u), 0x0063D279);  // 0063D273 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0063D279 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063D27C lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0063D280 mov ebx, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063D282 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D28B);  // 0063D286 call 0x0011D640
    c.eax = 0x25635B90u;  // 0063D28B mov eax, 0x25635B90
    Push(c, c.eax);  // 0063D290 push eax
    Push(c, c.ecx);  // 0063D291 push ecx
    c.eax = c.esp;  // 0063D292 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0063D294 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0063D298 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0063D29F);  // 0063D29A call 0x0011E570
    c.eax = R32(0x921F04u);  // 0063D29F mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063D2A4 add esp, 0x08
    if (c.eax != 0) {  // 0063D2A9 jz 0x0063D2B0
        c.ecx = c.eax + 0x4u;  // 0063D2AB lea ecx, [eax+0x04]
        goto loc_0063D2B2;  // 0063D2AE jmp 0x0063D2B2
    }
    c.ecx = 0u;  // 0063D2B0 xor ecx, ecx
loc_0063D2B2:
    Push(c, 0x80EC9Cu);  // 0063D2B2 push 0x80EC9C
    Push(c, c.ecx);  // 0063D2B7 push ecx
    c.ecx = R32(c.ecx);  // 0063D2B8 mov ecx, [ecx]
    c.eax = c.esp;  // 0063D2BA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0063D2BC mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0063D2C0 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0063D2C7);  // 0063D2C2 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0063D2C7 add esp, 0x08
    Push(c, 0x811CC4u);  // 0063D2CA push 0x811CC4
    c.ecx = c.esp + 0x14u;  // 0063D2CF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063D2D8);  // 0063D2D3 call 0x0011EB50
    Push(c, 0x0u);  // 0063D2D8 push 0x00
    Push(c, 0x0u);  // 0063D2DA push 0x00
    Push(c, 0x0u);  // 0063D2DC push 0x00
    c.edx = c.esp + 0x1Cu;  // 0063D2DE lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063D2E2 push 0xD786B4C
    Push(c, c.edx);  // 0063D2E7 push edx
    W32(c.esp + 0x40u, 0x15u);  // 0063D2E8 mov dword ptr [esp+0x40], 0x15
    CallAt(c, R32(0x9221C4u), 0x0063D2F6);  // 0063D2F0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063D2F6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063D2F9 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063D2FD mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063D2FF mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D308);  // 0063D303 call 0x0011D640
    Push(c, 0x811CB8u);  // 0063D308 push 0x811CB8
    c.ecx = c.esp + 0x14u;  // 0063D30D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063D316);  // 0063D311 call 0x0011EB50
    Push(c, 0x0u);  // 0063D316 push 0x00
    Push(c, 0x0u);  // 0063D318 push 0x00
    Push(c, 0x25635B90u);  // 0063D31A push 0x25635B90
    c.eax = c.esp + 0x1Cu;  // 0063D31F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0063D323 push eax
    Push(c, c.edi);  // 0063D324 push edi
    W32(c.esp + 0x40u, 0x16u);  // 0063D325 mov dword ptr [esp+0x40], 0x16
    CallAt(c, R32(0x9221E4u), 0x0063D333);  // 0063D32D call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0063D333 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063D336 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0063D33A mov ebp, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063D33C mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D345);  // 0063D340 call 0x0011D640
    Push(c, 0x3F800000u);  // 0063D345 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0063D34F);  // 0063D34A call 0x0011E4F0
    Push(c, c.ebx);  // 0063D34F push ebx
    CallAt(c, R32(0x9221ECu), 0x0063D356);  // 0063D350 call [0x009221EC]
    c.esp = c.esp + 0x8u;  // 0063D356 add esp, 0x08
    Push(c, 0x811CACu);  // 0063D359 push 0x811CAC
    c.ecx = c.esp + 0x14u;  // 0063D35E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063D367);  // 0063D362 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0063D367 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0x17u);  // 0063D36D mov dword ptr [esp+0x2C], 0x17
    if (ua != 0) {  // 0063D375 jz 0x0063D37C
        c.eax = c.eax + 0x6u;  // 0063D377 add eax, 0x06
        goto loc_0063D37E;  // 0063D37A jmp 0x0063D37E
    }
    c.eax = 0u;  // 0063D37C xor eax, eax
loc_0063D37E:
    Push(c, 0x1u);  // 0063D37E push 0x01
    Push(c, 0x0u);  // 0063D380 push 0x00
    Push(c, 0x0u);  // 0063D382 push 0x00
    Push(c, 0x5B1AF321u);  // 0063D384 push 0x5B1AF321
    Push(c, c.eax);  // 0063D389 push eax
    CallAt(c, R32(0x922A30u), 0x0063D390);  // 0063D38A call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0063D390 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063D393 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063D397 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 0063D399 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D3A2);  // 0063D39D call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0063D3A2 mov ecx, [0x00921F04]
    if (c.ecx != 0) {  // 0063D3AA jz 0x0063D3B1
        c.ecx = c.ecx + 0x4u;  // 0063D3AC add ecx, 0x04
        goto loc_0063D3B3;  // 0063D3AF jmp 0x0063D3B3
    }
    c.ecx = 0u;  // 0063D3B1 xor ecx, ecx
loc_0063D3B3:
    c.eax = 0x5B1AF321u;  // 0063D3B3 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0063D3B8 push eax
    Push(c, c.ecx);  // 0063D3B9 push ecx
    c.ecx = R32(c.ecx);  // 0063D3BA mov ecx, [ecx]
    c.eax = c.esp;  // 0063D3BC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0063D3BE mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0063D3C2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0063D3C9);  // 0063D3C4 call 0x0011E570
    Push(c, 0x0u);  // 0063D3C9 push 0x00
    Push(c, 0xF95C2FCFu);  // 0063D3CB push 0xF95C2FCF
    Push(c, c.edi);  // 0063D3D0 push edi
    CallAt(c, R32(0x922A34u), 0x0063D3D7);  // 0063D3D1 call [0x00922A34]
    Push(c, c.ebp);  // 0063D3D7 push ebp
    CallAt(c, R32(0x9221ECu), 0x0063D3DE);  // 0063D3D8 call [0x009221EC]
    c.ecx = R32(0x921F04u);  // 0063D3DE mov ecx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063D3E4 add esp, 0x18
    if (c.ecx != 0) {  // 0063D3E9 jz 0x0063D3F0
        c.ecx = c.ecx + 0x4u;  // 0063D3EB add ecx, 0x04
        goto loc_0063D3F2;  // 0063D3EE jmp 0x0063D3F2
    }
    c.ecx = 0u;  // 0063D3F0 xor ecx, ecx
loc_0063D3F2:
    c.edx = R32(c.ecx);  // 0063D3F2 mov edx, [ecx]
    c.eax = 0xF95C2FCFu;  // 0063D3F4 mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 0063D3F9 push eax
    Push(c, c.ecx);  // 0063D3FA push ecx
    c.eax = c.esp;  // 0063D3FB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0063D3FD mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0063D401 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0063D408);  // 0063D403 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0063D408 add esp, 0x08
    CallAt(c, R32(0x922A3Cu), 0x0063D411);  // 0063D40B call [0x00922A3C]
    Push(c, 0x811D74u);  // 0063D411 push 0x811D74
    c.ecx = c.esp + 0x18u;  // 0063D416 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063D41F);  // 0063D41A call 0x0011EB50
    Push(c, 0x0u);  // 0063D41F push 0x00
    Push(c, 0x0u);  // 0063D421 push 0x00
    Push(c, 0x0u);  // 0063D423 push 0x00
    c.eax = c.esp + 0x20u;  // 0063D425 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0063D429 push 0xD786B4C
    Push(c, c.eax);  // 0063D42E push eax
    W32(c.esp + 0x40u, 0x18u);  // 0063D42F mov dword ptr [esp+0x40], 0x18
    CallAt(c, R32(0x9221C4u), 0x0063D43D);  // 0063D437 call [0x009221C4]
    Push(c, 0xCu);  // 0063D43D push 0x0C
    c.edi = c.eax;  // 0063D43F mov edi, eax
    CallAt(c, R32(0x922928u), 0x0063D447);  // 0063D441 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0063D447 add esp, 0x18
    if (c.eax != 0) {  // 0063D44C jz 0x0063D460
        W32(c.eax, 0x7F5BA0u);  // 0063D44E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0063D454 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.edi);  // 0063D45B mov [eax+0x08], edi
        goto loc_0063D462;  // 0063D45E jmp 0x0063D462
    }
    c.eax = 0u;  // 0063D460 xor eax, eax
loc_0063D462:
    Push(c, 0x0u);  // 0063D462 push 0x00
    Push(c, c.eax);  // 0063D464 push eax
    Push(c, c.edi);  // 0063D465 push edi
    Push(c, 0x0u);  // 0063D466 push 0x00
    Push(c, 0x0u);  // 0063D468 push 0x00
    Push(c, 0x0u);  // 0063D46A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063D472);  // 0063D46C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063D472 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0063D475 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 0063D479 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0063D482);  // 0063D47D call 0x0011D640
loc_0063D482:
    c.ecx = R32(c.esp + 0x24u);  // 0063D482 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0063D486 pop edi
    c.esi = Pop(c);  // 0063D487 pop esi
    c.ebp = Pop(c);  // 0063D488 pop ebp
    W32(c.fs_base, c.ecx);  // 0063D489 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063D490 pop ebx
    c.esp = c.esp + 0x20u;  // 0063D491 add esp, 0x20
    return Ret(c);  // 0063D494 ret
}

// BroLvl_piano_lupo__event5_falling_ruins_WaitLoop_63D750 (0063D750): a piece of Bro_piano_lupo__event5_falling_ruins (+0xA70); the texts ev6b_plane, ev6b_plane1, mini_stuka, ev6b_plane2, ev6b_plane3, ev6b_plane4, ev6b_plane5; calls Scr_Wait, ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread; the script interface's 0x922188, 0x922238, 0x92222C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo__event5_falling_ruins_WaitLoop_63D750(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0063D750 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0063D756 push 0xFFFFFFFF
    Push(c, 0x356E1Du);  // 0063D758 push 0x356E1D
    Push(c, c.eax);  // 0063D75D push eax
    c.eax = R32(0x921F04u);  // 0063D75E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0063D763 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0063D76A sub esp, 0x14
    ua = c.eax;
    Push(c, c.esi);  // 0063D76F push esi
    Push(c, c.edi);  // 0063D770 push edi
    if (ua != 0) {  // 0063D771 jz 0x0063D778
        c.eax = c.eax + 0x4u;  // 0063D773 add eax, 0x04
        goto loc_0063D77A;  // 0063D776 jmp 0x0063D77A
    }
    c.eax = 0u;  // 0063D778 xor eax, eax
loc_0063D77A:
    c.eax = R32(c.eax);  // 0063D77A mov eax, [eax]
    Push(c, 0x52ED8999u);  // 0063D77C push 0x52ED8999
    Push(c, c.eax);  // 0063D781 push eax
    CallAt(c, R32(0x922188u), 0x0063D788);  // 0063D782 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0063D788 add esp, 0x08
    c.esi = c.esi | 0xFFFFFFFFu;  // 0063D78B or esi, 0xFFFFFFFF
    c.edi = c.edi;  // 0063D78E mov edi, edi
loc_0063D790:
    Push(c, 0x40C00000u);  // 0063D790 push 0x40C00000
    Push(c, 0x40000000u);  // 0063D795 push 0x40000000
    CallAt(c, R32(0x922238u), 0x0063D7A0);  // 0063D79A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0063D7A0 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0063D7A4 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0063D7AC);  // 0063D7A7 call 0x0011E4F0
    Push(c, 0xAu);  // 0063D7AC push 0x0A
    CallAt(c, R32(0x92222Cu), 0x0063D7B4);  // 0063D7AE call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 0063D7B4 add esp, 0x08
    if (c.eax != c.esi) goto loc_0063D7CF;  // 0063D7B9 jnz 0x0063D7CF
    goto loc_0063D7C0;  // 0063D7BB jmp 0x0063D7C0
loc_0063D7C0:
    Push(c, 0xAu);  // 0063D7C0 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x0063D7C8);  // 0063D7C2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0063D7C8 add esp, 0x04
    if (c.eax == c.esi) goto loc_0063D7C0;  // 0063D7CD jz 0x0063D7C0
loc_0063D7CF:
    if (c.eax != 0) goto loc_0063D885;  // 0063D7D1 jnz 0x0063D885
    c.eax = R32(0x921F04u);  // 0063D7D7 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063D7DE jz 0x0063D7E5
        c.edi = c.eax + 0x4u;  // 0063D7E0 lea edi, [eax+0x04]
        goto loc_0063D7E7;  // 0063D7E3 jmp 0x0063D7E7
    }
    c.edi = 0u;  // 0063D7E5 xor edi, edi
loc_0063D7E7:
    Push(c, c.ecx);  // 0063D7E7 push ecx
    W32(c.esp + 0xCu, c.esp);  // 0063D7E8 mov [esp+0x0C], esp
    c.eax = c.esp;  // 0063D7EC mov eax, esp
    Push(c, c.ecx);  // 0063D7EE push ecx
    c.ecx = c.esp;  // 0063D7EF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0063D7F1 mov [esp+0x10], esp
    Push(c, 0x810814u);  // 0063D7F5 push 0x810814
    W32(c.eax, 0x5u);  // 0063D7FA mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063D805);  // 0063D800 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063D805 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063D80A mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063D810 push eax
    Push(c, c.ecx);  // 0063D811 push ecx
    Push(c, c.ecx);  // 0063D812 push ecx
    c.ecx = c.esp;  // 0063D813 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063D815 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 0063D819 push 0x922E90
    W32(c.esp + 0x3Cu, 0x0u);  // 0063D81E mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D5E0, 0x0063D82B);  // 0063D826 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063D82B mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063D831 mov eax, 0xBB8
    Push(c, c.eax);  // 0063D836 push eax
    Push(c, c.edx);  // 0063D837 push edx
    Push(c, c.ecx);  // 0063D838 push ecx
    c.ecx = c.esp;  // 0063D839 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D83B mov [esp+0x30], esp
    Push(c, 0x811E28u);  // 0063D83F push 0x811E28
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0063D844 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011EB50, 0x0063D84E);  // 0063D849 call 0x0011EB50
    Push(c, c.ecx);  // 0063D84E push ecx
    c.ecx = c.esp;  // 0063D84F mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0063D851 mov [esp+0x38], esp
    Push(c, 0x81196Cu);  // 0063D855 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0063D85A mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x0063D864);  // 0063D85F call 0x0011EB50
    Push(c, c.ecx);  // 0063D864 push ecx
    c.ecx = R32(c.edi);  // 0063D865 mov ecx, [edi]
    c.eax = c.esp;  // 0063D867 mov eax, esp
    c.edx = c.esp + 0x40u;  // 0063D869 lea edx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.esp);  // 0063D86D mov [esp+0x3C], esp
    Push(c, c.edx);  // 0063D871 push edx
    W32(c.eax, c.ecx);  // 0063D872 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063D874 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063D87D);  // 0063D878 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063D87D add esp, 0x2C
    goto loc_0063D790;  // 0063D880 jmp 0x0063D790
loc_0063D885:
    if (c.eax != 0x1u) goto loc_0063D93C;  // 0063D888 jnz 0x0063D93C
    c.eax = R32(0x921F04u);  // 0063D88E mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063D895 jz 0x0063D89C
        c.edi = c.eax + 0x4u;  // 0063D897 lea edi, [eax+0x04]
        goto loc_0063D89E;  // 0063D89A jmp 0x0063D89E
    }
    c.edi = 0u;  // 0063D89C xor edi, edi
loc_0063D89E:
    Push(c, c.ecx);  // 0063D89E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063D89F mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063D8A3 mov eax, esp
    Push(c, c.ecx);  // 0063D8A5 push ecx
    c.ecx = c.esp;  // 0063D8A6 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063D8A8 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063D8AC push 0x810814
    W32(c.eax, 0x5u);  // 0063D8B1 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063D8BC);  // 0063D8B7 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063D8BC mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063D8C1 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063D8C7 push eax
    Push(c, c.ecx);  // 0063D8C8 push ecx
    Push(c, c.ecx);  // 0063D8C9 push ecx
    c.ecx = c.esp;  // 0063D8CA mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063D8CC mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063D8D0 push 0x922E90
    W32(c.esp + 0x3Cu, 0x3u);  // 0063D8D5 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D5E0, 0x0063D8E2);  // 0063D8DD call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063D8E2 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063D8E8 mov eax, 0xBB8
    Push(c, c.eax);  // 0063D8ED push eax
    Push(c, c.edx);  // 0063D8EE push edx
    Push(c, c.ecx);  // 0063D8EF push ecx
    c.ecx = c.esp;  // 0063D8F0 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D8F2 mov [esp+0x30], esp
    Push(c, 0x811E1Cu);  // 0063D8F6 push 0x811E1C
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0063D8FB mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011EB50, 0x0063D905);  // 0063D900 call 0x0011EB50
    Push(c, c.ecx);  // 0063D905 push ecx
    c.ecx = c.esp;  // 0063D906 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D908 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063D90C push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 0063D911 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011EB50, 0x0063D91B);  // 0063D916 call 0x0011EB50
    Push(c, c.ecx);  // 0063D91B push ecx
    c.ecx = R32(c.edi);  // 0063D91C mov ecx, [edi]
    c.eax = c.esp;  // 0063D91E mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063D920 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063D924 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063D928 push edx
    W32(c.eax, c.ecx);  // 0063D929 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063D92B mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063D934);  // 0063D92F call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063D934 add esp, 0x2C
    goto loc_0063D790;  // 0063D937 jmp 0x0063D790
loc_0063D93C:
    if (c.eax != 0x2u) goto loc_0063D9F3;  // 0063D93F jnz 0x0063D9F3
    c.eax = R32(0x921F04u);  // 0063D945 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063D94C jz 0x0063D953
        c.edi = c.eax + 0x4u;  // 0063D94E lea edi, [eax+0x04]
        goto loc_0063D955;  // 0063D951 jmp 0x0063D955
    }
    c.edi = 0u;  // 0063D953 xor edi, edi
loc_0063D955:
    Push(c, c.ecx);  // 0063D955 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063D956 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063D95A mov eax, esp
    Push(c, c.ecx);  // 0063D95C push ecx
    c.ecx = c.esp;  // 0063D95D mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063D95F mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063D963 push 0x810814
    W32(c.eax, 0x5u);  // 0063D968 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063D973);  // 0063D96E call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063D973 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063D978 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063D97E push eax
    Push(c, c.ecx);  // 0063D97F push ecx
    Push(c, c.ecx);  // 0063D980 push ecx
    c.ecx = c.esp;  // 0063D981 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063D983 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063D987 push 0x922E90
    W32(c.esp + 0x3Cu, 0x6u);  // 0063D98C mov dword ptr [esp+0x3C], 0x06
    CallAt(c, 0x0011D5E0, 0x0063D999);  // 0063D994 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063D999 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063D99F mov eax, 0xBB8
    Push(c, c.eax);  // 0063D9A4 push eax
    Push(c, c.edx);  // 0063D9A5 push edx
    Push(c, c.ecx);  // 0063D9A6 push ecx
    c.ecx = c.esp;  // 0063D9A7 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D9A9 mov [esp+0x30], esp
    Push(c, 0x811E10u);  // 0063D9AD push 0x811E10
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 0063D9B2 mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011EB50, 0x0063D9BC);  // 0063D9B7 call 0x0011EB50
    Push(c, c.ecx);  // 0063D9BC push ecx
    c.ecx = c.esp;  // 0063D9BD mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D9BF mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063D9C3 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 0063D9C8 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011EB50, 0x0063D9D2);  // 0063D9CD call 0x0011EB50
    Push(c, c.ecx);  // 0063D9D2 push ecx
    c.ecx = R32(c.edi);  // 0063D9D3 mov ecx, [edi]
    c.eax = c.esp;  // 0063D9D5 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063D9D7 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063D9DB mov [esp+0x40], esp
    Push(c, c.edx);  // 0063D9DF push edx
    W32(c.eax, c.ecx);  // 0063D9E0 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063D9E2 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063D9EB);  // 0063D9E6 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063D9EB add esp, 0x2C
    goto loc_0063D790;  // 0063D9EE jmp 0x0063D790
loc_0063D9F3:
    if (c.eax != 0x3u) goto loc_0063DAAA;  // 0063D9F6 jnz 0x0063DAAA
    c.eax = R32(0x921F04u);  // 0063D9FC mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DA03 jz 0x0063DA0A
        c.edi = c.eax + 0x4u;  // 0063DA05 lea edi, [eax+0x04]
        goto loc_0063DA0C;  // 0063DA08 jmp 0x0063DA0C
    }
    c.edi = 0u;  // 0063DA0A xor edi, edi
loc_0063DA0C:
    Push(c, c.ecx);  // 0063DA0C push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DA0D mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DA11 mov eax, esp
    Push(c, c.ecx);  // 0063DA13 push ecx
    c.ecx = c.esp;  // 0063DA14 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DA16 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DA1A push 0x810814
    W32(c.eax, 0x5u);  // 0063DA1F mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DA2A);  // 0063DA25 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DA2A mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DA2F mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DA35 push eax
    Push(c, c.ecx);  // 0063DA36 push ecx
    Push(c, c.ecx);  // 0063DA37 push ecx
    c.ecx = c.esp;  // 0063DA38 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DA3A mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DA3E push 0x922E90
    W32(c.esp + 0x3Cu, 0x9u);  // 0063DA43 mov dword ptr [esp+0x3C], 0x09
    CallAt(c, 0x0011D5E0, 0x0063DA50);  // 0063DA4B call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DA50 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DA56 mov eax, 0xBB8
    Push(c, c.eax);  // 0063DA5B push eax
    Push(c, c.edx);  // 0063DA5C push edx
    Push(c, c.ecx);  // 0063DA5D push ecx
    c.ecx = c.esp;  // 0063DA5E mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DA60 mov [esp+0x30], esp
    Push(c, 0x811E04u);  // 0063DA64 push 0x811E04
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 0063DA69 mov byte ptr [esp+0x48], 0x0A
    CallAt(c, 0x0011EB50, 0x0063DA73);  // 0063DA6E call 0x0011EB50
    Push(c, c.ecx);  // 0063DA73 push ecx
    c.ecx = c.esp;  // 0063DA74 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DA76 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DA7A push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0xBu));  // 0063DA7F mov byte ptr [esp+0x4C], 0x0B
    CallAt(c, 0x0011EB50, 0x0063DA89);  // 0063DA84 call 0x0011EB50
    Push(c, c.ecx);  // 0063DA89 push ecx
    c.ecx = R32(c.edi);  // 0063DA8A mov ecx, [edi]
    c.eax = c.esp;  // 0063DA8C mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DA8E lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DA92 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DA96 push edx
    W32(c.eax, c.ecx);  // 0063DA97 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DA99 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DAA2);  // 0063DA9D call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063DAA2 add esp, 0x2C
    goto loc_0063D790;  // 0063DAA5 jmp 0x0063D790
loc_0063DAAA:
    if (c.eax != 0x4u) goto loc_0063DB61;  // 0063DAAD jnz 0x0063DB61
    c.eax = R32(0x921F04u);  // 0063DAB3 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DABA jz 0x0063DAC1
        c.edi = c.eax + 0x4u;  // 0063DABC lea edi, [eax+0x04]
        goto loc_0063DAC3;  // 0063DABF jmp 0x0063DAC3
    }
    c.edi = 0u;  // 0063DAC1 xor edi, edi
loc_0063DAC3:
    Push(c, c.ecx);  // 0063DAC3 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DAC4 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DAC8 mov eax, esp
    Push(c, c.ecx);  // 0063DACA push ecx
    c.ecx = c.esp;  // 0063DACB mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DACD mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DAD1 push 0x810814
    W32(c.eax, 0x5u);  // 0063DAD6 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DAE1);  // 0063DADC call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DAE1 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DAE6 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DAEC push eax
    Push(c, c.ecx);  // 0063DAED push ecx
    Push(c, c.ecx);  // 0063DAEE push ecx
    c.ecx = c.esp;  // 0063DAEF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DAF1 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DAF5 push 0x922E90
    W32(c.esp + 0x3Cu, 0xCu);  // 0063DAFA mov dword ptr [esp+0x3C], 0x0C
    CallAt(c, 0x0011D5E0, 0x0063DB07);  // 0063DB02 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DB07 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DB0D mov eax, 0xBB8
    Push(c, c.eax);  // 0063DB12 push eax
    Push(c, c.edx);  // 0063DB13 push edx
    Push(c, c.ecx);  // 0063DB14 push ecx
    c.ecx = c.esp;  // 0063DB15 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DB17 mov [esp+0x30], esp
    Push(c, 0x811DF8u);  // 0063DB1B push 0x811DF8
    W8(c.esp + 0x48u, uint8_t(0xDu));  // 0063DB20 mov byte ptr [esp+0x48], 0x0D
    CallAt(c, 0x0011EB50, 0x0063DB2A);  // 0063DB25 call 0x0011EB50
    Push(c, c.ecx);  // 0063DB2A push ecx
    c.ecx = c.esp;  // 0063DB2B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DB2D mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DB31 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 0063DB36 mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, 0x0011EB50, 0x0063DB40);  // 0063DB3B call 0x0011EB50
    Push(c, c.ecx);  // 0063DB40 push ecx
    c.ecx = R32(c.edi);  // 0063DB41 mov ecx, [edi]
    c.eax = c.esp;  // 0063DB43 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DB45 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DB49 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DB4D push edx
    W32(c.eax, c.ecx);  // 0063DB4E mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DB50 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DB59);  // 0063DB54 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063DB59 add esp, 0x2C
    goto loc_0063D790;  // 0063DB5C jmp 0x0063D790
loc_0063DB61:
    if (c.eax != 0x5u) goto loc_0063DCC1;  // 0063DB64 jnz 0x0063DCC1
    c.eax = R32(0x921F04u);  // 0063DB6A mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DB71 jz 0x0063DB78
        c.edi = c.eax + 0x4u;  // 0063DB73 lea edi, [eax+0x04]
        goto loc_0063DB7A;  // 0063DB76 jmp 0x0063DB7A
    }
    c.edi = 0u;  // 0063DB78 xor edi, edi
loc_0063DB7A:
    Push(c, c.ecx);  // 0063DB7A push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DB7B mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DB7F mov eax, esp
    Push(c, c.ecx);  // 0063DB81 push ecx
    c.ecx = c.esp;  // 0063DB82 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DB84 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DB88 push 0x810814
    W32(c.eax, 0x5u);  // 0063DB8D mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DB98);  // 0063DB93 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DB98 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DB9D mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DBA3 push eax
    Push(c, c.ecx);  // 0063DBA4 push ecx
    Push(c, c.ecx);  // 0063DBA5 push ecx
    c.ecx = c.esp;  // 0063DBA6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DBA8 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DBAC push 0x922E90
    W32(c.esp + 0x3Cu, 0xFu);  // 0063DBB1 mov dword ptr [esp+0x3C], 0x0F
    CallAt(c, 0x0011D5E0, 0x0063DBBE);  // 0063DBB9 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DBBE mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DBC4 mov eax, 0xBB8
    Push(c, c.eax);  // 0063DBC9 push eax
    Push(c, c.edx);  // 0063DBCA push edx
    Push(c, c.ecx);  // 0063DBCB push ecx
    c.ecx = c.esp;  // 0063DBCC mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DBCE mov [esp+0x30], esp
    Push(c, 0x811E28u);  // 0063DBD2 push 0x811E28
    W8(c.esp + 0x48u, uint8_t(0x10u));  // 0063DBD7 mov byte ptr [esp+0x48], 0x10
    CallAt(c, 0x0011EB50, 0x0063DBE1);  // 0063DBDC call 0x0011EB50
    Push(c, c.ecx);  // 0063DBE1 push ecx
    c.ecx = c.esp;  // 0063DBE2 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DBE4 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DBE8 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x11u));  // 0063DBED mov byte ptr [esp+0x4C], 0x11
    CallAt(c, 0x0011EB50, 0x0063DBF7);  // 0063DBF2 call 0x0011EB50
    Push(c, c.ecx);  // 0063DBF7 push ecx
    c.ecx = R32(c.edi);  // 0063DBF8 mov ecx, [edi]
    c.eax = c.esp;  // 0063DBFA mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DBFC lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DC00 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DC04 push edx
    W32(c.eax, c.ecx);  // 0063DC05 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DC07 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DC10);  // 0063DC0B call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063DC10 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063DC15 add esp, 0x2C
    if (c.eax != 0) {  // 0063DC1A jz 0x0063DC21
        c.edi = c.eax + 0x4u;  // 0063DC1C lea edi, [eax+0x04]
        goto loc_0063DC23;  // 0063DC1F jmp 0x0063DC23
    }
    c.edi = 0u;  // 0063DC21 xor edi, edi
loc_0063DC23:
    Push(c, c.ecx);  // 0063DC23 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DC24 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DC28 mov eax, esp
    Push(c, c.ecx);  // 0063DC2A push ecx
    c.ecx = c.esp;  // 0063DC2B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DC2D mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DC31 push 0x810814
    W32(c.eax, 0x5u);  // 0063DC36 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DC41);  // 0063DC3C call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DC41 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DC46 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DC4C push eax
    Push(c, c.ecx);  // 0063DC4D push ecx
    Push(c, c.ecx);  // 0063DC4E push ecx
    c.ecx = c.esp;  // 0063DC4F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DC51 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DC55 push 0x922E90
    W32(c.esp + 0x3Cu, 0x12u);  // 0063DC5A mov dword ptr [esp+0x3C], 0x12
    CallAt(c, 0x0011D5E0, 0x0063DC67);  // 0063DC62 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DC67 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DC6D mov eax, 0xBB8
    Push(c, c.eax);  // 0063DC72 push eax
    Push(c, c.edx);  // 0063DC73 push edx
    Push(c, c.ecx);  // 0063DC74 push ecx
    c.ecx = c.esp;  // 0063DC75 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DC77 mov [esp+0x30], esp
    Push(c, 0x811E1Cu);  // 0063DC7B push 0x811E1C
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 0063DC80 mov byte ptr [esp+0x48], 0x13
    CallAt(c, 0x0011EB50, 0x0063DC8A);  // 0063DC85 call 0x0011EB50
    Push(c, c.ecx);  // 0063DC8A push ecx
    c.ecx = c.esp;  // 0063DC8B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DC8D mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DC91 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x14u));  // 0063DC96 mov byte ptr [esp+0x4C], 0x14
    CallAt(c, 0x0011EB50, 0x0063DCA0);  // 0063DC9B call 0x0011EB50
    Push(c, c.ecx);  // 0063DCA0 push ecx
    c.ecx = R32(c.edi);  // 0063DCA1 mov ecx, [edi]
    c.eax = c.esp;  // 0063DCA3 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DCA5 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DCA9 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DCAD push edx
    W32(c.eax, c.ecx);  // 0063DCAE mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DCB0 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DCB9);  // 0063DCB4 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063DCB9 add esp, 0x2C
    goto loc_0063D790;  // 0063DCBC jmp 0x0063D790
loc_0063DCC1:
    if (c.eax != 0x6u) goto loc_0063DE21;  // 0063DCC4 jnz 0x0063DE21
    c.eax = R32(0x921F04u);  // 0063DCCA mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DCD1 jz 0x0063DCD8
        c.edi = c.eax + 0x4u;  // 0063DCD3 lea edi, [eax+0x04]
        goto loc_0063DCDA;  // 0063DCD6 jmp 0x0063DCDA
    }
    c.edi = 0u;  // 0063DCD8 xor edi, edi
loc_0063DCDA:
    Push(c, c.ecx);  // 0063DCDA push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DCDB mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DCDF mov eax, esp
    Push(c, c.ecx);  // 0063DCE1 push ecx
    c.ecx = c.esp;  // 0063DCE2 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DCE4 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DCE8 push 0x810814
    W32(c.eax, 0x5u);  // 0063DCED mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DCF8);  // 0063DCF3 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DCF8 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DCFD mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DD03 push eax
    Push(c, c.ecx);  // 0063DD04 push ecx
    Push(c, c.ecx);  // 0063DD05 push ecx
    c.ecx = c.esp;  // 0063DD06 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DD08 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DD0C push 0x922E90
    W32(c.esp + 0x3Cu, 0x15u);  // 0063DD11 mov dword ptr [esp+0x3C], 0x15
    CallAt(c, 0x0011D5E0, 0x0063DD1E);  // 0063DD19 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DD1E mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DD24 mov eax, 0xBB8
    Push(c, c.eax);  // 0063DD29 push eax
    Push(c, c.edx);  // 0063DD2A push edx
    Push(c, c.ecx);  // 0063DD2B push ecx
    c.ecx = c.esp;  // 0063DD2C mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DD2E mov [esp+0x30], esp
    Push(c, 0x811E10u);  // 0063DD32 push 0x811E10
    W8(c.esp + 0x48u, uint8_t(0x16u));  // 0063DD37 mov byte ptr [esp+0x48], 0x16
    CallAt(c, 0x0011EB50, 0x0063DD41);  // 0063DD3C call 0x0011EB50
    Push(c, c.ecx);  // 0063DD41 push ecx
    c.ecx = c.esp;  // 0063DD42 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DD44 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DD48 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x17u));  // 0063DD4D mov byte ptr [esp+0x4C], 0x17
    CallAt(c, 0x0011EB50, 0x0063DD57);  // 0063DD52 call 0x0011EB50
    Push(c, c.ecx);  // 0063DD57 push ecx
    c.ecx = R32(c.edi);  // 0063DD58 mov ecx, [edi]
    c.eax = c.esp;  // 0063DD5A mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DD5C lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DD60 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DD64 push edx
    W32(c.eax, c.ecx);  // 0063DD65 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DD67 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DD70);  // 0063DD6B call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063DD70 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063DD75 add esp, 0x2C
    if (c.eax != 0) {  // 0063DD7A jz 0x0063DD81
        c.edi = c.eax + 0x4u;  // 0063DD7C lea edi, [eax+0x04]
        goto loc_0063DD83;  // 0063DD7F jmp 0x0063DD83
    }
    c.edi = 0u;  // 0063DD81 xor edi, edi
loc_0063DD83:
    Push(c, c.ecx);  // 0063DD83 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DD84 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DD88 mov eax, esp
    Push(c, c.ecx);  // 0063DD8A push ecx
    c.ecx = c.esp;  // 0063DD8B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DD8D mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DD91 push 0x810814
    W32(c.eax, 0x5u);  // 0063DD96 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DDA1);  // 0063DD9C call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DDA1 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DDA6 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DDAC push eax
    Push(c, c.ecx);  // 0063DDAD push ecx
    Push(c, c.ecx);  // 0063DDAE push ecx
    c.ecx = c.esp;  // 0063DDAF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DDB1 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DDB5 push 0x922E90
    W32(c.esp + 0x3Cu, 0x18u);  // 0063DDBA mov dword ptr [esp+0x3C], 0x18
    CallAt(c, 0x0011D5E0, 0x0063DDC7);  // 0063DDC2 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DDC7 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DDCD mov eax, 0xBB8
    Push(c, c.eax);  // 0063DDD2 push eax
    Push(c, c.edx);  // 0063DDD3 push edx
    Push(c, c.ecx);  // 0063DDD4 push ecx
    c.ecx = c.esp;  // 0063DDD5 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DDD7 mov [esp+0x30], esp
    Push(c, 0x811E04u);  // 0063DDDB push 0x811E04
    W8(c.esp + 0x48u, uint8_t(0x19u));  // 0063DDE0 mov byte ptr [esp+0x48], 0x19
    CallAt(c, 0x0011EB50, 0x0063DDEA);  // 0063DDE5 call 0x0011EB50
    Push(c, c.ecx);  // 0063DDEA push ecx
    c.ecx = c.esp;  // 0063DDEB mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DDED mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DDF1 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x1Au));  // 0063DDF6 mov byte ptr [esp+0x4C], 0x1A
    CallAt(c, 0x0011EB50, 0x0063DE00);  // 0063DDFB call 0x0011EB50
    Push(c, c.ecx);  // 0063DE00 push ecx
    c.ecx = R32(c.edi);  // 0063DE01 mov ecx, [edi]
    c.eax = c.esp;  // 0063DE03 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DE05 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DE09 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DE0D push edx
    W32(c.eax, c.ecx);  // 0063DE0E mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DE10 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DE19);  // 0063DE14 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063DE19 add esp, 0x2C
    goto loc_0063D790;  // 0063DE1C jmp 0x0063D790
loc_0063DE21:
    if (c.eax != 0x7u) goto loc_0063DF81;  // 0063DE24 jnz 0x0063DF81
    c.eax = R32(0x921F04u);  // 0063DE2A mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DE31 jz 0x0063DE38
        c.edi = c.eax + 0x4u;  // 0063DE33 lea edi, [eax+0x04]
        goto loc_0063DE3A;  // 0063DE36 jmp 0x0063DE3A
    }
    c.edi = 0u;  // 0063DE38 xor edi, edi
loc_0063DE3A:
    Push(c, c.ecx);  // 0063DE3A push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DE3B mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DE3F mov eax, esp
    Push(c, c.ecx);  // 0063DE41 push ecx
    c.ecx = c.esp;  // 0063DE42 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DE44 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DE48 push 0x810814
    W32(c.eax, 0x5u);  // 0063DE4D mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DE58);  // 0063DE53 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DE58 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DE5D mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DE63 push eax
    Push(c, c.ecx);  // 0063DE64 push ecx
    Push(c, c.ecx);  // 0063DE65 push ecx
    c.ecx = c.esp;  // 0063DE66 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DE68 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DE6C push 0x922E90
    W32(c.esp + 0x3Cu, 0x1Bu);  // 0063DE71 mov dword ptr [esp+0x3C], 0x1B
    CallAt(c, 0x0011D5E0, 0x0063DE7E);  // 0063DE79 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DE7E mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DE84 mov eax, 0xBB8
    Push(c, c.eax);  // 0063DE89 push eax
    Push(c, c.edx);  // 0063DE8A push edx
    Push(c, c.ecx);  // 0063DE8B push ecx
    c.ecx = c.esp;  // 0063DE8C mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DE8E mov [esp+0x30], esp
    Push(c, 0x811E1Cu);  // 0063DE92 push 0x811E1C
    W8(c.esp + 0x48u, uint8_t(0x1Cu));  // 0063DE97 mov byte ptr [esp+0x48], 0x1C
    CallAt(c, 0x0011EB50, 0x0063DEA1);  // 0063DE9C call 0x0011EB50
    Push(c, c.ecx);  // 0063DEA1 push ecx
    c.ecx = c.esp;  // 0063DEA2 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DEA4 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DEA8 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x1Du));  // 0063DEAD mov byte ptr [esp+0x4C], 0x1D
    CallAt(c, 0x0011EB50, 0x0063DEB7);  // 0063DEB2 call 0x0011EB50
    Push(c, c.ecx);  // 0063DEB7 push ecx
    c.ecx = R32(c.edi);  // 0063DEB8 mov ecx, [edi]
    c.eax = c.esp;  // 0063DEBA mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DEBC lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DEC0 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DEC4 push edx
    W32(c.eax, c.ecx);  // 0063DEC5 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DEC7 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DED0);  // 0063DECB call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063DED0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063DED5 add esp, 0x2C
    if (c.eax != 0) {  // 0063DEDA jz 0x0063DEE1
        c.edi = c.eax + 0x4u;  // 0063DEDC lea edi, [eax+0x04]
        goto loc_0063DEE3;  // 0063DEDF jmp 0x0063DEE3
    }
    c.edi = 0u;  // 0063DEE1 xor edi, edi
loc_0063DEE3:
    Push(c, c.ecx);  // 0063DEE3 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DEE4 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DEE8 mov eax, esp
    Push(c, c.ecx);  // 0063DEEA push ecx
    c.ecx = c.esp;  // 0063DEEB mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DEED mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DEF1 push 0x810814
    W32(c.eax, 0x5u);  // 0063DEF6 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DF01);  // 0063DEFC call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DF01 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DF06 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DF0C push eax
    Push(c, c.ecx);  // 0063DF0D push ecx
    Push(c, c.ecx);  // 0063DF0E push ecx
    c.ecx = c.esp;  // 0063DF0F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DF11 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DF15 push 0x922E90
    W32(c.esp + 0x3Cu, 0x1Eu);  // 0063DF1A mov dword ptr [esp+0x3C], 0x1E
    CallAt(c, 0x0011D5E0, 0x0063DF27);  // 0063DF22 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DF27 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DF2D mov eax, 0xBB8
    Push(c, c.eax);  // 0063DF32 push eax
    Push(c, c.edx);  // 0063DF33 push edx
    Push(c, c.ecx);  // 0063DF34 push ecx
    c.ecx = c.esp;  // 0063DF35 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DF37 mov [esp+0x30], esp
    Push(c, 0x811E10u);  // 0063DF3B push 0x811E10
    W8(c.esp + 0x48u, uint8_t(0x1Fu));  // 0063DF40 mov byte ptr [esp+0x48], 0x1F
    CallAt(c, 0x0011EB50, 0x0063DF4A);  // 0063DF45 call 0x0011EB50
    Push(c, c.ecx);  // 0063DF4A push ecx
    c.ecx = c.esp;  // 0063DF4B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DF4D mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DF51 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x20u));  // 0063DF56 mov byte ptr [esp+0x4C], 0x20
    CallAt(c, 0x0011EB50, 0x0063DF60);  // 0063DF5B call 0x0011EB50
    Push(c, c.ecx);  // 0063DF60 push ecx
    c.ecx = R32(c.edi);  // 0063DF61 mov ecx, [edi]
    c.eax = c.esp;  // 0063DF63 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DF65 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DF69 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DF6D push edx
    W32(c.eax, c.ecx);  // 0063DF6E mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DF70 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DF79);  // 0063DF74 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063DF79 add esp, 0x2C
    goto loc_0063D790;  // 0063DF7C jmp 0x0063D790
loc_0063DF81:
    if (c.eax != 0x8u) goto loc_0063E0E1;  // 0063DF84 jnz 0x0063E0E1
    c.eax = R32(0x921F04u);  // 0063DF8A mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DF91 jz 0x0063DF98
        c.edi = c.eax + 0x4u;  // 0063DF93 lea edi, [eax+0x04]
        goto loc_0063DF9A;  // 0063DF96 jmp 0x0063DF9A
    }
    c.edi = 0u;  // 0063DF98 xor edi, edi
loc_0063DF9A:
    Push(c, c.ecx);  // 0063DF9A push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DF9B mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DF9F mov eax, esp
    Push(c, c.ecx);  // 0063DFA1 push ecx
    c.ecx = c.esp;  // 0063DFA2 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DFA4 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DFA8 push 0x810814
    W32(c.eax, 0x5u);  // 0063DFAD mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DFB8);  // 0063DFB3 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DFB8 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DFBD mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DFC3 push eax
    Push(c, c.ecx);  // 0063DFC4 push ecx
    Push(c, c.ecx);  // 0063DFC5 push ecx
    c.ecx = c.esp;  // 0063DFC6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DFC8 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DFCC push 0x922E90
    W32(c.esp + 0x3Cu, 0x21u);  // 0063DFD1 mov dword ptr [esp+0x3C], 0x21
    CallAt(c, 0x0011D5E0, 0x0063DFDE);  // 0063DFD9 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DFDE mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DFE4 mov eax, 0xBB8
    Push(c, c.eax);  // 0063DFE9 push eax
    Push(c, c.edx);  // 0063DFEA push edx
    Push(c, c.ecx);  // 0063DFEB push ecx
    c.ecx = c.esp;  // 0063DFEC mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DFEE mov [esp+0x30], esp
    Push(c, 0x811E28u);  // 0063DFF2 push 0x811E28
    W8(c.esp + 0x48u, uint8_t(0x22u));  // 0063DFF7 mov byte ptr [esp+0x48], 0x22
    CallAt(c, 0x0011EB50, 0x0063E001);  // 0063DFFC call 0x0011EB50
    Push(c, c.ecx);  // 0063E001 push ecx
    c.ecx = c.esp;  // 0063E002 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E004 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063E008 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x23u));  // 0063E00D mov byte ptr [esp+0x4C], 0x23
    CallAt(c, 0x0011EB50, 0x0063E017);  // 0063E012 call 0x0011EB50
    Push(c, c.ecx);  // 0063E017 push ecx
    c.ecx = R32(c.edi);  // 0063E018 mov ecx, [edi]
    c.eax = c.esp;  // 0063E01A mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063E01C lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063E020 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063E024 push edx
    W32(c.eax, c.ecx);  // 0063E025 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063E027 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063E030);  // 0063E02B call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063E030 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063E035 add esp, 0x2C
    if (c.eax != 0) {  // 0063E03A jz 0x0063E041
        c.edi = c.eax + 0x4u;  // 0063E03C lea edi, [eax+0x04]
        goto loc_0063E043;  // 0063E03F jmp 0x0063E043
    }
    c.edi = 0u;  // 0063E041 xor edi, edi
loc_0063E043:
    Push(c, c.ecx);  // 0063E043 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063E044 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063E048 mov eax, esp
    Push(c, c.ecx);  // 0063E04A push ecx
    c.ecx = c.esp;  // 0063E04B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063E04D mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063E051 push 0x810814
    W32(c.eax, 0x5u);  // 0063E056 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063E061);  // 0063E05C call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063E061 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063E066 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063E06C push eax
    Push(c, c.ecx);  // 0063E06D push ecx
    Push(c, c.ecx);  // 0063E06E push ecx
    c.ecx = c.esp;  // 0063E06F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063E071 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063E075 push 0x922E90
    W32(c.esp + 0x3Cu, 0x24u);  // 0063E07A mov dword ptr [esp+0x3C], 0x24
    CallAt(c, 0x0011D5E0, 0x0063E087);  // 0063E082 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063E087 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063E08D mov eax, 0xBB8
    Push(c, c.eax);  // 0063E092 push eax
    Push(c, c.edx);  // 0063E093 push edx
    Push(c, c.ecx);  // 0063E094 push ecx
    c.ecx = c.esp;  // 0063E095 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E097 mov [esp+0x30], esp
    Push(c, 0x811E04u);  // 0063E09B push 0x811E04
    W8(c.esp + 0x48u, uint8_t(0x25u));  // 0063E0A0 mov byte ptr [esp+0x48], 0x25
    CallAt(c, 0x0011EB50, 0x0063E0AA);  // 0063E0A5 call 0x0011EB50
    Push(c, c.ecx);  // 0063E0AA push ecx
    c.ecx = c.esp;  // 0063E0AB mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E0AD mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063E0B1 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x26u));  // 0063E0B6 mov byte ptr [esp+0x4C], 0x26
    CallAt(c, 0x0011EB50, 0x0063E0C0);  // 0063E0BB call 0x0011EB50
    Push(c, c.ecx);  // 0063E0C0 push ecx
    c.ecx = R32(c.edi);  // 0063E0C1 mov ecx, [edi]
    c.eax = c.esp;  // 0063E0C3 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063E0C5 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063E0C9 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063E0CD push edx
    W32(c.eax, c.ecx);  // 0063E0CE mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063E0D0 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063E0D9);  // 0063E0D4 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063E0D9 add esp, 0x2C
    goto loc_0063D790;  // 0063E0DC jmp 0x0063D790
loc_0063E0E1:
    if (c.eax != 0x9u) goto loc_0063D790;  // 0063E0E4 jnz 0x0063D790
    c.eax = R32(0x921F04u);  // 0063E0EA mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063E0F1 jz 0x0063E0F8
        c.edi = c.eax + 0x4u;  // 0063E0F3 lea edi, [eax+0x04]
        goto loc_0063E0FA;  // 0063E0F6 jmp 0x0063E0FA
    }
    c.edi = 0u;  // 0063E0F8 xor edi, edi
loc_0063E0FA:
    Push(c, c.ecx);  // 0063E0FA push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063E0FB mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063E0FF mov eax, esp
    Push(c, c.ecx);  // 0063E101 push ecx
    c.ecx = c.esp;  // 0063E102 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063E104 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063E108 push 0x810814
    W32(c.eax, 0x5u);  // 0063E10D mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063E118);  // 0063E113 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063E118 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063E11D mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063E123 push eax
    Push(c, c.ecx);  // 0063E124 push ecx
    Push(c, c.ecx);  // 0063E125 push ecx
    c.ecx = c.esp;  // 0063E126 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063E128 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063E12C push 0x922E90
    W32(c.esp + 0x3Cu, 0x27u);  // 0063E131 mov dword ptr [esp+0x3C], 0x27
    CallAt(c, 0x0011D5E0, 0x0063E13E);  // 0063E139 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063E13E mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063E144 mov eax, 0xBB8
    Push(c, c.eax);  // 0063E149 push eax
    Push(c, c.edx);  // 0063E14A push edx
    Push(c, c.ecx);  // 0063E14B push ecx
    c.ecx = c.esp;  // 0063E14C mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E14E mov [esp+0x30], esp
    Push(c, 0x811E1Cu);  // 0063E152 push 0x811E1C
    W8(c.esp + 0x48u, uint8_t(0x28u));  // 0063E157 mov byte ptr [esp+0x48], 0x28
    CallAt(c, 0x0011EB50, 0x0063E161);  // 0063E15C call 0x0011EB50
    Push(c, c.ecx);  // 0063E161 push ecx
    c.ecx = c.esp;  // 0063E162 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E164 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063E168 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x29u));  // 0063E16D mov byte ptr [esp+0x4C], 0x29
    CallAt(c, 0x0011EB50, 0x0063E177);  // 0063E172 call 0x0011EB50
    Push(c, c.ecx);  // 0063E177 push ecx
    c.ecx = R32(c.edi);  // 0063E178 mov ecx, [edi]
    c.eax = c.esp;  // 0063E17A mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063E17C lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063E180 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063E184 push edx
    W32(c.eax, c.ecx);  // 0063E185 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063E187 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063E190);  // 0063E18B call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063E190 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063E195 add esp, 0x2C
    if (c.eax != 0) {  // 0063E19A jz 0x0063E1A1
        c.edi = c.eax + 0x4u;  // 0063E19C lea edi, [eax+0x04]
        goto loc_0063E1A3;  // 0063E19F jmp 0x0063E1A3
    }
    c.edi = 0u;  // 0063E1A1 xor edi, edi
loc_0063E1A3:
    Push(c, c.ecx);  // 0063E1A3 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063E1A4 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063E1A8 mov eax, esp
    Push(c, c.ecx);  // 0063E1AA push ecx
    c.ecx = c.esp;  // 0063E1AB mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063E1AD mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063E1B1 push 0x810814
    W32(c.eax, 0x5u);  // 0063E1B6 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063E1C1);  // 0063E1BC call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063E1C1 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063E1C6 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063E1CC push eax
    Push(c, c.ecx);  // 0063E1CD push ecx
    Push(c, c.ecx);  // 0063E1CE push ecx
    c.ecx = c.esp;  // 0063E1CF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063E1D1 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063E1D5 push 0x922E90
    W32(c.esp + 0x3Cu, 0x2Au);  // 0063E1DA mov dword ptr [esp+0x3C], 0x2A
    CallAt(c, 0x0011D5E0, 0x0063E1E7);  // 0063E1E2 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063E1E7 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063E1ED mov eax, 0xBB8
    Push(c, c.eax);  // 0063E1F2 push eax
    Push(c, c.edx);  // 0063E1F3 push edx
    Push(c, c.ecx);  // 0063E1F4 push ecx
    c.ecx = c.esp;  // 0063E1F5 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E1F7 mov [esp+0x30], esp
    Push(c, 0x811DF8u);  // 0063E1FB push 0x811DF8
    W8(c.esp + 0x48u, uint8_t(0x2Bu));  // 0063E200 mov byte ptr [esp+0x48], 0x2B
    CallAt(c, 0x0011EB50, 0x0063E20A);  // 0063E205 call 0x0011EB50
    Push(c, c.ecx);  // 0063E20A push ecx
    c.ecx = c.esp;  // 0063E20B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E20D mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063E211 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x2Cu));  // 0063E216 mov byte ptr [esp+0x4C], 0x2C
    CallAt(c, 0x0011EB50, 0x0063E220);  // 0063E21B call 0x0011EB50
    Push(c, c.ecx);  // 0063E220 push ecx
    c.ecx = R32(c.edi);  // 0063E221 mov ecx, [edi]
    c.eax = c.esp;  // 0063E223 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063E225 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063E229 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063E22D push edx
    W32(c.eax, c.ecx);  // 0063E22E mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063E230 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063E239);  // 0063E234 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063E239 add esp, 0x2C
    goto loc_0063D790;  // 0063E23C jmp 0x0063D790
}

// BroLvl_piano_lupo__event5_falling_ruins_WaitLoop_63D7BD (0063D7BD): a piece of Bro_piano_lupo__event5_falling_ruins (+0xADD); the texts ev6b_plane, ev6b_plane1, mini_stuka, ev6b_plane2, ev6b_plane3, ev6b_plane4, ev6b_plane5; calls Scr_Wait, ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread; the script interface's 0x922238, 0x92222C; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo__event5_falling_ruins_WaitLoop_63D7BD(X86Context& c) {
    goto loc_0063D7BD;
loc_0063D790:
    Push(c, 0x40C00000u);  // 0063D790 push 0x40C00000
    Push(c, 0x40000000u);  // 0063D795 push 0x40000000
    CallAt(c, R32(0x922238u), 0x0063D7A0);  // 0063D79A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0063D7A0 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0063D7A4 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0063D7AC);  // 0063D7A7 call 0x0011E4F0
    Push(c, 0xAu);  // 0063D7AC push 0x0A
    CallAt(c, R32(0x92222Cu), 0x0063D7B4);  // 0063D7AE call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 0063D7B4 add esp, 0x08
    if (c.eax != c.esi) goto loc_0063D7CF;  // 0063D7B9 jnz 0x0063D7CF
    goto loc_0063D7C0;  // 0063D7BB jmp 0x0063D7C0
loc_0063D7BD:
    c.ecx = c.ecx;  // 0063D7BD lea ecx, [ecx]
loc_0063D7C0:
    Push(c, 0xAu);  // 0063D7C0 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x0063D7C8);  // 0063D7C2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0063D7C8 add esp, 0x04
    if (c.eax == c.esi) goto loc_0063D7C0;  // 0063D7CD jz 0x0063D7C0
loc_0063D7CF:
    if (c.eax != 0) goto loc_0063D885;  // 0063D7D1 jnz 0x0063D885
    c.eax = R32(0x921F04u);  // 0063D7D7 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063D7DE jz 0x0063D7E5
        c.edi = c.eax + 0x4u;  // 0063D7E0 lea edi, [eax+0x04]
        goto loc_0063D7E7;  // 0063D7E3 jmp 0x0063D7E7
    }
    c.edi = 0u;  // 0063D7E5 xor edi, edi
loc_0063D7E7:
    Push(c, c.ecx);  // 0063D7E7 push ecx
    W32(c.esp + 0xCu, c.esp);  // 0063D7E8 mov [esp+0x0C], esp
    c.eax = c.esp;  // 0063D7EC mov eax, esp
    Push(c, c.ecx);  // 0063D7EE push ecx
    c.ecx = c.esp;  // 0063D7EF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0063D7F1 mov [esp+0x10], esp
    Push(c, 0x810814u);  // 0063D7F5 push 0x810814
    W32(c.eax, 0x5u);  // 0063D7FA mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063D805);  // 0063D800 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063D805 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063D80A mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063D810 push eax
    Push(c, c.ecx);  // 0063D811 push ecx
    Push(c, c.ecx);  // 0063D812 push ecx
    c.ecx = c.esp;  // 0063D813 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063D815 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 0063D819 push 0x922E90
    W32(c.esp + 0x3Cu, 0x0u);  // 0063D81E mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D5E0, 0x0063D82B);  // 0063D826 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063D82B mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063D831 mov eax, 0xBB8
    Push(c, c.eax);  // 0063D836 push eax
    Push(c, c.edx);  // 0063D837 push edx
    Push(c, c.ecx);  // 0063D838 push ecx
    c.ecx = c.esp;  // 0063D839 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D83B mov [esp+0x30], esp
    Push(c, 0x811E28u);  // 0063D83F push 0x811E28
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0063D844 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011EB50, 0x0063D84E);  // 0063D849 call 0x0011EB50
    Push(c, c.ecx);  // 0063D84E push ecx
    c.ecx = c.esp;  // 0063D84F mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0063D851 mov [esp+0x38], esp
    Push(c, 0x81196Cu);  // 0063D855 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0063D85A mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x0063D864);  // 0063D85F call 0x0011EB50
    Push(c, c.ecx);  // 0063D864 push ecx
    c.ecx = R32(c.edi);  // 0063D865 mov ecx, [edi]
    c.eax = c.esp;  // 0063D867 mov eax, esp
    c.edx = c.esp + 0x40u;  // 0063D869 lea edx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.esp);  // 0063D86D mov [esp+0x3C], esp
    Push(c, c.edx);  // 0063D871 push edx
    W32(c.eax, c.ecx);  // 0063D872 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063D874 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063D87D);  // 0063D878 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063D87D add esp, 0x2C
    goto loc_0063D790;  // 0063D880 jmp 0x0063D790
loc_0063D885:
    if (c.eax != 0x1u) goto loc_0063D93C;  // 0063D888 jnz 0x0063D93C
    c.eax = R32(0x921F04u);  // 0063D88E mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063D895 jz 0x0063D89C
        c.edi = c.eax + 0x4u;  // 0063D897 lea edi, [eax+0x04]
        goto loc_0063D89E;  // 0063D89A jmp 0x0063D89E
    }
    c.edi = 0u;  // 0063D89C xor edi, edi
loc_0063D89E:
    Push(c, c.ecx);  // 0063D89E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063D89F mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063D8A3 mov eax, esp
    Push(c, c.ecx);  // 0063D8A5 push ecx
    c.ecx = c.esp;  // 0063D8A6 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063D8A8 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063D8AC push 0x810814
    W32(c.eax, 0x5u);  // 0063D8B1 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063D8BC);  // 0063D8B7 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063D8BC mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063D8C1 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063D8C7 push eax
    Push(c, c.ecx);  // 0063D8C8 push ecx
    Push(c, c.ecx);  // 0063D8C9 push ecx
    c.ecx = c.esp;  // 0063D8CA mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063D8CC mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063D8D0 push 0x922E90
    W32(c.esp + 0x3Cu, 0x3u);  // 0063D8D5 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D5E0, 0x0063D8E2);  // 0063D8DD call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063D8E2 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063D8E8 mov eax, 0xBB8
    Push(c, c.eax);  // 0063D8ED push eax
    Push(c, c.edx);  // 0063D8EE push edx
    Push(c, c.ecx);  // 0063D8EF push ecx
    c.ecx = c.esp;  // 0063D8F0 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D8F2 mov [esp+0x30], esp
    Push(c, 0x811E1Cu);  // 0063D8F6 push 0x811E1C
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0063D8FB mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011EB50, 0x0063D905);  // 0063D900 call 0x0011EB50
    Push(c, c.ecx);  // 0063D905 push ecx
    c.ecx = c.esp;  // 0063D906 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D908 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063D90C push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 0063D911 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011EB50, 0x0063D91B);  // 0063D916 call 0x0011EB50
    Push(c, c.ecx);  // 0063D91B push ecx
    c.ecx = R32(c.edi);  // 0063D91C mov ecx, [edi]
    c.eax = c.esp;  // 0063D91E mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063D920 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063D924 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063D928 push edx
    W32(c.eax, c.ecx);  // 0063D929 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063D92B mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063D934);  // 0063D92F call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063D934 add esp, 0x2C
    goto loc_0063D790;  // 0063D937 jmp 0x0063D790
loc_0063D93C:
    if (c.eax != 0x2u) goto loc_0063D9F3;  // 0063D93F jnz 0x0063D9F3
    c.eax = R32(0x921F04u);  // 0063D945 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063D94C jz 0x0063D953
        c.edi = c.eax + 0x4u;  // 0063D94E lea edi, [eax+0x04]
        goto loc_0063D955;  // 0063D951 jmp 0x0063D955
    }
    c.edi = 0u;  // 0063D953 xor edi, edi
loc_0063D955:
    Push(c, c.ecx);  // 0063D955 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063D956 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063D95A mov eax, esp
    Push(c, c.ecx);  // 0063D95C push ecx
    c.ecx = c.esp;  // 0063D95D mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063D95F mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063D963 push 0x810814
    W32(c.eax, 0x5u);  // 0063D968 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063D973);  // 0063D96E call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063D973 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063D978 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063D97E push eax
    Push(c, c.ecx);  // 0063D97F push ecx
    Push(c, c.ecx);  // 0063D980 push ecx
    c.ecx = c.esp;  // 0063D981 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063D983 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063D987 push 0x922E90
    W32(c.esp + 0x3Cu, 0x6u);  // 0063D98C mov dword ptr [esp+0x3C], 0x06
    CallAt(c, 0x0011D5E0, 0x0063D999);  // 0063D994 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063D999 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063D99F mov eax, 0xBB8
    Push(c, c.eax);  // 0063D9A4 push eax
    Push(c, c.edx);  // 0063D9A5 push edx
    Push(c, c.ecx);  // 0063D9A6 push ecx
    c.ecx = c.esp;  // 0063D9A7 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D9A9 mov [esp+0x30], esp
    Push(c, 0x811E10u);  // 0063D9AD push 0x811E10
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 0063D9B2 mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011EB50, 0x0063D9BC);  // 0063D9B7 call 0x0011EB50
    Push(c, c.ecx);  // 0063D9BC push ecx
    c.ecx = c.esp;  // 0063D9BD mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D9BF mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063D9C3 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 0063D9C8 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011EB50, 0x0063D9D2);  // 0063D9CD call 0x0011EB50
    Push(c, c.ecx);  // 0063D9D2 push ecx
    c.ecx = R32(c.edi);  // 0063D9D3 mov ecx, [edi]
    c.eax = c.esp;  // 0063D9D5 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063D9D7 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063D9DB mov [esp+0x40], esp
    Push(c, c.edx);  // 0063D9DF push edx
    W32(c.eax, c.ecx);  // 0063D9E0 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063D9E2 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063D9EB);  // 0063D9E6 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063D9EB add esp, 0x2C
    goto loc_0063D790;  // 0063D9EE jmp 0x0063D790
loc_0063D9F3:
    if (c.eax != 0x3u) goto loc_0063DAAA;  // 0063D9F6 jnz 0x0063DAAA
    c.eax = R32(0x921F04u);  // 0063D9FC mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DA03 jz 0x0063DA0A
        c.edi = c.eax + 0x4u;  // 0063DA05 lea edi, [eax+0x04]
        goto loc_0063DA0C;  // 0063DA08 jmp 0x0063DA0C
    }
    c.edi = 0u;  // 0063DA0A xor edi, edi
loc_0063DA0C:
    Push(c, c.ecx);  // 0063DA0C push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DA0D mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DA11 mov eax, esp
    Push(c, c.ecx);  // 0063DA13 push ecx
    c.ecx = c.esp;  // 0063DA14 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DA16 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DA1A push 0x810814
    W32(c.eax, 0x5u);  // 0063DA1F mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DA2A);  // 0063DA25 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DA2A mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DA2F mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DA35 push eax
    Push(c, c.ecx);  // 0063DA36 push ecx
    Push(c, c.ecx);  // 0063DA37 push ecx
    c.ecx = c.esp;  // 0063DA38 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DA3A mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DA3E push 0x922E90
    W32(c.esp + 0x3Cu, 0x9u);  // 0063DA43 mov dword ptr [esp+0x3C], 0x09
    CallAt(c, 0x0011D5E0, 0x0063DA50);  // 0063DA4B call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DA50 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DA56 mov eax, 0xBB8
    Push(c, c.eax);  // 0063DA5B push eax
    Push(c, c.edx);  // 0063DA5C push edx
    Push(c, c.ecx);  // 0063DA5D push ecx
    c.ecx = c.esp;  // 0063DA5E mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DA60 mov [esp+0x30], esp
    Push(c, 0x811E04u);  // 0063DA64 push 0x811E04
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 0063DA69 mov byte ptr [esp+0x48], 0x0A
    CallAt(c, 0x0011EB50, 0x0063DA73);  // 0063DA6E call 0x0011EB50
    Push(c, c.ecx);  // 0063DA73 push ecx
    c.ecx = c.esp;  // 0063DA74 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DA76 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DA7A push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0xBu));  // 0063DA7F mov byte ptr [esp+0x4C], 0x0B
    CallAt(c, 0x0011EB50, 0x0063DA89);  // 0063DA84 call 0x0011EB50
    Push(c, c.ecx);  // 0063DA89 push ecx
    c.ecx = R32(c.edi);  // 0063DA8A mov ecx, [edi]
    c.eax = c.esp;  // 0063DA8C mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DA8E lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DA92 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DA96 push edx
    W32(c.eax, c.ecx);  // 0063DA97 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DA99 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DAA2);  // 0063DA9D call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063DAA2 add esp, 0x2C
    goto loc_0063D790;  // 0063DAA5 jmp 0x0063D790
loc_0063DAAA:
    if (c.eax != 0x4u) goto loc_0063DB61;  // 0063DAAD jnz 0x0063DB61
    c.eax = R32(0x921F04u);  // 0063DAB3 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DABA jz 0x0063DAC1
        c.edi = c.eax + 0x4u;  // 0063DABC lea edi, [eax+0x04]
        goto loc_0063DAC3;  // 0063DABF jmp 0x0063DAC3
    }
    c.edi = 0u;  // 0063DAC1 xor edi, edi
loc_0063DAC3:
    Push(c, c.ecx);  // 0063DAC3 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DAC4 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DAC8 mov eax, esp
    Push(c, c.ecx);  // 0063DACA push ecx
    c.ecx = c.esp;  // 0063DACB mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DACD mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DAD1 push 0x810814
    W32(c.eax, 0x5u);  // 0063DAD6 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DAE1);  // 0063DADC call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DAE1 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DAE6 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DAEC push eax
    Push(c, c.ecx);  // 0063DAED push ecx
    Push(c, c.ecx);  // 0063DAEE push ecx
    c.ecx = c.esp;  // 0063DAEF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DAF1 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DAF5 push 0x922E90
    W32(c.esp + 0x3Cu, 0xCu);  // 0063DAFA mov dword ptr [esp+0x3C], 0x0C
    CallAt(c, 0x0011D5E0, 0x0063DB07);  // 0063DB02 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DB07 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DB0D mov eax, 0xBB8
    Push(c, c.eax);  // 0063DB12 push eax
    Push(c, c.edx);  // 0063DB13 push edx
    Push(c, c.ecx);  // 0063DB14 push ecx
    c.ecx = c.esp;  // 0063DB15 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DB17 mov [esp+0x30], esp
    Push(c, 0x811DF8u);  // 0063DB1B push 0x811DF8
    W8(c.esp + 0x48u, uint8_t(0xDu));  // 0063DB20 mov byte ptr [esp+0x48], 0x0D
    CallAt(c, 0x0011EB50, 0x0063DB2A);  // 0063DB25 call 0x0011EB50
    Push(c, c.ecx);  // 0063DB2A push ecx
    c.ecx = c.esp;  // 0063DB2B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DB2D mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DB31 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 0063DB36 mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, 0x0011EB50, 0x0063DB40);  // 0063DB3B call 0x0011EB50
    Push(c, c.ecx);  // 0063DB40 push ecx
    c.ecx = R32(c.edi);  // 0063DB41 mov ecx, [edi]
    c.eax = c.esp;  // 0063DB43 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DB45 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DB49 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DB4D push edx
    W32(c.eax, c.ecx);  // 0063DB4E mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DB50 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DB59);  // 0063DB54 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063DB59 add esp, 0x2C
    goto loc_0063D790;  // 0063DB5C jmp 0x0063D790
loc_0063DB61:
    if (c.eax != 0x5u) goto loc_0063DCC1;  // 0063DB64 jnz 0x0063DCC1
    c.eax = R32(0x921F04u);  // 0063DB6A mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DB71 jz 0x0063DB78
        c.edi = c.eax + 0x4u;  // 0063DB73 lea edi, [eax+0x04]
        goto loc_0063DB7A;  // 0063DB76 jmp 0x0063DB7A
    }
    c.edi = 0u;  // 0063DB78 xor edi, edi
loc_0063DB7A:
    Push(c, c.ecx);  // 0063DB7A push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DB7B mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DB7F mov eax, esp
    Push(c, c.ecx);  // 0063DB81 push ecx
    c.ecx = c.esp;  // 0063DB82 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DB84 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DB88 push 0x810814
    W32(c.eax, 0x5u);  // 0063DB8D mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DB98);  // 0063DB93 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DB98 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DB9D mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DBA3 push eax
    Push(c, c.ecx);  // 0063DBA4 push ecx
    Push(c, c.ecx);  // 0063DBA5 push ecx
    c.ecx = c.esp;  // 0063DBA6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DBA8 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DBAC push 0x922E90
    W32(c.esp + 0x3Cu, 0xFu);  // 0063DBB1 mov dword ptr [esp+0x3C], 0x0F
    CallAt(c, 0x0011D5E0, 0x0063DBBE);  // 0063DBB9 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DBBE mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DBC4 mov eax, 0xBB8
    Push(c, c.eax);  // 0063DBC9 push eax
    Push(c, c.edx);  // 0063DBCA push edx
    Push(c, c.ecx);  // 0063DBCB push ecx
    c.ecx = c.esp;  // 0063DBCC mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DBCE mov [esp+0x30], esp
    Push(c, 0x811E28u);  // 0063DBD2 push 0x811E28
    W8(c.esp + 0x48u, uint8_t(0x10u));  // 0063DBD7 mov byte ptr [esp+0x48], 0x10
    CallAt(c, 0x0011EB50, 0x0063DBE1);  // 0063DBDC call 0x0011EB50
    Push(c, c.ecx);  // 0063DBE1 push ecx
    c.ecx = c.esp;  // 0063DBE2 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DBE4 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DBE8 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x11u));  // 0063DBED mov byte ptr [esp+0x4C], 0x11
    CallAt(c, 0x0011EB50, 0x0063DBF7);  // 0063DBF2 call 0x0011EB50
    Push(c, c.ecx);  // 0063DBF7 push ecx
    c.ecx = R32(c.edi);  // 0063DBF8 mov ecx, [edi]
    c.eax = c.esp;  // 0063DBFA mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DBFC lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DC00 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DC04 push edx
    W32(c.eax, c.ecx);  // 0063DC05 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DC07 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DC10);  // 0063DC0B call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063DC10 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063DC15 add esp, 0x2C
    if (c.eax != 0) {  // 0063DC1A jz 0x0063DC21
        c.edi = c.eax + 0x4u;  // 0063DC1C lea edi, [eax+0x04]
        goto loc_0063DC23;  // 0063DC1F jmp 0x0063DC23
    }
    c.edi = 0u;  // 0063DC21 xor edi, edi
loc_0063DC23:
    Push(c, c.ecx);  // 0063DC23 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DC24 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DC28 mov eax, esp
    Push(c, c.ecx);  // 0063DC2A push ecx
    c.ecx = c.esp;  // 0063DC2B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DC2D mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DC31 push 0x810814
    W32(c.eax, 0x5u);  // 0063DC36 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DC41);  // 0063DC3C call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DC41 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DC46 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DC4C push eax
    Push(c, c.ecx);  // 0063DC4D push ecx
    Push(c, c.ecx);  // 0063DC4E push ecx
    c.ecx = c.esp;  // 0063DC4F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DC51 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DC55 push 0x922E90
    W32(c.esp + 0x3Cu, 0x12u);  // 0063DC5A mov dword ptr [esp+0x3C], 0x12
    CallAt(c, 0x0011D5E0, 0x0063DC67);  // 0063DC62 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DC67 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DC6D mov eax, 0xBB8
    Push(c, c.eax);  // 0063DC72 push eax
    Push(c, c.edx);  // 0063DC73 push edx
    Push(c, c.ecx);  // 0063DC74 push ecx
    c.ecx = c.esp;  // 0063DC75 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DC77 mov [esp+0x30], esp
    Push(c, 0x811E1Cu);  // 0063DC7B push 0x811E1C
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 0063DC80 mov byte ptr [esp+0x48], 0x13
    CallAt(c, 0x0011EB50, 0x0063DC8A);  // 0063DC85 call 0x0011EB50
    Push(c, c.ecx);  // 0063DC8A push ecx
    c.ecx = c.esp;  // 0063DC8B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DC8D mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DC91 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x14u));  // 0063DC96 mov byte ptr [esp+0x4C], 0x14
    CallAt(c, 0x0011EB50, 0x0063DCA0);  // 0063DC9B call 0x0011EB50
    Push(c, c.ecx);  // 0063DCA0 push ecx
    c.ecx = R32(c.edi);  // 0063DCA1 mov ecx, [edi]
    c.eax = c.esp;  // 0063DCA3 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DCA5 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DCA9 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DCAD push edx
    W32(c.eax, c.ecx);  // 0063DCAE mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DCB0 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DCB9);  // 0063DCB4 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063DCB9 add esp, 0x2C
    goto loc_0063D790;  // 0063DCBC jmp 0x0063D790
loc_0063DCC1:
    if (c.eax != 0x6u) goto loc_0063DE21;  // 0063DCC4 jnz 0x0063DE21
    c.eax = R32(0x921F04u);  // 0063DCCA mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DCD1 jz 0x0063DCD8
        c.edi = c.eax + 0x4u;  // 0063DCD3 lea edi, [eax+0x04]
        goto loc_0063DCDA;  // 0063DCD6 jmp 0x0063DCDA
    }
    c.edi = 0u;  // 0063DCD8 xor edi, edi
loc_0063DCDA:
    Push(c, c.ecx);  // 0063DCDA push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DCDB mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DCDF mov eax, esp
    Push(c, c.ecx);  // 0063DCE1 push ecx
    c.ecx = c.esp;  // 0063DCE2 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DCE4 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DCE8 push 0x810814
    W32(c.eax, 0x5u);  // 0063DCED mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DCF8);  // 0063DCF3 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DCF8 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DCFD mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DD03 push eax
    Push(c, c.ecx);  // 0063DD04 push ecx
    Push(c, c.ecx);  // 0063DD05 push ecx
    c.ecx = c.esp;  // 0063DD06 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DD08 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DD0C push 0x922E90
    W32(c.esp + 0x3Cu, 0x15u);  // 0063DD11 mov dword ptr [esp+0x3C], 0x15
    CallAt(c, 0x0011D5E0, 0x0063DD1E);  // 0063DD19 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DD1E mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DD24 mov eax, 0xBB8
    Push(c, c.eax);  // 0063DD29 push eax
    Push(c, c.edx);  // 0063DD2A push edx
    Push(c, c.ecx);  // 0063DD2B push ecx
    c.ecx = c.esp;  // 0063DD2C mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DD2E mov [esp+0x30], esp
    Push(c, 0x811E10u);  // 0063DD32 push 0x811E10
    W8(c.esp + 0x48u, uint8_t(0x16u));  // 0063DD37 mov byte ptr [esp+0x48], 0x16
    CallAt(c, 0x0011EB50, 0x0063DD41);  // 0063DD3C call 0x0011EB50
    Push(c, c.ecx);  // 0063DD41 push ecx
    c.ecx = c.esp;  // 0063DD42 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DD44 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DD48 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x17u));  // 0063DD4D mov byte ptr [esp+0x4C], 0x17
    CallAt(c, 0x0011EB50, 0x0063DD57);  // 0063DD52 call 0x0011EB50
    Push(c, c.ecx);  // 0063DD57 push ecx
    c.ecx = R32(c.edi);  // 0063DD58 mov ecx, [edi]
    c.eax = c.esp;  // 0063DD5A mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DD5C lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DD60 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DD64 push edx
    W32(c.eax, c.ecx);  // 0063DD65 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DD67 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DD70);  // 0063DD6B call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063DD70 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063DD75 add esp, 0x2C
    if (c.eax != 0) {  // 0063DD7A jz 0x0063DD81
        c.edi = c.eax + 0x4u;  // 0063DD7C lea edi, [eax+0x04]
        goto loc_0063DD83;  // 0063DD7F jmp 0x0063DD83
    }
    c.edi = 0u;  // 0063DD81 xor edi, edi
loc_0063DD83:
    Push(c, c.ecx);  // 0063DD83 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DD84 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DD88 mov eax, esp
    Push(c, c.ecx);  // 0063DD8A push ecx
    c.ecx = c.esp;  // 0063DD8B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DD8D mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DD91 push 0x810814
    W32(c.eax, 0x5u);  // 0063DD96 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DDA1);  // 0063DD9C call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DDA1 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DDA6 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DDAC push eax
    Push(c, c.ecx);  // 0063DDAD push ecx
    Push(c, c.ecx);  // 0063DDAE push ecx
    c.ecx = c.esp;  // 0063DDAF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DDB1 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DDB5 push 0x922E90
    W32(c.esp + 0x3Cu, 0x18u);  // 0063DDBA mov dword ptr [esp+0x3C], 0x18
    CallAt(c, 0x0011D5E0, 0x0063DDC7);  // 0063DDC2 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DDC7 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DDCD mov eax, 0xBB8
    Push(c, c.eax);  // 0063DDD2 push eax
    Push(c, c.edx);  // 0063DDD3 push edx
    Push(c, c.ecx);  // 0063DDD4 push ecx
    c.ecx = c.esp;  // 0063DDD5 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DDD7 mov [esp+0x30], esp
    Push(c, 0x811E04u);  // 0063DDDB push 0x811E04
    W8(c.esp + 0x48u, uint8_t(0x19u));  // 0063DDE0 mov byte ptr [esp+0x48], 0x19
    CallAt(c, 0x0011EB50, 0x0063DDEA);  // 0063DDE5 call 0x0011EB50
    Push(c, c.ecx);  // 0063DDEA push ecx
    c.ecx = c.esp;  // 0063DDEB mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DDED mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DDF1 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x1Au));  // 0063DDF6 mov byte ptr [esp+0x4C], 0x1A
    CallAt(c, 0x0011EB50, 0x0063DE00);  // 0063DDFB call 0x0011EB50
    Push(c, c.ecx);  // 0063DE00 push ecx
    c.ecx = R32(c.edi);  // 0063DE01 mov ecx, [edi]
    c.eax = c.esp;  // 0063DE03 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DE05 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DE09 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DE0D push edx
    W32(c.eax, c.ecx);  // 0063DE0E mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DE10 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DE19);  // 0063DE14 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063DE19 add esp, 0x2C
    goto loc_0063D790;  // 0063DE1C jmp 0x0063D790
loc_0063DE21:
    if (c.eax != 0x7u) goto loc_0063DF81;  // 0063DE24 jnz 0x0063DF81
    c.eax = R32(0x921F04u);  // 0063DE2A mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DE31 jz 0x0063DE38
        c.edi = c.eax + 0x4u;  // 0063DE33 lea edi, [eax+0x04]
        goto loc_0063DE3A;  // 0063DE36 jmp 0x0063DE3A
    }
    c.edi = 0u;  // 0063DE38 xor edi, edi
loc_0063DE3A:
    Push(c, c.ecx);  // 0063DE3A push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DE3B mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DE3F mov eax, esp
    Push(c, c.ecx);  // 0063DE41 push ecx
    c.ecx = c.esp;  // 0063DE42 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DE44 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DE48 push 0x810814
    W32(c.eax, 0x5u);  // 0063DE4D mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DE58);  // 0063DE53 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DE58 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DE5D mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DE63 push eax
    Push(c, c.ecx);  // 0063DE64 push ecx
    Push(c, c.ecx);  // 0063DE65 push ecx
    c.ecx = c.esp;  // 0063DE66 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DE68 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DE6C push 0x922E90
    W32(c.esp + 0x3Cu, 0x1Bu);  // 0063DE71 mov dword ptr [esp+0x3C], 0x1B
    CallAt(c, 0x0011D5E0, 0x0063DE7E);  // 0063DE79 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DE7E mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DE84 mov eax, 0xBB8
    Push(c, c.eax);  // 0063DE89 push eax
    Push(c, c.edx);  // 0063DE8A push edx
    Push(c, c.ecx);  // 0063DE8B push ecx
    c.ecx = c.esp;  // 0063DE8C mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DE8E mov [esp+0x30], esp
    Push(c, 0x811E1Cu);  // 0063DE92 push 0x811E1C
    W8(c.esp + 0x48u, uint8_t(0x1Cu));  // 0063DE97 mov byte ptr [esp+0x48], 0x1C
    CallAt(c, 0x0011EB50, 0x0063DEA1);  // 0063DE9C call 0x0011EB50
    Push(c, c.ecx);  // 0063DEA1 push ecx
    c.ecx = c.esp;  // 0063DEA2 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DEA4 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DEA8 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x1Du));  // 0063DEAD mov byte ptr [esp+0x4C], 0x1D
    CallAt(c, 0x0011EB50, 0x0063DEB7);  // 0063DEB2 call 0x0011EB50
    Push(c, c.ecx);  // 0063DEB7 push ecx
    c.ecx = R32(c.edi);  // 0063DEB8 mov ecx, [edi]
    c.eax = c.esp;  // 0063DEBA mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DEBC lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DEC0 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DEC4 push edx
    W32(c.eax, c.ecx);  // 0063DEC5 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DEC7 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DED0);  // 0063DECB call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063DED0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063DED5 add esp, 0x2C
    if (c.eax != 0) {  // 0063DEDA jz 0x0063DEE1
        c.edi = c.eax + 0x4u;  // 0063DEDC lea edi, [eax+0x04]
        goto loc_0063DEE3;  // 0063DEDF jmp 0x0063DEE3
    }
    c.edi = 0u;  // 0063DEE1 xor edi, edi
loc_0063DEE3:
    Push(c, c.ecx);  // 0063DEE3 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DEE4 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DEE8 mov eax, esp
    Push(c, c.ecx);  // 0063DEEA push ecx
    c.ecx = c.esp;  // 0063DEEB mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DEED mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DEF1 push 0x810814
    W32(c.eax, 0x5u);  // 0063DEF6 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DF01);  // 0063DEFC call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DF01 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DF06 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DF0C push eax
    Push(c, c.ecx);  // 0063DF0D push ecx
    Push(c, c.ecx);  // 0063DF0E push ecx
    c.ecx = c.esp;  // 0063DF0F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DF11 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DF15 push 0x922E90
    W32(c.esp + 0x3Cu, 0x1Eu);  // 0063DF1A mov dword ptr [esp+0x3C], 0x1E
    CallAt(c, 0x0011D5E0, 0x0063DF27);  // 0063DF22 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DF27 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DF2D mov eax, 0xBB8
    Push(c, c.eax);  // 0063DF32 push eax
    Push(c, c.edx);  // 0063DF33 push edx
    Push(c, c.ecx);  // 0063DF34 push ecx
    c.ecx = c.esp;  // 0063DF35 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DF37 mov [esp+0x30], esp
    Push(c, 0x811E10u);  // 0063DF3B push 0x811E10
    W8(c.esp + 0x48u, uint8_t(0x1Fu));  // 0063DF40 mov byte ptr [esp+0x48], 0x1F
    CallAt(c, 0x0011EB50, 0x0063DF4A);  // 0063DF45 call 0x0011EB50
    Push(c, c.ecx);  // 0063DF4A push ecx
    c.ecx = c.esp;  // 0063DF4B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DF4D mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063DF51 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x20u));  // 0063DF56 mov byte ptr [esp+0x4C], 0x20
    CallAt(c, 0x0011EB50, 0x0063DF60);  // 0063DF5B call 0x0011EB50
    Push(c, c.ecx);  // 0063DF60 push ecx
    c.ecx = R32(c.edi);  // 0063DF61 mov ecx, [edi]
    c.eax = c.esp;  // 0063DF63 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063DF65 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063DF69 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063DF6D push edx
    W32(c.eax, c.ecx);  // 0063DF6E mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063DF70 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063DF79);  // 0063DF74 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063DF79 add esp, 0x2C
    goto loc_0063D790;  // 0063DF7C jmp 0x0063D790
loc_0063DF81:
    if (c.eax != 0x8u) goto loc_0063E0E1;  // 0063DF84 jnz 0x0063E0E1
    c.eax = R32(0x921F04u);  // 0063DF8A mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063DF91 jz 0x0063DF98
        c.edi = c.eax + 0x4u;  // 0063DF93 lea edi, [eax+0x04]
        goto loc_0063DF9A;  // 0063DF96 jmp 0x0063DF9A
    }
    c.edi = 0u;  // 0063DF98 xor edi, edi
loc_0063DF9A:
    Push(c, c.ecx);  // 0063DF9A push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063DF9B mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063DF9F mov eax, esp
    Push(c, c.ecx);  // 0063DFA1 push ecx
    c.ecx = c.esp;  // 0063DFA2 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063DFA4 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063DFA8 push 0x810814
    W32(c.eax, 0x5u);  // 0063DFAD mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063DFB8);  // 0063DFB3 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063DFB8 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063DFBD mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063DFC3 push eax
    Push(c, c.ecx);  // 0063DFC4 push ecx
    Push(c, c.ecx);  // 0063DFC5 push ecx
    c.ecx = c.esp;  // 0063DFC6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063DFC8 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063DFCC push 0x922E90
    W32(c.esp + 0x3Cu, 0x21u);  // 0063DFD1 mov dword ptr [esp+0x3C], 0x21
    CallAt(c, 0x0011D5E0, 0x0063DFDE);  // 0063DFD9 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063DFDE mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063DFE4 mov eax, 0xBB8
    Push(c, c.eax);  // 0063DFE9 push eax
    Push(c, c.edx);  // 0063DFEA push edx
    Push(c, c.ecx);  // 0063DFEB push ecx
    c.ecx = c.esp;  // 0063DFEC mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063DFEE mov [esp+0x30], esp
    Push(c, 0x811E28u);  // 0063DFF2 push 0x811E28
    W8(c.esp + 0x48u, uint8_t(0x22u));  // 0063DFF7 mov byte ptr [esp+0x48], 0x22
    CallAt(c, 0x0011EB50, 0x0063E001);  // 0063DFFC call 0x0011EB50
    Push(c, c.ecx);  // 0063E001 push ecx
    c.ecx = c.esp;  // 0063E002 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E004 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063E008 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x23u));  // 0063E00D mov byte ptr [esp+0x4C], 0x23
    CallAt(c, 0x0011EB50, 0x0063E017);  // 0063E012 call 0x0011EB50
    Push(c, c.ecx);  // 0063E017 push ecx
    c.ecx = R32(c.edi);  // 0063E018 mov ecx, [edi]
    c.eax = c.esp;  // 0063E01A mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063E01C lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063E020 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063E024 push edx
    W32(c.eax, c.ecx);  // 0063E025 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063E027 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063E030);  // 0063E02B call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063E030 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063E035 add esp, 0x2C
    if (c.eax != 0) {  // 0063E03A jz 0x0063E041
        c.edi = c.eax + 0x4u;  // 0063E03C lea edi, [eax+0x04]
        goto loc_0063E043;  // 0063E03F jmp 0x0063E043
    }
    c.edi = 0u;  // 0063E041 xor edi, edi
loc_0063E043:
    Push(c, c.ecx);  // 0063E043 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063E044 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063E048 mov eax, esp
    Push(c, c.ecx);  // 0063E04A push ecx
    c.ecx = c.esp;  // 0063E04B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063E04D mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063E051 push 0x810814
    W32(c.eax, 0x5u);  // 0063E056 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063E061);  // 0063E05C call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063E061 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063E066 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063E06C push eax
    Push(c, c.ecx);  // 0063E06D push ecx
    Push(c, c.ecx);  // 0063E06E push ecx
    c.ecx = c.esp;  // 0063E06F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063E071 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063E075 push 0x922E90
    W32(c.esp + 0x3Cu, 0x24u);  // 0063E07A mov dword ptr [esp+0x3C], 0x24
    CallAt(c, 0x0011D5E0, 0x0063E087);  // 0063E082 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063E087 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063E08D mov eax, 0xBB8
    Push(c, c.eax);  // 0063E092 push eax
    Push(c, c.edx);  // 0063E093 push edx
    Push(c, c.ecx);  // 0063E094 push ecx
    c.ecx = c.esp;  // 0063E095 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E097 mov [esp+0x30], esp
    Push(c, 0x811E04u);  // 0063E09B push 0x811E04
    W8(c.esp + 0x48u, uint8_t(0x25u));  // 0063E0A0 mov byte ptr [esp+0x48], 0x25
    CallAt(c, 0x0011EB50, 0x0063E0AA);  // 0063E0A5 call 0x0011EB50
    Push(c, c.ecx);  // 0063E0AA push ecx
    c.ecx = c.esp;  // 0063E0AB mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E0AD mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063E0B1 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x26u));  // 0063E0B6 mov byte ptr [esp+0x4C], 0x26
    CallAt(c, 0x0011EB50, 0x0063E0C0);  // 0063E0BB call 0x0011EB50
    Push(c, c.ecx);  // 0063E0C0 push ecx
    c.ecx = R32(c.edi);  // 0063E0C1 mov ecx, [edi]
    c.eax = c.esp;  // 0063E0C3 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063E0C5 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063E0C9 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063E0CD push edx
    W32(c.eax, c.ecx);  // 0063E0CE mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063E0D0 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063E0D9);  // 0063E0D4 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063E0D9 add esp, 0x2C
    goto loc_0063D790;  // 0063E0DC jmp 0x0063D790
loc_0063E0E1:
    if (c.eax != 0x9u) goto loc_0063D790;  // 0063E0E4 jnz 0x0063D790
    c.eax = R32(0x921F04u);  // 0063E0EA mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063E0F1 jz 0x0063E0F8
        c.edi = c.eax + 0x4u;  // 0063E0F3 lea edi, [eax+0x04]
        goto loc_0063E0FA;  // 0063E0F6 jmp 0x0063E0FA
    }
    c.edi = 0u;  // 0063E0F8 xor edi, edi
loc_0063E0FA:
    Push(c, c.ecx);  // 0063E0FA push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063E0FB mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063E0FF mov eax, esp
    Push(c, c.ecx);  // 0063E101 push ecx
    c.ecx = c.esp;  // 0063E102 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063E104 mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063E108 push 0x810814
    W32(c.eax, 0x5u);  // 0063E10D mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063E118);  // 0063E113 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063E118 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063E11D mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063E123 push eax
    Push(c, c.ecx);  // 0063E124 push ecx
    Push(c, c.ecx);  // 0063E125 push ecx
    c.ecx = c.esp;  // 0063E126 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063E128 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063E12C push 0x922E90
    W32(c.esp + 0x3Cu, 0x27u);  // 0063E131 mov dword ptr [esp+0x3C], 0x27
    CallAt(c, 0x0011D5E0, 0x0063E13E);  // 0063E139 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063E13E mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063E144 mov eax, 0xBB8
    Push(c, c.eax);  // 0063E149 push eax
    Push(c, c.edx);  // 0063E14A push edx
    Push(c, c.ecx);  // 0063E14B push ecx
    c.ecx = c.esp;  // 0063E14C mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E14E mov [esp+0x30], esp
    Push(c, 0x811E1Cu);  // 0063E152 push 0x811E1C
    W8(c.esp + 0x48u, uint8_t(0x28u));  // 0063E157 mov byte ptr [esp+0x48], 0x28
    CallAt(c, 0x0011EB50, 0x0063E161);  // 0063E15C call 0x0011EB50
    Push(c, c.ecx);  // 0063E161 push ecx
    c.ecx = c.esp;  // 0063E162 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E164 mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063E168 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x29u));  // 0063E16D mov byte ptr [esp+0x4C], 0x29
    CallAt(c, 0x0011EB50, 0x0063E177);  // 0063E172 call 0x0011EB50
    Push(c, c.ecx);  // 0063E177 push ecx
    c.ecx = R32(c.edi);  // 0063E178 mov ecx, [edi]
    c.eax = c.esp;  // 0063E17A mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063E17C lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063E180 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063E184 push edx
    W32(c.eax, c.ecx);  // 0063E185 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063E187 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063E190);  // 0063E18B call 0x006397F0
    c.eax = R32(0x921F04u);  // 0063E190 mov eax, [0x00921F04]
    c.esp = c.esp + 0x2Cu;  // 0063E195 add esp, 0x2C
    if (c.eax != 0) {  // 0063E19A jz 0x0063E1A1
        c.edi = c.eax + 0x4u;  // 0063E19C lea edi, [eax+0x04]
        goto loc_0063E1A3;  // 0063E19F jmp 0x0063E1A3
    }
    c.edi = 0u;  // 0063E1A1 xor edi, edi
loc_0063E1A3:
    Push(c, c.ecx);  // 0063E1A3 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063E1A4 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063E1A8 mov eax, esp
    Push(c, c.ecx);  // 0063E1AA push ecx
    c.ecx = c.esp;  // 0063E1AB mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063E1AD mov [esp+0x20], esp
    Push(c, 0x810814u);  // 0063E1B1 push 0x810814
    W32(c.eax, 0x5u);  // 0063E1B6 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x0063E1C1);  // 0063E1BC call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063E1C1 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063E1C6 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063E1CC push eax
    Push(c, c.ecx);  // 0063E1CD push ecx
    Push(c, c.ecx);  // 0063E1CE push ecx
    c.ecx = c.esp;  // 0063E1CF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063E1D1 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063E1D5 push 0x922E90
    W32(c.esp + 0x3Cu, 0x2Au);  // 0063E1DA mov dword ptr [esp+0x3C], 0x2A
    CallAt(c, 0x0011D5E0, 0x0063E1E7);  // 0063E1E2 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063E1E7 mov edx, [0x00922EA4]
    c.eax = 0xBB8u;  // 0063E1ED mov eax, 0xBB8
    Push(c, c.eax);  // 0063E1F2 push eax
    Push(c, c.edx);  // 0063E1F3 push edx
    Push(c, c.ecx);  // 0063E1F4 push ecx
    c.ecx = c.esp;  // 0063E1F5 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E1F7 mov [esp+0x30], esp
    Push(c, 0x811DF8u);  // 0063E1FB push 0x811DF8
    W8(c.esp + 0x48u, uint8_t(0x2Bu));  // 0063E200 mov byte ptr [esp+0x48], 0x2B
    CallAt(c, 0x0011EB50, 0x0063E20A);  // 0063E205 call 0x0011EB50
    Push(c, c.ecx);  // 0063E20A push ecx
    c.ecx = c.esp;  // 0063E20B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E20D mov [esp+0x30], esp
    Push(c, 0x81196Cu);  // 0063E211 push 0x81196C
    W8(c.esp + 0x4Cu, uint8_t(0x2Cu));  // 0063E216 mov byte ptr [esp+0x4C], 0x2C
    CallAt(c, 0x0011EB50, 0x0063E220);  // 0063E21B call 0x0011EB50
    Push(c, c.ecx);  // 0063E220 push ecx
    c.ecx = R32(c.edi);  // 0063E221 mov ecx, [edi]
    c.eax = c.esp;  // 0063E223 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0063E225 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.esp);  // 0063E229 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063E22D push edx
    W32(c.eax, c.ecx);  // 0063E22E mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063E230 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063E239);  // 0063E234 call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063E239 add esp, 0x2C
    goto loc_0063D790;  // 0063E23C jmp 0x0063D790
}

// BroLvl_piano_lupo_SkipToEvent5End_WaitTill_647280 (00647280): the texts BG_PIANO_EXT_2, 8192, r_zfar, ev5_end_skipto_playerstart, 105, ev5_end_skipto_start1, ev5_end_skipto_start2, ev5_end_skipto_start3, ev5_end_skipto_start4, ev5_end_skipto_start5, medic moveup 1, medic moveup 2; calls ScriptString_FromText, BroScr_MusicStopThenPlay, ScriptString_Release, Scr_WaitTill, FUN_006207f0, BroScr_GetFriendlyChainNode, Scr_Wait, Scr_HashName; the script interface's 0x9222E4, 0x922928, 0x92216C, 0x9221C4, 0x922B20, 0x922618, 0x92250C, 0x92268C, 0x922BA0, 0x9226F8, 0x9221A4; an SEH frame
void BroLvl_piano_lupo_SkipToEvent5End_WaitTill_647280(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00647280 push 0xFFFFFFFF
    Push(c, 0x357559u);  // 00647282 push 0x357559
    c.eax = R32(c.fs_base);  // 00647287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064728D push eax
    W32(c.fs_base, c.esp);  // 0064728E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00647295 sub esp, 0x38
    Push(c, c.ebx);  // 00647298 push ebx
    Push(c, c.ebp);  // 00647299 push ebp
    Push(c, c.esi);  // 0064729A push esi
    Push(c, c.edi);  // 0064729B push edi
    Push(c, 0x80DE50u);  // 0064729C push 0x80DE50
    c.ecx = c.esp + 0x14u;  // 006472A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006472AA);  // 006472A5 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 006472AA lea eax, [esp+0x10]
    Push(c, c.eax);  // 006472AE push eax
    W32(c.esp + 0x54u, 0x0u);  // 006472AF mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x00182650, 0x006472BC);  // 006472B7 call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 006472BC or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 006472BF add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006472C2 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 006472C6 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x006472CF);  // 006472CA call 0x0011D640
    Push(c, 0x83C354u);  // 006472CF push 0x83C354
    Push(c, 0x83C34Cu);  // 006472D4 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x006472DF);  // 006472D9 call [0x009222E4]
    c.eax = R32(0x921F04u);  // 006472DF mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006472E4 add esp, 0x08
    if (c.eax != 0) {  // 006472E9 jz 0x006472F0
        c.eax = c.eax + 0x4u;  // 006472EB add eax, 0x04
        goto loc_006472F2;  // 006472EE jmp 0x006472F2
    }
    c.eax = 0u;  // 006472F0 xor eax, eax
loc_006472F2:
    LoadSS(c, 0, R32(0x83EB20u));  // 006472F2 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 006472FA mov esi, [eax]
    Push(c, 0x14u);  // 006472FC push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006472FE movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x0064730A);  // 00647304 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064730A add esp, 0x04
    if (c.eax != 0) {  // 0064730F jz 0x0064732E
        c.ecx = R32(c.esp + 0x10u);  // 00647311 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00647315 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0064731B mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00647322 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00647325 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00647328 mov byte ptr [eax+0x10], 0x00
        goto loc_00647330;  // 0064732C jmp 0x00647330
    }
    c.eax = 0u;  // 0064732E xor eax, eax
loc_00647330:
    Push(c, 0x0u);  // 00647330 push 0x00
    Push(c, c.eax);  // 00647332 push eax
    Push(c, c.esi);  // 00647333 push esi
    Push(c, 0x0u);  // 00647334 push 0x00
    Push(c, 0x0u);  // 00647336 push 0x00
    Push(c, 0x0u);  // 00647338 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00647340);  // 0064733A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00647340 add esp, 0x18
    Push(c, 0x8127FCu);  // 00647343 push 0x8127FC
    c.ecx = c.esp + 0x14u;  // 00647348 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647351);  // 0064734C call 0x0011EB50
    Push(c, 0x0u);  // 00647351 push 0x00
    Push(c, 0x0u);  // 00647353 push 0x00
    Push(c, 0x0u);  // 00647355 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00647357 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064735B push 0xD786B4C
    Push(c, c.edx);  // 00647360 push edx
    W32(c.esp + 0x64u, 0x1u);  // 00647361 mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x0064736F);  // 00647369 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064736F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647372 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00647376 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 00647378 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00647381);  // 0064737C call 0x0011D640
    c.eax = c.esp + 0x18u;  // 00647381 lea eax, [esp+0x18]
    Push(c, c.esi);  // 00647385 push esi
    Push(c, c.eax);  // 00647386 push eax
    CallAt(c, R32(0x922B20u), 0x0064738D);  // 00647387 call [0x00922B20]
    c.ecx = R32(c.eax + 0x8u);  // 0064738D mov ecx, [eax+0x08]
    c.edx = R32(0x921F04u);  // 00647390 mov edx, [0x00921F04]
    c.ebp = R32(c.eax);  // 00647396 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00647398 mov ebx, [eax+0x04]
    c.esi = R32(c.edx + 0x7F8u);  // 0064739B mov esi, [edx+0x7F8]
    Push(c, 0x18u);  // 006473A1 push 0x18
    W32(c.esp + 0x38u, c.ecx);  // 006473A3 mov [esp+0x38], ecx
    CallAt(c, R32(0x922928u), 0x006473AD);  // 006473A7 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006473AD add esp, 0x0C
    if (c.eax != 0) {  // 006473B2 jz 0x006473D5
        c.edx = R32(c.esp + 0x2Cu);  // 006473B4 mov edx, [esp+0x2C]
        c.ecx = c.eax + 0xCu;  // 006473B8 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 006473BB mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 006473C1 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 006473C8 mov [eax+0x08], esi
        W32(c.ecx, c.ebp);  // 006473CB mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 006473CD mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.edx);  // 006473D0 mov [ecx+0x08], edx
        goto loc_006473D7;  // 006473D3 jmp 0x006473D7
    }
    c.eax = 0u;  // 006473D5 xor eax, eax
loc_006473D7:
    Push(c, 0x0u);  // 006473D7 push 0x00
    Push(c, c.eax);  // 006473D9 push eax
    Push(c, c.esi);  // 006473DA push esi
    Push(c, 0x0u);  // 006473DB push 0x00
    Push(c, 0x0u);  // 006473DD push 0x00
    Push(c, 0x0u);  // 006473DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006473E7);  // 006473E1 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006473E7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006473EC add esp, 0x18
    if (c.eax != 0) {  // 006473F1 jz 0x006473F8
        c.ecx = c.eax + 0x4u;  // 006473F3 lea ecx, [eax+0x04]
        goto loc_006473FA;  // 006473F6 jmp 0x006473FA
    }
    c.ecx = 0u;  // 006473F8 xor ecx, ecx
loc_006473FA:
    c.eax = 0x15A0EF0u;  // 006473FA mov eax, 0x15A0EF0
    Push(c, c.eax);  // 006473FF push eax
    Push(c, c.ecx);  // 00647400 push ecx
    c.ecx = R32(c.ecx);  // 00647401 mov ecx, [ecx]
    c.eax = c.esp;  // 00647403 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00647405 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00647409 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00647410);  // 0064740B call 0x0011E570
    c.eax = R32(0x921F04u);  // 00647410 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00647415 add esp, 0x08
    if (c.eax != 0) {  // 0064741A jz 0x00647421
        c.eax = c.eax + 0x4u;  // 0064741C add eax, 0x04
        goto loc_00647423;  // 0064741F jmp 0x00647423
    }
    c.eax = 0u;  // 00647421 xor eax, eax
loc_00647423:
    c.esi = R32(c.eax);  // 00647423 mov esi, [eax]
    Push(c, 0xCu);  // 00647425 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064742D);  // 00647427 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064742D add esp, 0x04
    if (c.eax != 0) {  // 00647432 jz 0x00647446
        W32(c.eax, 0x7F5BA0u);  // 00647434 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x644640u);  // 0064743A mov dword ptr [eax+0x04], 0x644640
        W32(c.eax + 0x8u, c.esi);  // 00647441 mov [eax+0x08], esi
        goto loc_00647448;  // 00647444 jmp 0x00647448
    }
    c.eax = 0u;  // 00647446 xor eax, eax
loc_00647448:
    Push(c, 0x0u);  // 00647448 push 0x00
    Push(c, c.eax);  // 0064744A push eax
    Push(c, c.esi);  // 0064744B push esi
    Push(c, 0x0u);  // 0064744C push 0x00
    Push(c, 0x0u);  // 0064744E push 0x00
    Push(c, 0x0u);  // 00647450 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00647458);  // 00647452 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00647458 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064745D add esp, 0x18
    if (c.eax != 0) {  // 00647462 jz 0x00647469
        c.ecx = c.eax + 0x4u;  // 00647464 lea ecx, [eax+0x04]
        goto loc_0064746B;  // 00647467 jmp 0x0064746B
    }
    c.ecx = 0u;  // 00647469 xor ecx, ecx
loc_0064746B:
    c.edx = R32(c.ecx);  // 0064746B mov edx, [ecx]
    Push(c, c.ecx);  // 0064746D push ecx
    c.eax = c.esp;  // 0064746E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00647470 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00647474 mov [eax], edx
    CallAt(c, 0x006207F0, 0x0064747B);  // 00647476 call 0x006207F0
    c.eax = R32(0x921F04u);  // 0064747B mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x958u);  // 00647480 mov esi, [eax+0x958]
    Push(c, 0xCu);  // 00647486 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064748E);  // 00647488 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0064748E add esp, 0x08
    if (c.eax != 0) {  // 00647493 jz 0x006474A7
        W32(c.eax, 0x7F5BA0u);  // 00647495 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x606D90u);  // 0064749B mov dword ptr [eax+0x04], 0x606D90
        W32(c.eax + 0x8u, c.esi);  // 006474A2 mov [eax+0x08], esi
        goto loc_006474A9;  // 006474A5 jmp 0x006474A9
    }
    c.eax = 0u;  // 006474A7 xor eax, eax
loc_006474A9:
    Push(c, 0x0u);  // 006474A9 push 0x00
    Push(c, c.eax);  // 006474AB push eax
    Push(c, c.esi);  // 006474AC push esi
    Push(c, 0x0u);  // 006474AD push 0x00
    Push(c, 0x0u);  // 006474AF push 0x00
    Push(c, 0x0u);  // 006474B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006474B9);  // 006474B3 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 006474B9 add esp, 0x14
    c.ecx = c.esp;  // 006474BC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006474BE mov [esp+0x14], esp
    Push(c, 0x810440u);  // 006474C2 push 0x810440
    CallAt(c, 0x0011EB50, 0x006474CC);  // 006474C7 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006474CC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006474D0 push ecx
    CallAt(c, 0x001AA3B0, 0x006474D6);  // 006474D1 call 0x001AA3B0
    c.edx = R32(0x921F04u);  // 006474D6 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 006474DC mov ecx, [edx+0x7F8]
    Push(c, c.eax);  // 006474E2 push eax
    Push(c, c.ecx);  // 006474E3 push ecx
    CallAt(c, R32(0x922618u), 0x006474EA);  // 006474E4 call [0x00922618]
    Push(c, 0x3F800000u);  // 006474EA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006474F4);  // 006474EF call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006474F4 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 006474F9 mov eax, [eax+0x880]
    Push(c, c.eax);  // 006474FF push eax
    CallAt(c, R32(0x92250Cu), 0x00647506);  // 00647500 call [0x0092250C]
    c.esp = c.esp + 0x18u;  // 00647506 add esp, 0x18
    Push(c, 0x8127E4u);  // 00647509 push 0x8127E4
    c.ecx = c.esp + 0x14u;  // 0064750E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647517);  // 00647512 call 0x0011EB50
    Push(c, 0x0u);  // 00647517 push 0x00
    Push(c, 0x0u);  // 00647519 push 0x00
    Push(c, 0x0u);  // 0064751B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0064751D lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00647521 push 0xD786B4C
    Push(c, c.ecx);  // 00647526 push ecx
    W32(c.esp + 0x64u, 0x2u);  // 00647527 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x00647535);  // 0064752F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00647535 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647538 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064753C mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 0064753E mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00647547);  // 00647542 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00647547 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064754C mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00647552 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 00647558 push ecx
    Push(c, c.eax);  // 00647559 push eax
    CallAt(c, R32(0x92268Cu), 0x00647560);  // 0064755A call [0x0092268C]
    c.edx = c.esp + 0x38u;  // 00647560 lea edx, [esp+0x38]
    Push(c, c.esi);  // 00647564 push esi
    Push(c, c.edx);  // 00647565 push edx
    CallAt(c, R32(0x922BA0u), 0x0064756C);  // 00647566 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0064756C mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0064756E mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00647572 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00647575 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00647579 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 0064757C lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 00647580 push esi
    Push(c, c.ecx);  // 00647581 push ecx
    W32(c.esp + 0x38u, c.eax);  // 00647582 mov [esp+0x38], eax
    CallAt(c, R32(0x922B20u), 0x0064758C);  // 00647586 call [0x00922B20]
    c.edx = R32(c.eax);  // 0064758C mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0064758E mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00647592 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00647595 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00647599 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0064759C mov eax, [0x00921F04]
    Push(c, 0x1u);  // 006475A1 push 0x01
    W32(c.esp + 0x48u, c.edx);  // 006475A3 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x880u);  // 006475A7 mov eax, [eax+0x880]
    c.ecx = c.esp + 0x34u;  // 006475AD lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006475B1 push ecx
    c.edx = c.esp + 0x44u;  // 006475B2 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006475B6 push edx
    Push(c, c.eax);  // 006475B7 push eax
    CallAt(c, R32(0x9226F8u), 0x006475BE);  // 006475B8 call [0x009226F8]
    c.eax = R32(0x921F04u);  // 006475BE mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 006475C3 mov eax, [eax+0x854]
    Push(c, c.eax);  // 006475C9 push eax
    CallAt(c, R32(0x92250Cu), 0x006475D0);  // 006475CA call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 006475D0 add esp, 0x2C
    Push(c, 0x8127CCu);  // 006475D3 push 0x8127CC
    c.ecx = c.esp + 0x14u;  // 006475D8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006475E1);  // 006475DC call 0x0011EB50
    Push(c, 0x0u);  // 006475E1 push 0x00
    Push(c, 0x0u);  // 006475E3 push 0x00
    Push(c, 0x0u);  // 006475E5 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006475E7 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006475EB push 0xD786B4C
    Push(c, c.ecx);  // 006475F0 push ecx
    W32(c.esp + 0x64u, 0x3u);  // 006475F1 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x006475FF);  // 006475F9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006475FF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647602 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00647606 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 00647608 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00647611);  // 0064760C call 0x0011D640
    c.eax = R32(0x921F04u);  // 00647611 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00647616 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 0064761C mov eax, [eax+0x854]
    Push(c, c.ecx);  // 00647622 push ecx
    Push(c, c.eax);  // 00647623 push eax
    CallAt(c, R32(0x92268Cu), 0x0064762A);  // 00647624 call [0x0092268C]
    c.edx = c.esp + 0x44u;  // 0064762A lea edx, [esp+0x44]
    Push(c, c.esi);  // 0064762E push esi
    Push(c, c.edx);  // 0064762F push edx
    CallAt(c, R32(0x922BA0u), 0x00647636);  // 00647630 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00647636 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00647638 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064763C mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0064763F mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00647643 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00647646 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 0064764A push esi
    Push(c, c.ecx);  // 0064764B push ecx
    W32(c.esp + 0x44u, c.eax);  // 0064764C mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x00647656);  // 00647650 call [0x00922B20]
    c.edx = R32(c.eax);  // 00647656 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00647658 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064765C mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0064765F mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00647663 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00647666 mov eax, [0x00921F04]
    Push(c, 0x1u);  // 0064766B push 0x01
    W32(c.esp + 0x3Cu, c.edx);  // 0064766D mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x854u);  // 00647671 mov eax, [eax+0x854]
    c.ecx = c.esp + 0x40u;  // 00647677 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0064767B push ecx
    c.edx = c.esp + 0x38u;  // 0064767C lea edx, [esp+0x38]
    Push(c, c.edx);  // 00647680 push edx
    Push(c, c.eax);  // 00647681 push eax
    CallAt(c, R32(0x9226F8u), 0x00647688);  // 00647682 call [0x009226F8]
    c.eax = R32(0x921F04u);  // 00647688 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 0064768D mov eax, [eax+0x960]
    Push(c, c.eax);  // 00647693 push eax
    CallAt(c, R32(0x92250Cu), 0x0064769A);  // 00647694 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 0064769A add esp, 0x2C
    Push(c, 0x8127B4u);  // 0064769D push 0x8127B4
    c.ecx = c.esp + 0x14u;  // 006476A2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006476AB);  // 006476A6 call 0x0011EB50
    Push(c, 0x0u);  // 006476AB push 0x00
    Push(c, 0x0u);  // 006476AD push 0x00
    Push(c, 0x0u);  // 006476AF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006476B1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006476B5 push 0xD786B4C
    Push(c, c.ecx);  // 006476BA push ecx
    W32(c.esp + 0x64u, 0x4u);  // 006476BB mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x006476C9);  // 006476C3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006476C9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006476CC lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006476D0 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 006476D2 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x006476DB);  // 006476D6 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006476DB mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006476E0 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 006476E6 mov eax, [eax+0x960]
    Push(c, c.ecx);  // 006476EC push ecx
    Push(c, c.eax);  // 006476ED push eax
    CallAt(c, R32(0x92268Cu), 0x006476F4);  // 006476EE call [0x0092268C]
    c.edx = c.esp + 0x44u;  // 006476F4 lea edx, [esp+0x44]
    Push(c, c.esi);  // 006476F8 push esi
    Push(c, c.edx);  // 006476F9 push edx
    CallAt(c, R32(0x922BA0u), 0x00647700);  // 006476FA call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00647700 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00647702 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00647706 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00647709 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0064770D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00647710 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 00647714 push esi
    Push(c, c.ecx);  // 00647715 push ecx
    W32(c.esp + 0x44u, c.eax);  // 00647716 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x00647720);  // 0064771A call [0x00922B20]
    c.edx = R32(c.eax);  // 00647720 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00647722 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00647726 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00647729 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064772D mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00647730 mov eax, [0x00921F04]
    Push(c, 0x1u);  // 00647735 push 0x01
    W32(c.esp + 0x3Cu, c.edx);  // 00647737 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x960u);  // 0064773B mov eax, [eax+0x960]
    c.ecx = c.esp + 0x40u;  // 00647741 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00647745 push ecx
    c.edx = c.esp + 0x38u;  // 00647746 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0064774A push edx
    Push(c, c.eax);  // 0064774B push eax
    CallAt(c, R32(0x9226F8u), 0x00647752);  // 0064774C call [0x009226F8]
    c.eax = R32(0x921F04u);  // 00647752 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 00647757 mov eax, [eax+0x8B8]
    Push(c, c.eax);  // 0064775D push eax
    CallAt(c, R32(0x92250Cu), 0x00647764);  // 0064775E call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00647764 add esp, 0x2C
    Push(c, 0x81279Cu);  // 00647767 push 0x81279C
    c.ecx = c.esp + 0x14u;  // 0064776C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647775);  // 00647770 call 0x0011EB50
    Push(c, 0x0u);  // 00647775 push 0x00
    Push(c, 0x0u);  // 00647777 push 0x00
    Push(c, 0x0u);  // 00647779 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0064777B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064777F push 0xD786B4C
    Push(c, c.ecx);  // 00647784 push ecx
    W32(c.esp + 0x64u, 0x5u);  // 00647785 mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221C4u), 0x00647793);  // 0064778D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00647793 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647796 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064779A mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 0064779C mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x006477A5);  // 006477A0 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006477A5 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006477AA mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8B8u);  // 006477B0 mov eax, [eax+0x8B8]
    Push(c, c.ecx);  // 006477B6 push ecx
    Push(c, c.eax);  // 006477B7 push eax
    CallAt(c, R32(0x92268Cu), 0x006477BE);  // 006477B8 call [0x0092268C]
    c.edx = c.esp + 0x44u;  // 006477BE lea edx, [esp+0x44]
    Push(c, c.esi);  // 006477C2 push esi
    Push(c, c.edx);  // 006477C3 push edx
    CallAt(c, R32(0x922BA0u), 0x006477CA);  // 006477C4 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006477CA mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 006477CC mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 006477D0 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 006477D3 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 006477D7 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 006477DA lea ecx, [esp+0x40]
    Push(c, c.esi);  // 006477DE push esi
    Push(c, c.ecx);  // 006477DF push ecx
    W32(c.esp + 0x44u, c.eax);  // 006477E0 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x006477EA);  // 006477E4 call [0x00922B20]
    c.edx = R32(c.eax);  // 006477EA mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 006477EC mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 006477F0 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 006477F3 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 006477F7 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 006477FA mov eax, [0x00921F04]
    W32(c.esp + 0x38u, c.edx);  // 006477FF mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8B8u);  // 00647803 mov eax, [eax+0x8B8]
    Push(c, 0x1u);  // 00647809 push 0x01
    c.ecx = c.esp + 0x40u;  // 0064780B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0064780F push ecx
    c.edx = c.esp + 0x38u;  // 00647810 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00647814 push edx
    Push(c, c.eax);  // 00647815 push eax
    CallAt(c, R32(0x9226F8u), 0x0064781C);  // 00647816 call [0x009226F8]
    c.eax = R32(0x921F04u);  // 0064781C mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x958u);  // 00647821 mov eax, [eax+0x958]
    Push(c, c.eax);  // 00647827 push eax
    CallAt(c, R32(0x92250Cu), 0x0064782E);  // 00647828 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 0064782E add esp, 0x2C
    Push(c, 0x812784u);  // 00647831 push 0x812784
    c.ecx = c.esp + 0x14u;  // 00647836 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064783F);  // 0064783A call 0x0011EB50
    Push(c, 0x0u);  // 0064783F push 0x00
    Push(c, 0x0u);  // 00647841 push 0x00
    Push(c, 0x0u);  // 00647843 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00647845 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00647849 push 0xD786B4C
    Push(c, c.ecx);  // 0064784E push ecx
    W32(c.esp + 0x64u, 0x6u);  // 0064784F mov dword ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221C4u), 0x0064785D);  // 00647857 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064785D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647860 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00647864 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 00647866 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0064786F);  // 0064786A call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 0064786F lea edx, [esp+0x3C]
    Push(c, c.esi);  // 00647873 push esi
    Push(c, c.edx);  // 00647874 push edx
    CallAt(c, R32(0x922BA0u), 0x0064787B);  // 00647875 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0064787B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0064787D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00647881 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00647884 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00647888 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 0064788B lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0064788F push esi
    Push(c, c.ecx);  // 00647890 push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 00647891 mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x0064789B);  // 00647895 call [0x00922B20]
    c.edx = R32(c.eax);  // 0064789B mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0064789D mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 006478A1 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 006478A4 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006478A8 mov edx, [eax+0x08]
    Push(c, 0x1u);  // 006478AB push 0x01
    W32(c.esp + 0x34u, c.edx);  // 006478AD mov [esp+0x34], edx
    c.edx = R32(0x921F04u);  // 006478B1 mov edx, [0x00921F04]
    c.eax = c.esp + 0x38u;  // 006478B7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006478BB push eax
    c.eax = R32(c.edx + 0x958u);  // 006478BC mov eax, [edx+0x958]
    c.ecx = c.esp + 0x30u;  // 006478C2 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006478C6 push ecx
    Push(c, c.eax);  // 006478C7 push eax
    CallAt(c, R32(0x9226F8u), 0x006478CE);  // 006478C8 call [0x009226F8]
    c.eax = R32(0x921F04u);  // 006478CE mov eax, [0x00921F04]
    c.esp = c.esp + 0x20u;  // 006478D3 add esp, 0x20
    if (c.eax != 0) {  // 006478D8 jz 0x006478DF
        c.eax = c.eax + 0x4u;  // 006478DA add eax, 0x04
        goto loc_006478E1;  // 006478DD jmp 0x006478E1
    }
    c.eax = 0u;  // 006478DF xor eax, eax
loc_006478E1:
    c.ecx = R32(c.eax);  // 006478E1 mov ecx, [eax]
    Push(c, 0x48F60972u);  // 006478E3 push 0x48F60972
    Push(c, c.ecx);  // 006478E8 push ecx
    CallAt(c, R32(0x9221A4u), 0x006478EF);  // 006478E9 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 006478EF mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006478F4 add esp, 0x08
    if (c.eax != 0) {  // 006478F9 jz 0x00647900
        c.esi = c.eax + 0x4u;  // 006478FB lea esi, [eax+0x04]
        goto loc_00647902;  // 006478FE jmp 0x00647902
    }
    c.esi = 0u;  // 00647900 xor esi, esi
loc_00647902:
    c.edx = c.esp + 0x10u;  // 00647902 lea edx, [esp+0x10]
    Push(c, 0x80F284u);  // 00647906 push 0x80F284
    Push(c, c.edx);  // 0064790B push edx
    CallAt(c, 0x0011D890, 0x00647911);  // 0064790C call 0x0011D890
    c.eax = R32(c.eax);  // 00647911 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00647913 mov ecx, [esi]
    Push(c, c.eax);  // 00647915 push eax
    Push(c, c.ecx);  // 00647916 push ecx
    CallAt(c, R32(0x9221A4u), 0x0064791D);  // 00647917 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0064791D push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00647927);  // 00647922 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00647927 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 0064792C add esp, 0x14
    if (c.eax != 0) {  // 00647931 jz 0x00647938
        c.esi = c.eax + 0x4u;  // 00647933 lea esi, [eax+0x04]
        goto loc_0064793A;  // 00647936 jmp 0x0064793A
    }
    c.esi = 0u;  // 00647938 xor esi, esi
loc_0064793A:
    c.edx = c.esp + 0x14u;  // 0064793A lea edx, [esp+0x14]
    Push(c, 0x80F264u);  // 0064793E push 0x80F264
    Push(c, c.edx);  // 00647943 push edx
    CallAt(c, 0x0011D890, 0x00647949);  // 00647944 call 0x0011D890
    c.eax = R32(c.eax);  // 00647949 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0064794B mov ecx, [esi]
    Push(c, c.eax);  // 0064794D push eax
    Push(c, c.ecx);  // 0064794E push ecx
    CallAt(c, R32(0x9221A4u), 0x00647955);  // 0064794F call [0x009221A4]
    c.ecx = R32(c.esp + 0x58u);  // 00647955 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x10u;  // 00647959 add esp, 0x10
    c.edi = Pop(c);  // 0064795C pop edi
    c.esi = Pop(c);  // 0064795D pop esi
    c.ebp = Pop(c);  // 0064795E pop ebp
    W32(c.fs_base, c.ecx);  // 0064795F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00647966 pop ebx
    c.esp = c.esp + 0x44u;  // 00647967 add esp, 0x44
    return Ret(c);  // 0064796A ret
}

// BroLvl_piano_lupo_SkipToEvent5End_WaitTillLoop_647970 (00647970): a piece of BroLvl_piano_lupo_SkipToEvent5End (+0x6F0); the texts PIA_E04_SceneA_L, PIA_E04_SceneA_R, lock_player_convoy, event4A, event4tr, event4lb, event4b, PIA_E04_SceneB_L, PIA_E04_SceneB_R, stop magic bullet shield, primary, SQD_BLO_MVT_04_LetsGo; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_piano_lupo_SetupCutsceneActors, Scr_WaitFrames, Scr_WaitTillArgs, Scr_Wait, Scr_HashName, BroLvl_pianlupo_PlayerSwitchToSlotWeapon; the script interface's 0x922928, 0x92216C, 0x9221A4, 0x922214, 0x922210, 0x9221E4, 0x9221C4, 0x922A30, 0x9221EC, 0x922A34, 0x922A38, 0x922820, 0x922824, 0x922828, 0x922A3C, 0x9228E4, 0x92220C; a loop; an SEH frame
void BroLvl_piano_lupo_SkipToEvent5End_WaitTillLoop_647970(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00647970 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00647976 push 0xFFFFFFFF
    Push(c, 0x3575BBu);  // 00647978 push 0x3575BB
    Push(c, c.eax);  // 0064797D push eax
    c.eax = R32(0x921F04u);  // 0064797E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00647983 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0064798A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 0064798F push ebx
    Push(c, c.ebp);  // 00647990 push ebp
    Push(c, c.esi);  // 00647991 push esi
    Push(c, c.edi);  // 00647992 push edi
    if (ua != 0) {  // 00647993 jz 0x0064799A
        c.eax = c.eax + 0x4u;  // 00647995 add eax, 0x04
        goto loc_0064799C;  // 00647998 jmp 0x0064799C
    }
    c.eax = 0u;  // 0064799A xor eax, eax
loc_0064799C:
    c.esi = R32(c.eax);  // 0064799C mov esi, [eax]
    Push(c, 0xCu);  // 0064799E push 0x0C
    CallAt(c, R32(0x922928u), 0x006479A6);  // 006479A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006479A6 add esp, 0x04
    if (c.eax != 0) {  // 006479AB jz 0x006479BF
        W32(c.eax, 0x7F5BA0u);  // 006479AD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60DA30u);  // 006479B3 mov dword ptr [eax+0x04], 0x60DA30
        W32(c.eax + 0x8u, c.esi);  // 006479BA mov [eax+0x08], esi
        goto loc_006479C1;  // 006479BD jmp 0x006479C1
    }
    c.eax = 0u;  // 006479BF xor eax, eax
loc_006479C1:
    Push(c, 0x0u);  // 006479C1 push 0x00
    Push(c, c.eax);  // 006479C3 push eax
    Push(c, c.esi);  // 006479C4 push esi
    Push(c, 0x0u);  // 006479C5 push 0x00
    Push(c, 0x0u);  // 006479C7 push 0x00
    Push(c, 0x0u);  // 006479C9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006479D1);  // 006479CB call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006479D1 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006479D6 add esp, 0x18
    if (c.eax != 0) {  // 006479DB jz 0x006479E2
        c.eax = c.eax + 0x4u;  // 006479DD add eax, 0x04
        goto loc_006479E4;  // 006479E0 jmp 0x006479E4
    }
    c.eax = 0u;  // 006479E2 xor eax, eax
loc_006479E4:
    c.eax = R32(c.eax);  // 006479E4 mov eax, [eax]
    Push(c, 0xD7E78ABDu);  // 006479E6 push 0xD7E78ABD
    Push(c, c.eax);  // 006479EB push eax
    CallAt(c, R32(0x9221A4u), 0x006479F2);  // 006479EC call [0x009221A4]
    c.eax = R32(0x922EC0u);  // 006479F2 mov eax, [0x00922EC0]
    c.ebp = c.eax;  // 006479F7 mov ebp, eax
    W32(c.esp + 0x20u, c.eax);  // 006479F9 mov [esp+0x20], eax
    c.eax = R32(0x921F04u);  // 006479FD mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00647A02 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 00647A08 push ecx
    CallAt(c, R32(0x922214u), 0x00647A0F);  // 00647A09 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00647A0F add esp, 0x0C
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00647A12 or ebx, 0xFFFFFFFF
    if (c.eax == 0) goto loc_00647AA2;  // 00647A17 jz 0x00647AA2
    c.edx = R32(0x921F04u);  // 00647A1D mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00647A23 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00647A29 push eax
    CallAt(c, R32(0x922210u), 0x00647A30);  // 00647A2A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00647A30 add esp, 0x04
    if (c.eax == 0) goto loc_00647AA2;  // 00647A35 jz 0x00647AA2
    Push(c, 0x812890u);  // 00647A37 push 0x812890
    c.ecx = c.esp + 0x14u;  // 00647A3C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647A45);  // 00647A40 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00647A45 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 00647A4A mov eax, [eax+0x8B8]
    Push(c, 0x0u);  // 00647A50 push 0x00
    Push(c, 0x0u);  // 00647A52 push 0x00
    Push(c, 0x25635B90u);  // 00647A54 push 0x25635B90
    c.ecx = c.esp + 0x1Cu;  // 00647A59 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00647A5D push ecx
    Push(c, c.eax);  // 00647A5E push eax
    W32(c.esp + 0x38u, 0x0u);  // 00647A5F mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221E4u), 0x00647A6D);  // 00647A67 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00647A6D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647A70 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00647A74 mov ebp, eax
    W32(c.esp + 0x24u, c.ebx);  // 00647A76 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00647A7F);  // 00647A7A call 0x0011D640
    c.edx = R32(0x921F04u);  // 00647A7F mov edx, [0x00921F04]
    c.eax = 0x25635B90u;  // 00647A85 mov eax, 0x25635B90
    Push(c, c.eax);  // 00647A8A push eax
    Push(c, c.ecx);  // 00647A8B push ecx
    c.ecx = R32(c.edx + 0x8B8u);  // 00647A8C mov ecx, [edx+0x8B8]
    c.eax = c.esp;  // 00647A92 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00647A94 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00647A98 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00647A9F);  // 00647A9A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00647A9F add esp, 0x08
loc_00647AA2:
    Push(c, 0x81287Cu);  // 00647AA2 push 0x81287C
    c.ecx = c.esp + 0x14u;  // 00647AA7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647AB0);  // 00647AAB call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00647AB0 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00647AB6 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 00647ABC push 0x00
    Push(c, 0x0u);  // 00647ABE push 0x00
    Push(c, 0x25635B90u);  // 00647AC0 push 0x25635B90
    c.ecx = c.esp + 0x1Cu;  // 00647AC5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00647AC9 push ecx
    Push(c, c.eax);  // 00647ACA push eax
    W32(c.esp + 0x38u, 0x1u);  // 00647ACB mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221E4u), 0x00647AD9);  // 00647AD3 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00647AD9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647ADC lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00647AE0 mov edi, eax
    W32(c.esp + 0x24u, c.ebx);  // 00647AE2 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00647AEB);  // 00647AE6 call 0x0011D640
    c.edx = R32(0x921F04u);  // 00647AEB mov edx, [0x00921F04]
    c.eax = 0x25635B90u;  // 00647AF1 mov eax, 0x25635B90
    Push(c, c.eax);  // 00647AF6 push eax
    Push(c, c.ecx);  // 00647AF7 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 00647AF8 mov ecx, [edx+0x960]
    c.eax = c.esp;  // 00647AFE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00647B00 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00647B04 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00647B0B);  // 00647B06 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00647B0B add esp, 0x08
    Push(c, 0x812868u);  // 00647B0E push 0x812868
    c.ecx = c.esp + 0x14u;  // 00647B13 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647B1C);  // 00647B17 call 0x0011EB50
    Push(c, 0x0u);  // 00647B1C push 0x00
    Push(c, 0x0u);  // 00647B1E push 0x00
    Push(c, 0x0u);  // 00647B20 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00647B22 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00647B26 push 0xD786B4C
    Push(c, c.edx);  // 00647B2B push edx
    W32(c.esp + 0x38u, 0x2u);  // 00647B2C mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x00647B3A);  // 00647B34 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00647B3A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647B3D lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 00647B41 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00647B4A);  // 00647B45 call 0x0011D640
    Push(c, c.ecx);  // 00647B4A push ecx
    c.eax = c.esp;  // 00647B4B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00647B4D mov [esp+0x14], esp
    Push(c, c.ecx);  // 00647B51 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00647B52 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00647B55 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00647B57 mov [esp+0x18], esp
    W32(c.eax, 0x1u);  // 00647B5B mov dword ptr [eax], 0x01
    CallAt(c, 0x00613190, 0x00647B66);  // 00647B61 call 0x00613190
    Push(c, 0xAu);  // 00647B66 push 0x0A
    CallAt(c, 0x0011E540, 0x00647B6D);  // 00647B68 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 00647B6D add esp, 0x0C
    Push(c, 0x812860u);  // 00647B70 push 0x812860
    c.ecx = c.esp + 0x14u;  // 00647B75 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647B7E);  // 00647B79 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00647B7E mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x3u);  // 00647B84 mov dword ptr [esp+0x24], 0x03
    if (ua != 0) {  // 00647B8C jz 0x00647B93
        c.eax = c.eax + 0x6u;  // 00647B8E add eax, 0x06
        goto loc_00647B95;  // 00647B91 jmp 0x00647B95
    }
    c.eax = 0u;  // 00647B93 xor eax, eax
loc_00647B95:
    Push(c, 0x1u);  // 00647B95 push 0x01
    Push(c, 0x3F000000u);  // 00647B97 push 0x3F000000
    Push(c, 0x3F000000u);  // 00647B9C push 0x3F000000
    Push(c, 0x6BCC838Du);  // 00647BA1 push 0x6BCC838D
    Push(c, c.eax);  // 00647BA6 push eax
    CallAt(c, R32(0x922A30u), 0x00647BAD);  // 00647BA7 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00647BAD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647BB0 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00647BB4 mov esi, eax
    W32(c.esp + 0x24u, c.ebx);  // 00647BB6 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00647BBF);  // 00647BBA call 0x0011D640
    Push(c, 0x812854u);  // 00647BBF push 0x812854
    c.ecx = c.esp + 0x14u;  // 00647BC4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647BCD);  // 00647BC8 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00647BCD mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x4u);  // 00647BD3 mov dword ptr [esp+0x24], 0x04
    if (ua != 0) {  // 00647BDB jz 0x00647BE2
        c.eax = c.eax + 0x6u;  // 00647BDD add eax, 0x06
        goto loc_00647BE4;  // 00647BE0 jmp 0x00647BE4
    }
    c.eax = 0u;  // 00647BE2 xor eax, eax
loc_00647BE4:
    Push(c, 0x1u);  // 00647BE4 push 0x01
    Push(c, 0x3F000000u);  // 00647BE6 push 0x3F000000
    Push(c, 0x3F000000u);  // 00647BEB push 0x3F000000
    Push(c, 0x7990737Fu);  // 00647BF0 push 0x7990737F
    Push(c, c.eax);  // 00647BF5 push eax
    CallAt(c, R32(0x922A30u), 0x00647BFC);  // 00647BF6 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00647BFC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647BFF lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00647C03 mov ebx, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00647C05 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00647C12);  // 00647C0D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00647C12 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00647C19 jz 0x00647C20
        c.edx = c.eax + 0x4u;  // 00647C1B lea edx, [eax+0x04]
        goto loc_00647C22;  // 00647C1E jmp 0x00647C22
    }
    c.edx = 0u;  // 00647C20 xor edx, edx
loc_00647C22:
    Push(c, c.ecx);  // 00647C22 push ecx
    c.eax = c.esp;  // 00647C23 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00647C25 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00647C29 push ecx
    W32(c.eax, 0x0u);  // 00647C2A mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00647C30 mov eax, esp
    W32(c.eax, 0x0u);  // 00647C32 mov dword ptr [eax], 0x00
    W32(c.esp + 0x18u, c.esp);  // 00647C38 mov [esp+0x18], esp
    c.eax = 0x7990737Fu;  // 00647C3C mov eax, 0x7990737F
    Push(c, c.eax);  // 00647C41 push eax
    c.ecx = 0x6BCC838Du;  // 00647C42 mov ecx, 0x6BCC838D
    Push(c, c.ecx);  // 00647C47 push ecx
    Push(c, c.ecx);  // 00647C48 push ecx
    c.ecx = R32(c.edx);  // 00647C49 mov ecx, [edx]
    c.eax = c.esp;  // 00647C4B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00647C4D mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00647C51 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x00647C58);  // 00647C53 call 0x0011E650
    Push(c, c.ebp);  // 00647C58 push ebp
    CallAt(c, R32(0x9221ECu), 0x00647C5F);  // 00647C59 call [0x009221EC]
    Push(c, c.edi);  // 00647C5F push edi
    CallAt(c, R32(0x9221ECu), 0x00647C66);  // 00647C60 call [0x009221EC]
    Push(c, 0x0u);  // 00647C66 push 0x00
    Push(c, 0x70BF3904u);  // 00647C68 push 0x70BF3904
    Push(c, c.esi);  // 00647C6D push esi
    CallAt(c, R32(0x922A34u), 0x00647C74);  // 00647C6E call [0x00922A34]
    LoadSS(c, 0, R32(0x7E43E8u));  // 00647C74 movss xmm0, dword ptr [0x007E43E8]
    c.esi = R32(0x921F18u);  // 00647C7C mov esi, [0x00921F18]
    Push(c, 0x14u);  // 00647C82 push 0x14
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00647C84 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922928u), 0x00647C90);  // 00647C8A call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 00647C90 add esp, 0x2C
    if (c.eax != 0) {  // 00647C95 jz 0x00647CB4
        c.edx = R32(c.esp + 0x10u);  // 00647C97 mov edx, [esp+0x10]
        W32(c.eax, 0x7F8FA0u);  // 00647C9B mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x60DC80u);  // 00647CA1 mov dword ptr [eax+0x04], 0x60DC80
        W32(c.eax + 0x8u, c.esi);  // 00647CA8 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00647CAB mov byte ptr [eax+0x0C], 0x00
        W32(c.eax + 0x10u, c.edx);  // 00647CAF mov [eax+0x10], edx
        goto loc_00647CB6;  // 00647CB2 jmp 0x00647CB6
    }
    c.eax = 0u;  // 00647CB4 xor eax, eax
loc_00647CB6:
    Push(c, 0x0u);  // 00647CB6 push 0x00
    Push(c, c.eax);  // 00647CB8 push eax
    Push(c, c.esi);  // 00647CB9 push esi
    Push(c, 0x0u);  // 00647CBA push 0x00
    Push(c, 0x0u);  // 00647CBC push 0x00
    Push(c, 0x0u);  // 00647CBE push 0x00
    CallAt(c, R32(0x92216Cu), 0x00647CC6);  // 00647CC0 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00647CC6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00647CCB add esp, 0x18
    if (c.eax != 0) {  // 00647CD0 jz 0x00647CD7
        c.ecx = c.eax + 0x4u;  // 00647CD2 lea ecx, [eax+0x04]
        goto loc_00647CD9;  // 00647CD5 jmp 0x00647CD9
    }
    c.ecx = 0u;  // 00647CD7 xor ecx, ecx
loc_00647CD9:
    c.eax = 0x70BF3904u;  // 00647CD9 mov eax, 0x70BF3904
    Push(c, c.eax);  // 00647CDE push eax
    Push(c, c.ecx);  // 00647CDF push ecx
    c.ecx = R32(c.ecx);  // 00647CE0 mov ecx, [ecx]
    c.eax = c.esp;  // 00647CE2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00647CE4 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00647CE8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00647CEF);  // 00647CEA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00647CEF add esp, 0x08
    Push(c, 0x812848u);  // 00647CF2 push 0x812848
    c.ecx = c.esp + 0x14u;  // 00647CF7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647D00);  // 00647CFB call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00647D00 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x5u);  // 00647D06 mov dword ptr [esp+0x24], 0x05
    if (ua != 0) {  // 00647D0E jz 0x00647D15
        c.eax = c.eax + 0x6u;  // 00647D10 add eax, 0x06
        goto loc_00647D17;  // 00647D13 jmp 0x00647D17
    }
    c.eax = 0u;  // 00647D15 xor eax, eax
loc_00647D17:
    Push(c, 0x1u);  // 00647D17 push 0x01
    Push(c, 0x3F000000u);  // 00647D19 push 0x3F000000
    Push(c, 0x3F000000u);  // 00647D1E push 0x3F000000
    Push(c, 0x7990706Fu);  // 00647D23 push 0x7990706F
    Push(c, c.eax);  // 00647D28 push eax
    CallAt(c, R32(0x922A30u), 0x00647D2F);  // 00647D29 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00647D2F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647D32 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00647D36 mov ebp, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00647D38 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00647D45);  // 00647D40 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00647D45 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00647D4C jz 0x00647D53
        c.eax = c.eax + 0x4u;  // 00647D4E add eax, 0x04
        goto loc_00647D55;  // 00647D51 jmp 0x00647D55
    }
    c.eax = 0u;  // 00647D53 xor eax, eax
loc_00647D55:
    LoadSS(c, 0, R32(0x83EB20u));  // 00647D55 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00647D5D mov esi, [eax]
    Push(c, 0x14u);  // 00647D5F push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00647D61 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00647D6D);  // 00647D67 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00647D6D add esp, 0x04
    if (c.eax != 0) {  // 00647D72 jz 0x00647D91
        c.edx = R32(c.esp + 0x10u);  // 00647D74 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00647D78 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00647D7E mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00647D85 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00647D88 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00647D8B mov byte ptr [eax+0x10], 0x00
        goto loc_00647D93;  // 00647D8F jmp 0x00647D93
    }
    c.eax = 0u;  // 00647D91 xor eax, eax
loc_00647D93:
    Push(c, 0x0u);  // 00647D93 push 0x00
    Push(c, c.eax);  // 00647D95 push eax
    Push(c, c.esi);  // 00647D96 push esi
    Push(c, 0x0u);  // 00647D97 push 0x00
    Push(c, 0x0u);  // 00647D99 push 0x00
    Push(c, 0x0u);  // 00647D9B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00647DA3);  // 00647D9D call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00647DA3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00647DA8 add esp, 0x18
    if (c.eax != 0) {  // 00647DAD jz 0x00647DB4
        c.eax = c.eax + 0x4u;  // 00647DAF add eax, 0x04
        goto loc_00647DB6;  // 00647DB2 jmp 0x00647DB6
    }
    c.eax = 0u;  // 00647DB4 xor eax, eax
loc_00647DB6:
    c.eax = R32(c.eax);  // 00647DB6 mov eax, [eax]
    Push(c, 0xCA17A090u);  // 00647DB8 push 0xCA17A090
    Push(c, c.eax);  // 00647DBD push eax
    CallAt(c, R32(0x9221A4u), 0x00647DC4);  // 00647DBE call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00647DC4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00647DC9 add esp, 0x08
    if (c.eax != 0) {  // 00647DCE jz 0x00647DD5
        c.eax = c.eax + 0x4u;  // 00647DD0 add eax, 0x04
        goto loc_00647DD7;  // 00647DD3 jmp 0x00647DD7
    }
    c.eax = 0u;  // 00647DD5 xor eax, eax
loc_00647DD7:
    c.esi = R32(c.eax);  // 00647DD7 mov esi, [eax]
    Push(c, 0xCu);  // 00647DD9 push 0x0C
    CallAt(c, R32(0x922928u), 0x00647DE1);  // 00647DDB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00647DE1 add esp, 0x04
    if (c.eax != 0) {  // 00647DE6 jz 0x00647DFA
        W32(c.eax, 0x7F5BA0u);  // 00647DE8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60DCA0u);  // 00647DEE mov dword ptr [eax+0x04], 0x60DCA0
        W32(c.eax + 0x8u, c.esi);  // 00647DF5 mov [eax+0x08], esi
        goto loc_00647DFC;  // 00647DF8 jmp 0x00647DFC
    }
    c.eax = 0u;  // 00647DFA xor eax, eax
loc_00647DFC:
    Push(c, 0x0u);  // 00647DFC push 0x00
    Push(c, c.eax);  // 00647DFE push eax
    Push(c, c.esi);  // 00647DFF push esi
    Push(c, 0x0u);  // 00647E00 push 0x00
    Push(c, 0x0u);  // 00647E02 push 0x00
    Push(c, 0x0u);  // 00647E04 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00647E0C);  // 00647E06 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00647E0C mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00647E11 add esp, 0x18
    if (c.eax != 0) {  // 00647E16 jz 0x00647E1D
        c.eax = c.eax + 0x4u;  // 00647E18 add eax, 0x04
        goto loc_00647E1F;  // 00647E1B jmp 0x00647E1F
    }
    c.eax = 0u;  // 00647E1D xor eax, eax
loc_00647E1F:
    c.esi = R32(c.eax);  // 00647E1F mov esi, [eax]
    Push(c, 0xCu);  // 00647E21 push 0x0C
    CallAt(c, R32(0x922928u), 0x00647E29);  // 00647E23 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00647E29 add esp, 0x04
    if (c.eax != 0) {  // 00647E2E jz 0x00647E42
        W32(c.eax, 0x7F5BA0u);  // 00647E30 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x603DC0u);  // 00647E36 mov dword ptr [eax+0x04], 0x603DC0
        W32(c.eax + 0x8u, c.esi);  // 00647E3D mov [eax+0x08], esi
        goto loc_00647E44;  // 00647E40 jmp 0x00647E44
    }
    c.eax = 0u;  // 00647E42 xor eax, eax
loc_00647E44:
    Push(c, 0x0u);  // 00647E44 push 0x00
    Push(c, c.eax);  // 00647E46 push eax
    Push(c, c.esi);  // 00647E47 push esi
    Push(c, 0x0u);  // 00647E48 push 0x00
    Push(c, 0x0u);  // 00647E4A push 0x00
    Push(c, 0x0u);  // 00647E4C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00647E54);  // 00647E4E call [0x0092216C]
    Push(c, 0x0u);  // 00647E54 push 0x00
    Push(c, 0x17E7225Cu);  // 00647E56 push 0x17E7225C
    Push(c, c.ebx);  // 00647E5B push ebx
    CallAt(c, R32(0x922A34u), 0x00647E62);  // 00647E5C call [0x00922A34]
    c.eax = R32(0x921F04u);  // 00647E62 mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 00647E67 add esp, 0x24
    if (c.eax != 0) {  // 00647E6C jz 0x00647E73
        c.eax = c.eax + 0x4u;  // 00647E6E add eax, 0x04
        goto loc_00647E75;  // 00647E71 jmp 0x00647E75
    }
    c.eax = 0u;  // 00647E73 xor eax, eax
loc_00647E75:
    c.eax = R32(c.eax);  // 00647E75 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 00647E77 push 0x5DC0477D
    Push(c, c.eax);  // 00647E7C push eax
    CallAt(c, R32(0x9221A4u), 0x00647E83);  // 00647E7D call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00647E83 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00647E88 add esp, 0x08
    if (c.eax != 0) {  // 00647E8D jz 0x00647E94
        c.edx = c.eax + 0x4u;  // 00647E8F lea edx, [eax+0x04]
        goto loc_00647E96;  // 00647E92 jmp 0x00647E96
    }
    c.edx = 0u;  // 00647E94 xor edx, edx
loc_00647E96:
    Push(c, c.ecx);  // 00647E96 push ecx
    c.eax = c.esp;  // 00647E97 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00647E99 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00647E9D push ecx
    W32(c.eax, 0x0u);  // 00647E9E mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00647EA4 mov eax, esp
    W32(c.eax, 0x0u);  // 00647EA6 mov dword ptr [eax], 0x00
    W32(c.esp + 0x18u, c.esp);  // 00647EAC mov [esp+0x18], esp
    c.eax = 0x7990706Fu;  // 00647EB0 mov eax, 0x7990706F
    Push(c, c.eax);  // 00647EB5 push eax
    c.ecx = 0x17E7225Cu;  // 00647EB6 mov ecx, 0x17E7225C
    Push(c, c.ecx);  // 00647EBB push ecx
    Push(c, c.ecx);  // 00647EBC push ecx
    c.ecx = R32(c.edx);  // 00647EBD mov ecx, [edx]
    c.eax = c.esp;  // 00647EBF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00647EC1 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00647EC5 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x00647ECC);  // 00647EC7 call 0x0011E650
    c.eax = R32(0x921F04u);  // 00647ECC mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00647ED1 add esp, 0x14
    if (c.eax != 0) {  // 00647ED6 jz 0x00647EDD
        c.eax = c.eax + 0x4u;  // 00647ED8 add eax, 0x04
        goto loc_00647EDF;  // 00647EDB jmp 0x00647EDF
    }
    c.eax = 0u;  // 00647EDD xor eax, eax
loc_00647EDF:
    c.esi = R32(c.eax);  // 00647EDF mov esi, [eax]
    Push(c, 0xCu);  // 00647EE1 push 0x0C
    CallAt(c, R32(0x922928u), 0x00647EE9);  // 00647EE3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00647EE9 add esp, 0x04
    if (c.eax != 0) {  // 00647EEE jz 0x00647F02
        W32(c.eax, 0x7F5BA0u);  // 00647EF0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62A360u);  // 00647EF6 mov dword ptr [eax+0x04], 0x62A360
        W32(c.eax + 0x8u, c.esi);  // 00647EFD mov [eax+0x08], esi
        goto loc_00647F04;  // 00647F00 jmp 0x00647F04
    }
    c.eax = 0u;  // 00647F02 xor eax, eax
loc_00647F04:
    Push(c, 0x0u);  // 00647F04 push 0x00
    Push(c, c.eax);  // 00647F06 push eax
    Push(c, c.esi);  // 00647F07 push esi
    Push(c, 0x0u);  // 00647F08 push 0x00
    Push(c, 0x0u);  // 00647F0A push 0x00
    Push(c, 0x0u);  // 00647F0C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00647F14);  // 00647F0E call [0x0092216C]
    Push(c, 0x0u);  // 00647F14 push 0x00
    Push(c, 0x17E7214Cu);  // 00647F16 push 0x17E7214C
    Push(c, c.ebp);  // 00647F1B push ebp
    CallAt(c, R32(0x922A34u), 0x00647F22);  // 00647F1C call [0x00922A34]
    c.esp = c.esp + 0x24u;  // 00647F22 add esp, 0x24
    Push(c, 0x812840u);  // 00647F25 push 0x812840
    c.ecx = c.esp + 0x14u;  // 00647F2A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647F33);  // 00647F2E call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00647F33 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x6u);  // 00647F39 mov dword ptr [esp+0x24], 0x06
    if (ua != 0) {  // 00647F41 jz 0x00647F48
        c.eax = c.eax + 0x6u;  // 00647F43 add eax, 0x06
        goto loc_00647F4A;  // 00647F46 jmp 0x00647F4A
    }
    c.eax = 0u;  // 00647F48 xor eax, eax
loc_00647F4A:
    Push(c, 0x1u);  // 00647F4A push 0x01
    Push(c, 0x3F000000u);  // 00647F4C push 0x3F000000
    Push(c, 0x3F000000u);  // 00647F51 push 0x3F000000
    Push(c, 0x6BCC838Eu);  // 00647F56 push 0x6BCC838E
    Push(c, c.eax);  // 00647F5B push eax
    CallAt(c, R32(0x922A30u), 0x00647F62);  // 00647F5C call [0x00922A30]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00647F62 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00647F65 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00647F68 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00647F6C mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 00647F6E mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00647F77);  // 00647F72 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00647F77 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00647F7E jz 0x00647F85
        c.ecx = c.eax + 0x4u;  // 00647F80 lea ecx, [eax+0x04]
        goto loc_00647F87;  // 00647F83 jmp 0x00647F87
    }
    c.ecx = 0u;  // 00647F85 xor ecx, ecx
loc_00647F87:
    c.edx = R32(c.ecx);  // 00647F87 mov edx, [ecx]
    c.eax = 0x6BCC838Eu;  // 00647F89 mov eax, 0x6BCC838E
    Push(c, c.eax);  // 00647F8E push eax
    Push(c, c.ecx);  // 00647F8F push ecx
    c.eax = c.esp;  // 00647F90 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00647F92 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00647F96 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00647F9D);  // 00647F98 call 0x0011E570
    c.eax = R32(0x921F04u);  // 00647F9D mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00647FA2 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 00647FA8 push ecx
    CallAt(c, R32(0x922214u), 0x00647FAF);  // 00647FA9 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00647FAF add esp, 0x0C
    if (c.eax == 0) goto loc_00648041;  // 00647FB4 jz 0x00648041
    c.edx = R32(0x921F04u);  // 00647FBA mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00647FC0 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00647FC6 push eax
    CallAt(c, R32(0x922210u), 0x00647FCD);  // 00647FC7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00647FCD add esp, 0x04
    if (c.eax == 0) goto loc_00648041;  // 00647FD2 jz 0x00648041
    Push(c, 0x81282Cu);  // 00647FD4 push 0x81282C
    c.ecx = c.esp + 0x14u;  // 00647FD9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647FE2);  // 00647FDD call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00647FE2 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 00647FE7 mov eax, [eax+0x8B8]
    Push(c, 0x0u);  // 00647FED push 0x00
    Push(c, 0x0u);  // 00647FEF push 0x00
    Push(c, 0x25635B90u);  // 00647FF1 push 0x25635B90
    c.ecx = c.esp + 0x1Cu;  // 00647FF6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00647FFA push ecx
    Push(c, c.eax);  // 00647FFB push eax
    W32(c.esp + 0x38u, 0x7u);  // 00647FFC mov dword ptr [esp+0x38], 0x07
    CallAt(c, R32(0x9221E4u), 0x0064800A);  // 00648004 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0064800A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0064800D lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00648011 mov ebx, eax
    W32(c.esp + 0x24u, c.esi);  // 00648013 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0064801C);  // 00648017 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0064801C mov edx, [0x00921F04]
    c.eax = 0x25635B90u;  // 00648022 mov eax, 0x25635B90
    Push(c, c.eax);  // 00648027 push eax
    Push(c, c.ecx);  // 00648028 push ecx
    c.ecx = R32(c.edx + 0x8B8u);  // 00648029 mov ecx, [edx+0x8B8]
    c.eax = c.esp;  // 0064802F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00648031 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00648035 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0064803C);  // 00648037 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0064803C add esp, 0x08
    goto loc_00648045;  // 0064803F jmp 0x00648045
loc_00648041:
    c.ebx = R32(c.esp + 0x18u);  // 00648041 mov ebx, [esp+0x18]
loc_00648045:
    Push(c, 0x812818u);  // 00648045 push 0x812818
    c.ecx = c.esp + 0x14u;  // 0064804A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00648053);  // 0064804E call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00648053 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00648059 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 0064805F push 0x00
    Push(c, 0x0u);  // 00648061 push 0x00
    Push(c, 0x25635B90u);  // 00648063 push 0x25635B90
    c.ecx = c.esp + 0x1Cu;  // 00648068 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0064806C push ecx
    Push(c, c.eax);  // 0064806D push eax
    W32(c.esp + 0x38u, 0x8u);  // 0064806E mov dword ptr [esp+0x38], 0x08
    CallAt(c, R32(0x9221E4u), 0x0064807C);  // 00648076 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0064807C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0064807F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00648083 mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00648085 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00648092);  // 0064808D call 0x0011D640
    c.edx = R32(0x921F04u);  // 00648092 mov edx, [0x00921F04]
    c.eax = 0x25635B90u;  // 00648098 mov eax, 0x25635B90
    Push(c, c.eax);  // 0064809D push eax
    Push(c, c.ecx);  // 0064809E push ecx
    c.ecx = R32(c.edx + 0x960u);  // 0064809F mov ecx, [edx+0x960]
    c.eax = c.esp;  // 006480A5 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006480A7 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006480AB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006480B2);  // 006480AD call 0x0011E570
    c.edx = R32(0x921F04u);  // 006480B2 mov edx, [0x00921F04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x8E8u)));  // 006480B8 mov al, byte ptr [edx+0x8E8]
    c.esp = c.esp + 0x8u;  // 006480BE add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006480E1;  // 006480C3 jnz 0x006480E1
loc_006480C5:
    Push(c, 0x3F000000u);  // 006480C5 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006480CF);  // 006480CA call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006480CF mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8E8u)));  // 006480D4 mov cl, byte ptr [eax+0x8E8]
    c.esp = c.esp + 0x4u;  // 006480DA add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006480C5;  // 006480DF jz 0x006480C5
loc_006480E1:
    Push(c, c.ebp);  // 006480E1 push ebp
    CallAt(c, R32(0x922A38u), 0x006480E8);  // 006480E2 call [0x00922A38]
    Push(c, c.ebx);  // 006480E8 push ebx
    CallAt(c, R32(0x9221ECu), 0x006480EF);  // 006480E9 call [0x009221EC]
    Push(c, c.esi);  // 006480EF push esi
    CallAt(c, R32(0x9221ECu), 0x006480F6);  // 006480F0 call [0x009221EC]
    Push(c, 0x0u);  // 006480F6 push 0x00
    Push(c, 0x70BF3907u);  // 006480F8 push 0x70BF3907
    Push(c, c.edi);  // 006480FD push edi
    CallAt(c, R32(0x922A34u), 0x00648104);  // 006480FE call [0x00922A34]
    c.esp = c.esp + 0x18u;  // 00648104 add esp, 0x18
    Push(c, 0x812848u);  // 00648107 push 0x812848
    c.ecx = c.esp + 0x14u;  // 0064810C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00648115);  // 00648110 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00648115 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x9u);  // 0064811B mov dword ptr [esp+0x24], 0x09
    if (ua != 0) {  // 00648123 jz 0x0064812A
        c.eax = c.eax + 0x6u;  // 00648125 add eax, 0x06
        goto loc_0064812C;  // 00648128 jmp 0x0064812C
    }
    c.eax = 0u;  // 0064812A xor eax, eax
loc_0064812C:
    Push(c, 0x1u);  // 0064812C push 0x01
    Push(c, 0x3F000000u);  // 0064812E push 0x3F000000
    Push(c, 0x3F000000u);  // 00648133 push 0x3F000000
    Push(c, 0x7990706Fu);  // 00648138 push 0x7990706F
    Push(c, c.eax);  // 0064813D push eax
    CallAt(c, R32(0x922A30u), 0x00648144);  // 0064813E call [0x00922A30]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00648144 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00648147 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0064814A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0064814E mov edi, eax
    W32(c.esp + 0x24u, c.ebx);  // 00648150 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00648159);  // 00648154 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00648159 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00648160 jz 0x00648167
        c.edx = c.eax + 0x4u;  // 00648162 lea edx, [eax+0x04]
        goto loc_00648169;  // 00648165 jmp 0x00648169
    }
    c.edx = 0u;  // 00648167 xor edx, edx
loc_00648169:
    Push(c, c.ecx);  // 00648169 push ecx
    c.eax = c.esp;  // 0064816A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0064816C mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00648170 push ecx
    W32(c.eax, 0x0u);  // 00648171 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00648177 mov eax, esp
    W32(c.eax, 0x0u);  // 00648179 mov dword ptr [eax], 0x00
    W32(c.esp + 0x20u, c.esp);  // 0064817F mov [esp+0x20], esp
    c.eax = 0x7990706Fu;  // 00648183 mov eax, 0x7990706F
    Push(c, c.eax);  // 00648188 push eax
    c.ecx = 0x70BF3907u;  // 00648189 mov ecx, 0x70BF3907
    Push(c, c.ecx);  // 0064818E push ecx
    Push(c, c.ecx);  // 0064818F push ecx
    c.ecx = R32(c.edx);  // 00648190 mov ecx, [edx]
    c.eax = c.esp;  // 00648192 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00648194 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00648198 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x0064819F);  // 0064819A call 0x0011E650
    c.eax = R32(0x921F04u);  // 0064819F mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 006481A4 add esp, 0x14
    if (c.eax != 0) {  // 006481A9 jz 0x006481B0
        c.eax = c.eax + 0x4u;  // 006481AB add eax, 0x04
        goto loc_006481B2;  // 006481AE jmp 0x006481B2
    }
    c.eax = 0u;  // 006481B0 xor eax, eax
loc_006481B2:
    c.esi = R32(c.eax);  // 006481B2 mov esi, [eax]
    Push(c, 0xCu);  // 006481B4 push 0x0C
    CallAt(c, R32(0x922928u), 0x006481BC);  // 006481B6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006481BC add esp, 0x04
    if (c.eax != 0) {  // 006481C1 jz 0x006481D5
        W32(c.eax, 0x7F5BA0u);  // 006481C3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60DCD0u);  // 006481C9 mov dword ptr [eax+0x04], 0x60DCD0
        W32(c.eax + 0x8u, c.esi);  // 006481D0 mov [eax+0x08], esi
        goto loc_006481D7;  // 006481D3 jmp 0x006481D7
    }
    c.eax = 0u;  // 006481D5 xor eax, eax
loc_006481D7:
    Push(c, 0x0u);  // 006481D7 push 0x00
    Push(c, c.eax);  // 006481D9 push eax
    Push(c, c.esi);  // 006481DA push esi
    Push(c, 0x0u);  // 006481DB push 0x00
    Push(c, 0x0u);  // 006481DD push 0x00
    Push(c, 0x0u);  // 006481DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006481E7);  // 006481E1 call [0x0092216C]
    Push(c, 0x0u);  // 006481E7 push 0x00
    Push(c, 0x17E7214Cu);  // 006481E9 push 0x17E7214C
    Push(c, c.edi);  // 006481EE push edi
    CallAt(c, R32(0x922A34u), 0x006481F5);  // 006481EF call [0x00922A34]
    Push(c, 0x0u);  // 006481F5 push 0x00
    CallAt(c, 0x0011E540, 0x006481FC);  // 006481F7 call 0x0011E540
    Push(c, c.edi);  // 006481FC push edi
    CallAt(c, R32(0x922A38u), 0x00648203);  // 006481FD call [0x00922A38]
    c.eax = R32(0x921F04u);  // 00648203 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x890u)));  // 00648208 mov cl, byte ptr [eax+0x890]
    c.esp = c.esp + 0x2Cu;  // 0064820E add esp, 0x2C
    if ((c.ecx & 0xFF) != 0) goto loc_00648231;  // 00648213 jnz 0x00648231
loc_00648215:
    Push(c, 0x3F000000u);  // 00648215 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0064821F);  // 0064821A call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0064821F mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x890u)));  // 00648224 mov cl, byte ptr [eax+0x890]
    c.esp = c.esp + 0x4u;  // 0064822A add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00648215;  // 0064822F jz 0x00648215
loc_00648231:
    c.esi = R32(c.eax + 0x4u);  // 00648231 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00648234 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064823C);  // 00648236 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064823C add esp, 0x04
    if (c.eax != 0) {  // 00648241 jz 0x00648255
        W32(c.eax, 0x7F5BA0u);  // 00648243 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x607690u);  // 00648249 mov dword ptr [eax+0x04], 0x607690
        W32(c.eax + 0x8u, c.esi);  // 00648250 mov [eax+0x08], esi
        goto loc_00648257;  // 00648253 jmp 0x00648257
    }
    c.eax = 0u;  // 00648255 xor eax, eax
loc_00648257:
    Push(c, 0x0u);  // 00648257 push 0x00
    Push(c, c.eax);  // 00648259 push eax
    Push(c, c.esi);  // 0064825A push esi
    Push(c, 0x0u);  // 0064825B push 0x00
    Push(c, 0x0u);  // 0064825D push 0x00
    Push(c, 0x0u);  // 0064825F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648267);  // 00648261 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00648267 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064826C add esp, 0x18
    if (c.eax != 0) {  // 00648271 jz 0x00648278
        c.eax = c.eax + 0x4u;  // 00648273 add eax, 0x04
        goto loc_0064827A;  // 00648276 jmp 0x0064827A
    }
    c.eax = 0u;  // 00648278 xor eax, eax
loc_0064827A:
    c.esi = R32(c.eax);  // 0064827A mov esi, [eax]
    Push(c, 0xCu);  // 0064827C push 0x0C
    CallAt(c, R32(0x922928u), 0x00648284);  // 0064827E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648284 add esp, 0x04
    if (c.eax != 0) {  // 00648289 jz 0x0064829D
        W32(c.eax, 0x7F5BA0u);  // 0064828B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60D760u);  // 00648291 mov dword ptr [eax+0x04], 0x60D760
        W32(c.eax + 0x8u, c.esi);  // 00648298 mov [eax+0x08], esi
        goto loc_0064829F;  // 0064829B jmp 0x0064829F
    }
    c.eax = 0u;  // 0064829D xor eax, eax
loc_0064829F:
    Push(c, 0x0u);  // 0064829F push 0x00
    Push(c, c.eax);  // 006482A1 push eax
    Push(c, c.esi);  // 006482A2 push esi
    Push(c, 0x0u);  // 006482A3 push 0x00
    Push(c, 0x0u);  // 006482A5 push 0x00
    Push(c, 0x0u);  // 006482A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006482AF);  // 006482A9 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006482AF mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006482B4 add esp, 0x18
    if (c.eax != 0) {  // 006482B9 jz 0x006482C0
        c.eax = c.eax + 0x4u;  // 006482BB add eax, 0x04
        goto loc_006482C2;  // 006482BE jmp 0x006482C2
    }
    c.eax = 0u;  // 006482C0 xor eax, eax
loc_006482C2:
    c.esi = R32(c.eax);  // 006482C2 mov esi, [eax]
    Push(c, 0xCu);  // 006482C4 push 0x0C
    CallAt(c, R32(0x922928u), 0x006482CC);  // 006482C6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006482CC add esp, 0x04
    if (c.eax != 0) {  // 006482D1 jz 0x006482E5
        W32(c.eax, 0x7F5BA0u);  // 006482D3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6360E0u);  // 006482D9 mov dword ptr [eax+0x04], 0x6360E0
        W32(c.eax + 0x8u, c.esi);  // 006482E0 mov [eax+0x08], esi
        goto loc_006482E7;  // 006482E3 jmp 0x006482E7
    }
    c.eax = 0u;  // 006482E5 xor eax, eax
loc_006482E7:
    Push(c, 0x0u);  // 006482E7 push 0x00
    Push(c, c.eax);  // 006482E9 push eax
    Push(c, c.esi);  // 006482EA push esi
    Push(c, 0x0u);  // 006482EB push 0x00
    Push(c, 0x0u);  // 006482ED push 0x00
    Push(c, 0x0u);  // 006482EF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006482F7);  // 006482F1 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006482F7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006482FC add esp, 0x18
    if (c.eax != 0) {  // 00648301 jz 0x00648308
        c.eax = c.eax + 0x4u;  // 00648303 add eax, 0x04
        goto loc_0064830A;  // 00648306 jmp 0x0064830A
    }
    c.eax = 0u;  // 00648308 xor eax, eax
loc_0064830A:
    c.esi = R32(c.eax);  // 0064830A mov esi, [eax]
    Push(c, 0xCu);  // 0064830C push 0x0C
    CallAt(c, R32(0x922928u), 0x00648314);  // 0064830E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648314 add esp, 0x04
    if (c.eax != 0) {  // 00648319 jz 0x0064832D
        W32(c.eax, 0x7F5BA0u);  // 0064831B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60D3F0u);  // 00648321 mov dword ptr [eax+0x04], 0x60D3F0
        W32(c.eax + 0x8u, c.esi);  // 00648328 mov [eax+0x08], esi
        goto loc_0064832F;  // 0064832B jmp 0x0064832F
    }
    c.eax = 0u;  // 0064832D xor eax, eax
loc_0064832F:
    Push(c, 0x0u);  // 0064832F push 0x00
    Push(c, c.eax);  // 00648331 push eax
    Push(c, c.esi);  // 00648332 push esi
    Push(c, 0x0u);  // 00648333 push 0x00
    Push(c, 0x0u);  // 00648335 push 0x00
    Push(c, 0x0u);  // 00648337 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064833F);  // 00648339 call [0x0092216C]
    c.edx = R32(0x921F18u);  // 0064833F mov edx, [0x00921F18]
    Push(c, 0x1u);  // 00648345 push 0x01
    Push(c, c.edx);  // 00648347 push edx
    CallAt(c, R32(0x922820u), 0x0064834E);  // 00648348 call [0x00922820]
    c.eax = R32(0x921F18u);  // 0064834E mov eax, [0x00921F18]
    Push(c, 0x0u);  // 00648353 push 0x00
    Push(c, c.eax);  // 00648355 push eax
    CallAt(c, R32(0x922824u), 0x0064835C);  // 00648356 call [0x00922824]
    c.ecx = R32(0x921F18u);  // 0064835C mov ecx, [0x00921F18]
    Push(c, 0x0u);  // 00648362 push 0x00
    Push(c, c.ecx);  // 00648364 push ecx
    CallAt(c, R32(0x922828u), 0x0064836B);  // 00648365 call [0x00922828]
    Push(c, 0x0u);  // 0064836B push 0x00
    CallAt(c, 0x0011E540, 0x00648372);  // 0064836D call 0x0011E540
    c.edx = R32(0x921F18u);  // 00648372 mov edx, [0x00921F18]
    Push(c, 0x1u);  // 00648378 push 0x01
    Push(c, c.edx);  // 0064837A push edx
    CallAt(c, R32(0x922824u), 0x00648381);  // 0064837B call [0x00922824]
    c.eax = R32(0x921F18u);  // 00648381 mov eax, [0x00921F18]
    Push(c, 0x1u);  // 00648386 push 0x01
    Push(c, c.eax);  // 00648388 push eax
    CallAt(c, R32(0x922828u), 0x0064838F);  // 00648389 call [0x00922828]
    c.esp = c.esp + 0x40u;  // 0064838F add esp, 0x40
    c.eax = c.esp;  // 00648392 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00648394 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00648398 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00648399 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0064839C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0064839E mov [esp+0x20], esp
    W32(c.eax, 0x0u);  // 006483A2 mov dword ptr [eax], 0x00
    CallAt(c, 0x00613190, 0x006483AD);  // 006483A8 call 0x00613190
    c.eax = R32(0x921F04u);  // 006483AD mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006483B2 add esp, 0x08
    if (c.eax != 0) {  // 006483B7 jz 0x006483BE
        c.eax = c.eax + 0x4u;  // 006483B9 add eax, 0x04
        goto loc_006483C0;  // 006483BC jmp 0x006483C0
    }
    c.eax = 0u;  // 006483BE xor eax, eax
loc_006483C0:
    c.eax = R32(c.eax);  // 006483C0 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 006483C2 push 0xD52CC6B7
    Push(c, c.eax);  // 006483C7 push eax
    CallAt(c, R32(0x9221A4u), 0x006483CE);  // 006483C8 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 006483CE mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006483D3 add esp, 0x08
    if (c.eax != 0) {  // 006483D8 jz 0x006483DF
        c.eax = c.eax + 0x4u;  // 006483DA add eax, 0x04
        goto loc_006483E1;  // 006483DD jmp 0x006483E1
    }
    c.eax = 0u;  // 006483DF xor eax, eax
loc_006483E1:
    c.eax = R32(c.eax);  // 006483E1 mov eax, [eax]
    Push(c, 0x387E0273u);  // 006483E3 push 0x387E0273
    Push(c, c.eax);  // 006483E8 push eax
    CallAt(c, R32(0x9221A4u), 0x006483EF);  // 006483E9 call [0x009221A4]
    c.esi = R32(0x921F04u);  // 006483EF mov esi, [0x00921F04]
    c.ecx = c.esp + 0x20u;  // 006483F5 lea ecx, [esp+0x20]
    Push(c, 0x7F64F4u);  // 006483F9 push 0x7F64F4
    Push(c, c.ecx);  // 006483FE push ecx
    c.esi = c.esi + 0x8B8u;  // 006483FF add esi, 0x8B8
    CallAt(c, 0x0011D890, 0x0064840A);  // 00648405 call 0x0011D890
    c.eax = R32(c.eax);  // 0064840A mov eax, [eax]
    c.esi = R32(c.esi);  // 0064840C mov esi, [esi]
    Push(c, c.eax);  // 0064840E push eax
    Push(c, c.esi);  // 0064840F push esi
    CallAt(c, R32(0x9221A4u), 0x00648416);  // 00648410 call [0x009221A4]
    CallAt(c, R32(0x922A3Cu), 0x0064841C);  // 00648416 call [0x00922A3C]
    Push(c, 0x1u);  // 0064841C push 0x01
    CallAt(c, R32(0x9228E4u), 0x00648424);  // 0064841E call [0x009228E4]
    c.eax = R32(0x921F04u);  // 00648424 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 00648429 add esp, 0x1C
    if (c.eax != 0) {  // 0064842E jz 0x00648435
        c.esi = c.eax + 0x4u;  // 00648430 lea esi, [eax+0x04]
        goto loc_00648437;  // 00648433 jmp 0x00648437
    }
    c.esi = 0u;  // 00648435 xor esi, esi
loc_00648437:
    Push(c, c.ecx);  // 00648437 push ecx
    c.ecx = c.esp;  // 00648438 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0064843A mov [esp+0x1C], esp
    Push(c, 0x836830u);  // 0064843E push 0x836830
    CallAt(c, 0x0011EB50, 0x00648448);  // 00648443 call 0x0011EB50
    c.edx = R32(c.esi);  // 00648448 mov edx, [esi]
    Push(c, c.ecx);  // 0064844A push ecx
    c.eax = c.esp;  // 0064844B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0064844D mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00648451 mov [eax], edx
    CallAt(c, 0x00607600, 0x00648458);  // 00648453 call 0x00607600
    c.eax = R32(0x921F04u);  // 00648458 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064845D add esp, 0x08
    if (c.eax != 0) {  // 00648462 jz 0x00648469
        c.eax = c.eax + 0x4u;  // 00648464 add eax, 0x04
        goto loc_0064846B;  // 00648467 jmp 0x0064846B
    }
    c.eax = 0u;  // 00648469 xor eax, eax
loc_0064846B:
    c.esi = R32(c.eax);  // 0064846B mov esi, [eax]
    Push(c, 0xCu);  // 0064846D push 0x0C
    CallAt(c, R32(0x922928u), 0x00648475);  // 0064846F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648475 add esp, 0x04
    if (c.eax != 0) {  // 0064847A jz 0x0064848E
        W32(c.eax, 0x7F5BA0u);  // 0064847C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x644400u);  // 00648482 mov dword ptr [eax+0x04], 0x644400
        W32(c.eax + 0x8u, c.esi);  // 00648489 mov [eax+0x08], esi
        goto loc_00648490;  // 0064848C jmp 0x00648490
    }
    c.eax = 0u;  // 0064848E xor eax, eax
loc_00648490:
    Push(c, 0x0u);  // 00648490 push 0x00
    Push(c, c.eax);  // 00648492 push eax
    Push(c, c.esi);  // 00648493 push esi
    Push(c, 0x0u);  // 00648494 push 0x00
    Push(c, 0x0u);  // 00648496 push 0x00
    Push(c, 0x0u);  // 00648498 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006484A0);  // 0064849A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006484A0 add esp, 0x18
    Push(c, 0x7F5914u);  // 006484A3 push 0x7F5914
    c.ecx = c.esp + 0x18u;  // 006484A8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006484B1);  // 006484AC call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006484B1 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 006484B6 mov eax, [eax+0x854]
    Push(c, 0x0u);  // 006484BC push 0x00
    Push(c, 0x0u);  // 006484BE push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006484C0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006484C4 push ecx
    Push(c, c.eax);  // 006484C5 push eax
    W32(c.esp + 0x34u, 0xAu);  // 006484C6 mov dword ptr [esp+0x34], 0x0A
    CallAt(c, R32(0x92220Cu), 0x006484D4);  // 006484CE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006484D4 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006484D7 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebx);  // 006484DB mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x006484E4);  // 006484DF call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006484E4 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 006484E8 pop edi
    c.esi = Pop(c);  // 006484E9 pop esi
    c.ebp = Pop(c);  // 006484EA pop ebp
    W32(c.fs_base, c.ecx);  // 006484EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006484F2 pop ebx
    c.esp = c.esp + 0x18u;  // 006484F3 add esp, 0x18
    return Ret(c);  // 006484F6 ret
}

// BroLvl_piano_lupo_Ev8Bunkers_WaitTillLoop_64F000 (0064F000): a piece of BroLvl_piano_lupo_Ev8Bunkers (+0x2B0); the texts jeep ride over, tag_driver; calls Scr_EndOnString, ScrField_hc17829fb_IsDefined_PIANLUPO, BroLvl_pianlupo_SetKeyField_BEE60, ScrField_drive_state_PIANLUPO, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill, HashMap_Index_PROLOGUE_13, ScrIface_GetVec3_620, ScrIface_GetVec3_61C; the script interface's 0x922214, 0x9221A0, 0x92219C, 0x922620, 0x92261C, 0x9224C0, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_piano_lupo_Ev8Bunkers_WaitTillLoop_64F000(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0064F000 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0064F006 push 0xFFFFFFFF
    Push(c, 0x357D10u);  // 0064F008 push 0x357D10
    Push(c, c.eax);  // 0064F00D push eax
    c.eax = R32(0x921F04u);  // 0064F00E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0064F013 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x80u;  // 0064F01A sub esp, 0x80
    ua = c.eax;
    Push(c, c.ebx);  // 0064F022 push ebx
    Push(c, c.ebp);  // 0064F023 push ebp
    Push(c, c.esi);  // 0064F024 push esi
    Push(c, c.edi);  // 0064F025 push edi
    if (ua != 0) {  // 0064F026 jz 0x0064F02D
        c.eax = c.eax + 0x4u;  // 0064F028 add eax, 0x04
        goto loc_0064F02F;  // 0064F02B jmp 0x0064F02F
    }
    c.eax = 0u;  // 0064F02D xor eax, eax
loc_0064F02F:
    c.eax = R32(c.eax);  // 0064F02F mov eax, [eax]
    Push(c, 0x810118u);  // 0064F031 push 0x810118
    Push(c, c.ecx);  // 0064F036 push ecx
    c.ecx = c.esp;  // 0064F037 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0064F039 mov [esp+0x34], esp
    W32(c.ecx, c.eax);  // 0064F03D mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0064F044);  // 0064F03F call 0x0011D930
    c.ebp = R32(c.esp + 0xACu);  // 0064F044 mov ebp, [esp+0xAC]
    Push(c, c.ebp);  // 0064F04B push ebp
    CallAt(c, R32(0x922214u), 0x0064F052);  // 0064F04C call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0064F052 add esp, 0x0C
    if (c.eax == 0) goto loc_0064FAC5;  // 0064F057 jz 0x0064FAC5
    c.ebx = R32(c.esp + 0xA8u);  // 0064F05D mov ebx, [esp+0xA8]
    if (c.ebx == R32(0x922EC0u)) goto loc_0064FAC5;  // 0064F06A jz 0x0064FAC5
    c.edi = R32(c.esp + 0xA0u);  // 0064F070 mov edi, [esp+0xA0]
    Push(c, c.ecx);  // 0064F077 push ecx
    c.eax = c.esp;  // 0064F078 mov eax, esp
    c.esi = c.esp + 0x17u;  // 0064F07A lea esi, [esp+0x17]
    W32(c.esp + 0x30u, c.esp);  // 0064F07E mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0064F082 mov [eax], edi
    CallAt(c, 0x00612390, 0x0064F089);  // 0064F084 call 0x00612390
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0064F089 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0064F08B add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0064F090 jz 0x0064F0AC
        Push(c, c.ecx);  // 0064F092 push ecx
        c.eax = c.esp;  // 0064F093 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 0064F095 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 0064F099 mov [eax], edi
        CallAt(c, 0x00612350, 0x0064F0A0);  // 0064F09B call 0x00612350
        c.eax = R32(c.eax);  // 0064F0A0 mov eax, [eax]
        Push(c, c.eax);  // 0064F0A2 push eax
        CallAt(c, R32(0x9221A0u), 0x0064F0A9);  // 0064F0A3 call [0x009221A0]
        c.esp = c.esp + 0x8u;  // 0064F0A9 add esp, 0x08
    }
    Push(c, c.ecx);  // 0064F0AC push ecx
    c.eax = c.esp;  // 0064F0AD mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0064F0AF mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0064F0B3 mov [eax], edi
    CallAt(c, 0x00612350, 0x0064F0BA);  // 0064F0B5 call 0x00612350
    c.eax = R32(c.eax);  // 0064F0BA mov eax, [eax]
    Push(c, c.eax);  // 0064F0BC push eax
    CallAt(c, R32(0x9221A0u), 0x0064F0C3);  // 0064F0BD call [0x009221A0]
    c.esp = c.esp + 0x4u;  // 0064F0C3 add esp, 0x04
    c.eax = c.esp;  // 0064F0C6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0064F0C8 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0064F0CC mov [eax], edi
    CallAt(c, 0x00612350, 0x0064F0D3);  // 0064F0CE call 0x00612350
    c.esi = c.eax;  // 0064F0D3 mov esi, eax
    CallAt(c, R32(0x92219Cu), 0x0064F0DB);  // 0064F0D5 call [0x0092219C]
    W32(c.esi, c.eax);  // 0064F0DB mov [esi], eax
    c.eax = c.esp;  // 0064F0DD mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0064F0DF mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0064F0E3 mov [eax], edi
    CallAt(c, 0x006121C0, 0x0064F0EA);  // 0064F0E5 call 0x006121C0
    c.esp = c.esp + 0x4u;  // 0064F0EA add esp, 0x04
    W32(c.eax, c.ebx);  // 0064F0ED mov [eax], ebx
loc_0064F0F0:
    Push(c, c.edi);  // 0064F0F0 push edi
    CallAt(c, 0x0011DB20, 0x0064F0F6);  // 0064F0F1 call 0x0011DB20
    c.esi = c.eax;  // 0064F0F6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0064F0F8 add esp, 0x04
    if (c.esi == 0) {  // 0064F0FD jnz 0x0064F104
        c.esi = 0x922E94u;  // 0064F0FF mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064F104 push 0xF895A04C
    c.ecx = c.esi;  // 0064F109 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064F110);  // 0064F10B call 0x0011DB70
    if (c.eax == 0) {  // 0064F112 jnz 0x0064F126
        c.eax = R32(0x922EC0u);  // 0064F114 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064F119 push eax
        Push(c, 0xF895A04Cu);  // 0064F11A push 0xF895A04C
        c.ecx = c.esi;  // 0064F11F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0064F126);  // 0064F121 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 0064F129 jnz 0x0064F2E5
        Push(c, 0x7F5C28u);  // 0064F12F push 0x7F5C28
        c.ecx = c.esp + 0x20u;  // 0064F134 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0064F13D);  // 0064F138 call 0x0011EB50
        Push(c, 0x7F5C28u);  // 0064F13D push 0x7F5C28
        c.ecx = c.esp + 0x1Cu;  // 0064F142 lea ecx, [esp+0x1C]
        W32(c.esp + 0x9Cu, 0x0u);  // 0064F146 mov dword ptr [esp+0x9C], 0x00
        CallAt(c, 0x0011EB50, 0x0064F156);  // 0064F151 call 0x0011EB50
        c.ecx = c.esp + 0x28u;  // 0064F156 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0064F15A push ecx
        c.ecx = c.esp + 0xA4u;  // 0064F15B lea ecx, [esp+0xA4]
        W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 0064F162 mov byte ptr [esp+0x9C], 0x01
        CallAt(c, 0x0011A170, 0x0064F16F);  // 0064F16A call 0x0011A170
        Push(c, c.eax);  // 0064F16F push eax
        c.edx = c.esp + 0x30u;  // 0064F170 lea edx, [esp+0x30]
        c.ebx = 0x671D0A9Bu;  // 0064F174 mov ebx, 0x671D0A9B
        Push(c, c.edx);  // 0064F179 push edx
        W8(c.esp + 0xA0u, uint8_t(0x2u));  // 0064F17A mov byte ptr [esp+0xA0], 0x02
        W32(c.esp + 0x2Cu, c.ebx);  // 0064F182 mov [esp+0x2C], ebx
        CallAt(c, 0x0011D8B0, 0x0064F18B);  // 0064F186 call 0x0011D8B0
        c.ecx = R32(0x921F04u);  // 0064F18B mov ecx, [0x00921F04]
        c.esp = c.esp + 0x8u;  // 0064F191 add esp, 0x08
        Push(c, c.eax);  // 0064F194 push eax
        c.ecx = c.ecx + 0x19Cu;  // 0064F195 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0064F1A0);  // 0064F19B call 0x004641E0
        c.esi = c.eax;  // 0064F1A0 mov esi, eax
        c.eax = c.esp + 0x24u;  // 0064F1A2 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0064F1A6 push eax
        c.ecx = c.esp + 0x18u;  // 0064F1A7 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0064F1AB push ecx
        c.ecx = c.esi;  // 0064F1AC mov ecx, esi
        CallAt(c, 0x0045E6D0, 0x0064F1B3);  // 0064F1AE call 0x0045E6D0
        c.ecx = R32(c.esi + 0x8u);  // 0064F1B3 mov ecx, [esi+0x08]
        c.eax = R32(c.esp + 0x14u);  // 0064F1B6 mov eax, [esp+0x14]
        if (c.eax == c.ecx) {  // 0064F1BC jnz 0x0064F1E1
            c.edx = c.esp + 0x38u;  // 0064F1BE lea edx, [esp+0x38]
            Push(c, c.edx);  // 0064F1C2 push edx
            c.eax = c.esp + 0x44u;  // 0064F1C3 lea eax, [esp+0x44]
            Push(c, c.eax);  // 0064F1C7 push eax
            c.ecx = c.esi;  // 0064F1C8 mov ecx, esi
            W32(c.esp + 0x40u, c.ebx);  // 0064F1CA mov [esp+0x40], ebx
            W32(c.esp + 0x44u, 0x0u);  // 0064F1CE mov dword ptr [esp+0x44], 0x00
            CallAt(c, 0x004608A0, 0x0064F1DB);  // 0064F1D6 call 0x004608A0
            c.eax = R32(c.eax);  // 0064F1DB mov eax, [eax]
            W32(c.esp + 0x14u, c.eax);  // 0064F1DD mov [esp+0x14], eax
        }
        LoadSS(c, 0, R32(0x922EB8u));  // 0064F1E1 movss xmm0, dword ptr [0x00922EB8]
        c.esi = R32(c.eax + 0xCu);  // 0064F1E9 mov esi, [eax+0x0C]
        c.ecx = c.esp + 0x1Cu;  // 0064F1EC lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0064F1F0 push ecx
        c.edx = c.esp + 0x4Cu;  // 0064F1F1 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0064F1F5 push edx
        Push(c, c.ebp);  // 0064F1F6 push ebp
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0064F1F7 movss [esp+0x54], xmm0
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0064F1FD movss [esp+0x58], xmm0
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0064F203 movss [esp+0x5C], xmm0
        CallAt(c, R32(0x922620u), 0x0064F20F);  // 0064F209 call [0x00922620]
        c.eax = R32(c.esp + 0x54u);  // 0064F20F mov eax, [esp+0x54]
        c.ecx = R32(c.esp + 0x58u);  // 0064F213 mov ecx, [esp+0x58]
        LoadSS(c, 0, R32(0x922EB8u));  // 0064F217 movss xmm0, dword ptr [0x00922EB8]
        c.edx = R32(c.esp + 0x5Cu);  // 0064F21F mov edx, [esp+0x5C]
        W32(c.esp + 0x6Cu, c.eax);  // 0064F223 mov [esp+0x6C], eax
        c.eax = c.esp + 0x24u;  // 0064F227 lea eax, [esp+0x24]
        W32(c.esp + 0x70u, c.ecx);  // 0064F22B mov [esp+0x70], ecx
        Push(c, c.eax);  // 0064F22F push eax
        c.ecx = c.esp + 0x64u;  // 0064F230 lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 0064F234 push ecx
        Push(c, c.ebp);  // 0064F235 push ebp
        W32(c.esp + 0x80u, c.edx);  // 0064F236 mov [esp+0x80], edx
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0064F23D movss [esp+0x6C], xmm0
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0064F243 movss [esp+0x70], xmm0
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0064F249 movss [esp+0x74], xmm0
        CallAt(c, R32(0x92261Cu), 0x0064F255);  // 0064F24F call [0x0092261C]
        c.edx = R32(c.esp + 0x6Cu);  // 0064F255 mov edx, [esp+0x6C]
        c.eax = R32(c.esp + 0x70u);  // 0064F259 mov eax, [esp+0x70]
        c.ecx = R32(c.esp + 0x74u);  // 0064F25D mov ecx, [esp+0x74]
        Push(c, c.esi);  // 0064F261 push esi
        W32(c.esp + 0x88u, c.edx);  // 0064F262 mov [esp+0x88], edx
        c.edx = c.esp + 0x7Cu;  // 0064F269 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 0064F26D push edx
        W32(c.esp + 0x90u, c.eax);  // 0064F26E mov [esp+0x90], eax
        c.eax = c.esp + 0x8Cu;  // 0064F275 lea eax, [esp+0x8C]
        Push(c, c.eax);  // 0064F27C push eax
        Push(c, 0x54E3B2B6u);  // 0064F27D push 0x54E3B2B6
        Push(c, c.edi);  // 0064F282 push edi
        W32(c.esp + 0xA0u, c.ecx);  // 0064F283 mov [esp+0xA0], ecx
        CallAt(c, R32(0x9224C0u), 0x0064F290);  // 0064F28A call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0064F290 add esp, 0x2C
        c.ecx = c.esp + 0x28u;  // 0064F293 lea ecx, [esp+0x28]
        W8(c.esp + 0x98u, uint8_t(0x1u));  // 0064F297 mov byte ptr [esp+0x98], 0x01
        CallAt(c, 0x0011D640, 0x0064F2A4);  // 0064F29F call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 0064F2A4 lea ecx, [esp+0x18]
        W8(c.esp + 0x98u, uint8_t(0x0u));  // 0064F2A8 mov byte ptr [esp+0x98], 0x00
        CallAt(c, 0x0011D640, 0x0064F2B5);  // 0064F2B0 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0064F2B5 lea ecx, [esp+0x1C]
        W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 0064F2B9 mov dword ptr [esp+0x98], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0064F2C9);  // 0064F2C4 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0064F2C9 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0064F2CE push eax
        Push(c, c.ecx);  // 0064F2CF push ecx
        c.eax = c.esp;  // 0064F2D0 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0064F2D2 mov [esp+0x3C], esp
        W32(c.eax, c.edi);  // 0064F2D6 mov [eax], edi
        CallAt(c, 0x0011E570, 0x0064F2DD);  // 0064F2D8 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0064F2DD add esp, 0x08
        goto loc_0064F0F0;  // 0064F2E0 jmp 0x0064F0F0
    }
    c.ebx = 0x3u;  // 0064F2E5 mov ebx, 0x03
    c.ebx = c.ebx;  // 0064F2EA lea ebx, [ebx]
loc_0064F2F0:
    Push(c, c.edi);  // 0064F2F0 push edi
    CallAt(c, 0x0011DB20, 0x0064F2F6);  // 0064F2F1 call 0x0011DB20
    c.esi = c.eax;  // 0064F2F6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0064F2F8 add esp, 0x04
    if (c.esi == 0) {  // 0064F2FD jnz 0x0064F304
        c.esi = 0x922E94u;  // 0064F2FF mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064F304 push 0xF895A04C
    c.ecx = c.esi;  // 0064F309 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064F310);  // 0064F30B call 0x0011DB70
    if (c.eax == 0) {  // 0064F312 jnz 0x0064F326
        c.eax = R32(0x922EC0u);  // 0064F314 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064F319 push eax
        Push(c, 0xF895A04Cu);  // 0064F31A push 0xF895A04C
        c.ecx = c.esi;  // 0064F31F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0064F326);  // 0064F321 call 0x0011EA10
    }
    if (R32(c.eax) == 0x1u) goto loc_0064F3A4;  // 0064F329 jz 0x0064F3A4
    Push(c, c.edi);  // 0064F32B push edi
    CallAt(c, 0x0011DB20, 0x0064F331);  // 0064F32C call 0x0011DB20
    c.esi = c.eax;  // 0064F331 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0064F333 add esp, 0x04
    if (c.esi == 0) {  // 0064F338 jnz 0x0064F33F
        c.esi = 0x922E94u;  // 0064F33A mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064F33F push 0xF895A04C
    c.ecx = c.esi;  // 0064F344 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064F34B);  // 0064F346 call 0x0011DB70
    if (c.eax == 0) {  // 0064F34D jnz 0x0064F361
        c.eax = R32(0x922EC0u);  // 0064F34F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064F354 push eax
        Push(c, 0xF895A04Cu);  // 0064F355 push 0xF895A04C
        c.ecx = c.esi;  // 0064F35A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0064F361);  // 0064F35C call 0x0011EA10
    }
    if (R32(c.eax) == 0x2u) goto loc_0064F3A4;  // 0064F364 jz 0x0064F3A4
    Push(c, c.edi);  // 0064F366 push edi
    CallAt(c, 0x0011DB20, 0x0064F36C);  // 0064F367 call 0x0011DB20
    c.esi = c.eax;  // 0064F36C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0064F36E add esp, 0x04
    if (c.esi == 0) {  // 0064F373 jnz 0x0064F37A
        c.esi = 0x922E94u;  // 0064F375 mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064F37A push 0xF895A04C
    c.ecx = c.esi;  // 0064F37F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064F386);  // 0064F381 call 0x0011DB70
    if (c.eax == 0) {  // 0064F388 jnz 0x0064F39C
        c.eax = R32(0x922EC0u);  // 0064F38A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064F38F push eax
        Push(c, 0xF895A04Cu);  // 0064F390 push 0xF895A04C
        c.ecx = c.esi;  // 0064F395 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0064F39C);  // 0064F397 call 0x0011EA10
    }
    if (R32(c.eax) != c.ebx) goto loc_0064F558;  // 0064F39E jnz 0x0064F558
loc_0064F3A4:
    Push(c, 0x7F5C28u);  // 0064F3A4 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 0064F3A9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064F3B2);  // 0064F3AD call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0064F3B2 push 0x7F5C28
    c.ecx = c.esp + 0x1Cu;  // 0064F3B7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x9Cu, c.ebx);  // 0064F3BB mov [esp+0x9C], ebx
    CallAt(c, 0x0011EB50, 0x0064F3C7);  // 0064F3C2 call 0x0011EB50
    c.ecx = c.esp + 0x2Cu;  // 0064F3C7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064F3CB push ecx
    c.ecx = c.esp + 0xA4u;  // 0064F3CC lea ecx, [esp+0xA4]
    W8(c.esp + 0x9Cu, uint8_t(0x4u));  // 0064F3D3 mov byte ptr [esp+0x9C], 0x04
    CallAt(c, 0x0011A170, 0x0064F3E0);  // 0064F3DB call 0x0011A170
    Push(c, c.eax);  // 0064F3E0 push eax
    c.edx = c.esp + 0x38u;  // 0064F3E1 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0064F3E5 push edx
    W8(c.esp + 0xA0u, uint8_t(0x5u));  // 0064F3E6 mov byte ptr [esp+0xA0], 0x05
    W32(c.esp + 0x30u, 0x671D0A9Bu);  // 0064F3EE mov dword ptr [esp+0x30], 0x671D0A9B
    CallAt(c, 0x0011D8B0, 0x0064F3FB);  // 0064F3F6 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064F3FB mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064F401 add esp, 0x08
    Push(c, c.eax);  // 0064F404 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064F405 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064F410);  // 0064F40B call 0x004641E0
    c.esi = c.eax;  // 0064F410 mov esi, eax
    c.eax = c.esp + 0x28u;  // 0064F412 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0064F416 push eax
    c.ecx = c.esp + 0x20u;  // 0064F417 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0064F41B push ecx
    c.ecx = c.esi;  // 0064F41C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0064F423);  // 0064F41E call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0064F423 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0064F426 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 0064F42C jnz 0x0064F455
        c.edx = c.esp + 0x38u;  // 0064F42E lea edx, [esp+0x38]
        Push(c, c.edx);  // 0064F432 push edx
        c.eax = c.esp + 0x44u;  // 0064F433 lea eax, [esp+0x44]
        Push(c, c.eax);  // 0064F437 push eax
        c.ecx = c.esi;  // 0064F438 mov ecx, esi
        W32(c.esp + 0x40u, 0x671D0A9Bu);  // 0064F43A mov dword ptr [esp+0x40], 0x671D0A9B
        W32(c.esp + 0x44u, 0x0u);  // 0064F442 mov dword ptr [esp+0x44], 0x00
        CallAt(c, 0x004608A0, 0x0064F44F);  // 0064F44A call 0x004608A0
        c.eax = R32(c.eax);  // 0064F44F mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 0064F451 mov [esp+0x1C], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0064F455 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.eax + 0xCu);  // 0064F45D mov esi, [eax+0x0C]
    c.ecx = c.esp + 0x14u;  // 0064F460 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064F464 push ecx
    c.edx = c.esp + 0x58u;  // 0064F465 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0064F469 push edx
    Push(c, c.ebp);  // 0064F46A push ebp
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064F46B movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0064F471 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0064F477 movss [esp+0x68], xmm0
    CallAt(c, R32(0x922620u), 0x0064F483);  // 0064F47D call [0x00922620]
    c.eax = R32(c.esp + 0x60u);  // 0064F483 mov eax, [esp+0x60]
    c.ecx = R32(c.esp + 0x64u);  // 0064F487 mov ecx, [esp+0x64]
    LoadSS(c, 0, R32(0x922EB8u));  // 0064F48B movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x68u);  // 0064F493 mov edx, [esp+0x68]
    W32(c.esp + 0x78u, c.eax);  // 0064F497 mov [esp+0x78], eax
    c.eax = c.esp + 0x24u;  // 0064F49B lea eax, [esp+0x24]
    W32(c.esp + 0x7Cu, c.ecx);  // 0064F49F mov [esp+0x7C], ecx
    Push(c, c.eax);  // 0064F4A3 push eax
    c.ecx = c.esp + 0x58u;  // 0064F4A4 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064F4A8 push ecx
    Push(c, c.ebp);  // 0064F4A9 push ebp
    W32(c.esp + 0x8Cu, c.edx);  // 0064F4AA mov [esp+0x8C], edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064F4B1 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0064F4B7 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0064F4BD movss [esp+0x68], xmm0
    CallAt(c, R32(0x92261Cu), 0x0064F4C9);  // 0064F4C3 call [0x0092261C]
    c.edx = R32(c.esp + 0x60u);  // 0064F4C9 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 0064F4CD mov eax, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 0064F4D1 mov ecx, [esp+0x68]
    Push(c, c.esi);  // 0064F4D5 push esi
    W32(c.esp + 0x7Cu, c.edx);  // 0064F4D6 mov [esp+0x7C], edx
    c.edx = c.esp + 0x88u;  // 0064F4DA lea edx, [esp+0x88]
    Push(c, c.edx);  // 0064F4E1 push edx
    W32(c.esp + 0x84u, c.eax);  // 0064F4E2 mov [esp+0x84], eax
    c.eax = c.esp + 0x80u;  // 0064F4E9 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0064F4F0 push eax
    Push(c, 0x54E3B2B6u);  // 0064F4F1 push 0x54E3B2B6
    Push(c, c.edi);  // 0064F4F6 push edi
    W32(c.esp + 0x94u, c.ecx);  // 0064F4F7 mov [esp+0x94], ecx
    CallAt(c, R32(0x9224C0u), 0x0064F504);  // 0064F4FE call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0064F504 add esp, 0x2C
    c.ecx = c.esp + 0x2Cu;  // 0064F507 lea ecx, [esp+0x2C]
    W8(c.esp + 0x98u, uint8_t(0x4u));  // 0064F50B mov byte ptr [esp+0x98], 0x04
    CallAt(c, 0x0011D640, 0x0064F518);  // 0064F513 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0064F518 lea ecx, [esp+0x18]
    W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 0064F51C mov byte ptr [esp+0x98], bl
    CallAt(c, 0x0011D640, 0x0064F528);  // 0064F523 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0064F528 lea ecx, [esp+0x14]
    W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 0064F52C mov dword ptr [esp+0x98], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0064F53C);  // 0064F537 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0064F53C mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0064F541 push eax
    Push(c, c.ecx);  // 0064F542 push ecx
    c.eax = c.esp;  // 0064F543 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0064F545 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0064F549 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0064F550);  // 0064F54B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0064F550 add esp, 0x08
    goto loc_0064F2F0;  // 0064F553 jmp 0x0064F2F0
loc_0064F558:
    SetLow8(c.ebx, 0x7u);  // 0064F558 mov bl, 0x07
    c.ebx = c.ebx;  // 0064F55A lea ebx, [ebx]
loc_0064F560:
    Push(c, c.edi);  // 0064F560 push edi
    CallAt(c, 0x0011DB20, 0x0064F566);  // 0064F561 call 0x0011DB20
    c.esi = c.eax;  // 0064F566 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0064F568 add esp, 0x04
    if (c.esi == 0) {  // 0064F56D jnz 0x0064F574
        c.esi = 0x922E94u;  // 0064F56F mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064F574 push 0xF895A04C
    c.ecx = c.esi;  // 0064F579 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064F580);  // 0064F57B call 0x0011DB70
    if (c.eax == 0) {  // 0064F582 jnz 0x0064F596
        c.eax = R32(0x922EC0u);  // 0064F584 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064F589 push eax
        Push(c, 0xF895A04Cu);  // 0064F58A push 0xF895A04C
        c.ecx = c.esi;  // 0064F58F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0064F596);  // 0064F591 call 0x0011EA10
    }
    if (R32(c.eax) != 0x11u) goto loc_0064F79C;  // 0064F599 jnz 0x0064F79C
    Push(c, 0x7F5C28u);  // 0064F59F push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 0064F5A4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064F5AD);  // 0064F5A8 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0064F5AD push 0x7F5C28
    c.ecx = c.esp + 0x1Cu;  // 0064F5B2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x9Cu, 0x6u);  // 0064F5B6 mov dword ptr [esp+0x9C], 0x06
    CallAt(c, 0x0011EB50, 0x0064F5C6);  // 0064F5C1 call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 0064F5C6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0064F5CA push ecx
    c.ecx = c.esp + 0xA4u;  // 0064F5CB lea ecx, [esp+0xA4]
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 0064F5D2 mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011A170, 0x0064F5DE);  // 0064F5D9 call 0x0011A170
    Push(c, c.eax);  // 0064F5DE push eax
    c.edx = c.esp + 0x38u;  // 0064F5DF lea edx, [esp+0x38]
    Push(c, c.edx);  // 0064F5E3 push edx
    W8(c.esp + 0xA0u, uint8_t(0x8u));  // 0064F5E4 mov byte ptr [esp+0xA0], 0x08
    W32(c.esp + 0x34u, 0x7D47EEA4u);  // 0064F5EC mov dword ptr [esp+0x34], 0x7D47EEA4
    CallAt(c, 0x0011D8B0, 0x0064F5F9);  // 0064F5F4 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064F5F9 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064F5FF add esp, 0x08
    Push(c, c.eax);  // 0064F602 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064F603 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064F60E);  // 0064F609 call 0x004641E0
    c.esi = c.eax;  // 0064F60E mov esi, eax
    c.eax = c.esp + 0x2Cu;  // 0064F610 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0064F614 push eax
    c.ecx = c.esp + 0x20u;  // 0064F615 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0064F619 push ecx
    c.ecx = c.esi;  // 0064F61A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0064F621);  // 0064F61C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0064F621 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0064F624 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 0064F62A jnz 0x0064F653
        c.edx = c.esp + 0x38u;  // 0064F62C lea edx, [esp+0x38]
        Push(c, c.edx);  // 0064F630 push edx
        c.eax = c.esp + 0x44u;  // 0064F631 lea eax, [esp+0x44]
        Push(c, c.eax);  // 0064F635 push eax
        c.ecx = c.esi;  // 0064F636 mov ecx, esi
        W32(c.esp + 0x40u, 0x7D47EEA4u);  // 0064F638 mov dword ptr [esp+0x40], 0x7D47EEA4
        W32(c.esp + 0x44u, 0x0u);  // 0064F640 mov dword ptr [esp+0x44], 0x00
        CallAt(c, 0x004608A0, 0x0064F64D);  // 0064F648 call 0x004608A0
        c.eax = R32(c.eax);  // 0064F64D mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 0064F64F mov [esp+0x1C], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0064F653 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.eax + 0xCu);  // 0064F65B mov esi, [eax+0x0C]
    c.ecx = c.esp + 0x14u;  // 0064F65E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064F662 push ecx
    c.edx = c.esp + 0x58u;  // 0064F663 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0064F667 push edx
    Push(c, c.ebp);  // 0064F668 push ebp
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064F669 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0064F66F movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0064F675 movss [esp+0x68], xmm0
    CallAt(c, R32(0x922620u), 0x0064F681);  // 0064F67B call [0x00922620]
    c.eax = R32(c.esp + 0x60u);  // 0064F681 mov eax, [esp+0x60]
    c.ecx = R32(c.esp + 0x64u);  // 0064F685 mov ecx, [esp+0x64]
    LoadSS(c, 0, R32(0x922EB8u));  // 0064F689 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x68u);  // 0064F691 mov edx, [esp+0x68]
    W32(c.esp + 0x78u, c.eax);  // 0064F695 mov [esp+0x78], eax
    c.eax = c.esp + 0x24u;  // 0064F699 lea eax, [esp+0x24]
    W32(c.esp + 0x7Cu, c.ecx);  // 0064F69D mov [esp+0x7C], ecx
    Push(c, c.eax);  // 0064F6A1 push eax
    c.ecx = c.esp + 0x58u;  // 0064F6A2 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064F6A6 push ecx
    Push(c, c.ebp);  // 0064F6A7 push ebp
    W32(c.esp + 0x8Cu, c.edx);  // 0064F6A8 mov [esp+0x8C], edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064F6AF movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0064F6B5 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0064F6BB movss [esp+0x68], xmm0
    CallAt(c, R32(0x92261Cu), 0x0064F6C7);  // 0064F6C1 call [0x0092261C]
    c.edx = R32(c.esp + 0x60u);  // 0064F6C7 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 0064F6CB mov eax, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 0064F6CF mov ecx, [esp+0x68]
    Push(c, c.esi);  // 0064F6D3 push esi
    W32(c.esp + 0x7Cu, c.edx);  // 0064F6D4 mov [esp+0x7C], edx
    c.edx = c.esp + 0x88u;  // 0064F6D8 lea edx, [esp+0x88]
    Push(c, c.edx);  // 0064F6DF push edx
    W32(c.esp + 0x84u, c.eax);  // 0064F6E0 mov [esp+0x84], eax
    c.eax = c.esp + 0x80u;  // 0064F6E7 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0064F6EE push eax
    Push(c, 0x54E3B2B6u);  // 0064F6EF push 0x54E3B2B6
    Push(c, c.edi);  // 0064F6F4 push edi
    W32(c.esp + 0x94u, c.ecx);  // 0064F6F5 mov [esp+0x94], ecx
    CallAt(c, R32(0x9224C0u), 0x0064F702);  // 0064F6FC call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0064F702 add esp, 0x2C
    c.ecx = c.esp + 0x28u;  // 0064F705 lea ecx, [esp+0x28]
    W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 0064F709 mov byte ptr [esp+0x98], bl
    CallAt(c, 0x0011D640, 0x0064F715);  // 0064F710 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0064F715 lea ecx, [esp+0x18]
    W8(c.esp + 0x98u, uint8_t(0x6u));  // 0064F719 mov byte ptr [esp+0x98], 0x06
    CallAt(c, 0x0011D640, 0x0064F726);  // 0064F721 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0064F726 lea ecx, [esp+0x14]
    W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 0064F72A mov dword ptr [esp+0x98], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0064F73A);  // 0064F735 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0064F73A mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0064F73F push eax
    Push(c, c.ecx);  // 0064F740 push ecx
    c.eax = c.esp;  // 0064F741 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064F743 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 0064F747 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0064F74E);  // 0064F749 call 0x0011E570
    c.esi = R32(0x922EC0u);  // 0064F74E mov esi, [0x00922EC0]
    Push(c, 0x18u);  // 0064F754 push 0x18
    CallAt(c, R32(0x922928u), 0x0064F75C);  // 0064F756 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0064F75C add esp, 0x0C
    if (c.eax != 0) {  // 0064F761 jz 0x0064F782
        W32(c.eax, 0x7FFBE4u);  // 0064F763 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x64F000u);  // 0064F769 mov dword ptr [eax+0x04], 0x64F000
        W32(c.eax + 0x8u, c.edi);  // 0064F770 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 0064F773 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, 0x1u);  // 0064F776 mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.esi);  // 0064F77D mov [eax+0x14], esi
        goto loc_0064F784;  // 0064F780 jmp 0x0064F784
    }
    c.eax = 0u;  // 0064F782 xor eax, eax
loc_0064F784:
    Push(c, 0x0u);  // 0064F784 push 0x00
    Push(c, c.eax);  // 0064F786 push eax
    Push(c, c.edi);  // 0064F787 push edi
    Push(c, 0x0u);  // 0064F788 push 0x00
    Push(c, 0x0u);  // 0064F78A push 0x00
    Push(c, 0x0u);  // 0064F78C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064F794);  // 0064F78E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064F794 add esp, 0x18
    goto loc_0064F560;  // 0064F797 jmp 0x0064F560
loc_0064F79C:
    SetLow8(c.ebx, 0xAu);  // 0064F79C mov bl, 0x0A
    c.edi = c.edi;  // 0064F79E mov edi, edi
loc_0064F7A0:
    Push(c, c.edi);  // 0064F7A0 push edi
    CallAt(c, 0x0011DB20, 0x0064F7A6);  // 0064F7A1 call 0x0011DB20
    c.esi = c.eax;  // 0064F7A6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0064F7A8 add esp, 0x04
    if (c.esi == 0) {  // 0064F7AD jnz 0x0064F7B4
        c.esi = 0x922E94u;  // 0064F7AF mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064F7B4 push 0xF895A04C
    c.ecx = c.esi;  // 0064F7B9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064F7C0);  // 0064F7BB call 0x0011DB70
    if (c.eax == 0) {  // 0064F7C2 jnz 0x0064F7D6
        c.eax = R32(0x922EC0u);  // 0064F7C4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064F7C9 push eax
        Push(c, 0xF895A04Cu);  // 0064F7CA push 0xF895A04C
        c.ecx = c.esi;  // 0064F7CF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0064F7D6);  // 0064F7D1 call 0x0011EA10
    }
    if (R32(c.eax) == 0x12u) {  // 0064F7D9 jnz 0x0064F996
        Push(c, 0x7F5C28u);  // 0064F7DF push 0x7F5C28
        c.ecx = c.esp + 0x18u;  // 0064F7E4 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0064F7ED);  // 0064F7E8 call 0x0011EB50
        Push(c, 0x7F5C28u);  // 0064F7ED push 0x7F5C28
        c.ecx = c.esp + 0x1Cu;  // 0064F7F2 lea ecx, [esp+0x1C]
        W32(c.esp + 0x9Cu, 0x9u);  // 0064F7F6 mov dword ptr [esp+0x9C], 0x09
        CallAt(c, 0x0011EB50, 0x0064F806);  // 0064F801 call 0x0011EB50
        c.ecx = c.esp + 0x28u;  // 0064F806 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0064F80A push ecx
        c.ecx = c.esp + 0xA4u;  // 0064F80B lea ecx, [esp+0xA4]
        W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 0064F812 mov byte ptr [esp+0x9C], bl
        CallAt(c, 0x0011A170, 0x0064F81E);  // 0064F819 call 0x0011A170
        Push(c, c.eax);  // 0064F81E push eax
        c.edx = c.esp + 0x38u;  // 0064F81F lea edx, [esp+0x38]
        Push(c, c.edx);  // 0064F823 push edx
        W8(c.esp + 0xA0u, uint8_t(0xBu));  // 0064F824 mov byte ptr [esp+0xA0], 0x0B
        W32(c.esp + 0x34u, 0x83EA3EB4u);  // 0064F82C mov dword ptr [esp+0x34], 0x83EA3EB4
        CallAt(c, 0x0011D8B0, 0x0064F839);  // 0064F834 call 0x0011D8B0
        c.ecx = R32(0x921F04u);  // 0064F839 mov ecx, [0x00921F04]
        c.esp = c.esp + 0x8u;  // 0064F83F add esp, 0x08
        Push(c, c.eax);  // 0064F842 push eax
        c.ecx = c.ecx + 0x19Cu;  // 0064F843 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0064F84E);  // 0064F849 call 0x004641E0
        c.esi = c.eax;  // 0064F84E mov esi, eax
        c.eax = c.esp + 0x2Cu;  // 0064F850 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0064F854 push eax
        c.ecx = c.esp + 0x20u;  // 0064F855 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0064F859 push ecx
        c.ecx = c.esi;  // 0064F85A mov ecx, esi
        CallAt(c, 0x0045E6D0, 0x0064F861);  // 0064F85C call 0x0045E6D0
        c.ecx = R32(c.esi + 0x8u);  // 0064F861 mov ecx, [esi+0x08]
        c.eax = R32(c.esp + 0x1Cu);  // 0064F864 mov eax, [esp+0x1C]
        if (c.eax == c.ecx) {  // 0064F86A jnz 0x0064F893
            c.edx = c.esp + 0x38u;  // 0064F86C lea edx, [esp+0x38]
            Push(c, c.edx);  // 0064F870 push edx
            c.eax = c.esp + 0x44u;  // 0064F871 lea eax, [esp+0x44]
            Push(c, c.eax);  // 0064F875 push eax
            c.ecx = c.esi;  // 0064F876 mov ecx, esi
            W32(c.esp + 0x40u, 0x83EA3EB4u);  // 0064F878 mov dword ptr [esp+0x40], 0x83EA3EB4
            W32(c.esp + 0x44u, 0x0u);  // 0064F880 mov dword ptr [esp+0x44], 0x00
            CallAt(c, 0x004608A0, 0x0064F88D);  // 0064F888 call 0x004608A0
            c.eax = R32(c.eax);  // 0064F88D mov eax, [eax]
            W32(c.esp + 0x1Cu, c.eax);  // 0064F88F mov [esp+0x1C], eax
        }
        LoadSS(c, 0, R32(0x922EB8u));  // 0064F893 movss xmm0, dword ptr [0x00922EB8]
        c.esi = R32(c.eax + 0xCu);  // 0064F89B mov esi, [eax+0x0C]
        c.ecx = c.esp + 0x14u;  // 0064F89E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0064F8A2 push ecx
        c.edx = c.esp + 0x58u;  // 0064F8A3 lea edx, [esp+0x58]
        Push(c, c.edx);  // 0064F8A7 push edx
        Push(c, c.ebp);  // 0064F8A8 push ebp
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064F8A9 movss [esp+0x60], xmm0
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0064F8AF movss [esp+0x64], xmm0
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0064F8B5 movss [esp+0x68], xmm0
        CallAt(c, R32(0x922620u), 0x0064F8C1);  // 0064F8BB call [0x00922620]
        c.eax = R32(c.esp + 0x60u);  // 0064F8C1 mov eax, [esp+0x60]
        c.ecx = R32(c.esp + 0x64u);  // 0064F8C5 mov ecx, [esp+0x64]
        LoadSS(c, 0, R32(0x922EB8u));  // 0064F8C9 movss xmm0, dword ptr [0x00922EB8]
        c.edx = R32(c.esp + 0x68u);  // 0064F8D1 mov edx, [esp+0x68]
        W32(c.esp + 0x78u, c.eax);  // 0064F8D5 mov [esp+0x78], eax
        c.eax = c.esp + 0x24u;  // 0064F8D9 lea eax, [esp+0x24]
        W32(c.esp + 0x7Cu, c.ecx);  // 0064F8DD mov [esp+0x7C], ecx
        Push(c, c.eax);  // 0064F8E1 push eax
        c.ecx = c.esp + 0x58u;  // 0064F8E2 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0064F8E6 push ecx
        Push(c, c.ebp);  // 0064F8E7 push ebp
        W32(c.esp + 0x8Cu, c.edx);  // 0064F8E8 mov [esp+0x8C], edx
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064F8EF movss [esp+0x60], xmm0
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0064F8F5 movss [esp+0x64], xmm0
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0064F8FB movss [esp+0x68], xmm0
        CallAt(c, R32(0x92261Cu), 0x0064F907);  // 0064F901 call [0x0092261C]
        c.edx = R32(c.esp + 0x60u);  // 0064F907 mov edx, [esp+0x60]
        c.eax = R32(c.esp + 0x64u);  // 0064F90B mov eax, [esp+0x64]
        c.ecx = R32(c.esp + 0x68u);  // 0064F90F mov ecx, [esp+0x68]
        Push(c, c.esi);  // 0064F913 push esi
        W32(c.esp + 0x7Cu, c.edx);  // 0064F914 mov [esp+0x7C], edx
        c.edx = c.esp + 0x88u;  // 0064F918 lea edx, [esp+0x88]
        Push(c, c.edx);  // 0064F91F push edx
        W32(c.esp + 0x84u, c.eax);  // 0064F920 mov [esp+0x84], eax
        c.eax = c.esp + 0x80u;  // 0064F927 lea eax, [esp+0x80]
        Push(c, c.eax);  // 0064F92E push eax
        Push(c, 0x54E3B2B6u);  // 0064F92F push 0x54E3B2B6
        Push(c, c.edi);  // 0064F934 push edi
        W32(c.esp + 0x94u, c.ecx);  // 0064F935 mov [esp+0x94], ecx
        CallAt(c, R32(0x9224C0u), 0x0064F942);  // 0064F93C call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0064F942 add esp, 0x2C
        c.ecx = c.esp + 0x28u;  // 0064F945 lea ecx, [esp+0x28]
        W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 0064F949 mov byte ptr [esp+0x98], bl
        CallAt(c, 0x0011D640, 0x0064F955);  // 0064F950 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 0064F955 lea ecx, [esp+0x18]
        W8(c.esp + 0x98u, uint8_t(0x9u));  // 0064F959 mov byte ptr [esp+0x98], 0x09
        CallAt(c, 0x0011D640, 0x0064F966);  // 0064F961 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 0064F966 lea ecx, [esp+0x14]
        W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 0064F96A mov dword ptr [esp+0x98], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0064F97A);  // 0064F975 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0064F97A mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0064F97F push eax
        Push(c, c.ecx);  // 0064F980 push ecx
        c.eax = c.esp;  // 0064F981 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0064F983 mov [esp+0x34], esp
        W32(c.eax, c.edi);  // 0064F987 mov [eax], edi
        CallAt(c, 0x0011E570, 0x0064F98E);  // 0064F989 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0064F98E add esp, 0x08
        goto loc_0064F7A0;  // 0064F991 jmp 0x0064F7A0
    }
    Push(c, c.ecx);  // 0064F996 push ecx
    c.eax = c.esp;  // 0064F997 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0064F999 mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 0064F99D mov [eax], edi
    CallAt(c, 0x006121C0, 0x0064F9A4);  // 0064F99F call 0x006121C0
    c.ecx = R32(c.eax);  // 0064F9A4 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0064F9A6 add esp, 0x04
    if (c.ecx != 0x13u) goto loc_0064FAC5;  // 0064F9AC jnz 0x0064FAC5
    Push(c, 0x7F5C28u);  // 0064F9B2 push 0x7F5C28
    c.ecx = c.esp + 0x28u;  // 0064F9B7 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0064F9C0);  // 0064F9BB call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0064F9C0 push 0x7F5C28
    c.ecx = c.esp + 0x24u;  // 0064F9C5 lea ecx, [esp+0x24]
    W32(c.esp + 0x9Cu, 0xCu);  // 0064F9C9 mov dword ptr [esp+0x9C], 0x0C
    CallAt(c, 0x0011EB50, 0x0064F9D9);  // 0064F9D4 call 0x0011EB50
    c.ecx = c.esp + 0x30u;  // 0064F9D9 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0064F9DD push ecx
    SetLow8(c.ebx, 0xDu);  // 0064F9DE mov bl, 0x0D
    c.ecx = c.esp + 0xA4u;  // 0064F9E0 lea ecx, [esp+0xA4]
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 0064F9E7 mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011A170, 0x0064F9F3);  // 0064F9EE call 0x0011A170
    c.edx = c.esp + 0x2Cu;  // 0064F9F3 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0064F9F7 push edx
    Push(c, c.eax);  // 0064F9F8 push eax
    c.eax = c.esp + 0x40u;  // 0064F9F9 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0064F9FD push eax
    W8(c.esp + 0xA4u, uint8_t(0xEu));  // 0064F9FE mov byte ptr [esp+0xA4], 0x0E
    W32(c.esp + 0x38u, 0x5D7BF155u);  // 0064FA06 mov dword ptr [esp+0x38], 0x5D7BF155
    CallAt(c, 0x0011D8B0, 0x0064FA13);  // 0064FA0E call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064FA13 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064FA19 add esp, 0x08
    Push(c, c.eax);  // 0064FA1C push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064FA1D add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064FA28);  // 0064FA23 call 0x004641E0
    c.ecx = c.eax;  // 0064FA28 mov ecx, eax
    CallAt(c, 0x00461030, 0x0064FA2F);  // 0064FA2A call 0x00461030
    c.esi = R32(c.eax);  // 0064FA2F mov esi, [eax]
    c.ecx = c.esp + 0x24u;  // 0064FA31 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0064FA35 push ecx
    c.edx = c.esp + 0xA8u;  // 0064FA36 lea edx, [esp+0xA8]
    Push(c, c.edx);  // 0064FA3D push edx
    c.eax = c.esp + 0x80u;  // 0064FA3E lea eax, [esp+0x80]
    Push(c, c.eax);  // 0064FA45 push eax
    CallAt(c, 0x0011A500, 0x0064FA4B);  // 0064FA46 call 0x0011A500
    c.ecx = c.esp + 0x2Cu;  // 0064FA4B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0064FA4F push ecx
    c.edx = c.esp + 0xB4u;  // 0064FA50 lea edx, [esp+0xB4]
    c.ebp = c.eax;  // 0064FA57 mov ebp, eax
    Push(c, c.edx);  // 0064FA59 push edx
    c.eax = c.esp + 0x98u;  // 0064FA5A lea eax, [esp+0x98]
    Push(c, c.eax);  // 0064FA61 push eax
    CallAt(c, 0x0011A4A0, 0x0064FA67);  // 0064FA62 call 0x0011A4A0
    Push(c, c.esi);  // 0064FA67 push esi
    Push(c, c.ebp);  // 0064FA68 push ebp
    Push(c, c.eax);  // 0064FA69 push eax
    Push(c, 0x54E3B2B6u);  // 0064FA6A push 0x54E3B2B6
    Push(c, c.edi);  // 0064FA6F push edi
    CallAt(c, R32(0x9224C0u), 0x0064FA76);  // 0064FA70 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0064FA76 add esp, 0x2C
    c.ecx = c.esp + 0x30u;  // 0064FA79 lea ecx, [esp+0x30]
    W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 0064FA7D mov byte ptr [esp+0x98], bl
    CallAt(c, 0x0011D640, 0x0064FA89);  // 0064FA84 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0064FA89 lea ecx, [esp+0x20]
    W8(c.esp + 0x98u, uint8_t(0xCu));  // 0064FA8D mov byte ptr [esp+0x98], 0x0C
    CallAt(c, 0x0011D640, 0x0064FA9A);  // 0064FA95 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0064FA9A lea ecx, [esp+0x24]
    W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 0064FA9E mov dword ptr [esp+0x98], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0064FAAE);  // 0064FAA9 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0064FAAE mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0064FAB3 push eax
    Push(c, c.ecx);  // 0064FAB4 push ecx
    c.eax = c.esp;  // 0064FAB5 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0064FAB7 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 0064FABB mov [eax], edi
    CallAt(c, 0x0011E570, 0x0064FAC2);  // 0064FABD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0064FAC2 add esp, 0x08
loc_0064FAC5:
    c.ecx = R32(c.esp + 0x90u);  // 0064FAC5 mov ecx, [esp+0x90]
    c.edi = Pop(c);  // 0064FACC pop edi
    c.esi = Pop(c);  // 0064FACD pop esi
    c.ebp = Pop(c);  // 0064FACE pop ebp
    W32(c.fs_base, c.ecx);  // 0064FACF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0064FAD6 pop ebx
    c.esp = c.esp + 0x8Cu;  // 0064FAD7 add esp, 0x8C
    return Ret(c);  // 0064FADD ret
}

// BroLvl_piano_lupo_Event5MedicMoveUp_WaitLoop_658650 (00658650): the texts ev5_medic_move1_trig, ev5_medic_move2_trig, ev5_medic_move3_trig, ev5_mg_targ1, medic moveup TBrocInt(4), BAN_DEN_HAW_Getdown, PIA_ADDL05_HAW_OKAllclear, PIA_ADDL07_MED_Movinup, medic moveup 4, PIA_ADDL03_HAW_Suppressth, PIA_E05L18_WOU_MEDIC, ev5_mg_targ2, medic moveup TBrocInt(5), BAN_DEN_BLO_Onyourrigh, PIA_ADDL06_HAW_Getmovin, medic moveup 5, PIA_ADDL08_MED_Advancing, PIA_E05L19_WOU_MEDICHURRY, SQD_DEN_MVT_08_MoveMove, ev5_mg_targ3, medic moveup TBrocInt(6), BAN_DEN_HAW_Keepyourhe, medic moveup 6, goal, ev5_mg end, 110, axis; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_StartThread_ent_str_f_f_PIANLUPO_6603C0, Scr_HashName, ScrWait_NotifyName, BroScr_GetFriendlyChainNode, DynArray_Resize, Scr_Free; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x922710, 0x922B94, 0x9221A4, 0x922530, 0x92220C, 0x922618, 0x9223D0, 0x922B20, 0x922B90, 0x922558, 0x922238; a loop; an SEH frame
void BroLvl_piano_lupo_Event5MedicMoveUp_WaitLoop_658650(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00658650 push 0xFFFFFFFF
    Push(c, 0x35831Eu);  // 00658652 push 0x35831E
    c.eax = R32(c.fs_base);  // 00658657 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065865D push eax
    W32(c.fs_base, c.esp);  // 0065865E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00658665 sub esp, 0x3C
    Push(c, c.ebx);  // 00658668 push ebx
    Push(c, c.ebp);  // 00658669 push ebp
    Push(c, c.esi);  // 0065866A push esi
    Push(c, c.edi);  // 0065866B push edi
    Push(c, 0x813070u);  // 0065866C push 0x813070
    c.ecx = c.esp + 0x14u;  // 00658671 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065867A);  // 00658675 call 0x0011EB50
    Push(c, 0x0u);  // 0065867A push 0x00
    Push(c, 0x0u);  // 0065867C push 0x00
    Push(c, 0x0u);  // 0065867E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00658680 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00658684 push 0xD786B4C
    Push(c, c.eax);  // 00658689 push eax
    W32(c.esp + 0x68u, 0x0u);  // 0065868A mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x9221C4u), 0x00658698);  // 00658692 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00658698 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0065869B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0065869E lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006586A2 mov ebp, eax
    W32(c.esp + 0x54u, c.ebx);  // 006586A4 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x006586AD);  // 006586A8 call 0x0011D640
    Push(c, 0x813058u);  // 006586AD push 0x813058
    c.ecx = c.esp + 0x14u;  // 006586B2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006586BB);  // 006586B6 call 0x0011EB50
    Push(c, 0x0u);  // 006586BB push 0x00
    Push(c, 0x0u);  // 006586BD push 0x00
    Push(c, 0x0u);  // 006586BF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006586C1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006586C5 push 0xD786B4C
    Push(c, c.ecx);  // 006586CA push ecx
    W32(c.esp + 0x68u, 0x1u);  // 006586CB mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221C4u), 0x006586D9);  // 006586D3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006586D9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006586DC lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 006586E0 mov [esp+0x1C], eax
    W32(c.esp + 0x54u, c.ebx);  // 006586E4 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x006586ED);  // 006586E8 call 0x0011D640
    Push(c, 0x813040u);  // 006586ED push 0x813040
    c.ecx = c.esp + 0x14u;  // 006586F2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006586FB);  // 006586F6 call 0x0011EB50
    Push(c, 0x0u);  // 006586FB push 0x00
    Push(c, 0x0u);  // 006586FD push 0x00
    Push(c, 0x0u);  // 006586FF push 0x00
    c.edx = c.esp + 0x1Cu;  // 00658701 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00658705 push 0xD786B4C
    Push(c, c.edx);  // 0065870A push edx
    W32(c.esp + 0x68u, 0x2u);  // 0065870B mov dword ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221C4u), 0x00658719);  // 00658713 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00658719 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0065871C lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 00658720 mov [esp+0x20], eax
    W32(c.esp + 0x54u, c.ebx);  // 00658724 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x0065872D);  // 00658728 call 0x0011D640
    Push(c, 0x40E00000u);  // 0065872D push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x00658737);  // 00658732 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658737 add esp, 0x04
    Push(c, 0x813030u);  // 0065873A push 0x813030
    c.ecx = c.esp + 0x14u;  // 0065873F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658748);  // 00658743 call 0x0011EB50
    c.esi = R32(0x921F04u);  // 00658748 mov esi, [0x00921F04]
    ua = c.esi;
    W32(c.esp + 0x54u, 0x3u);  // 00658750 mov dword ptr [esp+0x54], 0x03
    if (ua != 0) {  // 00658758 jz 0x0065875F
        c.esi = c.esi + 0x4u;  // 0065875A add esi, 0x04
        goto loc_00658761;  // 0065875D jmp 0x00658761
    }
    c.esi = 0u;  // 0065875F xor esi, esi
loc_00658761:
    Push(c, 0x0u);  // 00658761 push 0x00
    Push(c, 0x0u);  // 00658763 push 0x00
    Push(c, 0x0u);  // 00658765 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00658767 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065876B push 0xD786B4C
    Push(c, c.eax);  // 00658770 push eax
    CallAt(c, R32(0x9221C4u), 0x00658777);  // 00658771 call [0x009221C4]
    c.esi = R32(c.esi);  // 00658777 mov esi, [esi]
    Push(c, 0x10u);  // 00658779 push 0x10
    c.edi = c.eax;  // 0065877B mov edi, eax
    CallAt(c, R32(0x922928u), 0x00658783);  // 0065877D call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00658783 add esp, 0x18
    if (c.eax != 0) {  // 00658788 jz 0x0065879F
        W32(c.eax, 0x7F4A28u);  // 0065878A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x60F3B0u);  // 00658790 mov dword ptr [eax+0x04], 0x60F3B0
        W32(c.eax + 0x8u, c.esi);  // 00658797 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0065879A mov [eax+0x0C], edi
        goto loc_006587A1;  // 0065879D jmp 0x006587A1
    }
    c.eax = 0u;  // 0065879F xor eax, eax
loc_006587A1:
    Push(c, 0x0u);  // 006587A1 push 0x00
    Push(c, c.eax);  // 006587A3 push eax
    Push(c, c.esi);  // 006587A4 push esi
    Push(c, 0x0u);  // 006587A5 push 0x00
    Push(c, 0x0u);  // 006587A7 push 0x00
    Push(c, 0x0u);  // 006587A9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006587B1);  // 006587AB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006587B1 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006587B4 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 006587B8 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x006587C1);  // 006587BC call 0x0011D640
    Push(c, 0x813030u);  // 006587C1 push 0x813030
    c.ecx = c.esp + 0x14u;  // 006587C6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006587CF);  // 006587CA call 0x0011EB50
    c.esi = R32(0x921F04u);  // 006587CF mov esi, [0x00921F04]
    ua = c.esi;
    W32(c.esp + 0x54u, 0x4u);  // 006587D7 mov dword ptr [esp+0x54], 0x04
    if (ua != 0) {  // 006587DF jz 0x006587E6
        c.esi = c.esi + 0x4u;  // 006587E1 add esi, 0x04
        goto loc_006587E8;  // 006587E4 jmp 0x006587E8
    }
    c.esi = 0u;  // 006587E6 xor esi, esi
loc_006587E8:
    Push(c, 0x0u);  // 006587E8 push 0x00
    Push(c, 0x0u);  // 006587EA push 0x00
    Push(c, 0x0u);  // 006587EC push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006587EE lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006587F2 push 0xD786B4C
    Push(c, c.ecx);  // 006587F7 push ecx
    CallAt(c, R32(0x9221C4u), 0x006587FE);  // 006587F8 call [0x009221C4]
    c.esi = R32(c.esi);  // 006587FE mov esi, [esi]
    Push(c, 0x10u);  // 00658800 push 0x10
    c.edi = c.eax;  // 00658802 mov edi, eax
    CallAt(c, R32(0x922928u), 0x0065880A);  // 00658804 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0065880A add esp, 0x18
    if (c.eax != 0) {  // 0065880F jz 0x00658826
        W32(c.eax, 0x7F4A28u);  // 00658811 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x60F460u);  // 00658817 mov dword ptr [eax+0x04], 0x60F460
        W32(c.eax + 0x8u, c.esi);  // 0065881E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00658821 mov [eax+0x0C], edi
        goto loc_00658828;  // 00658824 jmp 0x00658828
    }
    c.eax = 0u;  // 00658826 xor eax, eax
loc_00658828:
    Push(c, 0x0u);  // 00658828 push 0x00
    Push(c, c.eax);  // 0065882A push eax
    Push(c, c.esi);  // 0065882B push esi
    Push(c, 0x0u);  // 0065882C push 0x00
    Push(c, 0x0u);  // 0065882E push 0x00
    Push(c, 0x0u);  // 00658830 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00658838);  // 00658832 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00658838 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0065883B lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 0065883F mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00658848);  // 00658843 call 0x0011D640
    c.edx = R32(0x921F04u);  // 00658848 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 0065884E mov eax, [edx+0x958]
    Push(c, 0xC1165808u);  // 00658854 push 0xC1165808
    Push(c, 0xC1165808u);  // 00658859 push 0xC1165808
    Push(c, 0xC1165808u);  // 0065885E push 0xC1165808
    Push(c, c.eax);  // 00658863 push eax
    CallAt(c, R32(0x922710u), 0x0065886A);  // 00658864 call [0x00922710]
    c.eax = R32(0x921F04u);  // 0065886A mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0065886F add esp, 0x10
    if (c.eax != 0) {  // 00658874 jz 0x0065887B
        c.eax = c.eax + 0x4u;  // 00658876 add eax, 0x04
        goto loc_0065887D;  // 00658879 jmp 0x0065887D
    }
    c.eax = 0u;  // 0065887B xor eax, eax
loc_0065887D:
    c.esi = R32(c.eax);  // 0065887D mov esi, [eax]
    Push(c, 0xCu);  // 0065887F push 0x0C
    CallAt(c, R32(0x922928u), 0x00658887);  // 00658881 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00658887 add esp, 0x04
    if (c.eax != 0) {  // 0065888C jz 0x006588A0
        W32(c.eax, 0x7F5BA0u);  // 0065888E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60F5F0u);  // 00658894 mov dword ptr [eax+0x04], 0x60F5F0
        W32(c.eax + 0x8u, c.esi);  // 0065889B mov [eax+0x08], esi
        goto loc_006588A2;  // 0065889E jmp 0x006588A2
    }
    c.eax = 0u;  // 006588A0 xor eax, eax
loc_006588A2:
    Push(c, 0x0u);  // 006588A2 push 0x00
    Push(c, c.eax);  // 006588A4 push eax
    Push(c, c.esi);  // 006588A5 push esi
    Push(c, 0x0u);  // 006588A6 push 0x00
    Push(c, 0x0u);  // 006588A8 push 0x00
    Push(c, 0x0u);  // 006588AA push 0x00
    CallAt(c, R32(0x92216Cu), 0x006588B2);  // 006588AC call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006588B2 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x958u);  // 006588B7 mov ecx, [eax+0x958]
    Push(c, 0x258u);  // 006588BD push 0x258
    Push(c, c.ecx);  // 006588C2 push ecx
    CallAt(c, R32(0x922B94u), 0x006588C9);  // 006588C3 call [0x00922B94]
    c.esp = c.esp + 0x20u;  // 006588C9 add esp, 0x20
    Push(c, 0x813014u);  // 006588CC push 0x813014
    c.ecx = c.esp + 0x1Cu;  // 006588D1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006588DA);  // 006588D5 call 0x0011EB50
    c.esi = c.eax;  // 006588DA mov esi, eax
    c.ebx = 0x5u;  // 006588DC mov ebx, 0x05
    Push(c, 0x813000u);  // 006588E1 push 0x813000
    c.ecx = c.esp + 0x18u;  // 006588E6 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 006588EA mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x006588F3);  // 006588EE call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB98u));  // 006588F3 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.esi);  // 006588FB push esi
    c.edx = c.esp + 0x14u;  // 006588FC lea edx, [esp+0x14]
    Push(c, c.edx);  // 00658900 push edx
    Push(c, c.eax);  // 00658901 push eax
    Push(c, c.ecx);  // 00658902 push ecx
    c.ecx = R32(0x921F04u);  // 00658903 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 00658909 mov edx, [ecx+0x960]
    c.eax = c.esp;  // 0065890F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00658911 mov [esp+0x34], esp
    Push(c, 0x60F820u);  // 00658915 push 0x60F820
    Push(c, 0x0u);  // 0065891A push 0x00
    Push(c, 0x0u);  // 0065891C push 0x00
    Push(c, 0x0u);  // 0065891E push 0x00
    Push(c, 0x0u);  // 00658920 push 0x00
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 00658922 mov byte ptr [esp+0x78], 0x06
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00658927 movss [esp+0x34], xmm0
    W32(c.eax, c.edx);  // 0065892D mov [eax], edx
    CallAt(c, 0x006603C0, 0x00658934);  // 0065892F call 0x006603C0
    c.esp = c.esp + 0x24u;  // 00658934 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00658937 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0065893B mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00658944);  // 0065893F call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00658944 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00658947 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.edi);  // 0065894B mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658954);  // 0065894F call 0x0011D640
    c.eax = R32(0x921F04u);  // 00658954 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065895B jz 0x00658962
        c.eax = c.eax + 0x4u;  // 0065895D add eax, 0x04
        goto loc_00658964;  // 00658960 jmp 0x00658964
    }
    c.eax = 0u;  // 00658962 xor eax, eax
loc_00658964:
    c.eax = R32(c.eax);  // 00658964 mov eax, [eax]
    Push(c, 0xEB5AB27Bu);  // 00658966 push 0xEB5AB27B
    Push(c, c.eax);  // 0065896B push eax
    CallAt(c, R32(0x9221A4u), 0x00658972);  // 0065896C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00658972 add esp, 0x08
    goto loc_00658980;  // 00658975 jmp 0x00658980
loc_00658980:
    c.eax = R32(0x921F04u);  // 00658980 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x958u);  // 00658985 mov eax, [eax+0x958]
    Push(c, c.ebp);  // 0065898B push ebp
    Push(c, c.eax);  // 0065898C push eax
    CallAt(c, R32(0x922530u), 0x00658993);  // 0065898D call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00658993 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006589C0;  // 00658998 jz 0x006589C0
    c.ecx = R32(0x921F04u);  // 0065899A mov ecx, [0x00921F04]
    W8(c.ecx + 0x920u, uint8_t(0x1u));  // 006589A0 mov byte ptr [ecx+0x920], 0x01
    c.eax = R32(0x921F04u);  // 006589A7 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x994u)));  // 006589AC mov cl, byte ptr [eax+0x994]
    if ((c.ecx & 0xFF) != 0) goto loc_006589C0;  // 006589B4 jnz 0x006589C0
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x934u)));  // 006589B6 mov cl, byte ptr [eax+0x934]
    if ((c.ecx & 0xFF) == 0) goto loc_006589CF;  // 006589BE jz 0x006589CF
loc_006589C0:
    Push(c, 0x3DCCCCCDu);  // 006589C0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006589CA);  // 006589C5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006589CA add esp, 0x04
    goto loc_00658980;  // 006589CD jmp 0x00658980
loc_006589CF:
    Push(c, 0x812FE4u);  // 006589CF push 0x812FE4
    c.ecx = c.esp + 0x14u;  // 006589D4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006589DD);  // 006589D8 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006589DD mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 006589E3 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 006589E9 push 0x00
    Push(c, 0x0u);  // 006589EB push 0x00
    c.ecx = c.esp + 0x18u;  // 006589ED lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006589F1 push ecx
    Push(c, c.eax);  // 006589F2 push eax
    W32(c.esp + 0x64u, 0x7u);  // 006589F3 mov dword ptr [esp+0x64], 0x07
    CallAt(c, R32(0x92220Cu), 0x00658A01);  // 006589FB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658A01 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658A04 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658A08 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658A11);  // 00658A0C call 0x0011D640
    Push(c, 0x40000000u);  // 00658A11 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00658A1B);  // 00658A16 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658A1B add esp, 0x04
    Push(c, 0x812FCCu);  // 00658A1E push 0x812FCC
    c.ecx = c.esp + 0x14u;  // 00658A23 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658A2C);  // 00658A27 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658A2C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 00658A32 mov eax, [edx+0x958]
    Push(c, 0x0u);  // 00658A38 push 0x00
    Push(c, 0x0u);  // 00658A3A push 0x00
    c.ecx = c.esp + 0x18u;  // 00658A3C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658A40 push ecx
    Push(c, c.eax);  // 00658A41 push eax
    W32(c.esp + 0x64u, 0x8u);  // 00658A42 mov dword ptr [esp+0x64], 0x08
    CallAt(c, R32(0x92220Cu), 0x00658A50);  // 00658A4A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658A50 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658A53 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658A57 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658A60);  // 00658A5B call 0x0011D640
    c.esi = R32(0x921F04u);  // 00658A60 mov esi, [0x00921F04]
    if (c.esi != 0) {  // 00658A68 jz 0x00658A6F
        c.esi = c.esi + 0x4u;  // 00658A6A add esi, 0x04
        goto loc_00658A71;  // 00658A6D jmp 0x00658A71
    }
    c.esi = 0u;  // 00658A6F xor esi, esi
loc_00658A71:
    c.edx = c.esp + 0x24u;  // 00658A71 lea edx, [esp+0x24]
    Push(c, 0x80F224u);  // 00658A75 push 0x80F224
    Push(c, c.edx);  // 00658A7A push edx
    CallAt(c, 0x0011D890, 0x00658A80);  // 00658A7B call 0x0011D890
    c.eax = R32(c.eax);  // 00658A80 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00658A82 mov ecx, [esi]
    Push(c, c.eax);  // 00658A84 push eax
    Push(c, c.ecx);  // 00658A85 push ecx
    CallAt(c, R32(0x9221A4u), 0x00658A8C);  // 00658A86 call [0x009221A4]
    Push(c, 0x40000000u);  // 00658A8C push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00658A96);  // 00658A91 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00658A96 add esp, 0x14
    Push(c, 0x812FB0u);  // 00658A99 push 0x812FB0
    c.ecx = c.esp + 0x14u;  // 00658A9E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658AA7);  // 00658AA2 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658AA7 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 00658AAC mov eax, [eax+0x880]
    Push(c, 0x0u);  // 00658AB2 push 0x00
    Push(c, 0x0u);  // 00658AB4 push 0x00
    c.ecx = c.esp + 0x18u;  // 00658AB6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658ABA push ecx
    Push(c, c.eax);  // 00658ABB push eax
    W32(c.esp + 0x64u, 0x9u);  // 00658ABC mov dword ptr [esp+0x64], 0x09
    CallAt(c, R32(0x92220Cu), 0x00658ACA);  // 00658AC4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658ACA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658ACD lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658AD1 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658ADA);  // 00658AD5 call 0x0011D640
    Push(c, 0x3F800000u);  // 00658ADA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00658AE4);  // 00658ADF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658AE4 add esp, 0x04
    Push(c, 0x812F98u);  // 00658AE7 push 0x812F98
    c.ecx = c.esp + 0x14u;  // 00658AEC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658AF5);  // 00658AF0 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658AF5 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00658AFB mov eax, [edx+0x95C]
    Push(c, 0x0u);  // 00658B01 push 0x00
    Push(c, 0x0u);  // 00658B03 push 0x00
    c.ecx = c.esp + 0x18u;  // 00658B05 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658B09 push ecx
    Push(c, c.eax);  // 00658B0A push eax
    W32(c.esp + 0x64u, 0xAu);  // 00658B0B mov dword ptr [esp+0x64], 0x0A
    CallAt(c, R32(0x92220Cu), 0x00658B19);  // 00658B13 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658B19 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658B1C lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658B20 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658B29);  // 00658B24 call 0x0011D640
    Push(c, 0x812F88u);  // 00658B29 push 0x812F88
    c.ecx = c.esp + 0x14u;  // 00658B2E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658B37);  // 00658B32 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658B37 mov eax, [0x00921F04]
    ua = c.eax;
    W32(c.esp + 0x54u, 0xBu);  // 00658B3E mov dword ptr [esp+0x54], 0x0B
    if (ua != 0) {  // 00658B46 jz 0x00658B4D
        c.esi = c.eax + 0x4u;  // 00658B48 lea esi, [eax+0x04]
        goto loc_00658B4F;  // 00658B4B jmp 0x00658B4F
    }
    c.esi = 0u;  // 00658B4D xor esi, esi
loc_00658B4F:
    c.ebp = 0u;  // 00658B4F xor ebp, ebp
    Push(c, c.ebp);  // 00658B51 push ebp
    Push(c, c.ebp);  // 00658B52 push ebp
    Push(c, c.ebp);  // 00658B53 push ebp
    c.edx = c.esp + 0x1Cu;  // 00658B54 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00658B58 push 0xD786B4C
    Push(c, c.edx);  // 00658B5D push edx
    CallAt(c, R32(0x9221C4u), 0x00658B64);  // 00658B5E call [0x009221C4]
    c.esi = R32(c.esi);  // 00658B64 mov esi, [esi]
    Push(c, 0x10u);  // 00658B66 push 0x10
    c.edi = c.eax;  // 00658B68 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00658B70);  // 00658B6A call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00658B70 add esp, 0x18
    if (c.eax != c.ebp) {  // 00658B75 jz 0x00658B8C
        W32(c.eax, 0x7F4A28u);  // 00658B77 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x60F3B0u);  // 00658B7D mov dword ptr [eax+0x04], 0x60F3B0
        W32(c.eax + 0x8u, c.esi);  // 00658B84 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00658B87 mov [eax+0x0C], edi
        goto loc_00658B8E;  // 00658B8A jmp 0x00658B8E
    }
    c.eax = 0u;  // 00658B8C xor eax, eax
loc_00658B8E:
    Push(c, c.ebp);  // 00658B8E push ebp
    Push(c, c.eax);  // 00658B8F push eax
    Push(c, c.esi);  // 00658B90 push esi
    Push(c, c.ebp);  // 00658B91 push ebp
    Push(c, c.ebp);  // 00658B92 push ebp
    Push(c, c.ebp);  // 00658B93 push ebp
    CallAt(c, R32(0x92216Cu), 0x00658B9A);  // 00658B94 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00658B9A add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00658B9D lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00658BA1 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00658BAE);  // 00658BA9 call 0x0011D640
    Push(c, 0x812F88u);  // 00658BAE push 0x812F88
    c.ecx = c.esp + 0x14u;  // 00658BB3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658BBC);  // 00658BB7 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658BBC mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0xCu);  // 00658BC3 mov dword ptr [esp+0x54], 0x0C
    if (ua != ub) {  // 00658BCB jz 0x00658BD2
        c.esi = c.eax + 0x4u;  // 00658BCD lea esi, [eax+0x04]
        goto loc_00658BD4;  // 00658BD0 jmp 0x00658BD4
    }
    c.esi = 0u;  // 00658BD2 xor esi, esi
loc_00658BD4:
    Push(c, c.ebp);  // 00658BD4 push ebp
    Push(c, c.ebp);  // 00658BD5 push ebp
    Push(c, c.ebp);  // 00658BD6 push ebp
    c.eax = c.esp + 0x1Cu;  // 00658BD7 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00658BDB push 0xD786B4C
    Push(c, c.eax);  // 00658BE0 push eax
    CallAt(c, R32(0x9221C4u), 0x00658BE7);  // 00658BE1 call [0x009221C4]
    c.esi = R32(c.esi);  // 00658BE7 mov esi, [esi]
    Push(c, 0x10u);  // 00658BE9 push 0x10
    c.edi = c.eax;  // 00658BEB mov edi, eax
    CallAt(c, R32(0x922928u), 0x00658BF3);  // 00658BED call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00658BF3 add esp, 0x18
    if (c.eax != c.ebp) {  // 00658BF8 jz 0x00658C0F
        W32(c.eax, 0x7F4A28u);  // 00658BFA mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x60F460u);  // 00658C00 mov dword ptr [eax+0x04], 0x60F460
        W32(c.eax + 0x8u, c.esi);  // 00658C07 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00658C0A mov [eax+0x0C], edi
        goto loc_00658C11;  // 00658C0D jmp 0x00658C11
    }
    c.eax = 0u;  // 00658C0F xor eax, eax
loc_00658C11:
    Push(c, c.ebp);  // 00658C11 push ebp
    Push(c, c.eax);  // 00658C12 push eax
    Push(c, c.esi);  // 00658C13 push esi
    Push(c, c.ebp);  // 00658C14 push ebp
    Push(c, c.ebp);  // 00658C15 push ebp
    Push(c, c.ebp);  // 00658C16 push ebp
    CallAt(c, R32(0x92216Cu), 0x00658C1D);  // 00658C17 call [0x0092216C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00658C1D or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00658C20 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00658C23 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658C27 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658C30);  // 00658C2B call 0x0011D640
    Push(c, 0x40C00000u);  // 00658C30 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x00658C3A);  // 00658C35 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658C3A add esp, 0x04
    Push(c, 0x812F6Cu);  // 00658C3D push 0x812F6C
    c.ecx = c.esp + 0x14u;  // 00658C42 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658C4B);  // 00658C46 call 0x0011EB50
    c.esi = c.eax;  // 00658C4B mov esi, eax
    c.ebx = 0xDu;  // 00658C4D mov ebx, 0x0D
    Push(c, 0x812F54u);  // 00658C52 push 0x812F54
    c.ecx = c.esp + 0x18u;  // 00658C57 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 00658C5B mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x00658C64);  // 00658C5F call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658C64 mov edx, [0x00921F04]
    LoadSS(c, 0, R32(0x83EB98u));  // 00658C6A movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.esi);  // 00658C72 push esi
    c.ecx = c.esp + 0x1Cu;  // 00658C73 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00658C77 push ecx
    Push(c, c.eax);  // 00658C78 push eax
    Push(c, c.ecx);  // 00658C79 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 00658C7A mov ecx, [edx+0x960]
    c.eax = c.esp;  // 00658C80 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00658C82 mov [esp+0x34], esp
    Push(c, 0x60F820u);  // 00658C86 push 0x60F820
    Push(c, c.ebp);  // 00658C8B push ebp
    Push(c, c.ebp);  // 00658C8C push ebp
    Push(c, c.ebp);  // 00658C8D push ebp
    Push(c, c.ebp);  // 00658C8E push ebp
    W8(c.esp + 0x78u, uint8_t(0xEu));  // 00658C8F mov byte ptr [esp+0x78], 0x0E
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00658C94 movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 00658C9A mov [eax], ecx
    CallAt(c, 0x006603C0, 0x00658CA1);  // 00658C9C call 0x006603C0
    c.esp = c.esp + 0x24u;  // 00658CA1 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00658CA4 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00658CA8 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00658CB1);  // 00658CAC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00658CB1 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658CB5 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658CBE);  // 00658CB9 call 0x0011D640
    c.esi = R32(c.esp + 0x1Cu);  // 00658CBE mov esi, [esp+0x1C]
loc_00658CC2:
    c.edx = R32(0x921F04u);  // 00658CC2 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 00658CC8 mov eax, [edx+0x958]
    Push(c, c.esi);  // 00658CCE push esi
    Push(c, c.eax);  // 00658CCF push eax
    CallAt(c, R32(0x922530u), 0x00658CD6);  // 00658CD0 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00658CD6 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00658CF6;  // 00658CDB jz 0x00658CF6
    c.eax = R32(0x921F04u);  // 00658CDD mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x994u)));  // 00658CE2 mov cl, byte ptr [eax+0x994]
    if ((c.ecx & 0xFF) != 0) goto loc_00658CF6;  // 00658CEA jnz 0x00658CF6
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x934u)));  // 00658CEC mov cl, byte ptr [eax+0x934]
    if ((c.ecx & 0xFF) == 0) goto loc_00658D05;  // 00658CF4 jz 0x00658D05
loc_00658CF6:
    Push(c, 0x3DCCCCCDu);  // 00658CF6 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00658D00);  // 00658CFB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658D00 add esp, 0x04
    goto loc_00658CC2;  // 00658D03 jmp 0x00658CC2
loc_00658D05:
    Push(c, 0x812F3Cu);  // 00658D05 push 0x812F3C
    c.ecx = c.esp + 0x14u;  // 00658D0A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658D13);  // 00658D0E call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658D13 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 00658D18 mov eax, [eax+0x880]
    Push(c, c.ebp);  // 00658D1E push ebp
    Push(c, c.ebp);  // 00658D1F push ebp
    c.ecx = c.esp + 0x18u;  // 00658D20 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658D24 push ecx
    Push(c, c.eax);  // 00658D25 push eax
    W32(c.esp + 0x64u, 0xFu);  // 00658D26 mov dword ptr [esp+0x64], 0x0F
    CallAt(c, R32(0x92220Cu), 0x00658D34);  // 00658D2E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658D34 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658D37 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658D3B mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658D44);  // 00658D3F call 0x0011D640
    Push(c, 0x40000000u);  // 00658D44 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00658D4E);  // 00658D49 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 00658D4E mov esi, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00658D54 add esp, 0x04
    if (c.esi != c.ebp) {  // 00658D59 jz 0x00658D60
        c.esi = c.esi + 0x4u;  // 00658D5B add esi, 0x04
        goto loc_00658D62;  // 00658D5E jmp 0x00658D62
    }
    c.esi = 0u;  // 00658D60 xor esi, esi
loc_00658D62:
    c.edx = c.esp + 0x24u;  // 00658D62 lea edx, [esp+0x24]
    Push(c, 0x80F204u);  // 00658D66 push 0x80F204
    Push(c, c.edx);  // 00658D6B push edx
    CallAt(c, 0x0011D890, 0x00658D71);  // 00658D6C call 0x0011D890
    c.eax = R32(c.eax);  // 00658D71 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00658D73 mov ecx, [esi]
    Push(c, c.eax);  // 00658D75 push eax
    Push(c, c.ecx);  // 00658D76 push ecx
    CallAt(c, R32(0x9221A4u), 0x00658D7D);  // 00658D77 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00658D7D add esp, 0x10
    Push(c, 0x812F20u);  // 00658D80 push 0x812F20
    c.ecx = c.esp + 0x14u;  // 00658D85 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658D8E);  // 00658D89 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658D8E mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x958u);  // 00658D93 mov eax, [eax+0x958]
    Push(c, c.ebp);  // 00658D99 push ebp
    Push(c, c.ebp);  // 00658D9A push ebp
    c.ecx = c.esp + 0x18u;  // 00658D9B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658D9F push ecx
    Push(c, c.eax);  // 00658DA0 push eax
    W32(c.esp + 0x64u, 0x10u);  // 00658DA1 mov dword ptr [esp+0x64], 0x10
    CallAt(c, R32(0x92220Cu), 0x00658DAF);  // 00658DA9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658DAF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658DB2 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658DB6 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658DBF);  // 00658DBA call 0x0011D640
    Push(c, 0x40000000u);  // 00658DBF push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00658DC9);  // 00658DC4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658DC9 add esp, 0x04
    Push(c, 0x812F04u);  // 00658DCC push 0x812F04
    c.ecx = c.esp + 0x14u;  // 00658DD1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658DDA);  // 00658DD5 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658DDA mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00658DE0 mov eax, [edx+0x95C]
    Push(c, c.ebp);  // 00658DE6 push ebp
    Push(c, c.ebp);  // 00658DE7 push ebp
    c.ecx = c.esp + 0x18u;  // 00658DE8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658DEC push ecx
    Push(c, c.eax);  // 00658DED push eax
    W32(c.esp + 0x64u, 0x11u);  // 00658DEE mov dword ptr [esp+0x64], 0x11
    CallAt(c, R32(0x92220Cu), 0x00658DFC);  // 00658DF6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658DFC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658DFF lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658E03 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658E0C);  // 00658E07 call 0x0011D640
    Push(c, 0x3F800000u);  // 00658E0C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00658E16);  // 00658E11 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658E16 add esp, 0x04
    Push(c, 0x80E684u);  // 00658E19 push 0x80E684
    c.ecx = c.esp + 0x14u;  // 00658E1E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658E27);  // 00658E22 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658E27 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00658E2D mov eax, [edx+0x960]
    Push(c, c.ebp);  // 00658E33 push ebp
    Push(c, c.ebp);  // 00658E34 push ebp
    c.ecx = c.esp + 0x18u;  // 00658E35 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658E39 push ecx
    Push(c, c.eax);  // 00658E3A push eax
    W32(c.esp + 0x64u, 0x12u);  // 00658E3B mov dword ptr [esp+0x64], 0x12
    CallAt(c, R32(0x92220Cu), 0x00658E49);  // 00658E43 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658E49 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658E4C lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658E50 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658E59);  // 00658E54 call 0x0011D640
    Push(c, 0x3F800000u);  // 00658E59 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00658E63);  // 00658E5E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658E63 add esp, 0x04
    Push(c, 0x812EF4u);  // 00658E66 push 0x812EF4
    c.ecx = c.esp + 0x14u;  // 00658E6B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658E74);  // 00658E6F call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658E74 mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0x13u);  // 00658E7B mov dword ptr [esp+0x54], 0x13
    if (ua != ub) {  // 00658E83 jz 0x00658E8A
        c.esi = c.eax + 0x4u;  // 00658E85 lea esi, [eax+0x04]
        goto loc_00658E8C;  // 00658E88 jmp 0x00658E8C
    }
    c.esi = 0u;  // 00658E8A xor esi, esi
loc_00658E8C:
    Push(c, c.ebp);  // 00658E8C push ebp
    Push(c, c.ebp);  // 00658E8D push ebp
    Push(c, c.ebp);  // 00658E8E push ebp
    c.edx = c.esp + 0x1Cu;  // 00658E8F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00658E93 push 0xD786B4C
    Push(c, c.edx);  // 00658E98 push edx
    CallAt(c, R32(0x9221C4u), 0x00658E9F);  // 00658E99 call [0x009221C4]
    c.esi = R32(c.esi);  // 00658E9F mov esi, [esi]
    Push(c, 0x10u);  // 00658EA1 push 0x10
    c.edi = c.eax;  // 00658EA3 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00658EAB);  // 00658EA5 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00658EAB add esp, 0x18
    if (c.eax != c.ebp) {  // 00658EB0 jz 0x00658EC7
        W32(c.eax, 0x7F4A28u);  // 00658EB2 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x60F3B0u);  // 00658EB8 mov dword ptr [eax+0x04], 0x60F3B0
        W32(c.eax + 0x8u, c.esi);  // 00658EBF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00658EC2 mov [eax+0x0C], edi
        goto loc_00658EC9;  // 00658EC5 jmp 0x00658EC9
    }
    c.eax = 0u;  // 00658EC7 xor eax, eax
loc_00658EC9:
    Push(c, c.ebp);  // 00658EC9 push ebp
    Push(c, c.eax);  // 00658ECA push eax
    Push(c, c.esi);  // 00658ECB push esi
    Push(c, c.ebp);  // 00658ECC push ebp
    Push(c, c.ebp);  // 00658ECD push ebp
    Push(c, c.ebp);  // 00658ECE push ebp
    CallAt(c, R32(0x92216Cu), 0x00658ED5);  // 00658ECF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00658ED5 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00658ED8 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00658EDC mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00658EE9);  // 00658EE4 call 0x0011D640
    Push(c, 0x812EF4u);  // 00658EE9 push 0x812EF4
    c.ecx = c.esp + 0x14u;  // 00658EEE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658EF7);  // 00658EF2 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658EF7 mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0x14u);  // 00658EFE mov dword ptr [esp+0x54], 0x14
    if (ua != ub) {  // 00658F06 jz 0x00658F0D
        c.esi = c.eax + 0x4u;  // 00658F08 lea esi, [eax+0x04]
        goto loc_00658F0F;  // 00658F0B jmp 0x00658F0F
    }
    c.esi = 0u;  // 00658F0D xor esi, esi
loc_00658F0F:
    Push(c, c.ebp);  // 00658F0F push ebp
    Push(c, c.ebp);  // 00658F10 push ebp
    Push(c, c.ebp);  // 00658F11 push ebp
    c.eax = c.esp + 0x1Cu;  // 00658F12 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00658F16 push 0xD786B4C
    Push(c, c.eax);  // 00658F1B push eax
    CallAt(c, R32(0x9221C4u), 0x00658F22);  // 00658F1C call [0x009221C4]
    c.esi = R32(c.esi);  // 00658F22 mov esi, [esi]
    Push(c, 0x10u);  // 00658F24 push 0x10
    c.edi = c.eax;  // 00658F26 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00658F2E);  // 00658F28 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00658F2E add esp, 0x18
    if (c.eax != c.ebp) {  // 00658F33 jz 0x00658F4A
        W32(c.eax, 0x7F4A28u);  // 00658F35 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x60F460u);  // 00658F3B mov dword ptr [eax+0x04], 0x60F460
        W32(c.eax + 0x8u, c.esi);  // 00658F42 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00658F45 mov [eax+0x0C], edi
        goto loc_00658F4C;  // 00658F48 jmp 0x00658F4C
    }
    c.eax = 0u;  // 00658F4A xor eax, eax
loc_00658F4C:
    Push(c, c.ebp);  // 00658F4C push ebp
    Push(c, c.eax);  // 00658F4D push eax
    Push(c, c.esi);  // 00658F4E push esi
    Push(c, c.ebp);  // 00658F4F push ebp
    Push(c, c.ebp);  // 00658F50 push ebp
    Push(c, c.ebp);  // 00658F51 push ebp
    CallAt(c, R32(0x92216Cu), 0x00658F58);  // 00658F52 call [0x0092216C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00658F58 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00658F5B add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00658F5E lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658F62 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658F6B);  // 00658F66 call 0x0011D640
    Push(c, 0x40C00000u);  // 00658F6B push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x00658F75);  // 00658F70 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658F75 add esp, 0x04
    Push(c, 0x812ED8u);  // 00658F78 push 0x812ED8
    c.ecx = c.esp + 0x18u;  // 00658F7D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00658F86);  // 00658F81 call 0x0011EB50
    c.esi = c.eax;  // 00658F86 mov esi, eax
    c.ebx = 0x15u;  // 00658F88 mov ebx, 0x15
    Push(c, 0x812EC0u);  // 00658F8D push 0x812EC0
    c.ecx = c.esp + 0x1Cu;  // 00658F92 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ebx);  // 00658F96 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x00658F9F);  // 00658F9A call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658F9F mov edx, [0x00921F04]
    LoadSS(c, 0, R32(0x83EB20u));  // 00658FA5 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 00658FAD push esi
    c.ecx = c.esp + 0x20u;  // 00658FAE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00658FB2 push ecx
    Push(c, c.eax);  // 00658FB3 push eax
    Push(c, c.ecx);  // 00658FB4 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 00658FB5 mov ecx, [edx+0x960]
    c.eax = c.esp;  // 00658FBB mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00658FBD mov [esp+0x34], esp
    Push(c, 0x60F820u);  // 00658FC1 push 0x60F820
    Push(c, c.ebp);  // 00658FC6 push ebp
    Push(c, c.ebp);  // 00658FC7 push ebp
    Push(c, c.ebp);  // 00658FC8 push ebp
    Push(c, c.ebp);  // 00658FC9 push ebp
    W8(c.esp + 0x78u, uint8_t(0x16u));  // 00658FCA mov byte ptr [esp+0x78], 0x16
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00658FCF movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 00658FD5 mov [eax], ecx
    CallAt(c, 0x006603C0, 0x00658FDC);  // 00658FD7 call 0x006603C0
    c.esp = c.esp + 0x24u;  // 00658FDC add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00658FDF lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00658FE3 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00658FEC);  // 00658FE7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00658FEC lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.edi);  // 00658FF0 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658FF9);  // 00658FF4 call 0x0011D640
    c.esi = R32(c.esp + 0x20u);  // 00658FF9 mov esi, [esp+0x20]
    c.ecx = c.ecx;  // 00658FFD lea ecx, [ecx]
loc_00659000:
    c.edx = R32(0x921F04u);  // 00659000 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 00659006 mov eax, [edx+0x958]
    Push(c, c.esi);  // 0065900C push esi
    Push(c, c.eax);  // 0065900D push eax
    CallAt(c, R32(0x922530u), 0x00659014);  // 0065900E call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00659014 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00659034;  // 00659019 jz 0x00659034
    c.eax = R32(0x921F04u);  // 0065901B mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x994u)));  // 00659020 mov cl, byte ptr [eax+0x994]
    if ((c.ecx & 0xFF) != 0) goto loc_00659034;  // 00659028 jnz 0x00659034
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x934u)));  // 0065902A mov cl, byte ptr [eax+0x934]
    if ((c.ecx & 0xFF) == 0) goto loc_00659043;  // 00659032 jz 0x00659043
loc_00659034:
    Push(c, 0x3DCCCCCDu);  // 00659034 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0065903E);  // 00659039 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0065903E add esp, 0x04
    goto loc_00659000;  // 00659041 jmp 0x00659000
loc_00659043:
    Push(c, 0x3F800000u);  // 00659043 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0065904D);  // 00659048 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 0065904D mov esi, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00659053 add esp, 0x04
    if (c.esi != c.ebp) {  // 00659058 jz 0x0065905F
        c.esi = c.esi + 0x4u;  // 0065905A add esi, 0x04
        goto loc_00659061;  // 0065905D jmp 0x00659061
    }
    c.esi = 0u;  // 0065905F xor esi, esi
loc_00659061:
    c.eax = c.esp + 0x24u;  // 00659061 lea eax, [esp+0x24]
    Push(c, 0x80ED54u);  // 00659065 push 0x80ED54
    Push(c, c.eax);  // 0065906A push eax
    CallAt(c, 0x0011D890, 0x00659070);  // 0065906B call 0x0011D890
    c.eax = R32(c.eax);  // 00659070 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00659072 mov ecx, [esi]
    Push(c, c.eax);  // 00659074 push eax
    Push(c, c.ecx);  // 00659075 push ecx
    CallAt(c, R32(0x9221A4u), 0x0065907C);  // 00659076 call [0x009221A4]
    c.ecx = R32(0x921F04u);  // 0065907C mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x958u);  // 00659082 mov eax, [ecx+0x958]
    Push(c, 0x738B1A5u);  // 00659088 push 0x738B1A5
    Push(c, 0x70B89A4u);  // 0065908D push 0x70B89A4
    Push(c, 0xC1165808u);  // 00659092 push 0xC1165808
    Push(c, c.eax);  // 00659097 push eax
    CallAt(c, R32(0x922710u), 0x0065909E);  // 00659098 call [0x00922710]
    c.edx = R32(0x921F04u);  // 0065909E mov edx, [0x00921F04]
    c.esp = c.esp + 0x20u;  // 006590A4 add esp, 0x20
    Push(c, 0x83AD18u);  // 006590A7 push 0x83AD18
    Push(c, c.ecx);  // 006590AC push ecx
    c.ecx = R32(c.edx + 0x958u);  // 006590AD mov ecx, [edx+0x958]
    c.eax = c.esp;  // 006590B3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006590B5 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006590B9 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006590C0);  // 006590BB call 0x0011E750
    c.eax = R32(0x921F04u);  // 006590C0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006590C5 add esp, 0x08
    if (c.eax != c.ebp) {  // 006590CA jz 0x006590D1
        c.esi = c.eax + 0x4u;  // 006590CC lea esi, [eax+0x04]
        goto loc_006590D3;  // 006590CF jmp 0x006590D3
    }
    c.esi = 0u;  // 006590D1 xor esi, esi
loc_006590D3:
    c.edx = c.esp + 0x24u;  // 006590D3 lea edx, [esp+0x24]
    Push(c, 0x80ED04u);  // 006590D7 push 0x80ED04
    Push(c, c.edx);  // 006590DC push edx
    CallAt(c, 0x0011D890, 0x006590E2);  // 006590DD call 0x0011D890
    c.eax = R32(c.eax);  // 006590E2 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006590E4 mov ecx, [esi]
    Push(c, c.eax);  // 006590E6 push eax
    Push(c, c.ecx);  // 006590E7 push ecx
    CallAt(c, R32(0x9221A4u), 0x006590EE);  // 006590E8 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 006590EE add esp, 0x0C
    c.ecx = c.esp;  // 006590F1 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006590F3 mov [esp+0x28], esp
    Push(c, 0x812EBCu);  // 006590F7 push 0x812EBC
    CallAt(c, 0x0011EB50, 0x00659101);  // 006590FC call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 00659101 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00659105 push eax
    CallAt(c, 0x001AA3B0, 0x0065910B);  // 00659106 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0065910B mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00659111 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00659117 push eax
    Push(c, c.ecx);  // 00659118 push ecx
    CallAt(c, R32(0x922618u), 0x0065911F);  // 00659119 call [0x00922618]
    c.eax = R32(0x921F04u);  // 0065911F mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00659124 add esp, 0x10
    if (c.eax != c.ebp) {  // 00659129 jz 0x00659130
        c.eax = c.eax + 0x4u;  // 0065912B add eax, 0x04
        goto loc_00659132;  // 0065912E jmp 0x00659132
    }
    c.eax = 0u;  // 00659130 xor eax, eax
loc_00659132:
    c.esi = R32(c.eax);  // 00659132 mov esi, [eax]
    Push(c, 0xCu);  // 00659134 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065913C);  // 00659136 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065913C add esp, 0x04
    if (c.eax != c.ebp) {  // 00659141 jz 0x00659155
        W32(c.eax, 0x7F5BA0u);  // 00659143 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64CEE0u);  // 00659149 mov dword ptr [eax+0x04], 0x64CEE0
        W32(c.eax + 0x8u, c.esi);  // 00659150 mov [eax+0x08], esi
        goto loc_00659157;  // 00659153 jmp 0x00659157
    }
    c.eax = 0u;  // 00659155 xor eax, eax
loc_00659157:
    Push(c, c.ebp);  // 00659157 push ebp
    Push(c, c.eax);  // 00659158 push eax
    Push(c, c.esi);  // 00659159 push esi
    Push(c, c.ebp);  // 0065915A push ebp
    Push(c, c.ebp);  // 0065915B push ebp
    Push(c, c.ebp);  // 0065915C push ebp
    CallAt(c, R32(0x92216Cu), 0x00659163);  // 0065915D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00659163 add esp, 0x18
    W32(c.esp + 0x28u, c.ebp);  // 00659166 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0065916A mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0065916E mov [esp+0x30], ebp
    c.ebx = 0x17u;  // 00659172 mov ebx, 0x17
    Push(c, 0x83208Cu);  // 00659177 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 0065917C lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebx);  // 00659180 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x00659189);  // 00659184 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00659189 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0065918D push edx
    c.eax = c.esp + 0x2Cu;  // 0065918E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00659192 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x18u));  // 00659193 mov byte ptr [esp+0x5C], 0x18
    CallAt(c, R32(0x9223D0u), 0x0065919E);  // 00659198 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0065919E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006591A1 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006591A5 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006591AE);  // 006591A9 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 006591AE mov ecx, [esp+0x30]
    c.eax = 0u;  // 006591B2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006591B6 setnle al
    if (c.eax == c.ebp) goto loc_006592C3;  // 006591BB jz 0x006592C3
    c.edi = 0u;  // 006591C1 xor edi, edi
    c.esi = 0x1u;  // 006591C3 mov esi, 0x01
loc_006591C8:
    c.ebx = c.esi - 0x1u;  // 006591C8 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006591CD jnb 0x006591D8
        c.ecx = R32(c.esp + 0x28u);  // 006591CF mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 006591D3 lea eax, [edi+ecx*1]
        goto loc_006591EC;  // 006591D6 jmp 0x006591EC
    }
    c.edx = c.esi + 0x3u;  // 006591D8 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006591DB push edx
    Push(c, c.esi);  // 006591DC push esi
    c.ecx = c.esp + 0x30u;  // 006591DD lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006591E6);  // 006591E1 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006591E6 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 006591EA add eax, edi
loc_006591EC:
    c.ecx = R32(c.eax);  // 006591EC mov ecx, [eax]
    Push(c, c.ecx);  // 006591EE push ecx
    c.edx = c.esp + 0x44u;  // 006591EF lea edx, [esp+0x44]
    Push(c, c.edx);  // 006591F3 push edx
    CallAt(c, R32(0x922B20u), 0x006591FA);  // 006591F4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006591FA mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006591FC mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00659200 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00659203 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00659207 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 0065920A mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x38u);  // 0065920E mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 00659212 add esp, 0x08
    if (c.ebx < c.eax) {  // 00659217 jnb 0x00659222
        c.ecx = R32(c.esp + 0x28u);  // 00659219 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 0065921D lea eax, [edi+ecx*1]
        goto loc_00659236;  // 00659220 jmp 0x00659236
    }
    c.edx = c.esi + 0x3u;  // 00659222 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00659225 push edx
    Push(c, c.esi);  // 00659226 push esi
    c.ecx = c.esp + 0x30u;  // 00659227 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00659230);  // 0065922B call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00659230 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 00659234 add eax, edi
loc_00659236:
    c.ecx = R32(c.eax);  // 00659236 mov ecx, [eax]
    Push(c, c.ecx);  // 00659238 push ecx
    CallAt(c, R32(0x922B90u), 0x0065923F);  // 00659239 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0065923F add eax, 0x32
    W32(c.esp + 0x24u, c.eax);  // 00659242 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x34u);  // 00659246 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0065924A add esp, 0x04
    if (c.ebx < c.eax) {  // 0065924F jnb 0x0065925A
        c.edx = R32(c.esp + 0x28u);  // 00659251 mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 00659255 lea eax, [edi+edx*1]
        goto loc_0065926F;  // 00659258 jmp 0x0065926F
    }
    c.eax = c.esi + 0x3u;  // 0065925A lea eax, [esi+0x03]
    Push(c, c.eax);  // 0065925D push eax
    Push(c, c.esi);  // 0065925E push esi
    c.ecx = c.esp + 0x30u;  // 0065925F lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00659268);  // 00659263 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 00659268 mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 0065926C lea eax, [edi+ecx*1]
loc_0065926F:
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0065926F fild [esp+0x20]
    c.eax = R32(c.eax);  // 00659273 mov eax, [eax]
    c.edx = c.esp + 0x34u;  // 00659275 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00659279 push edx
    FstpF(c, c.esp + 0x24u);  // 0065927A fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 0065927E mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00659282 push ecx
    Push(c, c.eax);  // 00659283 push eax
    CallAt(c, R32(0x922558u), 0x0065928A);  // 00659284 call [0x00922558]
    Push(c, 0x3FC00000u);  // 0065928A push 0x3FC00000
    Push(c, 0x3DCCCCCDu);  // 0065928F push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x0065929A);  // 00659294 call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0065929A fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0065929E add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x006592A6);  // 006592A1 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x34u);  // 006592A6 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 006592AA add esp, 0x04
    c.esi = c.esi + 1u;  // 006592AD inc esi
    c.eax = 0u;  // 006592AE xor eax, eax
    c.edi = c.edi + 0x4u;  // 006592B0 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006592B3 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006592B8 setl al
    if (c.eax != c.ebp) goto loc_006591C8;  // 006592BD jnz 0x006591C8
loc_006592C3:
    c.eax = R32(c.esp + 0x28u);  // 006592C3 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 006592C9 mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 006592D1 jz 0x006592DC
        Push(c, c.eax);  // 006592D3 push eax
        CallAt(c, 0x002F5E10, 0x006592D9);  // 006592D4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006592D9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 006592DC mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 006592E0 pop edi
    c.esi = Pop(c);  // 006592E1 pop esi
    c.ebp = Pop(c);  // 006592E2 pop ebp
    W32(c.fs_base, c.ecx);  // 006592E3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006592EA pop ebx
    c.esp = c.esp + 0x48u;  // 006592EB add esp, 0x48
    return Ret(c);  // 006592EE ret
}

// BroLvl_piano_lupo_Event5MedicMoveUp_WaitLoop_658977 (00658977): a piece of BroLvl_piano_lupo_Event5MedicMoveUp (+0x327); the texts PIA_ADDL05_HAW_OKAllclear, PIA_ADDL07_MED_Movinup, medic moveup 4, PIA_ADDL03_HAW_Suppressth, PIA_E05L18_WOU_MEDIC, ev5_mg_targ2, medic moveup TBrocInt(5), BAN_DEN_BLO_Onyourrigh, PIA_ADDL06_HAW_Getmovin, medic moveup 5, PIA_ADDL08_MED_Advancing, PIA_E05L19_WOU_MEDICHURRY, SQD_DEN_MVT_08_MoveMove, ev5_mg_targ3, medic moveup TBrocInt(6), BAN_DEN_HAW_Keepyourhe, medic moveup 6, goal, ev5_mg end, 110, axis; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_HashName, Scr_StartThread_ent_str_f_f_PIANLUPO_6603C0, ScrWait_NotifyName, BroScr_GetFriendlyChainNode, DynArray_Resize, Scr_Free; the script interface's 0x922530, 0x92220C, 0x9221A4, 0x9221C4, 0x922928, 0x92216C, 0x922710, 0x922618, 0x9223D0, 0x922B20, 0x922B90, 0x922558, 0x922238; a loop
void BroLvl_piano_lupo_Event5MedicMoveUp_WaitLoop_658977(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00658977 lea esp, [esp]
    c.edi = c.edi;  // 0065897E mov edi, edi
loc_00658980:
    c.eax = R32(0x921F04u);  // 00658980 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x958u);  // 00658985 mov eax, [eax+0x958]
    Push(c, c.ebp);  // 0065898B push ebp
    Push(c, c.eax);  // 0065898C push eax
    CallAt(c, R32(0x922530u), 0x00658993);  // 0065898D call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00658993 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006589C0;  // 00658998 jz 0x006589C0
    c.ecx = R32(0x921F04u);  // 0065899A mov ecx, [0x00921F04]
    W8(c.ecx + 0x920u, uint8_t(0x1u));  // 006589A0 mov byte ptr [ecx+0x920], 0x01
    c.eax = R32(0x921F04u);  // 006589A7 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x994u)));  // 006589AC mov cl, byte ptr [eax+0x994]
    if ((c.ecx & 0xFF) != 0) goto loc_006589C0;  // 006589B4 jnz 0x006589C0
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x934u)));  // 006589B6 mov cl, byte ptr [eax+0x934]
    if ((c.ecx & 0xFF) == 0) goto loc_006589CF;  // 006589BE jz 0x006589CF
loc_006589C0:
    Push(c, 0x3DCCCCCDu);  // 006589C0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006589CA);  // 006589C5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006589CA add esp, 0x04
    goto loc_00658980;  // 006589CD jmp 0x00658980
loc_006589CF:
    Push(c, 0x812FE4u);  // 006589CF push 0x812FE4
    c.ecx = c.esp + 0x14u;  // 006589D4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006589DD);  // 006589D8 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006589DD mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 006589E3 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 006589E9 push 0x00
    Push(c, 0x0u);  // 006589EB push 0x00
    c.ecx = c.esp + 0x18u;  // 006589ED lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006589F1 push ecx
    Push(c, c.eax);  // 006589F2 push eax
    W32(c.esp + 0x64u, 0x7u);  // 006589F3 mov dword ptr [esp+0x64], 0x07
    CallAt(c, R32(0x92220Cu), 0x00658A01);  // 006589FB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658A01 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658A04 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658A08 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658A11);  // 00658A0C call 0x0011D640
    Push(c, 0x40000000u);  // 00658A11 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00658A1B);  // 00658A16 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658A1B add esp, 0x04
    Push(c, 0x812FCCu);  // 00658A1E push 0x812FCC
    c.ecx = c.esp + 0x14u;  // 00658A23 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658A2C);  // 00658A27 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658A2C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 00658A32 mov eax, [edx+0x958]
    Push(c, 0x0u);  // 00658A38 push 0x00
    Push(c, 0x0u);  // 00658A3A push 0x00
    c.ecx = c.esp + 0x18u;  // 00658A3C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658A40 push ecx
    Push(c, c.eax);  // 00658A41 push eax
    W32(c.esp + 0x64u, 0x8u);  // 00658A42 mov dword ptr [esp+0x64], 0x08
    CallAt(c, R32(0x92220Cu), 0x00658A50);  // 00658A4A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658A50 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658A53 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658A57 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658A60);  // 00658A5B call 0x0011D640
    c.esi = R32(0x921F04u);  // 00658A60 mov esi, [0x00921F04]
    if (c.esi != 0) {  // 00658A68 jz 0x00658A6F
        c.esi = c.esi + 0x4u;  // 00658A6A add esi, 0x04
        goto loc_00658A71;  // 00658A6D jmp 0x00658A71
    }
    c.esi = 0u;  // 00658A6F xor esi, esi
loc_00658A71:
    c.edx = c.esp + 0x24u;  // 00658A71 lea edx, [esp+0x24]
    Push(c, 0x80F224u);  // 00658A75 push 0x80F224
    Push(c, c.edx);  // 00658A7A push edx
    CallAt(c, 0x0011D890, 0x00658A80);  // 00658A7B call 0x0011D890
    c.eax = R32(c.eax);  // 00658A80 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00658A82 mov ecx, [esi]
    Push(c, c.eax);  // 00658A84 push eax
    Push(c, c.ecx);  // 00658A85 push ecx
    CallAt(c, R32(0x9221A4u), 0x00658A8C);  // 00658A86 call [0x009221A4]
    Push(c, 0x40000000u);  // 00658A8C push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00658A96);  // 00658A91 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00658A96 add esp, 0x14
    Push(c, 0x812FB0u);  // 00658A99 push 0x812FB0
    c.ecx = c.esp + 0x14u;  // 00658A9E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658AA7);  // 00658AA2 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658AA7 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 00658AAC mov eax, [eax+0x880]
    Push(c, 0x0u);  // 00658AB2 push 0x00
    Push(c, 0x0u);  // 00658AB4 push 0x00
    c.ecx = c.esp + 0x18u;  // 00658AB6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658ABA push ecx
    Push(c, c.eax);  // 00658ABB push eax
    W32(c.esp + 0x64u, 0x9u);  // 00658ABC mov dword ptr [esp+0x64], 0x09
    CallAt(c, R32(0x92220Cu), 0x00658ACA);  // 00658AC4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658ACA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658ACD lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658AD1 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658ADA);  // 00658AD5 call 0x0011D640
    Push(c, 0x3F800000u);  // 00658ADA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00658AE4);  // 00658ADF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658AE4 add esp, 0x04
    Push(c, 0x812F98u);  // 00658AE7 push 0x812F98
    c.ecx = c.esp + 0x14u;  // 00658AEC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658AF5);  // 00658AF0 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658AF5 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00658AFB mov eax, [edx+0x95C]
    Push(c, 0x0u);  // 00658B01 push 0x00
    Push(c, 0x0u);  // 00658B03 push 0x00
    c.ecx = c.esp + 0x18u;  // 00658B05 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658B09 push ecx
    Push(c, c.eax);  // 00658B0A push eax
    W32(c.esp + 0x64u, 0xAu);  // 00658B0B mov dword ptr [esp+0x64], 0x0A
    CallAt(c, R32(0x92220Cu), 0x00658B19);  // 00658B13 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658B19 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658B1C lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658B20 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658B29);  // 00658B24 call 0x0011D640
    Push(c, 0x812F88u);  // 00658B29 push 0x812F88
    c.ecx = c.esp + 0x14u;  // 00658B2E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658B37);  // 00658B32 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658B37 mov eax, [0x00921F04]
    ua = c.eax;
    W32(c.esp + 0x54u, 0xBu);  // 00658B3E mov dword ptr [esp+0x54], 0x0B
    if (ua != 0) {  // 00658B46 jz 0x00658B4D
        c.esi = c.eax + 0x4u;  // 00658B48 lea esi, [eax+0x04]
        goto loc_00658B4F;  // 00658B4B jmp 0x00658B4F
    }
    c.esi = 0u;  // 00658B4D xor esi, esi
loc_00658B4F:
    c.ebp = 0u;  // 00658B4F xor ebp, ebp
    Push(c, c.ebp);  // 00658B51 push ebp
    Push(c, c.ebp);  // 00658B52 push ebp
    Push(c, c.ebp);  // 00658B53 push ebp
    c.edx = c.esp + 0x1Cu;  // 00658B54 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00658B58 push 0xD786B4C
    Push(c, c.edx);  // 00658B5D push edx
    CallAt(c, R32(0x9221C4u), 0x00658B64);  // 00658B5E call [0x009221C4]
    c.esi = R32(c.esi);  // 00658B64 mov esi, [esi]
    Push(c, 0x10u);  // 00658B66 push 0x10
    c.edi = c.eax;  // 00658B68 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00658B70);  // 00658B6A call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00658B70 add esp, 0x18
    if (c.eax != c.ebp) {  // 00658B75 jz 0x00658B8C
        W32(c.eax, 0x7F4A28u);  // 00658B77 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x60F3B0u);  // 00658B7D mov dword ptr [eax+0x04], 0x60F3B0
        W32(c.eax + 0x8u, c.esi);  // 00658B84 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00658B87 mov [eax+0x0C], edi
        goto loc_00658B8E;  // 00658B8A jmp 0x00658B8E
    }
    c.eax = 0u;  // 00658B8C xor eax, eax
loc_00658B8E:
    Push(c, c.ebp);  // 00658B8E push ebp
    Push(c, c.eax);  // 00658B8F push eax
    Push(c, c.esi);  // 00658B90 push esi
    Push(c, c.ebp);  // 00658B91 push ebp
    Push(c, c.ebp);  // 00658B92 push ebp
    Push(c, c.ebp);  // 00658B93 push ebp
    CallAt(c, R32(0x92216Cu), 0x00658B9A);  // 00658B94 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00658B9A add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00658B9D lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00658BA1 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00658BAE);  // 00658BA9 call 0x0011D640
    Push(c, 0x812F88u);  // 00658BAE push 0x812F88
    c.ecx = c.esp + 0x14u;  // 00658BB3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658BBC);  // 00658BB7 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658BBC mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0xCu);  // 00658BC3 mov dword ptr [esp+0x54], 0x0C
    if (ua != ub) {  // 00658BCB jz 0x00658BD2
        c.esi = c.eax + 0x4u;  // 00658BCD lea esi, [eax+0x04]
        goto loc_00658BD4;  // 00658BD0 jmp 0x00658BD4
    }
    c.esi = 0u;  // 00658BD2 xor esi, esi
loc_00658BD4:
    Push(c, c.ebp);  // 00658BD4 push ebp
    Push(c, c.ebp);  // 00658BD5 push ebp
    Push(c, c.ebp);  // 00658BD6 push ebp
    c.eax = c.esp + 0x1Cu;  // 00658BD7 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00658BDB push 0xD786B4C
    Push(c, c.eax);  // 00658BE0 push eax
    CallAt(c, R32(0x9221C4u), 0x00658BE7);  // 00658BE1 call [0x009221C4]
    c.esi = R32(c.esi);  // 00658BE7 mov esi, [esi]
    Push(c, 0x10u);  // 00658BE9 push 0x10
    c.edi = c.eax;  // 00658BEB mov edi, eax
    CallAt(c, R32(0x922928u), 0x00658BF3);  // 00658BED call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00658BF3 add esp, 0x18
    if (c.eax != c.ebp) {  // 00658BF8 jz 0x00658C0F
        W32(c.eax, 0x7F4A28u);  // 00658BFA mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x60F460u);  // 00658C00 mov dword ptr [eax+0x04], 0x60F460
        W32(c.eax + 0x8u, c.esi);  // 00658C07 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00658C0A mov [eax+0x0C], edi
        goto loc_00658C11;  // 00658C0D jmp 0x00658C11
    }
    c.eax = 0u;  // 00658C0F xor eax, eax
loc_00658C11:
    Push(c, c.ebp);  // 00658C11 push ebp
    Push(c, c.eax);  // 00658C12 push eax
    Push(c, c.esi);  // 00658C13 push esi
    Push(c, c.ebp);  // 00658C14 push ebp
    Push(c, c.ebp);  // 00658C15 push ebp
    Push(c, c.ebp);  // 00658C16 push ebp
    CallAt(c, R32(0x92216Cu), 0x00658C1D);  // 00658C17 call [0x0092216C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00658C1D or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00658C20 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00658C23 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658C27 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658C30);  // 00658C2B call 0x0011D640
    Push(c, 0x40C00000u);  // 00658C30 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x00658C3A);  // 00658C35 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658C3A add esp, 0x04
    Push(c, 0x812F6Cu);  // 00658C3D push 0x812F6C
    c.ecx = c.esp + 0x14u;  // 00658C42 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658C4B);  // 00658C46 call 0x0011EB50
    c.esi = c.eax;  // 00658C4B mov esi, eax
    c.ebx = 0xDu;  // 00658C4D mov ebx, 0x0D
    Push(c, 0x812F54u);  // 00658C52 push 0x812F54
    c.ecx = c.esp + 0x18u;  // 00658C57 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 00658C5B mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x00658C64);  // 00658C5F call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658C64 mov edx, [0x00921F04]
    LoadSS(c, 0, R32(0x83EB98u));  // 00658C6A movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.esi);  // 00658C72 push esi
    c.ecx = c.esp + 0x1Cu;  // 00658C73 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00658C77 push ecx
    Push(c, c.eax);  // 00658C78 push eax
    Push(c, c.ecx);  // 00658C79 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 00658C7A mov ecx, [edx+0x960]
    c.eax = c.esp;  // 00658C80 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00658C82 mov [esp+0x34], esp
    Push(c, 0x60F820u);  // 00658C86 push 0x60F820
    Push(c, c.ebp);  // 00658C8B push ebp
    Push(c, c.ebp);  // 00658C8C push ebp
    Push(c, c.ebp);  // 00658C8D push ebp
    Push(c, c.ebp);  // 00658C8E push ebp
    W8(c.esp + 0x78u, uint8_t(0xEu));  // 00658C8F mov byte ptr [esp+0x78], 0x0E
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00658C94 movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 00658C9A mov [eax], ecx
    CallAt(c, 0x006603C0, 0x00658CA1);  // 00658C9C call 0x006603C0
    c.esp = c.esp + 0x24u;  // 00658CA1 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00658CA4 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00658CA8 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00658CB1);  // 00658CAC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00658CB1 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658CB5 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658CBE);  // 00658CB9 call 0x0011D640
    c.esi = R32(c.esp + 0x1Cu);  // 00658CBE mov esi, [esp+0x1C]
loc_00658CC2:
    c.edx = R32(0x921F04u);  // 00658CC2 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 00658CC8 mov eax, [edx+0x958]
    Push(c, c.esi);  // 00658CCE push esi
    Push(c, c.eax);  // 00658CCF push eax
    CallAt(c, R32(0x922530u), 0x00658CD6);  // 00658CD0 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00658CD6 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00658CF6;  // 00658CDB jz 0x00658CF6
    c.eax = R32(0x921F04u);  // 00658CDD mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x994u)));  // 00658CE2 mov cl, byte ptr [eax+0x994]
    if ((c.ecx & 0xFF) != 0) goto loc_00658CF6;  // 00658CEA jnz 0x00658CF6
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x934u)));  // 00658CEC mov cl, byte ptr [eax+0x934]
    if ((c.ecx & 0xFF) == 0) goto loc_00658D05;  // 00658CF4 jz 0x00658D05
loc_00658CF6:
    Push(c, 0x3DCCCCCDu);  // 00658CF6 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00658D00);  // 00658CFB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658D00 add esp, 0x04
    goto loc_00658CC2;  // 00658D03 jmp 0x00658CC2
loc_00658D05:
    Push(c, 0x812F3Cu);  // 00658D05 push 0x812F3C
    c.ecx = c.esp + 0x14u;  // 00658D0A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658D13);  // 00658D0E call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658D13 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 00658D18 mov eax, [eax+0x880]
    Push(c, c.ebp);  // 00658D1E push ebp
    Push(c, c.ebp);  // 00658D1F push ebp
    c.ecx = c.esp + 0x18u;  // 00658D20 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658D24 push ecx
    Push(c, c.eax);  // 00658D25 push eax
    W32(c.esp + 0x64u, 0xFu);  // 00658D26 mov dword ptr [esp+0x64], 0x0F
    CallAt(c, R32(0x92220Cu), 0x00658D34);  // 00658D2E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658D34 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658D37 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658D3B mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658D44);  // 00658D3F call 0x0011D640
    Push(c, 0x40000000u);  // 00658D44 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00658D4E);  // 00658D49 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 00658D4E mov esi, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00658D54 add esp, 0x04
    if (c.esi != c.ebp) {  // 00658D59 jz 0x00658D60
        c.esi = c.esi + 0x4u;  // 00658D5B add esi, 0x04
        goto loc_00658D62;  // 00658D5E jmp 0x00658D62
    }
    c.esi = 0u;  // 00658D60 xor esi, esi
loc_00658D62:
    c.edx = c.esp + 0x24u;  // 00658D62 lea edx, [esp+0x24]
    Push(c, 0x80F204u);  // 00658D66 push 0x80F204
    Push(c, c.edx);  // 00658D6B push edx
    CallAt(c, 0x0011D890, 0x00658D71);  // 00658D6C call 0x0011D890
    c.eax = R32(c.eax);  // 00658D71 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00658D73 mov ecx, [esi]
    Push(c, c.eax);  // 00658D75 push eax
    Push(c, c.ecx);  // 00658D76 push ecx
    CallAt(c, R32(0x9221A4u), 0x00658D7D);  // 00658D77 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00658D7D add esp, 0x10
    Push(c, 0x812F20u);  // 00658D80 push 0x812F20
    c.ecx = c.esp + 0x14u;  // 00658D85 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658D8E);  // 00658D89 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658D8E mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x958u);  // 00658D93 mov eax, [eax+0x958]
    Push(c, c.ebp);  // 00658D99 push ebp
    Push(c, c.ebp);  // 00658D9A push ebp
    c.ecx = c.esp + 0x18u;  // 00658D9B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658D9F push ecx
    Push(c, c.eax);  // 00658DA0 push eax
    W32(c.esp + 0x64u, 0x10u);  // 00658DA1 mov dword ptr [esp+0x64], 0x10
    CallAt(c, R32(0x92220Cu), 0x00658DAF);  // 00658DA9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658DAF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658DB2 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658DB6 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658DBF);  // 00658DBA call 0x0011D640
    Push(c, 0x40000000u);  // 00658DBF push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00658DC9);  // 00658DC4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658DC9 add esp, 0x04
    Push(c, 0x812F04u);  // 00658DCC push 0x812F04
    c.ecx = c.esp + 0x14u;  // 00658DD1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658DDA);  // 00658DD5 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658DDA mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00658DE0 mov eax, [edx+0x95C]
    Push(c, c.ebp);  // 00658DE6 push ebp
    Push(c, c.ebp);  // 00658DE7 push ebp
    c.ecx = c.esp + 0x18u;  // 00658DE8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658DEC push ecx
    Push(c, c.eax);  // 00658DED push eax
    W32(c.esp + 0x64u, 0x11u);  // 00658DEE mov dword ptr [esp+0x64], 0x11
    CallAt(c, R32(0x92220Cu), 0x00658DFC);  // 00658DF6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658DFC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658DFF lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658E03 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658E0C);  // 00658E07 call 0x0011D640
    Push(c, 0x3F800000u);  // 00658E0C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00658E16);  // 00658E11 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658E16 add esp, 0x04
    Push(c, 0x80E684u);  // 00658E19 push 0x80E684
    c.ecx = c.esp + 0x14u;  // 00658E1E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658E27);  // 00658E22 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658E27 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00658E2D mov eax, [edx+0x960]
    Push(c, c.ebp);  // 00658E33 push ebp
    Push(c, c.ebp);  // 00658E34 push ebp
    c.ecx = c.esp + 0x18u;  // 00658E35 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658E39 push ecx
    Push(c, c.eax);  // 00658E3A push eax
    W32(c.esp + 0x64u, 0x12u);  // 00658E3B mov dword ptr [esp+0x64], 0x12
    CallAt(c, R32(0x92220Cu), 0x00658E49);  // 00658E43 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00658E49 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00658E4C lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658E50 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658E59);  // 00658E54 call 0x0011D640
    Push(c, 0x3F800000u);  // 00658E59 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00658E63);  // 00658E5E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658E63 add esp, 0x04
    Push(c, 0x812EF4u);  // 00658E66 push 0x812EF4
    c.ecx = c.esp + 0x14u;  // 00658E6B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658E74);  // 00658E6F call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658E74 mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0x13u);  // 00658E7B mov dword ptr [esp+0x54], 0x13
    if (ua != ub) {  // 00658E83 jz 0x00658E8A
        c.esi = c.eax + 0x4u;  // 00658E85 lea esi, [eax+0x04]
        goto loc_00658E8C;  // 00658E88 jmp 0x00658E8C
    }
    c.esi = 0u;  // 00658E8A xor esi, esi
loc_00658E8C:
    Push(c, c.ebp);  // 00658E8C push ebp
    Push(c, c.ebp);  // 00658E8D push ebp
    Push(c, c.ebp);  // 00658E8E push ebp
    c.edx = c.esp + 0x1Cu;  // 00658E8F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00658E93 push 0xD786B4C
    Push(c, c.edx);  // 00658E98 push edx
    CallAt(c, R32(0x9221C4u), 0x00658E9F);  // 00658E99 call [0x009221C4]
    c.esi = R32(c.esi);  // 00658E9F mov esi, [esi]
    Push(c, 0x10u);  // 00658EA1 push 0x10
    c.edi = c.eax;  // 00658EA3 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00658EAB);  // 00658EA5 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00658EAB add esp, 0x18
    if (c.eax != c.ebp) {  // 00658EB0 jz 0x00658EC7
        W32(c.eax, 0x7F4A28u);  // 00658EB2 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x60F3B0u);  // 00658EB8 mov dword ptr [eax+0x04], 0x60F3B0
        W32(c.eax + 0x8u, c.esi);  // 00658EBF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00658EC2 mov [eax+0x0C], edi
        goto loc_00658EC9;  // 00658EC5 jmp 0x00658EC9
    }
    c.eax = 0u;  // 00658EC7 xor eax, eax
loc_00658EC9:
    Push(c, c.ebp);  // 00658EC9 push ebp
    Push(c, c.eax);  // 00658ECA push eax
    Push(c, c.esi);  // 00658ECB push esi
    Push(c, c.ebp);  // 00658ECC push ebp
    Push(c, c.ebp);  // 00658ECD push ebp
    Push(c, c.ebp);  // 00658ECE push ebp
    CallAt(c, R32(0x92216Cu), 0x00658ED5);  // 00658ECF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00658ED5 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00658ED8 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00658EDC mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00658EE9);  // 00658EE4 call 0x0011D640
    Push(c, 0x812EF4u);  // 00658EE9 push 0x812EF4
    c.ecx = c.esp + 0x14u;  // 00658EEE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00658EF7);  // 00658EF2 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00658EF7 mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0x14u);  // 00658EFE mov dword ptr [esp+0x54], 0x14
    if (ua != ub) {  // 00658F06 jz 0x00658F0D
        c.esi = c.eax + 0x4u;  // 00658F08 lea esi, [eax+0x04]
        goto loc_00658F0F;  // 00658F0B jmp 0x00658F0F
    }
    c.esi = 0u;  // 00658F0D xor esi, esi
loc_00658F0F:
    Push(c, c.ebp);  // 00658F0F push ebp
    Push(c, c.ebp);  // 00658F10 push ebp
    Push(c, c.ebp);  // 00658F11 push ebp
    c.eax = c.esp + 0x1Cu;  // 00658F12 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00658F16 push 0xD786B4C
    Push(c, c.eax);  // 00658F1B push eax
    CallAt(c, R32(0x9221C4u), 0x00658F22);  // 00658F1C call [0x009221C4]
    c.esi = R32(c.esi);  // 00658F22 mov esi, [esi]
    Push(c, 0x10u);  // 00658F24 push 0x10
    c.edi = c.eax;  // 00658F26 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00658F2E);  // 00658F28 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00658F2E add esp, 0x18
    if (c.eax != c.ebp) {  // 00658F33 jz 0x00658F4A
        W32(c.eax, 0x7F4A28u);  // 00658F35 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x60F460u);  // 00658F3B mov dword ptr [eax+0x04], 0x60F460
        W32(c.eax + 0x8u, c.esi);  // 00658F42 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00658F45 mov [eax+0x0C], edi
        goto loc_00658F4C;  // 00658F48 jmp 0x00658F4C
    }
    c.eax = 0u;  // 00658F4A xor eax, eax
loc_00658F4C:
    Push(c, c.ebp);  // 00658F4C push ebp
    Push(c, c.eax);  // 00658F4D push eax
    Push(c, c.esi);  // 00658F4E push esi
    Push(c, c.ebp);  // 00658F4F push ebp
    Push(c, c.ebp);  // 00658F50 push ebp
    Push(c, c.ebp);  // 00658F51 push ebp
    CallAt(c, R32(0x92216Cu), 0x00658F58);  // 00658F52 call [0x0092216C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00658F58 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00658F5B add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00658F5E lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00658F62 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658F6B);  // 00658F66 call 0x0011D640
    Push(c, 0x40C00000u);  // 00658F6B push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x00658F75);  // 00658F70 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00658F75 add esp, 0x04
    Push(c, 0x812ED8u);  // 00658F78 push 0x812ED8
    c.ecx = c.esp + 0x18u;  // 00658F7D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00658F86);  // 00658F81 call 0x0011EB50
    c.esi = c.eax;  // 00658F86 mov esi, eax
    c.ebx = 0x15u;  // 00658F88 mov ebx, 0x15
    Push(c, 0x812EC0u);  // 00658F8D push 0x812EC0
    c.ecx = c.esp + 0x1Cu;  // 00658F92 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ebx);  // 00658F96 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x00658F9F);  // 00658F9A call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00658F9F mov edx, [0x00921F04]
    LoadSS(c, 0, R32(0x83EB20u));  // 00658FA5 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 00658FAD push esi
    c.ecx = c.esp + 0x20u;  // 00658FAE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00658FB2 push ecx
    Push(c, c.eax);  // 00658FB3 push eax
    Push(c, c.ecx);  // 00658FB4 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 00658FB5 mov ecx, [edx+0x960]
    c.eax = c.esp;  // 00658FBB mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00658FBD mov [esp+0x34], esp
    Push(c, 0x60F820u);  // 00658FC1 push 0x60F820
    Push(c, c.ebp);  // 00658FC6 push ebp
    Push(c, c.ebp);  // 00658FC7 push ebp
    Push(c, c.ebp);  // 00658FC8 push ebp
    Push(c, c.ebp);  // 00658FC9 push ebp
    W8(c.esp + 0x78u, uint8_t(0x16u));  // 00658FCA mov byte ptr [esp+0x78], 0x16
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00658FCF movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 00658FD5 mov [eax], ecx
    CallAt(c, 0x006603C0, 0x00658FDC);  // 00658FD7 call 0x006603C0
    c.esp = c.esp + 0x24u;  // 00658FDC add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00658FDF lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00658FE3 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00658FEC);  // 00658FE7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00658FEC lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.edi);  // 00658FF0 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00658FF9);  // 00658FF4 call 0x0011D640
    c.esi = R32(c.esp + 0x20u);  // 00658FF9 mov esi, [esp+0x20]
    c.ecx = c.ecx;  // 00658FFD lea ecx, [ecx]
loc_00659000:
    c.edx = R32(0x921F04u);  // 00659000 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 00659006 mov eax, [edx+0x958]
    Push(c, c.esi);  // 0065900C push esi
    Push(c, c.eax);  // 0065900D push eax
    CallAt(c, R32(0x922530u), 0x00659014);  // 0065900E call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00659014 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00659034;  // 00659019 jz 0x00659034
    c.eax = R32(0x921F04u);  // 0065901B mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x994u)));  // 00659020 mov cl, byte ptr [eax+0x994]
    if ((c.ecx & 0xFF) != 0) goto loc_00659034;  // 00659028 jnz 0x00659034
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x934u)));  // 0065902A mov cl, byte ptr [eax+0x934]
    if ((c.ecx & 0xFF) == 0) goto loc_00659043;  // 00659032 jz 0x00659043
loc_00659034:
    Push(c, 0x3DCCCCCDu);  // 00659034 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0065903E);  // 00659039 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0065903E add esp, 0x04
    goto loc_00659000;  // 00659041 jmp 0x00659000
loc_00659043:
    Push(c, 0x3F800000u);  // 00659043 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0065904D);  // 00659048 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 0065904D mov esi, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00659053 add esp, 0x04
    if (c.esi != c.ebp) {  // 00659058 jz 0x0065905F
        c.esi = c.esi + 0x4u;  // 0065905A add esi, 0x04
        goto loc_00659061;  // 0065905D jmp 0x00659061
    }
    c.esi = 0u;  // 0065905F xor esi, esi
loc_00659061:
    c.eax = c.esp + 0x24u;  // 00659061 lea eax, [esp+0x24]
    Push(c, 0x80ED54u);  // 00659065 push 0x80ED54
    Push(c, c.eax);  // 0065906A push eax
    CallAt(c, 0x0011D890, 0x00659070);  // 0065906B call 0x0011D890
    c.eax = R32(c.eax);  // 00659070 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00659072 mov ecx, [esi]
    Push(c, c.eax);  // 00659074 push eax
    Push(c, c.ecx);  // 00659075 push ecx
    CallAt(c, R32(0x9221A4u), 0x0065907C);  // 00659076 call [0x009221A4]
    c.ecx = R32(0x921F04u);  // 0065907C mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x958u);  // 00659082 mov eax, [ecx+0x958]
    Push(c, 0x738B1A5u);  // 00659088 push 0x738B1A5
    Push(c, 0x70B89A4u);  // 0065908D push 0x70B89A4
    Push(c, 0xC1165808u);  // 00659092 push 0xC1165808
    Push(c, c.eax);  // 00659097 push eax
    CallAt(c, R32(0x922710u), 0x0065909E);  // 00659098 call [0x00922710]
    c.edx = R32(0x921F04u);  // 0065909E mov edx, [0x00921F04]
    c.esp = c.esp + 0x20u;  // 006590A4 add esp, 0x20
    Push(c, 0x83AD18u);  // 006590A7 push 0x83AD18
    Push(c, c.ecx);  // 006590AC push ecx
    c.ecx = R32(c.edx + 0x958u);  // 006590AD mov ecx, [edx+0x958]
    c.eax = c.esp;  // 006590B3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006590B5 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006590B9 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006590C0);  // 006590BB call 0x0011E750
    c.eax = R32(0x921F04u);  // 006590C0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006590C5 add esp, 0x08
    if (c.eax != c.ebp) {  // 006590CA jz 0x006590D1
        c.esi = c.eax + 0x4u;  // 006590CC lea esi, [eax+0x04]
        goto loc_006590D3;  // 006590CF jmp 0x006590D3
    }
    c.esi = 0u;  // 006590D1 xor esi, esi
loc_006590D3:
    c.edx = c.esp + 0x24u;  // 006590D3 lea edx, [esp+0x24]
    Push(c, 0x80ED04u);  // 006590D7 push 0x80ED04
    Push(c, c.edx);  // 006590DC push edx
    CallAt(c, 0x0011D890, 0x006590E2);  // 006590DD call 0x0011D890
    c.eax = R32(c.eax);  // 006590E2 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006590E4 mov ecx, [esi]
    Push(c, c.eax);  // 006590E6 push eax
    Push(c, c.ecx);  // 006590E7 push ecx
    CallAt(c, R32(0x9221A4u), 0x006590EE);  // 006590E8 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 006590EE add esp, 0x0C
    c.ecx = c.esp;  // 006590F1 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006590F3 mov [esp+0x28], esp
    Push(c, 0x812EBCu);  // 006590F7 push 0x812EBC
    CallAt(c, 0x0011EB50, 0x00659101);  // 006590FC call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 00659101 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00659105 push eax
    CallAt(c, 0x001AA3B0, 0x0065910B);  // 00659106 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0065910B mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00659111 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00659117 push eax
    Push(c, c.ecx);  // 00659118 push ecx
    CallAt(c, R32(0x922618u), 0x0065911F);  // 00659119 call [0x00922618]
    c.eax = R32(0x921F04u);  // 0065911F mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00659124 add esp, 0x10
    if (c.eax != c.ebp) {  // 00659129 jz 0x00659130
        c.eax = c.eax + 0x4u;  // 0065912B add eax, 0x04
        goto loc_00659132;  // 0065912E jmp 0x00659132
    }
    c.eax = 0u;  // 00659130 xor eax, eax
loc_00659132:
    c.esi = R32(c.eax);  // 00659132 mov esi, [eax]
    Push(c, 0xCu);  // 00659134 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065913C);  // 00659136 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065913C add esp, 0x04
    if (c.eax != c.ebp) {  // 00659141 jz 0x00659155
        W32(c.eax, 0x7F5BA0u);  // 00659143 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64CEE0u);  // 00659149 mov dword ptr [eax+0x04], 0x64CEE0
        W32(c.eax + 0x8u, c.esi);  // 00659150 mov [eax+0x08], esi
        goto loc_00659157;  // 00659153 jmp 0x00659157
    }
    c.eax = 0u;  // 00659155 xor eax, eax
loc_00659157:
    Push(c, c.ebp);  // 00659157 push ebp
    Push(c, c.eax);  // 00659158 push eax
    Push(c, c.esi);  // 00659159 push esi
    Push(c, c.ebp);  // 0065915A push ebp
    Push(c, c.ebp);  // 0065915B push ebp
    Push(c, c.ebp);  // 0065915C push ebp
    CallAt(c, R32(0x92216Cu), 0x00659163);  // 0065915D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00659163 add esp, 0x18
    W32(c.esp + 0x28u, c.ebp);  // 00659166 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0065916A mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0065916E mov [esp+0x30], ebp
    c.ebx = 0x17u;  // 00659172 mov ebx, 0x17
    Push(c, 0x83208Cu);  // 00659177 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 0065917C lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebx);  // 00659180 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x00659189);  // 00659184 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00659189 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0065918D push edx
    c.eax = c.esp + 0x2Cu;  // 0065918E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00659192 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x18u));  // 00659193 mov byte ptr [esp+0x5C], 0x18
    CallAt(c, R32(0x9223D0u), 0x0065919E);  // 00659198 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0065919E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006591A1 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006591A5 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006591AE);  // 006591A9 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 006591AE mov ecx, [esp+0x30]
    c.eax = 0u;  // 006591B2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006591B6 setnle al
    if (c.eax == c.ebp) goto loc_006592C3;  // 006591BB jz 0x006592C3
    c.edi = 0u;  // 006591C1 xor edi, edi
    c.esi = 0x1u;  // 006591C3 mov esi, 0x01
loc_006591C8:
    c.ebx = c.esi - 0x1u;  // 006591C8 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006591CD jnb 0x006591D8
        c.ecx = R32(c.esp + 0x28u);  // 006591CF mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 006591D3 lea eax, [edi+ecx*1]
        goto loc_006591EC;  // 006591D6 jmp 0x006591EC
    }
    c.edx = c.esi + 0x3u;  // 006591D8 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006591DB push edx
    Push(c, c.esi);  // 006591DC push esi
    c.ecx = c.esp + 0x30u;  // 006591DD lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006591E6);  // 006591E1 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006591E6 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 006591EA add eax, edi
loc_006591EC:
    c.ecx = R32(c.eax);  // 006591EC mov ecx, [eax]
    Push(c, c.ecx);  // 006591EE push ecx
    c.edx = c.esp + 0x44u;  // 006591EF lea edx, [esp+0x44]
    Push(c, c.edx);  // 006591F3 push edx
    CallAt(c, R32(0x922B20u), 0x006591FA);  // 006591F4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006591FA mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006591FC mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00659200 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00659203 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00659207 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 0065920A mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x38u);  // 0065920E mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 00659212 add esp, 0x08
    if (c.ebx < c.eax) {  // 00659217 jnb 0x00659222
        c.ecx = R32(c.esp + 0x28u);  // 00659219 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 0065921D lea eax, [edi+ecx*1]
        goto loc_00659236;  // 00659220 jmp 0x00659236
    }
    c.edx = c.esi + 0x3u;  // 00659222 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00659225 push edx
    Push(c, c.esi);  // 00659226 push esi
    c.ecx = c.esp + 0x30u;  // 00659227 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00659230);  // 0065922B call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00659230 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 00659234 add eax, edi
loc_00659236:
    c.ecx = R32(c.eax);  // 00659236 mov ecx, [eax]
    Push(c, c.ecx);  // 00659238 push ecx
    CallAt(c, R32(0x922B90u), 0x0065923F);  // 00659239 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0065923F add eax, 0x32
    W32(c.esp + 0x24u, c.eax);  // 00659242 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x34u);  // 00659246 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0065924A add esp, 0x04
    if (c.ebx < c.eax) {  // 0065924F jnb 0x0065925A
        c.edx = R32(c.esp + 0x28u);  // 00659251 mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 00659255 lea eax, [edi+edx*1]
        goto loc_0065926F;  // 00659258 jmp 0x0065926F
    }
    c.eax = c.esi + 0x3u;  // 0065925A lea eax, [esi+0x03]
    Push(c, c.eax);  // 0065925D push eax
    Push(c, c.esi);  // 0065925E push esi
    c.ecx = c.esp + 0x30u;  // 0065925F lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00659268);  // 00659263 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 00659268 mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 0065926C lea eax, [edi+ecx*1]
loc_0065926F:
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0065926F fild [esp+0x20]
    c.eax = R32(c.eax);  // 00659273 mov eax, [eax]
    c.edx = c.esp + 0x34u;  // 00659275 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00659279 push edx
    FstpF(c, c.esp + 0x24u);  // 0065927A fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 0065927E mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00659282 push ecx
    Push(c, c.eax);  // 00659283 push eax
    CallAt(c, R32(0x922558u), 0x0065928A);  // 00659284 call [0x00922558]
    Push(c, 0x3FC00000u);  // 0065928A push 0x3FC00000
    Push(c, 0x3DCCCCCDu);  // 0065928F push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x0065929A);  // 00659294 call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0065929A fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0065929E add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x006592A6);  // 006592A1 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x34u);  // 006592A6 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 006592AA add esp, 0x04
    c.esi = c.esi + 1u;  // 006592AD inc esi
    c.eax = 0u;  // 006592AE xor eax, eax
    c.edi = c.edi + 0x4u;  // 006592B0 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006592B3 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006592B8 setl al
    if (c.eax != c.ebp) goto loc_006591C8;  // 006592BD jnz 0x006591C8
loc_006592C3:
    c.eax = R32(c.esp + 0x28u);  // 006592C3 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 006592C9 mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 006592D1 jz 0x006592DC
        Push(c, c.eax);  // 006592D3 push eax
        CallAt(c, 0x002F5E10, 0x006592D9);  // 006592D4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006592D9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 006592DC mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 006592E0 pop edi
    c.esi = Pop(c);  // 006592E1 pop esi
    c.ebp = Pop(c);  // 006592E2 pop ebp
    W32(c.fs_base, c.ecx);  // 006592E3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006592EA pop ebx
    c.esp = c.esp + 0x48u;  // 006592EB add esp, 0x48
    return Ret(c);  // 006592EE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0060C8D0) { decomp::BroLvl_piano_lupo_Ev4BridgeDestroy_WaitOnObject_60C8D0(ctx); }
DECOMP_FUNC(0060E610) { decomp::BroLvl_piano_lupo_WaitNotify_60E610(ctx); }
DECOMP_FUNC(006153D0) { decomp::BroLvl_piano_lupo_Ev8DoorOpenGoals_WaitTill_6153D0(ctx); }
DECOMP_FUNC(0061B300) { decomp::BroLvl_piano_lupo_Ev1Redshirts_WaitNotifyLoop_61B300(ctx); }
DECOMP_FUNC(00622F80) { decomp::BroLvl_piano_lupo_Ev8BunkerTouchTriggers_WaitLoop_622F80(ctx); }
DECOMP_FUNC(006241A0) { decomp::BroLvl_piano_lupo_StukaBreakApart_RunOn_6241A0(ctx); }
DECOMP_FUNC(00629980) { decomp::BroLvl_piano_lupo__event3_wave2_Wait_629980(ctx); }
DECOMP_FUNC(0062C100) { decomp::BroLvl_piano_lupo_Event6CampAi_WaitNotifyLoop_62C100(ctx); }
DECOMP_FUNC(0062D830) { decomp::BroLvl_piano_lupo_BunkerDestroy_WaitOnObjectLoop_62D830(ctx); }
DECOMP_FUNC(00630230) { decomp::BroLvl_piano_lupo__event2_house_esplode_WaitTillLoop_630230(ctx); }
DECOMP_FUNC(00637DA0) { decomp::BroLvl_piano_lupo_Event2BombdropWave2_Wait_637DA0(ctx); }
DECOMP_FUNC(0063B9D0) { decomp::BroLvl_piano_lupo_Ev3SkiptoVehicles_RunOn_63B9D0(ctx); }
DECOMP_FUNC(0063CCE0) { decomp::BroLvl_piano_lupo__event5_falling_ruins_WaitTill_63CCE0(ctx); }
DECOMP_FUNC(0063D750) { decomp::BroLvl_piano_lupo__event5_falling_ruins_WaitLoop_63D750(ctx); }
DECOMP_FUNC(0063D7BD) { decomp::BroLvl_piano_lupo__event5_falling_ruins_WaitLoop_63D7BD(ctx); }
DECOMP_FUNC(00647280) { decomp::BroLvl_piano_lupo_SkipToEvent5End_WaitTill_647280(ctx); }
DECOMP_FUNC(00647970) { decomp::BroLvl_piano_lupo_SkipToEvent5End_WaitTillLoop_647970(ctx); }
DECOMP_FUNC(0064F000) { decomp::BroLvl_piano_lupo_Ev8Bunkers_WaitTillLoop_64F000(ctx); }
DECOMP_FUNC(00658650) { decomp::BroLvl_piano_lupo_Event5MedicMoveUp_WaitLoop_658650(ctx); }
DECOMP_FUNC(00658977) { decomp::BroLvl_piano_lupo_Event5MedicMoveUp_WaitLoop_658977(ctx); }
