// agent 2, round 22: mission script presets, drafted by tools/decomp/draft.py and reviewed against the game's
// listing, register for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r22.h) and
// autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// BroScr_ApplyPreset140BD0 (00140BD0): (ent, which): for which 0..3 the entity's text field 0x62bea65 (0x458da0) set
// to that preset's string (ScriptString_SetText 0x11dd20) and five words of its 0xc4813666 struct (0x17c080: +0, +4,
// +8, +0x14, +0x18) set from the preset's globals; nothing for other values
void BroScr_ApplyPreset140BD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00140BD0 mov eax, [esp+0x08]
    ua = c.eax; ub = 0x3u;
    Push(c, c.esi);  // 00140BD7 push esi
    if (ua > ub) goto loc_00140FAB;  // 00140BD8 jnbe 0x00140FAB
    switch (R32(c.eax * 4 + 0x140FB0u)) {  // 00140BDE jmp [eax*4+0x140FB0]
    case 0x140BE5u: goto loc_00140BE5;
    case 0x140CD7u: goto loc_00140CD7;
    case 0x140DC9u: goto loc_00140DC9;
    case 0x140EBBu: goto loc_00140EBB;
    default: return Jump(c, R32(c.eax * 4 + 0x140FB0u));
    }
loc_00140BE5:
    c.esi = R32(c.esp + 0x8u);  // 00140BE5 mov esi, [esp+0x08]
    Push(c, 0x7FF368u);  // 00140BE9 push 0x7FF368
    Push(c, c.esi);  // 00140BEE push esi
    CallAt(c, 0x0011DB20, 0x00140BF4);  // 00140BEF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140BF4 add esp, 0x04
    if (c.eax == 0) {  // 00140BF9 jnz 0x00140C00
        c.eax = 0x922E94u;  // 00140BFB mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 00140C00 push 0x62BEA65
    c.ecx = c.eax;  // 00140C05 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00140C0C);  // 00140C07 call 0x00458DA0
    c.ecx = c.eax;  // 00140C0C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00140C13);  // 00140C0E call 0x0011DD20
    Push(c, c.esi);  // 00140C13 push esi
    CallAt(c, 0x0011DB20, 0x00140C19);  // 00140C14 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140C19 add esp, 0x04
    if (c.eax == 0) {  // 00140C1E jnz 0x00140C25
        c.eax = 0x922E94u;  // 00140C20 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140C25 push 0xC4813666
    c.ecx = c.eax;  // 00140C2A mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140C31);  // 00140C2C call 0x0017C080
    c.ecx = R32(0x8CD368u);  // 00140C31 mov ecx, [0x008CD368]
    Push(c, c.esi);  // 00140C37 push esi
    W32(c.eax, c.ecx);  // 00140C38 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00140C3F);  // 00140C3A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140C3F add esp, 0x04
    if (c.eax == 0) {  // 00140C44 jnz 0x00140C4B
        c.eax = 0x922E94u;  // 00140C46 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140C4B push 0xC4813666
    c.ecx = c.eax;  // 00140C50 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140C57);  // 00140C52 call 0x0017C080
    c.edx = R32(0x8CD374u);  // 00140C57 mov edx, [0x008CD374]
    Push(c, c.esi);  // 00140C5D push esi
    W32(c.eax + 0x4u, c.edx);  // 00140C5E mov [eax+0x04], edx
    CallAt(c, 0x0011DB20, 0x00140C66);  // 00140C61 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140C66 add esp, 0x04
    if (c.eax == 0) {  // 00140C6B jnz 0x00140C72
        c.eax = 0x922E94u;  // 00140C6D mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140C72 push 0xC4813666
    c.ecx = c.eax;  // 00140C77 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140C7E);  // 00140C79 call 0x0017C080
    c.ecx = R32(0x8CD350u);  // 00140C7E mov ecx, [0x008CD350]
    Push(c, c.esi);  // 00140C84 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00140C85 mov [eax+0x08], ecx
    CallAt(c, 0x0011DB20, 0x00140C8D);  // 00140C88 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140C8D add esp, 0x04
    if (c.eax == 0) {  // 00140C92 jnz 0x00140C99
        c.eax = 0x922E94u;  // 00140C94 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140C99 push 0xC4813666
    c.ecx = c.eax;  // 00140C9E mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140CA5);  // 00140CA0 call 0x0017C080
    c.edx = R32(0x8CD35Cu);  // 00140CA5 mov edx, [0x008CD35C]
    Push(c, c.esi);  // 00140CAB push esi
    W32(c.eax + 0x14u, c.edx);  // 00140CAC mov [eax+0x14], edx
    CallAt(c, 0x0011DB20, 0x00140CB4);  // 00140CAF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140CB4 add esp, 0x04
    if (c.eax == 0) {  // 00140CB9 jnz 0x00140CC0
        c.eax = 0x922E94u;  // 00140CBB mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140CC0 push 0xC4813666
    c.ecx = c.eax;  // 00140CC5 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140CCC);  // 00140CC7 call 0x0017C080
    c.ecx = R32(0x8CD380u);  // 00140CCC mov ecx, [0x008CD380]
    W32(c.eax + 0x18u, c.ecx);  // 00140CD2 mov [eax+0x18], ecx
    c.esi = Pop(c);  // 00140CD5 pop esi
    return Ret(c);  // 00140CD6 ret
loc_00140CD7:
    c.esi = R32(c.esp + 0x8u);  // 00140CD7 mov esi, [esp+0x08]
    Push(c, 0x7FF37Cu);  // 00140CDB push 0x7FF37C
    Push(c, c.esi);  // 00140CE0 push esi
    CallAt(c, 0x0011DB20, 0x00140CE6);  // 00140CE1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140CE6 add esp, 0x04
    if (c.eax == 0) {  // 00140CEB jnz 0x00140CF2
        c.eax = 0x922E94u;  // 00140CED mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 00140CF2 push 0x62BEA65
    c.ecx = c.eax;  // 00140CF7 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00140CFE);  // 00140CF9 call 0x00458DA0
    c.ecx = c.eax;  // 00140CFE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00140D05);  // 00140D00 call 0x0011DD20
    Push(c, c.esi);  // 00140D05 push esi
    CallAt(c, 0x0011DB20, 0x00140D0B);  // 00140D06 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140D0B add esp, 0x04
    if (c.eax == 0) {  // 00140D10 jnz 0x00140D17
        c.eax = 0x922E94u;  // 00140D12 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140D17 push 0xC4813666
    c.ecx = c.eax;  // 00140D1C mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140D23);  // 00140D1E call 0x0017C080
    c.edx = R32(0x8CD314u);  // 00140D23 mov edx, [0x008CD314]
    Push(c, c.esi);  // 00140D29 push esi
    W32(c.eax, c.edx);  // 00140D2A mov [eax], edx
    CallAt(c, 0x0011DB20, 0x00140D31);  // 00140D2C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140D31 add esp, 0x04
    if (c.eax == 0) {  // 00140D36 jnz 0x00140D3D
        c.eax = 0x922E94u;  // 00140D38 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140D3D push 0xC4813666
    c.ecx = c.eax;  // 00140D42 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140D49);  // 00140D44 call 0x0017C080
    c.ecx = R32(0x8CD32Cu);  // 00140D49 mov ecx, [0x008CD32C]
    Push(c, c.esi);  // 00140D4F push esi
    W32(c.eax + 0x4u, c.ecx);  // 00140D50 mov [eax+0x04], ecx
    CallAt(c, 0x0011DB20, 0x00140D58);  // 00140D53 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140D58 add esp, 0x04
    if (c.eax == 0) {  // 00140D5D jnz 0x00140D64
        c.eax = 0x922E94u;  // 00140D5F mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140D64 push 0xC4813666
    c.ecx = c.eax;  // 00140D69 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140D70);  // 00140D6B call 0x0017C080
    c.edx = R32(0x8CD2F0u);  // 00140D70 mov edx, [0x008CD2F0]
    Push(c, c.esi);  // 00140D76 push esi
    W32(c.eax + 0x8u, c.edx);  // 00140D77 mov [eax+0x08], edx
    CallAt(c, 0x0011DB20, 0x00140D7F);  // 00140D7A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140D7F add esp, 0x04
    if (c.eax == 0) {  // 00140D84 jnz 0x00140D8B
        c.eax = 0x922E94u;  // 00140D86 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140D8B push 0xC4813666
    c.ecx = c.eax;  // 00140D90 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140D97);  // 00140D92 call 0x0017C080
    c.ecx = R32(0x8CD308u);  // 00140D97 mov ecx, [0x008CD308]
    Push(c, c.esi);  // 00140D9D push esi
    W32(c.eax + 0x14u, c.ecx);  // 00140D9E mov [eax+0x14], ecx
    CallAt(c, 0x0011DB20, 0x00140DA6);  // 00140DA1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140DA6 add esp, 0x04
    if (c.eax == 0) {  // 00140DAB jnz 0x00140DB2
        c.eax = 0x922E94u;  // 00140DAD mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140DB2 push 0xC4813666
    c.ecx = c.eax;  // 00140DB7 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140DBE);  // 00140DB9 call 0x0017C080
    c.edx = R32(0x8CD344u);  // 00140DBE mov edx, [0x008CD344]
    W32(c.eax + 0x18u, c.edx);  // 00140DC4 mov [eax+0x18], edx
    c.esi = Pop(c);  // 00140DC7 pop esi
    return Ret(c);  // 00140DC8 ret
loc_00140DC9:
    c.esi = R32(c.esp + 0x8u);  // 00140DC9 mov esi, [esp+0x08]
    Push(c, 0x7FF390u);  // 00140DCD push 0x7FF390
    Push(c, c.esi);  // 00140DD2 push esi
    CallAt(c, 0x0011DB20, 0x00140DD8);  // 00140DD3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140DD8 add esp, 0x04
    if (c.eax == 0) {  // 00140DDD jnz 0x00140DE4
        c.eax = 0x922E94u;  // 00140DDF mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 00140DE4 push 0x62BEA65
    c.ecx = c.eax;  // 00140DE9 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00140DF0);  // 00140DEB call 0x00458DA0
    c.ecx = c.eax;  // 00140DF0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00140DF7);  // 00140DF2 call 0x0011DD20
    Push(c, c.esi);  // 00140DF7 push esi
    CallAt(c, 0x0011DB20, 0x00140DFD);  // 00140DF8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140DFD add esp, 0x04
    if (c.eax == 0) {  // 00140E02 jnz 0x00140E09
        c.eax = 0x922E94u;  // 00140E04 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140E09 push 0xC4813666
    c.ecx = c.eax;  // 00140E0E mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140E15);  // 00140E10 call 0x0017C080
    c.ecx = R32(0x8CD260u);  // 00140E15 mov ecx, [0x008CD260]
    Push(c, c.esi);  // 00140E1B push esi
    W32(c.eax, c.ecx);  // 00140E1C mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00140E23);  // 00140E1E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140E23 add esp, 0x04
    if (c.eax == 0) {  // 00140E28 jnz 0x00140E2F
        c.eax = 0x922E94u;  // 00140E2A mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140E2F push 0xC4813666
    c.ecx = c.eax;  // 00140E34 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140E3B);  // 00140E36 call 0x0017C080
    c.edx = R32(0x8CD278u);  // 00140E3B mov edx, [0x008CD278]
    Push(c, c.esi);  // 00140E41 push esi
    W32(c.eax + 0x4u, c.edx);  // 00140E42 mov [eax+0x04], edx
    CallAt(c, 0x0011DB20, 0x00140E4A);  // 00140E45 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140E4A add esp, 0x04
    if (c.eax == 0) {  // 00140E4F jnz 0x00140E56
        c.eax = 0x922E94u;  // 00140E51 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140E56 push 0xC4813666
    c.ecx = c.eax;  // 00140E5B mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140E62);  // 00140E5D call 0x0017C080
    c.ecx = R32(0x8CD23Cu);  // 00140E62 mov ecx, [0x008CD23C]
    Push(c, c.esi);  // 00140E68 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00140E69 mov [eax+0x08], ecx
    CallAt(c, 0x0011DB20, 0x00140E71);  // 00140E6C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140E71 add esp, 0x04
    if (c.eax == 0) {  // 00140E76 jnz 0x00140E7D
        c.eax = 0x922E94u;  // 00140E78 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140E7D push 0xC4813666
    c.ecx = c.eax;  // 00140E82 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140E89);  // 00140E84 call 0x0017C080
    c.edx = R32(0x8CD254u);  // 00140E89 mov edx, [0x008CD254]
    Push(c, c.esi);  // 00140E8F push esi
    W32(c.eax + 0x14u, c.edx);  // 00140E90 mov [eax+0x14], edx
    CallAt(c, 0x0011DB20, 0x00140E98);  // 00140E93 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140E98 add esp, 0x04
    if (c.eax == 0) {  // 00140E9D jnz 0x00140EA4
        c.eax = 0x922E94u;  // 00140E9F mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140EA4 push 0xC4813666
    c.ecx = c.eax;  // 00140EA9 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140EB0);  // 00140EAB call 0x0017C080
    c.ecx = R32(0x8CD290u);  // 00140EB0 mov ecx, [0x008CD290]
    W32(c.eax + 0x18u, c.ecx);  // 00140EB6 mov [eax+0x18], ecx
    c.esi = Pop(c);  // 00140EB9 pop esi
    return Ret(c);  // 00140EBA ret
loc_00140EBB:
    c.esi = R32(c.esp + 0x8u);  // 00140EBB mov esi, [esp+0x08]
    Push(c, 0x824960u);  // 00140EBF push 0x824960
    Push(c, c.esi);  // 00140EC4 push esi
    CallAt(c, 0x0011DB20, 0x00140ECA);  // 00140EC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140ECA add esp, 0x04
    if (c.eax == 0) {  // 00140ECF jnz 0x00140ED6
        c.eax = 0x922E94u;  // 00140ED1 mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 00140ED6 push 0x62BEA65
    c.ecx = c.eax;  // 00140EDB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00140EE2);  // 00140EDD call 0x00458DA0
    c.ecx = c.eax;  // 00140EE2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00140EE9);  // 00140EE4 call 0x0011DD20
    Push(c, c.esi);  // 00140EE9 push esi
    CallAt(c, 0x0011DB20, 0x00140EEF);  // 00140EEA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140EEF add esp, 0x04
    if (c.eax == 0) {  // 00140EF4 jnz 0x00140EFB
        c.eax = 0x922E94u;  // 00140EF6 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140EFB push 0xC4813666
    c.ecx = c.eax;  // 00140F00 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140F07);  // 00140F02 call 0x0017C080
    c.edx = R32(0x8CD2B4u);  // 00140F07 mov edx, [0x008CD2B4]
    Push(c, c.esi);  // 00140F0D push esi
    W32(c.eax, c.edx);  // 00140F0E mov [eax], edx
    CallAt(c, 0x0011DB20, 0x00140F15);  // 00140F10 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140F15 add esp, 0x04
    if (c.eax == 0) {  // 00140F1A jnz 0x00140F21
        c.eax = 0x922E94u;  // 00140F1C mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140F21 push 0xC4813666
    c.ecx = c.eax;  // 00140F26 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140F2D);  // 00140F28 call 0x0017C080
    c.ecx = R32(0x8CD2CCu);  // 00140F2D mov ecx, [0x008CD2CC]
    Push(c, c.esi);  // 00140F33 push esi
    W32(c.eax + 0x4u, c.ecx);  // 00140F34 mov [eax+0x04], ecx
    CallAt(c, 0x0011DB20, 0x00140F3C);  // 00140F37 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140F3C add esp, 0x04
    if (c.eax == 0) {  // 00140F41 jnz 0x00140F48
        c.eax = 0x922E94u;  // 00140F43 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140F48 push 0xC4813666
    c.ecx = c.eax;  // 00140F4D mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140F54);  // 00140F4F call 0x0017C080
    c.edx = R32(0x8CD29Cu);  // 00140F54 mov edx, [0x008CD29C]
    Push(c, c.esi);  // 00140F5A push esi
    W32(c.eax + 0x8u, c.edx);  // 00140F5B mov [eax+0x08], edx
    CallAt(c, 0x0011DB20, 0x00140F63);  // 00140F5E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140F63 add esp, 0x04
    if (c.eax == 0) {  // 00140F68 jnz 0x00140F6F
        c.eax = 0x922E94u;  // 00140F6A mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140F6F push 0xC4813666
    c.ecx = c.eax;  // 00140F74 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140F7B);  // 00140F76 call 0x0017C080
    c.ecx = R32(0x8CD2A8u);  // 00140F7B mov ecx, [0x008CD2A8]
    Push(c, c.esi);  // 00140F81 push esi
    W32(c.eax + 0x14u, c.ecx);  // 00140F82 mov [eax+0x14], ecx
    CallAt(c, 0x0011DB20, 0x00140F8A);  // 00140F85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140F8A add esp, 0x04
    if (c.eax == 0) {  // 00140F8F jnz 0x00140F96
        c.eax = 0x922E94u;  // 00140F91 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00140F96 push 0xC4813666
    c.ecx = c.eax;  // 00140F9B mov ecx, eax
    CallAt(c, 0x0017C080, 0x00140FA2);  // 00140F9D call 0x0017C080
    c.edx = R32(0x8CD2D8u);  // 00140FA2 mov edx, [0x008CD2D8]
    W32(c.eax + 0x18u, c.edx);  // 00140FA8 mov [eax+0x18], edx
loc_00140FAB:
    c.esi = Pop(c);  // 00140FAB pop esi
    return Ret(c);  // 00140FAC ret
}

// BroScr_ApplyPreset140FC0 (00140FC0): (ent, which): for which 0..3 the entity's text field 0x62bea65 (0x458da0) set
// to that preset's string (ScriptString_SetText 0x11dd20) and five words of its 0xc4813666 struct (0x17c080: +0, +4,
// +8, +0x14, +0x18) set from the preset's globals; nothing for other values
void BroScr_ApplyPreset140FC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00140FC0 mov eax, [esp+0x08]
    ua = c.eax; ub = 0x3u;
    Push(c, c.esi);  // 00140FC7 push esi
    if (ua > ub) goto loc_0014139B;  // 00140FC8 jnbe 0x0014139B
    switch (R32(c.eax * 4 + 0x1413A0u)) {  // 00140FCE jmp [eax*4+0x1413A0]
    case 0x140FD5u: goto loc_00140FD5;
    case 0x1410C7u: goto loc_001410C7;
    case 0x1411B9u: goto loc_001411B9;
    case 0x1412ABu: goto loc_001412AB;
    default: return Jump(c, R32(c.eax * 4 + 0x1413A0u));
    }
loc_00140FD5:
    c.esi = R32(c.esp + 0x8u);  // 00140FD5 mov esi, [esp+0x08]
    Push(c, 0x7FF368u);  // 00140FD9 push 0x7FF368
    Push(c, c.esi);  // 00140FDE push esi
    CallAt(c, 0x0011DB20, 0x00140FE4);  // 00140FDF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00140FE4 add esp, 0x04
    if (c.eax == 0) {  // 00140FE9 jnz 0x00140FF0
        c.eax = 0x922E94u;  // 00140FEB mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 00140FF0 push 0x62BEA65
    c.ecx = c.eax;  // 00140FF5 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00140FFC);  // 00140FF7 call 0x00458DA0
    c.ecx = c.eax;  // 00140FFC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00141003);  // 00140FFE call 0x0011DD20
    Push(c, c.esi);  // 00141003 push esi
    CallAt(c, 0x0011DB20, 0x00141009);  // 00141004 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141009 add esp, 0x04
    if (c.eax == 0) {  // 0014100E jnz 0x00141015
        c.eax = 0x922E94u;  // 00141010 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141015 push 0xC4813666
    c.ecx = c.eax;  // 0014101A mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141021);  // 0014101C call 0x0017C080
    c.ecx = R32(0x8CD368u);  // 00141021 mov ecx, [0x008CD368]
    Push(c, c.esi);  // 00141027 push esi
    W32(c.eax, c.ecx);  // 00141028 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0014102F);  // 0014102A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014102F add esp, 0x04
    if (c.eax == 0) {  // 00141034 jnz 0x0014103B
        c.eax = 0x922E94u;  // 00141036 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014103B push 0xC4813666
    c.ecx = c.eax;  // 00141040 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141047);  // 00141042 call 0x0017C080
    c.edx = R32(0x8CD374u);  // 00141047 mov edx, [0x008CD374]
    Push(c, c.esi);  // 0014104D push esi
    W32(c.eax + 0x4u, c.edx);  // 0014104E mov [eax+0x04], edx
    CallAt(c, 0x0011DB20, 0x00141056);  // 00141051 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141056 add esp, 0x04
    if (c.eax == 0) {  // 0014105B jnz 0x00141062
        c.eax = 0x922E94u;  // 0014105D mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141062 push 0xC4813666
    c.ecx = c.eax;  // 00141067 mov ecx, eax
    CallAt(c, 0x0017C080, 0x0014106E);  // 00141069 call 0x0017C080
    c.ecx = R32(0x8CD350u);  // 0014106E mov ecx, [0x008CD350]
    Push(c, c.esi);  // 00141074 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00141075 mov [eax+0x08], ecx
    CallAt(c, 0x0011DB20, 0x0014107D);  // 00141078 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014107D add esp, 0x04
    if (c.eax == 0) {  // 00141082 jnz 0x00141089
        c.eax = 0x922E94u;  // 00141084 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141089 push 0xC4813666
    c.ecx = c.eax;  // 0014108E mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141095);  // 00141090 call 0x0017C080
    c.edx = R32(0x8CD35Cu);  // 00141095 mov edx, [0x008CD35C]
    Push(c, c.esi);  // 0014109B push esi
    W32(c.eax + 0x14u, c.edx);  // 0014109C mov [eax+0x14], edx
    CallAt(c, 0x0011DB20, 0x001410A4);  // 0014109F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001410A4 add esp, 0x04
    if (c.eax == 0) {  // 001410A9 jnz 0x001410B0
        c.eax = 0x922E94u;  // 001410AB mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001410B0 push 0xC4813666
    c.ecx = c.eax;  // 001410B5 mov ecx, eax
    CallAt(c, 0x0017C080, 0x001410BC);  // 001410B7 call 0x0017C080
    c.ecx = R32(0x8CD380u);  // 001410BC mov ecx, [0x008CD380]
    W32(c.eax + 0x18u, c.ecx);  // 001410C2 mov [eax+0x18], ecx
    c.esi = Pop(c);  // 001410C5 pop esi
    return Ret(c);  // 001410C6 ret
loc_001410C7:
    c.esi = R32(c.esp + 0x8u);  // 001410C7 mov esi, [esp+0x08]
    Push(c, 0x7FF37Cu);  // 001410CB push 0x7FF37C
    Push(c, c.esi);  // 001410D0 push esi
    CallAt(c, 0x0011DB20, 0x001410D6);  // 001410D1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001410D6 add esp, 0x04
    if (c.eax == 0) {  // 001410DB jnz 0x001410E2
        c.eax = 0x922E94u;  // 001410DD mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 001410E2 push 0x62BEA65
    c.ecx = c.eax;  // 001410E7 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001410EE);  // 001410E9 call 0x00458DA0
    c.ecx = c.eax;  // 001410EE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001410F5);  // 001410F0 call 0x0011DD20
    Push(c, c.esi);  // 001410F5 push esi
    CallAt(c, 0x0011DB20, 0x001410FB);  // 001410F6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001410FB add esp, 0x04
    if (c.eax == 0) {  // 00141100 jnz 0x00141107
        c.eax = 0x922E94u;  // 00141102 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141107 push 0xC4813666
    c.ecx = c.eax;  // 0014110C mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141113);  // 0014110E call 0x0017C080
    c.edx = R32(0x8CD314u);  // 00141113 mov edx, [0x008CD314]
    Push(c, c.esi);  // 00141119 push esi
    W32(c.eax, c.edx);  // 0014111A mov [eax], edx
    CallAt(c, 0x0011DB20, 0x00141121);  // 0014111C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141121 add esp, 0x04
    if (c.eax == 0) {  // 00141126 jnz 0x0014112D
        c.eax = 0x922E94u;  // 00141128 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014112D push 0xC4813666
    c.ecx = c.eax;  // 00141132 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141139);  // 00141134 call 0x0017C080
    c.ecx = R32(0x8CD320u);  // 00141139 mov ecx, [0x008CD320]
    Push(c, c.esi);  // 0014113F push esi
    W32(c.eax + 0x4u, c.ecx);  // 00141140 mov [eax+0x04], ecx
    CallAt(c, 0x0011DB20, 0x00141148);  // 00141143 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141148 add esp, 0x04
    if (c.eax == 0) {  // 0014114D jnz 0x00141154
        c.eax = 0x922E94u;  // 0014114F mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141154 push 0xC4813666
    c.ecx = c.eax;  // 00141159 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141160);  // 0014115B call 0x0017C080
    c.edx = R32(0x8CD2E4u);  // 00141160 mov edx, [0x008CD2E4]
    Push(c, c.esi);  // 00141166 push esi
    W32(c.eax + 0x8u, c.edx);  // 00141167 mov [eax+0x08], edx
    CallAt(c, 0x0011DB20, 0x0014116F);  // 0014116A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014116F add esp, 0x04
    if (c.eax == 0) {  // 00141174 jnz 0x0014117B
        c.eax = 0x922E94u;  // 00141176 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014117B push 0xC4813666
    c.ecx = c.eax;  // 00141180 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141187);  // 00141182 call 0x0017C080
    c.ecx = R32(0x8CD2FCu);  // 00141187 mov ecx, [0x008CD2FC]
    Push(c, c.esi);  // 0014118D push esi
    W32(c.eax + 0x14u, c.ecx);  // 0014118E mov [eax+0x14], ecx
    CallAt(c, 0x0011DB20, 0x00141196);  // 00141191 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141196 add esp, 0x04
    if (c.eax == 0) {  // 0014119B jnz 0x001411A2
        c.eax = 0x922E94u;  // 0014119D mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001411A2 push 0xC4813666
    c.ecx = c.eax;  // 001411A7 mov ecx, eax
    CallAt(c, 0x0017C080, 0x001411AE);  // 001411A9 call 0x0017C080
    c.edx = R32(0x8CD338u);  // 001411AE mov edx, [0x008CD338]
    W32(c.eax + 0x18u, c.edx);  // 001411B4 mov [eax+0x18], edx
    c.esi = Pop(c);  // 001411B7 pop esi
    return Ret(c);  // 001411B8 ret
loc_001411B9:
    c.esi = R32(c.esp + 0x8u);  // 001411B9 mov esi, [esp+0x08]
    Push(c, 0x7FF390u);  // 001411BD push 0x7FF390
    Push(c, c.esi);  // 001411C2 push esi
    CallAt(c, 0x0011DB20, 0x001411C8);  // 001411C3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001411C8 add esp, 0x04
    if (c.eax == 0) {  // 001411CD jnz 0x001411D4
        c.eax = 0x922E94u;  // 001411CF mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 001411D4 push 0x62BEA65
    c.ecx = c.eax;  // 001411D9 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001411E0);  // 001411DB call 0x00458DA0
    c.ecx = c.eax;  // 001411E0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001411E7);  // 001411E2 call 0x0011DD20
    Push(c, c.esi);  // 001411E7 push esi
    CallAt(c, 0x0011DB20, 0x001411ED);  // 001411E8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001411ED add esp, 0x04
    if (c.eax == 0) {  // 001411F2 jnz 0x001411F9
        c.eax = 0x922E94u;  // 001411F4 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001411F9 push 0xC4813666
    c.ecx = c.eax;  // 001411FE mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141205);  // 00141200 call 0x0017C080
    c.ecx = R32(0x8CD260u);  // 00141205 mov ecx, [0x008CD260]
    Push(c, c.esi);  // 0014120B push esi
    W32(c.eax, c.ecx);  // 0014120C mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00141213);  // 0014120E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141213 add esp, 0x04
    if (c.eax == 0) {  // 00141218 jnz 0x0014121F
        c.eax = 0x922E94u;  // 0014121A mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014121F push 0xC4813666
    c.ecx = c.eax;  // 00141224 mov ecx, eax
    CallAt(c, 0x0017C080, 0x0014122B);  // 00141226 call 0x0017C080
    c.edx = R32(0x8CD26Cu);  // 0014122B mov edx, [0x008CD26C]
    Push(c, c.esi);  // 00141231 push esi
    W32(c.eax + 0x4u, c.edx);  // 00141232 mov [eax+0x04], edx
    CallAt(c, 0x0011DB20, 0x0014123A);  // 00141235 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014123A add esp, 0x04
    if (c.eax == 0) {  // 0014123F jnz 0x00141246
        c.eax = 0x922E94u;  // 00141241 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141246 push 0xC4813666
    c.ecx = c.eax;  // 0014124B mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141252);  // 0014124D call 0x0017C080
    c.ecx = R32(0x8CD230u);  // 00141252 mov ecx, [0x008CD230]
    Push(c, c.esi);  // 00141258 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00141259 mov [eax+0x08], ecx
    CallAt(c, 0x0011DB20, 0x00141261);  // 0014125C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141261 add esp, 0x04
    if (c.eax == 0) {  // 00141266 jnz 0x0014126D
        c.eax = 0x922E94u;  // 00141268 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014126D push 0xC4813666
    c.ecx = c.eax;  // 00141272 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141279);  // 00141274 call 0x0017C080
    c.edx = R32(0x8CD248u);  // 00141279 mov edx, [0x008CD248]
    Push(c, c.esi);  // 0014127F push esi
    W32(c.eax + 0x14u, c.edx);  // 00141280 mov [eax+0x14], edx
    CallAt(c, 0x0011DB20, 0x00141288);  // 00141283 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141288 add esp, 0x04
    if (c.eax == 0) {  // 0014128D jnz 0x00141294
        c.eax = 0x922E94u;  // 0014128F mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141294 push 0xC4813666
    c.ecx = c.eax;  // 00141299 mov ecx, eax
    CallAt(c, 0x0017C080, 0x001412A0);  // 0014129B call 0x0017C080
    c.ecx = R32(0x8CD284u);  // 001412A0 mov ecx, [0x008CD284]
    W32(c.eax + 0x18u, c.ecx);  // 001412A6 mov [eax+0x18], ecx
    c.esi = Pop(c);  // 001412A9 pop esi
    return Ret(c);  // 001412AA ret
loc_001412AB:
    c.esi = R32(c.esp + 0x8u);  // 001412AB mov esi, [esp+0x08]
    Push(c, 0x824960u);  // 001412AF push 0x824960
    Push(c, c.esi);  // 001412B4 push esi
    CallAt(c, 0x0011DB20, 0x001412BA);  // 001412B5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001412BA add esp, 0x04
    if (c.eax == 0) {  // 001412BF jnz 0x001412C6
        c.eax = 0x922E94u;  // 001412C1 mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 001412C6 push 0x62BEA65
    c.ecx = c.eax;  // 001412CB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001412D2);  // 001412CD call 0x00458DA0
    c.ecx = c.eax;  // 001412D2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001412D9);  // 001412D4 call 0x0011DD20
    Push(c, c.esi);  // 001412D9 push esi
    CallAt(c, 0x0011DB20, 0x001412DF);  // 001412DA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001412DF add esp, 0x04
    if (c.eax == 0) {  // 001412E4 jnz 0x001412EB
        c.eax = 0x922E94u;  // 001412E6 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001412EB push 0xC4813666
    c.ecx = c.eax;  // 001412F0 mov ecx, eax
    CallAt(c, 0x0017C080, 0x001412F7);  // 001412F2 call 0x0017C080
    c.edx = R32(0x8CD2B4u);  // 001412F7 mov edx, [0x008CD2B4]
    Push(c, c.esi);  // 001412FD push esi
    W32(c.eax, c.edx);  // 001412FE mov [eax], edx
    CallAt(c, 0x0011DB20, 0x00141305);  // 00141300 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141305 add esp, 0x04
    if (c.eax == 0) {  // 0014130A jnz 0x00141311
        c.eax = 0x922E94u;  // 0014130C mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141311 push 0xC4813666
    c.ecx = c.eax;  // 00141316 mov ecx, eax
    CallAt(c, 0x0017C080, 0x0014131D);  // 00141318 call 0x0017C080
    c.ecx = R32(0x8CD2C0u);  // 0014131D mov ecx, [0x008CD2C0]
    Push(c, c.esi);  // 00141323 push esi
    W32(c.eax + 0x4u, c.ecx);  // 00141324 mov [eax+0x04], ecx
    CallAt(c, 0x0011DB20, 0x0014132C);  // 00141327 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014132C add esp, 0x04
    if (c.eax == 0) {  // 00141331 jnz 0x00141338
        c.eax = 0x922E94u;  // 00141333 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141338 push 0xC4813666
    c.ecx = c.eax;  // 0014133D mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141344);  // 0014133F call 0x0017C080
    c.edx = R32(0x8CD29Cu);  // 00141344 mov edx, [0x008CD29C]
    Push(c, c.esi);  // 0014134A push esi
    W32(c.eax + 0x8u, c.edx);  // 0014134B mov [eax+0x08], edx
    CallAt(c, 0x0011DB20, 0x00141353);  // 0014134E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141353 add esp, 0x04
    if (c.eax == 0) {  // 00141358 jnz 0x0014135F
        c.eax = 0x922E94u;  // 0014135A mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014135F push 0xC4813666
    c.ecx = c.eax;  // 00141364 mov ecx, eax
    CallAt(c, 0x0017C080, 0x0014136B);  // 00141366 call 0x0017C080
    c.ecx = R32(0x8CD2A8u);  // 0014136B mov ecx, [0x008CD2A8]
    Push(c, c.esi);  // 00141371 push esi
    W32(c.eax + 0x14u, c.ecx);  // 00141372 mov [eax+0x14], ecx
    CallAt(c, 0x0011DB20, 0x0014137A);  // 00141375 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014137A add esp, 0x04
    if (c.eax == 0) {  // 0014137F jnz 0x00141386
        c.eax = 0x922E94u;  // 00141381 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141386 push 0xC4813666
    c.ecx = c.eax;  // 0014138B mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141392);  // 0014138D call 0x0017C080
    c.edx = R32(0x8CD2D8u);  // 00141392 mov edx, [0x008CD2D8]
    W32(c.eax + 0x18u, c.edx);  // 00141398 mov [eax+0x18], edx
loc_0014139B:
    c.esi = Pop(c);  // 0014139B pop esi
    return Ret(c);  // 0014139C ret
}

// BroScr_ApplyPreset1413B0 (001413B0): (ent, which): for which 0..3 the entity's text field 0x62bea65 (0x458da0) set
// to that preset's string (ScriptString_SetText 0x11dd20) and five words of its 0xc4813666 struct (0x17c080: +0, +4,
// +8, +0x14, +0x18) set from the preset's globals; nothing for other values
void BroScr_ApplyPreset1413B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 001413B0 mov eax, [esp+0x08]
    ua = c.eax; ub = 0x3u;
    Push(c, c.esi);  // 001413B7 push esi
    if (ua > ub) goto loc_0014178B;  // 001413B8 jnbe 0x0014178B
    switch (R32(c.eax * 4 + 0x141790u)) {  // 001413BE jmp [eax*4+0x141790]
    case 0x1413C5u: goto loc_001413C5;
    case 0x1414B7u: goto loc_001414B7;
    case 0x1415A9u: goto loc_001415A9;
    case 0x14169Bu: goto loc_0014169B;
    default: return Jump(c, R32(c.eax * 4 + 0x141790u));
    }
loc_001413C5:
    c.esi = R32(c.esp + 0x8u);  // 001413C5 mov esi, [esp+0x08]
    Push(c, 0x7FF368u);  // 001413C9 push 0x7FF368
    Push(c, c.esi);  // 001413CE push esi
    CallAt(c, 0x0011DB20, 0x001413D4);  // 001413CF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001413D4 add esp, 0x04
    if (c.eax == 0) {  // 001413D9 jnz 0x001413E0
        c.eax = 0x922E94u;  // 001413DB mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 001413E0 push 0x62BEA65
    c.ecx = c.eax;  // 001413E5 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001413EC);  // 001413E7 call 0x00458DA0
    c.ecx = c.eax;  // 001413EC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001413F3);  // 001413EE call 0x0011DD20
    Push(c, c.esi);  // 001413F3 push esi
    CallAt(c, 0x0011DB20, 0x001413F9);  // 001413F4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001413F9 add esp, 0x04
    if (c.eax == 0) {  // 001413FE jnz 0x00141405
        c.eax = 0x922E94u;  // 00141400 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141405 push 0xC4813666
    c.ecx = c.eax;  // 0014140A mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141411);  // 0014140C call 0x0017C080
    c.ecx = R32(0x8CD368u);  // 00141411 mov ecx, [0x008CD368]
    Push(c, c.esi);  // 00141417 push esi
    W32(c.eax, c.ecx);  // 00141418 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0014141F);  // 0014141A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014141F add esp, 0x04
    if (c.eax == 0) {  // 00141424 jnz 0x0014142B
        c.eax = 0x922E94u;  // 00141426 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014142B push 0xC4813666
    c.ecx = c.eax;  // 00141430 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141437);  // 00141432 call 0x0017C080
    c.edx = R32(0x8CD374u);  // 00141437 mov edx, [0x008CD374]
    Push(c, c.esi);  // 0014143D push esi
    W32(c.eax + 0x4u, c.edx);  // 0014143E mov [eax+0x04], edx
    CallAt(c, 0x0011DB20, 0x00141446);  // 00141441 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141446 add esp, 0x04
    if (c.eax == 0) {  // 0014144B jnz 0x00141452
        c.eax = 0x922E94u;  // 0014144D mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141452 push 0xC4813666
    c.ecx = c.eax;  // 00141457 mov ecx, eax
    CallAt(c, 0x0017C080, 0x0014145E);  // 00141459 call 0x0017C080
    c.ecx = R32(0x8CD350u);  // 0014145E mov ecx, [0x008CD350]
    Push(c, c.esi);  // 00141464 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00141465 mov [eax+0x08], ecx
    CallAt(c, 0x0011DB20, 0x0014146D);  // 00141468 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014146D add esp, 0x04
    if (c.eax == 0) {  // 00141472 jnz 0x00141479
        c.eax = 0x922E94u;  // 00141474 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141479 push 0xC4813666
    c.ecx = c.eax;  // 0014147E mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141485);  // 00141480 call 0x0017C080
    c.edx = R32(0x8CD35Cu);  // 00141485 mov edx, [0x008CD35C]
    Push(c, c.esi);  // 0014148B push esi
    W32(c.eax + 0x14u, c.edx);  // 0014148C mov [eax+0x14], edx
    CallAt(c, 0x0011DB20, 0x00141494);  // 0014148F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141494 add esp, 0x04
    if (c.eax == 0) {  // 00141499 jnz 0x001414A0
        c.eax = 0x922E94u;  // 0014149B mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001414A0 push 0xC4813666
    c.ecx = c.eax;  // 001414A5 mov ecx, eax
    CallAt(c, 0x0017C080, 0x001414AC);  // 001414A7 call 0x0017C080
    c.ecx = R32(0x8CD380u);  // 001414AC mov ecx, [0x008CD380]
    W32(c.eax + 0x18u, c.ecx);  // 001414B2 mov [eax+0x18], ecx
    c.esi = Pop(c);  // 001414B5 pop esi
    return Ret(c);  // 001414B6 ret
loc_001414B7:
    c.esi = R32(c.esp + 0x8u);  // 001414B7 mov esi, [esp+0x08]
    Push(c, 0x7FF37Cu);  // 001414BB push 0x7FF37C
    Push(c, c.esi);  // 001414C0 push esi
    CallAt(c, 0x0011DB20, 0x001414C6);  // 001414C1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001414C6 add esp, 0x04
    if (c.eax == 0) {  // 001414CB jnz 0x001414D2
        c.eax = 0x922E94u;  // 001414CD mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 001414D2 push 0x62BEA65
    c.ecx = c.eax;  // 001414D7 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001414DE);  // 001414D9 call 0x00458DA0
    c.ecx = c.eax;  // 001414DE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001414E5);  // 001414E0 call 0x0011DD20
    Push(c, c.esi);  // 001414E5 push esi
    CallAt(c, 0x0011DB20, 0x001414EB);  // 001414E6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001414EB add esp, 0x04
    if (c.eax == 0) {  // 001414F0 jnz 0x001414F7
        c.eax = 0x922E94u;  // 001414F2 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001414F7 push 0xC4813666
    c.ecx = c.eax;  // 001414FC mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141503);  // 001414FE call 0x0017C080
    c.edx = R32(0x8CD314u);  // 00141503 mov edx, [0x008CD314]
    Push(c, c.esi);  // 00141509 push esi
    W32(c.eax, c.edx);  // 0014150A mov [eax], edx
    CallAt(c, 0x0011DB20, 0x00141511);  // 0014150C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141511 add esp, 0x04
    if (c.eax == 0) {  // 00141516 jnz 0x0014151D
        c.eax = 0x922E94u;  // 00141518 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014151D push 0xC4813666
    c.ecx = c.eax;  // 00141522 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141529);  // 00141524 call 0x0017C080
    c.ecx = R32(0x8CD320u);  // 00141529 mov ecx, [0x008CD320]
    Push(c, c.esi);  // 0014152F push esi
    W32(c.eax + 0x4u, c.ecx);  // 00141530 mov [eax+0x04], ecx
    CallAt(c, 0x0011DB20, 0x00141538);  // 00141533 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141538 add esp, 0x04
    if (c.eax == 0) {  // 0014153D jnz 0x00141544
        c.eax = 0x922E94u;  // 0014153F mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141544 push 0xC4813666
    c.ecx = c.eax;  // 00141549 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141550);  // 0014154B call 0x0017C080
    c.edx = R32(0x8CD2E4u);  // 00141550 mov edx, [0x008CD2E4]
    Push(c, c.esi);  // 00141556 push esi
    W32(c.eax + 0x8u, c.edx);  // 00141557 mov [eax+0x08], edx
    CallAt(c, 0x0011DB20, 0x0014155F);  // 0014155A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014155F add esp, 0x04
    if (c.eax == 0) {  // 00141564 jnz 0x0014156B
        c.eax = 0x922E94u;  // 00141566 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014156B push 0xC4813666
    c.ecx = c.eax;  // 00141570 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141577);  // 00141572 call 0x0017C080
    c.ecx = R32(0x8CD2FCu);  // 00141577 mov ecx, [0x008CD2FC]
    Push(c, c.esi);  // 0014157D push esi
    W32(c.eax + 0x14u, c.ecx);  // 0014157E mov [eax+0x14], ecx
    CallAt(c, 0x0011DB20, 0x00141586);  // 00141581 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141586 add esp, 0x04
    if (c.eax == 0) {  // 0014158B jnz 0x00141592
        c.eax = 0x922E94u;  // 0014158D mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141592 push 0xC4813666
    c.ecx = c.eax;  // 00141597 mov ecx, eax
    CallAt(c, 0x0017C080, 0x0014159E);  // 00141599 call 0x0017C080
    c.edx = R32(0x8CD338u);  // 0014159E mov edx, [0x008CD338]
    W32(c.eax + 0x18u, c.edx);  // 001415A4 mov [eax+0x18], edx
    c.esi = Pop(c);  // 001415A7 pop esi
    return Ret(c);  // 001415A8 ret
loc_001415A9:
    c.esi = R32(c.esp + 0x8u);  // 001415A9 mov esi, [esp+0x08]
    Push(c, 0x7FF390u);  // 001415AD push 0x7FF390
    Push(c, c.esi);  // 001415B2 push esi
    CallAt(c, 0x0011DB20, 0x001415B8);  // 001415B3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001415B8 add esp, 0x04
    if (c.eax == 0) {  // 001415BD jnz 0x001415C4
        c.eax = 0x922E94u;  // 001415BF mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 001415C4 push 0x62BEA65
    c.ecx = c.eax;  // 001415C9 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001415D0);  // 001415CB call 0x00458DA0
    c.ecx = c.eax;  // 001415D0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001415D7);  // 001415D2 call 0x0011DD20
    Push(c, c.esi);  // 001415D7 push esi
    CallAt(c, 0x0011DB20, 0x001415DD);  // 001415D8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001415DD add esp, 0x04
    if (c.eax == 0) {  // 001415E2 jnz 0x001415E9
        c.eax = 0x922E94u;  // 001415E4 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001415E9 push 0xC4813666
    c.ecx = c.eax;  // 001415EE mov ecx, eax
    CallAt(c, 0x0017C080, 0x001415F5);  // 001415F0 call 0x0017C080
    c.ecx = R32(0x8CD260u);  // 001415F5 mov ecx, [0x008CD260]
    Push(c, c.esi);  // 001415FB push esi
    W32(c.eax, c.ecx);  // 001415FC mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00141603);  // 001415FE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141603 add esp, 0x04
    if (c.eax == 0) {  // 00141608 jnz 0x0014160F
        c.eax = 0x922E94u;  // 0014160A mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014160F push 0xC4813666
    c.ecx = c.eax;  // 00141614 mov ecx, eax
    CallAt(c, 0x0017C080, 0x0014161B);  // 00141616 call 0x0017C080
    c.edx = R32(0x8CD26Cu);  // 0014161B mov edx, [0x008CD26C]
    Push(c, c.esi);  // 00141621 push esi
    W32(c.eax + 0x4u, c.edx);  // 00141622 mov [eax+0x04], edx
    CallAt(c, 0x0011DB20, 0x0014162A);  // 00141625 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014162A add esp, 0x04
    if (c.eax == 0) {  // 0014162F jnz 0x00141636
        c.eax = 0x922E94u;  // 00141631 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141636 push 0xC4813666
    c.ecx = c.eax;  // 0014163B mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141642);  // 0014163D call 0x0017C080
    c.ecx = R32(0x8CD230u);  // 00141642 mov ecx, [0x008CD230]
    Push(c, c.esi);  // 00141648 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00141649 mov [eax+0x08], ecx
    CallAt(c, 0x0011DB20, 0x00141651);  // 0014164C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141651 add esp, 0x04
    if (c.eax == 0) {  // 00141656 jnz 0x0014165D
        c.eax = 0x922E94u;  // 00141658 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014165D push 0xC4813666
    c.ecx = c.eax;  // 00141662 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141669);  // 00141664 call 0x0017C080
    c.edx = R32(0x8CD248u);  // 00141669 mov edx, [0x008CD248]
    Push(c, c.esi);  // 0014166F push esi
    W32(c.eax + 0x14u, c.edx);  // 00141670 mov [eax+0x14], edx
    CallAt(c, 0x0011DB20, 0x00141678);  // 00141673 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141678 add esp, 0x04
    if (c.eax == 0) {  // 0014167D jnz 0x00141684
        c.eax = 0x922E94u;  // 0014167F mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141684 push 0xC4813666
    c.ecx = c.eax;  // 00141689 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141690);  // 0014168B call 0x0017C080
    c.ecx = R32(0x8CD284u);  // 00141690 mov ecx, [0x008CD284]
    W32(c.eax + 0x18u, c.ecx);  // 00141696 mov [eax+0x18], ecx
    c.esi = Pop(c);  // 00141699 pop esi
    return Ret(c);  // 0014169A ret
loc_0014169B:
    c.esi = R32(c.esp + 0x8u);  // 0014169B mov esi, [esp+0x08]
    Push(c, 0x824960u);  // 0014169F push 0x824960
    Push(c, c.esi);  // 001416A4 push esi
    CallAt(c, 0x0011DB20, 0x001416AA);  // 001416A5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001416AA add esp, 0x04
    if (c.eax == 0) {  // 001416AF jnz 0x001416B6
        c.eax = 0x922E94u;  // 001416B1 mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 001416B6 push 0x62BEA65
    c.ecx = c.eax;  // 001416BB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001416C2);  // 001416BD call 0x00458DA0
    c.ecx = c.eax;  // 001416C2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001416C9);  // 001416C4 call 0x0011DD20
    Push(c, c.esi);  // 001416C9 push esi
    CallAt(c, 0x0011DB20, 0x001416CF);  // 001416CA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001416CF add esp, 0x04
    if (c.eax == 0) {  // 001416D4 jnz 0x001416DB
        c.eax = 0x922E94u;  // 001416D6 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001416DB push 0xC4813666
    c.ecx = c.eax;  // 001416E0 mov ecx, eax
    CallAt(c, 0x0017C080, 0x001416E7);  // 001416E2 call 0x0017C080
    c.edx = R32(0x8CD2B4u);  // 001416E7 mov edx, [0x008CD2B4]
    Push(c, c.esi);  // 001416ED push esi
    W32(c.eax, c.edx);  // 001416EE mov [eax], edx
    CallAt(c, 0x0011DB20, 0x001416F5);  // 001416F0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001416F5 add esp, 0x04
    if (c.eax == 0) {  // 001416FA jnz 0x00141701
        c.eax = 0x922E94u;  // 001416FC mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141701 push 0xC4813666
    c.ecx = c.eax;  // 00141706 mov ecx, eax
    CallAt(c, 0x0017C080, 0x0014170D);  // 00141708 call 0x0017C080
    c.ecx = R32(0x8CD2C0u);  // 0014170D mov ecx, [0x008CD2C0]
    Push(c, c.esi);  // 00141713 push esi
    W32(c.eax + 0x4u, c.ecx);  // 00141714 mov [eax+0x04], ecx
    CallAt(c, 0x0011DB20, 0x0014171C);  // 00141717 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014171C add esp, 0x04
    if (c.eax == 0) {  // 00141721 jnz 0x00141728
        c.eax = 0x922E94u;  // 00141723 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141728 push 0xC4813666
    c.ecx = c.eax;  // 0014172D mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141734);  // 0014172F call 0x0017C080
    c.edx = R32(0x8CD29Cu);  // 00141734 mov edx, [0x008CD29C]
    Push(c, c.esi);  // 0014173A push esi
    W32(c.eax + 0x8u, c.edx);  // 0014173B mov [eax+0x08], edx
    CallAt(c, 0x0011DB20, 0x00141743);  // 0014173E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00141743 add esp, 0x04
    if (c.eax == 0) {  // 00141748 jnz 0x0014174F
        c.eax = 0x922E94u;  // 0014174A mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014174F push 0xC4813666
    c.ecx = c.eax;  // 00141754 mov ecx, eax
    CallAt(c, 0x0017C080, 0x0014175B);  // 00141756 call 0x0017C080
    c.ecx = R32(0x8CD2A8u);  // 0014175B mov ecx, [0x008CD2A8]
    Push(c, c.esi);  // 00141761 push esi
    W32(c.eax + 0x14u, c.ecx);  // 00141762 mov [eax+0x14], ecx
    CallAt(c, 0x0011DB20, 0x0014176A);  // 00141765 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014176A add esp, 0x04
    if (c.eax == 0) {  // 0014176F jnz 0x00141776
        c.eax = 0x922E94u;  // 00141771 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00141776 push 0xC4813666
    c.ecx = c.eax;  // 0014177B mov ecx, eax
    CallAt(c, 0x0017C080, 0x00141782);  // 0014177D call 0x0017C080
    c.edx = R32(0x8CD2D8u);  // 00141782 mov edx, [0x008CD2D8]
    W32(c.eax + 0x18u, c.edx);  // 00141788 mov [eax+0x18], edx
loc_0014178B:
    c.esi = Pop(c);  // 0014178B pop esi
    return Ret(c);  // 0014178C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00140BD0) { decomp::BroScr_ApplyPreset140BD0(ctx); }
DECOMP_FUNC(00140FC0) { decomp::BroScr_ApplyPreset140FC0(ctx); }
DECOMP_FUNC(001413B0) { decomp::BroScr_ApplyPreset1413B0(ctx); }
