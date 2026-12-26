// script / OMAHEACH mission section, agent 2 round 26: omaheach level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_omaheach_ReleaseStringArgs3 (00692440): (three script strings by value among its arguments) does nothing but release them (0x11D640), in an SEH frame
void BroLvl_omaheach_ReleaseStringArgs3(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00692440 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00692446 push 0xFFFFFFFF
    Push(c, 0x35B620u);  // 00692448 push 0x35B620
    Push(c, c.eax);  // 0069244D push eax
    W32(c.fs_base, c.esp);  // 0069244E mov fs:[0x00000000], esp
    c.ecx = c.esp + 0x1Cu;  // 00692455 lea ecx, [esp+0x1C]
    W32(c.esp + 0x8u, 0x1u);  // 00692459 mov dword ptr [esp+0x08], 0x01
    CallAt(c, 0x0011D640, 0x00692466);  // 00692461 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00692466 lea ecx, [esp+0x2C]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 0069246A mov byte ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x00692474);  // 0069246F call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00692474 lea ecx, [esp+0x30]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00692478 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00692485);  // 00692480 call 0x0011D640
    c.ecx = R32(c.esp);  // 00692485 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00692488 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0069248F add esp, 0x0C
    return Ret(c);  // 00692492 ret
}

// BroLvl_omaheach_ReleaseStringArgs3B (006924A0): (three script strings by value among its arguments) does nothing but release them (0x11D640), in an SEH frame
void BroLvl_omaheach_ReleaseStringArgs3B(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006924A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006924A6 push 0xFFFFFFFF
    Push(c, 0x35B63Au);  // 006924A8 push 0x35B63A
    Push(c, c.eax);  // 006924AD push eax
    W32(c.fs_base, c.esp);  // 006924AE mov fs:[0x00000000], esp
    c.ecx = c.esp + 0x20u;  // 006924B5 lea ecx, [esp+0x20]
    W32(c.esp + 0x8u, 0x1u);  // 006924B9 mov dword ptr [esp+0x08], 0x01
    CallAt(c, 0x0011D640, 0x006924C6);  // 006924C1 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 006924C6 lea ecx, [esp+0x30]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 006924CA mov byte ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x006924D4);  // 006924CF call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 006924D4 lea ecx, [esp+0x34]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006924D8 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006924E5);  // 006924E0 call 0x0011D640
    c.ecx = R32(c.esp);  // 006924E5 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006924E8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006924EF add esp, 0x0C
    return Ret(c);  // 006924F2 ret
}

// BroLvl_omaheach_ReleaseStringArgs2 (00692500): (two script strings by value among its arguments) does nothing but release them (0x11D640), in an SEH frame
void BroLvl_omaheach_ReleaseStringArgs2(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00692500 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00692506 push 0xFFFFFFFF
    Push(c, 0x35B64Cu);  // 00692508 push 0x35B64C
    Push(c, c.eax);  // 0069250D push eax
    W32(c.fs_base, c.esp);  // 0069250E mov fs:[0x00000000], esp
    c.ecx = c.esp + 0x38u;  // 00692515 lea ecx, [esp+0x38]
    W32(c.esp + 0x8u, 0x0u);  // 00692519 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x00692526);  // 00692521 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 00692526 lea ecx, [esp+0x3C]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0069252A mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00692537);  // 00692532 call 0x0011D640
    c.ecx = R32(c.esp);  // 00692537 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0069253A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00692541 add esp, 0x0C
    return Ret(c);  // 00692544 ret
}

// BroLvl_omaheach_ReleaseStringArg (00692550): (a script string by value at [esp+0x1C]) released: a tail jump to 0x11D640
void BroLvl_omaheach_ReleaseStringArg(X86Context& c) {
    c.ecx = c.esp + 0x1Cu;  // 00692550 lea ecx, [esp+0x1C]
    return Jump(c, 0x0011D640);  // 00692554 jmp 0x0011D640
}

// BroLvl_omaheach_ReleaseStringArgs2B (00692570): (two script strings by value among its arguments) does nothing but release them (0x11D640), in an SEH frame
void BroLvl_omaheach_ReleaseStringArgs2B(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00692570 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00692576 push 0xFFFFFFFF
    Push(c, 0x35B65Eu);  // 00692578 push 0x35B65E
    Push(c, c.eax);  // 0069257D push eax
    W32(c.fs_base, c.esp);  // 0069257E mov fs:[0x00000000], esp
    c.ecx = c.esp + 0x18u;  // 00692585 lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0x0u);  // 00692589 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x00692596);  // 00692591 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00692596 lea ecx, [esp+0x28]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0069259A mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006925A7);  // 006925A2 call 0x0011D640
    c.ecx = R32(c.esp);  // 006925A7 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006925AA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006925B1 add esp, 0x0C
    return Ret(c);  // 006925B4 ret
}

// BroLvl_omaheach_CopyLevelWordA7C (006925D0): the level object's (0x921F94) word +0xA7C set to the word at 0x8CAB44
void BroLvl_omaheach_CopyLevelWordA7C(X86Context& c) {
    c.eax = R32(0x921F94u);  // 006925D0 mov eax, [0x00921F94]
    c.ecx = R32(0x8CAB44u);  // 006925D5 mov ecx, [0x008CAB44]
    W32(c.eax + 0xA7Cu, c.ecx);  // 006925DB mov [eax+0xA7C], ecx
    return Ret(c);  // 006925E1 ret
}

// BroLvl_omaha_beach_BunkerRubble (00692A50): calls the script interface's GScr_GetEntArray ("bunker1_rubbleleft"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("bunker1_rubbleleft"), the script interface's GScr_MoverNotSolid, the script interface's GScr_GetEntArray ("bunker2_rubbleright"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("bunker2_rubbleright"), the script interface's GScr_MoverNotSolid, the script interface's GScr_GetEntArray ("bunker1_rubbleright"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("bunker1_rubbleright"), the script interface's GScr_MoverNotSolid, the script interface's GScr_GetEntArray ("bunker2_rubbleleft"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("bunker2_rubbleleft"), the script interface's GScr_MoverNotSolid, the script interface's GScr_GetEntArray ("depot_rubble_unhide"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("depot_rubble_unhide"), the script interface's GScr_MoverNotSolid; in an SEH frame, its script strings released
void BroLvl_omaha_beach_BunkerRubble(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00692A50 push 0xFFFFFFFF
    Push(c, 0x35B746u);  // 00692A52 push 0x35B746
    c.eax = R32(c.fs_base);  // 00692A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00692A5D push eax
    W32(c.fs_base, c.esp);  // 00692A5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00692A65 sub esp, 0x08
    Push(c, c.esi);  // 00692A68 push esi
    Push(c, 0x815AC8u);  // 00692A69 push 0x815AC8
    c.ecx = c.esp + 0x8u;  // 00692A6E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00692A77);  // 00692A72 call 0x0011EB50
    Push(c, 0x0u);  // 00692A77 push 0x00
    Push(c, 0x0u);  // 00692A79 push 0x00
    Push(c, 0x0u);  // 00692A7B push 0x00
    c.eax = c.esp + 0x10u;  // 00692A7D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00692A81 push 0xD786B4C
    Push(c, c.eax);  // 00692A86 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00692A87 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00692A95);  // 00692A8F call [0x009221C4]
    Push(c, c.eax);  // 00692A95 push eax
    CallAt(c, R32(0x922568u), 0x00692A9C);  // 00692A96 call [0x00922568]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00692A9C or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00692A9F add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00692AA2 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00692AA6 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00692AAF);  // 00692AAA call 0x0011D640
    Push(c, 0x815AC8u);  // 00692AAF push 0x815AC8
    c.ecx = c.esp + 0x8u;  // 00692AB4 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00692ABD);  // 00692AB8 call 0x0011EB50
    Push(c, 0x0u);  // 00692ABD push 0x00
    Push(c, 0x0u);  // 00692ABF push 0x00
    Push(c, 0x0u);  // 00692AC1 push 0x00
    c.ecx = c.esp + 0x10u;  // 00692AC3 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00692AC7 push 0xD786B4C
    Push(c, c.ecx);  // 00692ACC push ecx
    W32(c.esp + 0x28u, 0x1u);  // 00692ACD mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x00692ADB);  // 00692AD5 call [0x009221C4]
    Push(c, c.eax);  // 00692ADB push eax
    CallAt(c, R32(0x9227C0u), 0x00692AE2);  // 00692ADC call [0x009227C0]
    c.esp = c.esp + 0x18u;  // 00692AE2 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00692AE5 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00692AE9 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00692AF2);  // 00692AED call 0x0011D640
    Push(c, 0x815AB4u);  // 00692AF2 push 0x815AB4
    c.ecx = c.esp + 0x8u;  // 00692AF7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00692B00);  // 00692AFB call 0x0011EB50
    Push(c, 0x0u);  // 00692B00 push 0x00
    Push(c, 0x0u);  // 00692B02 push 0x00
    Push(c, 0x0u);  // 00692B04 push 0x00
    c.edx = c.esp + 0x10u;  // 00692B06 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00692B0A push 0xD786B4C
    Push(c, c.edx);  // 00692B0F push edx
    W32(c.esp + 0x28u, 0x2u);  // 00692B10 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221C4u), 0x00692B1E);  // 00692B18 call [0x009221C4]
    Push(c, c.eax);  // 00692B1E push eax
    CallAt(c, R32(0x922568u), 0x00692B25);  // 00692B1F call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00692B25 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00692B28 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00692B2C mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00692B35);  // 00692B30 call 0x0011D640
    Push(c, 0x815AB4u);  // 00692B35 push 0x815AB4
    c.ecx = c.esp + 0x8u;  // 00692B3A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00692B43);  // 00692B3E call 0x0011EB50
    Push(c, 0x0u);  // 00692B43 push 0x00
    Push(c, 0x0u);  // 00692B45 push 0x00
    Push(c, 0x0u);  // 00692B47 push 0x00
    c.eax = c.esp + 0x10u;  // 00692B49 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00692B4D push 0xD786B4C
    Push(c, c.eax);  // 00692B52 push eax
    W32(c.esp + 0x28u, 0x3u);  // 00692B53 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221C4u), 0x00692B61);  // 00692B5B call [0x009221C4]
    Push(c, c.eax);  // 00692B61 push eax
    CallAt(c, R32(0x9227C0u), 0x00692B68);  // 00692B62 call [0x009227C0]
    c.esp = c.esp + 0x18u;  // 00692B68 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00692B6B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00692B6F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00692B78);  // 00692B73 call 0x0011D640
    Push(c, 0x815AA0u);  // 00692B78 push 0x815AA0
    c.ecx = c.esp + 0x8u;  // 00692B7D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00692B86);  // 00692B81 call 0x0011EB50
    Push(c, 0x0u);  // 00692B86 push 0x00
    W32(c.esp + 0x18u, 0x4u);  // 00692B88 mov dword ptr [esp+0x18], 0x04
    Push(c, 0x0u);  // 00692B90 push 0x00
    Push(c, 0x0u);  // 00692B92 push 0x00
    c.ecx = c.esp + 0x10u;  // 00692B94 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00692B98 push 0xD786B4C
    Push(c, c.ecx);  // 00692B9D push ecx
    CallAt(c, R32(0x9221C4u), 0x00692BA4);  // 00692B9E call [0x009221C4]
    Push(c, c.eax);  // 00692BA4 push eax
    CallAt(c, R32(0x922568u), 0x00692BAB);  // 00692BA5 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00692BAB add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00692BAE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00692BB2 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00692BBB);  // 00692BB6 call 0x0011D640
    Push(c, 0x815AA0u);  // 00692BBB push 0x815AA0
    c.ecx = c.esp + 0x8u;  // 00692BC0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00692BC9);  // 00692BC4 call 0x0011EB50
    Push(c, 0x0u);  // 00692BC9 push 0x00
    Push(c, 0x0u);  // 00692BCB push 0x00
    Push(c, 0x0u);  // 00692BCD push 0x00
    c.edx = c.esp + 0x10u;  // 00692BCF lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00692BD3 push 0xD786B4C
    Push(c, c.edx);  // 00692BD8 push edx
    W32(c.esp + 0x28u, 0x5u);  // 00692BD9 mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x9221C4u), 0x00692BE7);  // 00692BE1 call [0x009221C4]
    Push(c, c.eax);  // 00692BE7 push eax
    CallAt(c, R32(0x9227C0u), 0x00692BEE);  // 00692BE8 call [0x009227C0]
    c.esp = c.esp + 0x18u;  // 00692BEE add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00692BF1 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00692BF5 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00692BFE);  // 00692BF9 call 0x0011D640
    Push(c, 0x815A8Cu);  // 00692BFE push 0x815A8C
    c.ecx = c.esp + 0x8u;  // 00692C03 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00692C0C);  // 00692C07 call 0x0011EB50
    Push(c, 0x0u);  // 00692C0C push 0x00
    Push(c, 0x0u);  // 00692C0E push 0x00
    Push(c, 0x0u);  // 00692C10 push 0x00
    c.eax = c.esp + 0x10u;  // 00692C12 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00692C16 push 0xD786B4C
    Push(c, c.eax);  // 00692C1B push eax
    W32(c.esp + 0x28u, 0x6u);  // 00692C1C mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x9221C4u), 0x00692C2A);  // 00692C24 call [0x009221C4]
    Push(c, c.eax);  // 00692C2A push eax
    CallAt(c, R32(0x922568u), 0x00692C31);  // 00692C2B call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00692C31 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00692C34 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00692C38 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00692C41);  // 00692C3C call 0x0011D640
    Push(c, 0x815A8Cu);  // 00692C41 push 0x815A8C
    c.ecx = c.esp + 0x8u;  // 00692C46 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00692C4F);  // 00692C4A call 0x0011EB50
    Push(c, 0x0u);  // 00692C4F push 0x00
    Push(c, 0x0u);  // 00692C51 push 0x00
    Push(c, 0x0u);  // 00692C53 push 0x00
    c.ecx = c.esp + 0x10u;  // 00692C55 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00692C59 push 0xD786B4C
    Push(c, c.ecx);  // 00692C5E push ecx
    W32(c.esp + 0x28u, 0x7u);  // 00692C5F mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x9221C4u), 0x00692C6D);  // 00692C67 call [0x009221C4]
    Push(c, c.eax);  // 00692C6D push eax
    CallAt(c, R32(0x9227C0u), 0x00692C74);  // 00692C6E call [0x009227C0]
    c.esp = c.esp + 0x18u;  // 00692C74 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00692C77 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00692C7B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00692C84);  // 00692C7F call 0x0011D640
    Push(c, 0x815A78u);  // 00692C84 push 0x815A78
    c.ecx = c.esp + 0x8u;  // 00692C89 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00692C92);  // 00692C8D call 0x0011EB50
    Push(c, 0x0u);  // 00692C92 push 0x00
    Push(c, 0x0u);  // 00692C94 push 0x00
    Push(c, 0x0u);  // 00692C96 push 0x00
    c.edx = c.esp + 0x10u;  // 00692C98 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00692C9C push 0xD786B4C
    Push(c, c.edx);  // 00692CA1 push edx
    W32(c.esp + 0x28u, 0x8u);  // 00692CA2 mov dword ptr [esp+0x28], 0x08
    CallAt(c, R32(0x9221C4u), 0x00692CB0);  // 00692CAA call [0x009221C4]
    Push(c, c.eax);  // 00692CB0 push eax
    CallAt(c, R32(0x922568u), 0x00692CB7);  // 00692CB1 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00692CB7 add esp, 0x18
    W32(c.esp + 0x14u, c.esi);  // 00692CBA mov [esp+0x14], esi
    c.ecx = c.esp + 0x4u;  // 00692CBE lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x00692CC7);  // 00692CC2 call 0x0011D640
    Push(c, 0x815A78u);  // 00692CC7 push 0x815A78
    c.ecx = c.esp + 0xCu;  // 00692CCC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00692CD5);  // 00692CD0 call 0x0011EB50
    Push(c, 0x0u);  // 00692CD5 push 0x00
    Push(c, 0x0u);  // 00692CD7 push 0x00
    Push(c, 0x0u);  // 00692CD9 push 0x00
    c.eax = c.esp + 0x14u;  // 00692CDB lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00692CDF push 0xD786B4C
    Push(c, c.eax);  // 00692CE4 push eax
    W32(c.esp + 0x28u, 0x9u);  // 00692CE5 mov dword ptr [esp+0x28], 0x09
    CallAt(c, R32(0x9221C4u), 0x00692CF3);  // 00692CED call [0x009221C4]
    Push(c, c.eax);  // 00692CF3 push eax
    CallAt(c, R32(0x9227C0u), 0x00692CFA);  // 00692CF4 call [0x009227C0]
    c.esp = c.esp + 0x18u;  // 00692CFA add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00692CFD lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 00692D01 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00692D0A);  // 00692D05 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00692D0A mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 00692D0E pop esi
    W32(c.fs_base, c.ecx);  // 00692D0F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00692D16 add esp, 0x14
    return Ret(c);  // 00692D19 ret
}

// LevelScript_omaha_beach_AnimHandles_omaha_boat_drones (00693010): no calls: works on its arguments and the words they point to
void LevelScript_omaha_beach_AnimHandles_omaha_boat_drones(X86Context& c) {
    if (c.ecx <= 0xAFFC7A7Au) {  // 00693016 jnbe 0x0069316D
        if (c.ecx != 0xAFFC7A7Au) {  // 0069301C jz 0x00693152
            if (c.ecx <= 0x7AEB613Bu) {  // 00693028 jnbe 0x006930E5
                if (c.ecx != 0x7AEB613Bu) {  // 0069302E jz 0x006930CA
                    if (c.ecx <= 0x7AEB6139u) {  // 0069303A jnbe 0x006930A3
                        if (c.ecx != 0x7AEB6139u) {  // 0069303C jz 0x00693088
                            if (c.ecx != 0x38B194u) {  // 00693044 jz 0x0069306D
                                if (c.ecx != 0x6FF7330Cu) goto loc_0069321B;  // 0069304C jnz 0x0069321B
                                if (c.eax != 0) {  // 00693054 jz 0x00693064
                                    c.ecx = R32(0x8CAA78u);  // 00693056 mov ecx, [0x008CAA78]
                                    W32(c.eax, c.ecx);  // 0069305C mov [eax], ecx
                                    c.eax = R32(0x8CAA78u);  // 0069305E mov eax, [0x008CAA78]
                                    return Ret(c);  // 00693063 ret
                                }
                                W32(0x8CAA78u, c.edx);  // 00693064 mov [0x008CAA78], edx
                                c.eax = c.edx;  // 0069306A mov eax, edx
                                return Ret(c);  // 0069306C ret
                            }
                            if (c.eax != 0) {  // 0069306F jz 0x0069307F
                                c.edx = R32(0x8CAACCu);  // 00693071 mov edx, [0x008CAACC]
                                W32(c.eax, c.edx);  // 00693077 mov [eax], edx
                                c.eax = R32(0x8CAACCu);  // 00693079 mov eax, [0x008CAACC]
                                return Ret(c);  // 0069307E ret
                            }
                            W32(0x8CAACCu, c.edx);  // 0069307F mov [0x008CAACC], edx
                            c.eax = c.edx;  // 00693085 mov eax, edx
                            return Ret(c);  // 00693087 ret
                        }
                        if (c.eax != 0) {  // 0069308A jz 0x0069309A
                            c.ecx = R32(0x8CAAC0u);  // 0069308C mov ecx, [0x008CAAC0]
                            W32(c.eax, c.ecx);  // 00693092 mov [eax], ecx
                            c.eax = R32(0x8CAAC0u);  // 00693094 mov eax, [0x008CAAC0]
                            return Ret(c);  // 00693099 ret
                        }
                        W32(0x8CAAC0u, c.edx);  // 0069309A mov [0x008CAAC0], edx
                        c.eax = c.edx;  // 006930A0 mov eax, edx
                        return Ret(c);  // 006930A2 ret
                    }
                    if (c.ecx != 0x7AEB613Au) goto loc_0069321B;  // 006930A9 jnz 0x0069321B
                    if (c.eax != 0) {  // 006930B1 jz 0x006930C1
                        c.edx = R32(0x8CAAA8u);  // 006930B3 mov edx, [0x008CAAA8]
                        W32(c.eax, c.edx);  // 006930B9 mov [eax], edx
                        c.eax = R32(0x8CAAA8u);  // 006930BB mov eax, [0x008CAAA8]
                        return Ret(c);  // 006930C0 ret
                    }
                    W32(0x8CAAA8u, c.edx);  // 006930C1 mov [0x008CAAA8], edx
                    c.eax = c.edx;  // 006930C7 mov eax, edx
                    return Ret(c);  // 006930C9 ret
                }
                if (c.eax != 0) {  // 006930CC jz 0x006930DC
                    c.ecx = R32(0x8CAA90u);  // 006930CE mov ecx, [0x008CAA90]
                    W32(c.eax, c.ecx);  // 006930D4 mov [eax], ecx
                    c.eax = R32(0x8CAA90u);  // 006930D6 mov eax, [0x008CAA90]
                    return Ret(c);  // 006930DB ret
                }
                W32(0x8CAA90u, c.edx);  // 006930DC mov [0x008CAA90], edx
                c.eax = c.edx;  // 006930E2 mov eax, edx
                return Ret(c);  // 006930E4 ret
            }
            if (c.ecx != 0x95E17D34u) {  // 006930EB jz 0x00693137
                if (c.ecx != 0x95E17D35u) {  // 006930F3 jz 0x0069311C
                    if (c.ecx != 0x95E17D36u) goto loc_0069321B;  // 006930FB jnz 0x0069321B
                    if (c.eax != 0) {  // 00693103 jz 0x00693113
                        c.edx = R32(0x8CAAD8u);  // 00693105 mov edx, [0x008CAAD8]
                        W32(c.eax, c.edx);  // 0069310B mov [eax], edx
                        c.eax = R32(0x8CAAD8u);  // 0069310D mov eax, [0x008CAAD8]
                        return Ret(c);  // 00693112 ret
                    }
                    W32(0x8CAAD8u, c.edx);  // 00693113 mov [0x008CAAD8], edx
                    c.eax = c.edx;  // 00693119 mov eax, edx
                    return Ret(c);  // 0069311B ret
                }
                if (c.eax != 0) {  // 0069311E jz 0x0069312E
                    c.ecx = R32(0x8CAAE4u);  // 00693120 mov ecx, [0x008CAAE4]
                    W32(c.eax, c.ecx);  // 00693126 mov [eax], ecx
                    c.eax = R32(0x8CAAE4u);  // 00693128 mov eax, [0x008CAAE4]
                    return Ret(c);  // 0069312D ret
                }
                W32(0x8CAAE4u, c.edx);  // 0069312E mov [0x008CAAE4], edx
                c.eax = c.edx;  // 00693134 mov eax, edx
                return Ret(c);  // 00693136 ret
            }
            if (c.eax != 0) {  // 00693139 jz 0x00693149
                c.edx = R32(0x8CAAF0u);  // 0069313B mov edx, [0x008CAAF0]
                W32(c.eax, c.edx);  // 00693141 mov [eax], edx
                c.eax = R32(0x8CAAF0u);  // 00693143 mov eax, [0x008CAAF0]
                return Ret(c);  // 00693148 ret
            }
            W32(0x8CAAF0u, c.edx);  // 00693149 mov [0x008CAAF0], edx
            c.eax = c.edx;  // 0069314F mov eax, edx
            return Ret(c);  // 00693151 ret
        }
        if (c.eax != 0) {  // 00693154 jz 0x00693164
            c.ecx = R32(0x8CAA60u);  // 00693156 mov ecx, [0x008CAA60]
            W32(c.eax, c.ecx);  // 0069315C mov [eax], ecx
            c.eax = R32(0x8CAA60u);  // 0069315E mov eax, [0x008CAA60]
            return Ret(c);  // 00693163 ret
        }
        W32(0x8CAA60u, c.edx);  // 00693164 mov [0x008CAA60], edx
        c.eax = c.edx;  // 0069316A mov eax, edx
        return Ret(c);  // 0069316C ret
    }
    if (c.ecx <= 0xBAEB613Au) {  // 00693173 jnbe 0x00693203
        if (c.ecx != 0xBAEB613Au) {  // 00693179 jz 0x006931E8
            if (c.ecx != 0xAFFC7A7Cu) {  // 00693181 jz 0x006931CD
                if (c.ecx != 0xAFFC7A7Du) {  // 00693189 jz 0x006931B2
                    if (c.ecx != 0xAFFC7A7Fu) goto loc_0069321B;  // 00693191 jnz 0x0069321B
                    if (c.eax != 0) {  // 00693199 jz 0x006931A9
                        c.edx = R32(0x8CAA3Cu);  // 0069319B mov edx, [0x008CAA3C]
                        W32(c.eax, c.edx);  // 006931A1 mov [eax], edx
                        c.eax = R32(0x8CAA3Cu);  // 006931A3 mov eax, [0x008CAA3C]
                        return Ret(c);  // 006931A8 ret
                    }
                    W32(0x8CAA3Cu, c.edx);  // 006931A9 mov [0x008CAA3C], edx
                    c.eax = c.edx;  // 006931AF mov eax, edx
                    return Ret(c);  // 006931B1 ret
                }
                if (c.eax != 0) {  // 006931B4 jz 0x006931C4
                    c.ecx = R32(0x8CAA54u);  // 006931B6 mov ecx, [0x008CAA54]
                    W32(c.eax, c.ecx);  // 006931BC mov [eax], ecx
                    c.eax = R32(0x8CAA54u);  // 006931BE mov eax, [0x008CAA54]
                    return Ret(c);  // 006931C3 ret
                }
                W32(0x8CAA54u, c.edx);  // 006931C4 mov [0x008CAA54], edx
                c.eax = c.edx;  // 006931CA mov eax, edx
                return Ret(c);  // 006931CC ret
            }
            if (c.eax != 0) {  // 006931CF jz 0x006931DF
                c.edx = R32(0x8CAA48u);  // 006931D1 mov edx, [0x008CAA48]
                W32(c.eax, c.edx);  // 006931D7 mov [eax], edx
                c.eax = R32(0x8CAA48u);  // 006931D9 mov eax, [0x008CAA48]
                return Ret(c);  // 006931DE ret
            }
            W32(0x8CAA48u, c.edx);  // 006931DF mov [0x008CAA48], edx
            c.eax = c.edx;  // 006931E5 mov eax, edx
            return Ret(c);  // 006931E7 ret
        }
        if (c.eax != 0) {  // 006931EA jz 0x006931FA
            c.ecx = R32(0x8CAAB4u);  // 006931EC mov ecx, [0x008CAAB4]
            W32(c.eax, c.ecx);  // 006931F2 mov [eax], ecx
            c.eax = R32(0x8CAAB4u);  // 006931F4 mov eax, [0x008CAAB4]
            return Ret(c);  // 006931F9 ret
        }
        W32(0x8CAAB4u, c.edx);  // 006931FA mov [0x008CAAB4], edx
        c.eax = c.edx;  // 00693200 mov eax, edx
        return Ret(c);  // 00693202 ret
    }
    if (c.ecx == 0xBAEB613Bu) goto loc_00693254;  // 00693209 jz 0x00693254
    if (c.ecx == 0xF32F83E2u) goto loc_00693239;  // 00693211 jz 0x00693239
    if (c.ecx == 0xF4394C26u) goto loc_0069321E;  // 00693219 jz 0x0069321E
loc_0069321B:
    c.eax = 0u;  // 0069321B xor eax, eax
    return Ret(c);  // 0069321D ret
loc_0069321E:
    if (c.eax == 0) return Jump(c, 0x00693230);  // 00693220 jz 0x00693230
    c.edx = R32(0x8CAA6Cu);  // 00693222 mov edx, [0x008CAA6C]
    W32(c.eax, c.edx);  // 00693228 mov [eax], edx
    c.eax = R32(0x8CAA6Cu);  // 0069322A mov eax, [0x008CAA6C]
    return Ret(c);  // 0069322F ret
loc_00693239:
    if (c.eax != 0) {  // 0069323B jz 0x0069324B
        c.ecx = R32(0x8CAA84u);  // 0069323D mov ecx, [0x008CAA84]
        W32(c.eax, c.ecx);  // 00693243 mov [eax], ecx
        c.eax = R32(0x8CAA84u);  // 00693245 mov eax, [0x008CAA84]
        return Ret(c);  // 0069324A ret
    }
    W32(0x8CAA84u, c.edx);  // 0069324B mov [0x008CAA84], edx
    c.eax = c.edx;  // 00693251 mov eax, edx
    return Ret(c);  // 00693253 ret
loc_00693254:
    if (c.eax != 0) {  // 00693256 jz 0x00693266
        c.edx = R32(0x8CAA9Cu);  // 00693258 mov edx, [0x008CAA9C]
        W32(c.eax, c.edx);  // 0069325E mov [eax], edx
        c.eax = R32(0x8CAA9Cu);  // 00693260 mov eax, [0x008CAA9C]
        return Ret(c);  // 00693265 ret
    }
    W32(0x8CAA9Cu, c.edx);  // 00693266 mov [0x008CAA9C], edx
    c.eax = c.edx;  // 0069326C mov eax, edx
    return Ret(c);  // 0069326E ret
}

// BroLvl_omaheach_SetStatic8CAA6C (00693230): (edx) the word at 0x8CAA6C set to edx, which is returned
void BroLvl_omaheach_SetStatic8CAA6C(X86Context& c) {
    W32(0x8CAA6Cu, c.edx);  // 00693230 mov [0x008CAA6C], edx
    c.eax = c.edx;  // 00693236 mov eax, edx
    return Ret(c);  // 00693238 ret
}

// LevelScript_omaha_beach_AnimHandles_omaha_depot_bunkers (006936D0): no calls: works on its arguments and the words they point to
void LevelScript_omaha_beach_AnimHandles_omaha_depot_bunkers(X86Context& c) {
    if (c.ecx > 0x963A7AF6u) goto loc_00693849;  // 006936D6 jnbe 0x00693849
    if (c.ecx == 0x963A7AF6u) goto loc_0069382E;  // 006936DC jz 0x0069382E
    if (c.ecx > 0x963A7AF0u) goto loc_006937AC;  // 006936E8 jnbe 0x006937AC
    if (c.ecx == 0x963A7AF0u) goto loc_00693791;  // 006936EE jz 0x00693791
    c.ecx = c.ecx + 0xDCEC4C50u;  // 006936F4 add ecx, 0xDCEC4C50
    if (c.ecx > 0x7u) goto loc_0069398A;  // 006936FD jnbe 0x0069398A
    switch (R32(c.ecx * 4 + 0x693990u)) {  // 00693703 jmp [ecx*4+0x693990]
    case 0x69375Bu: goto loc_0069375B;
    case 0x693776u: goto loc_00693776;
    case 0x69398Au: goto loc_0069398A;
    case 0x69370Au: goto loc_0069370A;
    case 0x693725u: goto loc_00693725;
    case 0x693740u: goto loc_00693740;
    default: return Jump(c, R32(c.ecx * 4 + 0x693990u));
    }
loc_0069370A:
    if (c.eax != 0) {  // 0069370C jz 0x0069371C
        c.ecx = R32(0x8CACA0u);  // 0069370E mov ecx, [0x008CACA0]
        W32(c.eax, c.ecx);  // 00693714 mov [eax], ecx
        c.eax = R32(0x8CACA0u);  // 00693716 mov eax, [0x008CACA0]
        return Ret(c);  // 0069371B ret
    }
    W32(0x8CACA0u, c.edx);  // 0069371C mov [0x008CACA0], edx
    c.eax = c.edx;  // 00693722 mov eax, edx
    return Ret(c);  // 00693724 ret
loc_00693725:
    if (c.eax != 0) {  // 00693727 jz 0x00693737
        c.edx = R32(0x8CACACu);  // 00693729 mov edx, [0x008CACAC]
        W32(c.eax, c.edx);  // 0069372F mov [eax], edx
        c.eax = R32(0x8CACACu);  // 00693731 mov eax, [0x008CACAC]
        return Ret(c);  // 00693736 ret
    }
    W32(0x8CACACu, c.edx);  // 00693737 mov [0x008CACAC], edx
    c.eax = c.edx;  // 0069373D mov eax, edx
    return Ret(c);  // 0069373F ret
loc_00693740:
    if (c.eax != 0) {  // 00693742 jz 0x00693752
        c.ecx = R32(0x8CACB8u);  // 00693744 mov ecx, [0x008CACB8]
        W32(c.eax, c.ecx);  // 0069374A mov [eax], ecx
        c.eax = R32(0x8CACB8u);  // 0069374C mov eax, [0x008CACB8]
        return Ret(c);  // 00693751 ret
    }
    W32(0x8CACB8u, c.edx);  // 00693752 mov [0x008CACB8], edx
    c.eax = c.edx;  // 00693758 mov eax, edx
    return Ret(c);  // 0069375A ret
loc_0069375B:
    if (c.eax != 0) {  // 0069375D jz 0x0069376D
        c.edx = R32(0x8CACC4u);  // 0069375F mov edx, [0x008CACC4]
        W32(c.eax, c.edx);  // 00693765 mov [eax], edx
        c.eax = R32(0x8CACC4u);  // 00693767 mov eax, [0x008CACC4]
        return Ret(c);  // 0069376C ret
    }
    W32(0x8CACC4u, c.edx);  // 0069376D mov [0x008CACC4], edx
    c.eax = c.edx;  // 00693773 mov eax, edx
    return Ret(c);  // 00693775 ret
loc_00693776:
    if (c.eax != 0) {  // 00693778 jz 0x00693788
        c.ecx = R32(0x8CACD0u);  // 0069377A mov ecx, [0x008CACD0]
        W32(c.eax, c.ecx);  // 00693780 mov [eax], ecx
        c.eax = R32(0x8CACD0u);  // 00693782 mov eax, [0x008CACD0]
        return Ret(c);  // 00693787 ret
    }
    W32(0x8CACD0u, c.edx);  // 00693788 mov [0x008CACD0], edx
    c.eax = c.edx;  // 0069378E mov eax, edx
    return Ret(c);  // 00693790 ret
loc_00693791:
    if (c.eax != 0) {  // 00693793 jz 0x006937A3
        c.edx = R32(0x8CACF4u);  // 00693795 mov edx, [0x008CACF4]
        W32(c.eax, c.edx);  // 0069379B mov [eax], edx
        c.eax = R32(0x8CACF4u);  // 0069379D mov eax, [0x008CACF4]
        return Ret(c);  // 006937A2 ret
    }
    W32(0x8CACF4u, c.edx);  // 006937A3 mov [0x008CACF4], edx
    c.eax = c.edx;  // 006937A9 mov eax, edx
    return Ret(c);  // 006937AB ret
loc_006937AC:
    c.ecx = c.ecx + 0x69C5850Fu;  // 006937AC add ecx, 0x69C5850F
    if (c.ecx > 0x4u) goto loc_0069398A;  // 006937B5 jnbe 0x0069398A
    switch (R32(c.ecx * 4 + 0x6939B0u)) {  // 006937BB jmp [ecx*4+0x6939B0]
    case 0x6937DDu: goto loc_006937DD;
    case 0x69398Au: goto loc_0069398A;
    case 0x6937C2u: goto loc_006937C2;
    case 0x6937F8u: goto loc_006937F8;
    case 0x693813u: goto loc_00693813;
    default: return Jump(c, R32(c.ecx * 4 + 0x6939B0u));
    }
loc_006937C2:
    if (c.eax != 0) {  // 006937C4 jz 0x006937D4
        c.ecx = R32(0x8CACDCu);  // 006937C6 mov ecx, [0x008CACDC]
        W32(c.eax, c.ecx);  // 006937CC mov [eax], ecx
        c.eax = R32(0x8CACDCu);  // 006937CE mov eax, [0x008CACDC]
        return Ret(c);  // 006937D3 ret
    }
    W32(0x8CACDCu, c.edx);  // 006937D4 mov [0x008CACDC], edx
    c.eax = c.edx;  // 006937DA mov eax, edx
    return Ret(c);  // 006937DC ret
loc_006937DD:
    if (c.eax != 0) {  // 006937DF jz 0x006937EF
        c.edx = R32(0x8CAD00u);  // 006937E1 mov edx, [0x008CAD00]
        W32(c.eax, c.edx);  // 006937E7 mov [eax], edx
        c.eax = R32(0x8CAD00u);  // 006937E9 mov eax, [0x008CAD00]
        return Ret(c);  // 006937EE ret
    }
    W32(0x8CAD00u, c.edx);  // 006937EF mov [0x008CAD00], edx
    c.eax = c.edx;  // 006937F5 mov eax, edx
    return Ret(c);  // 006937F7 ret
loc_006937F8:
    if (c.eax != 0) {  // 006937FA jz 0x0069380A
        c.ecx = R32(0x8CAD18u);  // 006937FC mov ecx, [0x008CAD18]
        W32(c.eax, c.ecx);  // 00693802 mov [eax], ecx
        c.eax = R32(0x8CAD18u);  // 00693804 mov eax, [0x008CAD18]
        return Ret(c);  // 00693809 ret
    }
    W32(0x8CAD18u, c.edx);  // 0069380A mov [0x008CAD18], edx
    c.eax = c.edx;  // 00693810 mov eax, edx
    return Ret(c);  // 00693812 ret
loc_00693813:
    if (c.eax != 0) {  // 00693815 jz 0x00693825
        c.edx = R32(0x8CAD24u);  // 00693817 mov edx, [0x008CAD24]
        W32(c.eax, c.edx);  // 0069381D mov [eax], edx
        c.eax = R32(0x8CAD24u);  // 0069381F mov eax, [0x008CAD24]
        return Ret(c);  // 00693824 ret
    }
    W32(0x8CAD24u, c.edx);  // 00693825 mov [0x008CAD24], edx
    c.eax = c.edx;  // 0069382B mov eax, edx
    return Ret(c);  // 0069382D ret
loc_0069382E:
    if (c.eax != 0) {  // 00693830 jz 0x00693840
        c.ecx = R32(0x8CAD0Cu);  // 00693832 mov ecx, [0x008CAD0C]
        W32(c.eax, c.ecx);  // 00693838 mov [eax], ecx
        c.eax = R32(0x8CAD0Cu);  // 0069383A mov eax, [0x008CAD0C]
        return Ret(c);  // 0069383F ret
    }
    W32(0x8CAD0Cu, c.edx);  // 00693840 mov [0x008CAD0C], edx
    c.eax = c.edx;  // 00693846 mov eax, edx
    return Ret(c);  // 00693848 ret
loc_00693849:
    if (c.ecx <= 0xE313B3B1u) {  // 0069384F jnbe 0x0069390C
        if (c.ecx != 0xE313B3B1u) {  // 00693855 jz 0x006938F1
            if (c.ecx <= 0xC74F5E42u) {  // 00693861 jnbe 0x006938CA
                if (c.ecx != 0xC74F5E42u) {  // 00693863 jz 0x006938AF
                    if (c.ecx != 0x963A7AFAu) {  // 0069386B jz 0x00693894
                        if (c.ecx != 0x963A7AFBu) goto loc_0069398A;  // 00693873 jnz 0x0069398A
                        if (c.eax != 0) {  // 0069387B jz 0x0069388B
                            c.edx = R32(0x8CAD3Cu);  // 0069387D mov edx, [0x008CAD3C]
                            W32(c.eax, c.edx);  // 00693883 mov [eax], edx
                            c.eax = R32(0x8CAD3Cu);  // 00693885 mov eax, [0x008CAD3C]
                            return Ret(c);  // 0069388A ret
                        }
                        W32(0x8CAD3Cu, c.edx);  // 0069388B mov [0x008CAD3C], edx
                        c.eax = c.edx;  // 00693891 mov eax, edx
                        return Ret(c);  // 00693893 ret
                    }
                    if (c.eax != 0) {  // 00693896 jz 0x006938A6
                        c.ecx = R32(0x8CAD30u);  // 00693898 mov ecx, [0x008CAD30]
                        W32(c.eax, c.ecx);  // 0069389E mov [eax], ecx
                        c.eax = R32(0x8CAD30u);  // 006938A0 mov eax, [0x008CAD30]
                        return Ret(c);  // 006938A5 ret
                    }
                    W32(0x8CAD30u, c.edx);  // 006938A6 mov [0x008CAD30], edx
                    c.eax = c.edx;  // 006938AC mov eax, edx
                    return Ret(c);  // 006938AE ret
                }
                if (c.eax != 0) {  // 006938B1 jz 0x006938C1
                    c.edx = R32(0x8CACE8u);  // 006938B3 mov edx, [0x008CACE8]
                    W32(c.eax, c.edx);  // 006938B9 mov [eax], edx
                    c.eax = R32(0x8CACE8u);  // 006938BB mov eax, [0x008CACE8]
                    return Ret(c);  // 006938C0 ret
                }
                W32(0x8CACE8u, c.edx);  // 006938C1 mov [0x008CACE8], edx
                c.eax = c.edx;  // 006938C7 mov eax, edx
                return Ret(c);  // 006938C9 ret
            }
            if (c.ecx != 0xE313B3B0u) goto loc_0069398A;  // 006938D0 jnz 0x0069398A
            if (c.eax != 0) {  // 006938D8 jz 0x006938E8
                c.ecx = R32(0x8CAC7Cu);  // 006938DA mov ecx, [0x008CAC7C]
                W32(c.eax, c.ecx);  // 006938E0 mov [eax], ecx
                c.eax = R32(0x8CAC7Cu);  // 006938E2 mov eax, [0x008CAC7C]
                return Ret(c);  // 006938E7 ret
            }
            W32(0x8CAC7Cu, c.edx);  // 006938E8 mov [0x008CAC7C], edx
            c.eax = c.edx;  // 006938EE mov eax, edx
            return Ret(c);  // 006938F0 ret
        }
        if (c.eax != 0) {  // 006938F3 jz 0x00693903
            c.edx = R32(0x8CAC88u);  // 006938F5 mov edx, [0x008CAC88]
            W32(c.eax, c.edx);  // 006938FB mov [eax], edx
            c.eax = R32(0x8CAC88u);  // 006938FD mov eax, [0x008CAC88]
            return Ret(c);  // 00693902 ret
        }
        W32(0x8CAC88u, c.edx);  // 00693903 mov [0x008CAC88], edx
        c.eax = c.edx;  // 00693909 mov eax, edx
        return Ret(c);  // 0069390B ret
    }
    c.ecx = c.ecx + 0x1CEC4C4Eu;  // 0069390C add ecx, 0x1CEC4C4E
    if (c.ecx > 0x5u) goto loc_0069398A;  // 00693915 jnbe 0x0069398A
    switch (R32(c.ecx * 4 + 0x6939C4u)) {  // 00693917 jmp [ecx*4+0x6939C4]
    case 0x69396Fu: goto loc_0069396F;
    case 0x69398Au: goto loc_0069398A;
    case 0x69391Eu: goto loc_0069391E;
    case 0x693939u: goto loc_00693939;
    case 0x693954u: goto loc_00693954;
    default: return Jump(c, R32(c.ecx * 4 + 0x6939C4u));
    }
loc_0069391E:
    if (c.eax != 0) {  // 00693920 jz 0x00693930
        c.ecx = R32(0x8CAC58u);  // 00693922 mov ecx, [0x008CAC58]
        W32(c.eax, c.ecx);  // 00693928 mov [eax], ecx
        c.eax = R32(0x8CAC58u);  // 0069392A mov eax, [0x008CAC58]
        return Ret(c);  // 0069392F ret
    }
    W32(0x8CAC58u, c.edx);  // 00693930 mov [0x008CAC58], edx
    c.eax = c.edx;  // 00693936 mov eax, edx
    return Ret(c);  // 00693938 ret
loc_00693939:
    if (c.eax != 0) {  // 0069393B jz 0x0069394B
        c.edx = R32(0x8CAC64u);  // 0069393D mov edx, [0x008CAC64]
        W32(c.eax, c.edx);  // 00693943 mov [eax], edx
        c.eax = R32(0x8CAC64u);  // 00693945 mov eax, [0x008CAC64]
        return Ret(c);  // 0069394A ret
    }
    W32(0x8CAC64u, c.edx);  // 0069394B mov [0x008CAC64], edx
    c.eax = c.edx;  // 00693951 mov eax, edx
    return Ret(c);  // 00693953 ret
loc_00693954:
    if (c.eax != 0) {  // 00693956 jz 0x00693966
        c.ecx = R32(0x8CAC70u);  // 00693958 mov ecx, [0x008CAC70]
        W32(c.eax, c.ecx);  // 0069395E mov [eax], ecx
        c.eax = R32(0x8CAC70u);  // 00693960 mov eax, [0x008CAC70]
        return Ret(c);  // 00693965 ret
    }
    W32(0x8CAC70u, c.edx);  // 00693966 mov [0x008CAC70], edx
    c.eax = c.edx;  // 0069396C mov eax, edx
    return Ret(c);  // 0069396E ret
loc_0069396F:
    if (c.eax != 0) {  // 00693971 jz 0x00693981
        c.edx = R32(0x8CAC94u);  // 00693973 mov edx, [0x008CAC94]
        W32(c.eax, c.edx);  // 00693979 mov [eax], edx
        c.eax = R32(0x8CAC94u);  // 0069397B mov eax, [0x008CAC94]
        return Ret(c);  // 00693980 ret
    }
    W32(0x8CAC94u, c.edx);  // 00693981 mov [0x008CAC94], edx
    c.eax = c.edx;  // 00693987 mov eax, edx
    return Ret(c);  // 00693989 ret
loc_0069398A:
    c.eax = 0u;  // 0069398A xor eax, eax
    return Ret(c);  // 0069398C ret
}

// LevelScript_omaha_beach_AnimHandle_GetSet (00693A70): calls BroScr_AnimHandle_GetSet, a tail jump to LevelScript_omaha_beach_AnimHandles_omaha_boat_drones, a tail jump to LevelScript_omaha_beach_AnimHandles_omaha_lci_exp, a tail jump to LevelScript_omaha_beach_AnimHandles_omaha_drones, a tail jump to LevelScript_omaha_beach_AnimHandles_omaha_lci, a tail jump to LevelScript_omaha_beach_AnimHandles_generic_human, a tail jump to LevelScript_omaha_beach_AnimHandles_omaha_depot_bunkers, a tail jump to LevelScript_omaha_beach_AnimHandles_omaha_higgins_prop, a tail jump to LevelScript_omaha_beach_AnimHandles_omaha_wounded, a tail jump to LevelScript_omaha_beach_AnimHandles_omaha_concrete, a tail jump to LevelScript_omaha_beach_AnimHandles_omaha_lci_prop
void LevelScript_omaha_beach_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 00693A70 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00693A71 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00693A75 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00693A76 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00693A7A push esi
    c.esi = R32(c.esp + 0x18u);  // 00693A7B mov esi, [esp+0x18]
    Push(c, c.edi);  // 00693A7F push edi
    c.edi = R32(c.esp + 0x20u);  // 00693A80 mov edi, [esp+0x20]
    Push(c, c.edi);  // 00693A84 push edi
    Push(c, c.esi);  // 00693A85 push esi
    Push(c, c.ebx);  // 00693A86 push ebx
    Push(c, c.ebp);  // 00693A87 push ebp
    CallAt(c, 0x00124AB0, 0x00693A8D);  // 00693A88 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 00693A8D add esp, 0x10
    if (c.eax != 0) {  // 00693A92 jz 0x00693A9E
        c.edi = Pop(c);  // 00693A94 pop edi
        c.esi = Pop(c);  // 00693A95 pop esi
        c.ebp = Pop(c);  // 00693A96 pop ebp
        c.eax = 0x1u;  // 00693A97 mov eax, 0x01
        c.ebx = Pop(c);  // 00693A9C pop ebx
        return Ret(c);  // 00693A9D ret
    }
    if (c.ebp > 0x9C313954u) goto loc_00693B52;  // 00693AA4 jnbe 0x00693B52
    if (c.ebp != 0x9C313954u) {  // 00693AAA jz 0x00693B21
        if (c.ebp <= 0x392E7FCCu) {  // 00693AB2 jnbe 0x00693AF3
            if (c.ebp != 0x392E7FCCu) {  // 00693AB4 jz 0x00693AE4
                if (c.ebp != 0x7B77895u) {  // 00693ABC jz 0x00693AD5
                    if (c.ebp != 0x317FC6F2u) goto loc_00693B29;  // 00693AC4 jnz 0x00693B29
                    c.edx = c.edi;  // 00693AC6 mov edx, edi
                    c.edi = Pop(c);  // 00693AC8 pop edi
                    c.eax = c.esi;  // 00693AC9 mov eax, esi
                    c.esi = Pop(c);  // 00693ACB pop esi
                    c.ebp = Pop(c);  // 00693ACC pop ebp
                    c.ecx = c.ebx;  // 00693ACD mov ecx, ebx
                    c.ebx = Pop(c);  // 00693ACF pop ebx
                    return Jump(c, 0x00693010);  // 00693AD0 jmp 0x00693010
                }
                c.edx = c.edi;  // 00693AD5 mov edx, edi
                c.edi = Pop(c);  // 00693AD7 pop edi
                c.eax = c.esi;  // 00693AD8 mov eax, esi
                c.esi = Pop(c);  // 00693ADA pop esi
                c.ebp = Pop(c);  // 00693ADB pop ebp
                c.ecx = c.ebx;  // 00693ADC mov ecx, ebx
                c.ebx = Pop(c);  // 00693ADE pop ebx
                return Jump(c, 0x006939E0);  // 00693ADF jmp 0x006939E0
            }
            c.edx = c.edi;  // 00693AE4 mov edx, edi
            c.edi = Pop(c);  // 00693AE6 pop edi
            c.eax = c.esi;  // 00693AE7 mov eax, esi
            c.esi = Pop(c);  // 00693AE9 pop esi
            c.ebp = Pop(c);  // 00693AEA pop ebp
            c.ecx = c.ebx;  // 00693AEB mov ecx, ebx
            c.ebx = Pop(c);  // 00693AED pop ebx
            return Jump(c, 0x00693490);  // 00693AEE jmp 0x00693490
        }
        if (c.ebp != 0x3B8FE918u) {  // 00693AF9 jz 0x00693B12
            if (c.ebp != 0x963E5079u) goto loc_00693B29;  // 00693B01 jnz 0x00693B29
            c.edx = c.edi;  // 00693B03 mov edx, edi
            c.edi = Pop(c);  // 00693B05 pop edi
            c.eax = c.esi;  // 00693B06 mov eax, esi
            c.esi = Pop(c);  // 00693B08 pop esi
            c.ebp = Pop(c);  // 00693B09 pop ebp
            c.ecx = c.ebx;  // 00693B0A mov ecx, ebx
            c.ebx = Pop(c);  // 00693B0C pop ebx
            return Jump(c, 0x00693680);  // 00693B0D jmp 0x00693680
        }
        c.edx = c.edi;  // 00693B12 mov edx, edi
        c.edi = Pop(c);  // 00693B14 pop edi
        c.eax = c.esi;  // 00693B15 mov eax, esi
        c.esi = Pop(c);  // 00693B17 pop esi
        c.ebp = Pop(c);  // 00693B18 pop ebp
        c.ecx = c.ebx;  // 00693B19 mov ecx, ebx
        c.ebx = Pop(c);  // 00693B1B pop ebx
        return Jump(c, 0x00693380);  // 00693B1C jmp 0x00693380
    }
    if (c.ebx == 0x3BD74874u) goto loc_00693B30;  // 00693B27 jz 0x00693B30
loc_00693B29:
    c.edi = Pop(c);  // 00693B29 pop edi
    c.esi = Pop(c);  // 00693B2A pop esi
    c.ebp = Pop(c);  // 00693B2B pop ebp
    c.eax = 0u;  // 00693B2C xor eax, eax
    c.ebx = Pop(c);  // 00693B2E pop ebx
    return Ret(c);  // 00693B2F ret
loc_00693B30:
    if (c.esi != 0) {  // 00693B32 jz 0x00693B45
        c.eax = R32(0x8CAB44u);  // 00693B34 mov eax, [0x008CAB44]
        c.edi = Pop(c);  // 00693B39 pop edi
        W32(c.esi, c.eax);  // 00693B3A mov [esi], eax
        c.eax = R32(0x8CAB44u);  // 00693B3C mov eax, [0x008CAB44]
        c.esi = Pop(c);  // 00693B41 pop esi
        c.ebp = Pop(c);  // 00693B42 pop ebp
        c.ebx = Pop(c);  // 00693B43 pop ebx
        return Ret(c);  // 00693B44 ret
    }
    W32(0x8CAB44u, c.edi);  // 00693B45 mov [0x008CAB44], edi
    c.eax = c.edi;  // 00693B4B mov eax, edi
    c.edi = Pop(c);  // 00693B4D pop edi
    c.esi = Pop(c);  // 00693B4E pop esi
    c.ebp = Pop(c);  // 00693B4F pop ebp
    c.ebx = Pop(c);  // 00693B50 pop ebx
    return Ret(c);  // 00693B51 ret
loc_00693B52:
    if (c.ebp <= 0xDE6FFF27u) {  // 00693B58 jnbe 0x00693B99
        if (c.ebp != 0xDE6FFF27u) {  // 00693B5A jz 0x00693B8A
            if (c.ebp != 0xABEF5304u) {  // 00693B62 jz 0x00693B7B
                if (c.ebp != 0xAE5BD42Au) goto loc_00693B29;  // 00693B6A jnz 0x00693B29
                c.edx = c.edi;  // 00693B6C mov edx, edi
                c.edi = Pop(c);  // 00693B6E pop edi
                c.eax = c.esi;  // 00693B6F mov eax, esi
                c.esi = Pop(c);  // 00693B71 pop esi
                c.ebp = Pop(c);  // 00693B72 pop ebp
                c.ecx = c.ebx;  // 00693B73 mov ecx, ebx
                c.ebx = Pop(c);  // 00693B75 pop ebx
                return Jump(c, 0x006936D0);  // 00693B76 jmp 0x006936D0
            }
            c.edx = c.edi;  // 00693B7B mov edx, edi
            c.edi = Pop(c);  // 00693B7D pop edi
            c.eax = c.esi;  // 00693B7E mov eax, esi
            c.esi = Pop(c);  // 00693B80 pop esi
            c.ebp = Pop(c);  // 00693B81 pop ebp
            c.ecx = c.ebx;  // 00693B82 mov ecx, ebx
            c.ebx = Pop(c);  // 00693B84 pop ebx
            return Jump(c, 0x006932E0);  // 00693B85 jmp 0x006932E0
        }
        c.edx = c.edi;  // 00693B8A mov edx, edi
        c.edi = Pop(c);  // 00693B8C pop edi
        c.eax = c.esi;  // 00693B8D mov eax, esi
        c.esi = Pop(c);  // 00693B8F pop esi
        c.ebp = Pop(c);  // 00693B90 pop ebp
        c.ecx = c.ebx;  // 00693B91 mov ecx, ebx
        c.ebx = Pop(c);  // 00693B93 pop ebx
        return Jump(c, 0x00693270);  // 00693B94 jmp 0x00693270
    }
    if (c.ebp != 0xF6E5B930u) {  // 00693B9F jz 0x00693BB8
        if (c.ebp != 0xFB24E63Eu) goto loc_00693B29;  // 00693BA7 jnz 0x00693B29
        c.edx = c.edi;  // 00693BA9 mov edx, edi
        c.edi = Pop(c);  // 00693BAB pop edi
        c.eax = c.esi;  // 00693BAC mov eax, esi
        c.esi = Pop(c);  // 00693BAE pop esi
        c.ebp = Pop(c);  // 00693BAF pop ebp
        c.ecx = c.ebx;  // 00693BB0 mov ecx, ebx
        c.ebx = Pop(c);  // 00693BB2 pop ebx
        return Jump(c, 0x00693610);  // 00693BB3 jmp 0x00693610
    }
    c.edx = c.edi;  // 00693BB8 mov edx, edi
    c.edi = Pop(c);  // 00693BBA pop edi
    c.eax = c.esi;  // 00693BBB mov eax, esi
    c.esi = Pop(c);  // 00693BBD pop esi
    c.ebp = Pop(c);  // 00693BBE pop ebp
    c.ecx = c.ebx;  // 00693BBF mov ecx, ebx
    c.ebx = Pop(c);  // 00693BC1 pop ebx
    return Jump(c, 0x00693A10);  // 00693BC2 jmp 0x00693A10
}

// LevelScript_omaha_beach_AnimHandle_Lookup (00693BF0): calls BroScr_AnimHandle_Lookup, LevelScript_omaha_beach_AnimHandles_omaha_boat_drones, LevelScript_omaha_beach_AnimHandles_omaha_lci_exp, LevelScript_omaha_beach_AnimHandles_omaha_drones, LevelScript_omaha_beach_AnimHandles_omaha_lci, LevelScript_omaha_beach_AnimHandles_generic_human, LevelScript_omaha_beach_AnimHandles_omaha_depot_bunkers, LevelScript_omaha_beach_AnimHandles_omaha_higgins_prop, LevelScript_omaha_beach_AnimHandles_omaha_wounded, LevelScript_omaha_beach_AnimHandles_omaha_concrete, LevelScript_omaha_beach_AnimHandles_omaha_lci_prop
void LevelScript_omaha_beach_AnimHandle_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 00693BF0 push ecx
    Push(c, c.esi);  // 00693BF1 push esi
    c.esi = R32(c.esp + 0xCu);  // 00693BF2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00693BF6 push edi
    c.edi = R32(c.esp + 0x14u);  // 00693BF7 mov edi, [esp+0x14]
    Push(c, c.edi);  // 00693BFB push edi
    Push(c, c.esi);  // 00693BFC push esi
    CallAt(c, 0x00124BE0, 0x00693C02);  // 00693BFD call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 00693C02 add esp, 0x08
    if (c.eax != 0) goto loc_00693D3F;  // 00693C07 jnz 0x00693D3F
    if (c.esi <= 0x9C313954u) {  // 00693C13 jnbe 0x00693CBE
        if (c.esi != 0x9C313954u) {  // 00693C19 jz 0x00693CA6
            if (c.esi <= 0x392E7FCCu) {  // 00693C25 jnbe 0x00693C70
                if (c.esi != 0x392E7FCCu) {  // 00693C27 jz 0x00693C5F
                    if (c.esi != 0x7B77895u) {  // 00693C2F jz 0x00693C4E
                        if (c.esi != 0x317FC6F2u) goto loc_00693D1B;  // 00693C37 jnz 0x00693D1B
                        c.edx = 0u;  // 00693C3D xor edx, edx
                        c.eax = c.esp + 0x8u;  // 00693C3F lea eax, [esp+0x08]
                        c.ecx = c.edi;  // 00693C43 mov ecx, edi
                        CallAt(c, 0x00693010, 0x00693C4A);  // 00693C45 call 0x00693010
                        c.edi = Pop(c);  // 00693C4A pop edi
                        c.esi = Pop(c);  // 00693C4B pop esi
                        c.ecx = Pop(c);  // 00693C4C pop ecx
                        return Ret(c);  // 00693C4D ret
                    }
                    c.edx = 0u;  // 00693C4E xor edx, edx
                    c.eax = c.esp + 0x8u;  // 00693C50 lea eax, [esp+0x08]
                    c.ecx = c.edi;  // 00693C54 mov ecx, edi
                    CallAt(c, 0x006939E0, 0x00693C5B);  // 00693C56 call 0x006939E0
                    c.edi = Pop(c);  // 00693C5B pop edi
                    c.esi = Pop(c);  // 00693C5C pop esi
                    c.ecx = Pop(c);  // 00693C5D pop ecx
                    return Ret(c);  // 00693C5E ret
                }
                c.edx = 0u;  // 00693C5F xor edx, edx
                c.eax = c.esp + 0x8u;  // 00693C61 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 00693C65 mov ecx, edi
                CallAt(c, 0x00693490, 0x00693C6C);  // 00693C67 call 0x00693490
                c.edi = Pop(c);  // 00693C6C pop edi
                c.esi = Pop(c);  // 00693C6D pop esi
                c.ecx = Pop(c);  // 00693C6E pop ecx
                return Ret(c);  // 00693C6F ret
            }
            if (c.esi != 0x3B8FE918u) {  // 00693C76 jz 0x00693C95
                if (c.esi != 0x963E5079u) goto loc_00693D1B;  // 00693C7E jnz 0x00693D1B
                c.edx = 0u;  // 00693C84 xor edx, edx
                c.eax = c.esp + 0x8u;  // 00693C86 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 00693C8A mov ecx, edi
                CallAt(c, 0x00693680, 0x00693C91);  // 00693C8C call 0x00693680
                c.edi = Pop(c);  // 00693C91 pop edi
                c.esi = Pop(c);  // 00693C92 pop esi
                c.ecx = Pop(c);  // 00693C93 pop ecx
                return Ret(c);  // 00693C94 ret
            }
            c.edx = 0u;  // 00693C95 xor edx, edx
            c.eax = c.esp + 0x8u;  // 00693C97 lea eax, [esp+0x08]
            c.ecx = c.edi;  // 00693C9B mov ecx, edi
            CallAt(c, 0x00693380, 0x00693CA2);  // 00693C9D call 0x00693380
            c.edi = Pop(c);  // 00693CA2 pop edi
            c.esi = Pop(c);  // 00693CA3 pop esi
            c.ecx = Pop(c);  // 00693CA4 pop ecx
            return Ret(c);  // 00693CA5 ret
        }
        c.ecx = R32(0x8CAB44u);  // 00693CA6 mov ecx, [0x008CAB44]
        c.eax = 0u;  // 00693CAC xor eax, eax
        SetLow8(c.eax, (c.edi != 0x3BD74874u) ? 1u : 0u);  // 00693CB4 setnz al
        c.edi = Pop(c);  // 00693CB7 pop edi
        c.esi = Pop(c);  // 00693CB8 pop esi
        c.eax = c.eax - 1u;  // 00693CB9 dec eax
        c.eax = c.eax & c.ecx;  // 00693CBA and eax, ecx
        c.ecx = Pop(c);  // 00693CBC pop ecx
        return Ret(c);  // 00693CBD ret
    }
    if (c.esi <= 0xDE6FFF27u) {  // 00693CC4 jnbe 0x00693D0B
        if (c.esi != 0xDE6FFF27u) {  // 00693CC6 jz 0x00693CFA
            if (c.esi != 0xABEF5304u) {  // 00693CCE jz 0x00693CE9
                if (c.esi != 0xAE5BD42Au) goto loc_00693D1B;  // 00693CD6 jnz 0x00693D1B
                c.edx = 0u;  // 00693CD8 xor edx, edx
                c.eax = c.esp + 0x8u;  // 00693CDA lea eax, [esp+0x08]
                c.ecx = c.edi;  // 00693CDE mov ecx, edi
                CallAt(c, 0x006936D0, 0x00693CE5);  // 00693CE0 call 0x006936D0
                c.edi = Pop(c);  // 00693CE5 pop edi
                c.esi = Pop(c);  // 00693CE6 pop esi
                c.ecx = Pop(c);  // 00693CE7 pop ecx
                return Ret(c);  // 00693CE8 ret
            }
            c.edx = 0u;  // 00693CE9 xor edx, edx
            c.eax = c.esp + 0x8u;  // 00693CEB lea eax, [esp+0x08]
            c.ecx = c.edi;  // 00693CEF mov ecx, edi
            CallAt(c, 0x006932E0, 0x00693CF6);  // 00693CF1 call 0x006932E0
            c.edi = Pop(c);  // 00693CF6 pop edi
            c.esi = Pop(c);  // 00693CF7 pop esi
            c.ecx = Pop(c);  // 00693CF8 pop ecx
            return Ret(c);  // 00693CF9 ret
        }
        c.edx = 0u;  // 00693CFA xor edx, edx
        c.eax = c.esp + 0x8u;  // 00693CFC lea eax, [esp+0x08]
        c.ecx = c.edi;  // 00693D00 mov ecx, edi
        CallAt(c, 0x00693270, 0x00693D07);  // 00693D02 call 0x00693270
        c.edi = Pop(c);  // 00693D07 pop edi
        c.esi = Pop(c);  // 00693D08 pop esi
        c.ecx = Pop(c);  // 00693D09 pop ecx
        return Ret(c);  // 00693D0A ret
    }
    if (c.esi == 0xF6E5B930u) goto loc_00693D32;  // 00693D11 jz 0x00693D32
    if (c.esi == 0xFB24E63Eu) goto loc_00693D21;  // 00693D19 jz 0x00693D21
loc_00693D1B:
    c.edi = Pop(c);  // 00693D1B pop edi
    c.eax = 0u;  // 00693D1C xor eax, eax
    c.esi = Pop(c);  // 00693D1E pop esi
    c.ecx = Pop(c);  // 00693D1F pop ecx
    return Ret(c);  // 00693D20 ret
loc_00693D21:
    c.edx = 0u;  // 00693D21 xor edx, edx
    c.eax = c.esp + 0x8u;  // 00693D23 lea eax, [esp+0x08]
    c.ecx = c.edi;  // 00693D27 mov ecx, edi
    CallAt(c, 0x00693610, 0x00693D2E);  // 00693D29 call 0x00693610
    c.edi = Pop(c);  // 00693D2E pop edi
    c.esi = Pop(c);  // 00693D2F pop esi
    c.ecx = Pop(c);  // 00693D30 pop ecx
    return Ret(c);  // 00693D31 ret
loc_00693D32:
    c.edx = 0u;  // 00693D32 xor edx, edx
    c.eax = c.esp + 0x8u;  // 00693D34 lea eax, [esp+0x08]
    c.ecx = c.edi;  // 00693D38 mov ecx, edi
    CallAt(c, 0x00693A10, 0x00693D3F);  // 00693D3A call 0x00693A10
loc_00693D3F:
    c.edi = Pop(c);  // 00693D3F pop edi
    c.esi = Pop(c);  // 00693D40 pop esi
    c.ecx = Pop(c);  // 00693D41 pop ecx
    return Ret(c);  // 00693D42 ret
}

// BroLvl_omaheach_IsLevelAnimTreeName (00693D50): calls the script interface's _strncpy ("flak88", "flakvierling", "flakvierling_base", "generic_human" ...)
void BroLvl_omaheach_IsLevelAnimTreeName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x50u;  // 00693D50 sub esp, 0x50
    c.eax = R32(c.esp + 0x54u);  // 00693D53 mov eax, [esp+0x54]
    ua = c.eax; ub = 0x14u;
    W32(c.esp, 0x7F49D4u);  // 00693D5A mov dword ptr [esp], 0x7F49D4
    W32(c.esp + 0x4u, 0x7F49C4u);  // 00693D61 mov dword ptr [esp+0x04], 0x7F49C4
    W32(c.esp + 0x8u, 0x7F49B0u);  // 00693D69 mov dword ptr [esp+0x08], 0x7F49B0
    W32(c.esp + 0xCu, 0x83A894u);  // 00693D71 mov dword ptr [esp+0x0C], 0x83A894
    W32(c.esp + 0x10u, 0x7F49A8u);  // 00693D79 mov dword ptr [esp+0x10], 0x7F49A8
    W32(c.esp + 0x14u, 0x815B74u);  // 00693D81 mov dword ptr [esp+0x14], 0x815B74
    W32(c.esp + 0x18u, 0x815B64u);  // 00693D89 mov dword ptr [esp+0x18], 0x815B64
    W32(c.esp + 0x1Cu, 0x815B50u);  // 00693D91 mov dword ptr [esp+0x1C], 0x815B50
    W32(c.esp + 0x20u, 0x815B3Cu);  // 00693D99 mov dword ptr [esp+0x20], 0x815B3C
    W32(c.esp + 0x24u, 0x815B2Cu);  // 00693DA1 mov dword ptr [esp+0x24], 0x815B2C
    W32(c.esp + 0x28u, 0x815B18u);  // 00693DA9 mov dword ptr [esp+0x28], 0x815B18
    W32(c.esp + 0x2Cu, 0x815B0Cu);  // 00693DB1 mov dword ptr [esp+0x2C], 0x815B0C
    W32(c.esp + 0x30u, 0x815AFCu);  // 00693DB9 mov dword ptr [esp+0x30], 0x815AFC
    W32(c.esp + 0x34u, 0x815AECu);  // 00693DC1 mov dword ptr [esp+0x34], 0x815AEC
    W32(c.esp + 0x38u, 0x815ADCu);  // 00693DC9 mov dword ptr [esp+0x38], 0x815ADC
    W32(c.esp + 0x3Cu, 0x7F499Cu);  // 00693DD1 mov dword ptr [esp+0x3C], 0x7F499C
    W32(c.esp + 0x40u, 0x7F4970u);  // 00693DD9 mov dword ptr [esp+0x40], 0x7F4970
    W32(c.esp + 0x44u, 0x7F4960u);  // 00693DE1 mov dword ptr [esp+0x44], 0x7F4960
    W32(c.esp + 0x48u, 0x7F4954u);  // 00693DE9 mov dword ptr [esp+0x48], 0x7F4954
    W32(c.esp + 0x4Cu, 0x7F4948u);  // 00693DF1 mov dword ptr [esp+0x4C], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 00693DF9 jnl 0x00693E1B
        c.ecx = R32(c.esp + 0x5Cu);  // 00693DFB mov ecx, [esp+0x5C]
        c.edx = R32(c.esp + c.eax * 4);  // 00693DFF mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x58u);  // 00693E02 mov eax, [esp+0x58]
        Push(c, c.ecx);  // 00693E06 push ecx
        Push(c, c.edx);  // 00693E07 push edx
        Push(c, c.eax);  // 00693E08 push eax
        CallAt(c, R32(0x922160u), 0x00693E0F);  // 00693E09 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 00693E0F add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00693E14 setnz al
        c.esp = c.esp + 0x50u;  // 00693E17 add esp, 0x50
        return Ret(c);  // 00693E1A ret
    }
    SetLow8(c.eax, 0u);  // 00693E1B xor al, al
    c.esp = c.esp + 0x50u;  // 00693E1D add esp, 0x50
    return Ret(c);  // 00693E20 ret
}

// BroLvl_omaheach_MusicPlayInland (006941A0): calls the script interface's GScr_MusicPlay; in an SEH frame, its script strings released
void BroLvl_omaheach_MusicPlayInland(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006941A0 push 0xFFFFFFFF
    Push(c, 0x35B80Au);  // 006941A2 push 0x35B80A
    c.eax = R32(c.fs_base);  // 006941A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006941AD push eax
    W32(c.fs_base, c.esp);  // 006941AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006941B5 push ecx
    c.eax = R32(0x921F94u);  // 006941B6 mov eax, [0x00921F94]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x890u)));  // 006941BB mov al, byte ptr [eax+0x890]
    if ((c.eax & 0xFF) != 0) {  // 006941C3 jz 0x00694205
        Push(c, 0x815C4Cu);  // 006941C5 push 0x815C4C
        c.ecx = c.esp + 0x4u;  // 006941CA lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x006941D3);  // 006941CE call 0x0011EB50
        c.ecx = c.esp;  // 006941D3 lea ecx, [esp]
        Push(c, c.ecx);  // 006941D6 push ecx
        W32(c.esp + 0x10u, 0x0u);  // 006941D7 mov dword ptr [esp+0x10], 0x00
        CallAt(c, R32(0x922308u), 0x006941E5);  // 006941DF call [0x00922308]
        c.esp = c.esp + 0x4u;  // 006941E5 add esp, 0x04
        c.ecx = c.esp;  // 006941E8 lea ecx, [esp]
        W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006941EB mov dword ptr [esp+0x0C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006941F8);  // 006941F3 call 0x0011D640
        c.edx = R32(0x921F94u);  // 006941F8 mov edx, [0x00921F94]
        W8(c.edx + 0x890u, uint8_t(0x0u));  // 006941FE mov byte ptr [edx+0x890], 0x00
    }
    c.ecx = R32(c.esp + 0x4u);  // 00694205 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00694209 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00694210 add esp, 0x10
    return Ret(c);  // 00694213 ret
}

// BroLvl_omaheach_MusicPlayInt1 (00694220): calls the script interface's GScr_MusicPlay; sets the level object's byte +0x890; in an SEH frame, its script strings released
void BroLvl_omaheach_MusicPlayInt1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00694220 push 0xFFFFFFFF
    Push(c, 0x35B81Cu);  // 00694222 push 0x35B81C
    c.eax = R32(c.fs_base);  // 00694227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069422D push eax
    W32(c.fs_base, c.esp);  // 0069422E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00694235 push ecx
    c.eax = R32(0x921F94u);  // 00694236 mov eax, [0x00921F94]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x890u)));  // 0069423B mov cl, byte ptr [eax+0x890]
    if ((c.ecx & 0xFF) == 0) {  // 00694243 jnz 0x00694285
        Push(c, 0x815C5Cu);  // 00694245 push 0x815C5C
        c.ecx = c.esp + 0x4u;  // 0069424A lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x00694253);  // 0069424E call 0x0011EB50
        c.ecx = c.esp;  // 00694253 lea ecx, [esp]
        Push(c, c.ecx);  // 00694256 push ecx
        W32(c.esp + 0x10u, 0x0u);  // 00694257 mov dword ptr [esp+0x10], 0x00
        CallAt(c, R32(0x922308u), 0x00694265);  // 0069425F call [0x00922308]
        c.esp = c.esp + 0x4u;  // 00694265 add esp, 0x04
        c.ecx = c.esp;  // 00694268 lea ecx, [esp]
        W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0069426B mov dword ptr [esp+0x0C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00694278);  // 00694273 call 0x0011D640
        c.edx = R32(0x921F94u);  // 00694278 mov edx, [0x00921F94]
        W8(c.edx + 0x890u, uint8_t(0x1u));  // 0069427E mov byte ptr [edx+0x890], 0x01
    }
    c.ecx = R32(c.esp + 0x4u);  // 00694285 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00694289 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00694290 add esp, 0x10
    return Ret(c);  // 00694293 ret
}

// BroLvl_omaheach_ClearEntFlag400 (00694320): calls the script interface's GScr_GetEntArray, the script interface's Ent_ClearFlag400; in an SEH frame, its script strings released
void BroLvl_omaheach_ClearEntFlag400(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00694320 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00694326 push 0xFFFFFFFF
    Push(c, 0x35B840u);  // 00694328 push 0x35B840
    Push(c, c.eax);  // 0069432D push eax
    W32(c.fs_base, c.esp);  // 0069432E mov fs:[0x00000000], esp
    Push(c, 0x0u);  // 00694335 push 0x00
    Push(c, 0x0u);  // 00694337 push 0x00
    Push(c, 0x0u);  // 00694339 push 0x00
    c.eax = c.esp + 0x20u;  // 0069433B lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0069433F push 0xD786B4C
    Push(c, c.eax);  // 00694344 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 00694345 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00694353);  // 0069434D call [0x009221C4]
    Push(c, c.eax);  // 00694353 push eax
    CallAt(c, R32(0x922564u), 0x0069435A);  // 00694354 call [0x00922564]
    c.esp = c.esp + 0x18u;  // 0069435A add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0069435D lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00694361 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069436E);  // 00694369 call 0x0011D640
    c.ecx = R32(c.esp);  // 0069436E mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00694371 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00694378 add esp, 0x0C
    return Ret(c);  // 0069437B ret
}

// BroLvl_omaheach_SetLevelWord844 (00694BC0): the level object's (0x921F94) word +0x844 set to 1
void BroLvl_omaheach_SetLevelWord844(X86Context& c) {
    c.eax = R32(0x921F94u);  // 00694BC0 mov eax, [0x00921F94]
    W32(c.eax + 0x844u, 0x1u);  // 00694BC5 mov dword ptr [eax+0x844], 0x01
    return Ret(c);  // 00694BCF ret
}

// BroLvl_omaheach_SetGoalNodeByTargetname (00695B40): calls the script interface's GScr_GetNode ("targetname", "school_front"), the script interface's GScr_SetGoalNode; sets the level object's byte +0x24; in an SEH frame, its script strings released
void BroLvl_omaheach_SetGoalNodeByTargetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00695B40 push 0xFFFFFFFF
    Push(c, 0x35B9C2u);  // 00695B42 push 0x35B9C2
    c.eax = R32(c.fs_base);  // 00695B47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00695B4D push eax
    W32(c.fs_base, c.esp);  // 00695B4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00695B55 sub esp, 0x0C
    Push(c, 0x82DDA8u);  // 00695B58 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 00695B5D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00695B66);  // 00695B61 call 0x0011EB50
    Push(c, 0x815E40u);  // 00695B66 push 0x815E40
    c.ecx = c.esp + 0x4u;  // 00695B6B lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0x0u);  // 00695B6F mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x00695B7C);  // 00695B77 call 0x0011EB50
    Push(c, 0x0u);  // 00695B7C push 0x00
    Push(c, 0x0u);  // 00695B7E push 0x00
    c.eax = c.esp + 0xCu;  // 00695B80 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00695B84 push eax
    c.ecx = c.esp + 0xCu;  // 00695B85 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00695B89 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00695B8A mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221CCu), 0x00695B95);  // 00695B8F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00695B95 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, c.eax);  // 00695B9B mov [esp+0x08], eax
    if (ua == ub) {  // 00695B9F jnz 0x00695BA9
        W32(c.esp + 0x8u, 0x0u);  // 00695BA1 mov dword ptr [esp+0x08], 0x00
    }
    c.ecx = c.esp;  // 00695BA9 lea ecx, [esp]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00695BAC mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00695BB6);  // 00695BB1 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 00695BB6 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00695BBA mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00695BC7);  // 00695BC2 call 0x0011D640
    c.eax = R32(0x921F94u);  // 00695BC7 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x7F8u);  // 00695BCC mov ecx, [eax+0x7F8]
    c.edx = c.esp + 0x8u;  // 00695BD2 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00695BD6 push edx
    Push(c, c.ecx);  // 00695BD7 push ecx
    CallAt(c, R32(0x922618u), 0x00695BDE);  // 00695BD8 call [0x00922618]
    c.ecx = R32(c.esp + 0x14u);  // 00695BDE mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00695BE2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00695BE9 add esp, 0x20
    return Ret(c);  // 00695BEC ret
}

// BroLvl_omaheach_GetEndFlak (00695C80): calls the script interface's GScr_GetEntArray ("end_flak"); in an SEH frame, its script strings released
void BroLvl_omaheach_GetEndFlak(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00695C80 push 0xFFFFFFFF
    Push(c, 0x35B9E6u);  // 00695C82 push 0x35B9E6
    c.eax = R32(c.fs_base);  // 00695C87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00695C8D push eax
    W32(c.fs_base, c.esp);  // 00695C8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00695C95 push ecx
    Push(c, 0x815E60u);  // 00695C96 push 0x815E60
    c.ecx = c.esp + 0x4u;  // 00695C9B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00695CA4);  // 00695C9F call 0x0011EB50
    Push(c, 0x0u);  // 00695CA4 push 0x00
    Push(c, 0x0u);  // 00695CA6 push 0x00
    Push(c, 0x0u);  // 00695CA8 push 0x00
    c.eax = c.esp + 0xCu;  // 00695CAA lea eax, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 00695CAE push 0xD786B4C
    Push(c, c.eax);  // 00695CB3 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00695CB4 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221C4u), 0x00695CC2);  // 00695CBC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00695CC2 add esp, 0x14
    c.ecx = c.esp;  // 00695CC5 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00695CC8 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00695CD5);  // 00695CD0 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00695CD5 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00695CD9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00695CE0 add esp, 0x10
    return Ret(c);  // 00695CE3 ret
}

// BroLvl_omaheach_SpawnOriginSound (006964D0): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_PlaySound; sets the level object's bytes +0x30, +0xAA0; in an SEH frame, its script strings released
void BroLvl_omaheach_SpawnOriginSound(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006964D0 push 0xFFFFFFFF
    Push(c, 0x35BABCu);  // 006964D2 push 0x35BABC
    c.eax = R32(c.fs_base);  // 006964D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006964DD push eax
    W32(c.fs_base, c.esp);  // 006964DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006964E5 sub esp, 0x1C
    Push(c, c.esi);  // 006964E8 push esi
    Push(c, 0x83AB88u);  // 006964E9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 006964EE lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0x0u);  // 006964F2 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x006964FF);  // 006964FA call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006964FF mov eax, [0x00921FA8]
    Push(c, c.eax);  // 00696504 push eax
    c.ecx = c.esp + 0x18u;  // 00696505 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00696509 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0069650A mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x922B20u), 0x00696515);  // 0069650F call [0x00922B20]
    c.edx = R32(c.eax);  // 00696515 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00696517 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 0069651B mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0069651E mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 00696522 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00696525 push 0x00
    c.eax = c.esp + 0x14u;  // 00696527 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0069652B push eax
    c.ecx = c.esp + 0x14u;  // 0069652C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00696530 push ecx
    W32(c.esp + 0x24u, c.edx);  // 00696531 mov [esp+0x24], edx
    CallAt(c, R32(0x9222F0u), 0x0069653B);  // 00696535 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0069653B add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0069653E lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00696542 mov esi, eax
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00696544 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0069654E);  // 00696549 call 0x0011D640
    c.edx = R32(0x921FA8u);  // 0069654E mov edx, [0x00921FA8]
    Push(c, c.edx);  // 00696554 push edx
    Push(c, c.esi);  // 00696555 push esi
    CallAt(c, R32(0x9224FCu), 0x0069655C);  // 00696556 call [0x009224FC]
    c.eax = R32(0x922E88u);  // 0069655C mov eax, [0x00922E88]
    Push(c, 0x0u);  // 00696561 push 0x00
    Push(c, 0x1u);  // 00696563 push 0x01
    Push(c, c.eax);  // 00696565 push eax
    c.ecx = c.esp + 0x48u;  // 00696566 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0069656A push ecx
    Push(c, c.esi);  // 0069656B push esi
    CallAt(c, R32(0x9221DCu), 0x00696572);  // 0069656C call [0x009221DC]
    c.edx = R32(0x921F94u);  // 00696572 mov edx, [0x00921F94]
    W32(c.edx + 0x9ECu, c.eax);  // 00696578 mov [edx+0x9EC], eax
    c.eax = R32(0x921F94u);  // 0069657E mov eax, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 00696583 add esp, 0x1C
    c.ecx = c.esp + 0x34u;  // 00696586 lea ecx, [esp+0x34]
    W8(c.eax + 0xAA0u, uint8_t(0x1u));  // 0069658A mov byte ptr [eax+0xAA0], 0x01
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00696591 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069659E);  // 00696599 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0069659E mov ecx, [esp+0x20]
    c.esi = Pop(c);  // 006965A2 pop esi
    W32(c.fs_base, c.ecx);  // 006965A3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006965AA add esp, 0x28
    return Ret(c);  // 006965AD ret
}

// BroLvl_omaheach_FreeLevelSound (006965B0): calls the script interface's GScr_FreeSound
void BroLvl_omaheach_FreeLevelSound(X86Context& c) {
    c.eax = R32(0x921F94u);  // 006965B0 mov eax, [0x00921F94]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xAA0u)));  // 006965B5 mov cl, byte ptr [eax+0xAA0]
    if ((c.ecx & 0xFF) != 0) {  // 006965BD jz 0x006965ED
        c.eax = R32(c.eax + 0x9ECu);  // 006965BF mov eax, [eax+0x9EC]
        Push(c, c.eax);  // 006965C5 push eax
        CallAt(c, R32(0x9221F4u), 0x006965CC);  // 006965C6 call [0x009221F4]
        c.ecx = R32(0x921F94u);  // 006965CC mov ecx, [0x00921F94]
        W8(c.ecx + 0xAA0u, uint8_t(0x0u));  // 006965D2 mov byte ptr [ecx+0xAA0], 0x00
        c.edx = R32(0x921F94u);  // 006965D9 mov edx, [0x00921F94]
        c.eax = R32(0x922EC0u);  // 006965DF mov eax, [0x00922EC0]
        c.esp = c.esp + 0x4u;  // 006965E4 add esp, 0x04
        W32(c.edx + 0x9ECu, c.eax);  // 006965E7 mov [edx+0x9EC], eax
    }
    return Ret(c);  // 006965ED ret
}

// BroLvl_omaheach_SetOceanWavesA (006971B0): calls the script interface's cdOcean_SetBaseHeight, the script interface's cdOcean_SetWaveSetVec04, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed
void BroLvl_omaheach_SetOceanWavesA(X86Context& c) {
    Push(c, 0xC32A0000u);  // 006971B0 push 0xC32A0000
    Push(c, 0x0u);  // 006971B5 push 0x00
    CallAt(c, R32(0x922E30u), 0x006971BD);  // 006971B7 call [0x00922E30]
    Push(c, 0x3F666666u);  // 006971BD push 0x3F666666
    Push(c, 0x3F000000u);  // 006971C2 push 0x3F000000
    Push(c, 0x0u);  // 006971C7 push 0x00
    CallAt(c, R32(0x922E34u), 0x006971CF);  // 006971C9 call [0x00922E34]
    Push(c, 0x0u);  // 006971CF push 0x00
    Push(c, 0xBCCCCCCDu);  // 006971D1 push 0xBCCCCCCD
    Push(c, 0x0u);  // 006971D6 push 0x00
    Push(c, 0x0u);  // 006971D8 push 0x00
    CallAt(c, R32(0x922E3Cu), 0x006971E0);  // 006971DA call [0x00922E3C]
    Push(c, 0x44E10000u);  // 006971E0 push 0x44E10000
    Push(c, 0x44E10000u);  // 006971E5 push 0x44E10000
    Push(c, 0x0u);  // 006971EA push 0x00
    Push(c, 0x0u);  // 006971EC push 0x00
    CallAt(c, R32(0x922E38u), 0x006971F4);  // 006971EE call [0x00922E38]
    Push(c, 0x0u);  // 006971F4 push 0x00
    Push(c, 0xBDB851ECu);  // 006971F6 push 0xBDB851EC
    Push(c, 0x1u);  // 006971FB push 0x01
    Push(c, 0x0u);  // 006971FD push 0x00
    CallAt(c, R32(0x922E3Cu), 0x00697205);  // 006971FF call [0x00922E3C]
    c.esp = c.esp + 0x44u;  // 00697205 add esp, 0x44
    Push(c, 0x43FA0000u);  // 00697208 push 0x43FA0000
    Push(c, 0x43FA0000u);  // 0069720D push 0x43FA0000
    Push(c, 0x1u);  // 00697212 push 0x01
    Push(c, 0x0u);  // 00697214 push 0x00
    CallAt(c, R32(0x922E38u), 0x0069721C);  // 00697216 call [0x00922E38]
    Push(c, 0x0u);  // 0069721C push 0x00
    Push(c, 0x3E000000u);  // 0069721E push 0x3E000000
    Push(c, 0x2u);  // 00697223 push 0x02
    Push(c, 0x0u);  // 00697225 push 0x00
    CallAt(c, R32(0x922E3Cu), 0x0069722D);  // 00697227 call [0x00922E3C]
    Push(c, 0x447A0000u);  // 0069722D push 0x447A0000
    Push(c, 0x447A0000u);  // 00697232 push 0x447A0000
    Push(c, 0x2u);  // 00697237 push 0x02
    Push(c, 0x0u);  // 00697239 push 0x00
    CallAt(c, R32(0x922E38u), 0x00697241);  // 0069723B call [0x00922E38]
    Push(c, 0x46F0A000u);  // 00697241 push 0x46F0A000
    Push(c, 0xC5ED8000u);  // 00697246 push 0xC5ED8000
    Push(c, 0x0u);  // 0069724B push 0x00
    Push(c, 0x0u);  // 0069724D push 0x00
    CallAt(c, R32(0x922E40u), 0x00697255);  // 0069724F call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 00697255 add esp, 0x40
    Push(c, 0x42B80000u);  // 00697258 push 0x42B80000
    Push(c, 0x0u);  // 0069725D push 0x00
    Push(c, 0x0u);  // 0069725F push 0x00
    CallAt(c, R32(0x922E44u), 0x00697267);  // 00697261 call [0x00922E44]
    Push(c, 0x45A5A000u);  // 00697267 push 0x45A5A000
    Push(c, 0x0u);  // 0069726C push 0x00
    Push(c, 0x0u);  // 0069726E push 0x00
    CallAt(c, R32(0x922E48u), 0x00697276);  // 00697270 call [0x00922E48]
    Push(c, 0x458C8000u);  // 00697276 push 0x458C8000
    Push(c, 0x0u);  // 0069727B push 0x00
    Push(c, 0x0u);  // 0069727D push 0x00
    CallAt(c, R32(0x922E4Cu), 0x00697285);  // 0069727F call [0x00922E4C]
    Push(c, 0x4351D1ECu);  // 00697285 push 0x4351D1EC
    Push(c, 0x0u);  // 0069728A push 0x00
    Push(c, 0x0u);  // 0069728C push 0x00
    CallAt(c, R32(0x922E50u), 0x00697294);  // 0069728E call [0x00922E50]
    Push(c, 0x3F666666u);  // 00697294 push 0x3F666666
    Push(c, 0x0u);  // 00697299 push 0x00
    Push(c, 0x0u);  // 0069729B push 0x00
    CallAt(c, R32(0x922E54u), 0x006972A3);  // 0069729D call [0x00922E54]
    Push(c, 0x3E9EB852u);  // 006972A3 push 0x3E9EB852
    Push(c, 0x0u);  // 006972A8 push 0x00
    Push(c, 0x0u);  // 006972AA push 0x00
    CallAt(c, R32(0x922E58u), 0x006972B2);  // 006972AC call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 006972B2 add esp, 0x48
    Push(c, 0x45ED8000u);  // 006972B5 push 0x45ED8000
    Push(c, 0xC61C4000u);  // 006972BA push 0xC61C4000
    Push(c, 0x1u);  // 006972BF push 0x01
    Push(c, 0x0u);  // 006972C1 push 0x00
    CallAt(c, R32(0x922E40u), 0x006972C9);  // 006972C3 call [0x00922E40]
    Push(c, 0x43020000u);  // 006972C9 push 0x43020000
    Push(c, 0x1u);  // 006972CE push 0x01
    Push(c, 0x0u);  // 006972D0 push 0x00
    CallAt(c, R32(0x922E44u), 0x006972D8);  // 006972D2 call [0x00922E44]
    Push(c, 0x45FA0000u);  // 006972D8 push 0x45FA0000
    Push(c, 0x1u);  // 006972DD push 0x01
    Push(c, 0x0u);  // 006972DF push 0x00
    CallAt(c, R32(0x922E48u), 0x006972E7);  // 006972E1 call [0x00922E48]
    Push(c, 0x43480000u);  // 006972E7 push 0x43480000
    Push(c, 0x1u);  // 006972EC push 0x01
    Push(c, 0x0u);  // 006972EE push 0x00
    CallAt(c, R32(0x922E4Cu), 0x006972F6);  // 006972F0 call [0x00922E4C]
    Push(c, 0x42200000u);  // 006972F6 push 0x42200000
    Push(c, 0x1u);  // 006972FB push 0x01
    Push(c, 0x0u);  // 006972FD push 0x00
    CallAt(c, R32(0x922E50u), 0x00697305);  // 006972FF call [0x00922E50]
    c.esp = c.esp + 0x40u;  // 00697305 add esp, 0x40
    Push(c, 0x0u);  // 00697308 push 0x00
    Push(c, 0x1u);  // 0069730A push 0x01
    Push(c, 0x0u);  // 0069730C push 0x00
    CallAt(c, R32(0x922E54u), 0x00697314);  // 0069730E call [0x00922E54]
    Push(c, 0x3E19999Au);  // 00697314 push 0x3E19999A
    Push(c, 0x1u);  // 00697319 push 0x01
    Push(c, 0x0u);  // 0069731B push 0x00
    CallAt(c, R32(0x922E58u), 0x00697323);  // 0069731D call [0x00922E58]
    Push(c, 0x447A0000u);  // 00697323 push 0x447A0000
    Push(c, 0xC5480000u);  // 00697328 push 0xC5480000
    Push(c, 0x2u);  // 0069732D push 0x02
    Push(c, 0x0u);  // 0069732F push 0x00
    CallAt(c, R32(0x922E40u), 0x00697337);  // 00697331 call [0x00922E40]
    Push(c, 0x42B40000u);  // 00697337 push 0x42B40000
    Push(c, 0x2u);  // 0069733C push 0x02
    Push(c, 0x0u);  // 0069733E push 0x00
    CallAt(c, R32(0x922E44u), 0x00697346);  // 00697340 call [0x00922E44]
    Push(c, 0x44160000u);  // 00697346 push 0x44160000
    Push(c, 0x2u);  // 0069734B push 0x02
    Push(c, 0x0u);  // 0069734D push 0x00
    CallAt(c, R32(0x922E48u), 0x00697355);  // 0069734F call [0x00922E48]
    c.esp = c.esp + 0x40u;  // 00697355 add esp, 0x40
    Push(c, 0x44688000u);  // 00697358 push 0x44688000
    Push(c, 0x2u);  // 0069735D push 0x02
    Push(c, 0x0u);  // 0069735F push 0x00
    CallAt(c, R32(0x922E4Cu), 0x00697367);  // 00697361 call [0x00922E4C]
    Push(c, 0x41A00000u);  // 00697367 push 0x41A00000
    Push(c, 0x2u);  // 0069736C push 0x02
    Push(c, 0x0u);  // 0069736E push 0x00
    CallAt(c, R32(0x922E50u), 0x00697376);  // 00697370 call [0x00922E50]
    Push(c, 0x0u);  // 00697376 push 0x00
    Push(c, 0x2u);  // 00697378 push 0x02
    Push(c, 0x0u);  // 0069737A push 0x00
    CallAt(c, R32(0x922E54u), 0x00697382);  // 0069737C call [0x00922E54]
    Push(c, 0x3DCCCCCDu);  // 00697382 push 0x3DCCCCCD
    Push(c, 0x2u);  // 00697387 push 0x02
    Push(c, 0x0u);  // 00697389 push 0x00
    CallAt(c, R32(0x922E58u), 0x00697391);  // 0069738B call [0x00922E58]
    Push(c, 0x45F0A000u);  // 00697391 push 0x45F0A000
    Push(c, 0xC5DAC000u);  // 00697396 push 0xC5DAC000
    Push(c, 0x3u);  // 0069739B push 0x03
    Push(c, 0x0u);  // 0069739D push 0x00
    CallAt(c, R32(0x922E40u), 0x006973A5);  // 0069739F call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 006973A5 add esp, 0x40
    Push(c, 0x43340000u);  // 006973A8 push 0x43340000
    Push(c, 0x3u);  // 006973AD push 0x03
    Push(c, 0x0u);  // 006973AF push 0x00
    CallAt(c, R32(0x922E44u), 0x006973B7);  // 006973B1 call [0x00922E44]
    Push(c, 0x469C4000u);  // 006973B7 push 0x469C4000
    Push(c, 0x3u);  // 006973BC push 0x03
    Push(c, 0x0u);  // 006973BE push 0x00
    CallAt(c, R32(0x922E48u), 0x006973C6);  // 006973C0 call [0x00922E48]
    Push(c, 0x42F00000u);  // 006973C6 push 0x42F00000
    Push(c, 0x3u);  // 006973CB push 0x03
    Push(c, 0x0u);  // 006973CD push 0x00
    CallAt(c, R32(0x922E4Cu), 0x006973D5);  // 006973CF call [0x00922E4C]
    Push(c, 0x41300000u);  // 006973D5 push 0x41300000
    Push(c, 0x3u);  // 006973DA push 0x03
    Push(c, 0x0u);  // 006973DC push 0x00
    CallAt(c, R32(0x922E50u), 0x006973E4);  // 006973DE call [0x00922E50]
    Push(c, 0x3E800000u);  // 006973E4 push 0x3E800000
    Push(c, 0x3u);  // 006973E9 push 0x03
    Push(c, 0x0u);  // 006973EB push 0x00
    CallAt(c, R32(0x922E54u), 0x006973F3);  // 006973ED call [0x00922E54]
    Push(c, 0x3E4CCCCDu);  // 006973F3 push 0x3E4CCCCD
    Push(c, 0x3u);  // 006973F8 push 0x03
    Push(c, 0x0u);  // 006973FA push 0x00
    CallAt(c, R32(0x922E58u), 0x00697402);  // 006973FC call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 00697402 add esp, 0x48
    return Ret(c);  // 00697405 ret
}

// BroLvl_omaheach_Call2FE3B0ByName (00697700): calls the script interface's Scr_Call2FE3B0ByName (3 times)
void BroLvl_omaheach_Call2FE3B0ByName(X86Context& c) {
    c.ecx = R32(0x921F94u);  // 00697700 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0xA80u);  // 00697706 mov eax, [ecx+0xA80]
    if (c.eax == 0x1u) {  // 0069770F jnz 0x0069772D
        c.eax = R32(0x922EC0u);  // 00697711 mov eax, [0x00922EC0]
        c.ecx = R32(c.ecx + 0x850u);  // 00697716 mov ecx, [ecx+0x850]
        Push(c, c.eax);  // 0069771C push eax
        Push(c, 0xE66F966u);  // 0069771D push 0xE66F966
        Push(c, c.ecx);  // 00697722 push ecx
        CallAt(c, R32(0x9222C4u), 0x00697729);  // 00697723 call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 00697729 add esp, 0x0C
        return Ret(c);  // 0069772C ret
    }
    if (c.eax == 0x2u) {  // 00697730 jnz 0x0069774F
        c.edx = R32(0x922EC0u);  // 00697732 mov edx, [0x00922EC0]
        c.eax = R32(c.ecx + 0x850u);  // 00697738 mov eax, [ecx+0x850]
        Push(c, c.edx);  // 0069773E push edx
        Push(c, 0xE66F967u);  // 0069773F push 0xE66F967
        Push(c, c.eax);  // 00697744 push eax
        CallAt(c, R32(0x9222C4u), 0x0069774B);  // 00697745 call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 0069774B add esp, 0x0C
        return Ret(c);  // 0069774E ret
    }
    if (c.eax == 0x3u) {  // 00697752 jnz 0x00697770
        c.edx = R32(0x922EC0u);  // 00697754 mov edx, [0x00922EC0]
        c.eax = R32(c.ecx + 0x850u);  // 0069775A mov eax, [ecx+0x850]
        Push(c, c.edx);  // 00697760 push edx
        Push(c, 0xE66F964u);  // 00697761 push 0xE66F964
        Push(c, c.eax);  // 00697766 push eax
        CallAt(c, R32(0x9222C4u), 0x0069776D);  // 00697767 call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 0069776D add esp, 0x0C
    }
    return Ret(c);  // 00697770 ret
}

// BroLvl_omaha_beach_BunkerExplosions_2 (00697900): calls the script interface's GScr_GetEntArray ("bunker1_anim5"), the script interface's GScr_GetEntArray ("bunker1_anim6"), the script interface's GScr_GetEntArray ("bunker1_right_delete"), the script interface's GScr_GetEntArray ("depot_exp", "origin_bunker_2_exp"), the script interface's GScr_PlaySound, the script interface's GScr_GetEntArray ("fire_fuel_a150_xxlg_a", "origin_bunker_2_exp"), the script interface's GScr_PlaySound, the script interface's GScr_GetEntArray ("Building_explo", "origin_bunker_1_exp"), the script interface's GScr_PlaySound, the script interface's GScr_SetEntFlag400, the script interface's GScr_MoverNotSolid, the script interface's GScr_UseAnimTree ("omaha_depot_bunkers"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_UseAnimTree ("omaha_depot_bunkers"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_GetEntArray ("bunker1_rubbleright"), the script interface's Ent_ClearFlag400, the script interface's GScr_GetEntArray ("bunker1_rubbleright"), the script interface's ScriptEnt_SetSolid; in an SEH frame, its script strings released
void BroLvl_omaha_beach_BunkerExplosions_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00697900 push 0xFFFFFFFF
    Push(c, 0x35BC5Au);  // 00697902 push 0x35BC5A
    c.eax = R32(c.fs_base);  // 00697907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069790D push eax
    W32(c.fs_base, c.esp);  // 0069790E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00697915 sub esp, 0x3C
    Push(c, c.ebx);  // 00697918 push ebx
    Push(c, c.ebp);  // 00697919 push ebp
    Push(c, c.esi);  // 0069791A push esi
    Push(c, c.edi);  // 0069791B push edi
    Push(c, 0x81607Cu);  // 0069791C push 0x81607C
    c.ecx = c.esp + 0x14u;  // 00697921 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069792A);  // 00697925 call 0x0011EB50
    Push(c, 0x0u);  // 0069792A push 0x00
    Push(c, 0x0u);  // 0069792C push 0x00
    Push(c, 0x0u);  // 0069792E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00697930 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00697934 push 0xD786B4C
    Push(c, c.eax);  // 00697939 push eax
    W32(c.esp + 0x68u, 0x0u);  // 0069793A mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x9221C4u), 0x00697948);  // 00697942 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00697948 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069794B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069794E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00697952 mov esi, eax
    W32(c.esp + 0x54u, c.ebp);  // 00697954 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0069795D);  // 00697958 call 0x0011D640
    Push(c, 0x81606Cu);  // 0069795D push 0x81606C
    c.ecx = c.esp + 0x14u;  // 00697962 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069796B);  // 00697966 call 0x0011EB50
    Push(c, 0x0u);  // 0069796B push 0x00
    Push(c, 0x0u);  // 0069796D push 0x00
    Push(c, 0x0u);  // 0069796F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00697971 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00697975 push 0xD786B4C
    Push(c, c.ecx);  // 0069797A push ecx
    W32(c.esp + 0x68u, 0x1u);  // 0069797B mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221C4u), 0x00697989);  // 00697983 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00697989 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069798C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00697990 mov edi, eax
    W32(c.esp + 0x54u, c.ebp);  // 00697992 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0069799B);  // 00697996 call 0x0011D640
    Push(c, 0x816054u);  // 0069799B push 0x816054
    c.ecx = c.esp + 0x14u;  // 006979A0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006979A9);  // 006979A4 call 0x0011EB50
    Push(c, 0x0u);  // 006979A9 push 0x00
    Push(c, 0x0u);  // 006979AB push 0x00
    Push(c, 0x0u);  // 006979AD push 0x00
    c.edx = c.esp + 0x1Cu;  // 006979AF lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006979B3 push 0xD786B4C
    Push(c, c.edx);  // 006979B8 push edx
    W32(c.esp + 0x68u, 0x2u);  // 006979B9 mov dword ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221C4u), 0x006979C7);  // 006979C1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006979C7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006979CA lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006979CE mov ebx, eax
    W32(c.esp + 0x54u, c.ebp);  // 006979D0 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x006979D9);  // 006979D4 call 0x0011D640
    Push(c, 0x816048u);  // 006979D9 push 0x816048
    c.ecx = c.esp + 0x18u;  // 006979DE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006979E7);  // 006979E2 call 0x0011EB50
    Push(c, 0x816034u);  // 006979E7 push 0x816034
    c.ecx = c.esp + 0x14u;  // 006979EC lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0x3u);  // 006979F0 mov dword ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x006979FD);  // 006979F8 call 0x0011EB50
    Push(c, 0x0u);  // 006979FD push 0x00
    Push(c, 0x0u);  // 006979FF push 0x00
    Push(c, 0x0u);  // 00697A01 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00697A03 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00697A07 push 0xD786B4C
    Push(c, c.eax);  // 00697A0C push eax
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 00697A0D mov byte ptr [esp+0x68], 0x04
    CallAt(c, R32(0x9221C4u), 0x00697A18);  // 00697A12 call [0x009221C4]
    Push(c, 0x0u);  // 00697A18 push 0x00
    Push(c, 0x0u);  // 00697A1A push 0x00
    Push(c, 0x0u);  // 00697A1C push 0x00
    c.ecx = c.esp + 0x34u;  // 00697A1E lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00697A22 push ecx
    Push(c, c.eax);  // 00697A23 push eax
    CallAt(c, R32(0x9221DCu), 0x00697A2A);  // 00697A24 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 00697A2A add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00697A2D lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 00697A31 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x00697A3B);  // 00697A36 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00697A3B lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 00697A3F mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00697A48);  // 00697A43 call 0x0011D640
    Push(c, 0x81601Cu);  // 00697A48 push 0x81601C
    c.ecx = c.esp + 0x14u;  // 00697A4D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00697A56);  // 00697A51 call 0x0011EB50
    Push(c, 0x816034u);  // 00697A56 push 0x816034
    c.ecx = c.esp + 0x18u;  // 00697A5B lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x5u);  // 00697A5F mov dword ptr [esp+0x58], 0x05
    CallAt(c, 0x0011EB50, 0x00697A6C);  // 00697A67 call 0x0011EB50
    Push(c, 0x0u);  // 00697A6C push 0x00
    Push(c, 0x0u);  // 00697A6E push 0x00
    Push(c, 0x0u);  // 00697A70 push 0x00
    c.edx = c.esp + 0x20u;  // 00697A72 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00697A76 push 0xD786B4C
    Push(c, c.edx);  // 00697A7B push edx
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 00697A7C mov byte ptr [esp+0x68], 0x06
    CallAt(c, R32(0x9221C4u), 0x00697A87);  // 00697A81 call [0x009221C4]
    Push(c, 0x0u);  // 00697A87 push 0x00
    Push(c, 0x0u);  // 00697A89 push 0x00
    Push(c, 0x0u);  // 00697A8B push 0x00
    c.ecx = c.esp + 0x30u;  // 00697A8D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00697A91 push ecx
    Push(c, c.eax);  // 00697A92 push eax
    CallAt(c, R32(0x9221DCu), 0x00697A99);  // 00697A93 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 00697A99 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 00697A9C lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 00697AA0 mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D640, 0x00697AAA);  // 00697AA5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00697AAA lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebp);  // 00697AAE mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00697AB7);  // 00697AB2 call 0x0011D640
    Push(c, 0x802C68u);  // 00697AB7 push 0x802C68
    c.ecx = c.esp + 0x14u;  // 00697ABC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00697AC5);  // 00697AC0 call 0x0011EB50
    Push(c, 0x816008u);  // 00697AC5 push 0x816008
    c.ecx = c.esp + 0x18u;  // 00697ACA lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x7u);  // 00697ACE mov dword ptr [esp+0x58], 0x07
    CallAt(c, 0x0011EB50, 0x00697ADB);  // 00697AD6 call 0x0011EB50
    Push(c, 0x0u);  // 00697ADB push 0x00
    Push(c, 0x0u);  // 00697ADD push 0x00
    Push(c, 0x0u);  // 00697ADF push 0x00
    c.edx = c.esp + 0x20u;  // 00697AE1 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00697AE5 push 0xD786B4C
    Push(c, c.edx);  // 00697AEA push edx
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 00697AEB mov byte ptr [esp+0x68], 0x08
    CallAt(c, R32(0x9221C4u), 0x00697AF6);  // 00697AF0 call [0x009221C4]
    Push(c, 0x0u);  // 00697AF6 push 0x00
    Push(c, 0x0u);  // 00697AF8 push 0x00
    Push(c, 0x0u);  // 00697AFA push 0x00
    c.ecx = c.esp + 0x30u;  // 00697AFC lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00697B00 push ecx
    Push(c, c.eax);  // 00697B01 push eax
    CallAt(c, R32(0x9221DCu), 0x00697B08);  // 00697B02 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 00697B08 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 00697B0B lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 00697B0F mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D640, 0x00697B19);  // 00697B14 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00697B19 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebp);  // 00697B1D mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00697B26);  // 00697B21 call 0x0011D640
    Push(c, c.ebx);  // 00697B26 push ebx
    CallAt(c, R32(0x922568u), 0x00697B2D);  // 00697B27 call [0x00922568]
    Push(c, c.ebx);  // 00697B2D push ebx
    CallAt(c, R32(0x9227C0u), 0x00697B34);  // 00697B2E call [0x009227C0]
    c.esp = c.esp + 0x8u;  // 00697B34 add esp, 0x08
    Push(c, 0x815B50u);  // 00697B37 push 0x815B50
    c.ecx = c.esp + 0x18u;  // 00697B3C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00697B45);  // 00697B40 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00697B45 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00697B49 push edx
    W32(c.esp + 0x58u, 0x9u);  // 00697B4A mov dword ptr [esp+0x58], 0x09
    Push(c, c.esi);  // 00697B52 push esi
    CallAt(c, R32(0x9225F0u), 0x00697B59);  // 00697B53 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00697B59 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00697B5C lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 00697B60 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00697B69);  // 00697B64 call 0x0011D640
    c.eax = c.esp + 0x34u;  // 00697B69 lea eax, [esp+0x34]
    Push(c, c.esi);  // 00697B6D push esi
    Push(c, c.eax);  // 00697B6E push eax
    CallAt(c, R32(0x922BA0u), 0x00697B75);  // 00697B6F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00697B75 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00697B77 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00697B7B mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00697B7E mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00697B82 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 00697B85 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 00697B89 push esi
    Push(c, c.ecx);  // 00697B8A push ecx
    W32(c.esp + 0x34u, c.eax);  // 00697B8B mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x00697B95);  // 00697B8F call [0x00922B20]
    c.edx = R32(c.eax);  // 00697B95 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00697B97 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00697B9B mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00697B9E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00697BA2 mov edx, [eax+0x08]
    c.eax = R32(0x8CAC88u);  // 00697BA5 mov eax, [0x008CAC88]
    Push(c, c.eax);  // 00697BAA push eax
    c.ecx = c.esp + 0x30u;  // 00697BAB lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00697BAF push ecx
    W32(c.esp + 0x48u, c.edx);  // 00697BB0 mov [esp+0x48], edx
    c.edx = c.esp + 0x40u;  // 00697BB4 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00697BB8 push edx
    Push(c, 0x1A0596FBu);  // 00697BB9 push 0x1A0596FB
    Push(c, c.esi);  // 00697BBE push esi
    CallAt(c, R32(0x9224C0u), 0x00697BC5);  // 00697BBF call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00697BC5 add esp, 0x24
    Push(c, 0x815B50u);  // 00697BC8 push 0x815B50
    c.ecx = c.esp + 0x18u;  // 00697BCD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00697BD6);  // 00697BD1 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00697BD6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00697BDA push eax
    Push(c, c.edi);  // 00697BDB push edi
    W32(c.esp + 0x5Cu, 0xAu);  // 00697BDC mov dword ptr [esp+0x5C], 0x0A
    CallAt(c, R32(0x9225F0u), 0x00697BEA);  // 00697BE4 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00697BEA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00697BED lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 00697BF1 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00697BFA);  // 00697BF5 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 00697BFA lea ecx, [esp+0x40]
    Push(c, c.edi);  // 00697BFE push edi
    Push(c, c.ecx);  // 00697BFF push ecx
    CallAt(c, R32(0x922BA0u), 0x00697C06);  // 00697C00 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00697C06 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00697C08 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00697C0C mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00697C0F mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00697C13 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 00697C16 lea eax, [esp+0x3C]
    Push(c, c.edi);  // 00697C1A push edi
    Push(c, c.eax);  // 00697C1B push eax
    W32(c.esp + 0x40u, c.edx);  // 00697C1C mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x00697C26);  // 00697C20 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00697C26 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00697C28 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00697C2C mov edx, [eax+0x04]
    c.ecx = R32(0x8CAC94u);  // 00697C2F mov ecx, [0x008CAC94]
    W32(c.esp + 0x30u, c.edx);  // 00697C35 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00697C39 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00697C3C push ecx
    c.edx = c.esp + 0x3Cu;  // 00697C3D lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00697C41 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00697C42 mov [esp+0x3C], eax
    c.eax = c.esp + 0x34u;  // 00697C46 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00697C4A push eax
    Push(c, 0x1C0596FBu);  // 00697C4B push 0x1C0596FB
    Push(c, c.edi);  // 00697C50 push edi
    CallAt(c, R32(0x9224C0u), 0x00697C57);  // 00697C51 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00697C57 add esp, 0x24
    Push(c, 0x815AA0u);  // 00697C5A push 0x815AA0
    c.ecx = c.esp + 0x18u;  // 00697C5F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00697C68);  // 00697C63 call 0x0011EB50
    Push(c, 0x0u);  // 00697C68 push 0x00
    Push(c, 0x0u);  // 00697C6A push 0x00
    Push(c, 0x0u);  // 00697C6C push 0x00
    c.ecx = c.esp + 0x20u;  // 00697C6E lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00697C72 push 0xD786B4C
    Push(c, c.ecx);  // 00697C77 push ecx
    W32(c.esp + 0x68u, 0xBu);  // 00697C78 mov dword ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00697C86);  // 00697C80 call [0x009221C4]
    Push(c, c.eax);  // 00697C86 push eax
    CallAt(c, R32(0x922564u), 0x00697C8D);  // 00697C87 call [0x00922564]
    c.esp = c.esp + 0x18u;  // 00697C8D add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00697C90 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 00697C94 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00697C9D);  // 00697C98 call 0x0011D640
    Push(c, 0x815AA0u);  // 00697C9D push 0x815AA0
    c.ecx = c.esp + 0x1Cu;  // 00697CA2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00697CAB);  // 00697CA6 call 0x0011EB50
    Push(c, 0x0u);  // 00697CAB push 0x00
    Push(c, 0x0u);  // 00697CAD push 0x00
    Push(c, 0x0u);  // 00697CAF push 0x00
    c.edx = c.esp + 0x24u;  // 00697CB1 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00697CB5 push 0xD786B4C
    Push(c, c.edx);  // 00697CBA push edx
    W32(c.esp + 0x68u, 0xCu);  // 00697CBB mov dword ptr [esp+0x68], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00697CC9);  // 00697CC3 call [0x009221C4]
    Push(c, c.eax);  // 00697CC9 push eax
    CallAt(c, R32(0x9227BCu), 0x00697CD0);  // 00697CCA call [0x009227BC]
    c.esp = c.esp + 0x18u;  // 00697CD0 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00697CD3 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebp);  // 00697CD7 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00697CE0);  // 00697CDB call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 00697CE0 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00697CE4 pop edi
    c.esi = Pop(c);  // 00697CE5 pop esi
    c.ebp = Pop(c);  // 00697CE6 pop ebp
    c.ebx = Pop(c);  // 00697CE7 pop ebx
    W32(c.fs_base, c.ecx);  // 00697CE8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x48u;  // 00697CEF add esp, 0x48
    return Ret(c);  // 00697CF2 ret
}

// BroLvl_omaheach_FlakFireAtPlayerCheck (00697F00): calls the script interface's GScr_GetEntArray ("trigger_flak_fire_at_player"), the script interface's GScr_IsTouching; in an SEH frame, its script strings released
void BroLvl_omaheach_FlakFireAtPlayerCheck(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00697F00 push 0xFFFFFFFF
    Push(c, 0x35BC8Eu);  // 00697F02 push 0x35BC8E
    c.eax = R32(c.fs_base);  // 00697F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00697F0D push eax
    W32(c.fs_base, c.esp);  // 00697F0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00697F15 push ecx
    Push(c, c.ebx);  // 00697F16 push ebx
    Push(c, 0x8160ACu);  // 00697F17 push 0x8160AC
    c.ecx = c.esp + 0x8u;  // 00697F1C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00697F25);  // 00697F20 call 0x0011EB50
    Push(c, 0x0u);  // 00697F25 push 0x00
    Push(c, 0x0u);  // 00697F27 push 0x00
    Push(c, 0x0u);  // 00697F29 push 0x00
    c.eax = c.esp + 0x10u;  // 00697F2B lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00697F2F push 0xD786B4C
    Push(c, c.eax);  // 00697F34 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00697F35 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00697F43);  // 00697F3D call [0x009221C4]
    c.ecx = R32(0x921FA8u);  // 00697F43 mov ecx, [0x00921FA8]
    Push(c, c.eax);  // 00697F49 push eax
    Push(c, c.ecx);  // 00697F4A push ecx
    CallAt(c, R32(0x922530u), 0x00697F51);  // 00697F4B call [0x00922530]
    c.esp = c.esp + 0x1Cu;  // 00697F51 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 00697F54 lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00697F58 mov bl, al
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00697F5A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00697F67);  // 00697F62 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 00697F67 mov eax, [esp+0x18]
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00697F6D pop ebx
    if (ua != 0) {  // 00697F6E jz 0x00697F82
        W8(c.eax, uint8_t(0x1u));  // 00697F70 mov byte ptr [eax], 0x01
        c.ecx = R32(c.esp + 0x4u);  // 00697F73 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 00697F77 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 00697F7E add esp, 0x10
        return Ret(c);  // 00697F81 ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 00697F82 mov ecx, [esp+0x04]
    W8(c.eax, uint8_t(0x0u));  // 00697F86 mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 00697F89 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00697F90 add esp, 0x10
    return Ret(c);  // 00697F93 ret
}

// Bro_omaha_depot__StaircaseGuyLowDeath (00698850): calls Scr_HashName ("omaha_depot::StaircaseGuyLowDeath"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (2 times) (notify hash 0xE78FF69E)
void Bro_omaha_depot__StaircaseGuyLowDeath(X86Context& c) {
    Push(c, c.ecx);  // 00698850 push ecx
    c.eax = c.esp;  // 00698851 lea eax, [esp]
    Push(c, 0x816180u);  // 00698854 push 0x816180
    Push(c, c.eax);  // 00698859 push eax
    CallAt(c, 0x0011D890, 0x0069885F);  // 0069885A call 0x0011D890
    c.eax = R32(c.eax);  // 0069885F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 00698861 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 00698865 push eax
    Push(c, 0x6730AE8u);  // 00698866 push 0x6730AE8
    Push(c, c.ecx);  // 0069886B push ecx
    CallAt(c, R32(0x9221C0u), 0x00698872);  // 0069886C call [0x009221C0]
    c.eax = R32(0x921F94u);  // 00698872 mov eax, [0x00921F94]
    c.esp = c.esp + 0x14u;  // 00698877 add esp, 0x14
    if (c.eax != 0) {  // 0069887C jz 0x00698894
        c.edx = R32(c.eax + 0x4u);  // 0069887E mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00698881 add eax, 0x04
        Push(c, 0xE78FF69Eu);  // 00698884 push 0xE78FF69E
        Push(c, c.edx);  // 00698889 push edx
        CallAt(c, R32(0x9221A4u), 0x00698890);  // 0069888A call [0x009221A4]
        c.esp = c.esp + 0xCu;  // 00698890 add esp, 0x0C
        return Ret(c);  // 00698893 ret
    }
    c.eax = 0u;  // 00698894 xor eax, eax
    c.edx = R32(c.eax);  // 00698896 mov edx, [eax]
    Push(c, 0xE78FF69Eu);  // 00698898 push 0xE78FF69E
    Push(c, c.edx);  // 0069889D push edx
    CallAt(c, R32(0x9221A4u), 0x006988A4);  // 0069889E call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 006988A4 add esp, 0x0C
    return Ret(c);  // 006988A7 ret
}

// Bro_omaha_depot__EndBuilding_1_TrenchSquad (00698E60): calls Scr_HashName ("omaha_beach::EndBuilding_1_TrenchSquad"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify, the script interface's GScr_Delete (notify hashes 0xE2A210CF, 0x881C8009)
void Bro_omaha_depot__EndBuilding_1_TrenchSquad(X86Context& c) {
    Push(c, c.ecx);  // 00698E60 push ecx
    Push(c, c.esi);  // 00698E61 push esi
    c.eax = c.esp + 0x4u;  // 00698E62 lea eax, [esp+0x04]
    Push(c, 0x816224u);  // 00698E66 push 0x816224
    Push(c, c.eax);  // 00698E6B push eax
    CallAt(c, 0x0011D890, 0x00698E71);  // 00698E6C call 0x0011D890
    c.eax = R32(c.eax);  // 00698E71 mov eax, [eax]
    c.esi = R32(c.esp + 0x14u);  // 00698E73 mov esi, [esp+0x14]
    Push(c, c.eax);  // 00698E77 push eax
    Push(c, 0xE2A210CFu);  // 00698E78 push 0xE2A210CF
    Push(c, c.esi);  // 00698E7D push esi
    CallAt(c, R32(0x9221C0u), 0x00698E84);  // 00698E7E call [0x009221C0]
    c.eax = R32(0x921F94u);  // 00698E84 mov eax, [0x00921F94]
    c.esp = c.esp + 0x14u;  // 00698E89 add esp, 0x14
    if (c.eax != 0) {  // 00698E8E jz 0x00698E95
        c.eax = c.eax + 0x4u;  // 00698E90 add eax, 0x04
        goto loc_00698E97;  // 00698E93 jmp 0x00698E97
    }
    c.eax = 0u;  // 00698E95 xor eax, eax
loc_00698E97:
    c.ecx = R32(c.eax);  // 00698E97 mov ecx, [eax]
    Push(c, 0x881C8009u);  // 00698E99 push 0x881C8009
    Push(c, c.ecx);  // 00698E9E push ecx
    CallAt(c, R32(0x9221A4u), 0x00698EA5);  // 00698E9F call [0x009221A4]
    Push(c, c.esi);  // 00698EA5 push esi
    CallAt(c, R32(0x922540u), 0x00698EAC);  // 00698EA6 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 00698EAC add esp, 0x0C
    c.esi = Pop(c);  // 00698EAF pop esi
    c.ecx = Pop(c);  // 00698EB0 pop ecx
    return Ret(c);  // 00698EB1 ret
}

// BroLvl_omaheach_SetOceanWavesB (006994A0): calls the script interface's cdOcean_SetBaseHeight, the script interface's cdOcean_SetWaveSetVec04, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed
void BroLvl_omaheach_SetOceanWavesB(X86Context& c) {
    Push(c, 0xC2B80000u);  // 006994A0 push 0xC2B80000
    Push(c, 0x0u);  // 006994A5 push 0x00
    CallAt(c, R32(0x922E30u), 0x006994AD);  // 006994A7 call [0x00922E30]
    Push(c, 0x3F800000u);  // 006994AD push 0x3F800000
    Push(c, 0x3F000000u);  // 006994B2 push 0x3F000000
    Push(c, 0x0u);  // 006994B7 push 0x00
    CallAt(c, R32(0x922E34u), 0x006994BF);  // 006994B9 call [0x00922E34]
    Push(c, 0x0u);  // 006994BF push 0x00
    Push(c, 0xBD3851ECu);  // 006994C1 push 0xBD3851EC
    Push(c, 0x0u);  // 006994C6 push 0x00
    Push(c, 0x0u);  // 006994C8 push 0x00
    CallAt(c, R32(0x922E3Cu), 0x006994D0);  // 006994CA call [0x00922E3C]
    Push(c, 0x45034000u);  // 006994D0 push 0x45034000
    Push(c, 0x45034000u);  // 006994D5 push 0x45034000
    Push(c, 0x0u);  // 006994DA push 0x00
    Push(c, 0x0u);  // 006994DC push 0x00
    CallAt(c, R32(0x922E38u), 0x006994E4);  // 006994DE call [0x00922E38]
    Push(c, 0x0u);  // 006994E4 push 0x00
    Push(c, 0xBDB851ECu);  // 006994E6 push 0xBDB851EC
    Push(c, 0x1u);  // 006994EB push 0x01
    Push(c, 0x0u);  // 006994ED push 0x00
    CallAt(c, R32(0x922E3Cu), 0x006994F5);  // 006994EF call [0x00922E3C]
    c.esp = c.esp + 0x44u;  // 006994F5 add esp, 0x44
    Push(c, 0x44480010u);  // 006994F8 push 0x44480010
    Push(c, 0x44480010u);  // 006994FD push 0x44480010
    Push(c, 0x1u);  // 00699502 push 0x01
    Push(c, 0x0u);  // 00699504 push 0x00
    CallAt(c, R32(0x922E38u), 0x0069950C);  // 00699506 call [0x00922E38]
    Push(c, 0x0u);  // 0069950C push 0x00
    Push(c, 0xBDB851ECu);  // 0069950E push 0xBDB851EC
    Push(c, 0x2u);  // 00699513 push 0x02
    Push(c, 0x0u);  // 00699515 push 0x00
    CallAt(c, R32(0x922E3Cu), 0x0069951D);  // 00699517 call [0x00922E3C]
    Push(c, 0x44FB8000u);  // 0069951D push 0x44FB8000
    Push(c, 0x44FB8000u);  // 00699522 push 0x44FB8000
    Push(c, 0x2u);  // 00699527 push 0x02
    Push(c, 0x0u);  // 00699529 push 0x00
    CallAt(c, R32(0x922E38u), 0x00699531);  // 0069952B call [0x00922E38]
    Push(c, 0x46F0A000u);  // 00699531 push 0x46F0A000
    Push(c, 0xC5ED8000u);  // 00699536 push 0xC5ED8000
    Push(c, 0x0u);  // 0069953B push 0x00
    Push(c, 0x0u);  // 0069953D push 0x00
    CallAt(c, R32(0x922E40u), 0x00699545);  // 0069953F call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 00699545 add esp, 0x40
    Push(c, 0x42B80000u);  // 00699548 push 0x42B80000
    Push(c, 0x0u);  // 0069954D push 0x00
    Push(c, 0x0u);  // 0069954F push 0x00
    CallAt(c, R32(0x922E44u), 0x00699557);  // 00699551 call [0x00922E44]
    Push(c, 0x469F6200u);  // 00699557 push 0x469F6200
    Push(c, 0x0u);  // 0069955C push 0x00
    Push(c, 0x0u);  // 0069955E push 0x00
    CallAt(c, R32(0x922E48u), 0x00699566);  // 00699560 call [0x00922E48]
    Push(c, 0x458C8000u);  // 00699566 push 0x458C8000
    Push(c, 0x0u);  // 0069956B push 0x00
    Push(c, 0x0u);  // 0069956D push 0x00
    CallAt(c, R32(0x922E4Cu), 0x00699575);  // 0069956F call [0x00922E4C]
    Push(c, 0x41E00000u);  // 00699575 push 0x41E00000
    Push(c, 0x0u);  // 0069957A push 0x00
    Push(c, 0x0u);  // 0069957C push 0x00
    CallAt(c, R32(0x922E50u), 0x00699584);  // 0069957E call [0x00922E50]
    Push(c, 0x0u);  // 00699584 push 0x00
    Push(c, 0x0u);  // 00699586 push 0x00
    Push(c, 0x0u);  // 00699588 push 0x00
    CallAt(c, R32(0x922E54u), 0x00699590);  // 0069958A call [0x00922E54]
    Push(c, 0x3E800000u);  // 00699590 push 0x3E800000
    Push(c, 0x0u);  // 00699595 push 0x00
    Push(c, 0x0u);  // 00699597 push 0x00
    CallAt(c, R32(0x922E58u), 0x0069959F);  // 00699599 call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 0069959F add esp, 0x48
    Push(c, 0x472BE000u);  // 006995A2 push 0x472BE000
    Push(c, 0xC419C000u);  // 006995A7 push 0xC419C000
    Push(c, 0x1u);  // 006995AC push 0x01
    Push(c, 0x0u);  // 006995AE push 0x00
    CallAt(c, R32(0x922E40u), 0x006995B6);  // 006995B0 call [0x00922E40]
    Push(c, 0x0u);  // 006995B6 push 0x00
    Push(c, 0x1u);  // 006995B8 push 0x01
    Push(c, 0x0u);  // 006995BA push 0x00
    CallAt(c, R32(0x922E44u), 0x006995C2);  // 006995BC call [0x00922E44]
    Push(c, 0x46992200u);  // 006995C2 push 0x46992200
    Push(c, 0x1u);  // 006995C7 push 0x01
    Push(c, 0x0u);  // 006995C9 push 0x00
    CallAt(c, R32(0x922E48u), 0x006995D1);  // 006995CB call [0x00922E48]
    Push(c, 0x44790000u);  // 006995D1 push 0x44790000
    Push(c, 0x1u);  // 006995D6 push 0x01
    Push(c, 0x0u);  // 006995D8 push 0x00
    CallAt(c, R32(0x922E4Cu), 0x006995E0);  // 006995DA call [0x00922E4C]
    Push(c, 0x41A00000u);  // 006995E0 push 0x41A00000
    Push(c, 0x1u);  // 006995E5 push 0x01
    Push(c, 0x0u);  // 006995E7 push 0x00
    CallAt(c, R32(0x922E50u), 0x006995EF);  // 006995E9 call [0x00922E50]
    c.esp = c.esp + 0x40u;  // 006995EF add esp, 0x40
    Push(c, 0x0u);  // 006995F2 push 0x00
    Push(c, 0x1u);  // 006995F4 push 0x01
    Push(c, 0x0u);  // 006995F6 push 0x00
    CallAt(c, R32(0x922E54u), 0x006995FE);  // 006995F8 call [0x00922E54]
    Push(c, 0x3F000000u);  // 006995FE push 0x3F000000
    Push(c, 0x1u);  // 00699603 push 0x01
    Push(c, 0x0u);  // 00699605 push 0x00
    CallAt(c, R32(0x922E58u), 0x0069960D);  // 00699607 call [0x00922E58]
    Push(c, 0x46EB1400u);  // 0069960D push 0x46EB1400
    Push(c, 0x464C6000u);  // 00699612 push 0x464C6000
    Push(c, 0x2u);  // 00699617 push 0x02
    Push(c, 0x0u);  // 00699619 push 0x00
    CallAt(c, R32(0x922E40u), 0x00699621);  // 0069961B call [0x00922E40]
    Push(c, 0x43040000u);  // 00699621 push 0x43040000
    Push(c, 0x2u);  // 00699626 push 0x02
    Push(c, 0x0u);  // 00699628 push 0x00
    CallAt(c, R32(0x922E44u), 0x00699630);  // 0069962A call [0x00922E44]
    Push(c, 0x47192100u);  // 00699630 push 0x47192100
    Push(c, 0x2u);  // 00699635 push 0x02
    Push(c, 0x0u);  // 00699637 push 0x00
    CallAt(c, R32(0x922E48u), 0x0069963F);  // 00699639 call [0x00922E48]
    c.esp = c.esp + 0x40u;  // 0069963F add esp, 0x40
    Push(c, 0x43FB7FF6u);  // 00699642 push 0x43FB7FF6
    Push(c, 0x2u);  // 00699647 push 0x02
    Push(c, 0x0u);  // 00699649 push 0x00
    CallAt(c, R32(0x922E4Cu), 0x00699651);  // 0069964B call [0x00922E4C]
    Push(c, 0x40E19901u);  // 00699651 push 0x40E19901
    Push(c, 0x2u);  // 00699656 push 0x02
    Push(c, 0x0u);  // 00699658 push 0x00
    CallAt(c, R32(0x922E50u), 0x00699660);  // 0069965A call [0x00922E50]
    Push(c, 0x0u);  // 00699660 push 0x00
    Push(c, 0x2u);  // 00699662 push 0x02
    Push(c, 0x0u);  // 00699664 push 0x00
    CallAt(c, R32(0x922E54u), 0x0069966C);  // 00699666 call [0x00922E54]
    Push(c, 0x3EB85165u);  // 0069966C push 0x3EB85165
    Push(c, 0x2u);  // 00699671 push 0x02
    Push(c, 0x0u);  // 00699673 push 0x00
    CallAt(c, R32(0x922E58u), 0x0069967B);  // 00699675 call [0x00922E58]
    Push(c, 0x0u);  // 0069967B push 0x00
    Push(c, 0x0u);  // 0069967D push 0x00
    Push(c, 0x3u);  // 0069967F push 0x03
    Push(c, 0x0u);  // 00699681 push 0x00
    CallAt(c, R32(0x922E40u), 0x00699689);  // 00699683 call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 00699689 add esp, 0x40
    Push(c, 0x0u);  // 0069968C push 0x00
    Push(c, 0x3u);  // 0069968E push 0x03
    Push(c, 0x0u);  // 00699690 push 0x00
    CallAt(c, R32(0x922E44u), 0x00699698);  // 00699692 call [0x00922E44]
    Push(c, 0x3F800000u);  // 00699698 push 0x3F800000
    Push(c, 0x3u);  // 0069969D push 0x03
    Push(c, 0x0u);  // 0069969F push 0x00
    CallAt(c, R32(0x922E48u), 0x006996A7);  // 006996A1 call [0x00922E48]
    Push(c, 0x43FA0000u);  // 006996A7 push 0x43FA0000
    Push(c, 0x3u);  // 006996AC push 0x03
    Push(c, 0x0u);  // 006996AE push 0x00
    CallAt(c, R32(0x922E4Cu), 0x006996B6);  // 006996B0 call [0x00922E4C]
    Push(c, 0x0u);  // 006996B6 push 0x00
    Push(c, 0x3u);  // 006996B8 push 0x03
    Push(c, 0x0u);  // 006996BA push 0x00
    CallAt(c, R32(0x922E50u), 0x006996C2);  // 006996BC call [0x00922E50]
    Push(c, 0x0u);  // 006996C2 push 0x00
    Push(c, 0x3u);  // 006996C4 push 0x03
    Push(c, 0x0u);  // 006996C6 push 0x00
    CallAt(c, R32(0x922E54u), 0x006996CE);  // 006996C8 call [0x00922E54]
    Push(c, 0x3E800000u);  // 006996CE push 0x3E800000
    Push(c, 0x3u);  // 006996D3 push 0x03
    Push(c, 0x0u);  // 006996D5 push 0x00
    CallAt(c, R32(0x922E58u), 0x006996DD);  // 006996D7 call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 006996DD add esp, 0x48
    return Ret(c);  // 006996E0 ret
}

// BroLvl_omaheach_DestroyLevelHud (00699820): calls the script interface's GScr_HudDestroy
void BroLvl_omaheach_DestroyLevelHud(X86Context& c) {
    c.eax = R32(0x921F94u);  // 00699820 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA88u);  // 00699825 mov ecx, [eax+0xA88]
    c.eax = c.eax + 0xA88u;  // 0069982B add eax, 0xA88
    if (c.ecx != 0xFFFFFFFFu) {  // 00699833 jz 0x0069984E
        Push(c, c.eax);  // 00699835 push eax
        CallAt(c, R32(0x92291Cu), 0x0069983C);  // 00699836 call [0x0092291C]
        c.eax = R32(0x921F94u);  // 0069983C mov eax, [0x00921F94]
        c.esp = c.esp + 0x4u;  // 00699841 add esp, 0x04
        W32(c.eax + 0xA88u, 0xFFFFFFFFu);  // 00699844 mov dword ptr [eax+0xA88], 0xFFFFFFFF
    }
    return Ret(c);  // 0069984E ret
}

// BroLvl_omaheach_LocationalTraceSurface (00699EE0): calls the script interface's GScr_LocationalTraceSurface; in an SEH frame, its script strings released
void BroLvl_omaheach_LocationalTraceSurface(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00699EE0 push 0xFFFFFFFF
    Push(c, 0x35BE84u);  // 00699EE2 push 0x35BE84
    c.eax = R32(c.fs_base);  // 00699EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00699EED push eax
    W32(c.fs_base, c.esp);  // 00699EEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00699EF5 sub esp, 0x30
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00699EF8 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 00699EFE addss xmm0, [0x0083EEAC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB9Cu);  // 00699F06 subss xmm0, [0x0083EB9C]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00699F0E movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00699F14 movss xmm2, dword ptr [esp+0x44]
    Push(c, c.esi);  // 00699F1A push esi
    c.esi = 0u;  // 00699F1B xor esi, esi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00699F1D movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00699F23 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 00699F2B push esi
    c.ecx = c.esp + 0x34u;  // 00699F2C lea ecx, [esp+0x34]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00699F30 movss [esp+0x08], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00699F36 movss [esp+0x0C], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00699F3C movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00699F42 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00699F48 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.esi);  // 00699F4E mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00699F52 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00699F58 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00699F5E movss [esp+0x30], xmm0
    CallAt(c, 0x0011D5D0, 0x00699F69);  // 00699F64 call 0x0011D5D0
    Push(c, c.esi);  // 00699F69 push esi
    Push(c, c.esi);  // 00699F6A push esi
    c.eax = c.esp + 0xCu;  // 00699F6B lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00699F6F push eax
    c.ecx = c.esp + 0x54u;  // 00699F70 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00699F74 push ecx
    c.edx = c.esp + 0x20u;  // 00699F75 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00699F79 push edx
    W32(c.esp + 0x50u, c.esi);  // 00699F7A mov [esp+0x50], esi
    CallAt(c, R32(0x922414u), 0x00699F84);  // 00699F7E call [0x00922414]
    c.esi = R32(c.esp + 0x58u);  // 00699F84 mov esi, [esp+0x58]
    c.ecx = R32(c.esp + 0x28u);  // 00699F88 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00699F8C mov edx, [esp+0x2C]
    c.eax = c.esi;  // 00699F90 mov eax, esi
    W32(c.eax, c.ecx);  // 00699F92 mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 00699F94 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 00699F98 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00699F9B mov [eax+0x08], ecx
    c.esp = c.esp + 0x14u;  // 00699F9E add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 00699FA1 lea ecx, [esp+0x30]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00699FA5 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00699FB2);  // 00699FAD call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00699FB2 mov ecx, [esp+0x34]
    c.eax = c.esi;  // 00699FB6 mov eax, esi
    c.esi = Pop(c);  // 00699FB8 pop esi
    W32(c.fs_base, c.ecx);  // 00699FB9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 00699FC0 add esp, 0x3C
    return Ret(c);  // 00699FC3 ret
}

// BroLvl_omaha_beach_BeachShrimpL (00699FD0): calls Scr_StartThread_ent_str_PROLOGUE ("beach_shrimp_L_0"), Scr_StartThread_ent_str_PROLOGUE ("beach_shrimp_L_1"), Scr_StartThread_ent_str_PROLOGUE ("beach_shrimp_L_2"); threads of BroScr_SpawnEventDronesCall_1; in an SEH frame, its script strings released
void BroLvl_omaha_beach_BeachShrimpL(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00699FD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00699FD6 push 0xFFFFFFFF
    Push(c, 0x35BEA6u);  // 00699FD8 push 0x35BEA6
    Push(c, c.eax);  // 00699FDD push eax
    c.eax = R32(0x921F94u);  // 00699FDE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 00699FE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00699FEA sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 00699FEF push esi
    if (ua != 0) {  // 00699FF0 jz 0x00699FF7
        c.esi = c.eax + 0x4u;  // 00699FF2 lea esi, [eax+0x04]
        goto loc_00699FF9;  // 00699FF5 jmp 0x00699FF9
    }
    c.esi = 0u;  // 00699FF7 xor esi, esi
loc_00699FF9:
    Push(c, 0x816290u);  // 00699FF9 push 0x816290
    c.ecx = c.esp + 0x8u;  // 00699FFE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0069A007);  // 0069A002 call 0x0011EB50
    Push(c, c.eax);  // 0069A007 push eax
    Push(c, c.ecx);  // 0069A008 push ecx
    c.ecx = R32(c.esi);  // 0069A009 mov ecx, [esi]
    c.eax = c.esp;  // 0069A00B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069A00D mov [esp+0x14], esp
    Push(c, 0x174F60u);  // 0069A011 push 0x174F60
    Push(c, 0x0u);  // 0069A016 push 0x00
    Push(c, 0x0u);  // 0069A018 push 0x00
    Push(c, 0x0u);  // 0069A01A push 0x00
    Push(c, 0x0u);  // 0069A01C push 0x00
    W32(c.esp + 0x34u, 0x0u);  // 0069A01E mov dword ptr [esp+0x34], 0x00
    W32(c.eax, c.ecx);  // 0069A026 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0069A02D);  // 0069A028 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0069A02D add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 0069A030 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0069A034 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069A041);  // 0069A03C call 0x0011D640
    c.eax = R32(0x921F94u);  // 0069A041 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 0069A048 jz 0x0069A04F
        c.esi = c.eax + 0x4u;  // 0069A04A lea esi, [eax+0x04]
        goto loc_0069A051;  // 0069A04D jmp 0x0069A051
    }
    c.esi = 0u;  // 0069A04F xor esi, esi
loc_0069A051:
    Push(c, 0x81627Cu);  // 0069A051 push 0x81627C
    c.ecx = c.esp + 0x8u;  // 0069A056 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0069A05F);  // 0069A05A call 0x0011EB50
    c.edx = R32(c.esi);  // 0069A05F mov edx, [esi]
    Push(c, c.eax);  // 0069A061 push eax
    Push(c, c.ecx);  // 0069A062 push ecx
    c.eax = c.esp;  // 0069A063 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069A065 mov [esp+0x14], esp
    Push(c, 0x174F60u);  // 0069A069 push 0x174F60
    Push(c, 0x0u);  // 0069A06E push 0x00
    Push(c, 0x0u);  // 0069A070 push 0x00
    Push(c, 0x0u);  // 0069A072 push 0x00
    Push(c, 0x0u);  // 0069A074 push 0x00
    W32(c.esp + 0x34u, 0x1u);  // 0069A076 mov dword ptr [esp+0x34], 0x01
    W32(c.eax, c.edx);  // 0069A07E mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0069A085);  // 0069A080 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0069A085 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 0069A088 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0069A08C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069A099);  // 0069A094 call 0x0011D640
    c.eax = R32(0x921F94u);  // 0069A099 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 0069A0A0 jz 0x0069A0A7
        c.esi = c.eax + 0x4u;  // 0069A0A2 lea esi, [eax+0x04]
        goto loc_0069A0A9;  // 0069A0A5 jmp 0x0069A0A9
    }
    c.esi = 0u;  // 0069A0A7 xor esi, esi
loc_0069A0A9:
    Push(c, 0x816268u);  // 0069A0A9 push 0x816268
    c.ecx = c.esp + 0xCu;  // 0069A0AE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069A0B7);  // 0069A0B2 call 0x0011EB50
    Push(c, c.eax);  // 0069A0B7 push eax
    Push(c, c.ecx);  // 0069A0B8 push ecx
    c.ecx = R32(c.esi);  // 0069A0B9 mov ecx, [esi]
    c.eax = c.esp;  // 0069A0BB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069A0BD mov [esp+0x14], esp
    Push(c, 0x174F60u);  // 0069A0C1 push 0x174F60
    Push(c, 0x0u);  // 0069A0C6 push 0x00
    Push(c, 0x0u);  // 0069A0C8 push 0x00
    Push(c, 0x0u);  // 0069A0CA push 0x00
    Push(c, 0x0u);  // 0069A0CC push 0x00
    W32(c.esp + 0x34u, 0x2u);  // 0069A0CE mov dword ptr [esp+0x34], 0x02
    W32(c.eax, c.ecx);  // 0069A0D6 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0069A0DD);  // 0069A0D8 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0069A0DD add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 0069A0E0 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0069A0E4 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069A0F1);  // 0069A0EC call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0069A0F1 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0069A0F5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069A0FC pop esi
    c.esp = c.esp + 0x18u;  // 0069A0FD add esp, 0x18
    return Ret(c);  // 0069A100 ret
}

// BroLvl_omaha_beach_ConcreteChunks (0069A2B0): calls the script interface's GScr_UseAnimTree ("omaha_concrete"), ScrCall_ScrEnt_GetScriptNoteworthy, ScrCall_ScrEnt_GetScriptNoteworthy ("chunkA"), ScrCall_ScrEnt_GetScriptNoteworthy ("chunkB"), the script interface's ScrEnt_GetAngles ("slab"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify; in an SEH frame, its script strings released
void BroLvl_omaha_beach_ConcreteChunks(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069A2B0 push 0xFFFFFFFF
    Push(c, 0x35BEFCu);  // 0069A2B2 push 0x35BEFC
    c.eax = R32(c.fs_base);  // 0069A2B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069A2BD push eax
    W32(c.fs_base, c.esp);  // 0069A2BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0069A2C5 sub esp, 0x34
    Push(c, c.ebx);  // 0069A2C8 push ebx
    Push(c, c.ebp);  // 0069A2C9 push ebp
    Push(c, c.esi);  // 0069A2CA push esi
    Push(c, c.edi);  // 0069A2CB push edi
    Push(c, 0x815B64u);  // 0069A2CC push 0x815B64
    c.ecx = c.esp + 0x14u;  // 0069A2D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069A2DA);  // 0069A2D5 call 0x0011EB50
    c.esi = R32(c.esp + 0x54u);  // 0069A2DA mov esi, [esp+0x54]
    c.eax = c.esp + 0x10u;  // 0069A2DE lea eax, [esp+0x10]
    Push(c, c.eax);  // 0069A2E2 push eax
    c.ebp = 0u;  // 0069A2E3 xor ebp, ebp
    Push(c, c.esi);  // 0069A2E5 push esi
    W32(c.esp + 0x54u, c.ebp);  // 0069A2E6 mov [esp+0x54], ebp
    CallAt(c, R32(0x9225F0u), 0x0069A2F0);  // 0069A2EA call [0x009225F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0069A2F0 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0069A2F3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0069A2F6 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.edi);  // 0069A2FA mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0069A303);  // 0069A2FE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0069A303 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0069A307 push ecx
    c.ecx = c.esp + 0x58u;  // 0069A308 lea ecx, [esp+0x58]
    CallAt(c, 0x0011A0D0, 0x0069A311);  // 0069A30C call 0x0011A0D0
    Push(c, 0x816340u);  // 0069A311 push 0x816340
    Push(c, c.eax);  // 0069A316 push eax
    W32(c.esp + 0x54u, 0x1u);  // 0069A317 mov dword ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D7C0, 0x0069A324);  // 0069A31F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0069A324 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0069A327 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0069A32B mov bl, al
    W32(c.esp + 0x4Cu, c.edi);  // 0069A32D mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0069A336);  // 0069A331 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0069A338 jz 0x0069A342
        c.ebp = R32(0x8CAC1Cu);  // 0069A33A mov ebp, [0x008CAC1C]
        goto loc_0069A3BE;  // 0069A340 jmp 0x0069A3BE
    }
    c.edx = c.esp + 0x10u;  // 0069A342 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0069A346 push edx
    c.ecx = c.esp + 0x58u;  // 0069A347 lea ecx, [esp+0x58]
    CallAt(c, 0x0011A0D0, 0x0069A350);  // 0069A34B call 0x0011A0D0
    Push(c, 0x816338u);  // 0069A350 push 0x816338
    Push(c, c.eax);  // 0069A355 push eax
    W32(c.esp + 0x54u, 0x2u);  // 0069A356 mov dword ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D7C0, 0x0069A363);  // 0069A35E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0069A363 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0069A366 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0069A36A mov bl, al
    W32(c.esp + 0x4Cu, c.edi);  // 0069A36C mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0069A375);  // 0069A370 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0069A377 jz 0x0069A381
        c.ebp = R32(0x8CAC28u);  // 0069A379 mov ebp, [0x008CAC28]
        goto loc_0069A3BE;  // 0069A37F jmp 0x0069A3BE
    }
    c.eax = c.esp + 0x10u;  // 0069A381 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0069A385 push eax
    c.ecx = c.esp + 0x58u;  // 0069A386 lea ecx, [esp+0x58]
    CallAt(c, 0x0011A0D0, 0x0069A38F);  // 0069A38A call 0x0011A0D0
    Push(c, 0x816330u);  // 0069A38F push 0x816330
    Push(c, c.eax);  // 0069A394 push eax
    W32(c.esp + 0x54u, 0x3u);  // 0069A395 mov dword ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D7C0, 0x0069A3A2);  // 0069A39D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0069A3A2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0069A3A5 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0069A3A9 mov bl, al
    W32(c.esp + 0x4Cu, c.edi);  // 0069A3AB mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0069A3B4);  // 0069A3AF call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0069A3BE;  // 0069A3B6 jz 0x0069A3BE
    c.ebp = R32(0x8CAC34u);  // 0069A3B8 mov ebp, [0x008CAC34]
loc_0069A3BE:
    c.ecx = c.esp + 0x2Cu;  // 0069A3BE lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 0069A3C2 push esi
    Push(c, c.ecx);  // 0069A3C3 push ecx
    CallAt(c, R32(0x922BA0u), 0x0069A3CA);  // 0069A3C4 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0069A3CA mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0069A3CC mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0069A3D0 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0069A3D3 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069A3D7 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 0069A3DA lea eax, [esp+0x40]
    Push(c, c.esi);  // 0069A3DE push esi
    Push(c, c.eax);  // 0069A3DF push eax
    W32(c.esp + 0x2Cu, c.edx);  // 0069A3E0 mov [esp+0x2C], edx
    CallAt(c, R32(0x922B20u), 0x0069A3EA);  // 0069A3E4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069A3EA mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0069A3EC mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069A3F0 mov edx, [eax+0x04]
    Push(c, c.ebp);  // 0069A3F3 push ebp
    W32(c.esp + 0x38u, c.edx);  // 0069A3F4 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0069A3F8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 0069A3FB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0069A3FF push ecx
    c.edx = c.esp + 0x38u;  // 0069A400 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0069A404 push edx
    Push(c, 0x54E3B2B6u);  // 0069A405 push 0x54E3B2B6
    Push(c, c.esi);  // 0069A40A push esi
    W32(c.esp + 0x4Cu, c.eax);  // 0069A40B mov [esp+0x4C], eax
    CallAt(c, R32(0x9224C0u), 0x0069A415);  // 0069A40F call [0x009224C0]
    c.ecx = R32(c.esp + 0x68u);  // 0069A415 mov ecx, [esp+0x68]
    c.esp = c.esp + 0x24u;  // 0069A419 add esp, 0x24
    c.edi = Pop(c);  // 0069A41C pop edi
    c.esi = Pop(c);  // 0069A41D pop esi
    c.ebp = Pop(c);  // 0069A41E pop ebp
    c.ebx = Pop(c);  // 0069A41F pop ebx
    W32(c.fs_base, c.ecx);  // 0069A420 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 0069A427 add esp, 0x40
    return Ret(c);  // 0069A42A ret
}

// BroScr_PlayShellExploSound_OMAHEACH (0069CD40): calls the script interface's Scr_RandomInt, ScrField_ambient_IsDefined, ScrIface_Jump9E8, Wad_Call52BD10, the script interface's GScr_PlaySound ("interior"), the script interface's GScr_PlaySound (7 times); in an SEH frame, its script strings released
void BroScr_PlayShellExploSound_OMAHEACH(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069CD40 push 0xFFFFFFFF
    Push(c, 0x35C2C1u);  // 0069CD42 push 0x35C2C1
    c.eax = R32(c.fs_base);  // 0069CD47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069CD4D push eax
    W32(c.fs_base, c.esp);  // 0069CD4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0069CD55 sub esp, 0x10
    Push(c, c.ebx);  // 0069CD58 push ebx
    W32(c.esp + 0x8u, 0x0u);  // 0069CD59 mov dword ptr [esp+0x08], 0x00
    c.eax = R32(0x921F94u);  // 0069CD61 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x310u);  // 0069CD66 mov ecx, [eax+0x310]
    c.edx = R32(0x922EC0u);  // 0069CD6C mov edx, [0x00922EC0]
    Push(c, c.esi);  // 0069CD72 push esi
    Push(c, c.edi);  // 0069CD73 push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 0069CD74 or edi, 0xFFFFFFFF
    if (c.ecx == c.edx) {  // 0069CD79 jnz 0x0069CD86
        W32(c.eax + 0x310u, c.edi);  // 0069CD7B mov [eax+0x310], edi
        c.eax = R32(0x921F94u);  // 0069CD81 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.eax + 0x310u);  // 0069CD86 mov ecx, [eax+0x310]
    c.esi = 0u;  // 0069CD8C xor esi, esi
    if (c.ecx != 0) goto loc_0069CDAF;  // 0069CD90 jnz 0x0069CDAF
loc_0069CD92:
    Push(c, 0x4u);  // 0069CD92 push 0x04
    CallAt(c, R32(0x92222Cu), 0x0069CD9A);  // 0069CD94 call [0x0092222C]
    c.esi = c.eax;  // 0069CD9A mov esi, eax
    c.eax = R32(0x921F94u);  // 0069CD9C mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x310u);  // 0069CDA1 mov ecx, [eax+0x310]
    c.esp = c.esp + 0x4u;  // 0069CDA7 add esp, 0x04
    c.esi = c.esi + 1u;  // 0069CDAA inc esi
    if (c.esi == c.ecx) goto loc_0069CD92;  // 0069CDAD jz 0x0069CD92
loc_0069CDAF:
    W32(c.eax + 0x310u, c.esi);  // 0069CDAF mov [eax+0x310], esi
    Push(c, c.ecx);  // 0069CDB5 push ecx
    c.ecx = R32(0x921F94u);  // 0069CDB6 mov ecx, [0x00921F94]
    W32(c.esp + 0x1Cu, c.esp);  // 0069CDBC mov [esp+0x1C], esp
    c.edx = R32(c.ecx + 0x4u);  // 0069CDC0 mov edx, [ecx+0x04]
    c.eax = c.esp;  // 0069CDC3 mov eax, esp
    W32(c.eax, c.edx);  // 0069CDC5 mov [eax], edx
    c.eax = c.esp + 0x13u;  // 0069CDC7 lea eax, [esp+0x13]
    Push(c, c.eax);  // 0069CDCB push eax
    CallAt(c, 0x00191A30, 0x0069CDD1);  // 0069CDCC call 0x00191A30
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0069CDD1 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0069CDD3 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0069CE28;  // 0069CDD8 jz 0x0069CE28
    c.ecx = R32(0x921F94u);  // 0069CDDA mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x4u);  // 0069CDE0 mov edx, [ecx+0x04]
    Push(c, c.edx);  // 0069CDE3 push edx
    CallAt(c, 0x0011DB20, 0x0069CDE9);  // 0069CDE4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0069CDE9 add esp, 0x04
    if (c.eax == 0) {  // 0069CDEE jnz 0x0069CDF5
        c.eax = 0x922E94u;  // 0069CDF0 mov eax, 0x922E94
    }
    c.ecx = c.esp + 0x18u;  // 0069CDF5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0069CDF9 push ecx
    c.ecx = c.eax + 0xCu;  // 0069CDFA lea ecx, [eax+0x0C]
    CallAt(c, 0x0011CDA0, 0x0069CE02);  // 0069CDFD call 0x0011CDA0
    Push(c, 0x816A4Cu);  // 0069CE02 push 0x816A4C
    Push(c, c.eax);  // 0069CE07 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0069CE08 mov dword ptr [esp+0x2C], 0x00
    W32(c.esp + 0x18u, 0x1u);  // 0069CE10 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D7C0, 0x0069CE1D);  // 0069CE18 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0069CE1D add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0069CE28;  // 0069CE22 jz 0x0069CE28
    SetLow8(c.ebx, 0x1u);  // 0069CE24 mov bl, 0x01
    goto loc_0069CE2A;  // 0069CE26 jmp 0x0069CE2A
loc_0069CE28:
    SetLow8(c.ebx, 0u);  // 0069CE28 xor bl, bl
loc_0069CE2A:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x24u, c.edi);  // 0069CE2F mov [esp+0x24], edi
    if ((ua & ub) != 0) {  // 0069CE33 jz 0x0069CE3E
        c.ecx = c.esp + 0x18u;  // 0069CE35 lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x0069CE3E);  // 0069CE39 call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 0069CE40 jz 0x0069CF11
        ua = c.esi; ub = 0x1u;
        c.ecx = c.esp + 0x10u;  // 0069CE49 lea ecx, [esp+0x10]
        if (ua == ub) {  // 0069CE4D jnz 0x0069CE7C
            Push(c, 0x816A34u);  // 0069CE4F push 0x816A34
            CallAt(c, 0x0011EB50, 0x0069CE59);  // 0069CE54 call 0x0011EB50
            c.eax = R32(c.esp + 0x2Cu);  // 0069CE59 mov eax, [esp+0x2C]
            Push(c, 0x0u);  // 0069CE5D push 0x00
            Push(c, 0x0u);  // 0069CE5F push 0x00
            Push(c, 0x0u);  // 0069CE61 push 0x00
            c.edx = c.esp + 0x1Cu;  // 0069CE63 lea edx, [esp+0x1C]
            Push(c, c.edx);  // 0069CE67 push edx
            Push(c, c.eax);  // 0069CE68 push eax
            W32(c.esp + 0x38u, c.esi);  // 0069CE69 mov [esp+0x38], esi
            CallAt(c, R32(0x9221DCu), 0x0069CE73);  // 0069CE6D call [0x009221DC]
            c.ecx = c.esp + 0x24u;  // 0069CE73 lea ecx, [esp+0x24]
            goto loc_0069CFE9;  // 0069CE77 jmp 0x0069CFE9
        }
        if (c.esi == 0x2u) {  // 0069CE7F jnz 0x0069CEAE
            Push(c, 0x816A1Cu);  // 0069CE81 push 0x816A1C
            CallAt(c, 0x0011EB50, 0x0069CE8B);  // 0069CE86 call 0x0011EB50
            c.edx = R32(c.esp + 0x2Cu);  // 0069CE8B mov edx, [esp+0x2C]
            Push(c, 0x0u);  // 0069CE8F push 0x00
            Push(c, 0x0u);  // 0069CE91 push 0x00
            Push(c, 0x0u);  // 0069CE93 push 0x00
            c.ecx = c.esp + 0x1Cu;  // 0069CE95 lea ecx, [esp+0x1C]
            Push(c, c.ecx);  // 0069CE99 push ecx
            Push(c, c.edx);  // 0069CE9A push edx
            W32(c.esp + 0x38u, c.esi);  // 0069CE9B mov [esp+0x38], esi
            CallAt(c, R32(0x9221DCu), 0x0069CEA5);  // 0069CE9F call [0x009221DC]
            c.ecx = c.esp + 0x24u;  // 0069CEA5 lea ecx, [esp+0x24]
            goto loc_0069CFE9;  // 0069CEA9 jmp 0x0069CFE9
        }
        if (c.esi == 0x3u) {  // 0069CEB1 jnz 0x0069CEE0
            Push(c, 0x816A04u);  // 0069CEB3 push 0x816A04
            CallAt(c, 0x0011EB50, 0x0069CEBD);  // 0069CEB8 call 0x0011EB50
            c.ecx = R32(c.esp + 0x2Cu);  // 0069CEBD mov ecx, [esp+0x2C]
            Push(c, 0x0u);  // 0069CEC1 push 0x00
            Push(c, 0x0u);  // 0069CEC3 push 0x00
            Push(c, 0x0u);  // 0069CEC5 push 0x00
            c.eax = c.esp + 0x1Cu;  // 0069CEC7 lea eax, [esp+0x1C]
            Push(c, c.eax);  // 0069CECB push eax
            Push(c, c.ecx);  // 0069CECC push ecx
            W32(c.esp + 0x38u, c.esi);  // 0069CECD mov [esp+0x38], esi
            CallAt(c, R32(0x9221DCu), 0x0069CED7);  // 0069CED1 call [0x009221DC]
            c.ecx = c.esp + 0x24u;  // 0069CED7 lea ecx, [esp+0x24]
            goto loc_0069CFE9;  // 0069CEDB jmp 0x0069CFE9
        }
        Push(c, 0x8169ECu);  // 0069CEE0 push 0x8169EC
        CallAt(c, 0x0011EB50, 0x0069CEEA);  // 0069CEE5 call 0x0011EB50
        c.eax = R32(c.esp + 0x2Cu);  // 0069CEEA mov eax, [esp+0x2C]
        Push(c, 0x0u);  // 0069CEEE push 0x00
        Push(c, 0x0u);  // 0069CEF0 push 0x00
        Push(c, 0x0u);  // 0069CEF2 push 0x00
        c.edx = c.esp + 0x1Cu;  // 0069CEF4 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0069CEF8 push edx
        Push(c, c.eax);  // 0069CEF9 push eax
        W32(c.esp + 0x38u, 0x4u);  // 0069CEFA mov dword ptr [esp+0x38], 0x04
        CallAt(c, R32(0x9221DCu), 0x0069CF08);  // 0069CF02 call [0x009221DC]
        c.ecx = c.esp + 0x24u;  // 0069CF08 lea ecx, [esp+0x24]
        goto loc_0069CFE9;  // 0069CF0C jmp 0x0069CFE9
    }
    if (c.esi == 0x1u) {  // 0069CF14 jnz 0x0069CF4B
        Push(c, 0x816A34u);  // 0069CF16 push 0x816A34
        c.ecx = c.esp + 0x14u;  // 0069CF1B lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0069CF24);  // 0069CF1F call 0x0011EB50
        c.edx = R32(c.esp + 0x2Cu);  // 0069CF24 mov edx, [esp+0x2C]
        Push(c, 0x0u);  // 0069CF28 push 0x00
        Push(c, 0x0u);  // 0069CF2A push 0x00
        Push(c, 0x0u);  // 0069CF2C push 0x00
        c.ecx = c.esp + 0x1Cu;  // 0069CF2E lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0069CF32 push ecx
        Push(c, c.edx);  // 0069CF33 push edx
        W32(c.esp + 0x38u, 0x5u);  // 0069CF34 mov dword ptr [esp+0x38], 0x05
        CallAt(c, R32(0x9221DCu), 0x0069CF42);  // 0069CF3C call [0x009221DC]
        c.ecx = c.esp + 0x24u;  // 0069CF42 lea ecx, [esp+0x24]
        goto loc_0069CFE9;  // 0069CF46 jmp 0x0069CFE9
    }
    if (c.esi == 0x2u) {  // 0069CF4E jnz 0x0069CF82
        Push(c, 0x816A1Cu);  // 0069CF50 push 0x816A1C
        c.ecx = c.esp + 0x14u;  // 0069CF55 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0069CF5E);  // 0069CF59 call 0x0011EB50
        c.ecx = R32(c.esp + 0x2Cu);  // 0069CF5E mov ecx, [esp+0x2C]
        Push(c, 0x0u);  // 0069CF62 push 0x00
        Push(c, 0x0u);  // 0069CF64 push 0x00
        Push(c, 0x0u);  // 0069CF66 push 0x00
        c.eax = c.esp + 0x1Cu;  // 0069CF68 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0069CF6C push eax
        Push(c, c.ecx);  // 0069CF6D push ecx
        W32(c.esp + 0x38u, 0x6u);  // 0069CF6E mov dword ptr [esp+0x38], 0x06
        CallAt(c, R32(0x9221DCu), 0x0069CF7C);  // 0069CF76 call [0x009221DC]
        c.ecx = c.esp + 0x24u;  // 0069CF7C lea ecx, [esp+0x24]
        goto loc_0069CFE9;  // 0069CF80 jmp 0x0069CFE9
    }
    if (c.esi == 0x3u) {  // 0069CF85 jnz 0x0069CFB9
        Push(c, 0x816A04u);  // 0069CF87 push 0x816A04
        c.ecx = c.esp + 0x14u;  // 0069CF8C lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0069CF95);  // 0069CF90 call 0x0011EB50
        c.eax = R32(c.esp + 0x2Cu);  // 0069CF95 mov eax, [esp+0x2C]
        Push(c, 0x0u);  // 0069CF99 push 0x00
        Push(c, 0x0u);  // 0069CF9B push 0x00
        Push(c, 0x0u);  // 0069CF9D push 0x00
        c.edx = c.esp + 0x1Cu;  // 0069CF9F lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0069CFA3 push edx
        Push(c, c.eax);  // 0069CFA4 push eax
        W32(c.esp + 0x38u, 0x7u);  // 0069CFA5 mov dword ptr [esp+0x38], 0x07
        CallAt(c, R32(0x9221DCu), 0x0069CFB3);  // 0069CFAD call [0x009221DC]
        c.ecx = c.esp + 0x24u;  // 0069CFB3 lea ecx, [esp+0x24]
        goto loc_0069CFE9;  // 0069CFB7 jmp 0x0069CFE9
    }
    Push(c, 0x8169ECu);  // 0069CFB9 push 0x8169EC
    c.ecx = c.esp + 0x18u;  // 0069CFBE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069CFC7);  // 0069CFC2 call 0x0011EB50
    c.edx = R32(c.esp + 0x2Cu);  // 0069CFC7 mov edx, [esp+0x2C]
    Push(c, 0x0u);  // 0069CFCB push 0x00
    Push(c, 0x0u);  // 0069CFCD push 0x00
    Push(c, 0x0u);  // 0069CFCF push 0x00
    c.ecx = c.esp + 0x20u;  // 0069CFD1 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0069CFD5 push ecx
    Push(c, c.edx);  // 0069CFD6 push edx
    W32(c.esp + 0x38u, 0x8u);  // 0069CFD7 mov dword ptr [esp+0x38], 0x08
    CallAt(c, R32(0x9221DCu), 0x0069CFE5);  // 0069CFDF call [0x009221DC]
    c.ecx = c.esp + 0x28u;  // 0069CFE5 lea ecx, [esp+0x28]
loc_0069CFE9:
    c.esp = c.esp + 0x14u;  // 0069CFE9 add esp, 0x14
    W32(c.esp + 0x24u, c.edi);  // 0069CFEC mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0069CFF5);  // 0069CFF0 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0069CFF5 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0069CFF9 pop edi
    c.esi = Pop(c);  // 0069CFFA pop esi
    W32(c.fs_base, c.ecx);  // 0069CFFB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069D002 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0069D003 add esp, 0x1C
    return Ret(c);  // 0069D006 ret
}

// BroLvl_omaha_beach_BeachScaredDude (0069E260): calls Scr_GetEntArray ("beach_scared_dude"), DynArray_Resize ("script_model"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn, DynArray_Resize, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_SetTargetname ("wounded_drone"), the script interface's GScr_SetModel ("c_1stInffall_Multi_2E"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets the level object's byte +0x68; in an SEH frame, its script strings released
void BroLvl_omaha_beach_BeachScaredDude(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069E260 push 0xFFFFFFFF
    Push(c, 0x35C46Eu);  // 0069E262 push 0x35C46E
    c.eax = R32(c.fs_base);  // 0069E267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069E26D push eax
    W32(c.fs_base, c.esp);  // 0069E26E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0069E275 sub esp, 0x40
    Push(c, c.ebx);  // 0069E278 push ebx
    Push(c, c.ebp);  // 0069E279 push ebp
    c.ebx = 0u;  // 0069E27A xor ebx, ebx
    Push(c, c.esi);  // 0069E27C push esi
    Push(c, c.edi);  // 0069E27D push edi
    W32(c.esp + 0x20u, c.ebx);  // 0069E27E mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0069E282 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0069E286 mov [esp+0x28], ebx
    Push(c, 0x816B48u);  // 0069E28A push 0x816B48
    c.ecx = c.esp + 0x14u;  // 0069E28F lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 0069E293 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x0069E29C);  // 0069E297 call 0x0011EB50
    Push(c, c.ebx);  // 0069E29C push ebx
    c.ecx = c.esp + 0x24u;  // 0069E29D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069E2A1 push ecx
    c.eax = 0xD786B4Cu;  // 0069E2A2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0069E2A7 push eax
    c.edx = c.esp + 0x1Cu;  // 0069E2A8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069E2AC push edx
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 0069E2AD mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011F5D0, 0x0069E2B7);  // 0069E2B2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069E2B7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0069E2BA lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0069E2BE mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x0069E2C7);  // 0069E2C2 call 0x0011D640
    c.edx = R32(c.esp + 0x28u);  // 0069E2C7 mov edx, [esp+0x28]
    c.eax = 0u;  // 0069E2CB xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0069E2CF setnle al
    if (c.eax == c.ebx) goto loc_0069E46F;  // 0069E2D4 jz 0x0069E46F
    c.edi = 0x1u;  // 0069E2DA mov edi, 0x01
loc_0069E2E0:
    Push(c, 0x83AB98u);  // 0069E2E0 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0069E2E5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069E2EE);  // 0069E2E9 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 0069E2EE mov eax, [esp+0x28]
    c.ebp = c.edi - 0x1u;  // 0069E2F2 lea ebp, [edi-0x01]
    ua = c.ebp; ub = c.eax;
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 0069E2F7 mov byte ptr [esp+0x58], 0x02
    if (ua < ub) {  // 0069E2FC jnb 0x0069E306
        c.eax = R32(c.esp + 0x20u);  // 0069E2FE mov eax, [esp+0x20]
        c.eax = c.eax + c.ebx;  // 0069E302 add eax, ebx
        goto loc_0069E31B;  // 0069E304 jmp 0x0069E31B
    }
    c.ecx = c.edi + 0x3u;  // 0069E306 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0069E309 push ecx
    Push(c, c.edi);  // 0069E30A push edi
    c.ecx = c.esp + 0x28u;  // 0069E30B lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0069E314);  // 0069E30F call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0069E314 mov edx, [esp+0x20]
    c.eax = c.ebx + c.edx * 1;  // 0069E318 lea eax, [ebx+edx*1]
loc_0069E31B:
    c.eax = R32(c.eax);  // 0069E31B mov eax, [eax]
    Push(c, c.eax);  // 0069E31D push eax
    c.ecx = c.esp + 0x3Cu;  // 0069E31E lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0069E322 push ecx
    CallAt(c, R32(0x922B20u), 0x0069E329);  // 0069E323 call [0x00922B20]
    c.edx = R32(c.eax);  // 0069E329 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0069E32B mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0069E32F mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0069E332 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069E336 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0069E339 push 0x00
    c.eax = c.esp + 0x38u;  // 0069E33B lea eax, [esp+0x38]
    Push(c, c.eax);  // 0069E33F push eax
    c.ecx = c.esp + 0x20u;  // 0069E340 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0069E344 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0069E345 mov [esp+0x48], edx
    CallAt(c, R32(0x9222F0u), 0x0069E34F);  // 0069E349 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0069E34F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069E352 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0069E356 mov esi, eax
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0069E358 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0069E362);  // 0069E35D call 0x0011D640
    if (c.ebp < R32(c.esp + 0x28u)) {  // 0069E366 jnb 0x0069E371
        c.edx = R32(c.esp + 0x20u);  // 0069E368 mov edx, [esp+0x20]
        c.eax = c.ebx + c.edx * 1;  // 0069E36C lea eax, [ebx+edx*1]
        goto loc_0069E386;  // 0069E36F jmp 0x0069E386
    }
    c.eax = c.edi + 0x3u;  // 0069E371 lea eax, [edi+0x03]
    Push(c, c.eax);  // 0069E374 push eax
    Push(c, c.edi);  // 0069E375 push edi
    c.ecx = c.esp + 0x28u;  // 0069E376 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0069E37F);  // 0069E37A call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 0069E37F mov ecx, [esp+0x20]
    c.eax = c.ebx + c.ecx * 1;  // 0069E383 lea eax, [ebx+ecx*1]
loc_0069E386:
    c.edx = R32(c.eax);  // 0069E386 mov edx, [eax]
    Push(c, c.edx);  // 0069E388 push edx
    c.eax = c.esp + 0x48u;  // 0069E389 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0069E38D push eax
    CallAt(c, R32(0x922BA0u), 0x0069E394);  // 0069E38E call [0x00922BA0]
    c.edx = R32(c.eax);  // 0069E394 mov edx, [eax]
    Push(c, c.ecx);  // 0069E396 push ecx
    c.ecx = c.esp;  // 0069E397 mov ecx, esp
    W32(c.ecx, c.edx);  // 0069E399 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0069E39B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0069E39E mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0069E3A1 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0069E3A4 push esi
    W32(c.ecx + 0x8u, c.eax);  // 0069E3A5 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0069E3AE);  // 0069E3A8 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0069E3AE add esp, 0x10
    Push(c, 0x7F8270u);  // 0069E3B1 push 0x7F8270
    c.ecx = c.esp + 0x18u;  // 0069E3B6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069E3BF);  // 0069E3BA call 0x0011EB50
    Push(c, c.ecx);  // 0069E3BF push ecx
    c.edx = c.esp + 0x18u;  // 0069E3C0 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0069E3C4 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0069E3C6 mov [esp+0x20], esp
    Push(c, c.edx);  // 0069E3CA push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 0069E3CB mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011D5E0, 0x0069E3D5);  // 0069E3D0 call 0x0011D5E0
    Push(c, c.esi);  // 0069E3D5 push esi
    CallAt(c, R32(0x922B54u), 0x0069E3DC);  // 0069E3D6 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0069E3DC add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0069E3DF lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0069E3E3 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0069E3ED);  // 0069E3E8 call 0x0011D640
    Push(c, 0x816B30u);  // 0069E3ED push 0x816B30
    c.ecx = c.esp + 0x1Cu;  // 0069E3F2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069E3FB);  // 0069E3F6 call 0x0011EB50
    Push(c, 0x0u);  // 0069E3FB push 0x00
    c.eax = c.esp + 0x1Cu;  // 0069E3FD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0069E401 push eax
    Push(c, c.esi);  // 0069E402 push esi
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0069E403 mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x922548u), 0x0069E40E);  // 0069E408 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0069E40E add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0069E411 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0069E415 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0069E41F);  // 0069E41A call 0x0011D640
    Push(c, 0xCu);  // 0069E41F push 0x0C
    CallAt(c, R32(0x922928u), 0x0069E427);  // 0069E421 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069E427 add esp, 0x04
    if (c.eax != 0) {  // 0069E42C jz 0x0069E440
        W32(c.eax, 0x7F5BA0u);  // 0069E42E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x694C00u);  // 0069E434 mov dword ptr [eax+0x04], 0x694C00
        W32(c.eax + 0x8u, c.esi);  // 0069E43B mov [eax+0x08], esi
        goto loc_0069E442;  // 0069E43E jmp 0x0069E442
    }
    c.eax = 0u;  // 0069E440 xor eax, eax
loc_0069E442:
    Push(c, 0x0u);  // 0069E442 push 0x00
    Push(c, c.eax);  // 0069E444 push eax
    Push(c, c.esi);  // 0069E445 push esi
    Push(c, 0x0u);  // 0069E446 push 0x00
    Push(c, 0x0u);  // 0069E448 push 0x00
    Push(c, 0x0u);  // 0069E44A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0069E452);  // 0069E44C call [0x0092216C]
    c.edx = R32(c.esp + 0x40u);  // 0069E452 mov edx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0069E456 add esp, 0x18
    c.edi = c.edi + 1u;  // 0069E459 inc edi
    c.eax = 0u;  // 0069E45A xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0069E45C add ebx, 0x04
    c.ecx = c.edi - 0x1u;  // 0069E45F lea ecx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 0069E464 setl al
    if (c.eax != 0) goto loc_0069E2E0;  // 0069E469 jnz 0x0069E2E0
loc_0069E46F:
    c.eax = R32(c.esp + 0x20u);  // 0069E46F mov eax, [esp+0x20]
    ua = c.eax;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0069E475 mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != 0) {  // 0069E47D jz 0x0069E488
        Push(c, c.eax);  // 0069E47F push eax
        CallAt(c, 0x002F5E10, 0x0069E485);  // 0069E480 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069E485 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 0069E488 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 0069E48C pop edi
    c.esi = Pop(c);  // 0069E48D pop esi
    c.ebp = Pop(c);  // 0069E48E pop ebp
    W32(c.fs_base, c.ecx);  // 0069E48F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069E496 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0069E497 add esp, 0x4C
    return Ret(c);  // 0069E49A ret
}

// BroLvl_omaha_beach_BeachWounded (0069E4A0): calls Scr_GetEntArray ("beach_wounded"), DynArray_Resize ("script_model"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn, DynArray_Resize, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_SetTargetname ("wounded_drone"), the script interface's GScr_SetModel ("c_1stInffall_Multi_2E"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's GScr_Delete, Scr_Free; sets the level object's byte +0x68; in an SEH frame, its script strings released
void BroLvl_omaha_beach_BeachWounded(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069E4A0 push 0xFFFFFFFF
    Push(c, 0x35C4A0u);  // 0069E4A2 push 0x35C4A0
    c.eax = R32(c.fs_base);  // 0069E4A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069E4AD push eax
    W32(c.fs_base, c.esp);  // 0069E4AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0069E4B5 sub esp, 0x40
    Push(c, c.ebx);  // 0069E4B8 push ebx
    Push(c, c.ebp);  // 0069E4B9 push ebp
    c.ebp = 0u;  // 0069E4BA xor ebp, ebp
    Push(c, c.esi);  // 0069E4BC push esi
    Push(c, c.edi);  // 0069E4BD push edi
    W32(c.esp + 0x20u, c.ebp);  // 0069E4BE mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 0069E4C2 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0069E4C6 mov [esp+0x28], ebp
    Push(c, 0x816B5Cu);  // 0069E4CA push 0x816B5C
    c.ecx = c.esp + 0x14u;  // 0069E4CF lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebp);  // 0069E4D3 mov [esp+0x5C], ebp
    CallAt(c, 0x0011EB50, 0x0069E4DC);  // 0069E4D7 call 0x0011EB50
    Push(c, c.ebp);  // 0069E4DC push ebp
    c.ecx = c.esp + 0x24u;  // 0069E4DD lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069E4E1 push ecx
    c.eax = 0xD786B4Cu;  // 0069E4E2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0069E4E7 push eax
    c.edx = c.esp + 0x1Cu;  // 0069E4E8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069E4EC push edx
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 0069E4ED mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011F5D0, 0x0069E4F7);  // 0069E4F2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069E4F7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0069E4FA lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0069E4FE mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0069E508);  // 0069E503 call 0x0011D640
    c.edx = R32(c.esp + 0x28u);  // 0069E508 mov edx, [esp+0x28]
    c.eax = 0u;  // 0069E50C xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 0069E510 setnle al
    if (c.eax == c.ebp) goto loc_0069E6E0;  // 0069E515 jz 0x0069E6E0
    c.edi = 0x1u;  // 0069E51B mov edi, 0x01
loc_0069E520:
    Push(c, 0x83AB98u);  // 0069E520 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0069E525 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069E52E);  // 0069E529 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 0069E52E mov eax, [esp+0x28]
    c.ebx = c.edi - 0x1u;  // 0069E532 lea ebx, [edi-0x01]
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 0069E537 mov byte ptr [esp+0x58], 0x02
    if (ua < ub) {  // 0069E53C jnb 0x0069E546
        c.eax = R32(c.esp + 0x20u);  // 0069E53E mov eax, [esp+0x20]
        c.eax = c.eax + c.ebp;  // 0069E542 add eax, ebp
        goto loc_0069E55B;  // 0069E544 jmp 0x0069E55B
    }
    c.ecx = c.edi + 0x3u;  // 0069E546 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0069E549 push ecx
    Push(c, c.edi);  // 0069E54A push edi
    c.ecx = c.esp + 0x28u;  // 0069E54B lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0069E554);  // 0069E54F call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0069E554 mov edx, [esp+0x20]
    c.eax = c.edx + c.ebp * 1;  // 0069E558 lea eax, [edx+ebp*1]
loc_0069E55B:
    c.eax = R32(c.eax);  // 0069E55B mov eax, [eax]
    Push(c, c.eax);  // 0069E55D push eax
    c.ecx = c.esp + 0x3Cu;  // 0069E55E lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0069E562 push ecx
    CallAt(c, R32(0x922B20u), 0x0069E569);  // 0069E563 call [0x00922B20]
    c.edx = R32(c.eax);  // 0069E569 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0069E56B mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0069E56F mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0069E572 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069E576 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0069E579 push 0x00
    c.eax = c.esp + 0x38u;  // 0069E57B lea eax, [esp+0x38]
    Push(c, c.eax);  // 0069E57F push eax
    c.ecx = c.esp + 0x20u;  // 0069E580 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0069E584 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0069E585 mov [esp+0x48], edx
    CallAt(c, R32(0x9222F0u), 0x0069E58F);  // 0069E589 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0069E58F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069E592 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0069E596 mov esi, eax
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0069E598 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0069E5A2);  // 0069E59D call 0x0011D640
    if (c.ebx < R32(c.esp + 0x28u)) {  // 0069E5A6 jnb 0x0069E5B1
        c.edx = R32(c.esp + 0x20u);  // 0069E5A8 mov edx, [esp+0x20]
        c.eax = c.edx + c.ebp * 1;  // 0069E5AC lea eax, [edx+ebp*1]
        goto loc_0069E5C6;  // 0069E5AF jmp 0x0069E5C6
    }
    c.eax = c.edi + 0x3u;  // 0069E5B1 lea eax, [edi+0x03]
    Push(c, c.eax);  // 0069E5B4 push eax
    Push(c, c.edi);  // 0069E5B5 push edi
    c.ecx = c.esp + 0x28u;  // 0069E5B6 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0069E5BF);  // 0069E5BA call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 0069E5BF mov ecx, [esp+0x20]
    c.eax = c.ecx + c.ebp * 1;  // 0069E5C3 lea eax, [ecx+ebp*1]
loc_0069E5C6:
    c.edx = R32(c.eax);  // 0069E5C6 mov edx, [eax]
    Push(c, c.edx);  // 0069E5C8 push edx
    c.eax = c.esp + 0x48u;  // 0069E5C9 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0069E5CD push eax
    CallAt(c, R32(0x922BA0u), 0x0069E5D4);  // 0069E5CE call [0x00922BA0]
    c.edx = R32(c.eax);  // 0069E5D4 mov edx, [eax]
    Push(c, c.ecx);  // 0069E5D6 push ecx
    c.ecx = c.esp;  // 0069E5D7 mov ecx, esp
    W32(c.ecx, c.edx);  // 0069E5D9 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0069E5DB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0069E5DE mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0069E5E1 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0069E5E4 push esi
    W32(c.ecx + 0x8u, c.eax);  // 0069E5E5 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0069E5EE);  // 0069E5E8 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0069E5EE add esp, 0x10
    Push(c, 0x7F8270u);  // 0069E5F1 push 0x7F8270
    c.ecx = c.esp + 0x18u;  // 0069E5F6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069E5FF);  // 0069E5FA call 0x0011EB50
    Push(c, c.ecx);  // 0069E5FF push ecx
    c.edx = c.esp + 0x18u;  // 0069E600 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0069E604 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0069E606 mov [esp+0x20], esp
    Push(c, c.edx);  // 0069E60A push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 0069E60B mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011D5E0, 0x0069E615);  // 0069E610 call 0x0011D5E0
    Push(c, c.esi);  // 0069E615 push esi
    CallAt(c, R32(0x922B54u), 0x0069E61C);  // 0069E616 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0069E61C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0069E61F lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0069E623 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0069E62D);  // 0069E628 call 0x0011D640
    Push(c, 0x816B30u);  // 0069E62D push 0x816B30
    c.ecx = c.esp + 0x1Cu;  // 0069E632 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069E63B);  // 0069E636 call 0x0011EB50
    Push(c, 0x0u);  // 0069E63B push 0x00
    c.eax = c.esp + 0x1Cu;  // 0069E63D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0069E641 push eax
    Push(c, c.esi);  // 0069E642 push esi
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0069E643 mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x922548u), 0x0069E64E);  // 0069E648 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0069E64E add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0069E651 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0069E655 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0069E65F);  // 0069E65A call 0x0011D640
    Push(c, 0xCu);  // 0069E65F push 0x0C
    CallAt(c, R32(0x922928u), 0x0069E667);  // 0069E661 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069E667 add esp, 0x04
    if (c.eax != 0) {  // 0069E66C jz 0x0069E680
        W32(c.eax, 0x7F5BA0u);  // 0069E66E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69A110u);  // 0069E674 mov dword ptr [eax+0x04], 0x69A110
        W32(c.eax + 0x8u, c.esi);  // 0069E67B mov [eax+0x08], esi
        goto loc_0069E682;  // 0069E67E jmp 0x0069E682
    }
    c.eax = 0u;  // 0069E680 xor eax, eax
loc_0069E682:
    Push(c, 0x0u);  // 0069E682 push 0x00
    Push(c, c.eax);  // 0069E684 push eax
    Push(c, c.esi);  // 0069E685 push esi
    Push(c, 0x0u);  // 0069E686 push 0x00
    Push(c, 0x0u);  // 0069E688 push 0x00
    Push(c, 0x0u);  // 0069E68A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0069E692);  // 0069E68C call [0x0092216C]
    c.eax = R32(c.esp + 0x40u);  // 0069E692 mov eax, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0069E696 add esp, 0x18
    if (c.ebx < c.eax) {  // 0069E69B jnb 0x0069E6A6
        c.ecx = R32(c.esp + 0x20u);  // 0069E69D mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 0069E6A1 lea eax, [ecx+ebp*1]
        goto loc_0069E6BA;  // 0069E6A4 jmp 0x0069E6BA
    }
    c.edx = c.edi + 0x3u;  // 0069E6A6 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0069E6A9 push edx
    Push(c, c.edi);  // 0069E6AA push edi
    c.ecx = c.esp + 0x28u;  // 0069E6AB lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0069E6B4);  // 0069E6AF call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 0069E6B4 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 0069E6B8 add eax, ebp
loc_0069E6BA:
    c.eax = R32(c.eax);  // 0069E6BA mov eax, [eax]
    Push(c, c.eax);  // 0069E6BC push eax
    CallAt(c, R32(0x922540u), 0x0069E6C3);  // 0069E6BD call [0x00922540]
    c.edx = R32(c.esp + 0x2Cu);  // 0069E6C3 mov edx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0069E6C7 add esp, 0x04
    c.edi = c.edi + 1u;  // 0069E6CA inc edi
    c.eax = 0u;  // 0069E6CB xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0069E6CD add ebp, 0x04
    c.ecx = c.edi - 0x1u;  // 0069E6D0 lea ecx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 0069E6D5 setl al
    if (c.eax != 0) goto loc_0069E520;  // 0069E6DA jnz 0x0069E520
loc_0069E6E0:
    c.eax = R32(c.esp + 0x20u);  // 0069E6E0 mov eax, [esp+0x20]
    ua = c.eax;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0069E6E6 mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != 0) {  // 0069E6EE jz 0x0069E6F9
        Push(c, c.eax);  // 0069E6F0 push eax
        CallAt(c, 0x002F5E10, 0x0069E6F6);  // 0069E6F1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069E6F6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 0069E6F9 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 0069E6FD pop edi
    c.esi = Pop(c);  // 0069E6FE pop esi
    c.ebp = Pop(c);  // 0069E6FF pop ebp
    W32(c.fs_base, c.ecx);  // 0069E700 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069E707 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0069E708 add esp, 0x4C
    return Ret(c);  // 0069E70B ret
}

// Bro_omaha_beach__MortarPain_1 (006A1380): calls DynArray_Resize, Scr_HashName ("omaha_beach::MortarPain_1"), the script interface's GScr_GetEntVar, DynArray_Resize, Scr_HashName ("omaha_beach::MortarPain_1"), the script interface's GScr_GetEntVar, DynArray_Resize, the script interface's GScr_ClearAnim, DynArray_Resize, the script interface's GScr_ClearAnim, DynArray_Resize, Scr_HashName ("end_mortar"), the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrActor_SetInt_7e8 (notify hashes 0xCE270885, 0x3E4CCCCD)
void Bro_omaha_beach__MortarPain_1(X86Context& c) {
    Push(c, c.ecx);  // 006A1380 push ecx
    Push(c, c.ebx);  // 006A1381 push ebx
    Push(c, c.esi);  // 006A1382 push esi
    c.esi = R32(0x921F94u);  // 006A1383 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A1389 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A138F add esi, 0x8A4
    c.ebx = 0x1u;  // 006A1395 mov ebx, 0x01
    if (c.eax <= c.ebx) {  // 006A139C jnbe 0x006A13A9
        Push(c, 0x5u);  // 006A139E push 0x05
        Push(c, 0x2u);  // 006A13A0 push 0x02
        c.ecx = c.esi;  // 006A13A2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A13A9);  // 006A13A4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A13A9 mov esi, [esi]
    c.eax = c.esp + 0x8u;  // 006A13AB lea eax, [esp+0x08]
    Push(c, 0x816F24u);  // 006A13AF push 0x816F24
    Push(c, c.eax);  // 006A13B4 push eax
    c.esi = c.esi + 0x4u;  // 006A13B5 add esi, 0x04
    CallAt(c, 0x0011D890, 0x006A13BD);  // 006A13B8 call 0x0011D890
    c.eax = R32(c.eax);  // 006A13BD mov eax, [eax]
    c.ecx = R32(c.esi);  // 006A13BF mov ecx, [esi]
    Push(c, c.eax);  // 006A13C1 push eax
    Push(c, 0xCE270885u);  // 006A13C2 push 0xCE270885
    Push(c, c.ecx);  // 006A13C7 push ecx
    CallAt(c, R32(0x9221C0u), 0x006A13CE);  // 006A13C8 call [0x009221C0]
    c.esi = R32(0x921F94u);  // 006A13CE mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A13D4 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A13DA add esi, 0x8A4
    c.esp = c.esp + 0x14u;  // 006A13E0 add esp, 0x14
    if (c.eax <= 0x2u) {  // 006A13E6 jnbe 0x006A13F3
        Push(c, 0x6u);  // 006A13E8 push 0x06
        Push(c, 0x3u);  // 006A13EA push 0x03
        c.ecx = c.esi;  // 006A13EC mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A13F3);  // 006A13EE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A13F3 mov esi, [esi]
    c.edx = c.esp + 0x8u;  // 006A13F5 lea edx, [esp+0x08]
    Push(c, 0x816F24u);  // 006A13F9 push 0x816F24
    Push(c, c.edx);  // 006A13FE push edx
    c.esi = c.esi + 0x8u;  // 006A13FF add esi, 0x08
    CallAt(c, 0x0011D890, 0x006A1407);  // 006A1402 call 0x0011D890
    c.eax = R32(c.eax);  // 006A1407 mov eax, [eax]
    Push(c, c.eax);  // 006A1409 push eax
    c.eax = R32(c.esi);  // 006A140A mov eax, [esi]
    Push(c, 0xCE270885u);  // 006A140C push 0xCE270885
    Push(c, c.eax);  // 006A1411 push eax
    CallAt(c, R32(0x9221C0u), 0x006A1418);  // 006A1412 call [0x009221C0]
    c.esi = R32(0x921F94u);  // 006A1418 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A141E mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A1424 add esi, 0x8A4
    c.esp = c.esp + 0x14u;  // 006A142A add esp, 0x14
    if (c.eax <= c.ebx) {  // 006A142F jnbe 0x006A143C
        Push(c, 0x5u);  // 006A1431 push 0x05
        Push(c, 0x2u);  // 006A1433 push 0x02
        c.ecx = c.esi;  // 006A1435 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A143C);  // 006A1437 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A143C mov eax, [esi]
    c.ecx = R32(0x8CF300u);  // 006A143E mov ecx, [0x008CF300]
    c.edx = R32(c.eax + 0x4u);  // 006A1444 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006A1447 add eax, 0x04
    Push(c, 0x3E4CCCCDu);  // 006A144A push 0x3E4CCCCD
    Push(c, c.ecx);  // 006A144F push ecx
    Push(c, c.edx);  // 006A1450 push edx
    CallAt(c, R32(0x9225D4u), 0x006A1457);  // 006A1451 call [0x009225D4]
    c.esi = R32(0x921F94u);  // 006A1457 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A145D mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A1463 add esi, 0x8A4
    c.esp = c.esp + 0xCu;  // 006A1469 add esp, 0x0C
    if (c.eax <= 0x2u) {  // 006A146F jnbe 0x006A147C
        Push(c, 0x6u);  // 006A1471 push 0x06
        Push(c, 0x3u);  // 006A1473 push 0x03
        c.ecx = c.esi;  // 006A1475 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A147C);  // 006A1477 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A147C mov eax, [esi]
    c.ecx = R32(0x8CF300u);  // 006A147E mov ecx, [0x008CF300]
    c.edx = R32(c.eax + 0x8u);  // 006A1484 mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006A1487 add eax, 0x08
    Push(c, 0x3E4CCCCDu);  // 006A148A push 0x3E4CCCCD
    Push(c, c.ecx);  // 006A148F push ecx
    Push(c, c.edx);  // 006A1490 push edx
    CallAt(c, R32(0x9225D4u), 0x006A1497);  // 006A1491 call [0x009225D4]
    c.esi = R32(0x921F94u);  // 006A1497 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA50u);  // 006A149D mov eax, [esi+0xA50]
    c.esi = c.esi + 0xA48u;  // 006A14A3 add esi, 0xA48
    c.esp = c.esp + 0xCu;  // 006A14A9 add esp, 0x0C
    if (c.eax <= c.ebx) {  // 006A14AE jnbe 0x006A14BB
        Push(c, 0x5u);  // 006A14B0 push 0x05
        Push(c, 0x2u);  // 006A14B2 push 0x02
        c.ecx = c.esi;  // 006A14B4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A14BB);  // 006A14B6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A14BB mov esi, [esi]
    c.eax = c.esp + 0x8u;  // 006A14BD lea eax, [esp+0x08]
    Push(c, 0x815DB4u);  // 006A14C1 push 0x815DB4
    Push(c, c.eax);  // 006A14C6 push eax
    c.esi = c.esi + 0x4u;  // 006A14C7 add esi, 0x04
    CallAt(c, 0x0011D890, 0x006A14CF);  // 006A14CA call 0x0011D890
    c.ecx = R32(c.eax);  // 006A14CF mov ecx, [eax]
    c.edx = R32(c.esi);  // 006A14D1 mov edx, [esi]
    Push(c, c.ecx);  // 006A14D3 push ecx
    Push(c, c.edx);  // 006A14D4 push edx
    CallAt(c, R32(0x9221A4u), 0x006A14DB);  // 006A14D5 call [0x009221A4]
    c.esi = R32(0x921F94u);  // 006A14DB mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A14E1 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A14E7 add esi, 0x8A4
    c.esp = c.esp + 0x10u;  // 006A14ED add esp, 0x10
    if (c.eax <= c.ebx) {  // 006A14F2 jnbe 0x006A14FF
        Push(c, 0x5u);  // 006A14F4 push 0x05
        Push(c, 0x2u);  // 006A14F6 push 0x02
        c.ecx = c.esi;  // 006A14F8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A14FF);  // 006A14FA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A14FF mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006A1501 add eax, 0x04
    c.eax = R32(c.eax);  // 006A1504 mov eax, [eax]
    Push(c, 0x0u);  // 006A1506 push 0x00
    Push(c, c.eax);  // 006A1508 push eax
    CallAt(c, R32(0x922D14u), 0x006A150F);  // 006A1509 call [0x00922D14]
    c.esi = R32(0x921F94u);  // 006A150F mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A1515 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A151B add esi, 0x8A4
    c.esp = c.esp + 0x8u;  // 006A1521 add esp, 0x08
    if (c.eax <= 0x2u) {  // 006A1527 jnbe 0x006A1534
        Push(c, 0x6u);  // 006A1529 push 0x06
        Push(c, 0x3u);  // 006A152B push 0x03
        c.ecx = c.esi;  // 006A152D mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A1534);  // 006A152F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A1534 mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 006A1536 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006A1539 add eax, 0x08
    Push(c, 0x0u);  // 006A153C push 0x00
    Push(c, c.ecx);  // 006A153E push ecx
    CallAt(c, R32(0x922D14u), 0x006A1545);  // 006A153F call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 006A1545 add esp, 0x08
    c.esi = Pop(c);  // 006A1548 pop esi
    c.ebx = Pop(c);  // 006A1549 pop ebx
    c.ecx = Pop(c);  // 006A154A pop ecx
    return Ret(c);  // 006A154B ret
}

// Bro_omaha_beach__MortarPain_2 (006A1550): calls DynArray_Resize, Scr_HashName ("omaha_beach::MortarPain_2"), the script interface's GScr_GetEntVar, DynArray_Resize, Scr_HashName ("omaha_beach::MortarPain_2"), the script interface's GScr_GetEntVar, DynArray_Resize, Scr_HashName ("end_mortar"), the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's GScr_ClearAnim, DynArray_Resize, the script interface's GScr_ClearAnim, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrActor_SetInt_7e8 (notify hashes 0xCE270885, 0x3E4CCCCD)
void Bro_omaha_beach__MortarPain_2(X86Context& c) {
    Push(c, c.ecx);  // 006A1550 push ecx
    Push(c, c.esi);  // 006A1551 push esi
    c.esi = R32(0x921F94u);  // 006A1552 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A1558 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A155E add esi, 0x8A4
    if (c.eax <= 0x3u) {  // 006A1567 jnbe 0x006A1574
        Push(c, 0x7u);  // 006A1569 push 0x07
        Push(c, 0x4u);  // 006A156B push 0x04
        c.ecx = c.esi;  // 006A156D mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A1574);  // 006A156F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A1574 mov esi, [esi]
    c.eax = c.esp + 0x4u;  // 006A1576 lea eax, [esp+0x04]
    Push(c, 0x816F40u);  // 006A157A push 0x816F40
    Push(c, c.eax);  // 006A157F push eax
    c.esi = c.esi + 0xCu;  // 006A1580 add esi, 0x0C
    CallAt(c, 0x0011D890, 0x006A1588);  // 006A1583 call 0x0011D890
    c.eax = R32(c.eax);  // 006A1588 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006A158A mov ecx, [esi]
    Push(c, c.eax);  // 006A158C push eax
    Push(c, 0xCE270885u);  // 006A158D push 0xCE270885
    Push(c, c.ecx);  // 006A1592 push ecx
    CallAt(c, R32(0x9221C0u), 0x006A1599);  // 006A1593 call [0x009221C0]
    c.esi = R32(0x921F94u);  // 006A1599 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A159F mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A15A5 add esi, 0x8A4
    c.esp = c.esp + 0x14u;  // 006A15AB add esp, 0x14
    if (c.eax <= 0x4u) {  // 006A15B1 jnbe 0x006A15BE
        Push(c, 0x8u);  // 006A15B3 push 0x08
        Push(c, 0x5u);  // 006A15B5 push 0x05
        c.ecx = c.esi;  // 006A15B7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A15BE);  // 006A15B9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A15BE mov esi, [esi]
    c.edx = c.esp + 0x4u;  // 006A15C0 lea edx, [esp+0x04]
    Push(c, 0x816F40u);  // 006A15C4 push 0x816F40
    Push(c, c.edx);  // 006A15C9 push edx
    c.esi = c.esi + 0x10u;  // 006A15CA add esi, 0x10
    CallAt(c, 0x0011D890, 0x006A15D2);  // 006A15CD call 0x0011D890
    c.eax = R32(c.eax);  // 006A15D2 mov eax, [eax]
    Push(c, c.eax);  // 006A15D4 push eax
    c.eax = R32(c.esi);  // 006A15D5 mov eax, [esi]
    Push(c, 0xCE270885u);  // 006A15D7 push 0xCE270885
    Push(c, c.eax);  // 006A15DC push eax
    CallAt(c, R32(0x9221C0u), 0x006A15E3);  // 006A15DD call [0x009221C0]
    c.esi = R32(0x921F94u);  // 006A15E3 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA50u);  // 006A15E9 mov eax, [esi+0xA50]
    c.esi = c.esi + 0xA48u;  // 006A15EF add esi, 0xA48
    c.esp = c.esp + 0x14u;  // 006A15F5 add esp, 0x14
    if (c.eax <= 0x2u) {  // 006A15FB jnbe 0x006A1608
        Push(c, 0x6u);  // 006A15FD push 0x06
        Push(c, 0x3u);  // 006A15FF push 0x03
        c.ecx = c.esi;  // 006A1601 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A1608);  // 006A1603 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A1608 mov esi, [esi]
    c.ecx = c.esp + 0x4u;  // 006A160A lea ecx, [esp+0x04]
    Push(c, 0x815DB4u);  // 006A160E push 0x815DB4
    Push(c, c.ecx);  // 006A1613 push ecx
    c.esi = c.esi + 0x8u;  // 006A1614 add esi, 0x08
    CallAt(c, 0x0011D890, 0x006A161C);  // 006A1617 call 0x0011D890
    c.edx = R32(c.eax);  // 006A161C mov edx, [eax]
    c.eax = R32(c.esi);  // 006A161E mov eax, [esi]
    Push(c, c.edx);  // 006A1620 push edx
    Push(c, c.eax);  // 006A1621 push eax
    CallAt(c, R32(0x9221A4u), 0x006A1628);  // 006A1622 call [0x009221A4]
    c.esi = R32(0x921F94u);  // 006A1628 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A162E mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A1634 add esi, 0x8A4
    c.esp = c.esp + 0x10u;  // 006A163A add esp, 0x10
    if (c.eax <= 0x3u) {  // 006A1640 jnbe 0x006A164D
        Push(c, 0x7u);  // 006A1642 push 0x07
        Push(c, 0x4u);  // 006A1644 push 0x04
        c.ecx = c.esi;  // 006A1646 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A164D);  // 006A1648 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A164D mov eax, [esi]
    c.ecx = R32(0x8CF300u);  // 006A164F mov ecx, [0x008CF300]
    c.edx = R32(c.eax + 0xCu);  // 006A1655 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 006A1658 add eax, 0x0C
    Push(c, 0x3E4CCCCDu);  // 006A165B push 0x3E4CCCCD
    Push(c, c.ecx);  // 006A1660 push ecx
    Push(c, c.edx);  // 006A1661 push edx
    CallAt(c, R32(0x9225D4u), 0x006A1668);  // 006A1662 call [0x009225D4]
    c.esi = R32(0x921F94u);  // 006A1668 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A166E mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A1674 add esi, 0x8A4
    c.esp = c.esp + 0xCu;  // 006A167A add esp, 0x0C
    if (c.eax <= 0x4u) {  // 006A1680 jnbe 0x006A168D
        Push(c, 0x8u);  // 006A1682 push 0x08
        Push(c, 0x5u);  // 006A1684 push 0x05
        c.ecx = c.esi;  // 006A1686 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A168D);  // 006A1688 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A168D mov eax, [esi]
    c.ecx = R32(0x8CF300u);  // 006A168F mov ecx, [0x008CF300]
    c.edx = R32(c.eax + 0x10u);  // 006A1695 mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 006A1698 add eax, 0x10
    Push(c, 0x3E4CCCCDu);  // 006A169B push 0x3E4CCCCD
    Push(c, c.ecx);  // 006A16A0 push ecx
    Push(c, c.edx);  // 006A16A1 push edx
    CallAt(c, R32(0x9225D4u), 0x006A16A8);  // 006A16A2 call [0x009225D4]
    c.esi = R32(0x921F94u);  // 006A16A8 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A16AE mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A16B4 add esi, 0x8A4
    c.esp = c.esp + 0xCu;  // 006A16BA add esp, 0x0C
    if (c.eax <= 0x3u) {  // 006A16C0 jnbe 0x006A16CD
        Push(c, 0x7u);  // 006A16C2 push 0x07
        Push(c, 0x4u);  // 006A16C4 push 0x04
        c.ecx = c.esi;  // 006A16C6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A16CD);  // 006A16C8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A16CD mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 006A16CF add eax, 0x0C
    c.eax = R32(c.eax);  // 006A16D2 mov eax, [eax]
    Push(c, 0x0u);  // 006A16D4 push 0x00
    Push(c, c.eax);  // 006A16D6 push eax
    CallAt(c, R32(0x922D14u), 0x006A16DD);  // 006A16D7 call [0x00922D14]
    c.esi = R32(0x921F94u);  // 006A16DD mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A16E3 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A16E9 add esi, 0x8A4
    c.esp = c.esp + 0x8u;  // 006A16EF add esp, 0x08
    if (c.eax <= 0x4u) {  // 006A16F5 jnbe 0x006A1702
        Push(c, 0x8u);  // 006A16F7 push 0x08
        Push(c, 0x5u);  // 006A16F9 push 0x05
        c.ecx = c.esi;  // 006A16FB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A1702);  // 006A16FD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A1702 mov eax, [esi]
    c.ecx = R32(c.eax + 0x10u);  // 006A1704 mov ecx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 006A1707 add eax, 0x10
    Push(c, 0x0u);  // 006A170A push 0x00
    Push(c, c.ecx);  // 006A170C push ecx
    CallAt(c, R32(0x922D14u), 0x006A1713);  // 006A170D call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 006A1713 add esp, 0x08
    c.esi = Pop(c);  // 006A1716 pop esi
    c.ecx = Pop(c);  // 006A1717 pop ecx
    return Ret(c);  // 006A1718 ret
}

// Bro_omaha_beach__MortarPain_3 (006A1720): calls DynArray_Resize, Scr_HashName ("omaha_beach::MortarPain_3"), the script interface's GScr_GetEntVar, DynArray_Resize, Scr_HashName ("omaha_beach::MortarPain_3"), the script interface's GScr_GetEntVar, DynArray_Resize, the script interface's GScr_ClearAnim, DynArray_Resize, the script interface's GScr_ClearAnim, DynArray_Resize, Scr_HashName ("end_mortar"), the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrActor_SetInt_7e8 (notify hashes 0xCE270885, 0x3E4CCCCD)
void Bro_omaha_beach__MortarPain_3(X86Context& c) {
    Push(c, c.ecx);  // 006A1720 push ecx
    Push(c, c.esi);  // 006A1721 push esi
    c.esi = R32(0x921F94u);  // 006A1722 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A1728 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A172E add esi, 0x8A4
    if (c.eax <= 0x5u) {  // 006A1737 jnbe 0x006A1744
        Push(c, 0x9u);  // 006A1739 push 0x09
        Push(c, 0x6u);  // 006A173B push 0x06
        c.ecx = c.esi;  // 006A173D mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A1744);  // 006A173F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A1744 mov esi, [esi]
    c.eax = c.esp + 0x4u;  // 006A1746 lea eax, [esp+0x04]
    Push(c, 0x816F5Cu);  // 006A174A push 0x816F5C
    Push(c, c.eax);  // 006A174F push eax
    c.esi = c.esi + 0x14u;  // 006A1750 add esi, 0x14
    CallAt(c, 0x0011D890, 0x006A1758);  // 006A1753 call 0x0011D890
    c.eax = R32(c.eax);  // 006A1758 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006A175A mov ecx, [esi]
    Push(c, c.eax);  // 006A175C push eax
    Push(c, 0xCE270885u);  // 006A175D push 0xCE270885
    Push(c, c.ecx);  // 006A1762 push ecx
    CallAt(c, R32(0x9221C0u), 0x006A1769);  // 006A1763 call [0x009221C0]
    c.esi = R32(0x921F94u);  // 006A1769 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A176F mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A1775 add esi, 0x8A4
    c.esp = c.esp + 0x14u;  // 006A177B add esp, 0x14
    if (c.eax <= 0x6u) {  // 006A1781 jnbe 0x006A178E
        Push(c, 0xAu);  // 006A1783 push 0x0A
        Push(c, 0x7u);  // 006A1785 push 0x07
        c.ecx = c.esi;  // 006A1787 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A178E);  // 006A1789 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A178E mov esi, [esi]
    c.edx = c.esp + 0x4u;  // 006A1790 lea edx, [esp+0x04]
    Push(c, 0x816F5Cu);  // 006A1794 push 0x816F5C
    Push(c, c.edx);  // 006A1799 push edx
    c.esi = c.esi + 0x18u;  // 006A179A add esi, 0x18
    CallAt(c, 0x0011D890, 0x006A17A2);  // 006A179D call 0x0011D890
    c.eax = R32(c.eax);  // 006A17A2 mov eax, [eax]
    Push(c, c.eax);  // 006A17A4 push eax
    c.eax = R32(c.esi);  // 006A17A5 mov eax, [esi]
    Push(c, 0xCE270885u);  // 006A17A7 push 0xCE270885
    Push(c, c.eax);  // 006A17AC push eax
    CallAt(c, R32(0x9221C0u), 0x006A17B3);  // 006A17AD call [0x009221C0]
    c.esi = R32(0x921F94u);  // 006A17B3 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A17B9 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A17BF add esi, 0x8A4
    c.esp = c.esp + 0x14u;  // 006A17C5 add esp, 0x14
    if (c.eax <= 0x5u) {  // 006A17CB jnbe 0x006A17D8
        Push(c, 0x9u);  // 006A17CD push 0x09
        Push(c, 0x6u);  // 006A17CF push 0x06
        c.ecx = c.esi;  // 006A17D1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A17D8);  // 006A17D3 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A17D8 mov eax, [esi]
    c.ecx = R32(0x8CF300u);  // 006A17DA mov ecx, [0x008CF300]
    c.edx = R32(c.eax + 0x14u);  // 006A17E0 mov edx, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 006A17E3 add eax, 0x14
    Push(c, 0x3E4CCCCDu);  // 006A17E6 push 0x3E4CCCCD
    Push(c, c.ecx);  // 006A17EB push ecx
    Push(c, c.edx);  // 006A17EC push edx
    CallAt(c, R32(0x9225D4u), 0x006A17F3);  // 006A17ED call [0x009225D4]
    c.esi = R32(0x921F94u);  // 006A17F3 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A17F9 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A17FF add esi, 0x8A4
    c.esp = c.esp + 0xCu;  // 006A1805 add esp, 0x0C
    if (c.eax <= 0x6u) {  // 006A180B jnbe 0x006A1818
        Push(c, 0xAu);  // 006A180D push 0x0A
        Push(c, 0x7u);  // 006A180F push 0x07
        c.ecx = c.esi;  // 006A1811 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A1818);  // 006A1813 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A1818 mov eax, [esi]
    c.ecx = R32(0x8CF300u);  // 006A181A mov ecx, [0x008CF300]
    c.edx = R32(c.eax + 0x18u);  // 006A1820 mov edx, [eax+0x18]
    c.eax = c.eax + 0x18u;  // 006A1823 add eax, 0x18
    Push(c, 0x3E4CCCCDu);  // 006A1826 push 0x3E4CCCCD
    Push(c, c.ecx);  // 006A182B push ecx
    Push(c, c.edx);  // 006A182C push edx
    CallAt(c, R32(0x9225D4u), 0x006A1833);  // 006A182D call [0x009225D4]
    c.esi = R32(0x921F94u);  // 006A1833 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA50u);  // 006A1839 mov eax, [esi+0xA50]
    c.esi = c.esi + 0xA48u;  // 006A183F add esi, 0xA48
    c.esp = c.esp + 0xCu;  // 006A1845 add esp, 0x0C
    if (c.eax <= 0x3u) {  // 006A184B jnbe 0x006A1858
        Push(c, 0x7u);  // 006A184D push 0x07
        Push(c, 0x4u);  // 006A184F push 0x04
        c.ecx = c.esi;  // 006A1851 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A1858);  // 006A1853 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A1858 mov esi, [esi]
    c.eax = c.esp + 0x4u;  // 006A185A lea eax, [esp+0x04]
    Push(c, 0x815DB4u);  // 006A185E push 0x815DB4
    Push(c, c.eax);  // 006A1863 push eax
    c.esi = c.esi + 0xCu;  // 006A1864 add esi, 0x0C
    CallAt(c, 0x0011D890, 0x006A186C);  // 006A1867 call 0x0011D890
    c.ecx = R32(c.eax);  // 006A186C mov ecx, [eax]
    c.edx = R32(c.esi);  // 006A186E mov edx, [esi]
    Push(c, c.ecx);  // 006A1870 push ecx
    Push(c, c.edx);  // 006A1871 push edx
    CallAt(c, R32(0x9221A4u), 0x006A1878);  // 006A1872 call [0x009221A4]
    c.esi = R32(0x921F94u);  // 006A1878 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A187E mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A1884 add esi, 0x8A4
    c.esp = c.esp + 0x10u;  // 006A188A add esp, 0x10
    if (c.eax <= 0x5u) {  // 006A1890 jnbe 0x006A189D
        Push(c, 0x9u);  // 006A1892 push 0x09
        Push(c, 0x6u);  // 006A1894 push 0x06
        c.ecx = c.esi;  // 006A1896 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A189D);  // 006A1898 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A189D mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 006A189F add eax, 0x14
    c.eax = R32(c.eax);  // 006A18A2 mov eax, [eax]
    Push(c, 0x0u);  // 006A18A4 push 0x00
    Push(c, c.eax);  // 006A18A6 push eax
    CallAt(c, R32(0x922D14u), 0x006A18AD);  // 006A18A7 call [0x00922D14]
    c.esi = R32(0x921F94u);  // 006A18AD mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006A18B3 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006A18B9 add esi, 0x8A4
    c.esp = c.esp + 0x8u;  // 006A18BF add esp, 0x08
    if (c.eax <= 0x6u) {  // 006A18C5 jnbe 0x006A18D2
        Push(c, 0xAu);  // 006A18C7 push 0x0A
        Push(c, 0x7u);  // 006A18C9 push 0x07
        c.ecx = c.esi;  // 006A18CB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A18D2);  // 006A18CD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A18D2 mov eax, [esi]
    c.ecx = R32(c.eax + 0x18u);  // 006A18D4 mov ecx, [eax+0x18]
    c.eax = c.eax + 0x18u;  // 006A18D7 add eax, 0x18
    Push(c, 0x0u);  // 006A18DA push 0x00
    Push(c, c.ecx);  // 006A18DC push ecx
    CallAt(c, R32(0x922D14u), 0x006A18E3);  // 006A18DD call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 006A18E3 add esp, 0x08
    c.esi = Pop(c);  // 006A18E6 pop esi
    c.ecx = Pop(c);  // 006A18E7 pop ecx
    return Ret(c);  // 006A18E8 ret
}

// BroLvl_omaha_beach_BunkerCourtSpawner (006A18F0): calls ScrCall_SendGameMessageBoldCStr_GELA ("courtyard spawned!!!"), Scr_GetEntArray ("bunker_court_spawner"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize, Scr_Free (2 times); in an SEH frame, its script strings released
void BroLvl_omaha_beach_BunkerCourtSpawner(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A18F0 push 0xFFFFFFFF
    Push(c, 0x35C792u);  // 006A18F2 push 0x35C792
    c.eax = R32(c.fs_base);  // 006A18F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A18FD push eax
    W32(c.fs_base, c.esp);  // 006A18FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006A1905 sub esp, 0x1C
    Push(c, c.ebx);  // 006A1908 push ebx
    Push(c, c.ebp);  // 006A1909 push ebp
    Push(c, c.esi);  // 006A190A push esi
    Push(c, 0x816F90u);  // 006A190B push 0x816F90
    CallAt(c, 0x006025B0, 0x006A1915);  // 006A1910 call 0x006025B0
    c.ebp = 0u;  // 006A1915 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 006A1917 add esp, 0x04
    W32(c.esp + 0x10u, c.ebp);  // 006A191A mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 006A191E mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 006A1922 mov [esp+0x18], ebp
    c.esi = 0u;  // 006A1926 xor esi, esi
    W32(c.esp + 0x30u, c.ebp);  // 006A1928 mov [esp+0x30], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 006A192C mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.ebp);  // 006A1930 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 006A1934 mov [esp+0x24], ebp
    c.ebx = 0x1u;  // 006A1938 mov ebx, 0x01
    Push(c, 0x816F78u);  // 006A193D push 0x816F78
    c.ecx = c.esp + 0x10u;  // 006A1942 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006A1946 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011EB50, 0x006A194F);  // 006A194A call 0x0011EB50
    Push(c, c.ebp);  // 006A194F push ebp
    c.ecx = c.esp + 0x14u;  // 006A1950 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006A1954 push ecx
    c.eax = 0xD786B4Cu;  // 006A1955 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A195A push eax
    c.edx = c.esp + 0x18u;  // 006A195B lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A195F push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006A1960 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011F5D0, 0x006A196A);  // 006A1965 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A196A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006A196D lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006A1971 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x006A197A);  // 006A1975 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006A197A mov ecx, [esp+0x18]
    c.eax = 0u;  // 006A197E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006A1982 setnle al
    if (c.eax == c.ebp) goto loc_006A1A0B;  // 006A1987 jz 0x006A1A0B
    Push(c, c.edi);  // 006A198D push edi
    c.edi = 0u;  // 006A198E xor edi, edi
    c.esi = c.ebx;  // 006A1990 mov esi, ebx
loc_006A1992:
    c.ebx = c.esi - 0x1u;  // 006A1992 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006A1997 jnb 0x006A19A1
        c.eax = R32(c.esp + 0x14u);  // 006A1999 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 006A199D add eax, edi
        goto loc_006A19B6;  // 006A199F jmp 0x006A19B6
    }
    c.ecx = c.esi + 0x3u;  // 006A19A1 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A19A4 push ecx
    Push(c, c.esi);  // 006A19A5 push esi
    c.ecx = c.esp + 0x1Cu;  // 006A19A6 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006A19AF);  // 006A19AA call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006A19AF mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006A19B3 lea eax, [edi+edx*1]
loc_006A19B6:
    c.eax = R32(c.eax);  // 006A19B6 mov eax, [eax]
    Push(c, c.ebp);  // 006A19B8 push ebp
    Push(c, c.eax);  // 006A19B9 push eax
    CallAt(c, R32(0x922520u), 0x006A19C0);  // 006A19BA call [0x00922520]
    c.ebp = c.eax;  // 006A19C0 mov ebp, eax
    c.eax = R32(c.esp + 0x30u);  // 006A19C2 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 006A19C6 add esp, 0x08
    if (c.ebx < c.eax) {  // 006A19CB jnb 0x006A19D5
        c.eax = R32(c.esp + 0x20u);  // 006A19CD mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006A19D1 add eax, edi
        goto loc_006A19EA;  // 006A19D3 jmp 0x006A19EA
    }
    c.ecx = c.esi + 0x3u;  // 006A19D5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A19D8 push ecx
    Push(c, c.esi);  // 006A19D9 push esi
    c.ecx = c.esp + 0x28u;  // 006A19DA lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006A19E3);  // 006A19DE call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006A19E3 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006A19E7 lea eax, [edi+edx*1]
loc_006A19EA:
    W32(c.eax, c.ebp);  // 006A19EA mov [eax], ebp
    c.ecx = R32(c.esp + 0x1Cu);  // 006A19EC mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006A19F0 inc esi
    c.edx = 0u;  // 006A19F1 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006A19F3 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006A19F6 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006A19FB setl dl
    c.ebp = 0u;  // 006A19FE xor ebp, ebp
    c.eax = c.edx;  // 006A1A00 mov eax, edx
    if (c.eax != 0) goto loc_006A1992;  // 006A1A04 jnz 0x006A1992
    c.esi = R32(c.esp + 0x20u);  // 006A1A06 mov esi, [esp+0x20]
    c.edi = Pop(c);  // 006A1A0A pop edi
loc_006A1A0B:
    ua = c.esi; ub = c.ebp;
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 006A1A0D mov byte ptr [esp+0x30], 0x00
    if (ua != ub) {  // 006A1A12 jz 0x006A1A1D
        Push(c, c.esi);  // 006A1A14 push esi
        CallAt(c, 0x002F5E10, 0x006A1A1A);  // 006A1A15 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A1A1A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x10u);  // 006A1A1D mov eax, [esp+0x10]
    c.esi = Pop(c);  // 006A1A21 pop esi
    ua = c.eax; ub = c.ebp;
    c.ebp = Pop(c);  // 006A1A24 pop ebp
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006A1A25 mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006A1A2D pop ebx
    if (ua != ub) {  // 006A1A2E jz 0x006A1A39
        Push(c, c.eax);  // 006A1A30 push eax
        CallAt(c, 0x002F5E10, 0x006A1A36);  // 006A1A31 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A1A36 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 006A1A39 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006A1A3D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006A1A44 add esp, 0x28
    return Ret(c);  // 006A1A47 ret
}

// BroLvl_omaheach_AxisDamageAll (006A2870): calls the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; sets the level object's byte +0x3C; in an SEH frame, its script strings released
void BroLvl_omaheach_AxisDamageAll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A2870 push 0xFFFFFFFF
    Push(c, 0x35C8BEu);  // 006A2872 push 0x35C8BE
    c.eax = R32(c.fs_base);  // 006A2877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A287D push eax
    W32(c.fs_base, c.esp);  // 006A287E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006A2885 sub esp, 0x28
    Push(c, c.ebx);  // 006A2888 push ebx
    c.ebx = 0u;  // 006A2889 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 006A288B mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006A288F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006A2893 mov [esp+0x10], ebx
    Push(c, 0x83208Cu);  // 006A2897 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 006A289C lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, c.ebx);  // 006A28A0 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x006A28A9);  // 006A28A4 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 006A28A9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006A28AD push eax
    c.ecx = c.esp + 0xCu;  // 006A28AE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006A28B2 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006A28B3 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9223D0u), 0x006A28BE);  // 006A28B8 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006A28BE add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006A28C1 lea ecx, [esp+0x04]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006A28C5 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006A28CE);  // 006A28C9 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006A28CE mov ecx, [esp+0x10]
    c.eax = 0u;  // 006A28D2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006A28D6 setnle al
    if (c.eax == c.ebx) goto loc_006A29D0;  // 006A28DB jz 0x006A29D0
    Push(c, c.ebp);  // 006A28E1 push ebp
    Push(c, c.esi);  // 006A28E2 push esi
    Push(c, c.edi);  // 006A28E3 push edi
    c.edi = 0u;  // 006A28E4 xor edi, edi
    c.esi = 0x1u;  // 006A28E6 mov esi, 0x01
    goto loc_006A28F0;  // 006A28EB jmp 0x006A28F0
loc_006A28F0:
    c.ebp = c.esi - 0x1u;  // 006A28F0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006A28F5 jnb 0x006A2900
        c.edx = R32(c.esp + 0x14u);  // 006A28F7 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 006A28FB lea eax, [edi+edx*1]
        goto loc_006A2915;  // 006A28FE jmp 0x006A2915
    }
    c.eax = c.esi + 0x3u;  // 006A2900 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A2903 push eax
    Push(c, c.esi);  // 006A2904 push esi
    c.ecx = c.esp + 0x1Cu;  // 006A2905 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006A290E);  // 006A2909 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 006A290E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 006A2912 lea eax, [edi+ecx*1]
loc_006A2915:
    c.edx = R32(c.eax);  // 006A2915 mov edx, [eax]
    Push(c, c.edx);  // 006A2917 push edx
    c.eax = c.esp + 0x30u;  // 006A2918 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006A291C push eax
    CallAt(c, R32(0x922B20u), 0x006A2923);  // 006A291D call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A2923 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006A2925 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A2929 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 006A292C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 006A2930 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 006A2933 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 006A2937 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 006A293B add esp, 0x08
    if (c.ebp < c.eax) {  // 006A2940 jnb 0x006A294B
        c.ecx = R32(c.esp + 0x14u);  // 006A2942 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006A2946 lea eax, [edi+ecx*1]
        goto loc_006A295F;  // 006A2949 jmp 0x006A295F
    }
    c.edx = c.esi + 0x3u;  // 006A294B lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A294E push edx
    Push(c, c.esi);  // 006A294F push esi
    c.ecx = c.esp + 0x1Cu;  // 006A2950 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006A2959);  // 006A2954 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006A2959 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006A295D add eax, edi
loc_006A295F:
    c.ecx = R32(c.eax);  // 006A295F mov ecx, [eax]
    Push(c, c.ecx);  // 006A2961 push ecx
    CallAt(c, R32(0x922B90u), 0x006A2968);  // 006A2962 call [0x00922B90]
    W32(c.esp + 0x14u, c.eax);  // 006A2968 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 006A296C mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 006A2970 add esp, 0x04
    if (c.ebp < c.eax) {  // 006A2975 jnb 0x006A2980
        c.edx = R32(c.esp + 0x14u);  // 006A2977 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 006A297B lea eax, [edi+edx*1]
        goto loc_006A2995;  // 006A297E jmp 0x006A2995
    }
    c.eax = c.esi + 0x3u;  // 006A2980 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A2983 push eax
    Push(c, c.esi);  // 006A2984 push esi
    c.ecx = c.esp + 0x1Cu;  // 006A2985 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006A298E);  // 006A2989 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 006A298E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 006A2992 lea eax, [edi+ecx*1]
loc_006A2995:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006A2995 fild [esp+0x10]
    c.eax = R32(c.eax);  // 006A2999 mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 006A299B lea edx, [esp+0x20]
    Push(c, c.edx);  // 006A299F push edx
    FstpF(c, c.esp + 0x14u);  // 006A29A0 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 006A29A4 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 006A29A8 push ecx
    Push(c, c.eax);  // 006A29A9 push eax
    CallAt(c, R32(0x922558u), 0x006A29B0);  // 006A29AA call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 006A29B0 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 006A29B4 add esp, 0x0C
    c.esi = c.esi + 1u;  // 006A29B7 inc esi
    c.eax = 0u;  // 006A29B8 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006A29BA add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A29BD lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006A29C2 setl al
    if (c.eax != c.ebx) goto loc_006A28F0;  // 006A29C7 jnz 0x006A28F0
    c.edi = Pop(c);  // 006A29CD pop edi
    c.esi = Pop(c);  // 006A29CE pop esi
    c.ebp = Pop(c);  // 006A29CF pop ebp
loc_006A29D0:
    c.eax = R32(c.esp + 0x8u);  // 006A29D0 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006A29D6 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006A29DE pop ebx
    if (ua != ub) {  // 006A29DF jz 0x006A29EA
        Push(c, c.eax);  // 006A29E1 push eax
        CallAt(c, 0x002F5E10, 0x006A29E7);  // 006A29E2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A29E7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006A29EA mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 006A29EE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 006A29F5 add esp, 0x34
    return Ret(c);  // 006A29F8 ret
}

// BroLvl_omaheach_AxisDamageAllLoop (006A28ED): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_omaheach_AxisDamageAllLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 006A28ED lea ecx, [ecx]
loc_006A28F0:
    c.ebp = c.esi - 0x1u;  // 006A28F0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006A28F5 jnb 0x006A2900
        c.edx = R32(c.esp + 0x14u);  // 006A28F7 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 006A28FB lea eax, [edi+edx*1]
        goto loc_006A2915;  // 006A28FE jmp 0x006A2915
    }
    c.eax = c.esi + 0x3u;  // 006A2900 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A2903 push eax
    Push(c, c.esi);  // 006A2904 push esi
    c.ecx = c.esp + 0x1Cu;  // 006A2905 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006A290E);  // 006A2909 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 006A290E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 006A2912 lea eax, [edi+ecx*1]
loc_006A2915:
    c.edx = R32(c.eax);  // 006A2915 mov edx, [eax]
    Push(c, c.edx);  // 006A2917 push edx
    c.eax = c.esp + 0x30u;  // 006A2918 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006A291C push eax
    CallAt(c, R32(0x922B20u), 0x006A2923);  // 006A291D call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A2923 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006A2925 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A2929 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 006A292C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 006A2930 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 006A2933 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 006A2937 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 006A293B add esp, 0x08
    if (c.ebp < c.eax) {  // 006A2940 jnb 0x006A294B
        c.ecx = R32(c.esp + 0x14u);  // 006A2942 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006A2946 lea eax, [edi+ecx*1]
        goto loc_006A295F;  // 006A2949 jmp 0x006A295F
    }
    c.edx = c.esi + 0x3u;  // 006A294B lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A294E push edx
    Push(c, c.esi);  // 006A294F push esi
    c.ecx = c.esp + 0x1Cu;  // 006A2950 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006A2959);  // 006A2954 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006A2959 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006A295D add eax, edi
loc_006A295F:
    c.ecx = R32(c.eax);  // 006A295F mov ecx, [eax]
    Push(c, c.ecx);  // 006A2961 push ecx
    CallAt(c, R32(0x922B90u), 0x006A2968);  // 006A2962 call [0x00922B90]
    W32(c.esp + 0x14u, c.eax);  // 006A2968 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 006A296C mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 006A2970 add esp, 0x04
    if (c.ebp < c.eax) {  // 006A2975 jnb 0x006A2980
        c.edx = R32(c.esp + 0x14u);  // 006A2977 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 006A297B lea eax, [edi+edx*1]
        goto loc_006A2995;  // 006A297E jmp 0x006A2995
    }
    c.eax = c.esi + 0x3u;  // 006A2980 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A2983 push eax
    Push(c, c.esi);  // 006A2984 push esi
    c.ecx = c.esp + 0x1Cu;  // 006A2985 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006A298E);  // 006A2989 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 006A298E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 006A2992 lea eax, [edi+ecx*1]
loc_006A2995:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006A2995 fild [esp+0x10]
    c.eax = R32(c.eax);  // 006A2999 mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 006A299B lea edx, [esp+0x20]
    Push(c, c.edx);  // 006A299F push edx
    FstpF(c, c.esp + 0x14u);  // 006A29A0 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 006A29A4 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 006A29A8 push ecx
    Push(c, c.eax);  // 006A29A9 push eax
    CallAt(c, R32(0x922558u), 0x006A29B0);  // 006A29AA call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 006A29B0 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 006A29B4 add esp, 0x0C
    c.esi = c.esi + 1u;  // 006A29B7 inc esi
    c.eax = 0u;  // 006A29B8 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006A29BA add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A29BD lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006A29C2 setl al
    if (c.eax != c.ebx) goto loc_006A28F0;  // 006A29C7 jnz 0x006A28F0
    c.edi = Pop(c);  // 006A29CD pop edi
    c.esi = Pop(c);  // 006A29CE pop esi
    c.ebp = Pop(c);  // 006A29CF pop ebp
    c.eax = R32(c.esp + 0x8u);  // 006A29D0 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006A29D6 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006A29DE pop ebx
    if (ua != ub) {  // 006A29DF jz 0x006A29EA
        Push(c, c.eax);  // 006A29E1 push eax
        CallAt(c, 0x002F5E10, 0x006A29E7);  // 006A29E2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A29E7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006A29EA mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 006A29EE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 006A29F5 add esp, 0x34
    return Ret(c);  // 006A29F8 ret
}

// BroLvl_omaheach_GuardsThreads (006A2BE0): calls Scr_GetEntArray ("guards"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize ("axis"), the script interface's ScrSentient_SetTeam, the script interface's ScrSentient_SetInt_30, DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize, Scr_StartThread_ent_str_PROLOGUE, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (2 times); sets the level object's bytes +0x40, +0x3C, +0x3C, +0x3C; in an SEH frame, its script strings released
void BroLvl_omaheach_GuardsThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A2BE0 push 0xFFFFFFFF
    Push(c, 0x35C912u);  // 006A2BE2 push 0x35C912
    c.eax = R32(c.fs_base);  // 006A2BE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A2BED push eax
    W32(c.fs_base, c.esp);  // 006A2BEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006A2BF5 sub esp, 0x24
    Push(c, c.ebx);  // 006A2BF8 push ebx
    Push(c, c.ebp);  // 006A2BF9 push ebp
    Push(c, c.esi);  // 006A2BFA push esi
    Push(c, c.edi);  // 006A2BFB push edi
    c.edi = 0u;  // 006A2BFC xor edi, edi
    W32(c.esp + 0x28u, c.edi);  // 006A2BFE mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 006A2C02 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 006A2C06 mov [esp+0x30], edi
    c.esi = 0u;  // 006A2C0A xor esi, esi
    W32(c.esp + 0x3Cu, c.edi);  // 006A2C0C mov [esp+0x3C], edi
    W32(c.esp + 0x1Cu, c.esi);  // 006A2C10 mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.edi);  // 006A2C14 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 006A2C18 mov [esp+0x24], edi
    Push(c, 0x817068u);  // 006A2C1C push 0x817068
    c.ecx = c.esp + 0x14u;  // 006A2C21 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006A2C25 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011EB50, 0x006A2C2F);  // 006A2C2A call 0x0011EB50
    Push(c, c.edi);  // 006A2C2F push edi
    c.ecx = c.esp + 0x2Cu;  // 006A2C30 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006A2C34 push ecx
    c.eax = 0xD786B4Cu;  // 006A2C35 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A2C3A push eax
    c.edx = c.esp + 0x1Cu;  // 006A2C3B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A2C3F push edx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006A2C40 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011F5D0, 0x006A2C4A);  // 006A2C45 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A2C4A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A2C4D lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006A2C51 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x006A2C5B);  // 006A2C56 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 006A2C5B mov eax, [esp+0x30]
    c.ecx = R32(0x921F94u);  // 006A2C5F mov ecx, [0x00921F94]
    W32(c.ecx + 0x970u, c.eax);  // 006A2C65 mov [ecx+0x970], eax
    c.ecx = R32(c.esp + 0x30u);  // 006A2C6B mov ecx, [esp+0x30]
    c.eax = 0u;  // 006A2C6F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006A2C73 setnle al
    if (c.eax == c.edi) goto loc_006A2EDE;  // 006A2C78 jz 0x006A2EDE
    c.ebp = 0u;  // 006A2C7E xor ebp, ebp
    c.esi = 0x1u;  // 006A2C80 mov esi, 0x01
loc_006A2C85:
    c.ebx = c.esi - 0x1u;  // 006A2C85 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006A2C8A jnb 0x006A2C95
        c.edx = R32(c.esp + 0x28u);  // 006A2C8C mov edx, [esp+0x28]
        c.eax = c.edx + c.ebp * 1;  // 006A2C90 lea eax, [edx+ebp*1]
        goto loc_006A2CAA;  // 006A2C93 jmp 0x006A2CAA
    }
    c.eax = c.esi + 0x3u;  // 006A2C95 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A2C98 push eax
    Push(c, c.esi);  // 006A2C99 push esi
    c.ecx = c.esp + 0x30u;  // 006A2C9A lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A2CA3);  // 006A2C9E call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 006A2CA3 mov ecx, [esp+0x28]
    c.eax = c.ecx + c.ebp * 1;  // 006A2CA7 lea eax, [ecx+ebp*1]
loc_006A2CAA:
    c.eax = R32(c.eax);  // 006A2CAA mov eax, [eax]
    Push(c, c.edi);  // 006A2CAC push edi
    Push(c, c.eax);  // 006A2CAD push eax
    CallAt(c, R32(0x922520u), 0x006A2CB4);  // 006A2CAE call [0x00922520]
    W32(c.esp + 0x1Cu, c.eax);  // 006A2CB4 mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x2Cu);  // 006A2CB8 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006A2CBC add esp, 0x08
    if (c.ebx < c.eax) {  // 006A2CC1 jnb 0x006A2CCC
        c.edx = R32(c.esp + 0x1Cu);  // 006A2CC3 mov edx, [esp+0x1C]
        c.edi = c.edx + c.ebp * 1;  // 006A2CC7 lea edi, [edx+ebp*1]
        goto loc_006A2CE1;  // 006A2CCA jmp 0x006A2CE1
    }
    c.eax = c.esi + 0x3u;  // 006A2CCC lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A2CCF push eax
    Push(c, c.esi);  // 006A2CD0 push esi
    c.ecx = c.esp + 0x24u;  // 006A2CD1 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006A2CDA);  // 006A2CD5 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 006A2CDA mov ecx, [esp+0x1C]
    c.edi = c.ecx + c.ebp * 1;  // 006A2CDE lea edi, [ecx+ebp*1]
loc_006A2CE1:
    ua = c.ebx; ub = R32(c.esp + 0x24u);
    c.edx = R32(c.esp + 0x14u);  // 006A2CE5 mov edx, [esp+0x14]
    W32(c.edi, c.edx);  // 006A2CE9 mov [edi], edx
    if (ua >= ub) {  // 006A2CEB jb 0x006A2D02
        c.eax = c.esi + 0x3u;  // 006A2CED lea eax, [esi+0x03]
        Push(c, c.eax);  // 006A2CF0 push eax
        Push(c, c.esi);  // 006A2CF1 push esi
        c.ecx = c.esp + 0x24u;  // 006A2CF2 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006A2CFB);  // 006A2CF6 call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 006A2CFB mov ecx, [esp+0x1C]
        c.edi = c.ecx + c.ebp * 1;  // 006A2CFF lea edi, [ecx+ebp*1]
    }
    c.eax = c.edi;  // 006A2D02 mov eax, edi
    c.edx = R32(c.eax);  // 006A2D04 mov edx, [eax]
    Push(c, 0x1u);  // 006A2D06 push 0x01
    Push(c, c.edx);  // 006A2D08 push edx
    CallAt(c, R32(0x922D14u), 0x006A2D0F);  // 006A2D09 call [0x00922D14]
    c.eax = R32(c.esp + 0x2Cu);  // 006A2D0F mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006A2D13 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006A2D18 jb 0x006A2D2F
        c.eax = c.esi + 0x3u;  // 006A2D1A lea eax, [esi+0x03]
        Push(c, c.eax);  // 006A2D1D push eax
        Push(c, c.esi);  // 006A2D1E push esi
        c.ecx = c.esp + 0x24u;  // 006A2D1F lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006A2D28);  // 006A2D23 call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 006A2D28 mov ecx, [esp+0x1C]
        c.edi = c.ecx + c.ebp * 1;  // 006A2D2C lea edi, [ecx+ebp*1]
    }
    c.eax = c.edi;  // 006A2D2F mov eax, edi
    c.edx = R32(c.eax);  // 006A2D31 mov edx, [eax]
    Push(c, 0x41800000u);  // 006A2D33 push 0x41800000
    Push(c, c.edx);  // 006A2D38 push edx
    CallAt(c, R32(0x922DF4u), 0x006A2D3F);  // 006A2D39 call [0x00922DF4]
    c.eax = R32(c.esp + 0x2Cu);  // 006A2D3F mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006A2D43 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006A2D48 jb 0x006A2D5F
        c.eax = c.esi + 0x3u;  // 006A2D4A lea eax, [esi+0x03]
        Push(c, c.eax);  // 006A2D4D push eax
        Push(c, c.esi);  // 006A2D4E push esi
        c.ecx = c.esp + 0x24u;  // 006A2D4F lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006A2D58);  // 006A2D53 call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 006A2D58 mov ecx, [esp+0x1C]
        c.edi = c.ecx + c.ebp * 1;  // 006A2D5C lea edi, [ecx+ebp*1]
    }
    c.eax = c.edi;  // 006A2D5F mov eax, edi
    c.edx = R32(c.eax);  // 006A2D61 mov edx, [eax]
    Push(c, 0x1u);  // 006A2D63 push 0x01
    Push(c, c.edx);  // 006A2D65 push edx
    CallAt(c, R32(0x922B94u), 0x006A2D6C);  // 006A2D66 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 006A2D6C add esp, 0x08
    Push(c, 0x83208Cu);  // 006A2D6F push 0x83208C
    c.ecx = c.esp + 0x14u;  // 006A2D74 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A2D7D);  // 006A2D78 call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x24u);
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 006A2D81 mov byte ptr [esp+0x3C], 0x03
    if (ua >= ub) {  // 006A2D86 jb 0x006A2D9D
        c.eax = c.esi + 0x3u;  // 006A2D88 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006A2D8B push eax
        Push(c, c.esi);  // 006A2D8C push esi
        c.ecx = c.esp + 0x24u;  // 006A2D8D lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006A2D96);  // 006A2D91 call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 006A2D96 mov ecx, [esp+0x1C]
        c.edi = c.ecx + c.ebp * 1;  // 006A2D9A lea edi, [ecx+ebp*1]
    }
    Push(c, c.ecx);  // 006A2D9D push ecx
    c.edx = c.esp + 0x14u;  // 006A2D9E lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006A2DA2 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006A2DA4 mov [esp+0x18], esp
    Push(c, c.edx);  // 006A2DA8 push edx
    CallAt(c, 0x0011D5E0, 0x006A2DAE);  // 006A2DA9 call 0x0011D5E0
    c.eax = c.edi;  // 006A2DAE mov eax, edi
    c.eax = R32(c.eax);  // 006A2DB0 mov eax, [eax]
    Push(c, c.eax);  // 006A2DB2 push eax
    CallAt(c, R32(0x922DCCu), 0x006A2DB9);  // 006A2DB3 call [0x00922DCC]
    c.esp = c.esp + 0x8u;  // 006A2DB9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A2DBC lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006A2DC0 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x006A2DCA);  // 006A2DC5 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006A2DCA mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x7F8u);  // 006A2DD0 mov edx, [ecx+0x7F8]
    Push(c, 0x1u);  // 006A2DD6 push 0x01
    Push(c, c.edx);  // 006A2DD8 push edx
    CallAt(c, R32(0x922E0Cu), 0x006A2DDF);  // 006A2DD9 call [0x00922E0C]
    c.eax = R32(c.esp + 0x38u);  // 006A2DDF mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 006A2DE3 add esp, 0x08
    if (c.ebx < c.eax) {  // 006A2DE8 jnb 0x006A2DF3
        c.eax = R32(c.esp + 0x28u);  // 006A2DEA mov eax, [esp+0x28]
        c.ecx = c.eax + c.ebp * 1;  // 006A2DEE lea ecx, [eax+ebp*1]
        goto loc_006A2E08;  // 006A2DF1 jmp 0x006A2E08
    }
    c.ecx = c.esi + 0x3u;  // 006A2DF3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A2DF6 push ecx
    Push(c, c.esi);  // 006A2DF7 push esi
    c.ecx = c.esp + 0x30u;  // 006A2DF8 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A2E01);  // 006A2DFC call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006A2E01 mov edx, [esp+0x28]
    c.ecx = c.edx + c.ebp * 1;  // 006A2E05 lea ecx, [edx+ebp*1]
loc_006A2E08:
    c.eax = c.esp + 0x18u;  // 006A2E08 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006A2E0C push eax
    CallAt(c, 0x00119E50, 0x006A2E12);  // 006A2E0D call 0x00119E50
    W32(c.esp + 0x14u, c.eax);  // 006A2E12 mov [esp+0x14], eax
    ua = c.ebx; ub = R32(c.esp + 0x24u);
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 006A2E1A mov byte ptr [esp+0x3C], 0x04
    if (ua >= ub) {  // 006A2E1F jb 0x006A2E36
        c.ecx = c.esi + 0x3u;  // 006A2E21 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006A2E24 push ecx
        Push(c, c.esi);  // 006A2E25 push esi
        c.ecx = c.esp + 0x24u;  // 006A2E26 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006A2E2F);  // 006A2E2A call 0x00015A90
        c.edx = R32(c.esp + 0x1Cu);  // 006A2E2F mov edx, [esp+0x1C]
        c.edi = c.edx + c.ebp * 1;  // 006A2E33 lea edi, [edx+ebp*1]
    }
    c.eax = R32(c.esp + 0x14u);  // 006A2E36 mov eax, [esp+0x14]
    Push(c, c.eax);  // 006A2E3A push eax
    c.ecx = c.edi;  // 006A2E3B mov ecx, edi
    Push(c, c.ecx);  // 006A2E3D push ecx
    c.ecx = R32(c.ecx);  // 006A2E3E mov ecx, [ecx]
    c.eax = c.esp;  // 006A2E40 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A2E42 mov [esp+0x1C], esp
    Push(c, 0x695A10u);  // 006A2E46 push 0x695A10
    Push(c, 0x0u);  // 006A2E4B push 0x00
    Push(c, 0x0u);  // 006A2E4D push 0x00
    Push(c, 0x0u);  // 006A2E4F push 0x00
    Push(c, 0x0u);  // 006A2E51 push 0x00
    W32(c.eax, c.ecx);  // 006A2E53 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006A2E5A);  // 006A2E55 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006A2E5A add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 006A2E5D lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006A2E61 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x006A2E6B);  // 006A2E66 call 0x0011D640
    if (c.ebx >= R32(c.esp + 0x24u)) {  // 006A2E6F jb 0x006A2E86
        c.edx = c.esi + 0x3u;  // 006A2E71 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006A2E74 push edx
        Push(c, c.esi);  // 006A2E75 push esi
        c.ecx = c.esp + 0x24u;  // 006A2E76 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006A2E7F);  // 006A2E7A call 0x00015A90
        c.eax = R32(c.esp + 0x1Cu);  // 006A2E7F mov eax, [esp+0x1C]
        c.edi = c.eax + c.ebp * 1;  // 006A2E83 lea edi, [eax+ebp*1]
    }
    c.edi = R32(c.edi);  // 006A2E86 mov edi, [edi]
    Push(c, 0xCu);  // 006A2E88 push 0x0C
    CallAt(c, R32(0x922928u), 0x006A2E90);  // 006A2E8A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A2E90 add esp, 0x04
    if (c.eax != 0) {  // 006A2E95 jz 0x006A2EA9
        W32(c.eax, 0x7F5BA0u);  // 006A2E97 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6958D0u);  // 006A2E9D mov dword ptr [eax+0x04], 0x6958D0
        W32(c.eax + 0x8u, c.edi);  // 006A2EA4 mov [eax+0x08], edi
        goto loc_006A2EAB;  // 006A2EA7 jmp 0x006A2EAB
    }
    c.eax = 0u;  // 006A2EA9 xor eax, eax
loc_006A2EAB:
    Push(c, 0x0u);  // 006A2EAB push 0x00
    Push(c, c.eax);  // 006A2EAD push eax
    Push(c, c.edi);  // 006A2EAE push edi
    Push(c, 0x0u);  // 006A2EAF push 0x00
    Push(c, 0x0u);  // 006A2EB1 push 0x00
    Push(c, 0x0u);  // 006A2EB3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A2EBB);  // 006A2EB5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 006A2EBB mov ecx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 006A2EBF add esp, 0x18
    c.esi = c.esi + 1u;  // 006A2EC2 inc esi
    c.eax = 0u;  // 006A2EC3 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 006A2EC5 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 006A2EC8 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006A2ECD setl al
    c.edi = 0u;  // 006A2ED0 xor edi, edi
    if (c.eax != 0) goto loc_006A2C85;  // 006A2ED4 jnz 0x006A2C85
    c.esi = R32(c.esp + 0x1Cu);  // 006A2EDA mov esi, [esp+0x1C]
loc_006A2EDE:
    ua = c.esi; ub = c.edi;
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 006A2EE0 mov byte ptr [esp+0x3C], 0x00
    if (ua != ub) {  // 006A2EE5 jz 0x006A2EF0
        Push(c, c.esi);  // 006A2EE7 push esi
        CallAt(c, 0x002F5E10, 0x006A2EED);  // 006A2EE8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A2EED add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 006A2EF0 mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006A2EF6 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 006A2EFE jz 0x006A2F09
        Push(c, c.eax);  // 006A2F00 push eax
        CallAt(c, 0x002F5E10, 0x006A2F06);  // 006A2F01 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A2F06 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 006A2F09 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 006A2F0D pop edi
    c.esi = Pop(c);  // 006A2F0E pop esi
    c.ebp = Pop(c);  // 006A2F0F pop ebp
    W32(c.fs_base, c.ecx);  // 006A2F10 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A2F17 pop ebx
    c.esp = c.esp + 0x30u;  // 006A2F18 add esp, 0x30
    return Ret(c);  // 006A2F1B ret
}

// BroLvl_omaheach_ReleaseAndFreeTail (006A6D4D): calls Scr_Free; in an SEH frame, its script strings released
void BroLvl_omaheach_ReleaseAndFreeTail(X86Context& c) {
    c.ecx = c.ecx;  // 006A6D4D lea ecx, [ecx]
loc_006A6D50:
    c.ecx = c.esi;  // 006A6D50 mov ecx, esi
    CallAt(c, 0x0011D640, 0x006A6D57);  // 006A6D52 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 006A6D57 add esi, 0x04
    if (c.esi != c.ebx) goto loc_006A6D50;  // 006A6D5C jnz 0x006A6D50
    Push(c, c.edi);  // 006A6D5E push edi
    CallAt(c, 0x002F5E10, 0x006A6D64);  // 006A6D5F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006A6D64 add esp, 0x04
    c.ecx = R32(c.esp + 0x5Cu);  // 006A6D67 mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 006A6D6B pop edi
    c.esi = Pop(c);  // 006A6D6C pop esi
    c.ebp = Pop(c);  // 006A6D6D pop ebp
    W32(c.fs_base, c.ecx);  // 006A6D6E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A6D75 pop ebx
    c.esp = c.esp + 0x58u;  // 006A6D76 add esp, 0x58
    return Ret(c);  // 006A6D79 ret
}

// BroLvl_omaheach_SetObjectiveOrigin (006AA0C0): calls DynArray_Resize4_PROLOGUE, DynArray_Reserve12_PROLOGUE, the script interface's Objective_SetOrigin, a tail jump to the script interface's Objective_ToggleRing
void BroLvl_omaheach_SetObjectiveOrigin(X86Context& c) {
    Push(c, c.esi);  // 006AA0C0 push esi
    Push(c, c.edi);  // 006AA0C1 push edi
    c.esi = 0u;  // 006AA0C2 xor esi, esi
loc_006AA0C4:
    c.edi = R32(0x921F94u);  // 006AA0C4 mov edi, [0x00921F94]
    c.eax = R32(c.edi + 0xA10u);  // 006AA0CA mov eax, [edi+0xA10]
    c.edi = c.edi + 0xA08u;  // 006AA0D0 add edi, 0xA08
    if (c.esi < c.eax) {  // 006AA0D8 jnb 0x006AA0E1
        c.eax = R32(c.edi);  // 006AA0DA mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 006AA0DC lea eax, [eax+esi*4]
        goto loc_006AA0F5;  // 006AA0DF jmp 0x006AA0F5
    }
    c.eax = c.esi + 0x1u;  // 006AA0E1 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006AA0E4 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006AA0E7 push ecx
    Push(c, c.eax);  // 006AA0E8 push eax
    c.ecx = c.edi;  // 006AA0E9 mov ecx, edi
    CallAt(c, 0x0045CAD0, 0x006AA0F0);  // 006AA0EB call 0x0045CAD0
    c.edx = R32(c.edi);  // 006AA0F0 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 006AA0F2 lea eax, [edx+esi*4]
loc_006AA0F5:
    if (R32(c.eax) != 0x0u) {  // 006AA0F8 jz 0x006AA103
        c.esi = c.esi + 1u;  // 006AA0FA inc esi
        if (int32_t(c.esi) < int32_t(0x4u)) goto loc_006AA0C4;  // 006AA0FE jl 0x006AA0C4
        c.edi = Pop(c);  // 006AA100 pop edi
        c.esi = Pop(c);  // 006AA101 pop esi
        return Ret(c);  // 006AA102 ret
    }
    c.edi = R32(0x921F94u);  // 006AA103 mov edi, [0x00921F94]
    c.eax = R32(c.edi + 0x980u);  // 006AA109 mov eax, [edi+0x980]
    c.edi = c.edi + 0x978u;  // 006AA10F add edi, 0x978
    if (c.esi < c.eax) {  // 006AA117 jnb 0x006AA123
        c.ecx = R32(c.edi);  // 006AA119 mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 006AA11B lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 006AA11E lea eax, [ecx+eax*4]
        goto loc_006AA13A;  // 006AA121 jmp 0x006AA13A
    }
    c.edx = c.esi + 0x4u;  // 006AA123 lea edx, [esi+0x04]
    Push(c, c.edx);  // 006AA126 push edx
    c.eax = c.esi + 0x1u;  // 006AA127 lea eax, [esi+0x01]
    Push(c, c.eax);  // 006AA12A push eax
    c.ecx = c.edi;  // 006AA12B mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x006AA132);  // 006AA12D call 0x0045CDE0
    c.edx = R32(c.edi);  // 006AA132 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 006AA134 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 006AA137 lea eax, [edx+ecx*4]
loc_006AA13A:
    Push(c, c.eax);  // 006AA13A push eax
    c.eax = R32(0x921F94u);  // 006AA13B mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x850u);  // 006AA140 mov ecx, [eax+0x850]
    Push(c, c.ecx);  // 006AA146 push ecx
    CallAt(c, R32(0x9222CCu), 0x006AA14D);  // 006AA147 call [0x009222CC]
    c.edx = R32(0x921F94u);  // 006AA14D mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AA153 mov eax, [edx+0x850]
    c.esp = c.esp + 0x8u;  // 006AA159 add esp, 0x08
    c.edi = Pop(c);  // 006AA15C pop edi
    c.esi = Pop(c);  // 006AA15D pop esi
    W32(c.esp + 0x4u, c.eax);  // 006AA15E mov [esp+0x04], eax
    return Jump(c, R32(0x9222D4u));  // 006AA162 jmp [0x009222D4]
}

// BroLvl_omaheach_PanzerActorsLoop (006AAC7D): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_GetEntArray ("actor_omaha_wehrmacht_panzerschreck"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free (3 times); sets the level object's byte +0x4C; in an SEH frame, its script strings released
void BroLvl_omaheach_PanzerActorsLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 006AAC7D lea ecx, [ecx]
loc_006AAC80:
    c.ebp = c.esi - 0x1u;  // 006AAC80 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006AAC85 jnb 0x006AAC8F
        c.eax = R32(c.esp + 0x2Cu);  // 006AAC87 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006AAC8B add eax, edi
        goto loc_006AACA4;  // 006AAC8D jmp 0x006AACA4
    }
    c.ecx = c.esi + 0x3u;  // 006AAC8F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AAC92 push ecx
    Push(c, c.esi);  // 006AAC93 push esi
    c.ecx = c.esp + 0x34u;  // 006AAC94 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006AAC9D);  // 006AAC98 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006AAC9D mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006AACA1 lea eax, [edi+edx*1]
loc_006AACA4:
    c.eax = R32(c.eax);  // 006AACA4 mov eax, [eax]
    Push(c, c.eax);  // 006AACA6 push eax
    CallAt(c, R32(0x922210u), 0x006AACAD);  // 006AACA7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AACAD add esp, 0x04
    if (c.eax == 0) goto loc_006AAD4B;  // 006AACB2 jz 0x006AAD4B
    LoadSS(c, 0, R32(0x922EB8u));  // 006AACB8 movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebp; ub = R32(c.esp + 0x34u);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006AACC4 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006AACCA movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006AACD0 movss [esp+0x40], xmm0
    if (ua < ub) {  // 006AACD6 jnb 0x006AACE0
        c.eax = R32(c.esp + 0x2Cu);  // 006AACD8 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006AACDC add eax, edi
        goto loc_006AACF5;  // 006AACDE jmp 0x006AACF5
    }
    c.ecx = c.esi + 0x3u;  // 006AACE0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AACE3 push ecx
    Push(c, c.esi);  // 006AACE4 push esi
    c.ecx = c.esp + 0x34u;  // 006AACE5 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006AACEE);  // 006AACE9 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006AACEE mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006AACF2 lea eax, [edi+edx*1]
loc_006AACF5:
    c.eax = R32(c.eax);  // 006AACF5 mov eax, [eax]
    Push(c, c.eax);  // 006AACF7 push eax
    CallAt(c, R32(0x922B90u), 0x006AACFE);  // 006AACF8 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 006AACFE add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 006AAD01 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x38u);  // 006AAD05 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 006AAD09 add esp, 0x04
    if (c.ebp < c.eax) {  // 006AAD0E jnb 0x006AAD19
        c.ecx = R32(c.esp + 0x2Cu);  // 006AAD10 mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 006AAD14 lea eax, [edi+ecx*1]
        goto loc_006AAD2D;  // 006AAD17 jmp 0x006AAD2D
    }
    c.edx = c.esi + 0x3u;  // 006AAD19 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AAD1C push edx
    Push(c, c.esi);  // 006AAD1D push esi
    c.ecx = c.esp + 0x34u;  // 006AAD1E lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006AAD27);  // 006AAD22 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006AAD27 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 006AAD2B add eax, edi
loc_006AAD2D:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006AAD2D fild [esp+0x10]
    c.eax = R32(c.eax);  // 006AAD31 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 006AAD33 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006AAD37 push ecx
    FstpF(c, c.esp + 0x14u);  // 006AAD38 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 006AAD3C mov edx, [esp+0x14]
    Push(c, c.edx);  // 006AAD40 push edx
    Push(c, c.eax);  // 006AAD41 push eax
    CallAt(c, R32(0x922558u), 0x006AAD48);  // 006AAD42 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006AAD48 add esp, 0x0C
loc_006AAD4B:
    c.ecx = R32(c.esp + 0x34u);  // 006AAD4B mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 006AAD4F inc esi
    c.edx = 0u;  // 006AAD50 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006AAD52 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006AAD55 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006AAD5A setl dl
    c.eax = c.edx;  // 006AAD5D mov eax, edx
    if (c.eax != c.ebx) goto loc_006AAC80;  // 006AAD61 jnz 0x006AAC80
    Push(c, 0x8177FCu);  // 006AAD67 push 0x8177FC
    c.ecx = c.esp + 0x14u;  // 006AAD6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AAD75);  // 006AAD70 call 0x0011EB50
    Push(c, c.ebx);  // 006AAD75 push ebx
    c.ecx = c.esp + 0x18u;  // 006AAD76 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006AAD7A push ecx
    c.eax = 0xA106E9BDu;  // 006AAD7B mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006AAD80 push eax
    c.edx = c.esp + 0x1Cu;  // 006AAD81 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006AAD85 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 006AAD86 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011F5D0, 0x006AAD90);  // 006AAD8B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AAD90 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006AAD93 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006AAD97 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006AADA1);  // 006AAD9C call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006AADA1 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006AADA5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006AADA9 setnle al
    if (c.eax == c.ebx) goto loc_006AAEA7;  // 006AADAE jz 0x006AAEA7
    c.edi = 0u;  // 006AADB4 xor edi, edi
    c.esi = 0x1u;  // 006AADB6 mov esi, 0x01
    goto loc_006AADC0;  // 006AADBB jmp 0x006AADC0
loc_006AADC0:
    c.ebp = c.esi - 0x1u;  // 006AADC0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006AADC5 jnb 0x006AADCF
        c.eax = R32(c.esp + 0x14u);  // 006AADC7 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 006AADCB add eax, edi
        goto loc_006AADE4;  // 006AADCD jmp 0x006AADE4
    }
    c.ecx = c.esi + 0x3u;  // 006AADCF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AADD2 push ecx
    Push(c, c.esi);  // 006AADD3 push esi
    c.ecx = c.esp + 0x1Cu;  // 006AADD4 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006AADDD);  // 006AADD8 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006AADDD mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006AADE1 lea eax, [edi+edx*1]
loc_006AADE4:
    c.eax = R32(c.eax);  // 006AADE4 mov eax, [eax]
    Push(c, c.eax);  // 006AADE6 push eax
    CallAt(c, R32(0x922210u), 0x006AADED);  // 006AADE7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AADED add esp, 0x04
    if (c.eax == 0) goto loc_006AAE8B;  // 006AADF2 jz 0x006AAE8B
    LoadSS(c, 0, R32(0x922EB8u));  // 006AADF8 movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebp; ub = R32(c.esp + 0x1Cu);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006AAE04 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006AAE0A movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006AAE10 movss [esp+0x40], xmm0
    if (ua < ub) {  // 006AAE16 jnb 0x006AAE20
        c.eax = R32(c.esp + 0x14u);  // 006AAE18 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 006AAE1C add eax, edi
        goto loc_006AAE35;  // 006AAE1E jmp 0x006AAE35
    }
    c.ecx = c.esi + 0x3u;  // 006AAE20 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AAE23 push ecx
    Push(c, c.esi);  // 006AAE24 push esi
    c.ecx = c.esp + 0x1Cu;  // 006AAE25 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006AAE2E);  // 006AAE29 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006AAE2E mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006AAE32 lea eax, [edi+edx*1]
loc_006AAE35:
    c.eax = R32(c.eax);  // 006AAE35 mov eax, [eax]
    Push(c, c.eax);  // 006AAE37 push eax
    CallAt(c, R32(0x922B90u), 0x006AAE3E);  // 006AAE38 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 006AAE3E add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 006AAE41 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 006AAE45 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 006AAE49 add esp, 0x04
    if (c.ebp < c.eax) {  // 006AAE4E jnb 0x006AAE59
        c.ecx = R32(c.esp + 0x14u);  // 006AAE50 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006AAE54 lea eax, [edi+ecx*1]
        goto loc_006AAE6D;  // 006AAE57 jmp 0x006AAE6D
    }
    c.edx = c.esi + 0x3u;  // 006AAE59 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AAE5C push edx
    Push(c, c.esi);  // 006AAE5D push esi
    c.ecx = c.esp + 0x1Cu;  // 006AAE5E lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006AAE67);  // 006AAE62 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006AAE67 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006AAE6B add eax, edi
loc_006AAE6D:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006AAE6D fild [esp+0x10]
    c.eax = R32(c.eax);  // 006AAE71 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 006AAE73 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006AAE77 push ecx
    FstpF(c, c.esp + 0x14u);  // 006AAE78 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 006AAE7C mov edx, [esp+0x14]
    Push(c, c.edx);  // 006AAE80 push edx
    Push(c, c.eax);  // 006AAE81 push eax
    CallAt(c, R32(0x922558u), 0x006AAE88);  // 006AAE82 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006AAE88 add esp, 0x0C
loc_006AAE8B:
    c.ecx = R32(c.esp + 0x1Cu);  // 006AAE8B mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006AAE8F inc esi
    c.edx = 0u;  // 006AAE90 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006AAE92 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006AAE95 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006AAE9A setl dl
    c.eax = c.edx;  // 006AAE9D mov eax, edx
    if (c.eax != c.ebx) goto loc_006AADC0;  // 006AAEA1 jnz 0x006AADC0
loc_006AAEA7:
    c.eax = R32(c.esp + 0x14u);  // 006AAEA7 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006AAEAD mov byte ptr [esp+0x4C], 0x01
    if (ua != ub) {  // 006AAEB2 jz 0x006AAEBD
        Push(c, c.eax);  // 006AAEB4 push eax
        CallAt(c, 0x002F5E10, 0x006AAEBA);  // 006AAEB5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AAEBA add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006AAEBD mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006AAEC3 mov byte ptr [esp+0x4C], bl
    if (ua != ub) {  // 006AAEC7 jz 0x006AAED2
        Push(c, c.eax);  // 006AAEC9 push eax
        CallAt(c, 0x002F5E10, 0x006AAECF);  // 006AAECA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AAECF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006AAED2 mov eax, [esp+0x2C]
    c.edi = Pop(c);  // 006AAED6 pop edi
    c.esi = Pop(c);  // 006AAED7 pop esi
    c.ebp = Pop(c);  // 006AAED8 pop ebp
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006AAEDB mov dword ptr [esp+0x40], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006AAEE3 pop ebx
    if (ua != ub) {  // 006AAEE4 jz 0x006AAEEF
        Push(c, c.eax);  // 006AAEE6 push eax
        CallAt(c, 0x002F5E10, 0x006AAEEC);  // 006AAEE7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AAEEC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 006AAEEF mov ecx, [esp+0x34]
    W32(c.fs_base, c.ecx);  // 006AAEF3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 006AAEFA add esp, 0x40
    return Ret(c);  // 006AAEFD ret
}

// BroLvl_omaheach_AliveLoop (006AADBD): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free (3 times); sets the level object's byte +0x4C; in an SEH frame, its script strings released
void BroLvl_omaheach_AliveLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 006AADBD lea ecx, [ecx]
loc_006AADC0:
    c.ebp = c.esi - 0x1u;  // 006AADC0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006AADC5 jnb 0x006AADCF
        c.eax = R32(c.esp + 0x14u);  // 006AADC7 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 006AADCB add eax, edi
        goto loc_006AADE4;  // 006AADCD jmp 0x006AADE4
    }
    c.ecx = c.esi + 0x3u;  // 006AADCF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AADD2 push ecx
    Push(c, c.esi);  // 006AADD3 push esi
    c.ecx = c.esp + 0x1Cu;  // 006AADD4 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006AADDD);  // 006AADD8 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006AADDD mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006AADE1 lea eax, [edi+edx*1]
loc_006AADE4:
    c.eax = R32(c.eax);  // 006AADE4 mov eax, [eax]
    Push(c, c.eax);  // 006AADE6 push eax
    CallAt(c, R32(0x922210u), 0x006AADED);  // 006AADE7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AADED add esp, 0x04
    if (c.eax == 0) goto loc_006AAE8B;  // 006AADF2 jz 0x006AAE8B
    LoadSS(c, 0, R32(0x922EB8u));  // 006AADF8 movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebp; ub = R32(c.esp + 0x1Cu);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006AAE04 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006AAE0A movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006AAE10 movss [esp+0x40], xmm0
    if (ua < ub) {  // 006AAE16 jnb 0x006AAE20
        c.eax = R32(c.esp + 0x14u);  // 006AAE18 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 006AAE1C add eax, edi
        goto loc_006AAE35;  // 006AAE1E jmp 0x006AAE35
    }
    c.ecx = c.esi + 0x3u;  // 006AAE20 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AAE23 push ecx
    Push(c, c.esi);  // 006AAE24 push esi
    c.ecx = c.esp + 0x1Cu;  // 006AAE25 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006AAE2E);  // 006AAE29 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006AAE2E mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006AAE32 lea eax, [edi+edx*1]
loc_006AAE35:
    c.eax = R32(c.eax);  // 006AAE35 mov eax, [eax]
    Push(c, c.eax);  // 006AAE37 push eax
    CallAt(c, R32(0x922B90u), 0x006AAE3E);  // 006AAE38 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 006AAE3E add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 006AAE41 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 006AAE45 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 006AAE49 add esp, 0x04
    if (c.ebp < c.eax) {  // 006AAE4E jnb 0x006AAE59
        c.ecx = R32(c.esp + 0x14u);  // 006AAE50 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006AAE54 lea eax, [edi+ecx*1]
        goto loc_006AAE6D;  // 006AAE57 jmp 0x006AAE6D
    }
    c.edx = c.esi + 0x3u;  // 006AAE59 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AAE5C push edx
    Push(c, c.esi);  // 006AAE5D push esi
    c.ecx = c.esp + 0x1Cu;  // 006AAE5E lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006AAE67);  // 006AAE62 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006AAE67 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006AAE6B add eax, edi
loc_006AAE6D:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006AAE6D fild [esp+0x10]
    c.eax = R32(c.eax);  // 006AAE71 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 006AAE73 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006AAE77 push ecx
    FstpF(c, c.esp + 0x14u);  // 006AAE78 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 006AAE7C mov edx, [esp+0x14]
    Push(c, c.edx);  // 006AAE80 push edx
    Push(c, c.eax);  // 006AAE81 push eax
    CallAt(c, R32(0x922558u), 0x006AAE88);  // 006AAE82 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006AAE88 add esp, 0x0C
loc_006AAE8B:
    c.ecx = R32(c.esp + 0x1Cu);  // 006AAE8B mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006AAE8F inc esi
    c.edx = 0u;  // 006AAE90 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006AAE92 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006AAE95 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006AAE9A setl dl
    c.eax = c.edx;  // 006AAE9D mov eax, edx
    if (c.eax != c.ebx) goto loc_006AADC0;  // 006AAEA1 jnz 0x006AADC0
    c.eax = R32(c.esp + 0x14u);  // 006AAEA7 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006AAEAD mov byte ptr [esp+0x4C], 0x01
    if (ua != ub) {  // 006AAEB2 jz 0x006AAEBD
        Push(c, c.eax);  // 006AAEB4 push eax
        CallAt(c, 0x002F5E10, 0x006AAEBA);  // 006AAEB5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AAEBA add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006AAEBD mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006AAEC3 mov byte ptr [esp+0x4C], bl
    if (ua != ub) {  // 006AAEC7 jz 0x006AAED2
        Push(c, c.eax);  // 006AAEC9 push eax
        CallAt(c, 0x002F5E10, 0x006AAECF);  // 006AAECA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AAECF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006AAED2 mov eax, [esp+0x2C]
    c.edi = Pop(c);  // 006AAED6 pop edi
    c.esi = Pop(c);  // 006AAED7 pop esi
    c.ebp = Pop(c);  // 006AAED8 pop ebp
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006AAEDB mov dword ptr [esp+0x40], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006AAEE3 pop ebx
    if (ua != ub) {  // 006AAEE4 jz 0x006AAEEF
        Push(c, c.eax);  // 006AAEE6 push eax
        CallAt(c, 0x002F5E10, 0x006AAEEC);  // 006AAEE7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AAEEC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 006AAEEF mov ecx, [esp+0x34]
    W32(c.fs_base, c.ecx);  // 006AAEF3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 006AAEFA add esp, 0x40
    return Ret(c);  // 006AAEFD ret
}

// BroLvl_omaheach_DeleteEntArray (006AFAE0): calls DynArray_Resize, the script interface's GScr_Delete, Scr_Free; in an SEH frame, its script strings released
void BroLvl_omaheach_DeleteEntArray(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006AFAE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006AFAE6 push 0xFFFFFFFF
    Push(c, 0x35D8CCu);  // 006AFAE8 push 0x35D8CC
    Push(c, c.eax);  // 006AFAED push eax
    W32(c.fs_base, c.esp);  // 006AFAEE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006AFAF5 push ebx
    Push(c, c.esi);  // 006AFAF6 push esi
    Push(c, c.edi);  // 006AFAF7 push edi
    c.edi = R32(c.esp + 0x24u);  // 006AFAF8 mov edi, [esp+0x24]
    c.ebx = R32(c.esp + 0x1Cu);  // 006AFAFC mov ebx, [esp+0x1C]
    c.eax = 0u;  // 006AFB00 xor eax, eax
    c.esi = 0u;  // 006AFB02 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 006AFB06 setnle al
    W32(c.esp + 0x14u, 0x0u);  // 006AFB09 mov dword ptr [esp+0x14], 0x00
    if (c.eax == 0) goto loc_006AFB4B;  // 006AFB13 jz 0x006AFB4B
loc_006AFB15:
    if (c.esi >= c.edi) {  // 006AFB17 jb 0x006AFB32
        c.eax = c.esi + 0x1u;  // 006AFB19 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006AFB1C lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006AFB1F push ecx
        Push(c, c.eax);  // 006AFB20 push eax
        c.ecx = c.esp + 0x24u;  // 006AFB21 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006AFB2A);  // 006AFB25 call 0x00015A90
        c.ebx = R32(c.esp + 0x1Cu);  // 006AFB2A mov ebx, [esp+0x1C]
        c.edi = R32(c.esp + 0x24u);  // 006AFB2E mov edi, [esp+0x24]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 006AFB32 mov eax, [ebx+esi*4]
    Push(c, c.eax);  // 006AFB35 push eax
    CallAt(c, R32(0x922540u), 0x006AFB3C);  // 006AFB36 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006AFB3C add esp, 0x04
    c.esi = c.esi + 1u;  // 006AFB3F inc esi
    c.eax = 0u;  // 006AFB40 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006AFB44 setl al
    if (c.eax != 0) goto loc_006AFB15;  // 006AFB49 jnz 0x006AFB15
loc_006AFB4B:
    ua = c.ebx;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006AFB4D mov dword ptr [esp+0x14], 0xFFFFFFFF
    if (ua != 0) {  // 006AFB55 jz 0x006AFB60
        Push(c, c.ebx);  // 006AFB57 push ebx
        CallAt(c, 0x002F5E10, 0x006AFB5D);  // 006AFB58 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AFB5D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 006AFB60 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 006AFB64 pop edi
    c.esi = Pop(c);  // 006AFB65 pop esi
    W32(c.fs_base, c.ecx);  // 006AFB66 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AFB6D pop ebx
    c.esp = c.esp + 0xCu;  // 006AFB6E add esp, 0x0C
    return Ret(c);  // 006AFB71 ret
}

// BroLvl_omaha_beach_WarehouseCamActors (006AFB80): calls DynArray_Resize, ScrObj_GetString_B18, DynArray_Resize ("actor_omaha_kelly"), ScrObj_GetString_B18, DynArray_Resize ("actor_omaha_1stInfdday_garand"), ScrCall_ScrEnt_GetTargetname, DynArray_Resize ("warehouse_cam"), the script interface's GScr_Delete, Scr_Free; sets the level object's bytes +0x34, +0x13; in an SEH frame, its script strings released
void BroLvl_omaha_beach_WarehouseCamActors(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006AFB80 push 0xFFFFFFFF
    Push(c, 0x35D929u);  // 006AFB82 push 0x35D929
    c.eax = R32(c.fs_base);  // 006AFB87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AFB8D push eax
    W32(c.fs_base, c.esp);  // 006AFB8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006AFB95 sub esp, 0x14
    Push(c, c.ebx);  // 006AFB98 push ebx
    c.ebx = 0u;  // 006AFB99 xor ebx, ebx
    Push(c, c.ebp);  // 006AFB9B push ebp
    c.ebp = 0u;  // 006AFB9C xor ebp, ebp
    W32(c.esp + 0xCu, c.ebx);  // 006AFB9E mov [esp+0x0C], ebx
    c.edx = R32(c.esp + 0x34u);  // 006AFBA2 mov edx, [esp+0x34]
    c.eax = 0u;  // 006AFBA6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 006AFBAA setnle al
    W32(c.esp + 0x24u, c.ebp);  // 006AFBAD mov [esp+0x24], ebp
    if (c.eax == c.ebp) goto loc_006AFD60;  // 006AFBB3 jz 0x006AFD60
    Push(c, c.esi);  // 006AFBB9 push esi
    Push(c, c.edi);  // 006AFBBA push edi
    c.esi = 0x1u;  // 006AFBBB mov esi, 0x01
loc_006AFBC0:
    c.ecx = R32(c.esp + 0x3Cu);  // 006AFBC0 mov ecx, [esp+0x3C]
    c.eax = c.esi - 0x1u;  // 006AFBC4 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006AFBC9 jnb 0x006AFBD4
        c.eax = R32(c.esp + 0x34u);  // 006AFBCB mov eax, [esp+0x34]
        c.edi = c.eax + c.ebp * 1;  // 006AFBCF lea edi, [eax+ebp*1]
        goto loc_006AFBE9;  // 006AFBD2 jmp 0x006AFBE9
    }
    c.ecx = c.esi + 0x3u;  // 006AFBD4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AFBD7 push ecx
    Push(c, c.esi);  // 006AFBD8 push esi
    c.ecx = c.esp + 0x3Cu;  // 006AFBD9 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x006AFBE2);  // 006AFBDD call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 006AFBE2 mov edx, [esp+0x34]
    c.edi = c.edx + c.ebp * 1;  // 006AFBE6 lea edi, [edx+ebp*1]
loc_006AFBE9:
    c.eax = c.esp + 0x20u;  // 006AFBE9 lea eax, [esp+0x20]
    c.ecx = c.edi;  // 006AFBED mov ecx, edi
    Push(c, c.eax);  // 006AFBEF push eax
    CallAt(c, 0x00119D00, 0x006AFBF5);  // 006AFBF0 call 0x00119D00
    Push(c, 0x817DA0u);  // 006AFBF5 push 0x817DA0
    c.ebx = c.ebx | 0x1u;  // 006AFBFA or ebx, 0x01
    Push(c, c.eax);  // 006AFBFD push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006AFBFE mov byte ptr [esp+0x34], 0x01
    W32(c.esp + 0x1Cu, c.ebx);  // 006AFC03 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x006AFC0C);  // 006AFC07 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006AFC0C add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006AFCB6;  // 006AFC11 jnz 0x006AFCB6
    c.ecx = R32(c.esp + 0x3Cu);  // 006AFC17 mov ecx, [esp+0x3C]
    c.eax = c.esi - 0x1u;  // 006AFC1B lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006AFC20 jb 0x006AFC37
        c.ecx = c.esi + 0x3u;  // 006AFC22 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006AFC25 push ecx
        Push(c, c.esi);  // 006AFC26 push esi
        c.ecx = c.esp + 0x3Cu;  // 006AFC27 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x006AFC30);  // 006AFC2B call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 006AFC30 mov edx, [esp+0x34]
        c.edi = c.edx + c.ebp * 1;  // 006AFC34 lea edi, [edx+ebp*1]
    }
    c.eax = c.esp + 0x1Cu;  // 006AFC37 lea eax, [esp+0x1C]
    c.ecx = c.edi;  // 006AFC3B mov ecx, edi
    Push(c, c.eax);  // 006AFC3D push eax
    CallAt(c, 0x00119D00, 0x006AFC43);  // 006AFC3E call 0x00119D00
    Push(c, 0x817D80u);  // 006AFC43 push 0x817D80
    c.ebx = c.ebx | 0x2u;  // 006AFC48 or ebx, 0x02
    Push(c, c.eax);  // 006AFC4B push eax
    W32(c.esp + 0x34u, 0x2u);  // 006AFC4C mov dword ptr [esp+0x34], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 006AFC54 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x006AFC5D);  // 006AFC58 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006AFC5D add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006AFCB6;  // 006AFC62 jnz 0x006AFCB6
    c.ecx = R32(c.esp + 0x3Cu);  // 006AFC64 mov ecx, [esp+0x3C]
    c.eax = c.esi - 0x1u;  // 006AFC68 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006AFC6D jb 0x006AFC84
        c.ecx = c.esi + 0x3u;  // 006AFC6F lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006AFC72 push ecx
        Push(c, c.esi);  // 006AFC73 push esi
        c.ecx = c.esp + 0x3Cu;  // 006AFC74 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x006AFC7D);  // 006AFC78 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 006AFC7D mov edx, [esp+0x34]
        c.edi = c.edx + c.ebp * 1;  // 006AFC81 lea edi, [edx+ebp*1]
    }
    c.eax = c.esp + 0x18u;  // 006AFC84 lea eax, [esp+0x18]
    c.ecx = c.edi;  // 006AFC88 mov ecx, edi
    Push(c, c.eax);  // 006AFC8A push eax
    CallAt(c, 0x00119EF0, 0x006AFC90);  // 006AFC8B call 0x00119EF0
    Push(c, 0x8164A8u);  // 006AFC90 push 0x8164A8
    c.ebx = c.ebx | 0x4u;  // 006AFC95 or ebx, 0x04
    Push(c, c.eax);  // 006AFC98 push eax
    W32(c.esp + 0x34u, 0x3u);  // 006AFC99 mov dword ptr [esp+0x34], 0x03
    W32(c.esp + 0x1Cu, c.ebx);  // 006AFCA1 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x006AFCAA);  // 006AFCA5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006AFCAA add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 006AFCAF mov byte ptr [esp+0x13], 0x01
    if (ua == 0) goto loc_006AFCBB;  // 006AFCB4 jz 0x006AFCBB
loc_006AFCB6:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 006AFCB6 mov byte ptr [esp+0x13], 0x00
loc_006AFCBB:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x2Cu, 0x2u);  // 006AFCBE mov dword ptr [esp+0x2C], 0x02
    if ((ua & ub) != 0) {  // 006AFCC6 jz 0x006AFCD8
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 006AFCC8 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x18u;  // 006AFCCB lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.ebx);  // 006AFCCF mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x006AFCD8);  // 006AFCD3 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x2Cu, 0x1u);  // 006AFCDB mov dword ptr [esp+0x2C], 0x01
    if ((ua & ub) != 0) {  // 006AFCE3 jz 0x006AFCF5
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 006AFCE5 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 006AFCE8 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.ebx);  // 006AFCEC mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x006AFCF5);  // 006AFCF0 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x2Cu, 0x0u);  // 006AFCF8 mov dword ptr [esp+0x2C], 0x00
    if ((ua & ub) != 0) {  // 006AFD00 jz 0x006AFD0E
        c.ecx = c.esp + 0x20u;  // 006AFD02 lea ecx, [esp+0x20]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 006AFD06 and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x006AFD0E);  // 006AFD09 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 006AFD0E mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 006AFD14 jz 0x006AFD42
        c.ecx = R32(c.esp + 0x3Cu);  // 006AFD16 mov ecx, [esp+0x3C]
        c.eax = c.esi - 0x1u;  // 006AFD1A lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006AFD1F jb 0x006AFD36
            c.ecx = c.esi + 0x3u;  // 006AFD21 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006AFD24 push ecx
            Push(c, c.esi);  // 006AFD25 push esi
            c.ecx = c.esp + 0x3Cu;  // 006AFD26 lea ecx, [esp+0x3C]
            CallAt(c, 0x00015A90, 0x006AFD2F);  // 006AFD2A call 0x00015A90
            c.edx = R32(c.esp + 0x34u);  // 006AFD2F mov edx, [esp+0x34]
            c.edi = c.edx + c.ebp * 1;  // 006AFD33 lea edi, [edx+ebp*1]
        }
        c.edi = R32(c.edi);  // 006AFD36 mov edi, [edi]
        Push(c, c.edi);  // 006AFD38 push edi
        CallAt(c, R32(0x922540u), 0x006AFD3F);  // 006AFD39 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006AFD3F add esp, 0x04
    }
    c.edx = R32(c.esp + 0x3Cu);  // 006AFD42 mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 006AFD46 inc esi
    c.ecx = 0u;  // 006AFD47 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006AFD49 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 006AFD4C add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006AFD51 setl cl
    c.eax = c.ecx;  // 006AFD54 mov eax, ecx
    if (c.eax != 0) goto loc_006AFBC0;  // 006AFD58 jnz 0x006AFBC0
    c.edi = Pop(c);  // 006AFD5E pop edi
    c.esi = Pop(c);  // 006AFD5F pop esi
loc_006AFD60:
    c.eax = R32(c.esp + 0x2Cu);  // 006AFD60 mov eax, [esp+0x2C]
    ua = c.eax;
    c.ebp = Pop(c);  // 006AFD66 pop ebp
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006AFD67 mov dword ptr [esp+0x20], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006AFD6F pop ebx
    if (ua != 0) {  // 006AFD70 jz 0x006AFD7B
        Push(c, c.eax);  // 006AFD72 push eax
        CallAt(c, 0x002F5E10, 0x006AFD78);  // 006AFD73 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AFD78 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 006AFD7B mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 006AFD7F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 006AFD86 add esp, 0x20
    return Ret(c);  // 006AFD89 ret
}

// BroLvl_omaha_beach_FinalBunkerExplode (006B05F0): calls the script interface's Scr_EndOn, ScrField_hce29c482_IsDefined, ScrField_hce29c482, BroScr_Exploder, ScrCall_ScrEnt_GetTarget, Scr_GetEntArray, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize ("final_deathorg"), ScrField_hce29c482, the script interface's Scr_QueueNotify, DynArray_Resize ("bunker_exp"), the script interface's GScr_PlaySound, DynArray_Resize ("fire_fuel_a150_xxlg_a"), the script interface's GScr_PlaySound, Scr_Free (notify hashes 0xFFFFFFFF, 0x6C85ED88); sets the level object's byte +0x4C; in an SEH frame, its script strings released
void BroLvl_omaha_beach_FinalBunkerExplode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B05F0 push 0xFFFFFFFF
    Push(c, 0x35DA0Bu);  // 006B05F2 push 0x35DA0B
    c.eax = R32(c.fs_base);  // 006B05F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B05FD push eax
    W32(c.fs_base, c.esp);  // 006B05FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006B0605 sub esp, 0x24
    Push(c, c.ebx);  // 006B0608 push ebx
    c.ebx = 0u;  // 006B0609 xor ebx, ebx
    Push(c, c.ebp);  // 006B060B push ebp
    W32(c.esp + 0xCu, c.ebx);  // 006B060C mov [esp+0x0C], ebx
    c.eax = R32(0x921F94u);  // 006B0610 mov eax, [0x00921F94]
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 006B0617 push esi
    Push(c, c.edi);  // 006B0618 push edi
    if (ua != ub) {  // 006B0619 jz 0x006B0620
        c.eax = c.eax + 0x4u;  // 006B061B add eax, 0x04
        goto loc_006B0622;  // 006B061E jmp 0x006B0622
    }
    c.eax = 0u;  // 006B0620 xor eax, eax
loc_006B0622:
    c.eax = R32(c.eax);  // 006B0622 mov eax, [eax]
    Push(c, 0x6C85ED88u);  // 006B0624 push 0x6C85ED88
    Push(c, c.eax);  // 006B0629 push eax
    CallAt(c, R32(0x922188u), 0x006B0630);  // 006B062A call [0x00922188]
    c.edi = R32(c.esp + 0x4Cu);  // 006B0630 mov edi, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 006B0634 add esp, 0x04
    c.eax = c.esp;  // 006B0637 mov eax, esp
    W32(c.eax, c.edi);  // 006B0639 mov [eax], edi
    c.eax = c.esp + 0x17u;  // 006B063B lea eax, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 006B063F mov [esp+0x24], esp
    Push(c, c.eax);  // 006B0643 push eax
    CallAt(c, 0x0018F8D0, 0x006B0649);  // 006B0644 call 0x0018F8D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006B0649 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006B064B add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_006B0920;  // 006B0650 jz 0x006B0920
    c.eax = R32(0x921F94u);  // 006B0656 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006B065D jz 0x006B0664
        c.esi = c.eax + 0x4u;  // 006B065F lea esi, [eax+0x04]
        goto loc_006B0666;  // 006B0662 jmp 0x006B0666
    }
    c.esi = 0u;  // 006B0664 xor esi, esi
loc_006B0666:
    Push(c, c.ecx);  // 006B0666 push ecx
    c.eax = c.esp;  // 006B0667 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006B0669 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 006B066D mov [eax], edi
    CallAt(c, 0x0018F890, 0x006B0674);  // 006B066F call 0x0018F890
    c.ecx = R32(c.eax);  // 006B0674 mov ecx, [eax]
    c.edx = R32(c.esi);  // 006B0676 mov edx, [esi]
    c.esp = c.esp + 0x4u;  // 006B0678 add esp, 0x04
    Push(c, c.ecx);  // 006B067B push ecx
    Push(c, c.ecx);  // 006B067C push ecx
    c.eax = c.esp;  // 006B067D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B067F mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 006B0683 mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x006B068A);  // 006B0685 call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 006B068A add esp, 0x08
    W32(c.esp + 0x28u, c.ebx);  // 006B068D mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006B0691 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006B0695 mov [esp+0x30], ebx
    c.eax = c.esp + 0x18u;  // 006B0699 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006B069D push eax
    c.ecx = c.esp + 0x48u;  // 006B069E lea ecx, [esp+0x48]
    W32(c.esp + 0x40u, c.ebx);  // 006B06A2 mov [esp+0x40], ebx
    CallAt(c, 0x00119E50, 0x006B06AB);  // 006B06A6 call 0x00119E50
    Push(c, c.ebx);  // 006B06AB push ebx
    c.edx = c.esp + 0x2Cu;  // 006B06AC lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006B06B0 push edx
    c.ecx = 0xD786B4Cu;  // 006B06B1 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 006B06B6 push ecx
    Push(c, c.eax);  // 006B06B7 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006B06B8 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x006B06C2);  // 006B06BD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B06C2 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006B06C5 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 006B06C9 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x006B06D3);  // 006B06CE call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 006B06D3 mov ecx, [esp+0x30]
    c.eax = 0u;  // 006B06D7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006B06DB setnle al
    if (c.eax == c.ebx) goto loc_006B0907;  // 006B06E0 jz 0x006B0907
    c.edi = 0u;  // 006B06E6 xor edi, edi
    c.esi = 0x1u;  // 006B06E8 mov esi, 0x01
    c.ecx = c.ecx;  // 006B06ED lea ecx, [ecx]
loc_006B06F0:
    c.ebp = c.esi - 0x1u;  // 006B06F0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006B06F5 jnb 0x006B0700
        c.eax = R32(c.esp + 0x28u);  // 006B06F7 mov eax, [esp+0x28]
        c.ecx = c.edi + c.eax * 1;  // 006B06FB lea ecx, [edi+eax*1]
        goto loc_006B0715;  // 006B06FE jmp 0x006B0715
    }
    c.ecx = c.esi + 0x3u;  // 006B0700 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006B0703 push ecx
    Push(c, c.esi);  // 006B0704 push esi
    c.ecx = c.esp + 0x30u;  // 006B0705 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006B070E);  // 006B0709 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006B070E mov edx, [esp+0x28]
    c.ecx = c.edi + c.edx * 1;  // 006B0712 lea ecx, [edi+edx*1]
loc_006B0715:
    c.eax = c.esp + 0x20u;  // 006B0715 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B0719 push eax
    CallAt(c, 0x0011A0D0, 0x006B071F);  // 006B071A call 0x0011A0D0
    c.edx = R32(c.esp + 0x14u);  // 006B071F mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 006B0723 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 006B0725 or edx, 0x01
    ua = c.ecx; ub = c.ebx;
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 006B072A mov byte ptr [esp+0x3C], 0x02
    W32(c.esp + 0x14u, c.edx);  // 006B072F mov [esp+0x14], edx
    if (ua == ub) goto loc_006B078B;  // 006B0733 jz 0x006B078B
    if (c.ebp < R32(c.esp + 0x30u)) {  // 006B0739 jnb 0x006B0743
        c.ecx = R32(c.esp + 0x28u);  // 006B073B mov ecx, [esp+0x28]
        c.ecx = c.ecx + c.edi;  // 006B073F add ecx, edi
        goto loc_006B0758;  // 006B0741 jmp 0x006B0758
    }
    c.edx = c.esi + 0x3u;  // 006B0743 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006B0746 push edx
    Push(c, c.esi);  // 006B0747 push esi
    c.ecx = c.esp + 0x30u;  // 006B0748 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006B0751);  // 006B074C call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006B0751 mov eax, [esp+0x28]
    c.ecx = c.edi + c.eax * 1;  // 006B0755 lea ecx, [edi+eax*1]
loc_006B0758:
    c.edx = c.esp + 0x1Cu;  // 006B0758 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B075C push edx
    CallAt(c, 0x0011A0D0, 0x006B0762);  // 006B075D call 0x0011A0D0
    c.edx = R32(c.esp + 0x14u);  // 006B0762 mov edx, [esp+0x14]
    c.edx = c.edx | 0x2u;  // 006B0766 or edx, 0x02
    Push(c, 0x8108F4u);  // 006B0769 push 0x8108F4
    Push(c, c.eax);  // 006B076E push eax
    W32(c.esp + 0x44u, 0x3u);  // 006B076F mov dword ptr [esp+0x44], 0x03
    W32(c.esp + 0x1Cu, c.edx);  // 006B0777 mov [esp+0x1C], edx
    CallAt(c, 0x0011D7C0, 0x006B0780);  // 006B077B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006B0780 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006B078B;  // 006B0785 jz 0x006B078B
    SetLow8(c.ebx, 0x1u);  // 006B0787 mov bl, 0x01
    goto loc_006B078D;  // 006B0789 jmp 0x006B078D
loc_006B078B:
    SetLow8(c.ebx, 0u);  // 006B078B xor bl, bl
loc_006B078D:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x2u;
    W32(c.esp + 0x3Cu, 0x2u);  // 006B0792 mov dword ptr [esp+0x3C], 0x02
    if ((ua & ub) != 0) {  // 006B079A jz 0x006B07B0
        c.eax = R32(c.esp + 0x14u);  // 006B079C mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 006B07A0 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 006B07A3 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.eax);  // 006B07A7 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x006B07B0);  // 006B07AB call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x3Cu, 0x0u);  // 006B07B5 mov dword ptr [esp+0x3C], 0x00
    if ((ua & ub) != 0) {  // 006B07BD jz 0x006B07D3
        c.eax = R32(c.esp + 0x14u);  // 006B07BF mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 006B07C3 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x20u;  // 006B07C6 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 006B07CA mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x006B07D3);  // 006B07CE call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_006B08EB;  // 006B07D5 jz 0x006B08EB
    if (c.ebp < R32(c.esp + 0x30u)) {  // 006B07DF jnb 0x006B07EA
        c.eax = R32(c.esp + 0x28u);  // 006B07E1 mov eax, [esp+0x28]
        c.ecx = c.edi + c.eax * 1;  // 006B07E5 lea ecx, [edi+eax*1]
        goto loc_006B07FF;  // 006B07E8 jmp 0x006B07FF
    }
    c.ecx = c.esi + 0x3u;  // 006B07EA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006B07ED push ecx
    Push(c, c.esi);  // 006B07EE push esi
    c.ecx = c.esp + 0x30u;  // 006B07EF lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006B07F8);  // 006B07F3 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006B07F8 mov edx, [esp+0x28]
    c.ecx = c.edi + c.edx * 1;  // 006B07FC lea ecx, [edi+edx*1]
loc_006B07FF:
    Push(c, c.ecx);  // 006B07FF push ecx
    c.ecx = R32(c.ecx);  // 006B0800 mov ecx, [ecx]
    c.eax = c.esp;  // 006B0802 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B0804 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B0808 mov [eax], ecx
    CallAt(c, 0x0018F890, 0x006B080F);  // 006B080A call 0x0018F890
    c.edx = R32(c.eax);  // 006B080F mov edx, [eax]
    c.eax = R32(0x921F94u);  // 006B0811 mov eax, [0x00921F94]
    W32(c.eax + 0x9C0u, c.edx);  // 006B0816 mov [eax+0x9C0], edx
    c.ecx = R32(0x921F94u);  // 006B081C mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x4u);  // 006B0822 mov eax, [ecx+0x04]
    Push(c, 0xB92BA45u);  // 006B0825 push 0xB92BA45
    Push(c, c.eax);  // 006B082A push eax
    CallAt(c, R32(0x9221A4u), 0x006B0831);  // 006B082B call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 006B0831 add esp, 0x0C
    Push(c, 0x817E3Cu);  // 006B0834 push 0x817E3C
    c.ecx = c.esp + 0x48u;  // 006B0839 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006B0842);  // 006B083D call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 006B0846 mov byte ptr [esp+0x3C], 0x04
    if (ua < ub) {  // 006B084B jnb 0x006B0856
        c.edx = R32(c.esp + 0x28u);  // 006B084D mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 006B0851 lea eax, [edi+edx*1]
        goto loc_006B086B;  // 006B0854 jmp 0x006B086B
    }
    c.eax = c.esi + 0x3u;  // 006B0856 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006B0859 push eax
    Push(c, c.esi);  // 006B085A push esi
    c.ecx = c.esp + 0x30u;  // 006B085B lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006B0864);  // 006B085F call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 006B0864 mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 006B0868 lea eax, [edi+ecx*1]
loc_006B086B:
    c.eax = R32(c.eax);  // 006B086B mov eax, [eax]
    Push(c, 0x0u);  // 006B086D push 0x00
    Push(c, 0x0u);  // 006B086F push 0x00
    Push(c, 0x0u);  // 006B0871 push 0x00
    c.edx = c.esp + 0x50u;  // 006B0873 lea edx, [esp+0x50]
    Push(c, c.edx);  // 006B0877 push edx
    Push(c, c.eax);  // 006B0878 push eax
    CallAt(c, R32(0x9221DCu), 0x006B087F);  // 006B0879 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B087F add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 006B0882 lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 006B0886 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x006B0890);  // 006B088B call 0x0011D640
    Push(c, 0x81601Cu);  // 006B0890 push 0x81601C
    c.ecx = c.esp + 0x1Cu;  // 006B0895 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006B089E);  // 006B0899 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 006B08A2 mov byte ptr [esp+0x3C], 0x05
    if (ua < ub) {  // 006B08A7 jnb 0x006B08B1
        c.eax = R32(c.esp + 0x28u);  // 006B08A9 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 006B08AD add eax, edi
        goto loc_006B08C6;  // 006B08AF jmp 0x006B08C6
    }
    c.ecx = c.esi + 0x3u;  // 006B08B1 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006B08B4 push ecx
    Push(c, c.esi);  // 006B08B5 push esi
    c.ecx = c.esp + 0x30u;  // 006B08B6 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006B08BF);  // 006B08BA call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006B08BF mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 006B08C3 lea eax, [edi+edx*1]
loc_006B08C6:
    c.eax = R32(c.eax);  // 006B08C6 mov eax, [eax]
    Push(c, 0x0u);  // 006B08C8 push 0x00
    Push(c, 0x0u);  // 006B08CA push 0x00
    Push(c, 0x0u);  // 006B08CC push 0x00
    c.ecx = c.esp + 0x24u;  // 006B08CE lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B08D2 push ecx
    Push(c, c.eax);  // 006B08D3 push eax
    CallAt(c, R32(0x9221DCu), 0x006B08DA);  // 006B08D4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B08DA add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006B08DD lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 006B08E1 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x006B08EB);  // 006B08E6 call 0x0011D640
loc_006B08EB:
    c.ecx = R32(c.esp + 0x30u);  // 006B08EB mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 006B08EF inc esi
    c.eax = 0u;  // 006B08F0 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006B08F2 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006B08F5 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006B08FA setl al
    c.ebx = 0u;  // 006B08FD xor ebx, ebx
    if (c.eax != 0) goto loc_006B06F0;  // 006B0901 jnz 0x006B06F0
loc_006B0907:
    c.eax = R32(c.esp + 0x28u);  // 006B0907 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006B090D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua == ub) goto loc_006B0920;  // 006B0915 jz 0x006B0920
    Push(c, c.eax);  // 006B0917 push eax
    CallAt(c, 0x002F5E10, 0x006B091D);  // 006B0918 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006B091D add esp, 0x04
loc_006B0920:
    c.ecx = R32(c.esp + 0x34u);  // 006B0920 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 006B0924 pop edi
    c.esi = Pop(c);  // 006B0925 pop esi
    c.ebp = Pop(c);  // 006B0926 pop ebp
    W32(c.fs_base, c.ecx);  // 006B0927 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B092E pop ebx
    c.esp = c.esp + 0x30u;  // 006B092F add esp, 0x30
    return Ret(c);  // 006B0932 ret
}

// BroLvl_omaheach_EntVecThreads (006B0C20): calls DynArray_Resize, Scr_StartThread_ent_vec_vec_f_TROINA (2 times)
void BroLvl_omaheach_EntVecThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 006B0C20 push ecx
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 006B0C21 mov al, byte ptr [esp+0x20]
    ua = (c.eax & 0xFF);
    c.ecx = R32(0x921F94u);  // 006B0C27 mov ecx, [0x00921F94]
    Push(c, c.esi);  // 006B0C2D push esi
    Push(c, c.edi);  // 006B0C2E push edi
    if (ua != 0) goto loc_006B0CC1;  // 006B0C2F jnz 0x006B0CC1
    c.eax = R32(c.ecx + 0xA44u);  // 006B0C35 mov eax, [ecx+0xA44]
    c.edx = 0u;  // 006B0C3B xor edx, edx
    c.esi = 0u;  // 006B0C3D xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006B0C41 setnle dl
    W32(c.esp + 0x28u, c.esi);  // 006B0C44 mov [esp+0x28], esi
    c.eax = c.edx;  // 006B0C48 mov eax, edx
    if (c.eax == 0) goto loc_006B0CC1;  // 006B0C4C jz 0x006B0CC1
    c.edi = c.edi;  // 006B0C4E mov edi, edi
loc_006B0C50:
    c.eax = R32(c.ecx + 0xA44u);  // 006B0C50 mov eax, [ecx+0xA44]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0xA3Cu;  // 006B0C58 lea edi, [ecx+0xA3C]
    if (ua >= ub) {  // 006B0C5E jb 0x006B0C6F
        c.ecx = c.esi + 0x4u;  // 006B0C60 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006B0C63 push ecx
        c.edx = c.esi + 0x1u;  // 006B0C64 lea edx, [esi+0x01]
        Push(c, c.edx);  // 006B0C67 push edx
        c.ecx = c.edi;  // 006B0C68 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006B0C6F);  // 006B0C6A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006B0C6F mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 006B0C71 lea ecx, [eax+esi*4]
    c.edx = c.esp + 0x28u;  // 006B0C74 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006B0C78 push edx
    c.eax = c.esp + 0x20u;  // 006B0C79 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B0C7D push eax
    c.edx = c.esp + 0x18u;  // 006B0C7E lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B0C82 push edx
    Push(c, c.ecx);  // 006B0C83 push ecx
    c.ecx = R32(c.ecx);  // 006B0C84 mov ecx, [ecx]
    c.eax = c.esp;  // 006B0C86 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B0C88 mov [esp+0x18], esp
    Push(c, 0x69E0C0u);  // 006B0C8C push 0x69E0C0
    Push(c, 0x0u);  // 006B0C91 push 0x00
    Push(c, 0x0u);  // 006B0C93 push 0x00
    Push(c, 0x0u);  // 006B0C95 push 0x00
    Push(c, 0x0u);  // 006B0C97 push 0x00
    W32(c.eax, c.ecx);  // 006B0C99 mov [eax], ecx
    CallAt(c, 0x00690B90, 0x006B0CA0);  // 006B0C9B call 0x00690B90
    c.ecx = R32(0x921F94u);  // 006B0CA0 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0xA44u);  // 006B0CA6 mov eax, [ecx+0xA44]
    c.esp = c.esp + 0x24u;  // 006B0CAC add esp, 0x24
    c.esi = c.esi + 1u;  // 006B0CAF inc esi
    c.edx = 0u;  // 006B0CB0 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006B0CB4 setl dl
    W32(c.esp + 0x28u, c.esi);  // 006B0CB7 mov [esp+0x28], esi
    c.eax = c.edx;  // 006B0CBB mov eax, edx
    if (c.eax != 0) goto loc_006B0C50;  // 006B0CBF jnz 0x006B0C50
loc_006B0CC1:
    c.eax = c.esp + 0x28u;  // 006B0CC1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006B0CC5 push eax
    c.edx = c.esp + 0x20u;  // 006B0CC6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B0CCA push edx
    c.eax = c.esp + 0x18u;  // 006B0CCB lea eax, [esp+0x18]
    Push(c, c.eax);  // 006B0CCF push eax
    Push(c, c.ecx);  // 006B0CD0 push ecx
    c.ecx = R32(c.ecx + 0x7F8u);  // 006B0CD1 mov ecx, [ecx+0x7F8]
    c.eax = c.esp;  // 006B0CD7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B0CD9 mov [esp+0x18], esp
    Push(c, 0x69E0C0u);  // 006B0CDD push 0x69E0C0
    Push(c, 0x0u);  // 006B0CE2 push 0x00
    Push(c, 0x0u);  // 006B0CE4 push 0x00
    Push(c, 0x0u);  // 006B0CE6 push 0x00
    Push(c, 0x0u);  // 006B0CE8 push 0x00
    W32(c.esp + 0x4Cu, 0x0u);  // 006B0CEA mov dword ptr [esp+0x4C], 0x00
    W32(c.eax, c.ecx);  // 006B0CF2 mov [eax], ecx
    CallAt(c, 0x00690B90, 0x006B0CF9);  // 006B0CF4 call 0x00690B90
    c.esp = c.esp + 0x24u;  // 006B0CF9 add esp, 0x24
    c.edi = Pop(c);  // 006B0CFC pop edi
    c.esi = Pop(c);  // 006B0CFD pop esi
    c.ecx = Pop(c);  // 006B0CFE pop ecx
    return Ret(c);  // 006B0CFF ret
}

// BroLvl_omaheach_BunkersWave1Threads (006B1F10): calls Scr_StartThread_ent_str_f_f_OMAHEACH ("bunkers_wave1"), Scr_StartThread_ent_str_f_f_OMAHEACH ("jcauto9496"); threads of BroLvl_omaha_beach_SpawnGroup; in an SEH frame, its script strings released
void BroLvl_omaheach_BunkersWave1Threads(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006B1F10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006B1F16 push 0xFFFFFFFF
    Push(c, 0x35DAE1u);  // 006B1F18 push 0x35DAE1
    Push(c, c.eax);  // 006B1F1D push eax
    c.eax = R32(0x921F94u);  // 006B1F1E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006B1F23 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006B1F2A sub esp, 0x14
    ua = c.eax;
    Push(c, c.esi);  // 006B1F2F push esi
    if (ua != 0) {  // 006B1F30 jz 0x006B1F37
        c.esi = c.eax + 0x4u;  // 006B1F32 lea esi, [eax+0x04]
        goto loc_006B1F39;  // 006B1F35 jmp 0x006B1F39
    }
    c.esi = 0u;  // 006B1F37 xor esi, esi
loc_006B1F39:
    Push(c, 0x818084u);  // 006B1F39 push 0x818084
    c.ecx = c.esp + 0x10u;  // 006B1F3E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B1F47);  // 006B1F42 call 0x0011EB50
    c.ecx = c.esp + 0x7u;  // 006B1F47 lea ecx, [esp+0x07]
    Push(c, c.ecx);  // 006B1F4B push ecx
    c.edx = c.esp + 0xCu;  // 006B1F4C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006B1F50 push edx
    Push(c, c.eax);  // 006B1F51 push eax
    Push(c, c.ecx);  // 006B1F52 push ecx
    c.ecx = R32(c.esi);  // 006B1F53 mov ecx, [esi]
    c.eax = c.esp;  // 006B1F55 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1F57 mov [esp+0x24], esp
    Push(c, 0x6A8FA0u);  // 006B1F5B push 0x6A8FA0
    Push(c, 0x0u);  // 006B1F60 push 0x00
    Push(c, 0x0u);  // 006B1F62 push 0x00
    Push(c, 0x0u);  // 006B1F64 push 0x00
    Push(c, 0x0u);  // 006B1F66 push 0x00
    W32(c.esp + 0x44u, 0x0u);  // 006B1F68 mov dword ptr [esp+0x44], 0x00
    W8(c.esp + 0x2Bu, uint8_t(0x0u));  // 006B1F70 mov byte ptr [esp+0x2B], 0x00
    W32(c.esp + 0x2Cu, 0xD786B4Cu);  // 006B1F75 mov dword ptr [esp+0x2C], 0xD786B4C
    W32(c.eax, c.ecx);  // 006B1F7D mov [eax], ecx
    CallAt(c, 0x006D0F70, 0x006B1F84);  // 006B1F7F call 0x006D0F70
    c.esp = c.esp + 0x24u;  // 006B1F84 add esp, 0x24
    c.ecx = c.esp + 0xCu;  // 006B1F87 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006B1F8B mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B1F98);  // 006B1F93 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B1F98 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B1F9F jz 0x006B1FA6
        c.esi = c.eax + 0x4u;  // 006B1FA1 lea esi, [eax+0x04]
        goto loc_006B1FA8;  // 006B1FA4 jmp 0x006B1FA8
    }
    c.esi = 0u;  // 006B1FA6 xor esi, esi
loc_006B1FA8:
    Push(c, 0x818078u);  // 006B1FA8 push 0x818078
    c.ecx = c.esp + 0x14u;  // 006B1FAD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B1FB6);  // 006B1FB1 call 0x0011EB50
    c.edx = c.esp + 0x7u;  // 006B1FB6 lea edx, [esp+0x07]
    Push(c, c.edx);  // 006B1FBA push edx
    c.edx = R32(c.esi);  // 006B1FBB mov edx, [esi]
    c.ecx = c.esp + 0x10u;  // 006B1FBD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B1FC1 push ecx
    Push(c, c.eax);  // 006B1FC2 push eax
    Push(c, c.ecx);  // 006B1FC3 push ecx
    c.eax = c.esp;  // 006B1FC4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1FC6 mov [esp+0x24], esp
    Push(c, 0x6A8FA0u);  // 006B1FCA push 0x6A8FA0
    Push(c, 0x0u);  // 006B1FCF push 0x00
    Push(c, 0x0u);  // 006B1FD1 push 0x00
    Push(c, 0x0u);  // 006B1FD3 push 0x00
    Push(c, 0x0u);  // 006B1FD5 push 0x00
    W32(c.esp + 0x44u, 0x1u);  // 006B1FD7 mov dword ptr [esp+0x44], 0x01
    W8(c.esp + 0x2Bu, uint8_t(0x0u));  // 006B1FDF mov byte ptr [esp+0x2B], 0x00
    W32(c.esp + 0x30u, 0xD786B4Cu);  // 006B1FE4 mov dword ptr [esp+0x30], 0xD786B4C
    W32(c.eax, c.edx);  // 006B1FEC mov [eax], edx
    CallAt(c, 0x006D0F70, 0x006B1FF3);  // 006B1FEE call 0x006D0F70
    c.esp = c.esp + 0x24u;  // 006B1FF3 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 006B1FF6 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006B1FFA mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B2007);  // 006B2002 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006B2007 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006B200B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006B2012 pop esi
    c.esp = c.esp + 0x20u;  // 006B2013 add esp, 0x20
    return Ret(c);  // 006B2016 ret
}

// BroLvl_omaheach_DeleteBunkers (006B4490): calls Scr_GetEntArray ("delete_bunkers"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFAE0, Scr_Free; sets the level object's byte +0x30; in an SEH frame, its script strings released
void BroLvl_omaheach_DeleteBunkers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B4490 push 0xFFFFFFFF
    Push(c, 0x35DDFDu);  // 006B4492 push 0x35DDFD
    c.eax = R32(c.fs_base);  // 006B4497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B449D push eax
    W32(c.fs_base, c.esp);  // 006B449E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006B44A5 sub esp, 0x14
    Push(c, c.ebx);  // 006B44A8 push ebx
    c.ebx = 0u;  // 006B44A9 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 006B44AB mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006B44AF mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006B44B3 mov [esp+0x14], ebx
    Push(c, 0x818408u);  // 006B44B7 push 0x818408
    c.ecx = c.esp + 0x8u;  // 006B44BC lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 006B44C0 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x006B44C9);  // 006B44C4 call 0x0011EB50
    Push(c, c.ebx);  // 006B44C9 push ebx
    c.ecx = c.esp + 0x10u;  // 006B44CA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B44CE push ecx
    c.eax = 0x2D36ED4Eu;  // 006B44CF mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B44D4 push eax
    c.edx = c.esp + 0x10u;  // 006B44D5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B44D9 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006B44DA mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x006B44E4);  // 006B44DF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B44E4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B44E7 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B44EB mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B44F4);  // 006B44EF call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B44F4 sub esp, 0x0C
    c.ecx = c.esp;  // 006B44F7 mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B44F9 lea eax, [esp+0x18]
    W32(c.esp + 0x14u, c.esp);  // 006B44FD mov [esp+0x14], esp
    Push(c, c.eax);  // 006B4501 push eax
    W32(c.ecx, c.ebx);  // 006B4502 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B4504 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B4507 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B450F);  // 006B450A call 0x0045C270
    CallAt(c, 0x006AFAE0, 0x006B4514);  // 006B450F call 0x006AFAE0
    c.eax = R32(c.esp + 0x18u);  // 006B4514 mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 006B4518 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006B451D mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 006B4525 jz 0x006B4530
        Push(c, c.eax);  // 006B4527 push eax
        CallAt(c, 0x002F5E10, 0x006B452D);  // 006B4528 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B452D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 006B4530 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006B4534 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B453B pop ebx
    c.esp = c.esp + 0x20u;  // 006B453C add esp, 0x20
    return Ret(c);  // 006B453F ret
}

// BroLvl_omaha_beach_DeleteMidDepot (006B45F0): calls Scr_GetEntArray ("delete_mid_depot"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFAE0, Scr_GetEntArray ("nest_1"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFAE0, Scr_GetEntArray ("nest_1_extra"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFAE0, Scr_GetEntArray ("bunker_1_squad_2"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFAE0, Scr_GetEntArray ("delete_warehouse"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFAE0, Scr_Free; sets the level object's byte +0x30; in an SEH frame, its script strings released
void BroLvl_omaha_beach_DeleteMidDepot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B45F0 push 0xFFFFFFFF
    Push(c, 0x35DE51u);  // 006B45F2 push 0x35DE51
    c.eax = R32(c.fs_base);  // 006B45F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B45FD push eax
    W32(c.fs_base, c.esp);  // 006B45FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006B4605 sub esp, 0x14
    Push(c, c.ebx);  // 006B4608 push ebx
    c.ebx = 0u;  // 006B4609 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 006B460B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006B460F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006B4613 mov [esp+0x14], ebx
    Push(c, 0x818458u);  // 006B4617 push 0x818458
    c.ecx = c.esp + 0x8u;  // 006B461C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 006B4620 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x006B4629);  // 006B4624 call 0x0011EB50
    Push(c, c.ebx);  // 006B4629 push ebx
    c.ecx = c.esp + 0x10u;  // 006B462A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B462E push ecx
    c.eax = 0x2D36ED4Eu;  // 006B462F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B4634 push eax
    c.edx = c.esp + 0x10u;  // 006B4635 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B4639 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006B463A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x006B4644);  // 006B463F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B4644 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B4647 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B464B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B4654);  // 006B464F call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B4654 sub esp, 0x0C
    c.ecx = c.esp;  // 006B4657 mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B4659 lea eax, [esp+0x18]
    W32(c.esp + 0x10u, c.esp);  // 006B465D mov [esp+0x10], esp
    Push(c, c.eax);  // 006B4661 push eax
    W32(c.ecx, c.ebx);  // 006B4662 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B4664 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B4667 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B466F);  // 006B466A call 0x0045C270
    CallAt(c, 0x006AFAE0, 0x006B4674);  // 006B466F call 0x006AFAE0
    c.esp = c.esp + 0xCu;  // 006B4674 add esp, 0x0C
    Push(c, 0x818450u);  // 006B4677 push 0x818450
    c.ecx = c.esp + 0x8u;  // 006B467C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006B4685);  // 006B4680 call 0x0011EB50
    Push(c, c.ebx);  // 006B4685 push ebx
    c.ecx = c.esp + 0x10u;  // 006B4686 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B468A push ecx
    c.eax = 0x2D36ED4Eu;  // 006B468B mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B4690 push eax
    c.edx = c.esp + 0x10u;  // 006B4691 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B4695 push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006B4696 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011F5D0, 0x006B46A0);  // 006B469B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B46A0 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B46A3 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B46A7 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B46B0);  // 006B46AB call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B46B0 sub esp, 0x0C
    c.ecx = c.esp;  // 006B46B3 mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B46B5 lea eax, [esp+0x18]
    W32(c.esp + 0x10u, c.esp);  // 006B46B9 mov [esp+0x10], esp
    Push(c, c.eax);  // 006B46BD push eax
    W32(c.ecx, c.ebx);  // 006B46BE mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B46C0 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B46C3 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B46CB);  // 006B46C6 call 0x0045C270
    CallAt(c, 0x006AFAE0, 0x006B46D0);  // 006B46CB call 0x006AFAE0
    c.esp = c.esp + 0xCu;  // 006B46D0 add esp, 0x0C
    Push(c, 0x818440u);  // 006B46D3 push 0x818440
    c.ecx = c.esp + 0x8u;  // 006B46D8 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006B46E1);  // 006B46DC call 0x0011EB50
    Push(c, c.ebx);  // 006B46E1 push ebx
    c.ecx = c.esp + 0x10u;  // 006B46E2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B46E6 push ecx
    c.eax = 0x2D36ED4Eu;  // 006B46E7 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B46EC push eax
    c.edx = c.esp + 0x10u;  // 006B46ED lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B46F1 push edx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 006B46F2 mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011F5D0, 0x006B46FC);  // 006B46F7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B46FC add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B46FF lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B4703 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B470C);  // 006B4707 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B470C sub esp, 0x0C
    c.ecx = c.esp;  // 006B470F mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B4711 lea eax, [esp+0x18]
    W32(c.esp + 0x10u, c.esp);  // 006B4715 mov [esp+0x10], esp
    Push(c, c.eax);  // 006B4719 push eax
    W32(c.ecx, c.ebx);  // 006B471A mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B471C mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B471F mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B4727);  // 006B4722 call 0x0045C270
    CallAt(c, 0x006AFAE0, 0x006B472C);  // 006B4727 call 0x006AFAE0
    c.esp = c.esp + 0xCu;  // 006B472C add esp, 0x0C
    Push(c, 0x81842Cu);  // 006B472F push 0x81842C
    c.ecx = c.esp + 0x8u;  // 006B4734 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006B473D);  // 006B4738 call 0x0011EB50
    Push(c, c.ebx);  // 006B473D push ebx
    c.ecx = c.esp + 0x10u;  // 006B473E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B4742 push ecx
    c.eax = 0x2D36ED4Eu;  // 006B4743 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B4748 push eax
    c.edx = c.esp + 0x10u;  // 006B4749 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B474D push edx
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 006B474E mov byte ptr [esp+0x30], 0x04
    CallAt(c, 0x0011F5D0, 0x006B4758);  // 006B4753 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B4758 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B475B lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B475F mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B4768);  // 006B4763 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B4768 sub esp, 0x0C
    c.ecx = c.esp;  // 006B476B mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B476D lea eax, [esp+0x18]
    W32(c.esp + 0x10u, c.esp);  // 006B4771 mov [esp+0x10], esp
    Push(c, c.eax);  // 006B4775 push eax
    W32(c.ecx, c.ebx);  // 006B4776 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B4778 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B477B mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B4783);  // 006B477E call 0x0045C270
    CallAt(c, 0x006AFAE0, 0x006B4788);  // 006B4783 call 0x006AFAE0
    c.esp = c.esp + 0xCu;  // 006B4788 add esp, 0x0C
    Push(c, 0x818418u);  // 006B478B push 0x818418
    c.ecx = c.esp + 0x8u;  // 006B4790 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006B4799);  // 006B4794 call 0x0011EB50
    Push(c, c.ebx);  // 006B4799 push ebx
    c.ecx = c.esp + 0x10u;  // 006B479A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B479E push ecx
    c.eax = 0x2D36ED4Eu;  // 006B479F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B47A4 push eax
    c.edx = c.esp + 0x10u;  // 006B47A5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B47A9 push edx
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 006B47AA mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011F5D0, 0x006B47B4);  // 006B47AF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B47B4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B47B7 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B47BB mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B47C4);  // 006B47BF call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B47C4 sub esp, 0x0C
    c.ecx = c.esp;  // 006B47C7 mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B47C9 lea eax, [esp+0x18]
    W32(c.esp + 0x14u, c.esp);  // 006B47CD mov [esp+0x14], esp
    Push(c, c.eax);  // 006B47D1 push eax
    W32(c.ecx, c.ebx);  // 006B47D2 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B47D4 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B47D7 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B47DF);  // 006B47DA call 0x0045C270
    CallAt(c, 0x006AFAE0, 0x006B47E4);  // 006B47DF call 0x006AFAE0
    c.eax = R32(c.esp + 0x18u);  // 006B47E4 mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 006B47E8 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006B47ED mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 006B47F5 jz 0x006B4800
        Push(c, c.eax);  // 006B47F7 push eax
        CallAt(c, 0x002F5E10, 0x006B47FD);  // 006B47F8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B47FD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 006B4800 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006B4804 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B480B pop ebx
    c.esp = c.esp + 0x20u;  // 006B480C add esp, 0x20
    return Ret(c);  // 006B480F ret
}

// BroLvl_omaha_beach_DeleteEndDepot (006B4810): calls Scr_GetEntArray ("delete_end_depot"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFAE0, Scr_GetEntArray ("mid_trench_guys"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFAE0, Scr_GetEntArray ("mid_trench_guys_more"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFAE0, Scr_GetEntArray ("2nd_88_bunker_top_flak"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFAE0, the script interface's GScr_FreeSound, Scr_Free; sets the level object's byte +0x30; in an SEH frame, its script strings released
void BroLvl_omaha_beach_DeleteEndDepot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B4810 push 0xFFFFFFFF
    Push(c, 0x35DE83u);  // 006B4812 push 0x35DE83
    c.eax = R32(c.fs_base);  // 006B4817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B481D push eax
    W32(c.fs_base, c.esp);  // 006B481E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006B4825 sub esp, 0x14
    Push(c, c.ebx);  // 006B4828 push ebx
    c.ebx = 0u;  // 006B4829 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 006B482B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006B482F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006B4833 mov [esp+0x14], ebx
    Push(c, 0x818484u);  // 006B4837 push 0x818484
    c.ecx = c.esp + 0x8u;  // 006B483C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 006B4840 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x006B4849);  // 006B4844 call 0x0011EB50
    Push(c, c.ebx);  // 006B4849 push ebx
    c.ecx = c.esp + 0x10u;  // 006B484A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B484E push ecx
    c.eax = 0x2D36ED4Eu;  // 006B484F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B4854 push eax
    c.edx = c.esp + 0x10u;  // 006B4855 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B4859 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006B485A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x006B4864);  // 006B485F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B4864 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B4867 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B486B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B4874);  // 006B486F call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B4874 sub esp, 0x0C
    c.ecx = c.esp;  // 006B4877 mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B4879 lea eax, [esp+0x18]
    W32(c.esp + 0x10u, c.esp);  // 006B487D mov [esp+0x10], esp
    Push(c, c.eax);  // 006B4881 push eax
    W32(c.ecx, c.ebx);  // 006B4882 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B4884 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B4887 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B488F);  // 006B488A call 0x0045C270
    CallAt(c, 0x006AFAE0, 0x006B4894);  // 006B488F call 0x006AFAE0
    c.esp = c.esp + 0xCu;  // 006B4894 add esp, 0x0C
    Push(c, 0x817CE0u);  // 006B4897 push 0x817CE0
    c.ecx = c.esp + 0x8u;  // 006B489C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006B48A5);  // 006B48A0 call 0x0011EB50
    Push(c, c.ebx);  // 006B48A5 push ebx
    c.ecx = c.esp + 0x10u;  // 006B48A6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B48AA push ecx
    c.eax = 0x2D36ED4Eu;  // 006B48AB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B48B0 push eax
    c.edx = c.esp + 0x10u;  // 006B48B1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B48B5 push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006B48B6 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011F5D0, 0x006B48C0);  // 006B48BB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B48C0 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B48C3 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B48C7 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B48D0);  // 006B48CB call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B48D0 sub esp, 0x0C
    c.ecx = c.esp;  // 006B48D3 mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B48D5 lea eax, [esp+0x18]
    W32(c.esp + 0x10u, c.esp);  // 006B48D9 mov [esp+0x10], esp
    Push(c, c.eax);  // 006B48DD push eax
    W32(c.ecx, c.ebx);  // 006B48DE mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B48E0 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B48E3 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B48EB);  // 006B48E6 call 0x0045C270
    CallAt(c, 0x006AFAE0, 0x006B48F0);  // 006B48EB call 0x006AFAE0
    c.esp = c.esp + 0xCu;  // 006B48F0 add esp, 0x0C
    Push(c, 0x817C78u);  // 006B48F3 push 0x817C78
    c.ecx = c.esp + 0x8u;  // 006B48F8 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006B4901);  // 006B48FC call 0x0011EB50
    Push(c, c.ebx);  // 006B4901 push ebx
    c.ecx = c.esp + 0x10u;  // 006B4902 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B4906 push ecx
    c.eax = 0x2D36ED4Eu;  // 006B4907 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B490C push eax
    c.edx = c.esp + 0x10u;  // 006B490D lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B4911 push edx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 006B4912 mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011F5D0, 0x006B491C);  // 006B4917 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B491C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B491F lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B4923 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B492C);  // 006B4927 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B492C sub esp, 0x0C
    c.ecx = c.esp;  // 006B492F mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B4931 lea eax, [esp+0x18]
    W32(c.esp + 0x10u, c.esp);  // 006B4935 mov [esp+0x10], esp
    Push(c, c.eax);  // 006B4939 push eax
    W32(c.ecx, c.ebx);  // 006B493A mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B493C mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B493F mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B4947);  // 006B4942 call 0x0045C270
    CallAt(c, 0x006AFAE0, 0x006B494C);  // 006B4947 call 0x006AFAE0
    c.esp = c.esp + 0xCu;  // 006B494C add esp, 0x0C
    Push(c, 0x81846Cu);  // 006B494F push 0x81846C
    c.ecx = c.esp + 0x8u;  // 006B4954 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006B495D);  // 006B4958 call 0x0011EB50
    Push(c, c.ebx);  // 006B495D push ebx
    c.ecx = c.esp + 0x10u;  // 006B495E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B4962 push ecx
    c.eax = 0x2D36ED4Eu;  // 006B4963 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B4968 push eax
    c.edx = c.esp + 0x10u;  // 006B4969 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B496D push edx
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 006B496E mov byte ptr [esp+0x30], 0x04
    CallAt(c, 0x0011F5D0, 0x006B4978);  // 006B4973 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B4978 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B497B lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B497F mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B4988);  // 006B4983 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B4988 sub esp, 0x0C
    c.ecx = c.esp;  // 006B498B mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B498D lea eax, [esp+0x18]
    W32(c.esp + 0x14u, c.esp);  // 006B4991 mov [esp+0x14], esp
    Push(c, c.eax);  // 006B4995 push eax
    W32(c.ecx, c.ebx);  // 006B4996 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B4998 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B499B mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B49A3);  // 006B499E call 0x0045C270
    CallAt(c, 0x006AFAE0, 0x006B49A8);  // 006B49A3 call 0x006AFAE0
    c.ecx = R32(0x921F94u);  // 006B49A8 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0xA28u);  // 006B49AE mov eax, [ecx+0xA28]
    Push(c, c.eax);  // 006B49B4 push eax
    CallAt(c, R32(0x9221F4u), 0x006B49BB);  // 006B49B5 call [0x009221F4]
    c.eax = R32(c.esp + 0x1Cu);  // 006B49BB mov eax, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 006B49BF add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006B49C4 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 006B49CC jz 0x006B49D7
        Push(c, c.eax);  // 006B49CE push eax
        CallAt(c, 0x002F5E10, 0x006B49D4);  // 006B49CF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B49D4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 006B49D7 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006B49DB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B49E2 pop ebx
    c.esp = c.esp + 0x20u;  // 006B49E3 add esp, 0x20
    return Ret(c);  // 006B49E6 ret
}

// BroLvl_omaheach_Start_beach_Event10RadioCall_Etc (006B6E40): calls Scr_StartThreadFunctor1 (6 times); threads of BroLvl_omaha_beach_Event10RadioCall, BroLvl_omaha_beach_Event11RescueSquad, BroLvl_omaha_beach_Event12ChurchGun, BroLvl_omaha_beach_ChurchGunUseTank
void BroLvl_omaheach_Start_beach_Event10RadioCall_Etc(X86Context& c) {
    c.eax = R32(0x921F94u);  // 006B6E40 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B6E47 jz 0x006B6E4E
        c.ecx = c.eax + 0x4u;  // 006B6E49 lea ecx, [eax+0x04]
        goto loc_006B6E50;  // 006B6E4C jmp 0x006B6E50
    }
    c.ecx = 0u;  // 006B6E4E xor ecx, ecx
loc_006B6E50:
    Push(c, c.ecx);  // 006B6E50 push ecx
    c.ecx = R32(c.ecx);  // 006B6E51 mov ecx, [ecx]
    c.eax = c.esp;  // 006B6E53 mov eax, esp
    Push(c, 0x69B600u);  // 006B6E55 push 0x69B600
    Push(c, 0x0u);  // 006B6E5A push 0x00
    Push(c, 0x0u);  // 006B6E5C push 0x00
    Push(c, 0x0u);  // 006B6E5E push 0x00
    Push(c, 0x0u);  // 006B6E60 push 0x00
    W32(c.eax, c.ecx);  // 006B6E62 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006B6E69);  // 006B6E64 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006B6E69 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B6E6E add esp, 0x18
    if (c.eax != 0) {  // 006B6E73 jz 0x006B6E7A
        c.ecx = c.eax + 0x4u;  // 006B6E75 lea ecx, [eax+0x04]
        goto loc_006B6E7C;  // 006B6E78 jmp 0x006B6E7C
    }
    c.ecx = 0u;  // 006B6E7A xor ecx, ecx
loc_006B6E7C:
    c.edx = R32(c.ecx);  // 006B6E7C mov edx, [ecx]
    Push(c, c.ecx);  // 006B6E7E push ecx
    c.eax = c.esp;  // 006B6E7F mov eax, esp
    Push(c, 0x6B2D40u);  // 006B6E81 push 0x6B2D40
    Push(c, 0x0u);  // 006B6E86 push 0x00
    Push(c, 0x0u);  // 006B6E88 push 0x00
    Push(c, 0x0u);  // 006B6E8A push 0x00
    Push(c, 0x0u);  // 006B6E8C push 0x00
    W32(c.eax, c.edx);  // 006B6E8E mov [eax], edx
    CallAt(c, 0x0011A910, 0x006B6E95);  // 006B6E90 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006B6E95 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B6E9A add esp, 0x18
    if (c.eax != 0) {  // 006B6E9F jz 0x006B6EA6
        c.ecx = c.eax + 0x4u;  // 006B6EA1 lea ecx, [eax+0x04]
        goto loc_006B6EA8;  // 006B6EA4 jmp 0x006B6EA8
    }
    c.ecx = 0u;  // 006B6EA6 xor ecx, ecx
loc_006B6EA8:
    Push(c, c.ecx);  // 006B6EA8 push ecx
    c.ecx = R32(c.ecx);  // 006B6EA9 mov ecx, [ecx]
    c.eax = c.esp;  // 006B6EAB mov eax, esp
    Push(c, 0x69B910u);  // 006B6EAD push 0x69B910
    Push(c, 0x0u);  // 006B6EB2 push 0x00
    Push(c, 0x0u);  // 006B6EB4 push 0x00
    Push(c, 0x0u);  // 006B6EB6 push 0x00
    Push(c, 0x0u);  // 006B6EB8 push 0x00
    W32(c.eax, c.ecx);  // 006B6EBA mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006B6EC1);  // 006B6EBC call 0x0011A910
    c.eax = R32(0x921F94u);  // 006B6EC1 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B6EC6 add esp, 0x18
    if (c.eax != 0) {  // 006B6ECB jz 0x006B6ED2
        c.ecx = c.eax + 0x4u;  // 006B6ECD lea ecx, [eax+0x04]
        goto loc_006B6ED4;  // 006B6ED0 jmp 0x006B6ED4
    }
    c.ecx = 0u;  // 006B6ED2 xor ecx, ecx
loc_006B6ED4:
    c.edx = R32(c.ecx);  // 006B6ED4 mov edx, [ecx]
    Push(c, c.ecx);  // 006B6ED6 push ecx
    c.eax = c.esp;  // 006B6ED7 mov eax, esp
    Push(c, 0x69BC20u);  // 006B6ED9 push 0x69BC20
    Push(c, 0x0u);  // 006B6EDE push 0x00
    Push(c, 0x0u);  // 006B6EE0 push 0x00
    Push(c, 0x0u);  // 006B6EE2 push 0x00
    Push(c, 0x0u);  // 006B6EE4 push 0x00
    W32(c.eax, c.edx);  // 006B6EE6 mov [eax], edx
    CallAt(c, 0x0011A910, 0x006B6EED);  // 006B6EE8 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006B6EED mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B6EF2 add esp, 0x18
    if (c.eax != 0) {  // 006B6EF7 jz 0x006B6EFE
        c.ecx = c.eax + 0x4u;  // 006B6EF9 lea ecx, [eax+0x04]
        goto loc_006B6F00;  // 006B6EFC jmp 0x006B6F00
    }
    c.ecx = 0u;  // 006B6EFE xor ecx, ecx
loc_006B6F00:
    Push(c, c.ecx);  // 006B6F00 push ecx
    c.ecx = R32(c.ecx);  // 006B6F01 mov ecx, [ecx]
    c.eax = c.esp;  // 006B6F03 mov eax, esp
    Push(c, 0x69BA80u);  // 006B6F05 push 0x69BA80
    Push(c, 0x0u);  // 006B6F0A push 0x00
    Push(c, 0x0u);  // 006B6F0C push 0x00
    Push(c, 0x0u);  // 006B6F0E push 0x00
    Push(c, 0x0u);  // 006B6F10 push 0x00
    W32(c.eax, c.ecx);  // 006B6F12 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006B6F19);  // 006B6F14 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006B6F19 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B6F1E add esp, 0x18
    if (c.eax != 0) {  // 006B6F23 jz 0x006B6F2A
        c.eax = c.eax + 0x4u;  // 006B6F25 add eax, 0x04
        goto loc_006B6F2C;  // 006B6F28 jmp 0x006B6F2C
    }
    c.eax = 0u;  // 006B6F2A xor eax, eax
loc_006B6F2C:
    c.edx = R32(c.eax);  // 006B6F2C mov edx, [eax]
    Push(c, c.ecx);  // 006B6F2E push ecx
    c.ecx = c.esp;  // 006B6F2F mov ecx, esp
    Push(c, 0x69BDF0u);  // 006B6F31 push 0x69BDF0
    Push(c, 0x0u);  // 006B6F36 push 0x00
    Push(c, 0x0u);  // 006B6F38 push 0x00
    Push(c, 0x0u);  // 006B6F3A push 0x00
    Push(c, 0x0u);  // 006B6F3C push 0x00
    W32(c.ecx, c.edx);  // 006B6F3E mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006B6F45);  // 006B6F40 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006B6F45 add esp, 0x18
    return Ret(c);  // 006B6F48 ret
}

// BroLvl_omaheach_BeachDrone0Threads (006B6F50): calls Scr_GetEntArray ("beach_drone0"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), Scr_Free; sets the level object's byte +0x44; threads of BroScr_DronePathsStartAllCall_6; in an SEH frame, its script strings released
void BroLvl_omaheach_BeachDrone0Threads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B6F50 push 0xFFFFFFFF
    Push(c, 0x35E0D9u);  // 006B6F52 push 0x35E0D9
    c.eax = R32(c.fs_base);  // 006B6F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B6F5D push eax
    W32(c.fs_base, c.esp);  // 006B6F5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006B6F65 sub esp, 0x24
    Push(c, c.ebx);  // 006B6F68 push ebx
    c.ebx = 0u;  // 006B6F69 xor ebx, ebx
    Push(c, c.esi);  // 006B6F6B push esi
    W32(c.esp + 0x20u, c.ebx);  // 006B6F6C mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006B6F70 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006B6F74 mov [esp+0x28], ebx
    Push(c, 0x8185E0u);  // 006B6F78 push 0x8185E0
    c.ecx = c.esp + 0x10u;  // 006B6F7D lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 006B6F81 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x006B6F8A);  // 006B6F85 call 0x0011EB50
    Push(c, c.ebx);  // 006B6F8A push ebx
    c.ecx = c.esp + 0x24u;  // 006B6F8B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B6F8F push ecx
    c.eax = 0xD786B4Cu;  // 006B6F90 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B6F95 push eax
    c.edx = c.esp + 0x18u;  // 006B6F96 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B6F9A push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 006B6F9B mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x006B6FA5);  // 006B6FA0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B6FA5 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006B6FA8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006B6FAC mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006B6FB5);  // 006B6FB0 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B6FB5 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006B6FBC jz 0x006B6FC3
        c.esi = c.eax + 0x4u;  // 006B6FBE lea esi, [eax+0x04]
        goto loc_006B6FC5;  // 006B6FC1 jmp 0x006B6FC5
    }
    c.esi = 0u;  // 006B6FC3 xor esi, esi
loc_006B6FC5:
    Push(c, 0x7F6644u);  // 006B6FC5 push 0x7F6644
    c.ecx = c.esp + 0x1Cu;  // 006B6FCA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006B6FD3);  // 006B6FCE call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 006B6FD3 movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0xBu;  // 006B6FDB lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 006B6FDF push ecx
    c.edx = c.esp + 0x10u;  // 006B6FE0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B6FE4 push edx
    c.ecx = c.esp + 0x18u;  // 006B6FE5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B6FE9 push ecx
    c.edx = c.esp + 0x20u;  // 006B6FEA lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B6FEE push edx
    Push(c, c.eax);  // 006B6FEF push eax
    c.eax = c.esp + 0x34u;  // 006B6FF0 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006B6FF4 push eax
    Push(c, c.ecx);  // 006B6FF5 push ecx
    c.ecx = R32(c.esi);  // 006B6FF6 mov ecx, [esi]
    c.eax = c.esp;  // 006B6FF8 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B6FFA mov [esp+0x38], esp
    Push(c, 0x173710u);  // 006B6FFE push 0x173710
    Push(c, c.ebx);  // 006B7003 push ebx
    Push(c, c.ebx);  // 006B7004 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006B7005 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006B700B movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebx);  // 006B7013 push ebx
    Push(c, c.ebx);  // 006B7014 push ebx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 006B7015 mov byte ptr [esp+0x64], 0x02
    W8(c.esp + 0x3Bu, uint8_t((c.ebx & 0xFF)));  // 006B701A mov byte ptr [esp+0x3B], bl
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006B701E movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, 0x1u);  // 006B7024 mov dword ptr [esp+0x44], 0x01
    W32(c.eax, c.ecx);  // 006B702C mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006B7033);  // 006B702E call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006B7033 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 006B7036 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006B703A mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006B7043);  // 006B703E call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006B7043 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006B7049 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 006B7051 jz 0x006B705C
        Push(c, c.eax);  // 006B7053 push eax
        CallAt(c, 0x002F5E10, 0x006B7059);  // 006B7054 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B7059 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006B705C mov ecx, [esp+0x2C]
    c.esi = Pop(c);  // 006B7060 pop esi
    W32(c.fs_base, c.ecx);  // 006B7061 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B7068 pop ebx
    c.esp = c.esp + 0x30u;  // 006B7069 add esp, 0x30
    return Ret(c);  // 006B706C ret
}

// BroLvl_omaha_beach_DepotDrones (006B7D70): calls Scr_GetEntArray ("depot_drones_1"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), Scr_GetEntArray ("depot_drones_0"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), Scr_Free; sets the level object's bytes +0x44, +0x3B, +0x3B; threads of BroScr_DronePathsStartAllCall_6; in an SEH frame, its script strings released
void BroLvl_omaha_beach_DepotDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B7D70 push 0xFFFFFFFF
    Push(c, 0x35E1F7u);  // 006B7D72 push 0x35E1F7
    c.eax = R32(c.fs_base);  // 006B7D77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B7D7D push eax
    W32(c.fs_base, c.esp);  // 006B7D7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006B7D85 sub esp, 0x24
    Push(c, c.ebx);  // 006B7D88 push ebx
    c.ebx = 0u;  // 006B7D89 xor ebx, ebx
    Push(c, c.esi);  // 006B7D8B push esi
    W32(c.esp + 0x20u, c.ebx);  // 006B7D8C mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006B7D90 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006B7D94 mov [esp+0x28], ebx
    Push(c, 0x818750u);  // 006B7D98 push 0x818750
    c.ecx = c.esp + 0x10u;  // 006B7D9D lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 006B7DA1 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x006B7DAA);  // 006B7DA5 call 0x0011EB50
    Push(c, c.ebx);  // 006B7DAA push ebx
    c.ecx = c.esp + 0x24u;  // 006B7DAB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B7DAF push ecx
    c.eax = 0xD786B4Cu;  // 006B7DB0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B7DB5 push eax
    c.edx = c.esp + 0x18u;  // 006B7DB6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B7DBA push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 006B7DBB mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x006B7DC5);  // 006B7DC0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B7DC5 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006B7DC8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006B7DCC mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006B7DD5);  // 006B7DD0 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B7DD5 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006B7DDC jz 0x006B7DE3
        c.esi = c.eax + 0x4u;  // 006B7DDE lea esi, [eax+0x04]
        goto loc_006B7DE5;  // 006B7DE1 jmp 0x006B7DE5
    }
    c.esi = 0u;  // 006B7DE3 xor esi, esi
loc_006B7DE5:
    Push(c, 0x7F6644u);  // 006B7DE5 push 0x7F6644
    c.ecx = c.esp + 0x1Cu;  // 006B7DEA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006B7DF3);  // 006B7DEE call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006B7DF3 movss xmm0, dword ptr [0x0083EC9C]
    c.ecx = c.esp + 0xBu;  // 006B7DFB lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 006B7DFF push ecx
    c.edx = c.esp + 0x10u;  // 006B7E00 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B7E04 push edx
    c.ecx = c.esp + 0x18u;  // 006B7E05 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B7E09 push ecx
    c.edx = c.esp + 0x20u;  // 006B7E0A lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B7E0E push edx
    Push(c, c.eax);  // 006B7E0F push eax
    c.eax = c.esp + 0x34u;  // 006B7E10 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006B7E14 push eax
    Push(c, c.ecx);  // 006B7E15 push ecx
    c.ecx = R32(c.esi);  // 006B7E16 mov ecx, [esi]
    c.eax = c.esp;  // 006B7E18 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B7E1A mov [esp+0x38], esp
    Push(c, 0x173710u);  // 006B7E1E push 0x173710
    Push(c, c.ebx);  // 006B7E23 push ebx
    Push(c, c.ebx);  // 006B7E24 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006B7E25 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 006B7E2B movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 006B7E33 push ebx
    Push(c, c.ebx);  // 006B7E34 push ebx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 006B7E35 mov byte ptr [esp+0x64], 0x02
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 006B7E3A mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006B7E3F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 006B7E45 mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 006B7E49 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006B7E50);  // 006B7E4B call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006B7E50 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 006B7E53 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006B7E57 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006B7E60);  // 006B7E5B call 0x0011D640
    Push(c, 0x818740u);  // 006B7E60 push 0x818740
    c.ecx = c.esp + 0x10u;  // 006B7E65 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B7E6E);  // 006B7E69 call 0x0011EB50
    Push(c, c.ebx);  // 006B7E6E push ebx
    c.edx = c.esp + 0x24u;  // 006B7E6F lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B7E73 push edx
    c.eax = 0xD786B4Cu;  // 006B7E74 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B7E79 push eax
    c.eax = c.esp + 0x18u;  // 006B7E7A lea eax, [esp+0x18]
    Push(c, c.eax);  // 006B7E7E push eax
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 006B7E7F mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011F5D0, 0x006B7E89);  // 006B7E84 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B7E89 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006B7E8C lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006B7E90 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006B7E99);  // 006B7E94 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B7E99 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006B7EA0 jz 0x006B7EA7
        c.esi = c.eax + 0x4u;  // 006B7EA2 lea esi, [eax+0x04]
        goto loc_006B7EA9;  // 006B7EA5 jmp 0x006B7EA9
    }
    c.esi = 0u;  // 006B7EA7 xor esi, esi
loc_006B7EA9:
    Push(c, 0x7F6644u);  // 006B7EA9 push 0x7F6644
    c.ecx = c.esp + 0x10u;  // 006B7EAE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B7EB7);  // 006B7EB2 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006B7EB7 movss xmm0, dword ptr [0x0083EC9C]
    c.ecx = c.esp + 0xBu;  // 006B7EBF lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 006B7EC3 push ecx
    c.edx = c.esp + 0x1Cu;  // 006B7EC4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B7EC8 push edx
    c.ecx = c.esp + 0x1Cu;  // 006B7EC9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B7ECD push ecx
    c.edx = c.esp + 0x1Cu;  // 006B7ECE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B7ED2 push edx
    Push(c, c.eax);  // 006B7ED3 push eax
    c.eax = c.esp + 0x34u;  // 006B7ED4 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006B7ED8 push eax
    Push(c, c.ecx);  // 006B7ED9 push ecx
    c.ecx = R32(c.esi);  // 006B7EDA mov ecx, [esi]
    c.eax = c.esp;  // 006B7EDC mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B7EDE mov [esp+0x38], esp
    Push(c, 0x173710u);  // 006B7EE2 push 0x173710
    Push(c, c.ebx);  // 006B7EE7 push ebx
    Push(c, c.ebx);  // 006B7EE8 push ebx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006B7EE9 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 006B7EEF movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 006B7EF7 push ebx
    Push(c, c.ebx);  // 006B7EF8 push ebx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 006B7EF9 mov byte ptr [esp+0x64], 0x04
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 006B7EFE mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B7F03 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.ebx);  // 006B7F09 mov [esp+0x40], ebx
    W32(c.eax, c.ecx);  // 006B7F0D mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006B7F14);  // 006B7F0F call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006B7F14 add esp, 0x30
    c.ecx = c.esp + 0xCu;  // 006B7F17 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006B7F1B mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006B7F24);  // 006B7F1F call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006B7F24 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006B7F2A mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 006B7F32 jz 0x006B7F3D
        Push(c, c.eax);  // 006B7F34 push eax
        CallAt(c, 0x002F5E10, 0x006B7F3A);  // 006B7F35 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B7F3A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006B7F3D mov ecx, [esp+0x2C]
    c.esi = Pop(c);  // 006B7F41 pop esi
    W32(c.fs_base, c.ecx);  // 006B7F42 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B7F49 pop ebx
    c.esp = c.esp + 0x30u;  // 006B7F4A add esp, 0x30
    return Ret(c);  // 006B7F4D ret
}

// BroLvl_omaheach_KeyArrayThreadsTail (006B7F6D): calls ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThreadFunctor1
void BroLvl_omaheach_KeyArrayThreadsTail(X86Context& c) {
    c.ecx = c.ecx;  // 006B7F6D lea ecx, [ecx]
loc_006B7F70:
    Push(c, c.ebx);  // 006B7F70 push ebx
    CallAt(c, 0x0011DB20, 0x006B7F76);  // 006B7F71 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B7F76 add esp, 0x04
    if (c.eax == 0) {  // 006B7F7B jnz 0x006B7F82
        c.eax = 0x922E94u;  // 006B7F7D mov eax, 0x922E94
    }
    Push(c, 0xADC025B7u);  // 006B7F82 push 0xADC025B7
    c.ecx = c.eax;  // 006B7F87 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006B7F8E);  // 006B7F89 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 006B7F8E mov eax, [eax+0x08]
    c.ecx = 0u;  // 006B7F91 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006B7F95 setl cl
    c.eax = c.ecx;  // 006B7F98 mov eax, ecx
    if (c.eax != 0) {  // 006B7F9C jz 0x006B7FF9
        Push(c, c.ebx);  // 006B7F9E push ebx
        CallAt(c, 0x0011DB20, 0x006B7FA4);  // 006B7F9F call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006B7FA4 add esp, 0x04
        if (c.eax == 0) {  // 006B7FA9 jnz 0x006B7FB0
            c.eax = 0x922E94u;  // 006B7FAB mov eax, 0x922E94
        }
        Push(c, 0xADC025B7u);  // 006B7FB0 push 0xADC025B7
        c.ecx = c.eax;  // 006B7FB5 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006B7FBC);  // 006B7FB7 call 0x0045CD50
        c.edi = c.eax;  // 006B7FBC mov edi, eax
        if (c.esi >= R32(c.edi + 0x8u)) {  // 006B7FC1 jb 0x006B7FD2
            c.eax = c.esi + 0x1u;  // 006B7FC3 lea eax, [esi+0x01]
            c.ecx = c.eax + 0x3u;  // 006B7FC6 lea ecx, [eax+0x03]
            Push(c, c.ecx);  // 006B7FC9 push ecx
            Push(c, c.eax);  // 006B7FCA push eax
            c.ecx = c.edi;  // 006B7FCB mov ecx, edi
            CallAt(c, 0x00015A90, 0x006B7FD2);  // 006B7FCD call 0x00015A90
        }
        c.edx = R32(c.edi);  // 006B7FD2 mov edx, [edi]
        Push(c, c.ecx);  // 006B7FD4 push ecx
        c.ecx = c.esp;  // 006B7FD5 mov ecx, esp
        Push(c, 0x699250u);  // 006B7FD7 push 0x699250
        Push(c, 0x0u);  // 006B7FDC push 0x00
        c.eax = c.edx + c.esi * 4;  // 006B7FDE lea eax, [edx+esi*4]
        c.eax = R32(c.eax);  // 006B7FE1 mov eax, [eax]
        Push(c, 0x0u);  // 006B7FE3 push 0x00
        Push(c, 0x0u);  // 006B7FE5 push 0x00
        Push(c, 0x0u);  // 006B7FE7 push 0x00
        W32(c.ecx, c.eax);  // 006B7FE9 mov [ecx], eax
        CallAt(c, 0x0011A910, 0x006B7FF0);  // 006B7FEB call 0x0011A910
        c.esp = c.esp + 0x18u;  // 006B7FF0 add esp, 0x18
        c.esi = c.esi + 1u;  // 006B7FF3 inc esi
        goto loc_006B7F70;  // 006B7FF4 jmp 0x006B7F70
    }
    c.edi = Pop(c);  // 006B7FF9 pop edi
    c.esi = Pop(c);  // 006B7FFA pop esi
    c.ebx = Pop(c);  // 006B7FFB pop ebx
    return Ret(c);  // 006B7FFC ret
}

// BroLvl_omaheach_SetupTargetChain (006B8000): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetTarget (2 times), Scr_GetEntArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, ScrField_CCB4D8AB_OMAHEACH, Scr_Free, ScrField_CD188953_IsDefined_OMAHEACH, ScrField_CCB4D8AB_OMAHEACH, ScrField_h16e6cf7e_IsDefined, ScrField_h16e6cf7e, the script interface's GScr_GetEntArray, ScrField_6E84457D_OMAHEACH, ScrField_6E84457D_IsDefined_OMAHEACH, ScrField_6E84457D_OMAHEACH, the script interface's GScr_SetEntFlag400; sets the level object's byte +0x38; in an SEH frame, its script strings released
void BroLvl_omaheach_SetupTargetChain(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006B8000 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006B8006 push 0xFFFFFFFF
    Push(c, 0x35E211u);  // 006B8008 push 0x35E211
    Push(c, c.eax);  // 006B800D push eax
    W32(c.fs_base, c.esp);  // 006B800E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006B8015 sub esp, 0x14
    Push(c, c.ebx);  // 006B8018 push ebx
    Push(c, c.esi);  // 006B8019 push esi
    Push(c, c.edi);  // 006B801A push edi
    c.edi = R32(c.esp + 0x30u);  // 006B801B mov edi, [esp+0x30]
    Push(c, c.edi);  // 006B801F push edi
    CallAt(c, 0x0011DB20, 0x006B8025);  // 006B8020 call 0x0011DB20
    c.esi = c.eax;  // 006B8025 mov esi, eax
    c.ebx = 0u;  // 006B8027 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 006B8029 add esp, 0x04
    if (c.esi == c.ebx) {  // 006B802E jnz 0x006B8035
        c.esi = 0x922E94u;  // 006B8030 mov esi, 0x922E94
    }
    Push(c, 0xCCB4D8ABu);  // 006B8035 push 0xCCB4D8AB
    c.ecx = c.esi;  // 006B803A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8041);  // 006B803C call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8043 jnz 0x006B805F
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006B8045 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 006B804A mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 006B804E mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 006B8052 push ecx
        Push(c, 0xCCB4D8ABu);  // 006B8053 push 0xCCB4D8AB
        c.ecx = c.esi;  // 006B8058 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006B805F);  // 006B805A call 0x0011EA10
    }
    c.edx = c.esp + 0x10u;  // 006B805F lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B8063 push edx
    c.ecx = c.esp + 0x34u;  // 006B8064 lea ecx, [esp+0x34]
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 006B8068 mov byte ptr [eax], bl
    CallAt(c, 0x00119E50, 0x006B806F);  // 006B806A call 0x00119E50
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x10u;  // 006B8071 lea ecx, [esp+0x10]
    W8(c.esp + 0xEu, uint8_t((ua != ub) ? 1u : 0u));  // 006B8075 setnz byte ptr [esp+0x0E]
    CallAt(c, 0x0011D640, 0x006B807F);  // 006B807A call 0x0011D640
    if (uint32_t(R8(c.esp + 0xEu)) == (c.ebx & 0xFF)) goto loc_006B81DD;  // 006B8083 jz 0x006B81DD
    W32(c.esp + 0x14u, c.ebx);  // 006B8089 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006B808D mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006B8091 mov [esp+0x1C], ebx
    c.eax = c.esp + 0x10u;  // 006B8095 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006B8099 push eax
    c.ecx = c.esp + 0x34u;  // 006B809A lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, c.ebx);  // 006B809E mov [esp+0x2C], ebx
    CallAt(c, 0x00119E50, 0x006B80A7);  // 006B80A2 call 0x00119E50
    Push(c, c.ebx);  // 006B80A7 push ebx
    c.edx = c.esp + 0x18u;  // 006B80A8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B80AC push edx
    c.ecx = 0xD786B4Cu;  // 006B80AD mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 006B80B2 push ecx
    Push(c, c.eax);  // 006B80B3 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006B80B4 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x006B80BE);  // 006B80B9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B80BE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B80C1 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006B80C5 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006B80CE);  // 006B80C9 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 006B80CE lea eax, [esp+0x14]
    Push(c, c.eax);  // 006B80D2 push eax
    Push(c, c.edi);  // 006B80D3 push edi
    CallAt(c, 0x0011DB20, 0x006B80D9);  // 006B80D4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B80D9 add esp, 0x04
    if (c.eax == c.ebx) {  // 006B80DE jnz 0x006B80E5
        c.eax = 0x922E94u;  // 006B80E0 mov eax, 0x922E94
    }
    Push(c, 0xCD188953u);  // 006B80E5 push 0xCD188953
    c.ecx = c.eax;  // 006B80EA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006B80F1);  // 006B80EC call 0x0045CD50
    c.ecx = c.eax;  // 006B80F1 mov ecx, eax
    CallAt(c, 0x0045C270, 0x006B80F8);  // 006B80F3 call 0x0045C270
    Push(c, c.ecx);  // 006B80F8 push ecx
    c.eax = c.esp;  // 006B80F9 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006B80FB mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 006B80FF mov [eax], edi
    CallAt(c, 0x00699C80, 0x006B8106);  // 006B8101 call 0x00699C80
    W8(c.eax, uint8_t(0x1u));  // 006B8106 mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x18u);  // 006B8109 mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 006B810D add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006B8112 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 006B811A jz 0x006B8125
        Push(c, c.eax);  // 006B811C push eax
        CallAt(c, 0x002F5E10, 0x006B8122);  // 006B811D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B8122 add esp, 0x04
    }
    Push(c, c.ecx);  // 006B8125 push ecx
    c.eax = c.esp;  // 006B8126 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006B8128 mov [esp+0x34], esp
    c.esi = c.esp + 0x34u;  // 006B812C lea esi, [esp+0x34]
    W32(c.eax, c.edi);  // 006B8130 mov [eax], edi
    CallAt(c, 0x006B4C50, 0x006B8137);  // 006B8132 call 0x006B4C50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006B8137 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006B8139 add esp, 0x04
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 006B813E push ecx
    c.eax = c.esp;  // 006B813F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006B8141 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 006B8145 mov [eax], edi
    if (ua == ub) {  // 006B8147 jnz 0x006B8165
        CallAt(c, 0x00699C80, 0x006B814E);  // 006B8149 call 0x00699C80
        c.esp = c.esp + 0x4u;  // 006B814E add esp, 0x04
        W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 006B8151 mov byte ptr [eax], bl
        c.ecx = R32(c.esp + 0x20u);  // 006B8153 mov ecx, [esp+0x20]
        W32(c.fs_base, c.ecx);  // 006B8157 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 006B815E pop edi
        c.esi = Pop(c);  // 006B815F pop esi
        c.ebx = Pop(c);  // 006B8160 pop ebx
        c.esp = c.esp + 0x20u;  // 006B8161 add esp, 0x20
        return Ret(c);  // 006B8164 ret
    }
    c.ecx = c.esp + 0x34u;  // 006B8165 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006B8169 push ecx
    CallAt(c, 0x00191710, 0x006B816F);  // 006B816A call 0x00191710
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006B816F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006B8171 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_006B81DD;  // 006B8176 jz 0x006B81DD
    Push(c, c.ecx);  // 006B8178 push ecx
    c.eax = c.esp;  // 006B8179 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006B817B mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 006B817F mov [eax], edi
    CallAt(c, 0x001916E0, 0x006B8186);  // 006B8181 call 0x001916E0
    Push(c, c.ebx);  // 006B8186 push ebx
    Push(c, c.ebx);  // 006B8187 push ebx
    Push(c, c.ebx);  // 006B8188 push ebx
    Push(c, 0xD786B4Cu);  // 006B8189 push 0xD786B4C
    Push(c, c.eax);  // 006B818E push eax
    CallAt(c, R32(0x9221C4u), 0x006B8195);  // 006B818F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B8195 add esp, 0x14
    c.esi = c.eax;  // 006B8198 mov esi, eax
    c.eax = c.esp;  // 006B819A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006B819C mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 006B81A0 mov [eax], edi
    CallAt(c, 0x00699AB0, 0x006B81A7);  // 006B81A2 call 0x00699AB0
    W32(c.eax, c.esi);  // 006B81A7 mov [eax], esi
    c.eax = c.esp;  // 006B81A9 mov eax, esp
    c.esi = c.esp + 0x13u;  // 006B81AB lea esi, [esp+0x13]
    W32(c.esp + 0x34u, c.esp);  // 006B81AF mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 006B81B3 mov [eax], edi
    CallAt(c, 0x00699B00, 0x006B81BA);  // 006B81B5 call 0x00699B00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006B81BA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006B81BC add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_006B81DD;  // 006B81C1 jz 0x006B81DD
    Push(c, c.ecx);  // 006B81C3 push ecx
    c.eax = c.esp;  // 006B81C4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006B81C6 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 006B81CA mov [eax], edi
    CallAt(c, 0x00699AB0, 0x006B81D1);  // 006B81CC call 0x00699AB0
    c.edx = R32(c.eax);  // 006B81D1 mov edx, [eax]
    Push(c, c.edx);  // 006B81D3 push edx
    CallAt(c, R32(0x922568u), 0x006B81DA);  // 006B81D4 call [0x00922568]
    c.esp = c.esp + 0x8u;  // 006B81DA add esp, 0x08
loc_006B81DD:
    c.ecx = R32(c.esp + 0x20u);  // 006B81DD mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006B81E1 pop edi
    c.esi = Pop(c);  // 006B81E2 pop esi
    W32(c.fs_base, c.ecx);  // 006B81E3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B81EA pop ebx
    c.esp = c.esp + 0x20u;  // 006B81EB add esp, 0x20
    return Ret(c);  // 006B81EE ret
}

// BroLvl_omaheach_SpawnScriptModel (006BA6A0): calls the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetTargetname ("higgins_drone"), the script interface's Scr_EntSetModel ("c_1stInffall_Multi_2E"), the script interface's GScr_LinkToTagWithOffset ("tag_passenger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_PushBack, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetForcedLod; in an SEH frame, its script strings released
void BroLvl_omaheach_SpawnScriptModel(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006BA6A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006BA6A6 push 0xFFFFFFFF
    Push(c, 0x35E482u);  // 006BA6A8 push 0x35E482
    Push(c, c.eax);  // 006BA6AD push eax
    W32(c.fs_base, c.esp);  // 006BA6AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 006BA6B5 sub esp, 0x54
    Push(c, c.ebx);  // 006BA6B8 push ebx
    c.ebx = R32(c.esp + 0x68u);  // 006BA6B9 mov ebx, [esp+0x68]
    Push(c, c.ebp);  // 006BA6BD push ebp
    Push(c, c.esi);  // 006BA6BE push esi
    Push(c, c.edi);  // 006BA6BF push edi
    c.edi = 0u;  // 006BA6C0 xor edi, edi
loc_006BA6C2:
    Push(c, 0x83AB98u);  // 006BA6C2 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 006BA6C7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BA6D0);  // 006BA6CB call 0x0011EB50
    c.eax = c.esp + 0x58u;  // 006BA6D0 lea eax, [esp+0x58]
    Push(c, c.ebx);  // 006BA6D4 push ebx
    Push(c, c.eax);  // 006BA6D5 push eax
    W32(c.esp + 0x74u, 0x0u);  // 006BA6D6 mov dword ptr [esp+0x74], 0x00
    CallAt(c, R32(0x922B20u), 0x006BA6E4);  // 006BA6DE call [0x00922B20]
    c.ecx = R32(c.eax);  // 006BA6E4 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006BA6E6 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006BA6EA mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 006BA6ED mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006BA6F1 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006BA6F4 push 0x00
    c.ecx = c.esp + 0x34u;  // 006BA6F6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006BA6FA push ecx
    c.edx = c.esp + 0x20u;  // 006BA6FB lea edx, [esp+0x20]
    Push(c, c.edx);  // 006BA6FF push edx
    W32(c.esp + 0x44u, c.eax);  // 006BA700 mov [esp+0x44], eax
    CallAt(c, R32(0x9222F0u), 0x006BA70A);  // 006BA704 call [0x009222F0]
    c.esi = c.eax;  // 006BA70A mov esi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006BA70C or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006BA70F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BA712 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 006BA716 mov [esp+0x20], esi
    W32(c.esp + 0x6Cu, c.ebp);  // 006BA71A mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x006BA723);  // 006BA71E call 0x0011D640
    Push(c, 0x8175F0u);  // 006BA723 push 0x8175F0
    c.ecx = c.esp + 0x18u;  // 006BA728 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006BA731);  // 006BA72C call 0x0011EB50
    Push(c, c.ecx);  // 006BA731 push ecx
    c.eax = c.esp + 0x18u;  // 006BA732 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 006BA736 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006BA738 mov [esp+0x28], esp
    Push(c, c.eax);  // 006BA73C push eax
    W32(c.esp + 0x74u, 0x1u);  // 006BA73D mov dword ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D5E0, 0x006BA74A);  // 006BA745 call 0x0011D5E0
    Push(c, c.esi);  // 006BA74A push esi
    CallAt(c, R32(0x922B54u), 0x006BA751);  // 006BA74B call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006BA751 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006BA754 lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, c.ebp);  // 006BA758 mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x006BA761);  // 006BA75C call 0x0011D640
    Push(c, 0x816B30u);  // 006BA761 push 0x816B30
    c.ecx = c.esp + 0x1Cu;  // 006BA766 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006BA76F);  // 006BA76A call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 006BA76F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006BA773 push ecx
    Push(c, c.esi);  // 006BA774 push esi
    W32(c.esp + 0x74u, 0x2u);  // 006BA775 mov dword ptr [esp+0x74], 0x02
    CallAt(c, R32(0x922674u), 0x006BA783);  // 006BA77D call [0x00922674]
    c.esp = c.esp + 0x8u;  // 006BA783 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006BA786 lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, c.ebp);  // 006BA78A mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x006BA793);  // 006BA78E call 0x0011D640
    c.ebp = c.edi + 0x1u;  // 006BA793 lea ebp, [edi+0x01]
    Push(c, c.ebp);  // 006BA796 push ebp
    c.edx = c.esp + 0x20u;  // 006BA797 lea edx, [esp+0x20]
    Push(c, 0x7F5C18u);  // 006BA79B push 0x7F5C18
    Push(c, c.edx);  // 006BA7A0 push edx
    CallAt(c, 0x0011A7D0, 0x006BA7A6);  // 006BA7A1 call 0x0011A7D0
    c.xmm[0] = X86Xmm{};  // 006BA7A6 xorps xmm0, xmm0
    Push(c, 0x0u);  // 006BA7A9 push 0x00
    c.ecx = c.esp + 0x44u;  // 006BA7AB lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006BA7AF push ecx
    c.edx = c.esp + 0x54u;  // 006BA7B0 lea edx, [esp+0x54]
    Push(c, c.edx);  // 006BA7B4 push edx
    Push(c, c.eax);  // 006BA7B5 push eax
    Push(c, c.ebx);  // 006BA7B6 push ebx
    W32(c.esp + 0x8Cu, 0x3u);  // 006BA7B7 mov dword ptr [esp+0x8C], 0x03
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006BA7C2 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006BA7C8 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006BA7CE movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006BA7D4 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006BA7DA movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006BA7E0 movss [esp+0x68], xmm0
    Push(c, c.esi);  // 006BA7E6 push esi
    CallAt(c, R32(0x9224F4u), 0x006BA7ED);  // 006BA7E7 call [0x009224F4]
    c.esp = c.esp + 0x24u;  // 006BA7ED add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 006BA7F0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 006BA7F4 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006BA801);  // 006BA7FC call 0x0011D640
    Push(c, 0xCu);  // 006BA801 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BA809);  // 006BA803 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BA809 add esp, 0x04
    if (c.eax != 0) {  // 006BA80E jz 0x006BA822
        W32(c.eax, 0x7F5BA0u);  // 006BA810 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x699150u);  // 006BA816 mov dword ptr [eax+0x04], 0x699150
        W32(c.eax + 0x8u, c.esi);  // 006BA81D mov [eax+0x08], esi
        goto loc_006BA824;  // 006BA820 jmp 0x006BA824
    }
    c.eax = 0u;  // 006BA822 xor eax, eax
loc_006BA824:
    Push(c, 0x0u);  // 006BA824 push 0x00
    Push(c, c.eax);  // 006BA826 push eax
    Push(c, c.esi);  // 006BA827 push esi
    Push(c, 0x0u);  // 006BA828 push 0x00
    Push(c, 0x0u);  // 006BA82A push 0x00
    Push(c, 0x0u);  // 006BA82C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BA834);  // 006BA82E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006BA834 add esp, 0x18
    c.eax = c.esp + 0x20u;  // 006BA837 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006BA83B push eax
    Push(c, c.ebx);  // 006BA83C push ebx
    CallAt(c, 0x0011DB20, 0x006BA842);  // 006BA83D call 0x0011DB20
    c.edi = c.eax;  // 006BA842 mov edi, eax
    c.esp = c.esp + 0x4u;  // 006BA844 add esp, 0x04
    if (c.edi == 0) {  // 006BA849 jnz 0x006BA850
        c.edi = 0x922E94u;  // 006BA84B mov edi, 0x922E94
    }
    Push(c, 0xADC025B7u);  // 006BA850 push 0xADC025B7
    c.ecx = c.edi;  // 006BA855 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006BA85C);  // 006BA857 call 0x0011DB70
    c.ecx = 0u;  // 006BA85C xor ecx, ecx
    if (c.eax == c.ecx) {  // 006BA860 jnz 0x006BA890
        W32(c.esp + 0x50u, c.ecx);  // 006BA862 mov [esp+0x50], ecx
        W32(c.esp + 0x54u, c.ecx);  // 006BA866 mov [esp+0x54], ecx
        W32(c.esp + 0x58u, c.ecx);  // 006BA86A mov [esp+0x58], ecx
        c.ecx = c.esp + 0x50u;  // 006BA86E lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 006BA872 push ecx
        Push(c, 0xADC025B7u);  // 006BA873 push 0xADC025B7
        c.ecx = c.edi;  // 006BA878 mov ecx, edi
        W32(c.esp + 0x78u, 0x4u);  // 006BA87A mov dword ptr [esp+0x78], 0x04
        CallAt(c, 0x0045CC80, 0x006BA887);  // 006BA882 call 0x0045CC80
        W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 006BA887 mov dword ptr [esp+0x70], 0xFFFFFFFF
    }
    c.ecx = R32(c.eax);  // 006BA890 mov ecx, [eax]
    CallAt(c, 0x00015B50, 0x006BA897);  // 006BA892 call 0x00015B50
    c.eax = R32(0x921F94u);  // 006BA897 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006BA89E jz 0x006BA8A5
        c.eax = c.eax + 0x4u;  // 006BA8A0 add eax, 0x04
        goto loc_006BA8A7;  // 006BA8A3 jmp 0x006BA8A7
    }
    c.eax = 0u;  // 006BA8A5 xor eax, eax
loc_006BA8A7:
    c.edi = R32(c.eax);  // 006BA8A7 mov edi, [eax]
    Push(c, 0x10u);  // 006BA8A9 push 0x10
    CallAt(c, R32(0x922928u), 0x006BA8B1);  // 006BA8AB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BA8B1 add esp, 0x04
    if (c.eax != 0) {  // 006BA8B6 jz 0x006BA8CD
        W32(c.eax, 0x7F4A28u);  // 006BA8B8 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6B7F50u);  // 006BA8BE mov dword ptr [eax+0x04], 0x6B7F50
        W32(c.eax + 0x8u, c.edi);  // 006BA8C5 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 006BA8C8 mov [eax+0x0C], ebx
        goto loc_006BA8CF;  // 006BA8CB jmp 0x006BA8CF
    }
    c.eax = 0u;  // 006BA8CD xor eax, eax
loc_006BA8CF:
    Push(c, 0x0u);  // 006BA8CF push 0x00
    Push(c, c.eax);  // 006BA8D1 push eax
    Push(c, c.edi);  // 006BA8D2 push edi
    Push(c, 0x0u);  // 006BA8D3 push 0x00
    Push(c, 0x0u);  // 006BA8D5 push 0x00
    Push(c, 0x0u);  // 006BA8D7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BA8DF);  // 006BA8D9 call [0x0092216C]
    Push(c, 0x4u);  // 006BA8DF push 0x04
    Push(c, c.esi);  // 006BA8E1 push esi
    CallAt(c, R32(0x922348u), 0x006BA8E8);  // 006BA8E2 call [0x00922348]
    c.edi = c.ebp;  // 006BA8E8 mov edi, ebp
    c.esp = c.esp + 0x20u;  // 006BA8EA add esp, 0x20
    if (int32_t(c.edi) < int32_t(0x8u)) goto loc_006BA6C2;  // 006BA8F0 jl 0x006BA6C2
    c.ecx = R32(c.esp + 0x64u);  // 006BA8F6 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 006BA8FA pop edi
    c.esi = Pop(c);  // 006BA8FB pop esi
    c.ebp = Pop(c);  // 006BA8FC pop ebp
    W32(c.fs_base, c.ecx);  // 006BA8FD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006BA904 pop ebx
    c.esp = c.esp + 0x60u;  // 006BA905 add esp, 0x60
    return Ret(c);  // 006BA908 ret
}

// Scr_StartThread_ent_OMAHEACH (006BA910): calls the script interface's GScr_GetEntArray ("sound_line"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_OMAHEACH(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006BA910 push 0xFFFFFFFF
    Push(c, 0x35E494u);  // 006BA912 push 0x35E494
    c.eax = R32(c.fs_base);  // 006BA917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BA91D push eax
    W32(c.fs_base, c.esp);  // 006BA91E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006BA925 push ecx
    Push(c, c.esi);  // 006BA926 push esi
    Push(c, 0x8128DCu);  // 006BA927 push 0x8128DC
    c.ecx = c.esp + 0x8u;  // 006BA92C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006BA935);  // 006BA930 call 0x0011EB50
    Push(c, 0x0u);  // 006BA935 push 0x00
    Push(c, 0x0u);  // 006BA937 push 0x00
    Push(c, 0x0u);  // 006BA939 push 0x00
    c.eax = c.esp + 0x10u;  // 006BA93B lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006BA93F push 0xD786B4C
    Push(c, c.eax);  // 006BA944 push eax
    W32(c.esp + 0x24u, 0x0u);  // 006BA945 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x006BA953);  // 006BA94D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006BA953 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006BA956 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006BA95A mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006BA95C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006BA969);  // 006BA964 call 0x0011D640
    Push(c, 0xCu);  // 006BA969 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BA971);  // 006BA96B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BA971 add esp, 0x04
    if (c.eax != 0) {  // 006BA976 jz 0x006BA98A
        W32(c.eax, 0x7F5BA0u);  // 006BA978 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B81F0u);  // 006BA97E mov dword ptr [eax+0x04], 0x6B81F0
        W32(c.eax + 0x8u, c.esi);  // 006BA985 mov [eax+0x08], esi
        goto loc_006BA98C;  // 006BA988 jmp 0x006BA98C
    }
    c.eax = 0u;  // 006BA98A xor eax, eax
loc_006BA98C:
    Push(c, 0x0u);  // 006BA98C push 0x00
    Push(c, c.eax);  // 006BA98E push eax
    Push(c, c.esi);  // 006BA98F push esi
    Push(c, 0x0u);  // 006BA990 push 0x00
    Push(c, 0x0u);  // 006BA992 push 0x00
    Push(c, 0x0u);  // 006BA994 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BA99C);  // 006BA996 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 006BA99C mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 006BA9A0 add esp, 0x18
    c.esi = Pop(c);  // 006BA9A3 pop esi
    W32(c.fs_base, c.ecx);  // 006BA9A4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006BA9AB add esp, 0x10
    return Ret(c);  // 006BA9AE ret
}

// BroLvl_omaheach_Building1SquadThreads (006BAFD0): calls DynArray_Resize4_PROLOGUE (4 times), Scr_StartThreadFunctor1 (5 times); threads of BroLvl_omaha_beach_Building1Squad, BroLvl_omaha_beach_Building2Squad, BroLvl_omaha_beach_Building3, BroLvl_omaha_beach_Building4
void BroLvl_omaheach_Building1SquadThreads(X86Context& c) {
    c.eax = R32(0x921F94u);  // 006BAFD0 mov eax, [0x00921F94]
    Push(c, c.esi);  // 006BAFD5 push esi
    W32(c.eax + 0xA80u, 0x4u);  // 006BAFD6 mov dword ptr [eax+0xA80], 0x04
    c.esi = R32(0x921F94u);  // 006BAFE0 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA10u);  // 006BAFE6 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 006BAFEC add esi, 0xA08
    if (int32_t(c.eax) == 0) {  // 006BAFF4 jnbe 0x006BB001
        Push(c, 0x4u);  // 006BAFF6 push 0x04
        Push(c, 0x1u);  // 006BAFF8 push 0x01
        c.ecx = c.esi;  // 006BAFFA mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006BB001);  // 006BAFFC call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 006BB001 mov esi, [esi]
    W32(c.esi, 0x0u);  // 006BB003 mov dword ptr [esi], 0x00
    c.esi = R32(0x921F94u);  // 006BB009 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA10u);  // 006BB00F mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 006BB015 add esi, 0xA08
    if (c.eax <= 0x1u) {  // 006BB01E jnbe 0x006BB02B
        Push(c, 0x5u);  // 006BB020 push 0x05
        Push(c, 0x2u);  // 006BB022 push 0x02
        c.ecx = c.esi;  // 006BB024 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006BB02B);  // 006BB026 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006BB02B mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006BB02D add eax, 0x04
    W32(c.eax, 0x0u);  // 006BB030 mov dword ptr [eax], 0x00
    c.esi = R32(0x921F94u);  // 006BB036 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA10u);  // 006BB03C mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 006BB042 add esi, 0xA08
    if (c.eax <= 0x2u) {  // 006BB04B jnbe 0x006BB058
        Push(c, 0x6u);  // 006BB04D push 0x06
        Push(c, 0x3u);  // 006BB04F push 0x03
        c.ecx = c.esi;  // 006BB051 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006BB058);  // 006BB053 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006BB058 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 006BB05A add eax, 0x08
    W32(c.eax, 0x0u);  // 006BB05D mov dword ptr [eax], 0x00
    c.esi = R32(0x921F94u);  // 006BB063 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA10u);  // 006BB069 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 006BB06F add esi, 0xA08
    if (c.eax <= 0x3u) {  // 006BB078 jnbe 0x006BB085
        Push(c, 0x7u);  // 006BB07A push 0x07
        Push(c, 0x4u);  // 006BB07C push 0x04
        c.ecx = c.esi;  // 006BB07E mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006BB085);  // 006BB080 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006BB085 mov eax, [esi]
    c.esi = R32(c.esp + 0x8u);  // 006BB087 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 006BB08B push ecx
    c.eax = c.eax + 0xCu;  // 006BB08C add eax, 0x0C
    W32(c.eax, 0x0u);  // 006BB08F mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006BB095 mov eax, esp
    Push(c, 0x6B90F0u);  // 006BB097 push 0x6B90F0
    Push(c, 0x0u);  // 006BB09C push 0x00
    Push(c, 0x0u);  // 006BB09E push 0x00
    Push(c, 0x0u);  // 006BB0A0 push 0x00
    Push(c, 0x0u);  // 006BB0A2 push 0x00
    W32(c.eax, c.esi);  // 006BB0A4 mov [eax], esi
    CallAt(c, 0x0011A910, 0x006BB0AB);  // 006BB0A6 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 006BB0AB add esp, 0x14
    c.eax = c.esp;  // 006BB0AE mov eax, esp
    Push(c, 0x6B9700u);  // 006BB0B0 push 0x6B9700
    Push(c, 0x0u);  // 006BB0B5 push 0x00
    Push(c, 0x0u);  // 006BB0B7 push 0x00
    Push(c, 0x0u);  // 006BB0B9 push 0x00
    Push(c, 0x0u);  // 006BB0BB push 0x00
    W32(c.eax, c.esi);  // 006BB0BD mov [eax], esi
    CallAt(c, 0x0011A910, 0x006BB0C4);  // 006BB0BF call 0x0011A910
    c.esp = c.esp + 0x14u;  // 006BB0C4 add esp, 0x14
    c.eax = c.esp;  // 006BB0C7 mov eax, esp
    Push(c, 0x6B9D00u);  // 006BB0C9 push 0x6B9D00
    Push(c, 0x0u);  // 006BB0CE push 0x00
    Push(c, 0x0u);  // 006BB0D0 push 0x00
    Push(c, 0x0u);  // 006BB0D2 push 0x00
    Push(c, 0x0u);  // 006BB0D4 push 0x00
    W32(c.eax, c.esi);  // 006BB0D6 mov [eax], esi
    CallAt(c, 0x0011A910, 0x006BB0DD);  // 006BB0D8 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 006BB0DD add esp, 0x14
    c.eax = c.esp;  // 006BB0E0 mov eax, esp
    Push(c, 0x6BA260u);  // 006BB0E2 push 0x6BA260
    Push(c, 0x0u);  // 006BB0E7 push 0x00
    Push(c, 0x0u);  // 006BB0E9 push 0x00
    Push(c, 0x0u);  // 006BB0EB push 0x00
    Push(c, 0x0u);  // 006BB0ED push 0x00
    W32(c.eax, c.esi);  // 006BB0EF mov [eax], esi
    CallAt(c, 0x0011A910, 0x006BB0F6);  // 006BB0F1 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 006BB0F6 add esp, 0x14
    c.eax = c.esp;  // 006BB0F9 mov eax, esp
    Push(c, 0x697780u);  // 006BB0FB push 0x697780
    Push(c, 0x0u);  // 006BB100 push 0x00
    Push(c, 0x0u);  // 006BB102 push 0x00
    Push(c, 0x0u);  // 006BB104 push 0x00
    Push(c, 0x0u);  // 006BB106 push 0x00
    W32(c.eax, c.esi);  // 006BB108 mov [eax], esi
    CallAt(c, 0x0011A910, 0x006BB10F);  // 006BB10A call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006BB10F add esp, 0x18
    c.esi = Pop(c);  // 006BB112 pop esi
    return Ret(c);  // 006BB113 ret
}

// BroLvl_omaheach_ShowFireUseHints (006BDED0): calls HashMap_Index_PROLOGUE_14 ("fire"), ScrCall_SendGameMessageBoldCStr_KASSPASS, HashMap_Index_PROLOGUE_14 ("use"), ScrCall_SendGameMessageBoldCStr_LIBEATOR; sets the level object's byte +0x20; in an SEH frame, its script strings released
void BroLvl_omaheach_ShowFireUseHints(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006BDED0 push 0xFFFFFFFF
    Push(c, 0x35E7AFu);  // 006BDED2 push 0x35E7AF
    c.eax = R32(c.fs_base);  // 006BDED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BDEDD push eax
    W32(c.fs_base, c.esp);  // 006BDEDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006BDEE5 sub esp, 0x10
    c.eax = 0u;  // 006BDEE8 xor eax, eax
    W32(c.esp + 0x18u, c.eax);  // 006BDEEA mov [esp+0x18], eax
    W32(c.esp + 0x4u, c.eax);  // 006BDEEE mov [esp+0x04], eax
    W32(c.esp + 0x8u, c.eax);  // 006BDEF2 mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.eax);  // 006BDEF6 mov [esp+0x0C], eax
    c.eax = c.esp + 0x24u;  // 006BDEFA lea eax, [esp+0x24]
    Push(c, 0x82C09Cu);  // 006BDEFE push 0x82C09C
    Push(c, c.eax);  // 006BDF03 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006BDF04 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D7C0, 0x006BDF0E);  // 006BDF09 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006BDF0E add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006BDF13 jz 0x006BDF44
        c.ecx = c.esp;  // 006BDF15 lea ecx, [esp]
        Push(c, c.ecx);  // 006BDF18 push ecx
        c.ecx = R32(0x921F94u);  // 006BDF19 mov ecx, [0x00921F94]
        c.ecx = c.ecx + 0x910u;  // 006BDF1F add ecx, 0x910
        W32(c.esp + 0x4u, 0x32AA25u);  // 006BDF25 mov dword ptr [esp+0x04], 0x32AA25
        CallAt(c, 0x00460F80, 0x006BDF32);  // 006BDF2D call 0x00460F80
        Push(c, 0x812368u);  // 006BDF32 push 0x812368
        W32(c.eax, 0x1u);  // 006BDF37 mov dword ptr [eax], 0x01
        CallAt(c, 0x0052CD50, 0x006BDF42);  // 006BDF3D call 0x0052CD50
        goto loc_006BDF87;  // 006BDF42 jmp 0x006BDF87
    }
    c.edx = c.esp + 0x24u;  // 006BDF44 lea edx, [esp+0x24]
    Push(c, 0x812364u);  // 006BDF48 push 0x812364
    Push(c, c.edx);  // 006BDF4D push edx
    CallAt(c, 0x0011D7C0, 0x006BDF53);  // 006BDF4E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006BDF53 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006BDF8A;  // 006BDF58 jz 0x006BDF8A
    c.ecx = R32(0x921F94u);  // 006BDF5A mov ecx, [0x00921F94]
    c.eax = c.esp;  // 006BDF60 lea eax, [esp]
    Push(c, c.eax);  // 006BDF63 push eax
    c.ecx = c.ecx + 0x910u;  // 006BDF64 add ecx, 0x910
    W32(c.esp + 0x4u, 0x1DA05u);  // 006BDF6A mov dword ptr [esp+0x04], 0x1DA05
    CallAt(c, 0x00460F80, 0x006BDF77);  // 006BDF72 call 0x00460F80
    Push(c, 0x812348u);  // 006BDF77 push 0x812348
    W32(c.eax, 0x1u);  // 006BDF7C mov dword ptr [eax], 0x01
    CallAt(c, 0x005B45B0, 0x006BDF87);  // 006BDF82 call 0x005B45B0
loc_006BDF87:
    c.esp = c.esp + 0x4u;  // 006BDF87 add esp, 0x04
loc_006BDF8A:
    c.ecx = c.esp + 0x24u;  // 006BDF8A lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006BDF8E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006BDF9B);  // 006BDF96 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006BDF9B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006BDF9F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006BDFA6 add esp, 0x1C
    return Ret(c);  // 006BDFA9 ret
}

// BroLvl_omaheach_FireReadyZoneThread (006C07A0): calls Scr_StartThread_ent_str_PROLOGUE ("fire_ready", "fire"), the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_14, the script interface's ScrHudElem_Set_18, the script interface's ScrHudElem_SetFloat_0c, the script interface's ScrHudElem_SetAlpha, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_SetColorByte0, the script interface's ScrHudElem_SetColorByte1, the script interface's ScrHudElem_SetColorByte2, the script interface's GScr_HudSetShader ("fieldglasses_reticle"); in an SEH frame, its script strings released
void BroLvl_omaheach_FireReadyZoneThread(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006C07A0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F94u);  // 006C07A6 mov ecx, [0x00921F94]
    Push(c, 0xFFFFFFFFu);  // 006C07AC push 0xFFFFFFFF
    Push(c, 0x35E81Du);  // 006C07AE push 0x35E81D
    Push(c, c.eax);  // 006C07B3 push eax
    W32(c.fs_base, c.esp);  // 006C07B4 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006C07BB sub esp, 0x0C
    Push(c, c.esi);  // 006C07BE push esi
    Push(c, 0x812428u);  // 006C07BF push 0x812428
    c.ecx = c.ecx + 0x8B4u;  // 006C07C4 add ecx, 0x8B4
    CallAt(c, 0x0011DD20, 0x006C07CF);  // 006C07CA call 0x0011DD20
    c.eax = R32(0x921F94u);  // 006C07CF mov eax, [0x00921F94]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8B0u)));  // 006C07D4 mov cl, byte ptr [eax+0x8B0]
    if ((c.ecx & 0xFF) == 0) goto loc_006C0966;  // 006C07DC jz 0x006C0966
    Push(c, 0x82C09Cu);  // 006C07E2 push 0x82C09C
    c.ecx = c.esp + 0xCu;  // 006C07E7 lea ecx, [esp+0x0C]
    c.esi = c.eax + 0x4u;  // 006C07EB lea esi, [eax+0x04]
    CallAt(c, 0x0011EB50, 0x006C07F3);  // 006C07EE call 0x0011EB50
    Push(c, c.eax);  // 006C07F3 push eax
    Push(c, c.ecx);  // 006C07F4 push ecx
    c.ecx = R32(c.esi);  // 006C07F5 mov ecx, [esi]
    c.eax = c.esp;  // 006C07F7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006C07F9 mov [esp+0x14], esp
    Push(c, 0x6BDED0u);  // 006C07FD push 0x6BDED0
    Push(c, 0x0u);  // 006C0802 push 0x00
    Push(c, 0x0u);  // 006C0804 push 0x00
    Push(c, 0x0u);  // 006C0806 push 0x00
    Push(c, 0x0u);  // 006C0808 push 0x00
    W32(c.esp + 0x34u, 0x0u);  // 006C080A mov dword ptr [esp+0x34], 0x00
    W32(c.eax, c.ecx);  // 006C0812 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006C0819);  // 006C0814 call 0x0045A7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 006C0819 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 006C081C add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006C081F lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 006C0823 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006C082C);  // 006C0827 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006C082C mov edx, [0x00921F94]
    if (R32(c.edx + 0xA88u) != c.esi) goto loc_006C0966;  // 006C0838 jnz 0x006C0966
    c.eax = c.esp + 0xCu;  // 006C083E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C0842 push eax
    CallAt(c, R32(0x92248Cu), 0x006C0849);  // 006C0843 call [0x0092248C]
    c.eax = R32(c.eax);  // 006C0849 mov eax, [eax]
    c.ecx = R32(0x921F94u);  // 006C084B mov ecx, [0x00921F94]
    W32(c.ecx + 0xA88u, c.eax);  // 006C0851 mov [ecx+0xA88], eax
    c.edx = R32(0x921F94u);  // 006C0857 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA88u);  // 006C085D mov eax, [edx+0xA88]
    Push(c, 0x1u);  // 006C0863 push 0x01
    Push(c, c.eax);  // 006C0865 push eax
    CallAt(c, R32(0x922A58u), 0x006C086C);  // 006C0866 call [0x00922A58]
    c.ecx = R32(0x921F94u);  // 006C086C mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0xA88u);  // 006C0872 mov edx, [ecx+0xA88]
    Push(c, 0x1u);  // 006C0878 push 0x01
    Push(c, c.edx);  // 006C087A push edx
    CallAt(c, R32(0x922A60u), 0x006C0881);  // 006C087B call [0x00922A60]
    c.eax = R32(0x921F94u);  // 006C0881 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA88u);  // 006C0886 mov ecx, [eax+0xA88]
    Push(c, 0x3F800000u);  // 006C088C push 0x3F800000
    Push(c, c.ecx);  // 006C0891 push ecx
    CallAt(c, R32(0x922A70u), 0x006C0898);  // 006C0892 call [0x00922A70]
    c.edx = R32(0x921F94u);  // 006C0898 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA88u);  // 006C089E mov eax, [edx+0xA88]
    Push(c, 0xFFu);  // 006C08A4 push 0xFF
    Push(c, c.eax);  // 006C08A9 push eax
    CallAt(c, R32(0x922A78u), 0x006C08B0);  // 006C08AA call [0x00922A78]
    c.ecx = R32(0x921F94u);  // 006C08B0 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0xA88u);  // 006C08B6 mov edx, [ecx+0xA88]
    Push(c, 0x140u);  // 006C08BC push 0x140
    Push(c, c.edx);  // 006C08C1 push edx
    CallAt(c, R32(0x922A48u), 0x006C08C8);  // 006C08C2 call [0x00922A48]
    c.eax = R32(0x921F94u);  // 006C08C8 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA88u);  // 006C08CD mov ecx, [eax+0xA88]
    Push(c, 0xF0u);  // 006C08D3 push 0xF0
    Push(c, c.ecx);  // 006C08D8 push ecx
    CallAt(c, R32(0x922A50u), 0x006C08DF);  // 006C08D9 call [0x00922A50]
    c.edx = R32(0x921F94u);  // 006C08DF mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA88u);  // 006C08E5 mov eax, [edx+0xA88]
    Push(c, 0xFFu);  // 006C08EB push 0xFF
    Push(c, c.eax);  // 006C08F0 push eax
    CallAt(c, R32(0x922A80u), 0x006C08F7);  // 006C08F1 call [0x00922A80]
    c.ecx = R32(0x921F94u);  // 006C08F7 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0xA88u);  // 006C08FD mov edx, [ecx+0xA88]
    Push(c, 0x0u);  // 006C0903 push 0x00
    Push(c, c.edx);  // 006C0905 push edx
    CallAt(c, R32(0x922A88u), 0x006C090C);  // 006C0906 call [0x00922A88]
    c.eax = R32(0x921F94u);  // 006C090C mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA88u);  // 006C0911 mov ecx, [eax+0xA88]
    c.esp = c.esp + 0x44u;  // 006C0917 add esp, 0x44
    Push(c, 0x0u);  // 006C091A push 0x00
    Push(c, c.ecx);  // 006C091C push ecx
    CallAt(c, R32(0x922A90u), 0x006C0923);  // 006C091D call [0x00922A90]
    c.esp = c.esp + 0x8u;  // 006C0923 add esp, 0x08
    Push(c, 0x812410u);  // 006C0926 push 0x812410
    c.ecx = c.esp + 0x8u;  // 006C092B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006C0934);  // 006C092F call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006C0934 mov eax, [0x00921F94]
    Push(c, 0x60u);  // 006C0939 push 0x60
    Push(c, 0x60u);  // 006C093B push 0x60
    c.edx = c.esp + 0xCu;  // 006C093D lea edx, [esp+0x0C]
    c.eax = c.eax + 0xA88u;  // 006C0941 add eax, 0xA88
    Push(c, c.edx);  // 006C0946 push edx
    Push(c, c.eax);  // 006C0947 push eax
    W32(c.esp + 0x28u, 0x1u);  // 006C0948 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9228ECu), 0x006C0956);  // 006C0950 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 006C0956 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006C0959 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 006C095D mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006C0966);  // 006C0961 call 0x0011D640
loc_006C0966:
    c.ecx = R32(c.esp + 0x10u);  // 006C0966 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006C096A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006C0971 pop esi
    c.esp = c.esp + 0x18u;  // 006C0972 add esp, 0x18
    return Ret(c);  // 006C0975 ret
}

// BroLvl_omaheach_KeyArrayAliveCheck (006C1240): calls ScrField_5E241A2A_IsDefined_OMAHEACH, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_hash_PROLOGUE
void BroLvl_omaheach_KeyArrayAliveCheck(X86Context& c) {
    Push(c, c.ecx);  // 006C1240 push ecx
    Push(c, c.ebx);  // 006C1241 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 006C1242 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 006C1246 push ebp
    Push(c, c.esi);  // 006C1247 push esi
    Push(c, c.edi);  // 006C1248 push edi
    Push(c, c.ecx);  // 006C1249 push ecx
    c.eax = c.esp;  // 006C124A mov eax, esp
    c.esi = c.esp + 0x17u;  // 006C124C lea esi, [esp+0x17]
    W32(c.eax, c.ebx);  // 006C1250 mov [eax], ebx
    CallAt(c, 0x006B4BB0, 0x006C1257);  // 006C1252 call 0x006B4BB0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 006C1257 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006C1259 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006C135C;  // 006C125E jz 0x006C135C
    c.ebp = 0u;  // 006C1264 xor ebp, ebp
    c.edi = 0x1u;  // 006C1266 mov edi, 0x01
    goto loc_006C1270;  // 006C126B jmp 0x006C1270
loc_006C1270:
    Push(c, c.ebx);  // 006C1270 push ebx
    CallAt(c, 0x0011DB20, 0x006C1276);  // 006C1271 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C1276 add esp, 0x04
    if (c.eax == 0) {  // 006C127B jnz 0x006C1282
        c.eax = 0x922E94u;  // 006C127D mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006C1282 push 0x5E241A2A
    c.ecx = c.eax;  // 006C1287 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006C128E);  // 006C1289 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 006C128E mov eax, [eax+0x08]
    c.edx = 0u;  // 006C1291 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 006C1293 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006C1298 setl dl
    c.eax = c.edx;  // 006C129B mov eax, edx
    if (c.eax == 0) goto loc_006C135C;  // 006C129F jz 0x006C135C
    Push(c, c.ebx);  // 006C12A5 push ebx
    CallAt(c, 0x0011DB20, 0x006C12AB);  // 006C12A6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C12AB add esp, 0x04
    if (c.eax == 0) {  // 006C12B0 jnz 0x006C12B7
        c.eax = 0x922E94u;  // 006C12B2 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006C12B7 push 0x5E241A2A
    c.ecx = c.eax;  // 006C12BC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006C12C3);  // 006C12BE call 0x0045CD50
    c.esi = c.eax;  // 006C12C3 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006C12C5 mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 006C12C8 lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 006C12CD jb 0x006C12DB
        c.eax = c.edi + 0x3u;  // 006C12CF lea eax, [edi+0x03]
        Push(c, c.eax);  // 006C12D2 push eax
        Push(c, c.edi);  // 006C12D3 push edi
        c.ecx = c.esi;  // 006C12D4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C12DB);  // 006C12D6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006C12DB mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 006C12DD add eax, ebp
    c.eax = R32(c.eax);  // 006C12DF mov eax, [eax]
    Push(c, c.eax);  // 006C12E1 push eax
    CallAt(c, R32(0x922210u), 0x006C12E8);  // 006C12E2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006C12E8 add esp, 0x04
    if (c.eax != 0) {  // 006C12ED jz 0x006C134F
        c.eax = R32(c.esp + 0x18u);  // 006C12EF mov eax, [esp+0x18]
        c.ecx = c.esp + 0x1Cu;  // 006C12F3 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 006C12F7 push ecx
        c.edx = c.esp + 0x1Cu;  // 006C12F8 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 006C12FC push edx
        Push(c, c.eax);  // 006C12FD push eax
        CallAt(c, 0x0011DB20, 0x006C1303);  // 006C12FE call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C1303 add esp, 0x04
        if (c.eax == 0) {  // 006C1308 jnz 0x006C130F
            c.eax = 0x922E94u;  // 006C130A mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006C130F push 0x5E241A2A
        c.ecx = c.eax;  // 006C1314 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006C131B);  // 006C1316 call 0x0045CD50
        c.esi = c.eax;  // 006C131B mov esi, eax
        if (c.ebx >= R32(c.esi + 0x8u)) {  // 006C1320 jb 0x006C132E
            c.ecx = c.edi + 0x3u;  // 006C1322 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 006C1325 push ecx
            Push(c, c.edi);  // 006C1326 push edi
            c.ecx = c.esi;  // 006C1327 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006C132E);  // 006C1329 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006C132E mov eax, [esi]
        c.edx = R32(c.eax + c.ebp * 1);  // 006C1330 mov edx, [eax+ebp*1]
        Push(c, c.ecx);  // 006C1333 push ecx
        c.ecx = c.esp;  // 006C1334 mov ecx, esp
        Push(c, 0x6C02D0u);  // 006C1336 push 0x6C02D0
        Push(c, 0x0u);  // 006C133B push 0x00
        Push(c, 0x0u);  // 006C133D push 0x00
        c.eax = c.eax + c.ebp;  // 006C133F add eax, ebp
        Push(c, 0x0u);  // 006C1341 push 0x00
        Push(c, 0x0u);  // 006C1343 push 0x00
        W32(c.ecx, c.edx);  // 006C1345 mov [ecx], edx
        CallAt(c, 0x0045A9D0, 0x006C134C);  // 006C1347 call 0x0045A9D0
        c.esp = c.esp + 0x20u;  // 006C134C add esp, 0x20
    }
    c.ebx = R32(c.esp + 0x18u);  // 006C134F mov ebx, [esp+0x18]
    c.edi = c.edi + 1u;  // 006C1353 inc edi
    c.ebp = c.ebp + 0x4u;  // 006C1354 add ebp, 0x04
    goto loc_006C1270;  // 006C1357 jmp 0x006C1270
loc_006C135C:
    c.edi = Pop(c);  // 006C135C pop edi
    c.esi = Pop(c);  // 006C135D pop esi
    c.ebp = Pop(c);  // 006C135E pop ebp
    c.ebx = Pop(c);  // 006C135F pop ebx
    c.ecx = Pop(c);  // 006C1360 pop ecx
    return Ret(c);  // 006C1361 ret
}

// BroLvl_omaheach_KeyArrayAliveCheckTail (006C126D): calls ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_hash_PROLOGUE
void BroLvl_omaheach_KeyArrayAliveCheckTail(X86Context& c) {
    c.ecx = c.ecx;  // 006C126D lea ecx, [ecx]
loc_006C1270:
    Push(c, c.ebx);  // 006C1270 push ebx
    CallAt(c, 0x0011DB20, 0x006C1276);  // 006C1271 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C1276 add esp, 0x04
    if (c.eax == 0) {  // 006C127B jnz 0x006C1282
        c.eax = 0x922E94u;  // 006C127D mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006C1282 push 0x5E241A2A
    c.ecx = c.eax;  // 006C1287 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006C128E);  // 006C1289 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 006C128E mov eax, [eax+0x08]
    c.edx = 0u;  // 006C1291 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 006C1293 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006C1298 setl dl
    c.eax = c.edx;  // 006C129B mov eax, edx
    if (c.eax != 0) {  // 006C129F jz 0x006C135C
        Push(c, c.ebx);  // 006C12A5 push ebx
        CallAt(c, 0x0011DB20, 0x006C12AB);  // 006C12A6 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C12AB add esp, 0x04
        if (c.eax == 0) {  // 006C12B0 jnz 0x006C12B7
            c.eax = 0x922E94u;  // 006C12B2 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006C12B7 push 0x5E241A2A
        c.ecx = c.eax;  // 006C12BC mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006C12C3);  // 006C12BE call 0x0045CD50
        c.esi = c.eax;  // 006C12C3 mov esi, eax
        c.eax = R32(c.esi + 0x8u);  // 006C12C5 mov eax, [esi+0x08]
        c.ebx = c.edi - 0x1u;  // 006C12C8 lea ebx, [edi-0x01]
        if (c.ebx >= c.eax) {  // 006C12CD jb 0x006C12DB
            c.eax = c.edi + 0x3u;  // 006C12CF lea eax, [edi+0x03]
            Push(c, c.eax);  // 006C12D2 push eax
            Push(c, c.edi);  // 006C12D3 push edi
            c.ecx = c.esi;  // 006C12D4 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006C12DB);  // 006C12D6 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006C12DB mov eax, [esi]
        c.eax = c.eax + c.ebp;  // 006C12DD add eax, ebp
        c.eax = R32(c.eax);  // 006C12DF mov eax, [eax]
        Push(c, c.eax);  // 006C12E1 push eax
        CallAt(c, R32(0x922210u), 0x006C12E8);  // 006C12E2 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 006C12E8 add esp, 0x04
        if (c.eax != 0) {  // 006C12ED jz 0x006C134F
            c.eax = R32(c.esp + 0x18u);  // 006C12EF mov eax, [esp+0x18]
            c.ecx = c.esp + 0x1Cu;  // 006C12F3 lea ecx, [esp+0x1C]
            Push(c, c.ecx);  // 006C12F7 push ecx
            c.edx = c.esp + 0x1Cu;  // 006C12F8 lea edx, [esp+0x1C]
            Push(c, c.edx);  // 006C12FC push edx
            Push(c, c.eax);  // 006C12FD push eax
            CallAt(c, 0x0011DB20, 0x006C1303);  // 006C12FE call 0x0011DB20
            c.esp = c.esp + 0x4u;  // 006C1303 add esp, 0x04
            if (c.eax == 0) {  // 006C1308 jnz 0x006C130F
                c.eax = 0x922E94u;  // 006C130A mov eax, 0x922E94
            }
            Push(c, 0x5E241A2Au);  // 006C130F push 0x5E241A2A
            c.ecx = c.eax;  // 006C1314 mov ecx, eax
            CallAt(c, 0x0045CD50, 0x006C131B);  // 006C1316 call 0x0045CD50
            c.esi = c.eax;  // 006C131B mov esi, eax
            if (c.ebx >= R32(c.esi + 0x8u)) {  // 006C1320 jb 0x006C132E
                c.ecx = c.edi + 0x3u;  // 006C1322 lea ecx, [edi+0x03]
                Push(c, c.ecx);  // 006C1325 push ecx
                Push(c, c.edi);  // 006C1326 push edi
                c.ecx = c.esi;  // 006C1327 mov ecx, esi
                CallAt(c, 0x00015A90, 0x006C132E);  // 006C1329 call 0x00015A90
            }
            c.eax = R32(c.esi);  // 006C132E mov eax, [esi]
            c.edx = R32(c.eax + c.ebp * 1);  // 006C1330 mov edx, [eax+ebp*1]
            Push(c, c.ecx);  // 006C1333 push ecx
            c.ecx = c.esp;  // 006C1334 mov ecx, esp
            Push(c, 0x6C02D0u);  // 006C1336 push 0x6C02D0
            Push(c, 0x0u);  // 006C133B push 0x00
            Push(c, 0x0u);  // 006C133D push 0x00
            c.eax = c.eax + c.ebp;  // 006C133F add eax, ebp
            Push(c, 0x0u);  // 006C1341 push 0x00
            Push(c, 0x0u);  // 006C1343 push 0x00
            W32(c.ecx, c.edx);  // 006C1345 mov [ecx], edx
            CallAt(c, 0x0045A9D0, 0x006C134C);  // 006C1347 call 0x0045A9D0
            c.esp = c.esp + 0x20u;  // 006C134C add esp, 0x20
        }
        c.ebx = R32(c.esp + 0x18u);  // 006C134F mov ebx, [esp+0x18]
        c.edi = c.edi + 1u;  // 006C1353 inc edi
        c.ebp = c.ebp + 0x4u;  // 006C1354 add ebp, 0x04
        goto loc_006C1270;  // 006C1357 jmp 0x006C1270
    }
    c.edi = Pop(c);  // 006C135C pop edi
    c.esi = Pop(c);  // 006C135D pop esi
    c.ebp = Pop(c);  // 006C135E pop ebp
    c.ebx = Pop(c);  // 006C135F pop ebx
    c.ecx = Pop(c);  // 006C1360 pop ecx
    return Ret(c);  // 006C1361 ret
}

// BroLvl_omaha_beach_DepotGunCrew (006C2090): calls ScrField_0032BC4B_OMAHEACH, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_1378, the script interface's ScrActor_SetFloat_82c, the script interface's ScrActor_SetInt_7e8, the script interface's ScrEnt_SetTargetname, Scr_HashName ("loader", "omaha_depot::GuyDeathLoader", "passer", "omaha_depot::GuyDeathPasser" ...), the script interface's GScr_SetEntVar, ScrIface_Jump9E8 ("loader"), ScriptKeyTable_GetArray, DynArray_Resize, BroLvl_omaheach_GetEntKey5E241A2A ("ejecter", "passer"), BroLvl_prologue_DynArray_At_Resize, ScrField_hasweapon, BroScr_PutGunInHand, Scr_StartThread_ent_ent_str_PROLOGUE; threads of BroLvl_omaha_beach_GunCrewEjecterLoaderPasser; in an SEH frame, its script strings released
void BroLvl_omaha_beach_DepotGunCrew(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006C2090 push 0xFFFFFFFF
    Push(c, 0x35E895u);  // 006C2092 push 0x35E895
    c.eax = R32(c.fs_base);  // 006C2097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C209D push eax
    W32(c.fs_base, c.esp);  // 006C209E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006C20A5 push ecx
    Push(c, c.esi);  // 006C20A6 push esi
    Push(c, c.edi);  // 006C20A7 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 006C20A8 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 006C20AC push edi
    W32(c.esp + 0x18u, 0x0u);  // 006C20AD mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922214u), 0x006C20BB);  // 006C20B5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006C20BB add esp, 0x04
    if (c.eax == 0) goto loc_006C2298;  // 006C20C0 jz 0x006C2298
    c.esi = R32(c.esp + 0x20u);  // 006C20C6 mov esi, [esp+0x20]
    Push(c, c.esi);  // 006C20CA push esi
    CallAt(c, R32(0x922214u), 0x006C20D1);  // 006C20CB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006C20D1 add esp, 0x04
    if (c.eax == 0) goto loc_006C2298;  // 006C20D6 jz 0x006C2298
    Push(c, c.ecx);  // 006C20DC push ecx
    c.eax = c.esp;  // 006C20DD mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006C20DF mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006C20E3 mov [eax], esi
    CallAt(c, 0x00699E90, 0x006C20EA);  // 006C20E5 call 0x00699E90
    Push(c, 0x1u);  // 006C20EA push 0x01
    Push(c, c.esi);  // 006C20EC push esi
    W32(c.eax, c.edi);  // 006C20ED mov [eax], edi
    CallAt(c, R32(0x922E0Cu), 0x006C20F5);  // 006C20EF call [0x00922E0C]
    Push(c, 0x0u);  // 006C20F5 push 0x00
    Push(c, c.esi);  // 006C20F7 push esi
    CallAt(c, R32(0x922D94u), 0x006C20FE);  // 006C20F8 call [0x00922D94]
    Push(c, 0x41100000u);  // 006C20FE push 0x41100000
    Push(c, c.esi);  // 006C2103 push esi
    CallAt(c, R32(0x922C8Cu), 0x006C210A);  // 006C2104 call [0x00922C8C]
    Push(c, 0x1u);  // 006C210A push 0x01
    Push(c, c.esi);  // 006C210C push esi
    CallAt(c, R32(0x922D14u), 0x006C2113);  // 006C210D call [0x00922D14]
    c.esp = c.esp + 0x20u;  // 006C2113 add esp, 0x20
    c.eax = c.esp + 0x28u;  // 006C2116 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 006C211A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006C211C mov [esp+0x0C], esp
    Push(c, c.eax);  // 006C2120 push eax
    CallAt(c, 0x0011D5E0, 0x006C2126);  // 006C2121 call 0x0011D5E0
    Push(c, c.esi);  // 006C2126 push esi
    CallAt(c, R32(0x922B54u), 0x006C212D);  // 006C2127 call [0x00922B54]
    c.ecx = c.esp + 0x2Cu;  // 006C212D lea ecx, [esp+0x2C]
    Push(c, 0x7FF37Cu);  // 006C2131 push 0x7FF37C
    Push(c, c.ecx);  // 006C2136 push ecx
    CallAt(c, 0x0011D7C0, 0x006C213C);  // 006C2137 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006C213C add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 006C2141 jz 0x006C214F
        Push(c, 0x818C20u);  // 006C2143 push 0x818C20
        c.edx = c.esp + 0xCu;  // 006C2148 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 006C214C push edx
        goto loc_006C2191;  // 006C214D jmp 0x006C2191
    }
    c.eax = c.esp + 0x24u;  // 006C214F lea eax, [esp+0x24]
    Push(c, 0x7FF368u);  // 006C2153 push 0x7FF368
    Push(c, c.eax);  // 006C2158 push eax
    CallAt(c, 0x0011D7C0, 0x006C215E);  // 006C2159 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C215E add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006C2163 jz 0x006C2171
        Push(c, 0x818C04u);  // 006C2165 push 0x818C04
        c.ecx = c.esp + 0xCu;  // 006C216A lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 006C216E push ecx
        goto loc_006C2191;  // 006C216F jmp 0x006C2191
    }
    c.edx = c.esp + 0x24u;  // 006C2171 lea edx, [esp+0x24]
    Push(c, 0x7FF390u);  // 006C2175 push 0x7FF390
    Push(c, c.edx);  // 006C217A push edx
    CallAt(c, 0x0011D7C0, 0x006C2180);  // 006C217B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C2180 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006C21A8;  // 006C2185 jz 0x006C21A8
    Push(c, 0x818BE4u);  // 006C2187 push 0x818BE4
    c.eax = c.esp + 0xCu;  // 006C218C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C2190 push eax
loc_006C2191:
    CallAt(c, 0x0011D890, 0x006C2196);  // 006C2191 call 0x0011D890
    c.eax = R32(c.eax);  // 006C2196 mov eax, [eax]
    Push(c, c.eax);  // 006C2198 push eax
    Push(c, 0x6730AE8u);  // 006C2199 push 0x6730AE8
    Push(c, c.esi);  // 006C219E push esi
    CallAt(c, R32(0x9221BCu), 0x006C21A5);  // 006C219F call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 006C21A5 add esp, 0x14
loc_006C21A8:
    c.ecx = c.esp + 0x24u;  // 006C21A8 lea ecx, [esp+0x24]
    Push(c, 0x7FF37Cu);  // 006C21AC push 0x7FF37C
    Push(c, c.ecx);  // 006C21B1 push ecx
    CallAt(c, 0x0011D7C0, 0x006C21B7);  // 006C21B2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C21B7 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006C21BC jz 0x006C21F6
        Push(c, c.edi);  // 006C21BE push edi
        CallAt(c, 0x0011DB20, 0x006C21C4);  // 006C21BF call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C21C4 add esp, 0x04
        if (c.eax == 0) {  // 006C21C9 jnz 0x006C21D0
            c.eax = 0x922E94u;  // 006C21CB mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006C21D0 push 0x5E241A2A
        c.ecx = c.eax;  // 006C21D5 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006C21DC);  // 006C21D7 call 0x0045CD50
        c.edi = c.eax;  // 006C21DC mov edi, eax
        c.eax = R32(c.edi + 0x8u);  // 006C21DE mov eax, [edi+0x08]
        if (int32_t(c.eax) == 0) {  // 006C21E3 jnbe 0x006C21F0
            Push(c, 0x4u);  // 006C21E5 push 0x04
            Push(c, 0x1u);  // 006C21E7 push 0x01
            c.ecx = c.edi;  // 006C21E9 mov ecx, edi
            CallAt(c, 0x00015A90, 0x006C21F0);  // 006C21EB call 0x00015A90
        }
        c.edi = R32(c.edi);  // 006C21F0 mov edi, [edi]
        W32(c.edi, c.esi);  // 006C21F2 mov [edi], esi
        goto loc_006C2242;  // 006C21F4 jmp 0x006C2242
    }
    c.edx = c.esp + 0x24u;  // 006C21F6 lea edx, [esp+0x24]
    Push(c, 0x7FF390u);  // 006C21FA push 0x7FF390
    Push(c, c.edx);  // 006C21FF push edx
    CallAt(c, 0x0011D7C0, 0x006C2205);  // 006C2200 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C2205 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006C220A jz 0x006C2210
        Push(c, 0x1u);  // 006C220C push 0x01
        goto loc_006C2228;  // 006C220E jmp 0x006C2228
    }
    c.eax = c.esp + 0x24u;  // 006C2210 lea eax, [esp+0x24]
    Push(c, 0x7FF368u);  // 006C2214 push 0x7FF368
    Push(c, c.eax);  // 006C2219 push eax
    CallAt(c, 0x0011D7C0, 0x006C221F);  // 006C221A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C221F add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006C2242;  // 006C2224 jz 0x006C2242
    Push(c, 0x2u);  // 006C2226 push 0x02
loc_006C2228:
    Push(c, c.ecx);  // 006C2228 push ecx
    c.eax = c.esp;  // 006C2229 mov eax, esp
    W32(c.eax, c.edi);  // 006C222B mov [eax], edi
    W32(c.esp + 0x10u, c.esp);  // 006C222D mov [esp+0x10], esp
    CallAt(c, 0x006B4B80, 0x006C2236);  // 006C2231 call 0x006B4B80
    c.ecx = c.eax;  // 006C2236 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 006C2238 add esp, 0x04
    CallAt(c, 0x0045CB70, 0x006C2240);  // 006C223B call 0x0045CB70
    W32(c.eax, c.esi);  // 006C2240 mov [eax], esi
loc_006C2242:
    Push(c, c.ecx);  // 006C2242 push ecx
    c.eax = c.esp;  // 006C2243 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006C2245 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006C2249 mov [eax], esi
    CallAt(c, 0x001951F0, 0x006C2250);  // 006C224B call 0x001951F0
    W32(c.eax, 0x0u);  // 006C2250 mov dword ptr [eax], 0x00
    c.esp = c.esp + 0x4u;  // 006C2256 add esp, 0x04
    c.eax = 0x36B1A5u;  // 006C2259 mov eax, 0x36B1A5
    Push(c, c.eax);  // 006C225E push eax
    Push(c, c.ecx);  // 006C225F push ecx
    c.eax = c.esp;  // 006C2260 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006C2262 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006C2266 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x006C226D);  // 006C2268 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 006C226D add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 006C2270 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006C2274 push ecx
    c.edx = c.esp + 0x20u;  // 006C2275 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006C2279 push edx
    Push(c, c.ecx);  // 006C227A push ecx
    c.eax = c.esp;  // 006C227B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006C227D mov [esp+0x14], esp
    Push(c, 0x6C0AA0u);  // 006C2281 push 0x6C0AA0
    Push(c, 0x0u);  // 006C2286 push 0x00
    Push(c, 0x0u);  // 006C2288 push 0x00
    Push(c, 0x0u);  // 006C228A push 0x00
    Push(c, 0x0u);  // 006C228C push 0x00
    W32(c.eax, c.esi);  // 006C228E mov [eax], esi
    CallAt(c, 0x0045B3B0, 0x006C2295);  // 006C2290 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 006C2295 add esp, 0x20
loc_006C2298:
    c.ecx = c.esp + 0x24u;  // 006C2298 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006C229C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C22A9);  // 006C22A4 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006C22A9 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 006C22AD pop edi
    W32(c.fs_base, c.ecx);  // 006C22AE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006C22B5 pop esi
    c.esp = c.esp + 0x10u;  // 006C22B6 add esp, 0x10
    return Ret(c);  // 006C22B9 ret
}

// BroLvl_omaheach_ArrayThreadsStrStr (006C3800): calls DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, Scr_StartThread_ent_str_str_u_u_OMAHEACH_6D12E0, Scr_Free; in an SEH frame, its script strings released
void BroLvl_omaheach_ArrayThreadsStrStr(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006C3800 push 0xFFFFFFFF
    Push(c, 0x35E9C8u);  // 006C3802 push 0x35E9C8
    c.eax = R32(c.fs_base);  // 006C3807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C380D push eax
    W32(c.fs_base, c.esp);  // 006C380E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006C3815 push ecx
    Push(c, c.ebx);  // 006C3816 push ebx
    Push(c, c.ebp);  // 006C3817 push ebp
    Push(c, c.esi);  // 006C3818 push esi
    Push(c, c.edi);  // 006C3819 push edi
    c.eax = R32(c.esp + 0x2Cu);  // 006C381A mov eax, [esp+0x2C]
    ua = c.eax;
    c.esi = 0x1u;  // 006C3820 mov esi, 0x01
    W32(c.esp + 0x1Cu, c.esi);  // 006C3825 mov [esp+0x1C], esi
    if (ua == 0) goto loc_006C3918;  // 006C3829 jz 0x006C3918
    c.edx = R32(c.esp + 0x30u);  // 006C382F mov edx, [esp+0x30]
    c.eax = 0u;  // 006C3833 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 006C3837 setnle al
    if (c.eax == 0) goto loc_006C3918;  // 006C383C jz 0x006C3918
    c.ebp = 0u;  // 006C3842 xor ebp, ebp
loc_006C3844:
    c.ecx = R32(c.esp + 0x30u);  // 006C3844 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 006C3848 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006C384D jnb 0x006C3858
        c.eax = R32(c.esp + 0x28u);  // 006C384F mov eax, [esp+0x28]
        c.ebx = c.eax + c.ebp * 1;  // 006C3853 lea ebx, [eax+ebp*1]
        goto loc_006C386D;  // 006C3856 jmp 0x006C386D
    }
    c.ecx = c.esi + 0x3u;  // 006C3858 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006C385B push ecx
    Push(c, c.esi);  // 006C385C push esi
    c.ecx = c.esp + 0x30u;  // 006C385D lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006C3866);  // 006C3861 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006C3866 mov edx, [esp+0x28]
    c.ebx = c.edx + c.ebp * 1;  // 006C386A lea ebx, [edx+ebp*1]
loc_006C386D:
    c.eax = c.ebx;  // 006C386D mov eax, ebx
    c.edi = R32(c.eax);  // 006C386F mov edi, [eax]
    Push(c, 0xCu);  // 006C3871 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C3879);  // 006C3873 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C3879 add esp, 0x04
    if (c.eax != 0) {  // 006C387E jz 0x006C3892
        W32(c.eax, 0x7F5BA0u);  // 006C3880 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B8000u);  // 006C3886 mov dword ptr [eax+0x04], 0x6B8000
        W32(c.eax + 0x8u, c.edi);  // 006C388D mov [eax+0x08], edi
        goto loc_006C3894;  // 006C3890 jmp 0x006C3894
    }
    c.eax = 0u;  // 006C3892 xor eax, eax
loc_006C3894:
    Push(c, 0x0u);  // 006C3894 push 0x00
    Push(c, c.eax);  // 006C3896 push eax
    Push(c, c.edi);  // 006C3897 push edi
    Push(c, 0x0u);  // 006C3898 push 0x00
    Push(c, 0x0u);  // 006C389A push 0x00
    Push(c, 0x0u);  // 006C389C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C38A4);  // 006C389E call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 006C38A4 mov ecx, [esp+0x48]
    c.eax = c.esi - 0x1u;  // 006C38A8 lea eax, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 006C38AB add esp, 0x18
    if (c.eax < c.ecx) {  // 006C38B0 jnb 0x006C38B6
        c.ecx = c.ebx;  // 006C38B2 mov ecx, ebx
        goto loc_006C38CA;  // 006C38B4 jmp 0x006C38CA
    }
    c.eax = c.esi + 0x3u;  // 006C38B6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006C38B9 push eax
    Push(c, c.esi);  // 006C38BA push esi
    c.ecx = c.esp + 0x30u;  // 006C38BB lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006C38C4);  // 006C38BF call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 006C38C4 mov ecx, [esp+0x28]
    c.ecx = c.ecx + c.ebp;  // 006C38C8 add ecx, ebp
loc_006C38CA:
    c.edx = c.esp + 0x40u;  // 006C38CA lea edx, [esp+0x40]
    Push(c, c.edx);  // 006C38CE push edx
    c.eax = c.esp + 0x40u;  // 006C38CF lea eax, [esp+0x40]
    Push(c, c.eax);  // 006C38D3 push eax
    c.edx = c.esp + 0x40u;  // 006C38D4 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006C38D8 push edx
    c.eax = c.esp + 0x40u;  // 006C38D9 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006C38DD push eax
    Push(c, c.ecx);  // 006C38DE push ecx
    c.ecx = R32(c.ecx);  // 006C38DF mov ecx, [ecx]
    c.eax = c.esp;  // 006C38E1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C38E3 mov [esp+0x24], esp
    Push(c, 0x6C1BB0u);  // 006C38E7 push 0x6C1BB0
    Push(c, 0x0u);  // 006C38EC push 0x00
    Push(c, 0x0u);  // 006C38EE push 0x00
    Push(c, 0x0u);  // 006C38F0 push 0x00
    Push(c, 0x0u);  // 006C38F2 push 0x00
    W32(c.eax, c.ecx);  // 006C38F4 mov [eax], ecx
    CallAt(c, 0x006D12E0, 0x006C38FB);  // 006C38F6 call 0x006D12E0
    c.edi = R32(c.esp + 0x58u);  // 006C38FB mov edi, [esp+0x58]
    c.esp = c.esp + 0x28u;  // 006C38FF add esp, 0x28
    c.esi = c.esi + 1u;  // 006C3902 inc esi
    c.eax = 0u;  // 006C3903 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 006C3905 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 006C3908 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 006C390D setl al
    if (c.eax != 0) goto loc_006C3844;  // 006C3912 jnz 0x006C3844
loc_006C3918:
    c.eax = R32(c.esp + 0x28u);  // 006C3918 mov eax, [esp+0x28]
    ua = c.eax;
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 006C391E mov byte ptr [esp+0x1C], 0x00
    if (ua != 0) {  // 006C3923 jz 0x006C392E
        Push(c, c.eax);  // 006C3925 push eax
        CallAt(c, 0x002F5E10, 0x006C392B);  // 006C3926 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C392B add esp, 0x04
    }
    c.ecx = c.esp + 0x3Cu;  // 006C392E lea ecx, [esp+0x3C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006C3932 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C393F);  // 006C393A call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006C393F mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 006C3943 pop edi
    c.esi = Pop(c);  // 006C3944 pop esi
    c.ebp = Pop(c);  // 006C3945 pop ebp
    W32(c.fs_base, c.ecx);  // 006C3946 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C394D pop ebx
    c.esp = c.esp + 0x10u;  // 006C394E add esp, 0x10
    return Ret(c);  // 006C3951 ret
}

// BroLvl_omaheach_Start_beach_Event8aHedgerowSeparation_Etc (006C5210): calls Scr_StartThreadFunctor1 (7 times); threads of BroLvl_omaha_beach_Event8aHedgerowSeparation, BroLvl_omaha_beach_Event8bHedgerowFlank, BroLvl_omaha_beach_AntiTankGun, BroLvl_omaha_beach_Event8cQuietAction, BroLvl_omaha_beach_Event8dEliminateOfficers, BroLvl_omaha_beach_Event8dSaveTheDay, BroLvl_omaha_beach_Event9HedgerowGun
void BroLvl_omaheach_Start_beach_Event8aHedgerowSeparation_Etc(X86Context& c) {
    c.eax = R32(0x921F94u);  // 006C5210 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C5217 jz 0x006C521E
        c.ecx = c.eax + 0x4u;  // 006C5219 lea ecx, [eax+0x04]
        goto loc_006C5220;  // 006C521C jmp 0x006C5220
    }
    c.ecx = 0u;  // 006C521E xor ecx, ecx
loc_006C5220:
    Push(c, c.ecx);  // 006C5220 push ecx
    c.ecx = R32(c.ecx);  // 006C5221 mov ecx, [ecx]
    c.eax = c.esp;  // 006C5223 mov eax, esp
    Push(c, 0x6C40B0u);  // 006C5225 push 0x6C40B0
    Push(c, 0x0u);  // 006C522A push 0x00
    Push(c, 0x0u);  // 006C522C push 0x00
    Push(c, 0x0u);  // 006C522E push 0x00
    Push(c, 0x0u);  // 006C5230 push 0x00
    W32(c.eax, c.ecx);  // 006C5232 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006C5239);  // 006C5234 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006C5239 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C523E add esp, 0x18
    if (c.eax != 0) {  // 006C5243 jz 0x006C524A
        c.ecx = c.eax + 0x4u;  // 006C5245 lea ecx, [eax+0x04]
        goto loc_006C524C;  // 006C5248 jmp 0x006C524C
    }
    c.ecx = 0u;  // 006C524A xor ecx, ecx
loc_006C524C:
    c.edx = R32(c.ecx);  // 006C524C mov edx, [ecx]
    Push(c, c.ecx);  // 006C524E push ecx
    c.eax = c.esp;  // 006C524F mov eax, esp
    Push(c, 0x6A2A00u);  // 006C5251 push 0x6A2A00
    Push(c, 0x0u);  // 006C5256 push 0x00
    Push(c, 0x0u);  // 006C5258 push 0x00
    Push(c, 0x0u);  // 006C525A push 0x00
    Push(c, 0x0u);  // 006C525C push 0x00
    W32(c.eax, c.edx);  // 006C525E mov [eax], edx
    CallAt(c, 0x0011A910, 0x006C5265);  // 006C5260 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006C5265 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C526A add esp, 0x18
    if (c.eax != 0) {  // 006C526F jz 0x006C5276
        c.ecx = c.eax + 0x4u;  // 006C5271 lea ecx, [eax+0x04]
        goto loc_006C5278;  // 006C5274 jmp 0x006C5278
    }
    c.ecx = 0u;  // 006C5276 xor ecx, ecx
loc_006C5278:
    Push(c, c.ecx);  // 006C5278 push ecx
    c.ecx = R32(c.ecx);  // 006C5279 mov ecx, [ecx]
    c.eax = c.esp;  // 006C527B mov eax, esp
    Push(c, 0x6B2920u);  // 006C527D push 0x6B2920
    Push(c, 0x0u);  // 006C5282 push 0x00
    Push(c, 0x0u);  // 006C5284 push 0x00
    Push(c, 0x0u);  // 006C5286 push 0x00
    Push(c, 0x0u);  // 006C5288 push 0x00
    W32(c.eax, c.ecx);  // 006C528A mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006C5291);  // 006C528C call 0x0011A910
    c.eax = R32(0x921F94u);  // 006C5291 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C5296 add esp, 0x18
    if (c.eax != 0) {  // 006C529B jz 0x006C52A2
        c.ecx = c.eax + 0x4u;  // 006C529D lea ecx, [eax+0x04]
        goto loc_006C52A4;  // 006C52A0 jmp 0x006C52A4
    }
    c.ecx = 0u;  // 006C52A2 xor ecx, ecx
loc_006C52A4:
    c.edx = R32(c.ecx);  // 006C52A4 mov edx, [ecx]
    Push(c, c.ecx);  // 006C52A6 push ecx
    c.eax = c.esp;  // 006C52A7 mov eax, esp
    Push(c, 0x6B27D0u);  // 006C52A9 push 0x6B27D0
    Push(c, 0x0u);  // 006C52AE push 0x00
    Push(c, 0x0u);  // 006C52B0 push 0x00
    Push(c, 0x0u);  // 006C52B2 push 0x00
    Push(c, 0x0u);  // 006C52B4 push 0x00
    W32(c.eax, c.edx);  // 006C52B6 mov [eax], edx
    CallAt(c, 0x0011A910, 0x006C52BD);  // 006C52B8 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006C52BD mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C52C2 add esp, 0x18
    if (c.eax != 0) {  // 006C52C7 jz 0x006C52CE
        c.ecx = c.eax + 0x4u;  // 006C52C9 lea ecx, [eax+0x04]
        goto loc_006C52D0;  // 006C52CC jmp 0x006C52D0
    }
    c.ecx = 0u;  // 006C52CE xor ecx, ecx
loc_006C52D0:
    Push(c, c.ecx);  // 006C52D0 push ecx
    c.ecx = R32(c.ecx);  // 006C52D1 mov ecx, [ecx]
    c.eax = c.esp;  // 006C52D3 mov eax, esp
    Push(c, 0x6A2F90u);  // 006C52D5 push 0x6A2F90
    Push(c, 0x0u);  // 006C52DA push 0x00
    Push(c, 0x0u);  // 006C52DC push 0x00
    Push(c, 0x0u);  // 006C52DE push 0x00
    Push(c, 0x0u);  // 006C52E0 push 0x00
    W32(c.eax, c.ecx);  // 006C52E2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006C52E9);  // 006C52E4 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006C52E9 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C52EE add esp, 0x18
    if (c.eax != 0) {  // 006C52F3 jz 0x006C52FA
        c.ecx = c.eax + 0x4u;  // 006C52F5 lea ecx, [eax+0x04]
        goto loc_006C52FC;  // 006C52F8 jmp 0x006C52FC
    }
    c.ecx = 0u;  // 006C52FA xor ecx, ecx
loc_006C52FC:
    c.edx = R32(c.ecx);  // 006C52FC mov edx, [ecx]
    Push(c, c.ecx);  // 006C52FE push ecx
    c.eax = c.esp;  // 006C52FF mov eax, esp
    Push(c, 0x6A3810u);  // 006C5301 push 0x6A3810
    Push(c, 0x0u);  // 006C5306 push 0x00
    Push(c, 0x0u);  // 006C5308 push 0x00
    Push(c, 0x0u);  // 006C530A push 0x00
    Push(c, 0x0u);  // 006C530C push 0x00
    W32(c.eax, c.edx);  // 006C530E mov [eax], edx
    CallAt(c, 0x0011A910, 0x006C5315);  // 006C5310 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006C5315 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C531A add esp, 0x18
    if (c.eax != 0) {  // 006C531F jz 0x006C5326
        c.eax = c.eax + 0x4u;  // 006C5321 add eax, 0x04
        goto loc_006C5328;  // 006C5324 jmp 0x006C5328
    }
    c.eax = 0u;  // 006C5326 xor eax, eax
loc_006C5328:
    c.eax = R32(c.eax);  // 006C5328 mov eax, [eax]
    Push(c, c.ecx);  // 006C532A push ecx
    c.ecx = c.esp;  // 006C532B mov ecx, esp
    Push(c, 0x6A3FD0u);  // 006C532D push 0x6A3FD0
    Push(c, 0x0u);  // 006C5332 push 0x00
    Push(c, 0x0u);  // 006C5334 push 0x00
    Push(c, 0x0u);  // 006C5336 push 0x00
    Push(c, 0x0u);  // 006C5338 push 0x00
    W32(c.ecx, c.eax);  // 006C533A mov [ecx], eax
    CallAt(c, 0x0011A910, 0x006C5341);  // 006C533C call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006C5341 add esp, 0x18
    return Ret(c);  // 006C5344 ret
}

// BroLvl_omaha_beach_InitDialogueHawkins (006C5EE0): calls HashMap_Index_PROLOGUE_464110 ("OMA_E04L20_HAW_Thatdrawsl"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E04L25_HAW_Protectthe"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E04L26_HAW_Takeouttho"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E05L01_HAW_Herecomest"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E05L06_HAW_Keeppushin"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E05L07_HAW_WireaheadS"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E05L09_HAW_Itsthrough"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E05L12_HAW_Panzerfaus"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E05L13_HAW_Advanceupt"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E06L02_HAW_Wegostraig"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E06L03_HAW_Gettheengi"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110, StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110, StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E06L09_HAW_Wegottablo"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E06L15_HAW_Retrieveth"), StringMap_Index_PROLOGUE_461120
void BroLvl_omaha_beach_InitDialogueHawkins(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 006C5EE0 sub esp, 0x08
    Push(c, c.esi);  // 006C5EE3 push esi
    Push(c, 0x818FD4u);  // 006C5EE4 push 0x818FD4
    c.eax = c.esp + 0x8u;  // 006C5EE9 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006C5EED push eax
    c.ecx = c.esp + 0x10u;  // 006C5EEE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C5EF2 push ecx
    c.ecx = R32(0x921F94u);  // 006C5EF3 mov ecx, [0x00921F94]
    c.esi = 0xC54429A9u;  // 006C5EF9 mov esi, 0xC54429A9
    c.ecx = c.ecx + 0x124u;  // 006C5EFE add ecx, 0x124
    W32(c.esp + 0x10u, 0xE5E3B9CFu);  // 006C5F04 mov dword ptr [esp+0x10], 0xE5E3B9CF
    W32(c.esp + 0x14u, c.esi);  // 006C5F0C mov [esp+0x14], esi
    CallAt(c, 0x00464110, 0x006C5F15);  // 006C5F10 call 0x00464110
    c.ecx = c.eax;  // 006C5F15 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C5F1C);  // 006C5F17 call 0x00461120
    c.ecx = c.eax;  // 006C5F1C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C5F23);  // 006C5F1E call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006C5F23 mov ecx, [0x00921F94]
    Push(c, 0x818FB8u);  // 006C5F29 push 0x818FB8
    c.edx = c.esp + 0xCu;  // 006C5F2E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C5F32 push edx
    c.eax = c.esp + 0xCu;  // 006C5F33 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C5F37 push eax
    c.ecx = c.ecx + 0x124u;  // 006C5F38 add ecx, 0x124
    W32(c.esp + 0x14u, 0xE6F9ACD6u);  // 006C5F3E mov dword ptr [esp+0x14], 0xE6F9ACD6
    W32(c.esp + 0x10u, c.esi);  // 006C5F46 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C5F4F);  // 006C5F4A call 0x00464110
    c.ecx = c.eax;  // 006C5F4F mov ecx, eax
    CallAt(c, 0x00461120, 0x006C5F56);  // 006C5F51 call 0x00461120
    c.ecx = c.eax;  // 006C5F56 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C5F5D);  // 006C5F58 call 0x0011DD20
    Push(c, 0x818F9Cu);  // 006C5F5D push 0x818F9C
    c.ecx = c.esp + 0xCu;  // 006C5F62 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C5F66 push ecx
    c.ecx = R32(0x921F94u);  // 006C5F67 mov ecx, [0x00921F94]
    c.edx = c.esp + 0xCu;  // 006C5F6D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C5F71 push edx
    c.ecx = c.ecx + 0x124u;  // 006C5F72 add ecx, 0x124
    W32(c.esp + 0x14u, 0xB3993FF8u);  // 006C5F78 mov dword ptr [esp+0x14], 0xB3993FF8
    W32(c.esp + 0x10u, c.esi);  // 006C5F80 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C5F89);  // 006C5F84 call 0x00464110
    c.ecx = c.eax;  // 006C5F89 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C5F90);  // 006C5F8B call 0x00461120
    c.ecx = c.eax;  // 006C5F90 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C5F97);  // 006C5F92 call 0x0011DD20
    Push(c, 0x818F80u);  // 006C5F97 push 0x818F80
    c.eax = c.esp + 0xCu;  // 006C5F9C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C5FA0 push eax
    c.ecx = c.esp + 0xCu;  // 006C5FA1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C5FA5 push ecx
    c.ecx = R32(0x921F94u);  // 006C5FA6 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x124u;  // 006C5FAC add ecx, 0x124
    W32(c.esp + 0x14u, 0xFD51B3E1u);  // 006C5FB2 mov dword ptr [esp+0x14], 0xFD51B3E1
    W32(c.esp + 0x10u, c.esi);  // 006C5FBA mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C5FC3);  // 006C5FBE call 0x00464110
    c.ecx = c.eax;  // 006C5FC3 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C5FCA);  // 006C5FC5 call 0x00461120
    c.ecx = c.eax;  // 006C5FCA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C5FD1);  // 006C5FCC call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006C5FD1 mov ecx, [0x00921F94]
    Push(c, 0x818F64u);  // 006C5FD7 push 0x818F64
    c.edx = c.esp + 0xCu;  // 006C5FDC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C5FE0 push edx
    c.eax = c.esp + 0xCu;  // 006C5FE1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C5FE5 push eax
    c.ecx = c.ecx + 0x124u;  // 006C5FE6 add ecx, 0x124
    W32(c.esp + 0x14u, 0xCD992BACu);  // 006C5FEC mov dword ptr [esp+0x14], 0xCD992BAC
    W32(c.esp + 0x10u, c.esi);  // 006C5FF4 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C5FFD);  // 006C5FF8 call 0x00464110
    c.ecx = c.eax;  // 006C5FFD mov ecx, eax
    CallAt(c, 0x00461120, 0x006C6004);  // 006C5FFF call 0x00461120
    c.ecx = c.eax;  // 006C6004 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C600B);  // 006C6006 call 0x0011DD20
    Push(c, 0x818F48u);  // 006C600B push 0x818F48
    c.ecx = c.esp + 0xCu;  // 006C6010 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C6014 push ecx
    c.ecx = R32(0x921F94u);  // 006C6015 mov ecx, [0x00921F94]
    c.edx = c.esp + 0xCu;  // 006C601B lea edx, [esp+0x0C]
    W32(c.esp + 0x10u, 0xAE4182ACu);  // 006C601F mov dword ptr [esp+0x10], 0xAE4182AC
    W32(c.esp + 0xCu, c.esi);  // 006C6027 mov [esp+0x0C], esi
    Push(c, c.edx);  // 006C602B push edx
    c.ecx = c.ecx + 0x124u;  // 006C602C add ecx, 0x124
    CallAt(c, 0x00464110, 0x006C6037);  // 006C6032 call 0x00464110
    c.ecx = c.eax;  // 006C6037 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C603E);  // 006C6039 call 0x00461120
    c.ecx = c.eax;  // 006C603E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C6045);  // 006C6040 call 0x0011DD20
    Push(c, 0x818F2Cu);  // 006C6045 push 0x818F2C
    c.eax = c.esp + 0xCu;  // 006C604A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C604E push eax
    c.ecx = c.esp + 0xCu;  // 006C604F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C6053 push ecx
    c.ecx = R32(0x921F94u);  // 006C6054 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x124u;  // 006C605A add ecx, 0x124
    W32(c.esp + 0x14u, 0xFDE70FDBu);  // 006C6060 mov dword ptr [esp+0x14], 0xFDE70FDB
    W32(c.esp + 0x10u, c.esi);  // 006C6068 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C6071);  // 006C606C call 0x00464110
    c.ecx = c.eax;  // 006C6071 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C6078);  // 006C6073 call 0x00461120
    c.ecx = c.eax;  // 006C6078 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C607F);  // 006C607A call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006C607F mov ecx, [0x00921F94]
    Push(c, 0x818F10u);  // 006C6085 push 0x818F10
    c.edx = c.esp + 0xCu;  // 006C608A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C608E push edx
    c.eax = c.esp + 0xCu;  // 006C608F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C6093 push eax
    c.ecx = c.ecx + 0x124u;  // 006C6094 add ecx, 0x124
    W32(c.esp + 0x14u, 0x67E0E86Bu);  // 006C609A mov dword ptr [esp+0x14], 0x67E0E86B
    W32(c.esp + 0x10u, c.esi);  // 006C60A2 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C60AB);  // 006C60A6 call 0x00464110
    c.ecx = c.eax;  // 006C60AB mov ecx, eax
    CallAt(c, 0x00461120, 0x006C60B2);  // 006C60AD call 0x00461120
    c.ecx = c.eax;  // 006C60B2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C60B9);  // 006C60B4 call 0x0011DD20
    Push(c, 0x818EF4u);  // 006C60B9 push 0x818EF4
    c.ecx = c.esp + 0xCu;  // 006C60BE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C60C2 push ecx
    c.ecx = R32(0x921F94u);  // 006C60C3 mov ecx, [0x00921F94]
    c.edx = c.esp + 0xCu;  // 006C60C9 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C60CD push edx
    c.ecx = c.ecx + 0x124u;  // 006C60CE add ecx, 0x124
    W32(c.esp + 0x14u, 0xB0F31D0Au);  // 006C60D4 mov dword ptr [esp+0x14], 0xB0F31D0A
    W32(c.esp + 0x10u, c.esi);  // 006C60DC mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C60E5);  // 006C60E0 call 0x00464110
    c.ecx = c.eax;  // 006C60E5 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C60EC);  // 006C60E7 call 0x00461120
    c.ecx = c.eax;  // 006C60EC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C60F3);  // 006C60EE call 0x0011DD20
    Push(c, 0x818ED8u);  // 006C60F3 push 0x818ED8
    c.eax = c.esp + 0xCu;  // 006C60F8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C60FC push eax
    c.ecx = c.esp + 0xCu;  // 006C60FD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C6101 push ecx
    c.ecx = R32(0x921F94u);  // 006C6102 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x124u;  // 006C6108 add ecx, 0x124
    W32(c.esp + 0x14u, 0xB8A0FB2u);  // 006C610E mov dword ptr [esp+0x14], 0xB8A0FB2
    W32(c.esp + 0x10u, c.esi);  // 006C6116 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C611F);  // 006C611A call 0x00464110
    c.ecx = c.eax;  // 006C611F mov ecx, eax
    CallAt(c, 0x00461120, 0x006C6126);  // 006C6121 call 0x00461120
    c.ecx = c.eax;  // 006C6126 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C612D);  // 006C6128 call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006C612D mov ecx, [0x00921F94]
    Push(c, 0x818EBCu);  // 006C6133 push 0x818EBC
    c.edx = c.esp + 0xCu;  // 006C6138 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C613C push edx
    c.eax = c.esp + 0xCu;  // 006C613D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C6141 push eax
    c.ecx = c.ecx + 0x124u;  // 006C6142 add ecx, 0x124
    W32(c.esp + 0x14u, 0xFC93B2E2u);  // 006C6148 mov dword ptr [esp+0x14], 0xFC93B2E2
    W32(c.esp + 0x10u, c.esi);  // 006C6150 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C6159);  // 006C6154 call 0x00464110
    c.ecx = c.eax;  // 006C6159 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C6160);  // 006C615B call 0x00461120
    c.ecx = c.eax;  // 006C6160 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C6167);  // 006C6162 call 0x0011DD20
    Push(c, 0x818EA0u);  // 006C6167 push 0x818EA0
    c.ecx = c.esp + 0xCu;  // 006C616C lea ecx, [esp+0x0C]
    W32(c.esp + 0xCu, 0xFC99142Du);  // 006C6170 mov dword ptr [esp+0x0C], 0xFC99142D
    W32(c.esp + 0x8u, c.esi);  // 006C6178 mov [esp+0x08], esi
    Push(c, c.ecx);  // 006C617C push ecx
    c.edx = c.esp + 0xCu;  // 006C617D lea edx, [esp+0x0C]
    c.ecx = R32(0x921F94u);  // 006C6181 mov ecx, [0x00921F94]
    Push(c, c.edx);  // 006C6187 push edx
    c.ecx = c.ecx + 0x124u;  // 006C6188 add ecx, 0x124
    CallAt(c, 0x00464110, 0x006C6193);  // 006C618E call 0x00464110
    c.ecx = c.eax;  // 006C6193 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C619A);  // 006C6195 call 0x00461120
    c.ecx = c.eax;  // 006C619A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C61A1);  // 006C619C call 0x0011DD20
    Push(c, 0x818E84u);  // 006C61A1 push 0x818E84
    c.eax = c.esp + 0xCu;  // 006C61A6 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C61AA push eax
    c.ecx = c.esp + 0xCu;  // 006C61AB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C61AF push ecx
    c.ecx = R32(0x921F94u);  // 006C61B0 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x124u;  // 006C61B6 add ecx, 0x124
    W32(c.esp + 0x14u, 0xF63BAF45u);  // 006C61BC mov dword ptr [esp+0x14], 0xF63BAF45
    W32(c.esp + 0x10u, c.esi);  // 006C61C4 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C61CD);  // 006C61C8 call 0x00464110
    c.ecx = c.eax;  // 006C61CD mov ecx, eax
    CallAt(c, 0x00461120, 0x006C61D4);  // 006C61CF call 0x00461120
    c.ecx = c.eax;  // 006C61D4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C61DB);  // 006C61D6 call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006C61DB mov ecx, [0x00921F94]
    Push(c, 0x818E68u);  // 006C61E1 push 0x818E68
    c.edx = c.esp + 0xCu;  // 006C61E6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C61EA push edx
    c.eax = c.esp + 0xCu;  // 006C61EB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C61EF push eax
    c.ecx = c.ecx + 0x124u;  // 006C61F0 add ecx, 0x124
    W32(c.esp + 0x14u, 0x583831Au);  // 006C61F6 mov dword ptr [esp+0x14], 0x583831A
    W32(c.esp + 0x10u, c.esi);  // 006C61FE mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C6207);  // 006C6202 call 0x00464110
    c.ecx = c.eax;  // 006C6207 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C620E);  // 006C6209 call 0x00461120
    c.ecx = c.eax;  // 006C620E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C6215);  // 006C6210 call 0x0011DD20
    Push(c, 0x818E4Cu);  // 006C6215 push 0x818E4C
    c.ecx = c.esp + 0xCu;  // 006C621A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C621E push ecx
    c.ecx = R32(0x921F94u);  // 006C621F mov ecx, [0x00921F94]
    c.edx = c.esp + 0xCu;  // 006C6225 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C6229 push edx
    c.ecx = c.ecx + 0x124u;  // 006C622A add ecx, 0x124
    W32(c.esp + 0x14u, 0x7E98BC82u);  // 006C6230 mov dword ptr [esp+0x14], 0x7E98BC82
    W32(c.esp + 0x10u, c.esi);  // 006C6238 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C6241);  // 006C623C call 0x00464110
    c.ecx = c.eax;  // 006C6241 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C6248);  // 006C6243 call 0x00461120
    c.ecx = c.eax;  // 006C6248 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C624F);  // 006C624A call 0x0011DD20
    c.esi = Pop(c);  // 006C624F pop esi
    c.esp = c.esp + 0x8u;  // 006C6250 add esp, 0x08
    return Ret(c);  // 006C6253 ret
}

// BroLvl_omaha_beach_InitDialogueBloomfield (006C6260): calls HashMap_Index_PROLOGUE_464110 ("OMA_E04L24_BLO_Anotherwav"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E04L27_BLO_MoreJerrie"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E05L02_BLO_Whydidntwe"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E05L10_BLO_Keepitroll"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E05L11_BLO_Wherethehe"), StringMap_Index_PROLOGUE_461120
void BroLvl_omaha_beach_InitDialogueBloomfield(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 006C6260 sub esp, 0x08
    Push(c, c.esi);  // 006C6263 push esi
    Push(c, 0x819060u);  // 006C6264 push 0x819060
    c.eax = c.esp + 0x8u;  // 006C6269 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006C626D push eax
    c.ecx = c.esp + 0x10u;  // 006C626E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C6272 push ecx
    c.ecx = R32(0x921F94u);  // 006C6273 mov ecx, [0x00921F94]
    c.esi = 0x1C593687u;  // 006C6279 mov esi, 0x1C593687
    c.ecx = c.ecx + 0x124u;  // 006C627E add ecx, 0x124
    W32(c.esp + 0x10u, 0x20989DF1u);  // 006C6284 mov dword ptr [esp+0x10], 0x20989DF1
    W32(c.esp + 0x14u, c.esi);  // 006C628C mov [esp+0x14], esi
    CallAt(c, 0x00464110, 0x006C6295);  // 006C6290 call 0x00464110
    c.ecx = c.eax;  // 006C6295 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C629C);  // 006C6297 call 0x00461120
    c.ecx = c.eax;  // 006C629C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C62A3);  // 006C629E call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006C62A3 mov ecx, [0x00921F94]
    Push(c, 0x819044u);  // 006C62A9 push 0x819044
    c.edx = c.esp + 0xCu;  // 006C62AE lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C62B2 push edx
    c.eax = c.esp + 0xCu;  // 006C62B3 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C62B7 push eax
    c.ecx = c.ecx + 0x124u;  // 006C62B8 add ecx, 0x124
    W32(c.esp + 0x14u, 0x6499090Eu);  // 006C62BE mov dword ptr [esp+0x14], 0x6499090E
    W32(c.esp + 0x10u, c.esi);  // 006C62C6 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C62CF);  // 006C62CA call 0x00464110
    c.ecx = c.eax;  // 006C62CF mov ecx, eax
    CallAt(c, 0x00461120, 0x006C62D6);  // 006C62D1 call 0x00461120
    c.ecx = c.eax;  // 006C62D6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C62DD);  // 006C62D8 call 0x0011DD20
    Push(c, 0x819028u);  // 006C62DD push 0x819028
    c.ecx = c.esp + 0xCu;  // 006C62E2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C62E6 push ecx
    c.ecx = R32(0x921F94u);  // 006C62E7 mov ecx, [0x00921F94]
    c.edx = c.esp + 0xCu;  // 006C62ED lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C62F1 push edx
    c.ecx = c.ecx + 0x124u;  // 006C62F2 add ecx, 0x124
    W32(c.esp + 0x14u, 0x22845596u);  // 006C62F8 mov dword ptr [esp+0x14], 0x22845596
    W32(c.esp + 0x10u, c.esi);  // 006C6300 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C6309);  // 006C6304 call 0x00464110
    c.ecx = c.eax;  // 006C6309 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C6310);  // 006C630B call 0x00461120
    c.ecx = c.eax;  // 006C6310 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C6317);  // 006C6312 call 0x0011DD20
    Push(c, 0x81900Cu);  // 006C6317 push 0x81900C
    c.eax = c.esp + 0xCu;  // 006C631C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C6320 push eax
    c.ecx = c.esp + 0xCu;  // 006C6321 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C6325 push ecx
    c.ecx = R32(0x921F94u);  // 006C6326 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x124u;  // 006C632C add ecx, 0x124
    W32(c.esp + 0x14u, 0x2389B71Au);  // 006C6332 mov dword ptr [esp+0x14], 0x2389B71A
    W32(c.esp + 0x10u, c.esi);  // 006C633A mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C6343);  // 006C633E call 0x00464110
    c.ecx = c.eax;  // 006C6343 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C634A);  // 006C6345 call 0x00461120
    c.ecx = c.eax;  // 006C634A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C6351);  // 006C634C call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006C6351 mov ecx, [0x00921F94]
    Push(c, 0x818FF0u);  // 006C6357 push 0x818FF0
    c.edx = c.esp + 0xCu;  // 006C635C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C6360 push edx
    c.eax = c.esp + 0xCu;  // 006C6361 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C6365 push eax
    c.ecx = c.ecx + 0x124u;  // 006C6366 add ecx, 0x124
    W32(c.esp + 0x14u, 0xBB871293u);  // 006C636C mov dword ptr [esp+0x14], 0xBB871293
    W32(c.esp + 0x10u, c.esi);  // 006C6374 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006C637D);  // 006C6378 call 0x00464110
    c.ecx = c.eax;  // 006C637D mov ecx, eax
    CallAt(c, 0x00461120, 0x006C6384);  // 006C637F call 0x00461120
    c.ecx = c.eax;  // 006C6384 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C638B);  // 006C6386 call 0x0011DD20
    c.esi = Pop(c);  // 006C638B pop esi
    c.esp = c.esp + 0x8u;  // 006C638C add esp, 0x08
    return Ret(c);  // 006C638F ret
}

// BroLvl_omaha_beach_SetupDrones (006C6390): calls StringMap_Index_PROLOGUE_461120 ("omaha_drones"), HashMap_Index_PROLOGUE_4642B0 ("c_1stInffall_Multi_2E"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("c_1stInffall_Multi_2E"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_omaha_beach_SetupDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 006C6390 sub esp, 0x10
    c.ecx = R32(0x921F94u);  // 006C6393 mov ecx, [0x00921F94]
    Push(c, c.esi);  // 006C6399 push esi
    Push(c, c.edi);  // 006C639A push edi
    Push(c, 0x815B2Cu);  // 006C639B push 0x815B2C
    c.eax = c.esp + 0xCu;  // 006C63A0 lea eax, [esp+0x0C]
    c.edi = 0x658F814Au;  // 006C63A4 mov edi, 0x658F814A
    Push(c, c.eax);  // 006C63A9 push eax
    c.ecx = c.ecx + 0x238u;  // 006C63AA add ecx, 0x238
    W32(c.esp + 0x10u, c.edi);  // 006C63B0 mov [esp+0x10], edi
    CallAt(c, 0x00461120, 0x006C63B9);  // 006C63B4 call 0x00461120
    c.ecx = c.eax;  // 006C63B9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C63C0);  // 006C63BB call 0x0011DD20
    Push(c, 0x816B30u);  // 006C63C0 push 0x816B30
    c.ecx = c.esp + 0xCu;  // 006C63C5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C63C9 push ecx
    c.ecx = R32(0x921F94u);  // 006C63CA mov ecx, [0x00921F94]
    c.edx = c.esp + 0x18u;  // 006C63D0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C63D4 push edx
    c.ecx = c.ecx + 0x814u;  // 006C63D5 add ecx, 0x814
    W32(c.esp + 0x14u, 0x0u);  // 006C63DB mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x1Cu, c.edi);  // 006C63E3 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x006C63EC);  // 006C63E7 call 0x004642B0
    c.ecx = c.eax;  // 006C63EC mov ecx, eax
    CallAt(c, 0x00461230, 0x006C63F3);  // 006C63EE call 0x00461230
    c.ecx = c.eax;  // 006C63F3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C63FA);  // 006C63F5 call 0x0011DD20
    Push(c, 0x816B30u);  // 006C63FA push 0x816B30
    c.eax = c.esp + 0x14u;  // 006C63FF lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C6403 push eax
    c.ecx = c.esp + 0x10u;  // 006C6404 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C6408 push ecx
    c.ecx = R32(0x921F94u);  // 006C6409 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x814u;  // 006C640F add ecx, 0x814
    W32(c.esp + 0x1Cu, 0x1u);  // 006C6415 mov dword ptr [esp+0x1C], 0x01
    W32(c.esp + 0x14u, c.edi);  // 006C641D mov [esp+0x14], edi
    CallAt(c, 0x004642B0, 0x006C6426);  // 006C6421 call 0x004642B0
    c.ecx = c.eax;  // 006C6426 mov ecx, eax
    CallAt(c, 0x00461230, 0x006C642D);  // 006C6428 call 0x00461230
    c.ecx = c.eax;  // 006C642D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C6434);  // 006C642F call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006C6434 mov ecx, [0x00921F94]
    Push(c, 0x7F8584u);  // 006C643A push 0x7F8584
    c.edx = c.esp + 0x14u;  // 006C643F lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C6443 push edx
    c.eax = c.esp + 0x10u;  // 006C6444 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006C6448 push eax
    c.ecx = c.ecx + 0x274u;  // 006C6449 add ecx, 0x274
    W32(c.esp + 0x1Cu, 0x0u);  // 006C644F mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0x14u, c.edi);  // 006C6457 mov [esp+0x14], edi
    CallAt(c, 0x004642B0, 0x006C6460);  // 006C645B call 0x004642B0
    c.ecx = c.eax;  // 006C6460 mov ecx, eax
    CallAt(c, 0x00461230, 0x006C6467);  // 006C6462 call 0x00461230
    c.ecx = c.eax;  // 006C6467 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C646E);  // 006C6469 call 0x0011DD20
    c.esi = R32(0x921F94u);  // 006C646E mov esi, [0x00921F94]
    c.ecx = c.esp + 0x10u;  // 006C6474 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C6478 push ecx
    c.edx = c.esp + 0xCu;  // 006C6479 lea edx, [esp+0x0C]
    c.esi = c.esi + 0x7C8u;  // 006C647D add esi, 0x7C8
    Push(c, c.edx);  // 006C6483 push edx
    c.ecx = c.esi;  // 006C6484 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006C6486 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006C648F);  // 006C648A call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 006C648F mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C6496 jnz 0x006C64B8
        c.eax = R32(0x922EC0u);  // 006C6498 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x10u;  // 006C649D lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006C64A1 push ecx
        c.edx = c.esp + 0xCu;  // 006C64A2 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 006C64A6 push edx
        c.ecx = c.esi;  // 006C64A7 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 006C64A9 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, c.eax);  // 006C64AD mov [esp+0x1C], eax
        CallAt(c, 0x004608A0, 0x006C64B6);  // 006C64B1 call 0x004608A0
        c.eax = R32(c.eax);  // 006C64B6 mov eax, [eax]
    }
    c.ecx = R32(0x8CAC10u);  // 006C64B8 mov ecx, [0x008CAC10]
    Push(c, c.ebx);  // 006C64BE push ebx
    W32(c.eax + 0xCu, c.ecx);  // 006C64BF mov [eax+0x0C], ecx
    c.ecx = R32(0x921F94u);  // 006C64C2 mov ecx, [0x00921F94]
    c.edx = c.esp + 0x14u;  // 006C64C8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C64CC push edx
    c.eax = c.esp + 0x10u;  // 006C64CD lea eax, [esp+0x10]
    c.ebx = 0x6E28ADC5u;  // 006C64D1 mov ebx, 0x6E28ADC5
    Push(c, c.eax);  // 006C64D6 push eax
    c.ecx = c.ecx + 0x744u;  // 006C64D7 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 006C64DD mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 006C64E1 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x006C64EA);  // 006C64E5 call 0x00464380
    c.ecx = c.eax;  // 006C64EA mov ecx, eax
    CallAt(c, 0x004612F0, 0x006C64F1);  // 006C64EC call 0x004612F0
    c.esi = c.eax;  // 006C64F1 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006C64F3 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006C64F8 jnbe 0x006C6505
        Push(c, 0x4u);  // 006C64FA push 0x04
        Push(c, 0x1u);  // 006C64FC push 0x01
        c.ecx = c.esi;  // 006C64FE mov ecx, esi
        CallAt(c, 0x0045D480, 0x006C6505);  // 006C6500 call 0x0045D480
    }
    c.ecx = R32(0x8CABA4u);  // 006C6505 mov ecx, [0x008CABA4]
    c.esi = R32(c.esi);  // 006C650B mov esi, [esi]
    W32(c.esi, c.ecx);  // 006C650D mov [esi], ecx
    c.ecx = R32(0x921F94u);  // 006C650F mov ecx, [0x00921F94]
    c.edx = c.esp + 0x14u;  // 006C6515 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C6519 push edx
    c.eax = c.esp + 0x10u;  // 006C651A lea eax, [esp+0x10]
    Push(c, c.eax);  // 006C651E push eax
    c.ecx = c.ecx + 0x744u;  // 006C651F add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 006C6525 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 006C6529 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x006C6532);  // 006C652D call 0x00464380
    c.ecx = c.eax;  // 006C6532 mov ecx, eax
    CallAt(c, 0x004612F0, 0x006C6539);  // 006C6534 call 0x004612F0
    c.esi = c.eax;  // 006C6539 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006C653F jnbe 0x006C654C
        Push(c, 0x5u);  // 006C6541 push 0x05
        Push(c, 0x2u);  // 006C6543 push 0x02
        c.ecx = c.esi;  // 006C6545 mov ecx, esi
        CallAt(c, 0x0045D480, 0x006C654C);  // 006C6547 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 006C654C mov eax, [esi]
    c.ecx = R32(0x8CABB0u);  // 006C654E mov ecx, [0x008CABB0]
    c.eax = c.eax + 0x4u;  // 006C6554 add eax, 0x04
    W32(c.eax, c.ecx);  // 006C6557 mov [eax], ecx
    c.ecx = R32(0x921F94u);  // 006C6559 mov ecx, [0x00921F94]
    c.edx = c.esp + 0x14u;  // 006C655F lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C6563 push edx
    c.eax = c.esp + 0x10u;  // 006C6564 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006C6568 push eax
    c.ecx = c.ecx + 0x744u;  // 006C6569 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 006C656F mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 006C6573 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x006C657C);  // 006C6577 call 0x00464380
    c.ecx = c.eax;  // 006C657C mov ecx, eax
    CallAt(c, 0x004612F0, 0x006C6583);  // 006C657E call 0x004612F0
    c.esi = c.eax;  // 006C6583 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 006C6589 jnbe 0x006C6596
        Push(c, 0x6u);  // 006C658B push 0x06
        Push(c, 0x3u);  // 006C658D push 0x03
        c.ecx = c.esi;  // 006C658F mov ecx, esi
        CallAt(c, 0x0045D480, 0x006C6596);  // 006C6591 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 006C6596 mov eax, [esi]
    c.ecx = R32(0x8CAC04u);  // 006C6598 mov ecx, [0x008CAC04]
    c.eax = c.eax + 0x8u;  // 006C659E add eax, 0x08
    W32(c.eax, c.ecx);  // 006C65A1 mov [eax], ecx
    c.ecx = R32(0x921F94u);  // 006C65A3 mov ecx, [0x00921F94]
    c.edx = c.esp + 0x14u;  // 006C65A9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C65AD push edx
    c.eax = c.esp + 0x10u;  // 006C65AE lea eax, [esp+0x10]
    Push(c, c.eax);  // 006C65B2 push eax
    c.ecx = c.ecx + 0x744u;  // 006C65B3 add ecx, 0x744
    W32(c.esp + 0x1Cu, 0xD5CDD358u);  // 006C65B9 mov dword ptr [esp+0x1C], 0xD5CDD358
    W32(c.esp + 0x14u, c.edi);  // 006C65C1 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x006C65CA);  // 006C65C5 call 0x00464380
    c.ecx = c.eax;  // 006C65CA mov ecx, eax
    CallAt(c, 0x004612F0, 0x006C65D1);  // 006C65CC call 0x004612F0
    c.esi = c.eax;  // 006C65D1 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006C65D3 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006C65D8 jnbe 0x006C65E5
        Push(c, 0x4u);  // 006C65DA push 0x04
        Push(c, 0x1u);  // 006C65DC push 0x01
        c.ecx = c.esi;  // 006C65DE mov ecx, esi
        CallAt(c, 0x0045D480, 0x006C65E5);  // 006C65E0 call 0x0045D480
    }
    c.ecx = R32(0x8CABF8u);  // 006C65E5 mov ecx, [0x008CABF8]
    c.esi = R32(c.esi);  // 006C65EB mov esi, [esi]
    W32(c.esi, c.ecx);  // 006C65ED mov [esi], ecx
    c.ecx = R32(0x921F94u);  // 006C65EF mov ecx, [0x00921F94]
    c.edx = c.esp + 0x14u;  // 006C65F5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C65F9 push edx
    c.eax = c.esp + 0x10u;  // 006C65FA lea eax, [esp+0x10]
    c.ebx = 0xFC1193Cu;  // 006C65FE mov ebx, 0xFC1193C
    Push(c, c.eax);  // 006C6603 push eax
    c.ecx = c.ecx + 0x744u;  // 006C6604 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 006C660A mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 006C660E mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x006C6617);  // 006C6612 call 0x00464380
    c.ecx = c.eax;  // 006C6617 mov ecx, eax
    CallAt(c, 0x004612F0, 0x006C661E);  // 006C6619 call 0x004612F0
    c.esi = c.eax;  // 006C661E mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006C6620 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006C6625 jnbe 0x006C6632
        Push(c, 0x4u);  // 006C6627 push 0x04
        Push(c, 0x1u);  // 006C6629 push 0x01
        c.ecx = c.esi;  // 006C662B mov ecx, esi
        CallAt(c, 0x0045D480, 0x006C6632);  // 006C662D call 0x0045D480
    }
    c.ecx = R32(0x8CABECu);  // 006C6632 mov ecx, [0x008CABEC]
    c.esi = R32(c.esi);  // 006C6638 mov esi, [esi]
    W32(c.esi, c.ecx);  // 006C663A mov [esi], ecx
    c.ecx = R32(0x921F94u);  // 006C663C mov ecx, [0x00921F94]
    c.edx = c.esp + 0x14u;  // 006C6642 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C6646 push edx
    c.eax = c.esp + 0x10u;  // 006C6647 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006C664B push eax
    c.ecx = c.ecx + 0x744u;  // 006C664C add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 006C6652 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 006C6656 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x006C665F);  // 006C665A call 0x00464380
    c.ecx = c.eax;  // 006C665F mov ecx, eax
    CallAt(c, 0x004612F0, 0x006C6666);  // 006C6661 call 0x004612F0
    c.esi = c.eax;  // 006C6666 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006C666C jnbe 0x006C6679
        Push(c, 0x5u);  // 006C666E push 0x05
        Push(c, 0x2u);  // 006C6670 push 0x02
        c.ecx = c.esi;  // 006C6672 mov ecx, esi
        CallAt(c, 0x0045D480, 0x006C6679);  // 006C6674 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 006C6679 mov eax, [esi]
    c.ecx = R32(0x8CABBCu);  // 006C667B mov ecx, [0x008CABBC]
    c.eax = c.eax + 0x4u;  // 006C6681 add eax, 0x04
    W32(c.eax, c.ecx);  // 006C6684 mov [eax], ecx
    c.ecx = R32(0x921F94u);  // 006C6686 mov ecx, [0x00921F94]
    c.edx = c.esp + 0x14u;  // 006C668C lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C6690 push edx
    c.eax = c.esp + 0x10u;  // 006C6691 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006C6695 push eax
    c.ecx = c.ecx + 0x744u;  // 006C6696 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 006C669C mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 006C66A0 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x006C66A9);  // 006C66A4 call 0x00464380
    c.ecx = c.eax;  // 006C66A9 mov ecx, eax
    CallAt(c, 0x004612F0, 0x006C66B0);  // 006C66AB call 0x004612F0
    c.esi = c.eax;  // 006C66B0 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 006C66B6 jnbe 0x006C66C3
        Push(c, 0x6u);  // 006C66B8 push 0x06
        Push(c, 0x3u);  // 006C66BA push 0x03
        c.ecx = c.esi;  // 006C66BC mov ecx, esi
        CallAt(c, 0x0045D480, 0x006C66C3);  // 006C66BE call 0x0045D480
    }
    c.eax = R32(c.esi);  // 006C66C3 mov eax, [esi]
    c.ecx = R32(0x8CABC8u);  // 006C66C5 mov ecx, [0x008CABC8]
    c.eax = c.eax + 0x8u;  // 006C66CB add eax, 0x08
    W32(c.eax, c.ecx);  // 006C66CE mov [eax], ecx
    c.ecx = R32(0x921F94u);  // 006C66D0 mov ecx, [0x00921F94]
    c.edx = c.esp + 0x14u;  // 006C66D6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C66DA push edx
    c.eax = c.esp + 0x10u;  // 006C66DB lea eax, [esp+0x10]
    Push(c, c.eax);  // 006C66DF push eax
    c.ecx = c.ecx + 0x744u;  // 006C66E0 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 006C66E6 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 006C66EA mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x006C66F3);  // 006C66EE call 0x00464380
    c.ecx = c.eax;  // 006C66F3 mov ecx, eax
    CallAt(c, 0x004612F0, 0x006C66FA);  // 006C66F5 call 0x004612F0
    c.esi = c.eax;  // 006C66FA mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 006C6700 jnbe 0x006C670D
        Push(c, 0x7u);  // 006C6702 push 0x07
        Push(c, 0x4u);  // 006C6704 push 0x04
        c.ecx = c.esi;  // 006C6706 mov ecx, esi
        CallAt(c, 0x0045D480, 0x006C670D);  // 006C6708 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 006C670D mov eax, [esi]
    c.ecx = R32(0x8CABD4u);  // 006C670F mov ecx, [0x008CABD4]
    c.eax = c.eax + 0xCu;  // 006C6715 add eax, 0x0C
    W32(c.eax, c.ecx);  // 006C6718 mov [eax], ecx
    c.ecx = R32(0x921F94u);  // 006C671A mov ecx, [0x00921F94]
    c.edx = c.esp + 0x14u;  // 006C6720 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C6724 push edx
    c.eax = c.esp + 0x10u;  // 006C6725 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006C6729 push eax
    c.ecx = c.ecx + 0x744u;  // 006C672A add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 006C6730 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 006C6734 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x006C673D);  // 006C6738 call 0x00464380
    c.ecx = c.eax;  // 006C673D mov ecx, eax
    CallAt(c, 0x004612F0, 0x006C6744);  // 006C673F call 0x004612F0
    c.esi = c.eax;  // 006C6744 mov esi, eax
    ua = R32(c.esi + 0x8u); ub = 0x4u;
    c.ebx = Pop(c);  // 006C674A pop ebx
    if (ua > ub) {  // 006C674B jbe 0x006C6760
        c.esi = R32(c.esi);  // 006C674D mov esi, [esi]
        c.ecx = R32(0x8CABE0u);  // 006C674F mov ecx, [0x008CABE0]
        c.esi = c.esi + 0x10u;  // 006C6755 add esi, 0x10
        c.edi = Pop(c);  // 006C6758 pop edi
        W32(c.esi, c.ecx);  // 006C6759 mov [esi], ecx
        c.esi = Pop(c);  // 006C675B pop esi
        c.esp = c.esp + 0x10u;  // 006C675C add esp, 0x10
        return Ret(c);  // 006C675F ret
    }
    Push(c, 0x8u);  // 006C6760 push 0x08
    Push(c, 0x5u);  // 006C6762 push 0x05
    c.ecx = c.esi;  // 006C6764 mov ecx, esi
    CallAt(c, 0x0045D480, 0x006C676B);  // 006C6766 call 0x0045D480
    c.esi = R32(c.esi);  // 006C676B mov esi, [esi]
    c.edx = R32(0x8CABE0u);  // 006C676D mov edx, [0x008CABE0]
    c.esi = c.esi + 0x10u;  // 006C6773 add esi, 0x10
    c.edi = Pop(c);  // 006C6776 pop edi
    W32(c.esi, c.edx);  // 006C6777 mov [esi], edx
    c.esi = Pop(c);  // 006C6779 pop esi
    c.esp = c.esp + 0x10u;  // 006C677A add esp, 0x10
    return Ret(c);  // 006C677D ret
}

// BroLvl_omaheach_RegisterAnimSet (006C8B50): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_omaheach_RegisterAnimSet(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 006C8B50 sub esp, 0x10
    c.ecx = R32(0x921F94u);  // 006C8B53 mov ecx, [0x00921F94]
    Push(c, c.ebx);  // 006C8B59 push ebx
    Push(c, c.esi);  // 006C8B5A push esi
    Push(c, c.edi);  // 006C8B5B push edi
    c.eax = c.esp + 0xCu;  // 006C8B5C lea eax, [esp+0x0C]
    c.ebx = 0x351DE5u;  // 006C8B60 mov ebx, 0x351DE5
    Push(c, c.eax);  // 006C8B65 push eax
    c.ecx = c.ecx + 0x19Cu;  // 006C8B66 add ecx, 0x19C
    W32(c.esp + 0x18u, c.ebx);  // 006C8B6C mov [esp+0x18], ebx
    W32(c.esp + 0x10u, 0x26CBDCCEu);  // 006C8B70 mov dword ptr [esp+0x10], 0x26CBDCCE
    CallAt(c, 0x004641E0, 0x006C8B7D);  // 006C8B78 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 006C8B7D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006C8B81 push ecx
    c.esi = c.eax;  // 006C8B82 mov esi, eax
    c.edx = c.esp + 0x10u;  // 006C8B84 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006C8B88 push edx
    c.ecx = c.esi;  // 006C8B89 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C8B90);  // 006C8B8B call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 006C8B90 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C8B97 jnz 0x006C8BB8
        c.eax = c.esp + 0x14u;  // 006C8B99 lea eax, [esp+0x14]
        Push(c, c.eax);  // 006C8B9D push eax
        c.ecx = c.esp + 0x10u;  // 006C8B9E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006C8BA2 push ecx
        c.ecx = c.esi;  // 006C8BA3 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 006C8BA5 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 006C8BA9 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x006C8BB6);  // 006C8BB1 call 0x004608A0
        c.eax = R32(c.eax);  // 006C8BB6 mov eax, [eax]
    }
    c.edx = R32(0x8CAB98u);  // 006C8BB8 mov edx, [0x008CAB98]
    W32(c.eax + 0xCu, c.edx);  // 006C8BBE mov [eax+0x0C], edx
    c.ecx = R32(0x921F94u);  // 006C8BC1 mov ecx, [0x00921F94]
    c.eax = c.esp + 0x14u;  // 006C8BC7 lea eax, [esp+0x14]
    c.edi = 0x32AA25u;  // 006C8BCB mov edi, 0x32AA25
    Push(c, c.eax);  // 006C8BD0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 006C8BD1 add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 006C8BD7 mov [esp+0x10], edi
    W32(c.esp + 0x18u, 0x26CBDCCEu);  // 006C8BDB mov dword ptr [esp+0x18], 0x26CBDCCE
    CallAt(c, 0x004641E0, 0x006C8BE8);  // 006C8BE3 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 006C8BE8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C8BEC push ecx
    c.esi = c.eax;  // 006C8BED mov esi, eax
    c.edx = c.esp + 0x18u;  // 006C8BEF lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C8BF3 push edx
    c.ecx = c.esi;  // 006C8BF4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C8BFB);  // 006C8BF6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 006C8BFB mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C8C02 jnz 0x006C8C23
        c.eax = c.esp + 0x14u;  // 006C8C04 lea eax, [esp+0x14]
        Push(c, c.eax);  // 006C8C08 push eax
        c.ecx = c.esp + 0x10u;  // 006C8C09 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006C8C0D push ecx
        c.ecx = c.esi;  // 006C8C0E mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 006C8C10 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, 0x0u);  // 006C8C14 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x006C8C21);  // 006C8C1C call 0x004608A0
        c.eax = R32(c.eax);  // 006C8C21 mov eax, [eax]
    }
    c.edx = R32(0x8CAB8Cu);  // 006C8C23 mov edx, [0x008CAB8C]
    W32(c.eax + 0xCu, c.edx);  // 006C8C29 mov [eax+0x0C], edx
    c.ecx = R32(0x921F94u);  // 006C8C2C mov ecx, [0x00921F94]
    c.eax = c.esp + 0x14u;  // 006C8C32 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C8C36 push eax
    c.ecx = c.ecx + 0x19Cu;  // 006C8C37 add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebx);  // 006C8C3D mov [esp+0x10], ebx
    W32(c.esp + 0x18u, 0xDEC11CD2u);  // 006C8C41 mov dword ptr [esp+0x18], 0xDEC11CD2
    CallAt(c, 0x004641E0, 0x006C8C4E);  // 006C8C49 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 006C8C4E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C8C52 push ecx
    c.esi = c.eax;  // 006C8C53 mov esi, eax
    c.edx = c.esp + 0x18u;  // 006C8C55 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C8C59 push edx
    c.ecx = c.esi;  // 006C8C5A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C8C61);  // 006C8C5C call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 006C8C61 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C8C68 jnz 0x006C8C89
        c.eax = c.esp + 0x14u;  // 006C8C6A lea eax, [esp+0x14]
        Push(c, c.eax);  // 006C8C6E push eax
        c.ecx = c.esp + 0x10u;  // 006C8C6F lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006C8C73 push ecx
        c.ecx = c.esi;  // 006C8C74 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 006C8C76 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 006C8C7A mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x006C8C87);  // 006C8C82 call 0x004608A0
        c.eax = R32(c.eax);  // 006C8C87 mov eax, [eax]
    }
    c.edx = R32(0x8CAB68u);  // 006C8C89 mov edx, [0x008CAB68]
    W32(c.eax + 0xCu, c.edx);  // 006C8C8F mov [eax+0x0C], edx
    c.ecx = R32(0x921F94u);  // 006C8C92 mov ecx, [0x00921F94]
    c.eax = c.esp + 0x14u;  // 006C8C98 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C8C9C push eax
    c.ecx = c.ecx + 0x19Cu;  // 006C8C9D add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 006C8CA3 mov [esp+0x10], edi
    W32(c.esp + 0x18u, 0xDEC11CD2u);  // 006C8CA7 mov dword ptr [esp+0x18], 0xDEC11CD2
    CallAt(c, 0x004641E0, 0x006C8CB4);  // 006C8CAF call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 006C8CB4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C8CB8 push ecx
    c.esi = c.eax;  // 006C8CB9 mov esi, eax
    c.edx = c.esp + 0x18u;  // 006C8CBB lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C8CBF push edx
    c.ecx = c.esi;  // 006C8CC0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C8CC7);  // 006C8CC2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 006C8CC7 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C8CCE jnz 0x006C8CFF
        c.eax = c.esp + 0x14u;  // 006C8CD0 lea eax, [esp+0x14]
        Push(c, c.eax);  // 006C8CD4 push eax
        c.ecx = c.esp + 0x10u;  // 006C8CD5 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006C8CD9 push ecx
        c.ecx = c.esi;  // 006C8CDA mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 006C8CDC mov [esp+0x1C], edi
        W32(c.esp + 0x20u, 0x0u);  // 006C8CE0 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x006C8CED);  // 006C8CE8 call 0x004608A0
        c.eax = R32(c.eax);  // 006C8CED mov eax, [eax]
        c.edx = R32(0x8CAB5Cu);  // 006C8CEF mov edx, [0x008CAB5C]
        c.edi = Pop(c);  // 006C8CF5 pop edi
        c.esi = Pop(c);  // 006C8CF6 pop esi
        W32(c.eax + 0xCu, c.edx);  // 006C8CF7 mov [eax+0x0C], edx
        c.ebx = Pop(c);  // 006C8CFA pop ebx
        c.esp = c.esp + 0x10u;  // 006C8CFB add esp, 0x10
        return Ret(c);  // 006C8CFE ret
    }
    c.ecx = R32(0x8CAB5Cu);  // 006C8CFF mov ecx, [0x008CAB5C]
    c.edi = Pop(c);  // 006C8D05 pop edi
    c.esi = Pop(c);  // 006C8D06 pop esi
    W32(c.eax + 0xCu, c.ecx);  // 006C8D07 mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 006C8D0A pop ebx
    c.esp = c.esp + 0x10u;  // 006C8D0B add esp, 0x10
    return Ret(c);  // 006C8D0E ret
}

// BroLvl_omaha_beach_InitDialogueEvent1 (006CA110): calls HashMap_Index_PROLOGUE_464110 ("OMA_E01L01Z_HAW_StayputCor"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E01L16_HAW_Theairassa"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E01L10_HAW_WeGottaPro"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E01L14_HAW_Those88sAr"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E01L18_HAW_Givemethec"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E01L19_HAW_Targetacqu"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E01L28_HAW_Directhit"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E01L22_HAW_DontstopGi"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("OMA_E01L29_HAW_Therewego"), StringMap_Index_PROLOGUE_461120
void BroLvl_omaha_beach_InitDialogueEvent1(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 006CA110 sub esp, 0x08
    Push(c, c.esi);  // 006CA113 push esi
    Push(c, 0x81943Cu);  // 006CA114 push 0x81943C
    c.eax = c.esp + 0x8u;  // 006CA119 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006CA11D push eax
    c.ecx = c.esp + 0x10u;  // 006CA11E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006CA122 push ecx
    c.ecx = R32(0x921F94u);  // 006CA123 mov ecx, [0x00921F94]
    c.esi = 0xC54429A9u;  // 006CA129 mov esi, 0xC54429A9
    c.ecx = c.ecx + 0x124u;  // 006CA12E add ecx, 0x124
    W32(c.esp + 0x10u, 0x8D999652u);  // 006CA134 mov dword ptr [esp+0x10], 0x8D999652
    W32(c.esp + 0x14u, c.esi);  // 006CA13C mov [esp+0x14], esi
    CallAt(c, 0x00464110, 0x006CA145);  // 006CA140 call 0x00464110
    c.ecx = c.eax;  // 006CA145 mov ecx, eax
    CallAt(c, 0x00461120, 0x006CA14C);  // 006CA147 call 0x00461120
    c.ecx = c.eax;  // 006CA14C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006CA153);  // 006CA14E call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006CA153 mov ecx, [0x00921F94]
    Push(c, 0x819420u);  // 006CA159 push 0x819420
    c.edx = c.esp + 0xCu;  // 006CA15E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006CA162 push edx
    c.eax = c.esp + 0xCu;  // 006CA163 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006CA167 push eax
    c.ecx = c.ecx + 0x124u;  // 006CA168 add ecx, 0x124
    W32(c.esp + 0x14u, 0xBFE3A9E7u);  // 006CA16E mov dword ptr [esp+0x14], 0xBFE3A9E7
    W32(c.esp + 0x10u, c.esi);  // 006CA176 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006CA17F);  // 006CA17A call 0x00464110
    c.ecx = c.eax;  // 006CA17F mov ecx, eax
    CallAt(c, 0x00461120, 0x006CA186);  // 006CA181 call 0x00461120
    c.ecx = c.eax;  // 006CA186 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006CA18D);  // 006CA188 call 0x0011DD20
    Push(c, 0x819404u);  // 006CA18D push 0x819404
    c.ecx = c.esp + 0xCu;  // 006CA192 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006CA196 push ecx
    c.ecx = R32(0x921F94u);  // 006CA197 mov ecx, [0x00921F94]
    c.edx = c.esp + 0xCu;  // 006CA19D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006CA1A1 push edx
    c.ecx = c.ecx + 0x124u;  // 006CA1A2 add ecx, 0x124
    W32(c.esp + 0x14u, 0x8441A25Fu);  // 006CA1A8 mov dword ptr [esp+0x14], 0x8441A25F
    W32(c.esp + 0x10u, c.esi);  // 006CA1B0 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006CA1B9);  // 006CA1B4 call 0x00464110
    c.ecx = c.eax;  // 006CA1B9 mov ecx, eax
    CallAt(c, 0x00461120, 0x006CA1C0);  // 006CA1BB call 0x00461120
    c.ecx = c.eax;  // 006CA1C0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006CA1C7);  // 006CA1C2 call 0x0011DD20
    Push(c, 0x817DB4u);  // 006CA1C7 push 0x817DB4
    c.eax = c.esp + 0xCu;  // 006CA1CC lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006CA1D0 push eax
    c.ecx = c.esp + 0xCu;  // 006CA1D1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006CA1D5 push ecx
    c.ecx = R32(0x921F94u);  // 006CA1D6 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x124u;  // 006CA1DC add ecx, 0x124
    W32(c.esp + 0x14u, 0x236F2BE0u);  // 006CA1E2 mov dword ptr [esp+0x14], 0x236F2BE0
    W32(c.esp + 0x10u, c.esi);  // 006CA1EA mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006CA1F3);  // 006CA1EE call 0x00464110
    c.ecx = c.eax;  // 006CA1F3 mov ecx, eax
    CallAt(c, 0x00461120, 0x006CA1FA);  // 006CA1F5 call 0x00461120
    c.ecx = c.eax;  // 006CA1FA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006CA201);  // 006CA1FC call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006CA201 mov ecx, [0x00921F94]
    Push(c, 0x8193E8u);  // 006CA207 push 0x8193E8
    c.edx = c.esp + 0xCu;  // 006CA20C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006CA210 push edx
    c.eax = c.esp + 0xCu;  // 006CA211 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006CA215 push eax
    c.ecx = c.ecx + 0x124u;  // 006CA216 add ecx, 0x124
    W32(c.esp + 0x14u, 0xB69B26BCu);  // 006CA21C mov dword ptr [esp+0x14], 0xB69B26BC
    W32(c.esp + 0x10u, c.esi);  // 006CA224 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006CA22D);  // 006CA228 call 0x00464110
    c.ecx = c.eax;  // 006CA22D mov ecx, eax
    CallAt(c, 0x00461120, 0x006CA234);  // 006CA22F call 0x00461120
    c.ecx = c.eax;  // 006CA234 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006CA23B);  // 006CA236 call 0x0011DD20
    Push(c, 0x8193CCu);  // 006CA23B push 0x8193CC
    c.ecx = c.esp + 0xCu;  // 006CA240 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006CA244 push ecx
    c.ecx = R32(0x921F94u);  // 006CA245 mov ecx, [0x00921F94]
    c.edx = c.esp + 0xCu;  // 006CA24B lea edx, [esp+0x0C]
    W32(c.esp + 0x10u, 0x2783E00Au);  // 006CA24F mov dword ptr [esp+0x10], 0x2783E00A
    W32(c.esp + 0xCu, c.esi);  // 006CA257 mov [esp+0x0C], esi
    Push(c, c.edx);  // 006CA25B push edx
    c.ecx = c.ecx + 0x124u;  // 006CA25C add ecx, 0x124
    CallAt(c, 0x00464110, 0x006CA267);  // 006CA262 call 0x00464110
    c.ecx = c.eax;  // 006CA267 mov ecx, eax
    CallAt(c, 0x00461120, 0x006CA26E);  // 006CA269 call 0x00461120
    c.ecx = c.eax;  // 006CA26E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006CA275);  // 006CA270 call 0x0011DD20
    Push(c, 0x8193B0u);  // 006CA275 push 0x8193B0
    c.eax = c.esp + 0xCu;  // 006CA27A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006CA27E push eax
    c.ecx = c.esp + 0xCu;  // 006CA27F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006CA283 push ecx
    c.ecx = R32(0x921F94u);  // 006CA284 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x124u;  // 006CA28A add ecx, 0x124
    W32(c.esp + 0x14u, 0xFD5C2A06u);  // 006CA290 mov dword ptr [esp+0x14], 0xFD5C2A06
    W32(c.esp + 0x10u, c.esi);  // 006CA298 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006CA2A1);  // 006CA29C call 0x00464110
    c.ecx = c.eax;  // 006CA2A1 mov ecx, eax
    CallAt(c, 0x00461120, 0x006CA2A8);  // 006CA2A3 call 0x00461120
    c.ecx = c.eax;  // 006CA2A8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006CA2AF);  // 006CA2AA call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006CA2AF mov ecx, [0x00921F94]
    Push(c, 0x819394u);  // 006CA2B5 push 0x819394
    c.edx = c.esp + 0xCu;  // 006CA2BA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006CA2BE push edx
    c.eax = c.esp + 0xCu;  // 006CA2BF lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006CA2C3 push eax
    c.ecx = c.ecx + 0x124u;  // 006CA2C4 add ecx, 0x124
    W32(c.esp + 0x14u, 0xCB86A032u);  // 006CA2CA mov dword ptr [esp+0x14], 0xCB86A032
    W32(c.esp + 0x10u, c.esi);  // 006CA2D2 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006CA2DB);  // 006CA2D6 call 0x00464110
    c.ecx = c.eax;  // 006CA2DB mov ecx, eax
    CallAt(c, 0x00461120, 0x006CA2E2);  // 006CA2DD call 0x00461120
    c.ecx = c.eax;  // 006CA2E2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006CA2E9);  // 006CA2E4 call 0x0011DD20
    Push(c, 0x819378u);  // 006CA2E9 push 0x819378
    c.ecx = c.esp + 0xCu;  // 006CA2EE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006CA2F2 push ecx
    c.ecx = R32(0x921F94u);  // 006CA2F3 mov ecx, [0x00921F94]
    c.edx = c.esp + 0xCu;  // 006CA2F9 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006CA2FD push edx
    c.ecx = c.ecx + 0x124u;  // 006CA2FE add ecx, 0x124
    W32(c.esp + 0x14u, 0x133D8FD0u);  // 006CA304 mov dword ptr [esp+0x14], 0x133D8FD0
    W32(c.esp + 0x10u, c.esi);  // 006CA30C mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x006CA315);  // 006CA310 call 0x00464110
    c.ecx = c.eax;  // 006CA315 mov ecx, eax
    CallAt(c, 0x00461120, 0x006CA31C);  // 006CA317 call 0x00461120
    c.ecx = c.eax;  // 006CA31C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006CA323);  // 006CA31E call 0x0011DD20
    c.esi = Pop(c);  // 006CA323 pop esi
    c.esp = c.esp + 0x8u;  // 006CA324 add esp, 0x08
    return Ret(c);  // 006CA327 ret
}

// BroLvl_omaheach_SetLevelTexts (006CA330): calls BroLvl_omaheach_SetLevelTexts, BroLvl_omaha_beach_InitDialogueHawkins, BroLvl_omaha_beach_InitDialogueBloomfield, a tail jump to BroLvl_omaha_beach_SetupDrones
void BroLvl_omaheach_SetLevelTexts(X86Context& c) {
    CallAt(c, 0x006C5E10, 0x006CA335);  // 006CA330 call 0x006C5E10
    CallAt(c, 0x006C5EE0, 0x006CA33A);  // 006CA335 call 0x006C5EE0
    CallAt(c, 0x006C6260, 0x006CA33F);  // 006CA33A call 0x006C6260
    return Jump(c, 0x006C6390);  // 006CA33F jmp 0x006C6390
}

// BroLvl_omaheach_MortarPitHints (006CC3E0): calls ScrCall_SendGameMessageBoldCStr_KASSPASS, the script interface's GScr_GetEntArray ("mortar_pit"), DynArray_Resize4_PROLOGUE, ScrField_hce29c482, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_omaha_beach_MortarPits, BroLvl_omaha_beach_BunkerMortarSpotter; in an SEH frame, its script strings released
void BroLvl_omaheach_MortarPitHints(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006CC3E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006CC3E6 push 0xFFFFFFFF
    Push(c, 0x35F01Cu);  // 006CC3E8 push 0x35F01C
    Push(c, c.eax);  // 006CC3ED push eax
    W32(c.fs_base, c.esp);  // 006CC3EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006CC3F5 sub esp, 0x08
    Push(c, c.ebx);  // 006CC3F8 push ebx
    Push(c, c.esi);  // 006CC3F9 push esi
    Push(c, c.edi);  // 006CC3FA push edi
    Push(c, 0x819660u);  // 006CC3FB push 0x819660
    CallAt(c, 0x0052CD50, 0x006CC405);  // 006CC400 call 0x0052CD50
    c.eax = R32(0x921F94u);  // 006CC405 mov eax, [0x00921F94]
    W32(c.eax + 0x9F4u, 0x3u);  // 006CC40A mov dword ptr [eax+0x9F4], 0x03
    c.eax = R32(0x921F94u);  // 006CC414 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9F4u);  // 006CC419 mov ecx, [eax+0x9F4]
    c.esp = c.esp + 0x4u;  // 006CC41F add esp, 0x04
    c.ecx = c.ecx + 1u;  // 006CC422 inc ecx
    c.edx = 0u;  // 006CC423 xor edx, edx
    c.esi = 0x1u;  // 006CC425 mov esi, 0x01
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 006CC42C setnle dl
    c.ecx = c.edx;  // 006CC42F mov ecx, edx
    if (c.ecx == 0) goto loc_006CC50B;  // 006CC433 jz 0x006CC50B
    c.esp = c.esp;  // 006CC439 lea esp, [esp]
loc_006CC440:
    Push(c, c.esi);  // 006CC440 push esi
    c.eax = c.esp + 0x10u;  // 006CC441 lea eax, [esp+0x10]
    Push(c, 0x816FC0u);  // 006CC445 push 0x816FC0
    Push(c, c.eax);  // 006CC44A push eax
    CallAt(c, 0x0011A7D0, 0x006CC450);  // 006CC44B call 0x0011A7D0
    Push(c, 0x0u);  // 006CC450 push 0x00
    Push(c, 0x0u);  // 006CC452 push 0x00
    Push(c, 0x0u);  // 006CC454 push 0x00
    Push(c, 0xD786B4Cu);  // 006CC456 push 0xD786B4C
    Push(c, c.eax);  // 006CC45B push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 006CC45C mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006CC46A);  // 006CC464 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 006CC46A add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 006CC46D lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 006CC471 mov ebx, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006CC473 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CC480);  // 006CC47B call 0x0011D640
    c.edi = R32(0x921F94u);  // 006CC480 mov edi, [0x00921F94]
    c.eax = R32(c.edi + 0x8D8u);  // 006CC486 mov eax, [edi+0x8D8]
    c.edi = c.edi + 0x8D0u;  // 006CC48C add edi, 0x8D0
    if (c.esi >= c.eax) {  // 006CC494 jb 0x006CC4A5
        c.edx = c.esi + 0x4u;  // 006CC496 lea edx, [esi+0x04]
        Push(c, c.edx);  // 006CC499 push edx
        c.eax = c.esi + 0x1u;  // 006CC49A lea eax, [esi+0x01]
        Push(c, c.eax);  // 006CC49D push eax
        c.ecx = c.edi;  // 006CC49E mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x006CC4A5);  // 006CC4A0 call 0x0045CAD0
    }
    c.ecx = R32(c.edi);  // 006CC4A5 mov ecx, [edi]
    c.eax = c.ecx + c.esi * 4;  // 006CC4A7 lea eax, [ecx+esi*4]
    Push(c, c.ecx);  // 006CC4AA push ecx
    W32(c.eax, 0x0u);  // 006CC4AB mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006CC4B1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006CC4B3 mov [esp+0x14], esp
    W32(c.eax, c.ebx);  // 006CC4B7 mov [eax], ebx
    CallAt(c, 0x0018F890, 0x006CC4BE);  // 006CC4B9 call 0x0018F890
    Push(c, 0xCu);  // 006CC4BE push 0x0C
    W32(c.eax, c.esi);  // 006CC4C0 mov [eax], esi
    CallAt(c, R32(0x922928u), 0x006CC4C8);  // 006CC4C2 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 006CC4C8 add esp, 0x08
    if (c.eax != 0) {  // 006CC4CD jz 0x006CC4E1
        W32(c.eax, 0x7F5BA0u);  // 006CC4CF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B2020u);  // 006CC4D5 mov dword ptr [eax+0x04], 0x6B2020
        W32(c.eax + 0x8u, c.ebx);  // 006CC4DC mov [eax+0x08], ebx
        goto loc_006CC4E3;  // 006CC4DF jmp 0x006CC4E3
    }
    c.eax = 0u;  // 006CC4E1 xor eax, eax
loc_006CC4E3:
    Push(c, 0x0u);  // 006CC4E3 push 0x00
    Push(c, c.eax);  // 006CC4E5 push eax
    Push(c, c.ebx);  // 006CC4E6 push ebx
    Push(c, 0x0u);  // 006CC4E7 push 0x00
    Push(c, 0x0u);  // 006CC4E9 push 0x00
    Push(c, 0x0u);  // 006CC4EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC4F3);  // 006CC4ED call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC4F3 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9F4u);  // 006CC4F8 mov ecx, [eax+0x9F4]
    c.esp = c.esp + 0x18u;  // 006CC4FE add esp, 0x18
    c.esi = c.esi + 1u;  // 006CC501 inc esi
    c.ecx = c.ecx + 1u;  // 006CC502 inc ecx
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_006CC440;  // 006CC505 jl 0x006CC440
loc_006CC50B:
    c.esi = R32(c.eax + 0x4u);  // 006CC50B mov esi, [eax+0x04]
    Push(c, 0xCu);  // 006CC50E push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC516);  // 006CC510 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC516 add esp, 0x04
    if (c.eax != 0) {  // 006CC51B jz 0x006CC52F
        W32(c.eax, 0x7F5BA0u);  // 006CC51D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CAB10u);  // 006CC523 mov dword ptr [eax+0x04], 0x6CAB10
        W32(c.eax + 0x8u, c.esi);  // 006CC52A mov [eax+0x08], esi
        goto loc_006CC531;  // 006CC52D jmp 0x006CC531
    }
    c.eax = 0u;  // 006CC52F xor eax, eax
loc_006CC531:
    Push(c, 0x0u);  // 006CC531 push 0x00
    Push(c, c.eax);  // 006CC533 push eax
    Push(c, c.esi);  // 006CC534 push esi
    Push(c, 0x0u);  // 006CC535 push 0x00
    Push(c, 0x0u);  // 006CC537 push 0x00
    Push(c, 0x0u);  // 006CC539 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC541);  // 006CC53B call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC541 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC546 add esp, 0x18
    if (c.eax != 0) {  // 006CC54B jz 0x006CC552
        c.eax = c.eax + 0x4u;  // 006CC54D add eax, 0x04
        goto loc_006CC554;  // 006CC550 jmp 0x006CC554
    }
    c.eax = 0u;  // 006CC552 xor eax, eax
loc_006CC554:
    c.esi = R32(c.eax);  // 006CC554 mov esi, [eax]
    Push(c, 0xCu);  // 006CC556 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC55E);  // 006CC558 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC55E add esp, 0x04
    if (c.eax != 0) {  // 006CC563 jz 0x006CC577
        W32(c.eax, 0x7F5BA0u);  // 006CC565 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A1A50u);  // 006CC56B mov dword ptr [eax+0x04], 0x6A1A50
        W32(c.eax + 0x8u, c.esi);  // 006CC572 mov [eax+0x08], esi
        goto loc_006CC579;  // 006CC575 jmp 0x006CC579
    }
    c.eax = 0u;  // 006CC577 xor eax, eax
loc_006CC579:
    Push(c, 0x0u);  // 006CC579 push 0x00
    Push(c, c.eax);  // 006CC57B push eax
    Push(c, c.esi);  // 006CC57C push esi
    Push(c, 0x0u);  // 006CC57D push 0x00
    Push(c, 0x0u);  // 006CC57F push 0x00
    Push(c, 0x0u);  // 006CC581 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC589);  // 006CC583 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 006CC589 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 006CC58D add esp, 0x18
    c.edi = Pop(c);  // 006CC590 pop edi
    c.esi = Pop(c);  // 006CC591 pop esi
    W32(c.fs_base, c.ecx);  // 006CC592 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CC599 pop ebx
    c.esp = c.esp + 0x14u;  // 006CC59A add esp, 0x14
    return Ret(c);  // 006CC59D ret
}

// BroLvl_omaheach_Event1Threads (006CF950): calls Scr_StartThread_ent_str_PROLOGUE ("Event1::", "Started"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("intro_binoc_trigger"), Scr_StartThread_ent_ptrvec_ORAN, Scr_StartThread_ent_arrent_str_arr_i_OMAHEACH, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrSentient_SetInt_30, Scr_Free; sets the level object's bytes +0x30, +0x30; threads of BroLvl_omaha_beach_PlayerBoatIntro, BroLvl_omaha_beach_SkipToHigginsFloaters, BroLvl_omaha_beach_BeachMortars, BroLvl_omaha_beach_FinalObjectiveCounter; in an SEH frame, its script strings released
void BroLvl_omaheach_Event1Threads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006CF950 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F94u);  // 006CF956 mov ecx, [0x00921F94]
    Push(c, 0xFFFFFFFFu);  // 006CF95C push 0xFFFFFFFF
    Push(c, 0x35F324u);  // 006CF95E push 0x35F324
    Push(c, c.eax);  // 006CF963 push eax
    W32(c.fs_base, c.esp);  // 006CF964 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006CF96B sub esp, 0x20
    Push(c, c.ebx);  // 006CF96E push ebx
    Push(c, c.esi);  // 006CF96F push esi
    Push(c, 0x8199D4u);  // 006CF970 push 0x8199D4
    c.ecx = c.ecx + 0x904u;  // 006CF975 add ecx, 0x904
    CallAt(c, 0x0011DD20, 0x006CF980);  // 006CF97B call 0x0011DD20
    c.eax = R32(0x921F94u);  // 006CF980 mov eax, [0x00921F94]
    c.ebx = 0u;  // 006CF985 xor ebx, ebx
    if (c.eax != c.ebx) {  // 006CF989 jz 0x006CF990
        c.esi = c.eax + 0x4u;  // 006CF98B lea esi, [eax+0x04]
        goto loc_006CF992;  // 006CF98E jmp 0x006CF992
    }
    c.esi = 0u;  // 006CF990 xor esi, esi
loc_006CF992:
    Push(c, 0x8199CCu);  // 006CF992 push 0x8199CC
    c.ecx = c.esp + 0xCu;  // 006CF997 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006CF9A0);  // 006CF99B call 0x0011EB50
    Push(c, c.eax);  // 006CF9A0 push eax
    Push(c, c.ecx);  // 006CF9A1 push ecx
    c.ecx = R32(c.esi);  // 006CF9A2 mov ecx, [esi]
    c.eax = c.esp;  // 006CF9A4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006CF9A6 mov [esp+0x14], esp
    Push(c, 0x692420u);  // 006CF9AA push 0x692420
    Push(c, c.ebx);  // 006CF9AF push ebx
    Push(c, c.ebx);  // 006CF9B0 push ebx
    Push(c, c.ebx);  // 006CF9B1 push ebx
    Push(c, c.ebx);  // 006CF9B2 push ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 006CF9B3 mov [esp+0x4C], ebx
    W32(c.eax, c.ecx);  // 006CF9B7 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006CF9BE);  // 006CF9B9 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006CF9BE add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006CF9C1 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006CF9C5 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CF9D2);  // 006CF9CD call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CF9D2 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006CF9D9 jz 0x006CF9E0
        c.eax = c.eax + 0x4u;  // 006CF9DB add eax, 0x04
        goto loc_006CF9E2;  // 006CF9DE jmp 0x006CF9E2
    }
    c.eax = 0u;  // 006CF9E0 xor eax, eax
loc_006CF9E2:
    c.esi = R32(c.eax);  // 006CF9E2 mov esi, [eax]
    Push(c, 0xCu);  // 006CF9E4 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CF9EC);  // 006CF9E6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CF9EC add esp, 0x04
    if (c.eax != c.ebx) {  // 006CF9F1 jz 0x006CFA05
        W32(c.eax, 0x7F5BA0u);  // 006CF9F3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CF510u);  // 006CF9F9 mov dword ptr [eax+0x04], 0x6CF510
        W32(c.eax + 0x8u, c.esi);  // 006CFA00 mov [eax+0x08], esi
        goto loc_006CFA07;  // 006CFA03 jmp 0x006CFA07
    }
    c.eax = 0u;  // 006CFA05 xor eax, eax
loc_006CFA07:
    Push(c, c.ebx);  // 006CFA07 push ebx
    Push(c, c.eax);  // 006CFA08 push eax
    Push(c, c.esi);  // 006CFA09 push esi
    Push(c, c.ebx);  // 006CFA0A push ebx
    Push(c, c.ebx);  // 006CFA0B push ebx
    Push(c, c.ebx);  // 006CFA0C push ebx
    CallAt(c, R32(0x92216Cu), 0x006CFA13);  // 006CFA0D call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CFA13 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CFA18 add esp, 0x18
    if (c.eax != c.ebx) {  // 006CFA1D jz 0x006CFA24
        c.eax = c.eax + 0x4u;  // 006CFA1F add eax, 0x04
        goto loc_006CFA26;  // 006CFA22 jmp 0x006CFA26
    }
    c.eax = 0u;  // 006CFA24 xor eax, eax
loc_006CFA26:
    c.esi = R32(c.eax);  // 006CFA26 mov esi, [eax]
    Push(c, 0xCu);  // 006CFA28 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CFA30);  // 006CFA2A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CFA30 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CFA35 jz 0x006CFA49
        W32(c.eax, 0x7F5BA0u);  // 006CFA37 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BA9B0u);  // 006CFA3D mov dword ptr [eax+0x04], 0x6BA9B0
        W32(c.eax + 0x8u, c.esi);  // 006CFA44 mov [eax+0x08], esi
        goto loc_006CFA4B;  // 006CFA47 jmp 0x006CFA4B
    }
    c.eax = 0u;  // 006CFA49 xor eax, eax
loc_006CFA4B:
    Push(c, c.ebx);  // 006CFA4B push ebx
    Push(c, c.eax);  // 006CFA4C push eax
    Push(c, c.esi);  // 006CFA4D push esi
    Push(c, c.ebx);  // 006CFA4E push ebx
    Push(c, c.ebx);  // 006CFA4F push ebx
    Push(c, c.ebx);  // 006CFA50 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CFA57);  // 006CFA51 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CFA57 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CFA5C add esp, 0x18
    if (c.eax != c.ebx) {  // 006CFA61 jz 0x006CFA68
        c.eax = c.eax + 0x4u;  // 006CFA63 add eax, 0x04
        goto loc_006CFA6A;  // 006CFA66 jmp 0x006CFA6A
    }
    c.eax = 0u;  // 006CFA68 xor eax, eax
loc_006CFA6A:
    c.esi = R32(c.eax);  // 006CFA6A mov esi, [eax]
    Push(c, 0xCu);  // 006CFA6C push 0x0C
    CallAt(c, R32(0x922928u), 0x006CFA74);  // 006CFA6E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CFA74 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CFA79 jz 0x006CFA8D
        W32(c.eax, 0x7F5BA0u);  // 006CFA7B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6C4500u);  // 006CFA81 mov dword ptr [eax+0x04], 0x6C4500
        W32(c.eax + 0x8u, c.esi);  // 006CFA88 mov [eax+0x08], esi
        goto loc_006CFA8F;  // 006CFA8B jmp 0x006CFA8F
    }
    c.eax = 0u;  // 006CFA8D xor eax, eax
loc_006CFA8F:
    Push(c, c.ebx);  // 006CFA8F push ebx
    Push(c, c.eax);  // 006CFA90 push eax
    Push(c, c.esi);  // 006CFA91 push esi
    Push(c, c.ebx);  // 006CFA92 push ebx
    Push(c, c.ebx);  // 006CFA93 push ebx
    Push(c, c.ebx);  // 006CFA94 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CFA9B);  // 006CFA95 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CFA9B mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CFAA0 add esp, 0x18
    if (c.eax != c.ebx) {  // 006CFAA5 jz 0x006CFAAC
        c.eax = c.eax + 0x4u;  // 006CFAA7 add eax, 0x04
        goto loc_006CFAAE;  // 006CFAAA jmp 0x006CFAAE
    }
    c.eax = 0u;  // 006CFAAC xor eax, eax
loc_006CFAAE:
    c.esi = R32(c.eax);  // 006CFAAE mov esi, [eax]
    Push(c, 0xCu);  // 006CFAB0 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CFAB8);  // 006CFAB2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CFAB8 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CFABD jz 0x006CFAD1
        W32(c.eax, 0x7F5BA0u);  // 006CFABF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BD8B0u);  // 006CFAC5 mov dword ptr [eax+0x04], 0x6BD8B0
        W32(c.eax + 0x8u, c.esi);  // 006CFACC mov [eax+0x08], esi
        goto loc_006CFAD3;  // 006CFACF jmp 0x006CFAD3
    }
    c.eax = 0u;  // 006CFAD1 xor eax, eax
loc_006CFAD3:
    Push(c, c.ebx);  // 006CFAD3 push ebx
    Push(c, c.eax);  // 006CFAD4 push eax
    Push(c, c.esi);  // 006CFAD5 push esi
    Push(c, c.ebx);  // 006CFAD6 push ebx
    Push(c, c.ebx);  // 006CFAD7 push ebx
    Push(c, c.ebx);  // 006CFAD8 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CFADF);  // 006CFAD9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CFADF add esp, 0x18
    W32(c.esp + 0x10u, c.ebx);  // 006CFAE2 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006CFAE6 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006CFAEA mov [esp+0x18], ebx
    Push(c, 0x8199B8u);  // 006CFAEE push 0x8199B8
    c.ecx = c.esp + 0xCu;  // 006CFAF3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0x1u);  // 006CFAF7 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x006CFB04);  // 006CFAFF call 0x0011EB50
    Push(c, c.ebx);  // 006CFB04 push ebx
    c.edx = c.esp + 0x14u;  // 006CFB05 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006CFB09 push edx
    c.eax = 0xD786B4Cu;  // 006CFB0A mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CFB0F push eax
    c.eax = c.esp + 0x14u;  // 006CFB10 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006CFB14 push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006CFB15 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011F5D0, 0x006CFB1F);  // 006CFB1A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006CFB1F add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006CFB22 lea ecx, [esp+0x08]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006CFB26 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x006CFB30);  // 006CFB2B call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CFB30 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006CFB37 jz 0x006CFB3E
        c.ecx = c.eax + 0x4u;  // 006CFB39 lea ecx, [eax+0x04]
        goto loc_006CFB40;  // 006CFB3C jmp 0x006CFB40
    }
    c.ecx = 0u;  // 006CFB3E xor ecx, ecx
loc_006CFB40:
    c.edx = c.esp + 0x10u;  // 006CFB40 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006CFB44 push edx
    Push(c, c.ecx);  // 006CFB45 push ecx
    c.ecx = R32(c.ecx);  // 006CFB46 mov ecx, [ecx]
    c.eax = c.esp;  // 006CFB48 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006CFB4A mov [esp+0x14], esp
    Push(c, 0x6A5BB0u);  // 006CFB4E push 0x6A5BB0
    Push(c, c.ebx);  // 006CFB53 push ebx
    Push(c, c.ebx);  // 006CFB54 push ebx
    Push(c, c.ebx);  // 006CFB55 push ebx
    Push(c, c.ebx);  // 006CFB56 push ebx
    W32(c.eax, c.ecx);  // 006CFB57 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006CFB5E);  // 006CFB59 call 0x004B1850
    c.edx = R32(0x921F94u);  // 006CFB5E mov edx, [0x00921F94]
    W8(c.edx + 0xA38u, uint8_t((c.ebx & 0xFF)));  // 006CFB64 mov byte ptr [edx+0xA38], bl
    c.eax = R32(0x921F94u);  // 006CFB6A mov eax, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 006CFB6F add esp, 0x1C
    if (c.eax != c.ebx) {  // 006CFB74 jz 0x006CFB7B
        c.ecx = c.eax + 0x4u;  // 006CFB76 lea ecx, [eax+0x04]
        goto loc_006CFB7D;  // 006CFB79 jmp 0x006CFB7D
    }
    c.ecx = 0u;  // 006CFB7B xor ecx, ecx
loc_006CFB7D:
    W32(c.esp + 0x1Cu, c.ebx);  // 006CFB7D mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006CFB81 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006CFB85 mov [esp+0x24], ebx
    c.eax = c.esp + 0x8u;  // 006CFB89 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006CFB8D push eax
    c.edx = c.esp + 0x20u;  // 006CFB8E lea edx, [esp+0x20]
    Push(c, c.edx);  // 006CFB92 push edx
    Push(c, 0x922E90u);  // 006CFB93 push 0x922E90
    c.eax = c.esp + 0x1Cu;  // 006CFB98 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006CFB9C push eax
    Push(c, c.ecx);  // 006CFB9D push ecx
    c.ecx = R32(c.ecx);  // 006CFB9E mov ecx, [ecx]
    c.eax = c.esp;  // 006CFBA0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006CFBA2 mov [esp+0x20], esp
    Push(c, 0x6C5760u);  // 006CFBA6 push 0x6C5760
    Push(c, c.ebx);  // 006CFBAB push ebx
    Push(c, c.ebx);  // 006CFBAC push ebx
    Push(c, c.ebx);  // 006CFBAD push ebx
    Push(c, c.ebx);  // 006CFBAE push ebx
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 006CFBAF mov byte ptr [esp+0x58], 0x03
    W32(c.esp + 0x30u, 0x1u);  // 006CFBB4 mov dword ptr [esp+0x30], 0x01
    W32(c.eax, c.ecx);  // 006CFBBC mov [eax], ecx
    CallAt(c, 0x006D1A90, 0x006CFBC3);  // 006CFBBE call 0x006D1A90
    c.eax = R32(0x921F94u);  // 006CFBC3 mov eax, [0x00921F94]
    c.esp = c.esp + 0x28u;  // 006CFBC8 add esp, 0x28
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006CFBCD mov byte ptr [esp+0x30], 0x01
    if (ua != ub) {  // 006CFBD2 jz 0x006CFBD9
        c.eax = c.eax + 0x4u;  // 006CFBD4 add eax, 0x04
        goto loc_006CFBDB;  // 006CFBD7 jmp 0x006CFBDB
    }
    c.eax = 0u;  // 006CFBD9 xor eax, eax
loc_006CFBDB:
    c.esi = R32(c.eax);  // 006CFBDB mov esi, [eax]
    Push(c, 0xCu);  // 006CFBDD push 0x0C
    CallAt(c, R32(0x922928u), 0x006CFBE5);  // 006CFBDF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CFBE5 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CFBEA jz 0x006CFBFE
        W32(c.eax, 0x7F5BA0u);  // 006CFBEC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A5A10u);  // 006CFBF2 mov dword ptr [eax+0x04], 0x6A5A10
        W32(c.eax + 0x8u, c.esi);  // 006CFBF9 mov [eax+0x08], esi
        goto loc_006CFC00;  // 006CFBFC jmp 0x006CFC00
    }
    c.eax = 0u;  // 006CFBFE xor eax, eax
loc_006CFC00:
    Push(c, c.ebx);  // 006CFC00 push ebx
    Push(c, c.eax);  // 006CFC01 push eax
    Push(c, c.esi);  // 006CFC02 push esi
    Push(c, c.ebx);  // 006CFC03 push ebx
    Push(c, c.ebx);  // 006CFC04 push ebx
    Push(c, c.ebx);  // 006CFC05 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CFC0C);  // 006CFC06 call [0x0092216C]
    c.edx = R32(0x921F94u);  // 006CFC0C mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006CFC12 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 006CFC18 push 0x01
    Push(c, c.eax);  // 006CFC1A push eax
    CallAt(c, R32(0x922E0Cu), 0x006CFC21);  // 006CFC1B call [0x00922E0C]
    c.eax = R32(c.esp + 0x30u);  // 006CFC21 mov eax, [esp+0x30]
    c.esp = c.esp + 0x20u;  // 006CFC25 add esp, 0x20
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006CFC2A mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 006CFC32 jz 0x006CFC3D
        Push(c, c.eax);  // 006CFC34 push eax
        CallAt(c, 0x002F5E10, 0x006CFC3A);  // 006CFC35 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006CFC3A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006CFC3D mov ecx, [esp+0x28]
    c.esi = Pop(c);  // 006CFC41 pop esi
    W32(c.fs_base, c.ecx);  // 006CFC42 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CFC49 pop ebx
    c.esp = c.esp + 0x2Cu;  // 006CFC4A add esp, 0x2C
    return Ret(c);  // 006CFC4D ret
}

// LevelScript_omaha_beach_Main (006D03A0): calls Scr_Alloc, 0x6D28E0, Scr_Alloc, anim_wad_Anim_Ctor_PROLOGUE, the script interface's GScr_GetLevelEnt8Handle, the script interface's GScr_GetPlayerHandle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread ("InternalMain", "entrypoint.inl"); threads of LevelScript_omaha_beach_InternalMain; in an SEH frame, its script strings released
void LevelScript_omaha_beach_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D03A0 push 0xFFFFFFFF
    Push(c, 0x35F3B0u);  // 006D03A2 push 0x35F3B0
    c.eax = R32(c.fs_base);  // 006D03A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D03AD push eax
    W32(c.fs_base, c.esp);  // 006D03AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D03B5 push ecx
    Push(c, 0x4u);  // 006D03B6 push 0x04
    Push(c, 0xAA4u);  // 006D03B8 push 0xAA4
    CallAt(c, 0x002FB3D0, 0x006D03C2);  // 006D03BD call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 006D03C2 add esp, 0x08
    W32(c.esp, c.eax);  // 006D03C5 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006D03CA mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006D03D2 jz 0x006D03DD
        c.ecx = c.eax;  // 006D03D4 mov ecx, eax
        CallAt(c, 0x006D28E0, 0x006D03DB);  // 006D03D6 call 0x006D28E0
        goto loc_006D03DF;  // 006D03DB jmp 0x006D03DF
    }
    c.eax = 0u;  // 006D03DD xor eax, eax
loc_006D03DF:
    Push(c, c.esi);  // 006D03DF push esi
    Push(c, 0x4u);  // 006D03E0 push 0x04
    Push(c, 0x19Cu);  // 006D03E2 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006D03E7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921F9Cu, c.eax);  // 006D03EF mov [0x00921F9C], eax
    W32(0x921F94u, c.eax);  // 006D03F4 mov [0x00921F94], eax
    W32(0x922EF8u, c.eax);  // 006D03F9 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 006D03FE mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x006D0408);  // 006D0403 call 0x002FB3D0
    c.esi = c.eax;  // 006D0408 mov esi, eax
    c.esp = c.esp + 0x8u;  // 006D040A add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 006D040D mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 006D0413 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 006D041B jz 0x006D042E
        c.ecx = c.esi;  // 006D041D mov ecx, esi
        CallAt(c, 0x0045D710, 0x006D0424);  // 006D041F call 0x0045D710
        W32(c.esi, 0x818764u);  // 006D0424 mov dword ptr [esi], 0x818764
        c.eax = c.esi;  // 006D042A mov eax, esi
        goto loc_006D0430;  // 006D042C jmp 0x006D0430
    }
    c.eax = 0u;  // 006D042E xor eax, eax
loc_006D0430:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006D0430 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921FA0u, c.eax);  // 006D0438 mov [0x00921FA0], eax
    W32(0x921F98u, c.eax);  // 006D043D mov [0x00921F98], eax
    W32(0x922EFCu, c.eax);  // 006D0442 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 006D0447 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x006D0452);  // 006D044C call [0x009229EC]
    c.ecx = R32(0x921F9Cu);  // 006D0452 mov ecx, [0x00921F9C]
    W32(c.ecx + 0x4u, c.eax);  // 006D0458 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x006D0461);  // 006D045B call [0x009229F0]
    Push(c, 0xCu);  // 006D0461 push 0x0C
    W32(0x922EECu, c.eax);  // 006D0463 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 006D0468 mov [0x009236DC], eax
    W32(0x921FA8u, c.eax);  // 006D046D mov [0x00921FA8], eax
    CallAt(c, R32(0x922928u), 0x006D0478);  // 006D0472 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D0478 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 006D047D pop esi
    if (ua == 0) goto loc_006D04A5;  // 006D047E jz 0x006D04A5
    c.ecx = R32(0x921F9Cu);  // 006D0480 mov ecx, [0x00921F9C]
    if (c.ecx != 0) {  // 006D0488 jz 0x006D048F
        c.ecx = c.ecx + 0x4u;  // 006D048A add ecx, 0x04
        goto loc_006D0491;  // 006D048D jmp 0x006D0491
    }
    c.ecx = 0u;  // 006D048F xor ecx, ecx
loc_006D0491:
    W32(c.eax, 0x7F5BA0u);  // 006D0491 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x6D0390u);  // 006D0497 mov dword ptr [eax+0x04], 0x6D0390
    c.edx = R32(c.ecx);  // 006D049E mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 006D04A0 mov [eax+0x08], edx
    goto loc_006D04A7;  // 006D04A3 jmp 0x006D04A7
loc_006D04A5:
    c.eax = 0u;  // 006D04A5 xor eax, eax
loc_006D04A7:
    c.ecx = R32(0x921F9Cu);  // 006D04A7 mov ecx, [0x00921F9C]
    c.ecx = R32(c.ecx + 0x4u);  // 006D04AD mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 006D04B0 push 0x01
    Push(c, c.eax);  // 006D04B2 push eax
    Push(c, c.ecx);  // 006D04B3 push ecx
    Push(c, 0x7F8B1Cu);  // 006D04B4 push 0x7F8B1C
    Push(c, 0x0u);  // 006D04B9 push 0x00
    Push(c, 0x7F8B0Cu);  // 006D04BB push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x006D04C6);  // 006D04C0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D04C6 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 006D04CA mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 006D04CF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006D04D6 add esp, 0x28
    return Ret(c);  // 006D04D9 ret
}

// AeThreadFunctor5_ent_str_hash_b_f_OMAHEACH_Ctor (006D08D0): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_str_hash_b_f_OMAHEACH_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D08D0 push 0xFFFFFFFF
    Push(c, 0x35F478u);  // 006D08D2 push 0x35F478
    c.eax = R32(c.fs_base);  // 006D08D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D08DD push eax
    W32(c.fs_base, c.esp);  // 006D08DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D08E5 push ecx
    Push(c, c.esi);  // 006D08E6 push esi
    c.esi = c.ecx;  // 006D08E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D08E9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 006D08ED mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D08F1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 006D08F5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 006D08F8 mov eax, [esp+0x20]
    W32(c.esi, 0x815B8Cu);  // 006D08FC mov dword ptr [esi], 0x815B8C
    c.edx = R32(c.ecx);  // 006D0902 mov edx, [ecx]
    Push(c, c.eax);  // 006D0904 push eax
    c.ecx = c.esi + 0xCu;  // 006D0905 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 006D0908 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 006D0910 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x006D0918);  // 006D0913 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 006D0918 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 006D091C mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 006D091E mov eax, [esp+0x28]
    W32(c.esi + 0x10u, c.edx);  // 006D0922 mov [esi+0x10], edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006D0925 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 006D0927 mov edx, [esp+0x2C]
    W8(c.esi + 0x14u, uint8_t((c.ecx & 0xFF)));  // 006D092B mov byte ptr [esi+0x14], cl
    c.eax = R32(c.edx);  // 006D092E mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 006D0930 mov ecx, [esp+0x08]
    W32(c.esi + 0x18u, c.eax);  // 006D0934 mov [esi+0x18], eax
    c.eax = c.esi;  // 006D0937 mov eax, esi
    c.esi = Pop(c);  // 006D0939 pop esi
    W32(c.fs_base, c.ecx);  // 006D093A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D0941 add esp, 0x10
    return Ret(c, 0x18);  // 006D0944 ret 0x18
}

// AeThreadFunctor5_ent_str_hash_b_f_Invoke_OMAHEACH (006D0950): calls a call through [esi+0x04]
void AeThreadFunctor5_ent_str_hash_b_f_Invoke_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 006D0950 push ecx
    Push(c, c.esi);  // 006D0951 push esi
    c.esi = c.ecx;  // 006D0952 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 006D0954 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x10u);  // 006D0957 mov edx, [esi+0x10]
    c.ecx = 0u;  // 006D095A xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x14u)));  // 006D095C mov cl, byte ptr [esi+0x14]
    Push(c, c.eax);  // 006D095F push eax
    c.eax = c.esi + 0xCu;  // 006D0960 lea eax, [esi+0x0C]
    Push(c, c.ecx);  // 006D0963 push ecx
    Push(c, c.edx);  // 006D0964 push edx
    Push(c, c.ecx);  // 006D0965 push ecx
    c.ecx = c.esp;  // 006D0966 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006D0968 mov [esp+0x14], esp
    Push(c, c.eax);  // 006D096C push eax
    CallAt(c, 0x0011D5E0, 0x006D0972);  // 006D096D call 0x0011D5E0
    Push(c, c.ecx);  // 006D0972 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 006D0973 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 006D0976 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D0978 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006D097C mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x006D0981);  // 006D097E call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 006D0981 add esp, 0x14
    c.esi = Pop(c);  // 006D0984 pop esi
    c.ecx = Pop(c);  // 006D0985 pop ecx
    return Ret(c);  // 006D0986 ret
}

// AeThreadFunctor4_ent_str_hash_b_OMAHEACH_Ctor (006D0990): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x14)
void AeThreadFunctor4_ent_str_hash_b_OMAHEACH_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D0990 push 0xFFFFFFFF
    Push(c, 0x35F478u);  // 006D0992 push 0x35F478
    c.eax = R32(c.fs_base);  // 006D0997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D099D push eax
    W32(c.fs_base, c.esp);  // 006D099E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D09A5 push ecx
    Push(c, c.esi);  // 006D09A6 push esi
    c.esi = c.ecx;  // 006D09A7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D09A9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 006D09AD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D09B1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 006D09B5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 006D09B8 mov eax, [esp+0x20]
    W32(c.esi, 0x815B98u);  // 006D09BC mov dword ptr [esi], 0x815B98
    c.edx = R32(c.ecx);  // 006D09C2 mov edx, [ecx]
    Push(c, c.eax);  // 006D09C4 push eax
    c.ecx = c.esi + 0xCu;  // 006D09C5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 006D09C8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 006D09D0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x006D09D8);  // 006D09D3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 006D09D8 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 006D09DC mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 006D09DE mov eax, [esp+0x28]
    W32(c.esi + 0x10u, c.edx);  // 006D09E2 mov [esi+0x10], edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006D09E5 mov cl, byte ptr [eax]
    W8(c.esi + 0x14u, uint8_t((c.ecx & 0xFF)));  // 006D09E7 mov byte ptr [esi+0x14], cl
    c.ecx = R32(c.esp + 0x8u);  // 006D09EA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006D09EE mov eax, esi
    c.esi = Pop(c);  // 006D09F0 pop esi
    W32(c.fs_base, c.ecx);  // 006D09F1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D09F8 add esp, 0x10
    return Ret(c, 0x14);  // 006D09FB ret 0x14
}

// AeThreadFunctor4_ent_str_hash_b_Invoke_OMAHEACH (006D0A00): calls a call through [esi+0x04]
void AeThreadFunctor4_ent_str_hash_b_Invoke_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 006D0A00 push ecx
    Push(c, c.esi);  // 006D0A01 push esi
    c.esi = c.ecx;  // 006D0A02 mov esi, ecx
    c.ecx = R32(c.esi + 0x10u);  // 006D0A04 mov ecx, [esi+0x10]
    c.eax = 0u;  // 006D0A07 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x14u)));  // 006D0A09 mov al, byte ptr [esi+0x14]
    c.edx = c.esi + 0xCu;  // 006D0A0C lea edx, [esi+0x0C]
    Push(c, c.eax);  // 006D0A0F push eax
    Push(c, c.ecx);  // 006D0A10 push ecx
    Push(c, c.ecx);  // 006D0A11 push ecx
    c.ecx = c.esp;  // 006D0A12 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006D0A14 mov [esp+0x10], esp
    Push(c, c.edx);  // 006D0A18 push edx
    CallAt(c, 0x0011D5E0, 0x006D0A1E);  // 006D0A19 call 0x0011D5E0
    Push(c, c.ecx);  // 006D0A1E push ecx
    c.ecx = R32(c.esi + 0x8u);  // 006D0A1F mov ecx, [esi+0x08]
    c.eax = c.esp;  // 006D0A22 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006D0A24 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006D0A28 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x006D0A2D);  // 006D0A2A call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 006D0A2D add esp, 0x10
    c.esi = Pop(c);  // 006D0A30 pop esi
    c.ecx = Pop(c);  // 006D0A31 pop ecx
    return Ret(c);  // 006D0A32 ret
}

// AeThreadFunctor6_ent_vec_str_vec_str_str_OMAHEACH_Ctor (006D0B10): calls ; sets the level object's byte +0x14; in an SEH frame, its script strings released (ret 0x1C)
void AeThreadFunctor6_ent_vec_str_vec_str_str_OMAHEACH_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D0B10 push 0xFFFFFFFF
    Push(c, 0x35F45Eu);  // 006D0B12 push 0x35F45E
    c.eax = R32(c.fs_base);  // 006D0B17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D0B1D push eax
    W32(c.fs_base, c.esp);  // 006D0B1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D0B25 push ecx
    Push(c, c.esi);  // 006D0B26 push esi
    c.esi = c.ecx;  // 006D0B27 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D0B29 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 006D0B2D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D0B31 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 006D0B35 mov [esi+0x04], eax
    W32(c.esi, 0x815BBCu);  // 006D0B38 mov dword ptr [esi], 0x815BBC
    c.edx = R32(c.ecx);  // 006D0B3E mov edx, [ecx]
    c.ecx = R32(c.esp + 0x20u);  // 006D0B40 mov ecx, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 006D0B44 mov [esi+0x08], edx
    c.edx = R32(c.ecx);  // 006D0B47 mov edx, [ecx]
    c.eax = c.esi + 0xCu;  // 006D0B49 lea eax, [esi+0x0C]
    W32(c.eax, c.edx);  // 006D0B4C mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 006D0B4E mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 006D0B51 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 006D0B54 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x24u);  // 006D0B57 mov edx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 006D0B5B mov [eax+0x08], ecx
    Push(c, c.edx);  // 006D0B5E push edx
    c.ecx = c.esi + 0x18u;  // 006D0B5F lea ecx, [esi+0x18]
    W32(c.esp + 0x14u, 0x0u);  // 006D0B62 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x006D0B6F);  // 006D0B6A call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 006D0B6F mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 006D0B73 mov edx, [ecx]
    c.eax = c.esi + 0x1Cu;  // 006D0B75 lea eax, [esi+0x1C]
    W32(c.eax, c.edx);  // 006D0B78 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 006D0B7A mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 006D0B7D mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 006D0B80 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x2Cu);  // 006D0B83 mov edx, [esp+0x2C]
    W32(c.eax + 0x8u, c.ecx);  // 006D0B87 mov [eax+0x08], ecx
    Push(c, c.edx);  // 006D0B8A push edx
    c.ecx = c.esi + 0x28u;  // 006D0B8B lea ecx, [esi+0x28]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 006D0B8E mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x006D0B98);  // 006D0B93 call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 006D0B98 mov eax, [esp+0x30]
    Push(c, c.eax);  // 006D0B9C push eax
    c.ecx = c.esi + 0x2Cu;  // 006D0B9D lea ecx, [esi+0x2C]
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 006D0BA0 mov byte ptr [esp+0x14], 0x02
    CallAt(c, 0x0011D5E0, 0x006D0BAA);  // 006D0BA5 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 006D0BAA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006D0BAE mov eax, esi
    c.esi = Pop(c);  // 006D0BB0 pop esi
    W32(c.fs_base, c.ecx);  // 006D0BB1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D0BB8 add esp, 0x10
    return Ret(c, 0x1C);  // 006D0BBB ret 0x1C
}

// AeThreadFunctor6_ent_vec_str_vec_str_str_OMAHEACH_Invoke (006D0BC0): calls a call through [esi+0x04]; sets the level object's byte +0x34; in an SEH frame, its script strings released
void AeThreadFunctor6_ent_vec_str_vec_str_str_OMAHEACH_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D0BC0 push 0xFFFFFFFF
    Push(c, 0x35F3D0u);  // 006D0BC2 push 0x35F3D0
    c.eax = R32(c.fs_base);  // 006D0BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D0BCD push eax
    W32(c.fs_base, c.esp);  // 006D0BCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006D0BD5 sub esp, 0x0C
    Push(c, c.esi);  // 006D0BD8 push esi
    c.esi = c.ecx;  // 006D0BD9 mov esi, ecx
    Push(c, c.ecx);  // 006D0BDB push ecx
    c.eax = c.esi + 0x2Cu;  // 006D0BDC lea eax, [esi+0x2C]
    c.ecx = c.esp;  // 006D0BDF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 006D0BE1 mov [esp+0x08], esp
    Push(c, c.eax);  // 006D0BE5 push eax
    CallAt(c, 0x0011D5E0, 0x006D0BEB);  // 006D0BE6 call 0x0011D5E0
    Push(c, c.ecx);  // 006D0BEB push ecx
    c.edx = c.esi + 0x28u;  // 006D0BEC lea edx, [esi+0x28]
    c.ecx = c.esp;  // 006D0BEF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006D0BF1 mov [esp+0x10], esp
    Push(c, c.edx);  // 006D0BF5 push edx
    W32(c.esp + 0x24u, 0x0u);  // 006D0BF6 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x006D0C03);  // 006D0BFE call 0x0011D5E0
    c.esp = c.esp - 0xCu;  // 006D0C03 sub esp, 0x0C
    c.eax = c.esi + 0x1Cu;  // 006D0C06 lea eax, [esi+0x1C]
    c.edx = R32(c.eax);  // 006D0C09 mov edx, [eax]
    c.ecx = c.esp;  // 006D0C0B mov ecx, esp
    W32(c.ecx, c.edx);  // 006D0C0D mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006D0C0F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006D0C12 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006D0C15 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 006D0C18 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 006D0C19 mov [ecx+0x08], eax
    c.edx = c.esi + 0x18u;  // 006D0C1C lea edx, [esi+0x18]
    c.ecx = c.esp;  // 006D0C1F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006D0C21 mov [esp+0x24], esp
    Push(c, c.edx);  // 006D0C25 push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006D0C26 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D5E0, 0x006D0C30);  // 006D0C2B call 0x0011D5E0
    c.eax = c.esi + 0xCu;  // 006D0C30 lea eax, [esi+0x0C]
    c.edx = R32(c.eax);  // 006D0C33 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 006D0C35 sub esp, 0x0C
    c.ecx = c.esp;  // 006D0C38 mov ecx, esp
    W32(c.ecx, c.edx);  // 006D0C3A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006D0C3C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006D0C3F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006D0C42 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 006D0C45 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 006D0C46 mov [ecx+0x08], eax
    c.ecx = R32(c.esi + 0x8u);  // 006D0C49 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 006D0C4C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006D0C4E mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 006D0C52 mov [eax], ecx
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006D0C54 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x006D0C5F);  // 006D0C5C call [esi+0x04]
    c.ecx = R32(c.esp + 0x38u);  // 006D0C5F mov ecx, [esp+0x38]
    c.esp = c.esp + 0x28u;  // 006D0C63 add esp, 0x28
    W32(c.fs_base, c.ecx);  // 006D0C66 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D0C6D pop esi
    c.esp = c.esp + 0x18u;  // 006D0C6E add esp, 0x18
    return Ret(c);  // 006D0C71 ret
}

// AeThreadFunctor3_ent_str_ent_Invoke_OMAHEACH (006D0CF0): calls a call through [esi+0x04]
void AeThreadFunctor3_ent_str_ent_Invoke_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 006D0CF0 push ecx
    Push(c, c.esi);  // 006D0CF1 push esi
    Push(c, c.ecx);  // 006D0CF2 push ecx
    c.esi = c.ecx;  // 006D0CF3 mov esi, ecx
    c.ecx = R32(c.esi + 0x10u);  // 006D0CF5 mov ecx, [esi+0x10]
    W32(c.esp + 0x8u, c.esp);  // 006D0CF8 mov [esp+0x08], esp
    c.eax = c.esp;  // 006D0CFC mov eax, esp
    Push(c, c.ecx);  // 006D0CFE push ecx
    W32(c.eax, c.ecx);  // 006D0CFF mov [eax], ecx
    c.edx = c.esi + 0xCu;  // 006D0D01 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 006D0D04 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006D0D06 mov [esp+0x0C], esp
    Push(c, c.edx);  // 006D0D0A push edx
    CallAt(c, 0x0011D5E0, 0x006D0D10);  // 006D0D0B call 0x0011D5E0
    Push(c, c.ecx);  // 006D0D10 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 006D0D11 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 006D0D14 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006D0D16 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006D0D1A mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x006D0D1F);  // 006D0D1C call [esi+0x04]
    c.esp = c.esp + 0xCu;  // 006D0D1F add esp, 0x0C
    c.esi = Pop(c);  // 006D0D22 pop esi
    c.ecx = Pop(c);  // 006D0D23 pop ecx
    return Ret(c);  // 006D0D24 ret
}

// AeThreadFunctor5_ent_f_f_str_hash_OMAHEACH_Ctor (006D0D30): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_f_f_str_hash_OMAHEACH_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D0D30 push 0xFFFFFFFF
    Push(c, 0x35F478u);  // 006D0D32 push 0x35F478
    c.eax = R32(c.fs_base);  // 006D0D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D0D3D push eax
    W32(c.fs_base, c.esp);  // 006D0D3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D0D45 push ecx
    Push(c, c.esi);  // 006D0D46 push esi
    c.esi = c.ecx;  // 006D0D47 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D0D49 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 006D0D4D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D0D51 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 006D0D55 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 006D0D58 mov eax, [esp+0x20]
    W32(c.esi, 0x815BD4u);  // 006D0D5C mov dword ptr [esi], 0x815BD4
    c.edx = R32(c.ecx);  // 006D0D62 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 006D0D64 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 006D0D67 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 006D0D69 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 006D0D6D mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 006D0D70 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 006D0D74 mov eax, [edx]
    Push(c, c.ecx);  // 006D0D76 push ecx
    c.ecx = c.esi + 0x14u;  // 006D0D77 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 006D0D7A mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 006D0D82 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x006D0D8A);  // 006D0D85 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 006D0D8A mov edx, [esp+0x2C]
    c.eax = R32(c.edx);  // 006D0D8E mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 006D0D90 mov ecx, [esp+0x08]
    W32(c.esi + 0x18u, c.eax);  // 006D0D94 mov [esi+0x18], eax
    c.eax = c.esi;  // 006D0D97 mov eax, esi
    c.esi = Pop(c);  // 006D0D99 pop esi
    W32(c.fs_base, c.ecx);  // 006D0D9A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D0DA1 add esp, 0x10
    return Ret(c, 0x18);  // 006D0DA4 ret 0x18
}

// AeThreadFunctor5_ent_f_f_str_hash_Invoke_OMAHEACH (006D0DB0): calls a call through [esi+0x04]
void AeThreadFunctor5_ent_f_f_str_hash_Invoke_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 006D0DB0 push ecx
    Push(c, c.esi);  // 006D0DB1 push esi
    c.esi = c.ecx;  // 006D0DB2 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 006D0DB4 mov eax, [esi+0x18]
    Push(c, c.eax);  // 006D0DB7 push eax
    Push(c, c.ecx);  // 006D0DB8 push ecx
    c.edx = c.esi + 0x14u;  // 006D0DB9 lea edx, [esi+0x14]
    c.ecx = c.esp;  // 006D0DBC mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006D0DBE mov [esp+0x0C], esp
    Push(c, c.edx);  // 006D0DC2 push edx
    CallAt(c, 0x0011D5E0, 0x006D0DC8);  // 006D0DC3 call 0x0011D5E0
    c.eax = R32(c.esi + 0x10u);  // 006D0DC8 mov eax, [esi+0x10]
    c.ecx = R32(c.esi + 0xCu);  // 006D0DCB mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x8u);  // 006D0DCE mov edx, [esi+0x08]
    Push(c, c.eax);  // 006D0DD1 push eax
    Push(c, c.ecx);  // 006D0DD2 push ecx
    Push(c, c.ecx);  // 006D0DD3 push ecx
    c.eax = c.esp;  // 006D0DD4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D0DD6 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006D0DDA mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x006D0DDF);  // 006D0DDC call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 006D0DDF add esp, 0x14
    c.esi = Pop(c);  // 006D0DE2 pop esi
    c.ecx = Pop(c);  // 006D0DE3 pop ecx
    return Ret(c);  // 006D0DE4 ret
}

// AeThreadFunctor4_ent_vec_str_vec_OMAHEACH_Ctor (006D0DF0): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x14)
void AeThreadFunctor4_ent_vec_str_vec_OMAHEACH_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D0DF0 push 0xFFFFFFFF
    Push(c, 0x35F478u);  // 006D0DF2 push 0x35F478
    c.eax = R32(c.fs_base);  // 006D0DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D0DFD push eax
    W32(c.fs_base, c.esp);  // 006D0DFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D0E05 push ecx
    Push(c, c.esi);  // 006D0E06 push esi
    c.esi = c.ecx;  // 006D0E07 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D0E09 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 006D0E0D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D0E11 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 006D0E15 mov [esi+0x04], eax
    W32(c.esi, 0x815BE0u);  // 006D0E18 mov dword ptr [esi], 0x815BE0
    c.edx = R32(c.ecx);  // 006D0E1E mov edx, [ecx]
    c.ecx = R32(c.esp + 0x20u);  // 006D0E20 mov ecx, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 006D0E24 mov [esi+0x08], edx
    c.edx = R32(c.ecx);  // 006D0E27 mov edx, [ecx]
    c.eax = c.esi + 0xCu;  // 006D0E29 lea eax, [esi+0x0C]
    W32(c.eax, c.edx);  // 006D0E2C mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 006D0E2E mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 006D0E31 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 006D0E34 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x24u);  // 006D0E37 mov edx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 006D0E3B mov [eax+0x08], ecx
    Push(c, c.edx);  // 006D0E3E push edx
    c.ecx = c.esi + 0x18u;  // 006D0E3F lea ecx, [esi+0x18]
    W32(c.esp + 0x14u, 0x0u);  // 006D0E42 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x006D0E4F);  // 006D0E4A call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 006D0E4F mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 006D0E53 mov edx, [ecx]
    c.eax = c.esi + 0x1Cu;  // 006D0E55 lea eax, [esi+0x1C]
    W32(c.eax, c.edx);  // 006D0E58 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 006D0E5A mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 006D0E5D mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 006D0E60 mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 006D0E63 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x8u);  // 006D0E66 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006D0E6A mov eax, esi
    c.esi = Pop(c);  // 006D0E6C pop esi
    W32(c.fs_base, c.ecx);  // 006D0E6D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D0E74 add esp, 0x10
    return Ret(c, 0x14);  // 006D0E77 ret 0x14
}

// AeThreadFunctor4_ent_vec_str_vec_Invoke_OMAHEACH (006D0E80): calls a call through [esi+0x04]
void AeThreadFunctor4_ent_vec_str_vec_Invoke_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 006D0E80 push ecx
    Push(c, c.esi);  // 006D0E81 push esi
    c.esi = c.ecx;  // 006D0E82 mov esi, ecx
    c.esp = c.esp - 0xCu;  // 006D0E84 sub esp, 0x0C
    c.eax = c.esi + 0x1Cu;  // 006D0E87 lea eax, [esi+0x1C]
    c.edx = R32(c.eax);  // 006D0E8A mov edx, [eax]
    c.ecx = c.esp;  // 006D0E8C mov ecx, esp
    W32(c.ecx, c.edx);  // 006D0E8E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006D0E90 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006D0E93 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006D0E96 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 006D0E99 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 006D0E9A mov [ecx+0x08], eax
    c.edx = c.esi + 0x18u;  // 006D0E9D lea edx, [esi+0x18]
    c.ecx = c.esp;  // 006D0EA0 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006D0EA2 mov [esp+0x14], esp
    Push(c, c.edx);  // 006D0EA6 push edx
    CallAt(c, 0x0011D5E0, 0x006D0EAC);  // 006D0EA7 call 0x0011D5E0
    c.eax = c.esi + 0xCu;  // 006D0EAC lea eax, [esi+0x0C]
    c.edx = R32(c.eax);  // 006D0EAF mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 006D0EB1 sub esp, 0x0C
    c.ecx = c.esp;  // 006D0EB4 mov ecx, esp
    W32(c.ecx, c.edx);  // 006D0EB6 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006D0EB8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006D0EBB mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006D0EBE mov [ecx+0x04], edx
    Push(c, c.ecx);  // 006D0EC1 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 006D0EC2 mov [ecx+0x08], eax
    c.ecx = R32(c.esi + 0x8u);  // 006D0EC5 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 006D0EC8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006D0ECA mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006D0ECE mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x006D0ED3);  // 006D0ED0 call [esi+0x04]
    c.esp = c.esp + 0x20u;  // 006D0ED3 add esp, 0x20
    c.esi = Pop(c);  // 006D0ED6 pop esi
    c.ecx = Pop(c);  // 006D0ED7 pop ecx
    return Ret(c);  // 006D0ED8 ret
}

// Scr_StartThread_ent_vec_str_vec_str_str_OMAHEACH (006D11B0): calls the script interface's ScrIface_Alloc, AeThreadFunctor6_ent_vec_str_vec_str_str_OMAHEACH_Ctor, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_vec_str_vec_str_str_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D11B0 push 0xFFFFFFFF
    Push(c, 0x35F3EBu);  // 006D11B2 push 0x35F3EB
    c.eax = R32(c.fs_base);  // 006D11B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D11BD push eax
    W32(c.fs_base, c.esp);  // 006D11BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D11C5 push ecx
    Push(c, 0x30u);  // 006D11C6 push 0x30
    CallAt(c, R32(0x922928u), 0x006D11CE);  // 006D11C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D11CE add esp, 0x04
    W32(c.esp, c.eax);  // 006D11D1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006D11D6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006D11DE jz 0x006D120C
        c.ecx = R32(c.esp + 0x3Cu);  // 006D11E0 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 006D11E4 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 006D11E8 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 006D11E9 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 006D11ED push edx
        c.edx = R32(c.esp + 0x38u);  // 006D11EE mov edx, [esp+0x38]
        Push(c, c.ecx);  // 006D11F2 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 006D11F3 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 006D11F7 push edx
        Push(c, c.ecx);  // 006D11F8 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 006D11F9 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 006D11FD lea edx, [esp+0x3C]
        Push(c, c.edx);  // 006D1201 push edx
        Push(c, c.ecx);  // 006D1202 push ecx
        c.ecx = c.eax;  // 006D1203 mov ecx, eax
        CallAt(c, 0x006D0B10, 0x006D120A);  // 006D1205 call 0x006D0B10
        goto loc_006D120E;  // 006D120A jmp 0x006D120E
    }
    c.eax = 0u;  // 006D120C xor eax, eax
loc_006D120E:
    c.edx = R32(c.esp + 0x14u);  // 006D120E mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 006D1212 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 006D1216 push edx
    c.edx = R32(c.esp + 0x20u);  // 006D1217 mov edx, [esp+0x20]
    Push(c, c.eax);  // 006D121B push eax
    c.eax = R32(c.esp + 0x30u);  // 006D121C mov eax, [esp+0x30]
    Push(c, c.eax);  // 006D1220 push eax
    c.eax = R32(c.esp + 0x24u);  // 006D1221 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 006D1225 push ecx
    Push(c, c.edx);  // 006D1226 push edx
    Push(c, c.eax);  // 006D1227 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006D1228 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x006D1236);  // 006D1230 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D1236 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006D123A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006D1241 add esp, 0x28
    return Ret(c);  // 006D1244 ret
}

// AeThreadFunctor6_ent_vec_str_vec_str_str_OMAHEACH_Dtor (006D1530): calls ; sets the level object's byte +0x10; in an SEH frame, its script strings released
void AeThreadFunctor6_ent_vec_str_vec_str_str_OMAHEACH_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D1530 push 0xFFFFFFFF
    Push(c, 0x35F45Eu);  // 006D1532 push 0x35F45E
    c.eax = R32(c.fs_base);  // 006D1537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D153D push eax
    W32(c.fs_base, c.esp);  // 006D153E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1545 push ecx
    Push(c, c.esi);  // 006D1546 push esi
    c.esi = c.ecx;  // 006D1547 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D1549 mov [esp+0x04], esi
    c.ecx = c.esi + 0x2Cu;  // 006D154D lea ecx, [esi+0x2C]
    W32(c.esp + 0x10u, 0x2u);  // 006D1550 mov dword ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x006D155D);  // 006D1558 call 0x0011D640
    c.ecx = c.esi + 0x28u;  // 006D155D lea ecx, [esi+0x28]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 006D1560 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x006D156A);  // 006D1565 call 0x0011D640
    c.ecx = c.esi + 0x18u;  // 006D156A lea ecx, [esi+0x18]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 006D156D mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x006D1577);  // 006D1572 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006D1577 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006D157B mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006D1581 pop esi
    W32(c.fs_base, c.ecx);  // 006D1582 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D1589 add esp, 0x10
    return Ret(c);  // 006D158C ret
}

// AeThreadFunctor7_ent_arrent_f_f_str_hash_ent_OMAHEACH_Ctor (006D1670): calls PtrVector_Assign_PROLOGUE_45C270; sets the level object's byte +0x14; in an SEH frame, its script strings released (ret 0x20)
void AeThreadFunctor7_ent_arrent_f_f_str_hash_ent_OMAHEACH_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D1670 push 0xFFFFFFFF
    Push(c, 0x35F4A3u);  // 006D1672 push 0x35F4A3
    c.eax = R32(c.fs_base);  // 006D1677 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D167D push eax
    W32(c.fs_base, c.esp);  // 006D167E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1685 push ecx
    Push(c, c.esi);  // 006D1686 push esi
    c.esi = c.ecx;  // 006D1687 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D1689 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 006D168D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 006D1691 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 006D1695 mov [esi+0x04], ecx
    W32(c.esi, 0x817E74u);  // 006D1698 mov dword ptr [esi], 0x817E74
    c.ecx = R32(c.edx);  // 006D169E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 006D16A0 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 006D16A4 mov [esi+0x08], ecx
    c.eax = 0u;  // 006D16A7 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 006D16A9 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 006D16AC push edx
    W32(c.esp + 0x14u, c.eax);  // 006D16AD mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 006D16B1 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 006D16B3 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 006D16B6 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x006D16BE);  // 006D16B9 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 006D16BE mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 006D16C2 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 006D16C4 mov edx, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 006D16C8 mov [esi+0x18], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006D16CB mov ecx, [esp+0x2C]
    c.eax = R32(c.edx);  // 006D16CF mov eax, [edx]
    Push(c, c.ecx);  // 006D16D1 push ecx
    c.ecx = c.esi + 0x20u;  // 006D16D2 lea ecx, [esi+0x20]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 006D16D5 mov byte ptr [esp+0x14], 0x01
    W32(c.esi + 0x1Cu, c.eax);  // 006D16DA mov [esi+0x1C], eax
    CallAt(c, 0x0011D5E0, 0x006D16E2);  // 006D16DD call 0x0011D5E0
    c.edx = R32(c.esp + 0x30u);  // 006D16E2 mov edx, [esp+0x30]
    c.eax = R32(c.edx);  // 006D16E6 mov eax, [edx]
    c.ecx = R32(c.esp + 0x34u);  // 006D16E8 mov ecx, [esp+0x34]
    W32(c.esi + 0x24u, c.eax);  // 006D16EC mov [esi+0x24], eax
    c.edx = R32(c.ecx);  // 006D16EF mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 006D16F1 mov ecx, [esp+0x08]
    W32(c.esi + 0x28u, c.edx);  // 006D16F5 mov [esi+0x28], edx
    c.eax = c.esi;  // 006D16F8 mov eax, esi
    c.esi = Pop(c);  // 006D16FA pop esi
    W32(c.fs_base, c.ecx);  // 006D16FB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D1702 add esp, 0x10
    return Ret(c, 0x20);  // 006D1705 ret 0x20
}

// AeThreadFunctor5_ent_arrent_str_arr_i_OMAHEACH_Ctor (006D1710): calls PtrVector_Assign_PROLOGUE_45C270 (2 times); sets the level object's byte +0x18; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_arrent_str_arr_i_OMAHEACH_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D1710 push 0xFFFFFFFF
    Push(c, 0x35F4CEu);  // 006D1712 push 0x35F4CE
    c.eax = R32(c.fs_base);  // 006D1717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D171D push eax
    W32(c.fs_base, c.esp);  // 006D171E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1725 push ecx
    Push(c, c.esi);  // 006D1726 push esi
    c.esi = c.ecx;  // 006D1727 mov esi, ecx
    Push(c, c.edi);  // 006D1729 push edi
    W32(c.esp + 0x8u, c.esi);  // 006D172A mov [esp+0x08], esi
    c.eax = R32(c.esp + 0x1Cu);  // 006D172E mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 006D1732 mov ecx, [esp+0x20]
    W32(c.esi + 0x4u, c.eax);  // 006D1736 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x24u);  // 006D1739 mov eax, [esp+0x24]
    W32(c.esi, 0x817E80u);  // 006D173D mov dword ptr [esi], 0x817E80
    c.edx = R32(c.ecx);  // 006D1743 mov edx, [ecx]
    c.edi = 0u;  // 006D1745 xor edi, edi
    c.ecx = c.esi + 0xCu;  // 006D1747 lea ecx, [esi+0x0C]
    W32(c.esi + 0x8u, c.edx);  // 006D174A mov [esi+0x08], edx
    Push(c, c.eax);  // 006D174D push eax
    W32(c.esp + 0x18u, c.edi);  // 006D174E mov [esp+0x18], edi
    W32(c.ecx, c.edi);  // 006D1752 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 006D1754 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 006D1757 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x006D175F);  // 006D175A call 0x0045C270
    c.ecx = R32(c.esp + 0x28u);  // 006D175F mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 006D1763 push ecx
    c.ecx = c.esi + 0x18u;  // 006D1764 lea ecx, [esi+0x18]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 006D1767 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x006D1771);  // 006D176C call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 006D1771 mov edx, [esp+0x2C]
    c.ecx = c.esi + 0x1Cu;  // 006D1775 lea ecx, [esi+0x1C]
    Push(c, c.edx);  // 006D1778 push edx
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 006D1779 mov byte ptr [esp+0x18], 0x02
    W32(c.ecx, c.edi);  // 006D177E mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 006D1780 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 006D1783 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x006D178B);  // 006D1786 call 0x0045C270
    c.eax = R32(c.esp + 0x30u);  // 006D178B mov eax, [esp+0x30]
    c.ecx = R32(c.eax);  // 006D178F mov ecx, [eax]
    W32(c.esi + 0x28u, c.ecx);  // 006D1791 mov [esi+0x28], ecx
    c.ecx = R32(c.esp + 0xCu);  // 006D1794 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 006D1798 pop edi
    c.eax = c.esi;  // 006D1799 mov eax, esi
    c.esi = Pop(c);  // 006D179B pop esi
    W32(c.fs_base, c.ecx);  // 006D179C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D17A3 add esp, 0x10
    return Ret(c, 0x18);  // 006D17A6 ret 0x18
}

// AeThreadFunctor7_ent_arrent_f_f_str_hash_ent_OMAHEACH_Invoke (006D18C0): calls PtrVector_Assign_PROLOGUE_45C270, a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor7_ent_arrent_f_f_str_hash_ent_OMAHEACH_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D18C0 push 0xFFFFFFFF
    Push(c, 0x35F4E8u);  // 006D18C2 push 0x35F4E8
    c.eax = R32(c.fs_base);  // 006D18C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D18CD push eax
    W32(c.fs_base, c.esp);  // 006D18CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D18D5 sub esp, 0x08
    Push(c, c.esi);  // 006D18D8 push esi
    Push(c, c.ecx);  // 006D18D9 push ecx
    c.esi = c.ecx;  // 006D18DA mov esi, ecx
    c.ecx = R32(c.esi + 0x28u);  // 006D18DC mov ecx, [esi+0x28]
    c.eax = c.esp;  // 006D18DF mov eax, esp
    W32(c.eax, c.ecx);  // 006D18E1 mov [eax], ecx
    c.edx = R32(c.esi + 0x24u);  // 006D18E3 mov edx, [esi+0x24]
    W32(c.esp + 0x8u, c.esp);  // 006D18E6 mov [esp+0x08], esp
    Push(c, c.edx);  // 006D18EA push edx
    Push(c, c.ecx);  // 006D18EB push ecx
    c.eax = c.esi + 0x20u;  // 006D18EC lea eax, [esi+0x20]
    c.ecx = c.esp;  // 006D18EF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006D18F1 mov [esp+0x10], esp
    Push(c, c.eax);  // 006D18F5 push eax
    CallAt(c, 0x0011D5E0, 0x006D18FB);  // 006D18F6 call 0x0011D5E0
    c.ecx = R32(c.esi + 0x1Cu);  // 006D18FB mov ecx, [esi+0x1C]
    c.edx = R32(c.esi + 0x18u);  // 006D18FE mov edx, [esi+0x18]
    Push(c, c.ecx);  // 006D1901 push ecx
    Push(c, c.edx);  // 006D1902 push edx
    c.eax = 0u;  // 006D1903 xor eax, eax
    c.esp = c.esp - 0xCu;  // 006D1905 sub esp, 0x0C
    c.ecx = c.esp;  // 006D1908 mov ecx, esp
    W32(c.esp + 0x34u, c.eax);  // 006D190A mov [esp+0x34], eax
    W32(c.ecx, c.eax);  // 006D190E mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 006D1910 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 006D1913 mov [ecx+0x08], eax
    c.eax = c.esi + 0xCu;  // 006D1916 lea eax, [esi+0x0C]
    W32(c.esp + 0x28u, c.esp);  // 006D1919 mov [esp+0x28], esp
    Push(c, c.eax);  // 006D191D push eax
    CallAt(c, 0x0045C270, 0x006D1923);  // 006D191E call 0x0045C270
    Push(c, c.ecx);  // 006D1923 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 006D1924 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 006D1927 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D1929 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006D192D mov [eax], ecx
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006D192F mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x006D193A);  // 006D1937 call [esi+0x04]
    c.ecx = R32(c.esp + 0x30u);  // 006D193A mov ecx, [esp+0x30]
    c.esp = c.esp + 0x24u;  // 006D193E add esp, 0x24
    W32(c.fs_base, c.ecx);  // 006D1941 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D1948 pop esi
    c.esp = c.esp + 0x14u;  // 006D1949 add esp, 0x14
    return Ret(c);  // 006D194C ret
}

// AeThreadFunctor5_ent_arrent_str_arr_i_OMAHEACH_Invoke (006D1950): calls PtrVector_Assign_PROLOGUE_45C270 (2 times), a call through [esi+0x04]; sets the level object's byte +0x40; in an SEH frame, its script strings released
void AeThreadFunctor5_ent_arrent_str_arr_i_OMAHEACH_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D1950 push 0xFFFFFFFF
    Push(c, 0x35F510u);  // 006D1952 push 0x35F510
    c.eax = R32(c.fs_base);  // 006D1957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D195D push eax
    W32(c.fs_base, c.esp);  // 006D195E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006D1965 sub esp, 0x0C
    Push(c, c.esi);  // 006D1968 push esi
    c.esi = c.ecx;  // 006D1969 mov esi, ecx
    c.eax = R32(c.esi + 0x28u);  // 006D196B mov eax, [esi+0x28]
    Push(c, c.edi);  // 006D196E push edi
    Push(c, c.eax);  // 006D196F push eax
    c.esp = c.esp - 0xCu;  // 006D1970 sub esp, 0x0C
    c.ecx = c.esp;  // 006D1973 mov ecx, esp
    c.edi = 0u;  // 006D1975 xor edi, edi
    c.edx = c.esi + 0x1Cu;  // 006D1977 lea edx, [esi+0x1C]
    W32(c.esp + 0x18u, c.esp);  // 006D197A mov [esp+0x18], esp
    Push(c, c.edx);  // 006D197E push edx
    W32(c.ecx, c.edi);  // 006D197F mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 006D1981 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 006D1984 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x006D198C);  // 006D1987 call 0x0045C270
    Push(c, c.ecx);  // 006D198C push ecx
    c.eax = c.esi + 0x18u;  // 006D198D lea eax, [esi+0x18]
    c.ecx = c.esp;  // 006D1990 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006D1992 mov [esp+0x20], esp
    Push(c, c.eax);  // 006D1996 push eax
    W32(c.esp + 0x34u, c.edi);  // 006D1997 mov [esp+0x34], edi
    CallAt(c, 0x0011D5E0, 0x006D19A0);  // 006D199B call 0x0011D5E0
    c.esp = c.esp - 0xCu;  // 006D19A0 sub esp, 0x0C
    c.ecx = c.esp;  // 006D19A3 mov ecx, esp
    c.edx = c.esi + 0xCu;  // 006D19A5 lea edx, [esi+0x0C]
    W32(c.esp + 0x30u, c.esp);  // 006D19A8 mov [esp+0x30], esp
    Push(c, c.edx);  // 006D19AC push edx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006D19AD mov byte ptr [esp+0x40], 0x01
    W32(c.ecx, c.edi);  // 006D19B2 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 006D19B4 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 006D19B7 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x006D19BF);  // 006D19BA call 0x0045C270
    Push(c, c.ecx);  // 006D19BF push ecx
    c.ecx = R32(c.esi + 0x8u);  // 006D19C0 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 006D19C3 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006D19C5 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 006D19C9 mov [eax], ecx
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006D19CB mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x006D19D6);  // 006D19D3 call [esi+0x04]
    c.ecx = R32(c.esp + 0x38u);  // 006D19D6 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x24u;  // 006D19DA add esp, 0x24
    c.edi = Pop(c);  // 006D19DD pop edi
    W32(c.fs_base, c.ecx);  // 006D19DE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D19E5 pop esi
    c.esp = c.esp + 0x18u;  // 006D19E6 add esp, 0x18
    return Ret(c);  // 006D19E9 ret
}

// Scr_StartThread_ent_arrent_str_arr_i_OMAHEACH (006D1A90): calls the script interface's ScrIface_Alloc, AeThreadFunctor5_ent_arrent_str_arr_i_OMAHEACH_Ctor, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_arrent_str_arr_i_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D1A90 push 0xFFFFFFFF
    Push(c, 0x35F3EBu);  // 006D1A92 push 0x35F3EB
    c.eax = R32(c.fs_base);  // 006D1A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D1A9D push eax
    W32(c.fs_base, c.esp);  // 006D1A9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1AA5 push ecx
    Push(c, 0x2Cu);  // 006D1AA6 push 0x2C
    CallAt(c, R32(0x922928u), 0x006D1AAE);  // 006D1AA8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D1AAE add esp, 0x04
    W32(c.esp, c.eax);  // 006D1AB1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006D1AB6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006D1ABE jz 0x006D1AE7
        c.ecx = R32(c.esp + 0x38u);  // 006D1AC0 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 006D1AC4 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 006D1AC8 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 006D1AC9 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 006D1ACD push edx
        c.edx = R32(c.esp + 0x34u);  // 006D1ACE mov edx, [esp+0x34]
        Push(c, c.ecx);  // 006D1AD2 push ecx
        Push(c, c.edx);  // 006D1AD3 push edx
        c.edx = R32(c.esp + 0x34u);  // 006D1AD4 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 006D1AD8 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 006D1ADC push ecx
        Push(c, c.edx);  // 006D1ADD push edx
        c.ecx = c.eax;  // 006D1ADE mov ecx, eax
        CallAt(c, 0x006D1710, 0x006D1AE5);  // 006D1AE0 call 0x006D1710
        goto loc_006D1AE9;  // 006D1AE5 jmp 0x006D1AE9
    }
    c.eax = 0u;  // 006D1AE7 xor eax, eax
loc_006D1AE9:
    c.ecx = R32(c.esp + 0x14u);  // 006D1AE9 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 006D1AED mov edx, [esp+0x28]
    Push(c, c.ecx);  // 006D1AF1 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006D1AF2 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006D1AF6 push eax
    c.eax = R32(c.esp + 0x28u);  // 006D1AF7 mov eax, [esp+0x28]
    Push(c, c.edx);  // 006D1AFB push edx
    c.edx = R32(c.esp + 0x24u);  // 006D1AFC mov edx, [esp+0x24]
    Push(c, c.eax);  // 006D1B00 push eax
    Push(c, c.ecx);  // 006D1B01 push ecx
    Push(c, c.edx);  // 006D1B02 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006D1B03 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x006D1B11);  // 006D1B0B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D1B11 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006D1B15 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006D1B1C add esp, 0x28
    return Ret(c);  // 006D1B1F ret
}

// BroLvl_omaheach_Level_Ctor (006D28E0): calls util_wad_Level_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE_4 (4 times), HashMap_Ctor_PROLOGUE; in an SEH frame, its script strings released
void BroLvl_omaheach_Level_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D28E0 push 0xFFFFFFFF
    Push(c, 0x35F630u);  // 006D28E2 push 0x35F630
    c.eax = R32(c.fs_base);  // 006D28E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D28ED push eax
    W32(c.fs_base, c.esp);  // 006D28EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D28F5 sub esp, 0x08
    Push(c, c.esi);  // 006D28F8 push esi
    c.esi = c.ecx;  // 006D28F9 mov esi, ecx
    Push(c, c.edi);  // 006D28FB push edi
    W32(c.esp + 0xCu, c.esi);  // 006D28FC mov [esp+0x0C], esi
    CallAt(c, 0x00465BD0, 0x006D2905);  // 006D2900 call 0x00465BD0
    W32(c.esi, 0x819A34u);  // 006D2905 mov dword ptr [esi], 0x819A34
    c.edi = 0u;  // 006D290B xor edi, edi
    W32(c.esi + 0x840u, c.edi);  // 006D290D mov [esi+0x840], edi
    c.eax = R32(0x922EC0u);  // 006D2913 mov eax, [0x00922EC0]
    W32(c.esi + 0x844u, c.eax);  // 006D2918 mov [esi+0x844], eax
    LoadSS(c, 0, R32(0x922EACu));  // 006D291E movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x848u, c.xmm[0].u[0]);  // 006D2926 movss [esi+0x848], xmm0
    W32(c.esi + 0x84Cu, c.edi);  // 006D292E mov [esi+0x84C], edi
    c.ecx = R32(0x922EC0u);  // 006D2934 mov ecx, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 006D293A lea edx, [esp+0x0B]
    W32(c.esi + 0x850u, c.ecx);  // 006D293E mov [esi+0x850], ecx
    Push(c, c.edx);  // 006D2944 push edx
    c.eax = c.esp + 0xFu;  // 006D2945 lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x858u;  // 006D2949 lea ecx, [esi+0x858]
    Push(c, c.eax);  // 006D294F push eax
    W32(c.esp + 0x20u, c.edi);  // 006D2950 mov [esp+0x20], edi
    W32(c.esi + 0x854u, c.edi);  // 006D2954 mov [esi+0x854], edi
    CallAt(c, 0x0045FA30, 0x006D295F);  // 006D295A call 0x0045FA30
    c.ecx = R32(0x922EC0u);  // 006D295F mov ecx, [0x00922EC0]
    W32(c.esi + 0x880u, c.ecx);  // 006D2965 mov [esi+0x880], ecx
    W32(c.esi + 0x884u, c.edi);  // 006D296B mov [esi+0x884], edi
    W32(c.esi + 0x888u, c.edi);  // 006D2971 mov [esi+0x888], edi
    W32(c.esi + 0x88Cu, c.edi);  // 006D2977 mov [esi+0x88C], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006D297D mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x890u, uint8_t((c.edx & 0xFF)));  // 006D2983 mov byte ptr [esi+0x890], dl
    W32(c.esi + 0x894u, c.edi);  // 006D2989 mov [esi+0x894], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006D298F mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x898u, uint8_t((c.eax & 0xFF)));  // 006D2994 mov byte ptr [esi+0x898], al
    c.ecx = R32(0x922EC0u);  // 006D299A mov ecx, [0x00922EC0]
    W32(c.esi + 0x89Cu, c.ecx);  // 006D29A0 mov [esi+0x89C], ecx
    W32(c.esi + 0x8A0u, c.edi);  // 006D29A6 mov [esi+0x8A0], edi
    W32(c.esi + 0x8A4u, c.edi);  // 006D29AC mov [esi+0x8A4], edi
    W32(c.esi + 0x8A8u, c.edi);  // 006D29B2 mov [esi+0x8A8], edi
    W32(c.esi + 0x8ACu, c.edi);  // 006D29B8 mov [esi+0x8AC], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006D29BE mov dl, byte ptr [0x00922ED0]
    Push(c, c.edi);  // 006D29C4 push edi
    c.ecx = c.esi + 0x8B4u;  // 006D29C5 lea ecx, [esi+0x8B4]
    W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 006D29CB mov byte ptr [esp+0x1C], 0x03
    W8(c.esi + 0x8B0u, uint8_t((c.edx & 0xFF)));  // 006D29D0 mov byte ptr [esi+0x8B0], dl
    CallAt(c, 0x0011D5D0, 0x006D29DB);  // 006D29D6 call 0x0011D5D0
    W32(c.esi + 0x8B8u, c.edi);  // 006D29DB mov [esi+0x8B8], edi
    W32(c.esi + 0x8BCu, c.edi);  // 006D29E1 mov [esi+0x8BC], edi
    W32(c.esi + 0x8C4u, c.edi);  // 006D29E7 mov [esi+0x8C4], edi
    W32(c.esi + 0x8C8u, c.edi);  // 006D29ED mov [esi+0x8C8], edi
    W32(c.esi + 0x8CCu, c.edi);  // 006D29F3 mov [esi+0x8CC], edi
    W32(c.esi + 0x8D0u, c.edi);  // 006D29F9 mov [esi+0x8D0], edi
    W32(c.esi + 0x8D4u, c.edi);  // 006D29FF mov [esi+0x8D4], edi
    W32(c.esi + 0x8D8u, c.edi);  // 006D2A05 mov [esi+0x8D8], edi
    c.eax = c.esp + 0xBu;  // 006D2A0B lea eax, [esp+0x0B]
    Push(c, c.eax);  // 006D2A0F push eax
    c.edx = c.esp + 0xFu;  // 006D2A10 lea edx, [esp+0x0F]
    c.ecx = c.esi + 0x8DCu;  // 006D2A14 lea ecx, [esi+0x8DC]
    Push(c, c.edx);  // 006D2A1A push edx
    W8(c.esp + 0x20u, uint8_t(0x6u));  // 006D2A1B mov byte ptr [esp+0x20], 0x06
    CallAt(c, 0x0045FA30, 0x006D2A25);  // 006D2A20 call 0x0045FA30
    Push(c, c.edi);  // 006D2A25 push edi
    c.ecx = c.esi + 0x904u;  // 006D2A26 lea ecx, [esi+0x904]
    W8(c.esp + 0x1Cu, uint8_t(0x7u));  // 006D2A2C mov byte ptr [esp+0x1C], 0x07
    CallAt(c, 0x0011D5D0, 0x006D2A36);  // 006D2A31 call 0x0011D5D0
    Push(c, c.edi);  // 006D2A36 push edi
    c.ecx = c.esi + 0x908u;  // 006D2A37 lea ecx, [esi+0x908]
    W8(c.esp + 0x1Cu, uint8_t(0x8u));  // 006D2A3D mov byte ptr [esp+0x1C], 0x08
    CallAt(c, 0x0011D5D0, 0x006D2A47);  // 006D2A42 call 0x0011D5D0
    c.eax = R32(0x922EC0u);  // 006D2A47 mov eax, [0x00922EC0]
    W8(c.esp + 0x18u, uint8_t(0x9u));  // 006D2A4C mov byte ptr [esp+0x18], 0x09
    W32(c.esi + 0x90Cu, c.eax);  // 006D2A51 mov [esi+0x90C], eax
    c.edx = c.esp + 0xBu;  // 006D2A57 lea edx, [esp+0x0B]
    Push(c, c.edx);  // 006D2A5B push edx
    c.eax = c.esp + 0xFu;  // 006D2A5C lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x910u;  // 006D2A60 lea ecx, [esi+0x910]
    Push(c, c.eax);  // 006D2A66 push eax
    CallAt(c, 0x0045FA30, 0x006D2A6C);  // 006D2A67 call 0x0045FA30
    c.edx = c.esp + 0xBu;  // 006D2A6C lea edx, [esp+0x0B]
    Push(c, c.edx);  // 006D2A70 push edx
    c.eax = c.esp + 0xFu;  // 006D2A71 lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x938u;  // 006D2A75 lea ecx, [esi+0x938]
    Push(c, c.eax);  // 006D2A7B push eax
    W8(c.esp + 0x20u, uint8_t(0xAu));  // 006D2A7C mov byte ptr [esp+0x20], 0x0A
    CallAt(c, 0x0045FA30, 0x006D2A86);  // 006D2A81 call 0x0045FA30
    c.ecx = R32(0x922EC0u);  // 006D2A86 mov ecx, [0x00922EC0]
    W32(c.esi + 0x960u, c.ecx);  // 006D2A8C mov [esi+0x960], ecx
    c.edx = R32(0x922EC0u);  // 006D2A92 mov edx, [0x00922EC0]
    W32(c.esi + 0x964u, c.edx);  // 006D2A98 mov [esi+0x964], edx
    W32(c.esi + 0x968u, c.edi);  // 006D2A9E mov [esi+0x968], edi
    c.eax = R32(0x922EC0u);  // 006D2AA4 mov eax, [0x00922EC0]
    W32(c.esi + 0x96Cu, c.eax);  // 006D2AA9 mov [esi+0x96C], eax
    c.ecx = R32(0x922EC0u);  // 006D2AAF mov ecx, [0x00922EC0]
    W32(c.esi + 0x970u, c.ecx);  // 006D2AB5 mov [esi+0x970], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006D2ABB mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x974u, uint8_t((c.edx & 0xFF)));  // 006D2AC1 mov byte ptr [esi+0x974], dl
    W32(c.esi + 0x978u, c.edi);  // 006D2AC7 mov [esi+0x978], edi
    W32(c.esi + 0x97Cu, c.edi);  // 006D2ACD mov [esi+0x97C], edi
    W32(c.esi + 0x980u, c.edi);  // 006D2AD3 mov [esi+0x980], edi
    c.eax = c.esp + 0xBu;  // 006D2AD9 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 006D2ADD push eax
    c.ecx = c.esp + 0xFu;  // 006D2ADE lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 006D2AE2 push ecx
    c.ecx = c.esi + 0x984u;  // 006D2AE3 lea ecx, [esi+0x984]
    W8(c.esp + 0x20u, uint8_t(0xCu));  // 006D2AE9 mov byte ptr [esp+0x20], 0x0C
    CallAt(c, 0x0045F8B0, 0x006D2AF3);  // 006D2AEE call 0x0045F8B0
    W32(c.esi + 0x9ACu, c.edi);  // 006D2AF3 mov [esi+0x9AC], edi
    W32(c.esi + 0x9B0u, c.edi);  // 006D2AF9 mov [esi+0x9B0], edi
    W32(c.esi + 0x9B4u, c.edi);  // 006D2AFF mov [esi+0x9B4], edi
    W32(c.esi + 0x9B8u, c.edi);  // 006D2B05 mov [esi+0x9B8], edi
    c.edx = R32(0x922EC0u);  // 006D2B0B mov edx, [0x00922EC0]
    W32(c.esi + 0x9BCu, c.edx);  // 006D2B11 mov [esi+0x9BC], edx
    c.eax = R32(0x922EC0u);  // 006D2B17 mov eax, [0x00922EC0]
    W32(c.esi + 0x9C0u, c.eax);  // 006D2B1C mov [esi+0x9C0], eax
    c.ecx = R32(0x922EC0u);  // 006D2B22 mov ecx, [0x00922EC0]
    W32(c.esi + 0x9C4u, c.ecx);  // 006D2B28 mov [esi+0x9C4], ecx
    W32(c.esi + 0x9C8u, c.edi);  // 006D2B2E mov [esi+0x9C8], edi
    W32(c.esi + 0x9CCu, c.edi);  // 006D2B34 mov [esi+0x9CC], edi
    W32(c.esi + 0x9D0u, c.edi);  // 006D2B3A mov [esi+0x9D0], edi
    W32(c.esi + 0x9D4u, c.edi);  // 006D2B40 mov [esi+0x9D4], edi
    W32(c.esi + 0x9D8u, c.edi);  // 006D2B46 mov [esi+0x9D8], edi
    W32(c.esi + 0x9DCu, c.edi);  // 006D2B4C mov [esi+0x9DC], edi
    W32(c.esi + 0x9E0u, c.edi);  // 006D2B52 mov [esi+0x9E0], edi
    c.edx = R32(0x922EC0u);  // 006D2B58 mov edx, [0x00922EC0]
    W32(c.esi + 0x9E4u, c.edx);  // 006D2B5E mov [esi+0x9E4], edx
    W32(c.esi + 0x9E8u, c.edi);  // 006D2B64 mov [esi+0x9E8], edi
    c.eax = R32(0x922EC0u);  // 006D2B6A mov eax, [0x00922EC0]
    W32(c.esi + 0x9ECu, c.eax);  // 006D2B6F mov [esi+0x9EC], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006D2B75 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x9F0u, uint8_t((c.ecx & 0xFF)));  // 006D2B7B mov byte ptr [esi+0x9F0], cl
    c.edx = R32(0x922EC0u);  // 006D2B81 mov edx, [0x00922EC0]
    W32(c.esi + 0x9F4u, c.edx);  // 006D2B87 mov [esi+0x9F4], edx
    W32(c.esi + 0x9F8u, c.edi);  // 006D2B8D mov [esi+0x9F8], edi
    W32(c.esi + 0x9FCu, c.edi);  // 006D2B93 mov [esi+0x9FC], edi
    W32(c.esi + 0xA00u, c.edi);  // 006D2B99 mov [esi+0xA00], edi
    W32(c.esi + 0xA04u, c.edi);  // 006D2B9F mov [esi+0xA04], edi
    W32(c.esi + 0xA08u, c.edi);  // 006D2BA5 mov [esi+0xA08], edi
    W32(c.esi + 0xA0Cu, c.edi);  // 006D2BAB mov [esi+0xA0C], edi
    W32(c.esi + 0xA10u, c.edi);  // 006D2BB1 mov [esi+0xA10], edi
    c.eax = R32(0x922EC0u);  // 006D2BB7 mov eax, [0x00922EC0]
    W32(c.esi + 0xA14u, c.eax);  // 006D2BBC mov [esi+0xA14], eax
    c.ecx = R32(0x922EC0u);  // 006D2BC2 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA18u, c.ecx);  // 006D2BC8 mov [esi+0xA18], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006D2BCE mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0xA1Cu, uint8_t((c.edx & 0xFF)));  // 006D2BD4 mov byte ptr [esi+0xA1C], dl
    c.eax = R32(0x922EC0u);  // 006D2BDA mov eax, [0x00922EC0]
    W32(c.esi + 0xA28u, c.eax);  // 006D2BDF mov [esi+0xA28], eax
    c.ecx = R32(0x922EC0u);  // 006D2BE5 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA2Cu, c.ecx);  // 006D2BEB mov [esi+0xA2C], ecx
    c.edx = R32(0x922EC0u);  // 006D2BF1 mov edx, [0x00922EC0]
    W32(c.esi + 0xA30u, c.edx);  // 006D2BF7 mov [esi+0xA30], edx
    W32(c.esi + 0xA34u, c.edi);  // 006D2BFD mov [esi+0xA34], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006D2C03 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xA38u, uint8_t((c.eax & 0xFF)));  // 006D2C08 mov byte ptr [esi+0xA38], al
    W32(c.esi + 0xA3Cu, c.edi);  // 006D2C0E mov [esi+0xA3C], edi
    W32(c.esi + 0xA40u, c.edi);  // 006D2C14 mov [esi+0xA40], edi
    W32(c.esi + 0xA44u, c.edi);  // 006D2C1A mov [esi+0xA44], edi
    W32(c.esi + 0xA48u, c.edi);  // 006D2C20 mov [esi+0xA48], edi
    W32(c.esi + 0xA4Cu, c.edi);  // 006D2C26 mov [esi+0xA4C], edi
    W32(c.esi + 0xA50u, c.edi);  // 006D2C2C mov [esi+0xA50], edi
    c.ecx = R32(0x922EC0u);  // 006D2C32 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA54u, c.ecx);  // 006D2C38 mov [esi+0xA54], ecx
    W32(c.esi + 0xA58u, c.edi);  // 006D2C3E mov [esi+0xA58], edi
    W32(c.esi + 0xA5Cu, c.edi);  // 006D2C44 mov [esi+0xA5C], edi
    W32(c.esi + 0xA60u, c.edi);  // 006D2C4A mov [esi+0xA60], edi
    W32(c.esi + 0xA64u, c.edi);  // 006D2C50 mov [esi+0xA64], edi
    W32(c.esi + 0xA68u, c.edi);  // 006D2C56 mov [esi+0xA68], edi
    W32(c.esi + 0xA6Cu, c.edi);  // 006D2C5C mov [esi+0xA6C], edi
    W32(c.esi + 0xA70u, c.edi);  // 006D2C62 mov [esi+0xA70], edi
    c.edx = R32(0x922EC0u);  // 006D2C68 mov edx, [0x00922EC0]
    W32(c.esi + 0xA74u, c.edx);  // 006D2C6E mov [esi+0xA74], edx
    c.eax = R32(0x922EC0u);  // 006D2C74 mov eax, [0x00922EC0]
    W32(c.esi + 0xA78u, c.eax);  // 006D2C79 mov [esi+0xA78], eax
    W32(c.esi + 0xA7Cu, c.edi);  // 006D2C7F mov [esi+0xA7C], edi
    c.ecx = R32(0x922EC0u);  // 006D2C85 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA80u, c.ecx);  // 006D2C8B mov [esi+0xA80], ecx
    c.ecx = R32(c.esp + 0x10u);  // 006D2C91 mov ecx, [esp+0x10]
    c.eax = c.eax | 0xFFFFFFFFu;  // 006D2C95 or eax, 0xFFFFFFFF
    W32(c.esi + 0xA84u, c.eax);  // 006D2C98 mov [esi+0xA84], eax
    W32(c.esi + 0xA88u, c.eax);  // 006D2C9E mov [esi+0xA88], eax
    W32(c.esi + 0xA8Cu, c.edi);  // 006D2CA4 mov [esi+0xA8C], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006D2CAA mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0xA90u, uint8_t((c.edx & 0xFF)));  // 006D2CB0 mov byte ptr [esi+0xA90], dl
    W32(c.esi + 0xA94u, c.edi);  // 006D2CB6 mov [esi+0xA94], edi
    W32(c.esi + 0xA98u, c.edi);  // 006D2CBC mov [esi+0xA98], edi
    W32(c.esi + 0xA9Cu, c.edi);  // 006D2CC2 mov [esi+0xA9C], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006D2CC8 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xAA0u, uint8_t((c.eax & 0xFF)));  // 006D2CCD mov byte ptr [esi+0xAA0], al
    c.edi = Pop(c);  // 006D2CD3 pop edi
    c.eax = c.esi;  // 006D2CD4 mov eax, esi
    c.esi = Pop(c);  // 006D2CD6 pop esi
    W32(c.fs_base, c.ecx);  // 006D2CD7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006D2CDE add esp, 0x14
    return Ret(c);  // 006D2CE1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00692440) { decomp::BroLvl_omaheach_ReleaseStringArgs3(ctx); }
DECOMP_FUNC(006924A0) { decomp::BroLvl_omaheach_ReleaseStringArgs3B(ctx); }
DECOMP_FUNC(00692500) { decomp::BroLvl_omaheach_ReleaseStringArgs2(ctx); }
DECOMP_FUNC(00692550) { decomp::BroLvl_omaheach_ReleaseStringArg(ctx); }
DECOMP_FUNC(00692570) { decomp::BroLvl_omaheach_ReleaseStringArgs2B(ctx); }
DECOMP_FUNC(006925D0) { decomp::BroLvl_omaheach_CopyLevelWordA7C(ctx); }
DECOMP_FUNC(00692A50) { decomp::BroLvl_omaha_beach_BunkerRubble(ctx); }
DECOMP_FUNC(00693010) { decomp::LevelScript_omaha_beach_AnimHandles_omaha_boat_drones(ctx); }
DECOMP_FUNC(00693230) { decomp::BroLvl_omaheach_SetStatic8CAA6C(ctx); }
DECOMP_FUNC(006936D0) { decomp::LevelScript_omaha_beach_AnimHandles_omaha_depot_bunkers(ctx); }
DECOMP_FUNC(00693A70) { decomp::LevelScript_omaha_beach_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(00693BF0) { decomp::LevelScript_omaha_beach_AnimHandle_Lookup(ctx); }
DECOMP_FUNC(00693D50) { decomp::BroLvl_omaheach_IsLevelAnimTreeName(ctx); }
DECOMP_FUNC(006941A0) { decomp::BroLvl_omaheach_MusicPlayInland(ctx); }
DECOMP_FUNC(00694220) { decomp::BroLvl_omaheach_MusicPlayInt1(ctx); }
DECOMP_FUNC(00694320) { decomp::BroLvl_omaheach_ClearEntFlag400(ctx); }
DECOMP_FUNC(00694BC0) { decomp::BroLvl_omaheach_SetLevelWord844(ctx); }
DECOMP_FUNC(00695B40) { decomp::BroLvl_omaheach_SetGoalNodeByTargetname(ctx); }
DECOMP_FUNC(00695C80) { decomp::BroLvl_omaheach_GetEndFlak(ctx); }
DECOMP_FUNC(006964D0) { decomp::BroLvl_omaheach_SpawnOriginSound(ctx); }
DECOMP_FUNC(006965B0) { decomp::BroLvl_omaheach_FreeLevelSound(ctx); }
DECOMP_FUNC(006971B0) { decomp::BroLvl_omaheach_SetOceanWavesA(ctx); }
DECOMP_FUNC(00697700) { decomp::BroLvl_omaheach_Call2FE3B0ByName(ctx); }
DECOMP_FUNC(00697900) { decomp::BroLvl_omaha_beach_BunkerExplosions_2(ctx); }
DECOMP_FUNC(00697F00) { decomp::BroLvl_omaheach_FlakFireAtPlayerCheck(ctx); }
DECOMP_FUNC(00698850) { decomp::Bro_omaha_depot__StaircaseGuyLowDeath(ctx); }
DECOMP_FUNC(00698E60) { decomp::Bro_omaha_depot__EndBuilding_1_TrenchSquad(ctx); }
DECOMP_FUNC(006994A0) { decomp::BroLvl_omaheach_SetOceanWavesB(ctx); }
DECOMP_FUNC(00699820) { decomp::BroLvl_omaheach_DestroyLevelHud(ctx); }
DECOMP_FUNC(00699EE0) { decomp::BroLvl_omaheach_LocationalTraceSurface(ctx); }
DECOMP_FUNC(00699FD0) { decomp::BroLvl_omaha_beach_BeachShrimpL(ctx); }
DECOMP_FUNC(0069A2B0) { decomp::BroLvl_omaha_beach_ConcreteChunks(ctx); }
DECOMP_FUNC(0069CD40) { decomp::BroScr_PlayShellExploSound_OMAHEACH(ctx); }
DECOMP_FUNC(0069E260) { decomp::BroLvl_omaha_beach_BeachScaredDude(ctx); }
DECOMP_FUNC(0069E4A0) { decomp::BroLvl_omaha_beach_BeachWounded(ctx); }
DECOMP_FUNC(006A1380) { decomp::Bro_omaha_beach__MortarPain_1(ctx); }
DECOMP_FUNC(006A1550) { decomp::Bro_omaha_beach__MortarPain_2(ctx); }
DECOMP_FUNC(006A1720) { decomp::Bro_omaha_beach__MortarPain_3(ctx); }
DECOMP_FUNC(006A18F0) { decomp::BroLvl_omaha_beach_BunkerCourtSpawner(ctx); }
DECOMP_FUNC(006A2870) { decomp::BroLvl_omaheach_AxisDamageAll(ctx); }
DECOMP_FUNC(006A28ED) { decomp::BroLvl_omaheach_AxisDamageAllLoop(ctx); }
DECOMP_FUNC(006A2BE0) { decomp::BroLvl_omaheach_GuardsThreads(ctx); }
DECOMP_FUNC(006A6D4D) { decomp::BroLvl_omaheach_ReleaseAndFreeTail(ctx); }
DECOMP_FUNC(006AA0C0) { decomp::BroLvl_omaheach_SetObjectiveOrigin(ctx); }
DECOMP_FUNC(006AAC7D) { decomp::BroLvl_omaheach_PanzerActorsLoop(ctx); }
DECOMP_FUNC(006AADBD) { decomp::BroLvl_omaheach_AliveLoop(ctx); }
DECOMP_FUNC(006AFAE0) { decomp::BroLvl_omaheach_DeleteEntArray(ctx); }
DECOMP_FUNC(006AFB80) { decomp::BroLvl_omaha_beach_WarehouseCamActors(ctx); }
DECOMP_FUNC(006B05F0) { decomp::BroLvl_omaha_beach_FinalBunkerExplode(ctx); }
DECOMP_FUNC(006B0C20) { decomp::BroLvl_omaheach_EntVecThreads(ctx); }
DECOMP_FUNC(006B1F10) { decomp::BroLvl_omaheach_BunkersWave1Threads(ctx); }
DECOMP_FUNC(006B4490) { decomp::BroLvl_omaheach_DeleteBunkers(ctx); }
DECOMP_FUNC(006B45F0) { decomp::BroLvl_omaha_beach_DeleteMidDepot(ctx); }
DECOMP_FUNC(006B4810) { decomp::BroLvl_omaha_beach_DeleteEndDepot(ctx); }
DECOMP_FUNC(006B6E40) { decomp::BroLvl_omaheach_Start_beach_Event10RadioCall_Etc(ctx); }
DECOMP_FUNC(006B6F50) { decomp::BroLvl_omaheach_BeachDrone0Threads(ctx); }
DECOMP_FUNC(006B7D70) { decomp::BroLvl_omaha_beach_DepotDrones(ctx); }
DECOMP_FUNC(006B7F6D) { decomp::BroLvl_omaheach_KeyArrayThreadsTail(ctx); }
DECOMP_FUNC(006B8000) { decomp::BroLvl_omaheach_SetupTargetChain(ctx); }
DECOMP_FUNC(006BA6A0) { decomp::BroLvl_omaheach_SpawnScriptModel(ctx); }
DECOMP_FUNC(006BA910) { decomp::Scr_StartThread_ent_OMAHEACH(ctx); }
DECOMP_FUNC(006BAFD0) { decomp::BroLvl_omaheach_Building1SquadThreads(ctx); }
DECOMP_FUNC(006BDED0) { decomp::BroLvl_omaheach_ShowFireUseHints(ctx); }
DECOMP_FUNC(006C07A0) { decomp::BroLvl_omaheach_FireReadyZoneThread(ctx); }
DECOMP_FUNC(006C1240) { decomp::BroLvl_omaheach_KeyArrayAliveCheck(ctx); }
DECOMP_FUNC(006C126D) { decomp::BroLvl_omaheach_KeyArrayAliveCheckTail(ctx); }
DECOMP_FUNC(006C2090) { decomp::BroLvl_omaha_beach_DepotGunCrew(ctx); }
DECOMP_FUNC(006C3800) { decomp::BroLvl_omaheach_ArrayThreadsStrStr(ctx); }
DECOMP_FUNC(006C5210) { decomp::BroLvl_omaheach_Start_beach_Event8aHedgerowSeparation_Etc(ctx); }
DECOMP_FUNC(006C5EE0) { decomp::BroLvl_omaha_beach_InitDialogueHawkins(ctx); }
DECOMP_FUNC(006C6260) { decomp::BroLvl_omaha_beach_InitDialogueBloomfield(ctx); }
DECOMP_FUNC(006C6390) { decomp::BroLvl_omaha_beach_SetupDrones(ctx); }
DECOMP_FUNC(006C8B50) { decomp::BroLvl_omaheach_RegisterAnimSet(ctx); }
DECOMP_FUNC(006CA110) { decomp::BroLvl_omaha_beach_InitDialogueEvent1(ctx); }
DECOMP_FUNC(006CA330) { decomp::BroLvl_omaheach_SetLevelTexts(ctx); }
DECOMP_FUNC(006CC3E0) { decomp::BroLvl_omaheach_MortarPitHints(ctx); }
DECOMP_FUNC(006CF950) { decomp::BroLvl_omaheach_Event1Threads(ctx); }
DECOMP_FUNC(006D03A0) { decomp::LevelScript_omaha_beach_Main(ctx); }
DECOMP_FUNC(006D08D0) { decomp::AeThreadFunctor5_ent_str_hash_b_f_OMAHEACH_Ctor(ctx); }
DECOMP_FUNC(006D0950) { decomp::AeThreadFunctor5_ent_str_hash_b_f_Invoke_OMAHEACH(ctx); }
DECOMP_FUNC(006D0990) { decomp::AeThreadFunctor4_ent_str_hash_b_OMAHEACH_Ctor(ctx); }
DECOMP_FUNC(006D0A00) { decomp::AeThreadFunctor4_ent_str_hash_b_Invoke_OMAHEACH(ctx); }
DECOMP_FUNC(006D0B10) { decomp::AeThreadFunctor6_ent_vec_str_vec_str_str_OMAHEACH_Ctor(ctx); }
DECOMP_FUNC(006D0BC0) { decomp::AeThreadFunctor6_ent_vec_str_vec_str_str_OMAHEACH_Invoke(ctx); }
DECOMP_FUNC(006D0CF0) { decomp::AeThreadFunctor3_ent_str_ent_Invoke_OMAHEACH(ctx); }
DECOMP_FUNC(006D0D30) { decomp::AeThreadFunctor5_ent_f_f_str_hash_OMAHEACH_Ctor(ctx); }
DECOMP_FUNC(006D0DB0) { decomp::AeThreadFunctor5_ent_f_f_str_hash_Invoke_OMAHEACH(ctx); }
DECOMP_FUNC(006D0DF0) { decomp::AeThreadFunctor4_ent_vec_str_vec_OMAHEACH_Ctor(ctx); }
DECOMP_FUNC(006D0E80) { decomp::AeThreadFunctor4_ent_vec_str_vec_Invoke_OMAHEACH(ctx); }
DECOMP_FUNC(006D11B0) { decomp::Scr_StartThread_ent_vec_str_vec_str_str_OMAHEACH(ctx); }
DECOMP_FUNC(006D1530) { decomp::AeThreadFunctor6_ent_vec_str_vec_str_str_OMAHEACH_Dtor(ctx); }
DECOMP_FUNC(006D1670) { decomp::AeThreadFunctor7_ent_arrent_f_f_str_hash_ent_OMAHEACH_Ctor(ctx); }
DECOMP_FUNC(006D1710) { decomp::AeThreadFunctor5_ent_arrent_str_arr_i_OMAHEACH_Ctor(ctx); }
DECOMP_FUNC(006D18C0) { decomp::AeThreadFunctor7_ent_arrent_f_f_str_hash_ent_OMAHEACH_Invoke(ctx); }
DECOMP_FUNC(006D1950) { decomp::AeThreadFunctor5_ent_arrent_str_arr_i_OMAHEACH_Invoke(ctx); }
DECOMP_FUNC(006D1A90) { decomp::Scr_StartThread_ent_arrent_str_arr_i_OMAHEACH(ctx); }
DECOMP_FUNC(006D28E0) { decomp::BroLvl_omaheach_Level_Ctor(ctx); }
