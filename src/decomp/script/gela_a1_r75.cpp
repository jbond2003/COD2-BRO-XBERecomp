// script / GELA mission section, agent 1 round 75: gela level script functions (one per code shape; the functions of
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

// BroLvl_gela_WaitLoop_5BB0F0 (005BB0F0): a piece of FUN_005baf20 (+0x1D0); the texts stop searchlights; calls Scr_EndOnString, Scr_Wait; the script interface's 0x92222C, 0x922230, 0x9227A8; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitLoop_5BB0F0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921EBCu);  // 005BB0F0 mov eax, [0x00921EBC]
    c.esp = c.esp - 0x18u;  // 005BB0F5 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 005BB0FA push esi
    Push(c, c.edi);  // 005BB0FB push edi
    if (ua != 0) {  // 005BB0FC jz 0x005BB103
        c.ecx = c.eax + 0x4u;  // 005BB0FE lea ecx, [eax+0x04]
        goto loc_005BB105;  // 005BB101 jmp 0x005BB105
    }
    c.ecx = 0u;  // 005BB103 xor ecx, ecx
loc_005BB105:
    Push(c, 0x808AF4u);  // 005BB105 push 0x808AF4
    Push(c, c.ecx);  // 005BB10A push ecx
    c.ecx = R32(c.ecx);  // 005BB10B mov ecx, [ecx]
    c.eax = c.esp;  // 005BB10D mov eax, esp
    W32(c.eax, c.ecx);  // 005BB10F mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005BB116);  // 005BB111 call 0x0011D930
    Push(c, 0x2u);  // 005BB116 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005BB11E);  // 005BB118 call [0x0092222C]
    Push(c, 0x40400000u);  // 005BB11E push 0x40400000
    c.esi = c.eax;  // 005BB123 mov esi, eax
    CallAt(c, R32(0x922230u), 0x005BB12B);  // 005BB125 call [0x00922230]
    FstpF(c, c.esp + 0xCu);  // 005BB12B fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 005BB12F add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x005BB137);  // 005BB132 call 0x0011E4F0
    c.edi = R32(c.esp + 0x28u);  // 005BB137 mov edi, [esp+0x28]
loc_005BB13B:
    c.xmm[0] = X86Xmm{};  // 005BB13B xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 005BB13E add esp, 0x04
    ua = c.esi;
    Push(c, 0x40400000u);  // 005BB143 push 0x40400000
    Push(c, 0x40400000u);  // 005BB148 push 0x40400000
    Push(c, 0x41000000u);  // 005BB14D push 0x41000000
    if (ua == 0) {  // 005BB152 jnz 0x005BB18E
        c.edx = c.esp + 0x14u;  // 005BB154 lea edx, [esp+0x14]
        Push(c, c.edx);  // 005BB158 push edx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005BB159 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005BB15F movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x808AF0u));  // 005BB165 movss xmm0, dword ptr [0x00808AF0]
        Push(c, c.edi);  // 005BB16D push edi
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BB16E movss [esp+0x24], xmm0
        CallAt(c, R32(0x9227A8u), 0x005BB17A);  // 005BB174 call [0x009227A8]
        c.esp = c.esp + 0x14u;  // 005BB17A add esp, 0x14
        Push(c, 0x41040000u);  // 005BB17D push 0x41040000
        c.esi = 0x1u;  // 005BB182 mov esi, 0x01
        CallAt(c, 0x0011E4F0, 0x005BB18C);  // 005BB187 call 0x0011E4F0
        goto loc_005BB13B;  // 005BB18C jmp 0x005BB13B
    }
    c.eax = c.esp + 0x20u;  // 005BB18E lea eax, [esp+0x20]
    Push(c, c.eax);  // 005BB192 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BB193 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005BB199 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83F09Cu));  // 005BB19F movss xmm0, dword ptr [0x0083F09C]
    Push(c, c.edi);  // 005BB1A7 push edi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BB1A8 movss [esp+0x30], xmm0
    CallAt(c, R32(0x9227A8u), 0x005BB1B4);  // 005BB1AE call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 005BB1B4 add esp, 0x14
    Push(c, 0x41040000u);  // 005BB1B7 push 0x41040000
    c.esi = 0u;  // 005BB1BC xor esi, esi
    CallAt(c, 0x0011E4F0, 0x005BB1C3);  // 005BB1BE call 0x0011E4F0
    goto loc_005BB13B;  // 005BB1C3 jmp 0x005BB13B
}

// BroLvl_gela_Wait_5BE1F0 (005BE1F0): the texts 600, trig_evnt06_start; calls ScriptString_FromText, BroLvl_gela_SetFriendlyChain, Scr_Wait, ScriptString_Release; the script interface's 0x9221A4, 0x9221C4; an SEH frame
void BroLvl_gela_Wait_5BE1F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BE1F0 push 0xFFFFFFFF
    Push(c, 0x34EFA3u);  // 005BE1F2 push 0x34EFA3
    c.eax = R32(c.fs_base);  // 005BE1F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BE1FD push eax
    W32(c.fs_base, c.esp);  // 005BE1FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BE205 sub esp, 0x08
    Push(c, c.ecx);  // 005BE208 push ecx
    c.ecx = c.esp;  // 005BE209 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005BE20B mov [esp+0x08], esp
    Push(c, 0x804F64u);  // 005BE20F push 0x804F64
    CallAt(c, 0x0011EB50, 0x005BE219);  // 005BE214 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005BE21E);  // 005BE219 call 0x005BD570
    Push(c, 0x3F800000u);  // 005BE21E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005BE228);  // 005BE223 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005BE228 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005BE22D add esp, 0x08
    if (c.eax != 0) {  // 005BE232 jz 0x005BE239
        c.eax = c.eax + 0x4u;  // 005BE234 add eax, 0x04
        goto loc_005BE23B;  // 005BE237 jmp 0x005BE23B
    }
    c.eax = 0u;  // 005BE239 xor eax, eax
loc_005BE23B:
    c.eax = R32(c.eax);  // 005BE23B mov eax, [eax]
    Push(c, 0x1BAECF5Au);  // 005BE23D push 0x1BAECF5A
    Push(c, c.eax);  // 005BE242 push eax
    CallAt(c, R32(0x9221A4u), 0x005BE249);  // 005BE243 call [0x009221A4]
    Push(c, 0x3F800000u);  // 005BE249 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005BE253);  // 005BE24E call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005BE253 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005BE258 add esp, 0x0C
    Push(c, 0x808CE8u);  // 005BE25B push 0x808CE8
    c.ecx = c.esp + 0x4u;  // 005BE260 lea ecx, [esp+0x04]
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 005BE264 mov byte ptr [eax+0x260], 0x00
    CallAt(c, 0x0011EB50, 0x005BE270);  // 005BE26B call 0x0011EB50
    Push(c, 0x0u);  // 005BE270 push 0x00
    Push(c, 0x0u);  // 005BE272 push 0x00
    Push(c, 0x0u);  // 005BE274 push 0x00
    c.ecx = c.esp + 0xCu;  // 005BE276 lea ecx, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 005BE27A push 0xD786B4C
    Push(c, c.ecx);  // 005BE27F push ecx
    W32(c.esp + 0x24u, 0x0u);  // 005BE280 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x005BE28E);  // 005BE288 call [0x009221C4]
    Push(c, 0xE2A210CFu);  // 005BE28E push 0xE2A210CF
    Push(c, c.eax);  // 005BE293 push eax
    CallAt(c, R32(0x9221A4u), 0x005BE29A);  // 005BE294 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 005BE29A add esp, 0x1C
    c.ecx = c.esp;  // 005BE29D lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BE2A0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BE2AD);  // 005BE2A8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005BE2AD mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005BE2B1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005BE2B8 add esp, 0x14
    return Ret(c);  // 005BE2BB ret
}

// BroLvl_gela_FarCruiser_WaitLoop_5BE504 (005BE504): a piece of BroLvl_gela_FarCruiser (+0x164); the texts mf_star_10_30_w; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922238, 0x9221DC; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_FarCruiser_WaitLoop_5BE504(X86Context& c) {
    c.esp = c.esp;  // 005BE504 lea esp, [esp]
    goto loc_005BE510;  // 005BE50B jmp 0x005BE510
loc_005BE510:
    Push(c, 0x40A00000u);  // 005BE510 push 0x40A00000
    Push(c, 0x3FC00000u);  // 005BE515 push 0x3FC00000
    CallAt(c, R32(0x922238u), 0x005BE520);  // 005BE51A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005BE520 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005BE524 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005BE52C);  // 005BE527 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE52C add esp, 0x04
    Push(c, 0x808CD8u);  // 005BE52F push 0x808CD8
    c.ecx = c.esp + 0xCu;  // 005BE534 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BE53D);  // 005BE538 call 0x0011EB50
    Push(c, 0x0u);  // 005BE53D push 0x00
    Push(c, 0x0u);  // 005BE53F push 0x00
    Push(c, 0x0u);  // 005BE541 push 0x00
    c.eax = c.esp + 0x14u;  // 005BE543 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005BE547 push eax
    Push(c, c.esi);  // 005BE548 push esi
    W32(c.esp + 0x30u, 0x0u);  // 005BE549 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BE557);  // 005BE551 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE557 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005BE55A lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 005BE55E mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005BE567);  // 005BE562 call 0x0011D640
    Push(c, 0x3E051EB8u);  // 005BE567 push 0x3E051EB8
    CallAt(c, 0x0011E4F0, 0x005BE571);  // 005BE56C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE571 add esp, 0x04
    Push(c, 0x808CD8u);  // 005BE574 push 0x808CD8
    c.ecx = c.esp + 0x10u;  // 005BE579 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BE582);  // 005BE57D call 0x0011EB50
    Push(c, 0x0u);  // 005BE582 push 0x00
    Push(c, 0x0u);  // 005BE584 push 0x00
    Push(c, 0x0u);  // 005BE586 push 0x00
    c.ecx = c.esp + 0x18u;  // 005BE588 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BE58C push ecx
    Push(c, c.esi);  // 005BE58D push esi
    W32(c.esp + 0x30u, 0x1u);  // 005BE58E mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BE59C);  // 005BE596 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE59C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BE59F lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 005BE5A3 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005BE5AC);  // 005BE5A7 call 0x0011D640
    Push(c, 0x3E051EB8u);  // 005BE5AC push 0x3E051EB8
    CallAt(c, 0x0011E4F0, 0x005BE5B6);  // 005BE5B1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE5B6 add esp, 0x04
    Push(c, 0x808CD8u);  // 005BE5B9 push 0x808CD8
    c.ecx = c.esp + 0x14u;  // 005BE5BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BE5C7);  // 005BE5C2 call 0x0011EB50
    Push(c, 0x0u);  // 005BE5C7 push 0x00
    Push(c, 0x0u);  // 005BE5C9 push 0x00
    Push(c, 0x0u);  // 005BE5CB push 0x00
    c.edx = c.esp + 0x1Cu;  // 005BE5CD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005BE5D1 push edx
    Push(c, c.esi);  // 005BE5D2 push esi
    W32(c.esp + 0x30u, 0x2u);  // 005BE5D3 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221DCu), 0x005BE5E1);  // 005BE5DB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE5E1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005BE5E4 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edi);  // 005BE5E8 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005BE5F1);  // 005BE5EC call 0x0011D640
    goto loc_005BE510;  // 005BE5F1 jmp 0x005BE510
}

// BroLvl_gela_FarCruiser_WaitLoop_5BE50D (005BE50D): a piece of BroLvl_gela_FarCruiser (+0x16D); the texts mf_star_10_30_w; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922238, 0x9221DC; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_FarCruiser_WaitLoop_5BE50D(X86Context& c) {
    c.ecx = c.ecx;  // 005BE50D lea ecx, [ecx]
loc_005BE510:
    Push(c, 0x40A00000u);  // 005BE510 push 0x40A00000
    Push(c, 0x3FC00000u);  // 005BE515 push 0x3FC00000
    CallAt(c, R32(0x922238u), 0x005BE520);  // 005BE51A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005BE520 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005BE524 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005BE52C);  // 005BE527 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE52C add esp, 0x04
    Push(c, 0x808CD8u);  // 005BE52F push 0x808CD8
    c.ecx = c.esp + 0xCu;  // 005BE534 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BE53D);  // 005BE538 call 0x0011EB50
    Push(c, 0x0u);  // 005BE53D push 0x00
    Push(c, 0x0u);  // 005BE53F push 0x00
    Push(c, 0x0u);  // 005BE541 push 0x00
    c.eax = c.esp + 0x14u;  // 005BE543 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005BE547 push eax
    Push(c, c.esi);  // 005BE548 push esi
    W32(c.esp + 0x30u, 0x0u);  // 005BE549 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BE557);  // 005BE551 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE557 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005BE55A lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 005BE55E mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005BE567);  // 005BE562 call 0x0011D640
    Push(c, 0x3E051EB8u);  // 005BE567 push 0x3E051EB8
    CallAt(c, 0x0011E4F0, 0x005BE571);  // 005BE56C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE571 add esp, 0x04
    Push(c, 0x808CD8u);  // 005BE574 push 0x808CD8
    c.ecx = c.esp + 0x10u;  // 005BE579 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BE582);  // 005BE57D call 0x0011EB50
    Push(c, 0x0u);  // 005BE582 push 0x00
    Push(c, 0x0u);  // 005BE584 push 0x00
    Push(c, 0x0u);  // 005BE586 push 0x00
    c.ecx = c.esp + 0x18u;  // 005BE588 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BE58C push ecx
    Push(c, c.esi);  // 005BE58D push esi
    W32(c.esp + 0x30u, 0x1u);  // 005BE58E mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BE59C);  // 005BE596 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE59C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BE59F lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 005BE5A3 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005BE5AC);  // 005BE5A7 call 0x0011D640
    Push(c, 0x3E051EB8u);  // 005BE5AC push 0x3E051EB8
    CallAt(c, 0x0011E4F0, 0x005BE5B6);  // 005BE5B1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE5B6 add esp, 0x04
    Push(c, 0x808CD8u);  // 005BE5B9 push 0x808CD8
    c.ecx = c.esp + 0x14u;  // 005BE5BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BE5C7);  // 005BE5C2 call 0x0011EB50
    Push(c, 0x0u);  // 005BE5C7 push 0x00
    Push(c, 0x0u);  // 005BE5C9 push 0x00
    Push(c, 0x0u);  // 005BE5CB push 0x00
    c.edx = c.esp + 0x1Cu;  // 005BE5CD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005BE5D1 push edx
    Push(c, c.esi);  // 005BE5D2 push esi
    W32(c.esp + 0x30u, 0x2u);  // 005BE5D3 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221DCu), 0x005BE5E1);  // 005BE5DB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE5E1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005BE5E4 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edi);  // 005BE5E8 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005BE5F1);  // 005BE5EC call 0x0011D640
    goto loc_005BE510;  // 005BE5F1 jmp 0x005BE510
}

// BroLvl_gela_Event1MinesLines_WaitLoop_5BED80 (005BED80): a piece of BroLvl_gela_Event1MinesLines (+0x480); the texts stop searchlights; calls Scr_EndOnString, Scr_Wait; the script interface's 0x92222C, 0x922230, 0x9227A8; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_Event1MinesLines_WaitLoop_5BED80(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921EBCu);  // 005BED80 mov eax, [0x00921EBC]
    c.esp = c.esp - 0x18u;  // 005BED85 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 005BED8A push esi
    Push(c, c.edi);  // 005BED8B push edi
    if (ua != 0) {  // 005BED8C jz 0x005BED93
        c.eax = c.eax + 0x4u;  // 005BED8E add eax, 0x04
        goto loc_005BED95;  // 005BED91 jmp 0x005BED95
    }
    c.eax = 0u;  // 005BED93 xor eax, eax
loc_005BED95:
    c.eax = R32(c.eax);  // 005BED95 mov eax, [eax]
    Push(c, 0x808AF4u);  // 005BED97 push 0x808AF4
    Push(c, c.ecx);  // 005BED9C push ecx
    c.ecx = c.esp;  // 005BED9D mov ecx, esp
    W32(c.ecx, c.eax);  // 005BED9F mov [ecx], eax
    CallAt(c, 0x0011D930, 0x005BEDA6);  // 005BEDA1 call 0x0011D930
    Push(c, 0x2u);  // 005BEDA6 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005BEDAE);  // 005BEDA8 call [0x0092222C]
    Push(c, 0x40400000u);  // 005BEDAE push 0x40400000
    c.esi = c.eax;  // 005BEDB3 mov esi, eax
    CallAt(c, R32(0x922230u), 0x005BEDBB);  // 005BEDB5 call [0x00922230]
    FstpF(c, c.esp + 0xCu);  // 005BEDBB fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 005BEDBF add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x005BEDC7);  // 005BEDC2 call 0x0011E4F0
    c.edi = R32(c.esp + 0x28u);  // 005BEDC7 mov edi, [esp+0x28]
loc_005BEDCB:
    c.esp = c.esp + 0x4u;  // 005BEDCB add esp, 0x04
    ua = c.esi;
    Push(c, 0x0u);  // 005BEDD0 push 0x00
    Push(c, 0x0u);  // 005BEDD2 push 0x00
    Push(c, 0x41000000u);  // 005BEDD4 push 0x41000000
    if (ua == 0) {  // 005BEDD9 jnz 0x005BEE18
        LoadSS(c, 0, R32(0x808AF0u));  // 005BEDDB movss xmm0, dword ptr [0x00808AF0]
        c.ecx = c.esp + 0x14u;  // 005BEDE3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005BEDE7 push ecx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005BEDE8 movss [esp+0x18], xmm0
        c.xmm[0] = X86Xmm{};  // 005BEDEE xorps xmm0, xmm0
        Push(c, c.edi);  // 005BEDF1 push edi
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005BEDF2 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BEDF8 movss [esp+0x24], xmm0
        CallAt(c, R32(0x9227A8u), 0x005BEE04);  // 005BEDFE call [0x009227A8]
        c.esp = c.esp + 0x14u;  // 005BEE04 add esp, 0x14
        Push(c, 0x41040000u);  // 005BEE07 push 0x41040000
        c.esi = 0x1u;  // 005BEE0C mov esi, 0x01
        CallAt(c, 0x0011E4F0, 0x005BEE16);  // 005BEE11 call 0x0011E4F0
        goto loc_005BEDCB;  // 005BEE16 jmp 0x005BEDCB
    }
    LoadSS(c, 0, R32(0x83F09Cu));  // 005BEE18 movss xmm0, dword ptr [0x0083F09C]
    c.edx = c.esp + 0x20u;  // 005BEE20 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005BEE24 push edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BEE25 movss [esp+0x24], xmm0
    c.xmm[0] = X86Xmm{};  // 005BEE2B xorps xmm0, xmm0
    Push(c, c.edi);  // 005BEE2E push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BEE2F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BEE35 movss [esp+0x30], xmm0
    CallAt(c, R32(0x9227A8u), 0x005BEE41);  // 005BEE3B call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 005BEE41 add esp, 0x14
    Push(c, 0x41040000u);  // 005BEE44 push 0x41040000
    c.esi = 0u;  // 005BEE49 xor esi, esi
    CallAt(c, 0x0011E4F0, 0x005BEE50);  // 005BEE4B call 0x0011E4F0
    goto loc_005BEDCB;  // 005BEE50 jmp 0x005BEDCB
}

// BroLvl_gela_WaitTill_5BF760 (005BF760): the texts SQD_HAW_SIT_08_ManDownMed, SQD_HAW_SPD_09_StayLow; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C; an SEH frame
void BroLvl_gela_WaitTill_5BF760(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BF760 push 0xFFFFFFFF
    Push(c, 0x34F18Bu);  // 005BF762 push 0x34F18B
    c.eax = R32(c.fs_base);  // 005BF767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BF76D push eax
    W32(c.fs_base, c.esp);  // 005BF76E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BF775 sub esp, 0x08
    Push(c, 0x808F0Cu);  // 005BF778 push 0x808F0C
    c.ecx = c.esp + 0x4u;  // 005BF77D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005BF786);  // 005BF781 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005BF786 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005BF78B mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005BF791 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005BF793 push 0x9BCFE79F
    c.ecx = c.esp + 0x8u;  // 005BF798 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005BF79C push ecx
    Push(c, c.eax);  // 005BF79D push eax
    W32(c.esp + 0x20u, 0x0u);  // 005BF79E mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x005BF7AC);  // 005BF7A6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BF7AC add esp, 0x10
    c.ecx = c.esp;  // 005BF7AF lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BF7B2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF7BF);  // 005BF7BA call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005BF7BF mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005BF7C5 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005BF7CA push eax
    Push(c, c.ecx);  // 005BF7CB push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005BF7CC mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005BF7D2 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BF7D4 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005BF7D8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BF7DF);  // 005BF7DA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BF7DF add esp, 0x08
    Push(c, 0x808EF4u);  // 005BF7E2 push 0x808EF4
    c.ecx = c.esp + 0x8u;  // 005BF7E7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BF7F0);  // 005BF7EB call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BF7F0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005BF7F6 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005BF7FC push 0x00
    Push(c, 0x9BCFE79Fu);  // 005BF7FE push 0x9BCFE79F
    c.ecx = c.esp + 0xCu;  // 005BF803 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BF807 push ecx
    Push(c, c.eax);  // 005BF808 push eax
    W32(c.esp + 0x20u, 0x1u);  // 005BF809 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x005BF817);  // 005BF811 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BF817 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BF81A lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BF81E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF82B);  // 005BF826 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005BF82B mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005BF82F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005BF836 add esp, 0x14
    return Ret(c);  // 005BF839 ret
}

// BroLvl_gela_RunOnLoop_5BF840 (005BF840): the texts forceShoot; calls ScriptString_FromText, BroScr_ForceShoot; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_RunOnLoop_5BF840(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005BF840 sub esp, 0x10
    Push(c, c.ebx);  // 005BF843 push ebx
    Push(c, c.ebp);  // 005BF844 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 005BF845 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 005BF849 push esi
    Push(c, c.edi);  // 005BF84A push edi
    Push(c, 0xDE7C9214u);  // 005BF84B push 0xDE7C9214
    Push(c, c.ebp);  // 005BF850 push ebp
    CallAt(c, R32(0x922188u), 0x005BF857);  // 005BF851 call [0x00922188]
    Push(c, 0xCE270885u);  // 005BF857 push 0xCE270885
    Push(c, c.ebp);  // 005BF85C push ebp
    CallAt(c, R32(0x922188u), 0x005BF863);  // 005BF85D call [0x00922188]
    LoadSS(c, 0, R32(0x808F30u));  // 005BF863 movss xmm0, dword ptr [0x00808F30]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BF86B movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x808F2Cu));  // 005BF871 movss xmm0, dword ptr [0x00808F2C]
    c.edi = R32(c.esp + 0x24u);  // 005BF879 mov edi, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005BF87D movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x808F28u));  // 005BF883 movss xmm0, dword ptr [0x00808F28]
    c.esi = R32(c.esp + 0x28u);  // 005BF88B mov esi, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BF88F movss [esp+0x2C], xmm0
    c.ebx = R32(c.esp + 0x2Cu);  // 005BF895 mov ebx, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 005BF899 add esp, 0x10
    c.esp = c.esp;  // 005BF89C lea esp, [esp]
loc_005BF8A0:
    Push(c, c.ecx);  // 005BF8A0 push ecx
    c.eax = c.esp;  // 005BF8A1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005BF8A3 mov [esp+0x28], esp
    Push(c, c.ecx);  // 005BF8A7 push ecx
    W32(c.eax, 0x1u);  // 005BF8A8 mov dword ptr [eax], 0x01
    c.ecx = R32(0x922E84u);  // 005BF8AE mov ecx, [0x00922E84]
    c.eax = c.esp;  // 005BF8B4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005BF8B6 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 005BF8BA push ecx
    W32(c.eax, c.ecx);  // 005BF8BB mov [eax], ecx
    W32(c.esp + 0x30u, c.esp);  // 005BF8BD mov [esp+0x30], esp
    c.eax = c.esp;  // 005BF8C1 mov eax, esp
    Push(c, c.ecx);  // 005BF8C3 push ecx
    c.ecx = c.esp;  // 005BF8C4 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005BF8C6 mov [esp+0x34], esp
    Push(c, 0x7F63F0u);  // 005BF8CA push 0x7F63F0
    W32(c.eax, 0x1u);  // 005BF8CF mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x005BF8DA);  // 005BF8D5 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EAF4u));  // 005BF8DA movss xmm0, dword ptr [0x0083EAF4]
    Push(c, c.ecx);  // 005BF8E2 push ecx
    c.eax = c.esp;  // 005BF8E3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005BF8E5 mov [esp+0x38], esp
    c.esp = c.esp - 0xCu;  // 005BF8E9 sub esp, 0x0C
    c.edx = c.esp;  // 005BF8EC mov edx, esp
    Push(c, c.ecx);  // 005BF8EE push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 005BF8EF movss [eax], xmm0
    c.eax = c.esp;  // 005BF8F3 mov eax, esp
    W32(c.edx, c.edi);  // 005BF8F5 mov [edx], edi
    W32(c.eax, c.ebp);  // 005BF8F7 mov [eax], ebp
    c.eax = c.esp + 0x34u;  // 005BF8F9 lea eax, [esp+0x34]
    W32(c.edx + 0x4u, c.esi);  // 005BF8FD mov [edx+0x04], esi
    W32(c.esp + 0x48u, c.esp);  // 005BF900 mov [esp+0x48], esp
    Push(c, c.eax);  // 005BF904 push eax
    W32(c.edx + 0x8u, c.ebx);  // 005BF905 mov [edx+0x08], ebx
    CallAt(c, 0x001D5410, 0x005BF90D);  // 005BF908 call 0x001D5410
    c.esp = c.esp + 0x28u;  // 005BF90D add esp, 0x28
    goto loc_005BF8A0;  // 005BF910 jmp 0x005BF8A0
}

// BroLvl_gela_DelayedTriggerOff_WaitTill_5C31A0 (005C31A0): a piece of BroLvl_gela_DelayedTriggerOff (+0xB0); calls Scr_WaitTill, Scr_StartThread_ent_ent_f_f_GELA; the script interface's 0x922188
void BroLvl_gela_DelayedTriggerOff_WaitTill_5C31A0(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 005C31A0 mov eax, [esp+0x0C]
    Push(c, 0x6730AE8u);  // 005C31A4 push 0x6730AE8
    Push(c, c.eax);  // 005C31A9 push eax
    CallAt(c, R32(0x922188u), 0x005C31B0);  // 005C31AA call [0x00922188]
    c.eax = R32(0x921EBCu);  // 005C31B0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C31B5 add esp, 0x08
    if (c.eax != 0) {  // 005C31BA jz 0x005C31C1
        c.eax = c.eax + 0x4u;  // 005C31BC add eax, 0x04
        goto loc_005C31C3;  // 005C31BF jmp 0x005C31C3
    }
    c.eax = 0u;  // 005C31C1 xor eax, eax
loc_005C31C3:
    c.eax = R32(c.eax);  // 005C31C3 mov eax, [eax]
    Push(c, 0xCEF4C6B0u);  // 005C31C5 push 0xCEF4C6B0
    Push(c, c.eax);  // 005C31CA push eax
    CallAt(c, R32(0x922188u), 0x005C31D1);  // 005C31CB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005C31D1 add esp, 0x08
    c.eax = 0x6730AE8u;  // 005C31D4 mov eax, 0x6730AE8
    Push(c, c.eax);  // 005C31D9 push eax
    Push(c, c.ecx);  // 005C31DA push ecx
    c.ecx = R32(c.esp + 0x10u);  // 005C31DB mov ecx, [esp+0x10]
    c.eax = c.esp;  // 005C31DF mov eax, esp
    W32(c.eax, c.ecx);  // 005C31E1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005C31E8);  // 005C31E3 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005C31E8 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C31ED add esp, 0x08
    if (c.eax != 0) {  // 005C31F2 jz 0x005C31F9
        c.eax = c.eax + 0x4u;  // 005C31F4 add eax, 0x04
        goto loc_005C31FB;  // 005C31F7 jmp 0x005C31FB
    }
    c.eax = 0u;  // 005C31F9 xor eax, eax
loc_005C31FB:
    c.eax = R32(c.eax);  // 005C31FB mov eax, [eax]
    c.edx = c.esp + 0x14u;  // 005C31FD lea edx, [esp+0x14]
    Push(c, c.edx);  // 005C3201 push edx
    c.ecx = c.esp + 0x14u;  // 005C3202 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005C3206 push ecx
    c.edx = c.esp + 0x14u;  // 005C3207 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005C320B push edx
    Push(c, c.ecx);  // 005C320C push ecx
    c.ecx = c.esp;  // 005C320D mov ecx, esp
    Push(c, 0x5C7BB0u);  // 005C320F push 0x5C7BB0
    Push(c, 0x0u);  // 005C3214 push 0x00
    Push(c, 0x0u);  // 005C3216 push 0x00
    Push(c, 0x0u);  // 005C3218 push 0x00
    Push(c, 0x0u);  // 005C321A push 0x00
    W32(c.ecx, c.eax);  // 005C321C mov [ecx], eax
    CallAt(c, 0x006024A0, 0x005C3223);  // 005C321E call 0x006024A0
    c.esp = c.esp + 0x24u;  // 005C3223 add esp, 0x24
    return Ret(c);  // 005C3226 ret
}

// BroLvl_gela_DukwBowSplash_RunOnLoop_5C8350 (005C8350): the texts reached_end_node, movedone, bow_splash, dukw_bowsplash; calls Scr_EndOnString, ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_DukwBowSplash_RunOnLoop_5C8350(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C8350 push 0xFFFFFFFF
    Push(c, 0x34F9BBu);  // 005C8352 push 0x34F9BB
    c.eax = R32(c.fs_base);  // 005C8357 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C835D push eax
    W32(c.fs_base, c.esp);  // 005C835E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C8365 sub esp, 0x08
    Push(c, c.esi);  // 005C8368 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 005C8369 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 005C836D push edi
    Push(c, 0x83ABFCu);  // 005C836E push 0x83ABFC
    Push(c, c.ecx);  // 005C8373 push ecx
    c.eax = c.esp;  // 005C8374 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005C8376 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005C837A mov [eax], esi
    CallAt(c, 0x0011D930, 0x005C8381);  // 005C837C call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005C8381 add esp, 0x08
    Push(c, 0x83AC7Cu);  // 005C8384 push 0x83AC7C
    Push(c, c.ecx);  // 005C8389 push ecx
    c.eax = c.esp;  // 005C838A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005C838C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005C8390 mov [eax], esi
    CallAt(c, 0x0011D930, 0x005C8397);  // 005C8392 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005C8397 add esp, 0x08
    Push(c, 0x0u);  // 005C839A push 0x00
    c.ecx = c.esp + 0x24u;  // 005C839C lea ecx, [esp+0x24]
    CallAt(c, 0x0011D5D0, 0x005C83A5);  // 005C83A0 call 0x0011D5D0
    W32(c.esp + 0x18u, 0x0u);  // 005C83A5 mov dword ptr [esp+0x18], 0x00
    c.edi = 0xADC1542Du;  // 005C83AD mov edi, 0xADC1542D
loc_005C83B2:
    c.eax = c.esp + 0x20u;  // 005C83B2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005C83B6 push eax
    Push(c, c.edi);  // 005C83B7 push edi
    Push(c, c.ecx);  // 005C83B8 push ecx
    c.eax = c.esp;  // 005C83B9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005C83BB mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005C83BF mov [eax], esi
    CallAt(c, 0x004B14F0, 0x005C83C6);  // 005C83C1 call 0x004B14F0
    c.ecx = c.esp + 0x2Cu;  // 005C83C6 lea ecx, [esp+0x2C]
    Push(c, 0x80A340u);  // 005C83CA push 0x80A340
    Push(c, c.ecx);  // 005C83CF push ecx
    CallAt(c, 0x0011D7C0, 0x005C83D5);  // 005C83D0 call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 005C83D5 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_005C83B2;  // 005C83DA jz 0x005C83B2
    Push(c, 0x80A330u);  // 005C83DC push 0x80A330
    c.ecx = c.esp + 0xCu;  // 005C83E1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C83EA);  // 005C83E5 call 0x0011EB50
    Push(c, 0x0u);  // 005C83EA push 0x00
    Push(c, 0x0u);  // 005C83EC push 0x00
    Push(c, 0x0u);  // 005C83EE push 0x00
    c.edx = c.esp + 0x14u;  // 005C83F0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005C83F4 push edx
    Push(c, c.esi);  // 005C83F5 push esi
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 005C83F6 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221DCu), 0x005C8401);  // 005C83FB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C8401 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005C8404 lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 005C8408 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x005C8412);  // 005C840D call 0x0011D640
    goto loc_005C83B2;  // 005C8412 jmp 0x005C83B2
}

// BroLvl_gela_WaitLoop_5C9490 (005C9490): calls DynArray_Resize, Scr_Wait; the script interface's 0x92222C, 0x922524, 0x922794; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitLoop_5C9490(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C9490 push 0xFFFFFFFF
    Push(c, 0x34FB43u);  // 005C9492 push 0x34FB43
    c.eax = R32(c.fs_base);  // 005C9497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C949D push eax
    W32(c.fs_base, c.esp);  // 005C949E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005C94A5 sub esp, 0x18
    Push(c, c.ebx);  // 005C94A8 push ebx
    Push(c, c.esi);  // 005C94A9 push esi
    Push(c, c.edi);  // 005C94AA push edi
    c.ebx = R32(c.esp + 0x34u);  // 005C94AB mov ebx, [esp+0x34]
    c.edi = R32(c.esp + 0x38u);  // 005C94AF mov edi, [esp+0x38]
    W32(c.esp + 0x2Cu, 0x0u);  // 005C94B3 mov dword ptr [esp+0x2C], 0x00
    goto loc_005C94C0;  // 005C94BB jmp 0x005C94C0
loc_005C94C0:
    Push(c, 0x3u);  // 005C94C0 push 0x03
    CallAt(c, R32(0x92222Cu), 0x005C94C8);  // 005C94C2 call [0x0092222C]
    c.esi = c.eax;  // 005C94C8 mov esi, eax
    c.eax = R32(c.esp + 0x44u);  // 005C94CA mov eax, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 005C94CE add esp, 0x04
    if (c.esi >= c.eax) {  // 005C94D3 jb 0x005C94EA
        c.eax = c.esi + 0x4u;  // 005C94D5 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005C94D8 push eax
        c.ecx = c.esi + 0x1u;  // 005C94D9 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005C94DC push ecx
        c.ecx = c.esp + 0x40u;  // 005C94DD lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x005C94E6);  // 005C94E1 call 0x00015A90
        c.edi = R32(c.esp + 0x38u);  // 005C94E6 mov edi, [esp+0x38]
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005C94EA movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.edi + c.esi * 4;  // 005C94F2 lea eax, [edi+esi*4]
    c.eax = R32(c.eax);  // 005C94F5 mov eax, [eax]
    c.edx = c.esp + 0xCu;  // 005C94F7 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005C94FB push edx
    Push(c, c.eax);  // 005C94FC push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005C94FD movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C9503 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C9509 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922524u), 0x005C9515);  // 005C950F call [0x00922524]
    c.ecx = R32(c.esp + 0x14u);  // 005C9515 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 005C9519 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 005C951D mov eax, [esp+0x1C]
    Push(c, 0x0u);  // 005C9521 push 0x00
    Push(c, 0x0u);  // 005C9523 push 0x00
    W32(c.esp + 0x28u, c.ecx);  // 005C9525 mov [esp+0x28], ecx
    Push(c, 0x41100000u);  // 005C9529 push 0x41100000
    c.ecx = c.esp + 0x2Cu;  // 005C952E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005C9532 push ecx
    Push(c, c.ebx);  // 005C9533 push ebx
    W32(c.esp + 0x38u, c.edx);  // 005C9534 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 005C9538 mov [esp+0x3C], eax
    CallAt(c, R32(0x922794u), 0x005C9542);  // 005C953C call [0x00922794]
    Push(c, 0x41100000u);  // 005C9542 push 0x41100000
    CallAt(c, 0x0011E4F0, 0x005C954C);  // 005C9547 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 005C954C add esp, 0x20
    goto loc_005C94C0;  // 005C954F jmp 0x005C94C0
}

// BroLvl_gela_RunOn_5D5800 (005D5800): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, ScriptString_Copy, FUN_005c7850, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_gela_RunOn_5D5800(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D5800 push 0xFFFFFFFF
    Push(c, 0x350997u);  // 005D5802 push 0x350997
    c.eax = R32(c.fs_base);  // 005D5807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D580D push eax
    W32(c.fs_base, c.esp);  // 005D580E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005D5815 sub esp, 0x0C
    Push(c, c.ebx);  // 005D5818 push ebx
    Push(c, c.esi);  // 005D5819 push esi
    c.ebx = 0u;  // 005D581A xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005D581C mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 005D5820 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 005D5824 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005D5828 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 005D582C push 0x04
    Push(c, 0x1u);  // 005D582E push 0x01
    c.ecx = c.esp + 0x10u;  // 005D5830 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 005D5834 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x005D583E);  // 005D5839 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 005D583E mov eax, [esp+0x2C]
    c.esi = R32(c.esp + 0x8u);  // 005D5842 mov esi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 005D5846 sub esp, 0x0C
    c.ecx = c.esp;  // 005D5849 mov ecx, esp
    W32(c.esi, c.eax);  // 005D584B mov [esi], eax
    c.edx = c.esp + 0x14u;  // 005D584D lea edx, [esp+0x14]
    W32(c.esp + 0x38u, c.esp);  // 005D5851 mov [esp+0x38], esp
    Push(c, c.edx);  // 005D5855 push edx
    W32(c.ecx, c.ebx);  // 005D5856 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 005D5858 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 005D585B mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x005D5863);  // 005D585E call 0x0045C270
    c.eax = R32(c.esp + 0x34u);  // 005D5863 mov eax, [esp+0x34]
    Push(c, c.eax);  // 005D5867 push eax
    Push(c, c.ecx);  // 005D5868 push ecx
    c.edx = c.esp + 0x38u;  // 005D5869 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 005D586D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005D586F mov [esp+0x3C], esp
    Push(c, c.edx);  // 005D5873 push edx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 005D5874 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D5E0, 0x005D587E);  // 005D5879 call 0x0011D5E0
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005D587E mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x005C7850, 0x005D5888);  // 005D5883 call 0x005C7850
    Push(c, c.esi);  // 005D5888 push esi
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005D5889 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x002F5E10, 0x005D5892);  // 005D588D call 0x002F5E10
    c.esp = c.esp + 0x18u;  // 005D5892 add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 005D5895 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005D5899 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D58A6);  // 005D58A1 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005D58A6 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 005D58AA pop esi
    W32(c.fs_base, c.ecx);  // 005D58AB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D58B2 pop ebx
    c.esp = c.esp + 0x18u;  // 005D58B3 add esp, 0x18
    return Ret(c);  // 005D58B6 ret
}

// BroLvl_gela_Wait_5D66B0 (005D66B0): the texts 365, trig_evnt03_bunkerB_bomb, 400; calls ScriptString_FromText, BroLvl_gela_SetFriendlyChain, BroScr_TriggerOff, ScriptString_Release, Scr_Wait, BroLvl_gela_Event3BunkerBEnd; the script interface's 0x9221C4; an SEH frame
void BroLvl_gela_Wait_5D66B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D66B0 push 0xFFFFFFFF
    Push(c, 0x350AA5u);  // 005D66B2 push 0x350AA5
    c.eax = R32(c.fs_base);  // 005D66B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D66BD push eax
    W32(c.fs_base, c.esp);  // 005D66BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005D66C5 sub esp, 0x08
    Push(c, c.esi);  // 005D66C8 push esi
    Push(c, c.ecx);  // 005D66C9 push ecx
    c.ecx = c.esp;  // 005D66CA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D66CC mov [esp+0x0C], esp
    Push(c, 0x80B74Cu);  // 005D66D0 push 0x80B74C
    CallAt(c, 0x0011EB50, 0x005D66DA);  // 005D66D5 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D66DF);  // 005D66DA call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005D66DF add esp, 0x04
    Push(c, 0x80AC90u);  // 005D66E2 push 0x80AC90
    c.ecx = c.esp + 0x8u;  // 005D66E7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005D66F0);  // 005D66EB call 0x0011EB50
    Push(c, c.ecx);  // 005D66F0 push ecx
    W32(c.esp + 0xCu, c.esp);  // 005D66F1 mov [esp+0x0C], esp
    c.esi = c.esp;  // 005D66F5 mov esi, esp
    Push(c, 0x0u);  // 005D66F7 push 0x00
    Push(c, 0x0u);  // 005D66F9 push 0x00
    Push(c, 0x0u);  // 005D66FB push 0x00
    c.eax = c.esp + 0x14u;  // 005D66FD lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005D6701 push 0xD786B4C
    Push(c, c.eax);  // 005D6706 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 005D6707 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005D6715);  // 005D670F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D6715 add esp, 0x14
    W32(c.esi, c.eax);  // 005D6718 mov [esi], eax
    CallAt(c, 0x0019B830, 0x005D671F);  // 005D671A call 0x0019B830
    c.esp = c.esp + 0x4u;  // 005D671F add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 005D6722 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005D6726 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D6733);  // 005D672E call 0x0011D640
    Push(c, 0x3E800000u);  // 005D6733 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005D673D);  // 005D6738 call 0x0011E4F0
    c.ecx = R32(0x921EBCu);  // 005D673D mov ecx, [0x00921EBC]
    W8(c.ecx + 0x260u, uint8_t(0x0u));  // 005D6743 mov byte ptr [ecx+0x260], 0x00
    CallAt(c, 0x005CDC90, 0x005D674F);  // 005D674A call 0x005CDC90
    c.ecx = c.esp;  // 005D674F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D6751 mov [esp+0x0C], esp
    Push(c, 0x7F7680u);  // 005D6755 push 0x7F7680
    CallAt(c, 0x0011EB50, 0x005D675F);  // 005D675A call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D6764);  // 005D675F call 0x005BD570
    c.ecx = R32(c.esp + 0x10u);  // 005D6764 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 005D6768 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 005D676B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D6772 pop esi
    c.esp = c.esp + 0x14u;  // 005D6773 add esp, 0x14
    return Ret(c);  // 005D6776 ret
}

// BroLvl_gela_PillboxCDoor_RunOn_5DA490 (005DA490): the texts trig_evnt03_pillboxC_pos_check, trig_evnt03_pillboxC_close, door_event03_5; calls ScriptString_FromText, BroLvl_gela_AnimGuysCall, BroLvl_gela_WaitTriggerOff, FUN_005bde20; the script interface's 0x9221A4
void BroLvl_gela_PillboxCDoor_RunOn_5DA490(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005DA490 sub esp, 0x10
    Push(c, c.esi);  // 005DA493 push esi
    Push(c, c.ecx);  // 005DA494 push ecx
    c.ecx = c.esp;  // 005DA495 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DA497 mov [esp+0x08], esp
    Push(c, 0x80BD64u);  // 005DA49B push 0x80BD64
    CallAt(c, 0x0011EB50, 0x005DA4A5);  // 005DA4A0 call 0x0011EB50
    CallAt(c, 0x005D5570, 0x005DA4AA);  // 005DA4A5 call 0x005D5570
    c.ecx = c.esp;  // 005DA4AA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DA4AC mov [esp+0x08], esp
    Push(c, 0x80BD48u);  // 005DA4B0 push 0x80BD48
    CallAt(c, 0x0011EB50, 0x005DA4BA);  // 005DA4B5 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DA4BF);  // 005DA4BA call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005DA4BF mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DA4C4 add esp, 0x04
    if (c.eax != 0) {  // 005DA4C9 jz 0x005DA4D0
        c.esi = c.eax + 0x4u;  // 005DA4CB lea esi, [eax+0x04]
        goto loc_005DA4D2;  // 005DA4CE jmp 0x005DA4D2
    }
    c.esi = 0u;  // 005DA4D0 xor esi, esi
loc_005DA4D2:
    c.xmm[0] = X86Xmm{};  // 005DA4D2 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 005DA4D5 sub esp, 0x0C
    c.eax = c.esp;  // 005DA4D8 mov eax, esp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005DA4DA movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005DA4E0 mov ecx, [esp+0x14]
    W32(c.eax, c.ecx);  // 005DA4E4 mov [eax], ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005DA4E6 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 005DA4EC mov edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005DA4F0 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 005DA4F6 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DA4FA push ecx
    W32(c.eax + 0x4u, c.edx);  // 005DA4FB mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005DA4FE mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005DA501 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DA503 mov [esp+0x14], esp
    Push(c, 0x80BD38u);  // 005DA507 push 0x80BD38
    CallAt(c, 0x0011EB50, 0x005DA511);  // 005DA50C call 0x0011EB50
    c.edx = R32(c.esi);  // 005DA511 mov edx, [esi]
    Push(c, c.ecx);  // 005DA513 push ecx
    c.eax = c.esp;  // 005DA514 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005DA516 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005DA51A mov [eax], edx
    CallAt(c, 0x005BDE20, 0x005DA521);  // 005DA51C call 0x005BDE20
    c.eax = R32(0x921EBCu);  // 005DA521 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005DA526 add esp, 0x14
    if (c.eax != 0) {  // 005DA52B jz 0x005DA532
        c.eax = c.eax + 0x4u;  // 005DA52D add eax, 0x04
        goto loc_005DA534;  // 005DA530 jmp 0x005DA534
    }
    c.eax = 0u;  // 005DA532 xor eax, eax
loc_005DA534:
    c.eax = R32(c.eax);  // 005DA534 mov eax, [eax]
    Push(c, 0x4FF87903u);  // 005DA536 push 0x4FF87903
    Push(c, c.eax);  // 005DA53B push eax
    CallAt(c, R32(0x9221A4u), 0x005DA542);  // 005DA53C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005DA542 add esp, 0x08
    c.esi = Pop(c);  // 005DA545 pop esi
    c.esp = c.esp + 0x10u;  // 005DA546 add esp, 0x10
    return Ret(c);  // 005DA549 ret
}

// BroLvl_gela_RunOn_5DBEF0 (005DBEF0): calls ScriptString_Copy, FUN_005d09e0, ScriptString_Release; an SEH frame
void BroLvl_gela_RunOn_5DBEF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DBEF0 push 0xFFFFFFFF
    Push(c, 0x351024u);  // 005DBEF2 push 0x351024
    c.eax = R32(c.fs_base);  // 005DBEF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DBEFD push eax
    W32(c.fs_base, c.esp);  // 005DBEFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005DBF05 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 005DBF06 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x24u);  // 005DBF0E mov edx, [esp+0x24]
    c.eax = 0u;  // 005DBF12 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005DBF14 mov al, byte ptr [0x00922ED0]
    W32(c.esp, c.xmm[0].u[0]);  // 005DBF19 movss [esp], xmm0
    c.ecx = R32(c.esp);  // 005DBF1E mov ecx, [esp]
    W32(c.esp + 0xCu, 0x0u);  // 005DBF21 mov dword ptr [esp+0x0C], 0x00
    Push(c, c.eax);  // 005DBF29 push eax
    Push(c, c.ecx);  // 005DBF2A push ecx
    Push(c, c.ecx);  // 005DBF2B push ecx
    c.eax = c.esp;  // 005DBF2C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005DBF2E mov [esp+0x0C], esp
    Push(c, c.edx);  // 005DBF32 push edx
    Push(c, c.ecx);  // 005DBF33 push ecx
    W32(c.eax, 0x0u);  // 005DBF34 mov dword ptr [eax], 0x00
    c.eax = c.esp + 0x34u;  // 005DBF3A lea eax, [esp+0x34]
    c.ecx = c.esp;  // 005DBF3E mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005DBF40 mov [esp+0x38], esp
    Push(c, c.eax);  // 005DBF44 push eax
    CallAt(c, 0x0011D5E0, 0x005DBF4A);  // 005DBF45 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 005DBF4A mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x2Cu);  // 005DBF4E mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 005DBF52 push ecx
    Push(c, c.ecx);  // 005DBF53 push ecx
    c.eax = c.esp;  // 005DBF54 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005DBF56 mov [esp+0x40], esp
    Push(c, c.ecx);  // 005DBF5A push ecx
    c.ecx = R32(c.esp + 0x34u);  // 005DBF5B mov ecx, [esp+0x34]
    W32(c.eax, c.edx);  // 005DBF5F mov [eax], edx
    c.eax = c.esp;  // 005DBF61 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005DBF63 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 005DBF67 mov [eax], ecx
    CallAt(c, 0x005D09E0, 0x005DBF6E);  // 005DBF69 call 0x005D09E0
    c.esp = c.esp + 0x20u;  // 005DBF6E add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 005DBF71 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005DBF75 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DBF82);  // 005DBF7D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005DBF82 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005DBF86 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005DBF8D add esp, 0x10
    return Ret(c);  // 005DBF90 ret
}

// BroLvl_gela_RunOn_5DC0F0 (005DC0F0): a piece of FUN_005dbfa0 (+0x150); calls ScriptString_Copy, FUN_005d0ad0, ScriptString_Release; an SEH frame
void BroLvl_gela_RunOn_5DC0F0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005DC0F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005DC0F6 push 0xFFFFFFFF
    Push(c, 0x35105Au);  // 005DC0F8 push 0x35105A
    Push(c, c.eax);  // 005DC0FD push eax
    W32(c.fs_base, c.esp);  // 005DC0FE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x28u);  // 005DC105 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x922EACu));  // 005DC109 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x24u);  // 005DC111 mov edx, [esp+0x24]
    Push(c, c.eax);  // 005DC115 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005DC116 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 005DC11C mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005DC120 push ecx
    Push(c, c.ecx);  // 005DC121 push ecx
    c.eax = c.esp;  // 005DC122 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005DC124 mov [esp+0x34], esp
    Push(c, c.ecx);  // 005DC128 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 005DC129 mov ecx, [esp+0x30]
    W32(c.eax, c.edx);  // 005DC12D mov [eax], edx
    W32(c.esp + 0x38u, c.esp);  // 005DC12F mov [esp+0x38], esp
    c.eax = c.esp;  // 005DC133 mov eax, esp
    Push(c, c.ecx);  // 005DC135 push ecx
    W32(c.eax, c.ecx);  // 005DC136 mov [eax], ecx
    c.edx = c.esp + 0x30u;  // 005DC138 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 005DC13C mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005DC13E mov [esp+0x3C], esp
    Push(c, c.edx);  // 005DC142 push edx
    W32(c.esp + 0x20u, 0x0u);  // 005DC143 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x005DC150);  // 005DC14B call 0x0011D5E0
    c.eax = R32(c.esp + 0x2Cu);  // 005DC150 mov eax, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 005DC154 mov edx, [esp+0x24]
    Push(c, c.eax);  // 005DC158 push eax
    Push(c, c.ecx);  // 005DC159 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 005DC15A mov ecx, [esp+0x30]
    c.eax = c.esp;  // 005DC15E mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005DC160 mov [esp+0x44], esp
    Push(c, c.ecx);  // 005DC164 push ecx
    W32(c.eax, c.ecx);  // 005DC165 mov [eax], ecx
    c.eax = c.esp;  // 005DC167 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005DC169 mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 005DC16D mov [eax], edx
    CallAt(c, 0x005D0AD0, 0x005DC174);  // 005DC16F call 0x005D0AD0
    c.esp = c.esp + 0x20u;  // 005DC174 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 005DC177 lea ecx, [esp+0x1C]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 005DC17B mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DC188);  // 005DC183 call 0x0011D640
    c.ecx = R32(c.esp);  // 005DC188 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 005DC18B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 005DC192 add esp, 0x0C
    return Ret(c);  // 005DC195 ret
}

// BroLvl_gela_WaitLoop_5DC57A (005DC57A): a piece of FUN_005dc4f0 (+0x8A); calls Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x922230, 0x922928, 0x92216C; a loop
void BroLvl_gela_WaitLoop_5DC57A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 005DC57A lea ebx, [ebx]
loc_005DC580:
    Push(c, 0x3E99999Au);  // 005DC580 push 0x3E99999A
    CallAt(c, R32(0x922230u), 0x005DC58B);  // 005DC585 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005DC58B fadd [0x0083EC44]
    FstpF(c, c.esp);  // 005DC591 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005DC599);  // 005DC594 call 0x0011E4F0
    c.eax = R32(c.esp + 0x20u);  // 005DC599 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005DC59D add esp, 0x04
    if (c.esi >= c.eax) {  // 005DC5A2 jb 0x005DC5B5
        c.eax = c.esi + 0x1u;  // 005DC5A4 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005DC5A7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005DC5AA push ecx
        Push(c, c.eax);  // 005DC5AB push eax
        c.ecx = c.esp + 0x1Cu;  // 005DC5AC lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005DC5B5);  // 005DC5B0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 005DC5B5 mov edx, [esp+0x14]
    c.edi = R32(c.edx + c.esi * 4);  // 005DC5B9 mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 005DC5BC lea eax, [edx+esi*4]
    Push(c, 0x14u);  // 005DC5BF push 0x14
    CallAt(c, R32(0x922928u), 0x005DC5C7);  // 005DC5C1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DC5C7 add esp, 0x04
    if (c.eax != c.ebx) {  // 005DC5CC jz 0x005DC5E7
        W32(c.eax, 0x7F8FA0u);  // 005DC5CE mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x5D2020u);  // 005DC5D4 mov dword ptr [eax+0x04], 0x5D2020
        W32(c.eax + 0x8u, c.edi);  // 005DC5DB mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 005DC5DE mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ebp);  // 005DC5E2 mov [eax+0x10], ebp
        goto loc_005DC5E9;  // 005DC5E5 jmp 0x005DC5E9
    }
    c.eax = 0u;  // 005DC5E7 xor eax, eax
loc_005DC5E9:
    Push(c, c.ebx);  // 005DC5E9 push ebx
    Push(c, c.eax);  // 005DC5EA push eax
    Push(c, c.edi);  // 005DC5EB push edi
    Push(c, c.ebx);  // 005DC5EC push ebx
    Push(c, c.ebx);  // 005DC5ED push ebx
    Push(c, c.ebx);  // 005DC5EE push ebx
    CallAt(c, R32(0x92216Cu), 0x005DC5F5);  // 005DC5EF call [0x0092216C]
    c.edx = R32(c.esp + 0x34u);  // 005DC5F5 mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005DC5F9 add esp, 0x18
    c.esi = c.esi + 1u;  // 005DC5FC inc esi
    c.eax = 0u;  // 005DC5FD xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 005DC601 setl al
    if (c.eax != c.ebx) goto loc_005DC580;  // 005DC606 jnz 0x005DC580
    c.eax = R32(c.esp + 0x14u);  // 005DC60C mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005DC612 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 005DC61A jz 0x005DC625
        Push(c, c.eax);  // 005DC61C push eax
        CallAt(c, 0x002F5E10, 0x005DC622);  // 005DC61D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DC622 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 005DC625 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005DC629 pop edi
    c.esi = Pop(c);  // 005DC62A pop esi
    c.ebp = Pop(c);  // 005DC62B pop ebp
    W32(c.fs_base, c.ecx);  // 005DC62C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DC633 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005DC634 add esp, 0x1C
    return Ret(c);  // 005DC637 ret
}

// BroLvl_gela_RunOn_5DDA30 (005DDA30): calls ScriptString_FromRep, ScriptString_Copy, BroLvl_gela_KickDoor, ScriptString_Release; an SEH frame
void BroLvl_gela_RunOn_5DDA30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DDA30 push 0xFFFFFFFF
    Push(c, 0x3511A4u);  // 005DDA32 push 0x3511A4
    c.eax = R32(c.fs_base);  // 005DDA37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DDA3D push eax
    W32(c.fs_base, c.esp);  // 005DDA3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005DDA45 push ecx
    c.eax = R32(c.esp + 0x2Cu);  // 005DDA46 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 005DDA4A push eax
    Push(c, c.ecx);  // 005DDA4B push ecx
    c.ecx = c.esp;  // 005DDA4C mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005DDA4E mov [esp+0x34], esp
    Push(c, 0x0u);  // 005DDA52 push 0x00
    W32(c.esp + 0x18u, 0x1u);  // 005DDA54 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5D0, 0x005DDA61);  // 005DDA5C call 0x0011D5D0
    c.edx = R32(c.esp + 0x28u);  // 005DDA61 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 005DDA65 push ecx
    c.eax = c.esp;  // 005DDA66 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005DDA68 mov [esp+0x0C], esp
    c.esp = c.esp - 0xCu;  // 005DDA6C sub esp, 0x0C
    c.ecx = c.esp;  // 005DDA6F mov ecx, esp
    W32(c.ecx, c.edx);  // 005DDA71 mov [ecx], edx
    c.edx = R32(c.esp + 0x40u);  // 005DDA73 mov edx, [esp+0x40]
    W8(c.eax, uint8_t(0x0u));  // 005DDA77 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x3Cu);  // 005DDA7A mov eax, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 005DDA7E mov [ecx+0x04], eax
    Push(c, c.ecx);  // 005DDA81 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 005DDA82 mov [ecx+0x08], edx
    c.eax = c.esp + 0x38u;  // 005DDA85 lea eax, [esp+0x38]
    c.ecx = c.esp;  // 005DDA89 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005DDA8B mov [esp+0x3C], esp
    Push(c, c.eax);  // 005DDA8F push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 005DDA90 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D5E0, 0x005DDA9A);  // 005DDA95 call 0x0011D5E0
    Push(c, c.ecx);  // 005DDA9A push ecx
    c.edx = c.esp + 0x38u;  // 005DDA9B lea edx, [esp+0x38]
    c.ecx = c.esp;  // 005DDA9F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005DDAA1 mov [esp+0x20], esp
    Push(c, c.edx);  // 005DDAA5 push edx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 005DDAA6 mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011D5E0, 0x005DDAB0);  // 005DDAAB call 0x0011D5E0
    Push(c, c.ecx);  // 005DDAB0 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 005DDAB1 mov ecx, [esp+0x38]
    c.eax = c.esp;  // 005DDAB5 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005DDAB7 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 005DDABB mov [eax], ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005DDABD mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x005D5F20, 0x005DDAC7);  // 005DDAC2 call 0x005D5F20
    c.esp = c.esp + 0x24u;  // 005DDAC7 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 005DDACA lea ecx, [esp+0x18]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 005DDACE mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x005DDAD8);  // 005DDAD3 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005DDAD8 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005DDADC mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DDAE9);  // 005DDAE4 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005DDAE9 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005DDAED mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005DDAF4 add esp, 0x10
    return Ret(c);  // 005DDAF7 ret
}

// BroLvl_gela_RunOn_5DDCA0 (005DDCA0): calls ScriptString_Copy, BroLvl_gela_KickDoor, ScriptString_Release; an SEH frame
void BroLvl_gela_RunOn_5DDCA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DDCA0 push 0xFFFFFFFF
    Push(c, 0x35122Au);  // 005DDCA2 push 0x35122A
    c.eax = R32(c.fs_base);  // 005DDCA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DDCAD push eax
    W32(c.fs_base, c.esp);  // 005DDCAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005DDCB5 push ecx
    c.eax = 0x1u;  // 005DDCB6 mov eax, 0x01
    Push(c, c.eax);  // 005DDCBB push eax
    Push(c, c.ecx);  // 005DDCBC push ecx
    c.eax = c.esp + 0x38u;  // 005DDCBD lea eax, [esp+0x38]
    c.ecx = c.esp;  // 005DDCC1 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DDCC3 mov [esp+0x08], esp
    Push(c, c.eax);  // 005DDCC7 push eax
    W32(c.esp + 0x18u, 0x2u);  // 005DDCC8 mov dword ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D5E0, 0x005DDCD5);  // 005DDCD0 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x34u);  // 005DDCD5 mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x28u);  // 005DDCD9 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 005DDCDD push ecx
    c.ecx = R32(c.esp + 0x30u);  // 005DDCDE mov ecx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 005DDCE2 sub esp, 0x0C
    c.edx = c.esp;  // 005DDCE5 mov edx, esp
    W32(c.edx, c.eax);  // 005DDCE7 mov [edx], eax
    c.eax = R32(c.esp + 0x40u);  // 005DDCE9 mov eax, [esp+0x40]
    W32(c.edx + 0x4u, c.ecx);  // 005DDCED mov [edx+0x04], ecx
    Push(c, c.ecx);  // 005DDCF0 push ecx
    W32(c.edx + 0x8u, c.eax);  // 005DDCF1 mov [edx+0x08], eax
    c.edx = c.esp + 0x38u;  // 005DDCF4 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 005DDCF8 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005DDCFA mov [esp+0x48], esp
    Push(c, c.edx);  // 005DDCFE push edx
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 005DDCFF mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D5E0, 0x005DDD09);  // 005DDD04 call 0x0011D5E0
    Push(c, c.ecx);  // 005DDD09 push ecx
    c.eax = c.esp + 0x38u;  // 005DDD0A lea eax, [esp+0x38]
    c.ecx = c.esp;  // 005DDD0E mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 005DDD10 mov [esp+0x40], esp
    Push(c, c.eax);  // 005DDD14 push eax
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 005DDD15 mov byte ptr [esp+0x30], 0x04
    CallAt(c, 0x0011D5E0, 0x005DDD1F);  // 005DDD1A call 0x0011D5E0
    Push(c, c.ecx);  // 005DDD1F push ecx
    c.ecx = R32(c.esp + 0x38u);  // 005DDD20 mov ecx, [esp+0x38]
    c.eax = c.esp;  // 005DDD24 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005DDD26 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 005DDD2A mov [eax], ecx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 005DDD2C mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x005D5F20, 0x005DDD36);  // 005DDD31 call 0x005D5F20
    c.esp = c.esp + 0x24u;  // 005DDD36 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 005DDD39 lea ecx, [esp+0x18]
    W8(c.esp + 0xCu, uint8_t(0x1u));  // 005DDD3D mov byte ptr [esp+0x0C], 0x01
    CallAt(c, 0x0011D640, 0x005DDD47);  // 005DDD42 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005DDD47 lea ecx, [esp+0x1C]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 005DDD4B mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x005DDD55);  // 005DDD50 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 005DDD55 lea ecx, [esp+0x30]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005DDD59 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DDD66);  // 005DDD61 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005DDD66 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005DDD6A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005DDD71 add esp, 0x10
    return Ret(c);  // 005DDD74 ret
}

// BroLvl_gela_WaitTill_5B80F0 (005B80F0): the texts script_origin, building_fall; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9222F0, 0x9221DC, 0x922540; an SEH frame (the same code as BroLvl_prologue_WaitTill_41EDB0, 0x0041EDB0, of PROLOGUE)
void BroLvl_gela_WaitTill_5B80F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B80F0 push 0xFFFFFFFF
    Push(c, 0x34E94Cu);  // 005B80F2 push 0x34E94C
    c.eax = R32(c.fs_base);  // 005B80F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B80FD push eax
    W32(c.fs_base, c.esp);  // 005B80FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B8105 sub esp, 0x08
    Push(c, c.esi);  // 005B8108 push esi
    Push(c, 0x83AB88u);  // 005B8109 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 005B810E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B8117);  // 005B8112 call 0x0011EB50
    Push(c, 0x0u);  // 005B8117 push 0x00
    c.eax = c.esp + 0x24u;  // 005B8119 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005B811D push eax
    c.ecx = c.esp + 0xCu;  // 005B811E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B8122 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 005B8123 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x005B8131);  // 005B812B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005B8131 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 005B8134 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005B8138 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005B813A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8147);  // 005B8142 call 0x0011D640
    Push(c, 0x7F92ACu);  // 005B8147 push 0x7F92AC
    c.ecx = c.esp + 0xCu;  // 005B814C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005B8155);  // 005B8150 call 0x0011EB50
    Push(c, 0x0u);  // 005B8155 push 0x00
    Push(c, 0x0u);  // 005B8157 push 0x00
    Push(c, 0x75C3B1BCu);  // 005B8159 push 0x75C3B1BC
    c.edx = c.esp + 0x14u;  // 005B815E lea edx, [esp+0x14]
    Push(c, c.edx);  // 005B8162 push edx
    Push(c, c.esi);  // 005B8163 push esi
    W32(c.esp + 0x28u, 0x1u);  // 005B8164 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x005B8172);  // 005B816C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005B8172 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005B8175 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005B8179 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8186);  // 005B8181 call 0x0011D640
    c.eax = 0x75C3B1BCu;  // 005B8186 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 005B818B push eax
    Push(c, c.ecx);  // 005B818C push ecx
    c.eax = c.esp;  // 005B818D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005B818F mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005B8193 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005B819A);  // 005B8195 call 0x0011E570
    Push(c, c.esi);  // 005B819A push esi
    CallAt(c, R32(0x922540u), 0x005B81A1);  // 005B819B call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 005B81A1 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 005B81A5 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 005B81A8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B81AF pop esi
    c.esp = c.esp + 0x14u;  // 005B81B0 add esp, 0x14
    return Ret(c);  // 005B81B3 ret
}

// BroLvl_gela_WaitTill_5BB530 (005BB530): the texts script_origin, building_fall; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9222F0, 0x9221DC, 0x922540; an SEH frame (the same code as BroLvl_prologue_WaitTill_41EDB0, 0x0041EDB0, of PROLOGUE)
void BroLvl_gela_WaitTill_5BB530(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BB530 push 0xFFFFFFFF
    Push(c, 0x34ED66u);  // 005BB532 push 0x34ED66
    c.eax = R32(c.fs_base);  // 005BB537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BB53D push eax
    W32(c.fs_base, c.esp);  // 005BB53E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BB545 sub esp, 0x08
    Push(c, c.esi);  // 005BB548 push esi
    Push(c, 0x83AB88u);  // 005BB549 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 005BB54E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BB557);  // 005BB552 call 0x0011EB50
    Push(c, 0x0u);  // 005BB557 push 0x00
    c.eax = c.esp + 0x24u;  // 005BB559 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005BB55D push eax
    c.ecx = c.esp + 0xCu;  // 005BB55E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BB562 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 005BB563 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x005BB571);  // 005BB56B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005BB571 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 005BB574 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005BB578 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005BB57A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BB587);  // 005BB582 call 0x0011D640
    Push(c, 0x7F92ACu);  // 005BB587 push 0x7F92AC
    c.ecx = c.esp + 0xCu;  // 005BB58C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BB595);  // 005BB590 call 0x0011EB50
    Push(c, 0x0u);  // 005BB595 push 0x00
    Push(c, 0x0u);  // 005BB597 push 0x00
    Push(c, 0x75C3B1BCu);  // 005BB599 push 0x75C3B1BC
    c.edx = c.esp + 0x14u;  // 005BB59E lea edx, [esp+0x14]
    Push(c, c.edx);  // 005BB5A2 push edx
    Push(c, c.esi);  // 005BB5A3 push esi
    W32(c.esp + 0x28u, 0x1u);  // 005BB5A4 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BB5B2);  // 005BB5AC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BB5B2 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005BB5B5 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005BB5B9 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BB5C6);  // 005BB5C1 call 0x0011D640
    c.eax = 0x75C3B1BCu;  // 005BB5C6 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 005BB5CB push eax
    Push(c, c.ecx);  // 005BB5CC push ecx
    c.eax = c.esp;  // 005BB5CD mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005BB5CF mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005BB5D3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BB5DA);  // 005BB5D5 call 0x0011E570
    Push(c, c.esi);  // 005BB5DA push esi
    CallAt(c, R32(0x922540u), 0x005BB5E1);  // 005BB5DB call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 005BB5E1 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 005BB5E5 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 005BB5E8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BB5EF pop esi
    c.esp = c.esp + 0x14u;  // 005BB5F0 add esp, 0x14
    return Ret(c);  // 005BB5F3 ret
}

// BroLvl_gela_WaitTill_5BDAA0 (005BDAA0): the texts script_origin, building_fall; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9222F0, 0x9221DC, 0x922540; an SEH frame (the same code as BroLvl_prologue_WaitTill_41EDB0, 0x0041EDB0, of PROLOGUE)
void BroLvl_gela_WaitTill_5BDAA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BDAA0 push 0xFFFFFFFF
    Push(c, 0x34EF07u);  // 005BDAA2 push 0x34EF07
    c.eax = R32(c.fs_base);  // 005BDAA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BDAAD push eax
    W32(c.fs_base, c.esp);  // 005BDAAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BDAB5 sub esp, 0x08
    Push(c, c.esi);  // 005BDAB8 push esi
    Push(c, 0x83AB88u);  // 005BDAB9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 005BDABE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BDAC7);  // 005BDAC2 call 0x0011EB50
    Push(c, 0x0u);  // 005BDAC7 push 0x00
    c.eax = c.esp + 0x24u;  // 005BDAC9 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005BDACD push eax
    c.ecx = c.esp + 0xCu;  // 005BDACE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BDAD2 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 005BDAD3 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x005BDAE1);  // 005BDADB call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005BDAE1 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 005BDAE4 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005BDAE8 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005BDAEA mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BDAF7);  // 005BDAF2 call 0x0011D640
    Push(c, 0x7F92ACu);  // 005BDAF7 push 0x7F92AC
    c.ecx = c.esp + 0xCu;  // 005BDAFC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BDB05);  // 005BDB00 call 0x0011EB50
    Push(c, 0x0u);  // 005BDB05 push 0x00
    Push(c, 0x0u);  // 005BDB07 push 0x00
    Push(c, 0x75C3B1BCu);  // 005BDB09 push 0x75C3B1BC
    c.edx = c.esp + 0x14u;  // 005BDB0E lea edx, [esp+0x14]
    Push(c, c.edx);  // 005BDB12 push edx
    Push(c, c.esi);  // 005BDB13 push esi
    W32(c.esp + 0x28u, 0x1u);  // 005BDB14 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BDB22);  // 005BDB1C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BDB22 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005BDB25 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005BDB29 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BDB36);  // 005BDB31 call 0x0011D640
    c.eax = 0x75C3B1BCu;  // 005BDB36 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 005BDB3B push eax
    Push(c, c.ecx);  // 005BDB3C push ecx
    c.eax = c.esp;  // 005BDB3D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005BDB3F mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005BDB43 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BDB4A);  // 005BDB45 call 0x0011E570
    Push(c, c.esi);  // 005BDB4A push esi
    CallAt(c, R32(0x922540u), 0x005BDB51);  // 005BDB4B call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 005BDB51 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 005BDB55 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 005BDB58 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BDB5F pop esi
    c.esp = c.esp + 0x14u;  // 005BDB60 add esp, 0x14
    return Ret(c);  // 005BDB63 ret
}

// BroLvl_gela_WaitLoop_5C0E70 (005C0E70): a piece of FUN_005baf20 (+0x1D0); the texts stop searchlights; calls Scr_EndOnString, Scr_Wait; the script interface's 0x92222C, 0x922230, 0x9227A8; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_gela_WaitLoop_5BB0F0, 0x005BB0F0, of GELA)
void BroLvl_gela_WaitLoop_5C0E70(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921EBCu);  // 005C0E70 mov eax, [0x00921EBC]
    c.esp = c.esp - 0x18u;  // 005C0E75 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 005C0E7A push esi
    Push(c, c.edi);  // 005C0E7B push edi
    if (ua != 0) {  // 005C0E7C jz 0x005C0E83
        c.ecx = c.eax + 0x4u;  // 005C0E7E lea ecx, [eax+0x04]
        goto loc_005C0E85;  // 005C0E81 jmp 0x005C0E85
    }
    c.ecx = 0u;  // 005C0E83 xor ecx, ecx
loc_005C0E85:
    Push(c, 0x808AF4u);  // 005C0E85 push 0x808AF4
    Push(c, c.ecx);  // 005C0E8A push ecx
    c.ecx = R32(c.ecx);  // 005C0E8B mov ecx, [ecx]
    c.eax = c.esp;  // 005C0E8D mov eax, esp
    W32(c.eax, c.ecx);  // 005C0E8F mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005C0E96);  // 005C0E91 call 0x0011D930
    Push(c, 0x2u);  // 005C0E96 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005C0E9E);  // 005C0E98 call [0x0092222C]
    Push(c, 0x40400000u);  // 005C0E9E push 0x40400000
    c.esi = c.eax;  // 005C0EA3 mov esi, eax
    CallAt(c, R32(0x922230u), 0x005C0EAB);  // 005C0EA5 call [0x00922230]
    FstpF(c, c.esp + 0xCu);  // 005C0EAB fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 005C0EAF add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x005C0EB7);  // 005C0EB2 call 0x0011E4F0
    c.edi = R32(c.esp + 0x28u);  // 005C0EB7 mov edi, [esp+0x28]
loc_005C0EBB:
    c.xmm[0] = X86Xmm{};  // 005C0EBB xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 005C0EBE add esp, 0x04
    ua = c.esi;
    Push(c, 0x40400000u);  // 005C0EC3 push 0x40400000
    Push(c, 0x40400000u);  // 005C0EC8 push 0x40400000
    Push(c, 0x41000000u);  // 005C0ECD push 0x41000000
    if (ua == 0) {  // 005C0ED2 jnz 0x005C0F0E
        c.edx = c.esp + 0x14u;  // 005C0ED4 lea edx, [esp+0x14]
        Push(c, c.edx);  // 005C0ED8 push edx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C0ED9 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C0EDF movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x808AF0u));  // 005C0EE5 movss xmm0, dword ptr [0x00808AF0]
        Push(c, c.edi);  // 005C0EED push edi
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C0EEE movss [esp+0x24], xmm0
        CallAt(c, R32(0x9227A8u), 0x005C0EFA);  // 005C0EF4 call [0x009227A8]
        c.esp = c.esp + 0x14u;  // 005C0EFA add esp, 0x14
        Push(c, 0x41040000u);  // 005C0EFD push 0x41040000
        c.esi = 0x1u;  // 005C0F02 mov esi, 0x01
        CallAt(c, 0x0011E4F0, 0x005C0F0C);  // 005C0F07 call 0x0011E4F0
        goto loc_005C0EBB;  // 005C0F0C jmp 0x005C0EBB
    }
    c.eax = c.esp + 0x20u;  // 005C0F0E lea eax, [esp+0x20]
    Push(c, c.eax);  // 005C0F12 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C0F13 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C0F19 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83F09Cu));  // 005C0F1F movss xmm0, dword ptr [0x0083F09C]
    Push(c, c.edi);  // 005C0F27 push edi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005C0F28 movss [esp+0x30], xmm0
    CallAt(c, R32(0x9227A8u), 0x005C0F34);  // 005C0F2E call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 005C0F34 add esp, 0x14
    Push(c, 0x41040000u);  // 005C0F37 push 0x41040000
    c.esi = 0u;  // 005C0F3C xor esi, esi
    CallAt(c, 0x0011E4F0, 0x005C0F43);  // 005C0F3E call 0x0011E4F0
    goto loc_005C0EBB;  // 005C0F43 jmp 0x005C0EBB
}

// BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_RunOn_5D0BC0 (005D0BC0): calls DynArray_Resize, ScriptString_Copy, Call178280_Args_179230, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_BroScr_AnimLoopAtNodeArrayCall_PROLOGUE_RunOn_430E20, 0x00430E20, of PROLOGUE)
void BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_RunOn_5D0BC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D0BC0 push 0xFFFFFFFF
    Push(c, 0x35041Fu);  // 005D0BC2 push 0x35041F
    c.eax = R32(c.fs_base);  // 005D0BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D0BCD push eax
    W32(c.fs_base, c.esp);  // 005D0BCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005D0BD5 sub esp, 0x0C
    Push(c, c.ebx);  // 005D0BD8 push ebx
    c.ebx = 0u;  // 005D0BD9 xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 005D0BDB mov [esp+0x18], ebx
    W32(c.esp + 0x4u, c.ebx);  // 005D0BDF mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 005D0BE3 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 005D0BE7 mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 005D0BEB push 0x04
    Push(c, 0x1u);  // 005D0BED push 0x01
    c.ecx = c.esp + 0xCu;  // 005D0BEF lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 005D0BF3 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x005D0BFD);  // 005D0BF8 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 005D0BFD mov ecx, [esp+0x24]
    c.eax = R32(c.esp + 0x4u);  // 005D0C01 mov eax, [esp+0x04]
    c.edx = R32(c.esp + 0x38u);  // 005D0C05 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 005D0C09 push ecx
    W32(c.eax, c.ecx);  // 005D0C0A mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 005D0C0C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 005D0C10 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005D0C12 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005D0C16 mov [eax], edx
    c.eax = R32(c.esp + 0x38u);  // 005D0C18 mov eax, [esp+0x38]
    Push(c, c.eax);  // 005D0C1C push eax
    Push(c, c.ecx);  // 005D0C1D push ecx
    Push(c, c.ecx);  // 005D0C1E push ecx
    c.edx = c.esp + 0x3Cu;  // 005D0C1F lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 005D0C23 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005D0C25 mov [esp+0x34], esp
    Push(c, c.edx);  // 005D0C29 push edx
    CallAt(c, 0x0011D5E0, 0x005D0C2F);  // 005D0C2A call 0x0011D5E0
    c.eax = R32(c.esp + 0x38u);  // 005D0C2F mov eax, [esp+0x38]
    Push(c, c.eax);  // 005D0C33 push eax
    c.ecx = c.esp + 0x18u;  // 005D0C34 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005D0C38 push ecx
    c.edx = c.esp + 0x38u;  // 005D0C39 lea edx, [esp+0x38]
    Push(c, c.edx);  // 005D0C3D push edx
    CallAt(c, 0x00179230, 0x005D0C43);  // 005D0C3E call 0x00179230
    c.eax = R32(c.esp + 0x20u);  // 005D0C43 mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 005D0C47 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 005D0C4C mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 005D0C50 jz 0x005D0C5B
        Push(c, c.eax);  // 005D0C52 push eax
        CallAt(c, 0x002F5E10, 0x005D0C58);  // 005D0C53 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D0C58 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 005D0C5B lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005D0C5F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D0C6C);  // 005D0C67 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005D0C6C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005D0C70 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D0C77 pop ebx
    c.esp = c.esp + 0x18u;  // 005D0C78 add esp, 0x18
    return Ret(c);  // 005D0C7B ret
}

// BroLvl_gela_DukwBowSplash_RunOnLoop_5C8420 (005C8420): the texts reached_end_node, movedone, bow_splash, dukw_bowsplash; calls Scr_EndOnString, ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_gela_DukwBowSplash_RunOnLoop_5C8350, 0x005C8350, of GELA)
void BroLvl_gela_DukwBowSplash_RunOnLoop_5C8420(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C8420 push 0xFFFFFFFF
    Push(c, 0x34F9D5u);  // 005C8422 push 0x34F9D5
    c.eax = R32(c.fs_base);  // 005C8427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C842D push eax
    W32(c.fs_base, c.esp);  // 005C842E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C8435 sub esp, 0x08
    Push(c, c.esi);  // 005C8438 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 005C8439 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 005C843D push edi
    Push(c, 0x83ABFCu);  // 005C843E push 0x83ABFC
    Push(c, c.ecx);  // 005C8443 push ecx
    c.eax = c.esp;  // 005C8444 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005C8446 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005C844A mov [eax], esi
    CallAt(c, 0x0011D930, 0x005C8451);  // 005C844C call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005C8451 add esp, 0x08
    Push(c, 0x83AC7Cu);  // 005C8454 push 0x83AC7C
    Push(c, c.ecx);  // 005C8459 push ecx
    c.eax = c.esp;  // 005C845A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005C845C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005C8460 mov [eax], esi
    CallAt(c, 0x0011D930, 0x005C8467);  // 005C8462 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005C8467 add esp, 0x08
    Push(c, 0x0u);  // 005C846A push 0x00
    c.ecx = c.esp + 0x24u;  // 005C846C lea ecx, [esp+0x24]
    CallAt(c, 0x0011D5D0, 0x005C8475);  // 005C8470 call 0x0011D5D0
    W32(c.esp + 0x18u, 0x0u);  // 005C8475 mov dword ptr [esp+0x18], 0x00
    c.edi = 0xADC1542Du;  // 005C847D mov edi, 0xADC1542D
loc_005C8482:
    c.eax = c.esp + 0x20u;  // 005C8482 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005C8486 push eax
    Push(c, c.edi);  // 005C8487 push edi
    Push(c, c.ecx);  // 005C8488 push ecx
    c.eax = c.esp;  // 005C8489 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005C848B mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005C848F mov [eax], esi
    CallAt(c, 0x004B14F0, 0x005C8496);  // 005C8491 call 0x004B14F0
    c.ecx = c.esp + 0x2Cu;  // 005C8496 lea ecx, [esp+0x2C]
    Push(c, 0x80A340u);  // 005C849A push 0x80A340
    Push(c, c.ecx);  // 005C849F push ecx
    CallAt(c, 0x0011D7C0, 0x005C84A5);  // 005C84A0 call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 005C84A5 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_005C8482;  // 005C84AA jz 0x005C8482
    Push(c, 0x80A34Cu);  // 005C84AC push 0x80A34C
    c.ecx = c.esp + 0xCu;  // 005C84B1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C84BA);  // 005C84B5 call 0x0011EB50
    Push(c, 0x0u);  // 005C84BA push 0x00
    Push(c, 0x0u);  // 005C84BC push 0x00
    Push(c, 0x0u);  // 005C84BE push 0x00
    c.edx = c.esp + 0x14u;  // 005C84C0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005C84C4 push edx
    Push(c, c.esi);  // 005C84C5 push esi
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 005C84C6 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221DCu), 0x005C84D1);  // 005C84CB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C84D1 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005C84D4 lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 005C84D8 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x005C84E2);  // 005C84DD call 0x0011D640
    goto loc_005C8482;  // 005C84E2 jmp 0x005C8482
}

// BroLvl_gela_WaitLoop_5DD24A (005DD24A): a piece of FUN_005dc4f0 (+0x8A); calls Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x922230, 0x922928, 0x92216C; a loop (the same code as BroLvl_gela_WaitLoop_5DC57A, 0x005DC57A, of GELA)
void BroLvl_gela_WaitLoop_5DD24A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 005DD24A lea ebx, [ebx]
loc_005DD250:
    Push(c, 0x3E99999Au);  // 005DD250 push 0x3E99999A
    CallAt(c, R32(0x922230u), 0x005DD25B);  // 005DD255 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005DD25B fadd [0x0083EC44]
    FstpF(c, c.esp);  // 005DD261 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005DD269);  // 005DD264 call 0x0011E4F0
    c.eax = R32(c.esp + 0x20u);  // 005DD269 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005DD26D add esp, 0x04
    if (c.esi >= c.eax) {  // 005DD272 jb 0x005DD285
        c.eax = c.esi + 0x1u;  // 005DD274 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005DD277 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005DD27A push ecx
        Push(c, c.eax);  // 005DD27B push eax
        c.ecx = c.esp + 0x1Cu;  // 005DD27C lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005DD285);  // 005DD280 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 005DD285 mov edx, [esp+0x14]
    c.edi = R32(c.edx + c.esi * 4);  // 005DD289 mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 005DD28C lea eax, [edx+esi*4]
    Push(c, 0x14u);  // 005DD28F push 0x14
    CallAt(c, R32(0x922928u), 0x005DD297);  // 005DD291 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DD297 add esp, 0x04
    if (c.eax != c.ebx) {  // 005DD29C jz 0x005DD2B7
        W32(c.eax, 0x7F8FA0u);  // 005DD29E mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x5D50E0u);  // 005DD2A4 mov dword ptr [eax+0x04], 0x5D50E0
        W32(c.eax + 0x8u, c.edi);  // 005DD2AB mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 005DD2AE mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ebp);  // 005DD2B2 mov [eax+0x10], ebp
        goto loc_005DD2B9;  // 005DD2B5 jmp 0x005DD2B9
    }
    c.eax = 0u;  // 005DD2B7 xor eax, eax
loc_005DD2B9:
    Push(c, c.ebx);  // 005DD2B9 push ebx
    Push(c, c.eax);  // 005DD2BA push eax
    Push(c, c.edi);  // 005DD2BB push edi
    Push(c, c.ebx);  // 005DD2BC push ebx
    Push(c, c.ebx);  // 005DD2BD push ebx
    Push(c, c.ebx);  // 005DD2BE push ebx
    CallAt(c, R32(0x92216Cu), 0x005DD2C5);  // 005DD2BF call [0x0092216C]
    c.edx = R32(c.esp + 0x34u);  // 005DD2C5 mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005DD2C9 add esp, 0x18
    c.esi = c.esi + 1u;  // 005DD2CC inc esi
    c.eax = 0u;  // 005DD2CD xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 005DD2D1 setl al
    if (c.eax != c.ebx) goto loc_005DD250;  // 005DD2D6 jnz 0x005DD250
    c.eax = R32(c.esp + 0x14u);  // 005DD2DC mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005DD2E2 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 005DD2EA jz 0x005DD2F5
        Push(c, c.eax);  // 005DD2EC push eax
        CallAt(c, 0x002F5E10, 0x005DD2F2);  // 005DD2ED call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DD2F2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 005DD2F5 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005DD2F9 pop edi
    c.esi = Pop(c);  // 005DD2FA pop esi
    c.ebp = Pop(c);  // 005DD2FB pop ebp
    W32(c.fs_base, c.ecx);  // 005DD2FC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DD303 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005DD304 add esp, 0x1C
    return Ret(c);  // 005DD307 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BB0F0) { decomp::BroLvl_gela_WaitLoop_5BB0F0(ctx); }
DECOMP_FUNC(005BE1F0) { decomp::BroLvl_gela_Wait_5BE1F0(ctx); }
DECOMP_FUNC(005BE504) { decomp::BroLvl_gela_FarCruiser_WaitLoop_5BE504(ctx); }
DECOMP_FUNC(005BE50D) { decomp::BroLvl_gela_FarCruiser_WaitLoop_5BE50D(ctx); }
DECOMP_FUNC(005BED80) { decomp::BroLvl_gela_Event1MinesLines_WaitLoop_5BED80(ctx); }
DECOMP_FUNC(005BF760) { decomp::BroLvl_gela_WaitTill_5BF760(ctx); }
DECOMP_FUNC(005BF840) { decomp::BroLvl_gela_RunOnLoop_5BF840(ctx); }
DECOMP_FUNC(005C31A0) { decomp::BroLvl_gela_DelayedTriggerOff_WaitTill_5C31A0(ctx); }
DECOMP_FUNC(005C8350) { decomp::BroLvl_gela_DukwBowSplash_RunOnLoop_5C8350(ctx); }
DECOMP_FUNC(005C9490) { decomp::BroLvl_gela_WaitLoop_5C9490(ctx); }
DECOMP_FUNC(005D5800) { decomp::BroLvl_gela_RunOn_5D5800(ctx); }
DECOMP_FUNC(005D66B0) { decomp::BroLvl_gela_Wait_5D66B0(ctx); }
DECOMP_FUNC(005DA490) { decomp::BroLvl_gela_PillboxCDoor_RunOn_5DA490(ctx); }
DECOMP_FUNC(005DBEF0) { decomp::BroLvl_gela_RunOn_5DBEF0(ctx); }
DECOMP_FUNC(005DC0F0) { decomp::BroLvl_gela_RunOn_5DC0F0(ctx); }
DECOMP_FUNC(005DC57A) { decomp::BroLvl_gela_WaitLoop_5DC57A(ctx); }
DECOMP_FUNC(005DDA30) { decomp::BroLvl_gela_RunOn_5DDA30(ctx); }
DECOMP_FUNC(005DDCA0) { decomp::BroLvl_gela_RunOn_5DDCA0(ctx); }
DECOMP_FUNC(005B80F0) { decomp::BroLvl_gela_WaitTill_5B80F0(ctx); }
DECOMP_FUNC(005BB530) { decomp::BroLvl_gela_WaitTill_5BB530(ctx); }
DECOMP_FUNC(005BDAA0) { decomp::BroLvl_gela_WaitTill_5BDAA0(ctx); }
DECOMP_FUNC(005C0E70) { decomp::BroLvl_gela_WaitLoop_5C0E70(ctx); }
DECOMP_FUNC(005D0BC0) { decomp::BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_RunOn_5D0BC0(ctx); }
DECOMP_FUNC(005C8420) { decomp::BroLvl_gela_DukwBowSplash_RunOnLoop_5C8420(ctx); }
DECOMP_FUNC(005DD24A) { decomp::BroLvl_gela_WaitLoop_5DD24A(ctx); }
