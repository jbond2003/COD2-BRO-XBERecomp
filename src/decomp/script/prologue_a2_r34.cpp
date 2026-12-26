// script / PROLOGUE mission section, agent 2 round 34: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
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

// BroLvl_prologue_WaitTill_GetOrigin (0041CD00): calls Scr_WaitTill, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage
void BroLvl_prologue_WaitTill_GetOrigin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0041CD00 sub esp, 0x18
    Push(c, c.esi);  // 0041CD03 push esi
    c.esi = R32(c.esp + 0x20u);  // 0041CD04 mov esi, [esp+0x20]
    c.eax = 0x32304Cu;  // 0041CD08 mov eax, 0x32304C
    Push(c, c.eax);  // 0041CD0D push eax
    Push(c, c.ecx);  // 0041CD0E push ecx
    c.eax = c.esp;  // 0041CD0F mov eax, esp
    W32(c.eax, c.esi);  // 0041CD11 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041CD18);  // 0041CD13 call 0x0011E570
    c.eax = c.esp + 0x18u;  // 0041CD18 lea eax, [esp+0x18]
    Push(c, c.esi);  // 0041CD1C push esi
    Push(c, c.eax);  // 0041CD1D push eax
    CallAt(c, R32(0x922B20u), 0x0041CD24);  // 0041CD1E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041CD24 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0041CD26 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041CD2A mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0041CD2D mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0041CD31 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0041CD34 push esi
    W32(c.esp + 0x20u, c.eax);  // 0041CD35 mov [esp+0x20], eax
    CallAt(c, R32(0x922B90u), 0x0041CD3F);  // 0041CD39 call [0x00922B90]
    c.esp = c.esp + 0x14u;  // 0041CD3F add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0041CD42 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0041CD46 push ecx
    c.eax = c.eax + 0x32u;  // 0041CD47 add eax, 0x32
    Push(c, c.ecx);  // 0041CD4A push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0041CD4B cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0041CD4F movss [esp], xmm0
    Push(c, c.esi);  // 0041CD54 push esi
    CallAt(c, R32(0x922558u), 0x0041CD5B);  // 0041CD55 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0041CD5B add esp, 0x0C
    c.esi = Pop(c);  // 0041CD5E pop esi
    c.esp = c.esp + 0x18u;  // 0041CD5F add esp, 0x18
    return Ret(c);  // 0041CD62 ret
}

// BroLvl_prologue_GetOrigin_Wait (0041D290): calls the script interface's ScrEnt_GetOrigin, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Delete
void BroLvl_prologue_GetOrigin_Wait(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 0041D290 sub esp, 0x18
    Push(c, c.esi);  // 0041D293 push esi
    c.esi = R32(c.esp + 0x20u);  // 0041D294 mov esi, [esp+0x20]
    c.eax = c.esp + 0x10u;  // 0041D298 lea eax, [esp+0x10]
    Push(c, c.esi);  // 0041D29C push esi
    Push(c, c.eax);  // 0041D29D push eax
    CallAt(c, R32(0x922B20u), 0x0041D2A4);  // 0041D29E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041D2A4 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0041D2A6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0041D2A9 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0041D2AC mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0041D2B0 movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0041D2B6 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x7F4EA4u);
    W32(c.esp + 0x4u, c.ecx);  // 0041D2C0 mov [esp+0x04], ecx
    W32(c.esp + 0x8u, c.edx);  // 0041D2C4 mov [esp+0x08], edx
    if (!(fa > fb)) goto loc_0041D30C;  // 0041D2C8 jbe 0x0041D30C
    c.ebx = c.ebx;  // 0041D2CA lea ebx, [ebx]
loc_0041D2D0:
    Push(c, 0x3E800000u);  // 0041D2D0 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0041D2DA);  // 0041D2D5 call 0x0011E4F0
    c.ecx = c.esp + 0x14u;  // 0041D2DA lea ecx, [esp+0x14]
    Push(c, c.esi);  // 0041D2DE push esi
    Push(c, c.ecx);  // 0041D2DF push ecx
    CallAt(c, R32(0x922B20u), 0x0041D2E6);  // 0041D2E0 call [0x00922B20]
    c.edx = R32(c.eax);  // 0041D2E6 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0041D2E8 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.edx);  // 0041D2EB mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 0041D2EF mov edx, [eax+0x08]
    W32(c.esp + 0x18u, c.edx);  // 0041D2F2 mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0041D2F6 movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0041D2FC add esp, 0x0C
    fa = c.xmm[0].f[0]; fb = F(0x7F4EA4u);
    W32(c.esp + 0x8u, c.ecx);  // 0041D306 mov [esp+0x08], ecx
    if (fa > fb) goto loc_0041D2D0;  // 0041D30A jnbe 0x0041D2D0
loc_0041D30C:
    Push(c, c.esi);  // 0041D30C push esi
    CallAt(c, R32(0x922540u), 0x0041D313);  // 0041D30D call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0041D313 add esp, 0x04
    c.esi = Pop(c);  // 0041D316 pop esi
    c.esp = c.esp + 0x18u;  // 0041D317 add esp, 0x18
    return Ret(c);  // 0041D31A ret
}

// BroLvl_prologue_PlaySound_Wait (0041DE70): calls the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound; in an SEH frame, its script strings released
void BroLvl_prologue_PlaySound_Wait(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041DE70 push 0xFFFFFFFF
    Push(c, 0x33B320u);  // 0041DE72 push 0x33B320
    c.eax = R32(c.fs_base);  // 0041DE77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041DE7D push eax
    W32(c.fs_base, c.esp);  // 0041DE7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0041DE85 sub esp, 0x08
    Push(c, c.esi);  // 0041DE88 push esi
    Push(c, 0x7F4FACu);  // 0041DE89 push 0x7F4FAC
    c.ecx = c.esp + 0x8u;  // 0041DE8E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0041DE97);  // 0041DE92 call 0x0011EB50
    c.esi = R32(c.esp + 0x1Cu);  // 0041DE97 mov esi, [esp+0x1C]
    Push(c, 0x0u);  // 0041DE9B push 0x00
    Push(c, 0x0u);  // 0041DE9D push 0x00
    Push(c, 0x64u);  // 0041DE9F push 0x64
    c.eax = c.esp + 0x10u;  // 0041DEA1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0041DEA5 push eax
    Push(c, c.esi);  // 0041DEA6 push esi
    W32(c.esp + 0x28u, 0x0u);  // 0041DEA7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x0041DEB5);  // 0041DEAF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041DEB5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0041DEB8 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0041DEBC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041DEC9);  // 0041DEC4 call 0x0011D640
    Push(c, 0x40400000u);  // 0041DEC9 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0041DED3);  // 0041DECE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041DED3 add esp, 0x04
    Push(c, 0x7F4FACu);  // 0041DED6 push 0x7F4FAC
    c.ecx = c.esp + 0xCu;  // 0041DEDB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0041DEE4);  // 0041DEDF call 0x0011EB50
    Push(c, 0x0u);  // 0041DEE4 push 0x00
    Push(c, 0x0u);  // 0041DEE6 push 0x00
    Push(c, 0x4Bu);  // 0041DEE8 push 0x4B
    c.ecx = c.esp + 0x14u;  // 0041DEEA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0041DEEE push ecx
    Push(c, c.esi);  // 0041DEEF push esi
    W32(c.esp + 0x28u, 0x1u);  // 0041DEF0 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x0041DEFE);  // 0041DEF8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041DEFE add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0041DF01 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0041DF05 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041DF12);  // 0041DF0D call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0041DF12 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 0041DF16 pop esi
    W32(c.fs_base, c.ecx);  // 0041DF17 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0041DF1E add esp, 0x14
    return Ret(c);  // 0041DF21 ret
}

// BroLvl_prologue_RandomInt_MoveTo (0041E5CD): calls the script interface's Scr_RandomInt, the script interface's GScr_MoveTo, Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait
void BroLvl_prologue_RandomInt_MoveTo(X86Context& c) {
    c.ecx = c.ecx;  // 0041E5CD lea ecx, [ecx]
loc_0041E5D0:
    Push(c, 0x2u);  // 0041E5D0 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0041E5D8);  // 0041E5D2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0041E5D8 add esp, 0x04
    if (c.eax == 0) {  // 0041E5DD jnz 0x0041E61F
        LoadSS(c, 0, R32(0x7F5088u));  // 0041E5DF movss xmm0, dword ptr [0x007F5088]
        Push(c, 0x3ECCCCCDu);  // 0041E5E7 push 0x3ECCCCCD
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0041E5EC movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(0x7F4DC0u));  // 0041E5F2 movss xmm0, dword ptr [0x007F4DC0]
        Push(c, 0x3F000000u);  // 0041E5FA push 0x3F000000
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0041E5FF movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(0x7F5084u));  // 0041E605 movss xmm0, dword ptr [0x007F5084]
        Push(c, 0x40533333u);  // 0041E60D push 0x40533333
        c.ecx = c.esp + 0x10u;  // 0041E612 lea ecx, [esp+0x10]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041E616 movss [esp+0x18], xmm0
        Push(c, c.ecx);  // 0041E61C push ecx
        goto loc_0041E662;  // 0041E61D jmp 0x0041E662
    }
    if (c.eax != 0x1u) goto loc_0041E676;  // 0041E622 jnz 0x0041E676
    LoadSS(c, 0, R32(0x7F5080u));  // 0041E624 movss xmm0, dword ptr [0x007F5080]
    Push(c, 0x3ECCCCCDu);  // 0041E62C push 0x3ECCCCCD
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0041E631 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7F4D58u));  // 0041E637 movss xmm0, dword ptr [0x007F4D58]
    Push(c, 0x3F000000u);  // 0041E63F push 0x3F000000
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041E644 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7F507Cu));  // 0041E64A movss xmm0, dword ptr [0x007F507C]
    Push(c, 0x40533333u);  // 0041E652 push 0x40533333
    c.edx = c.esp + 0x1Cu;  // 0041E657 lea edx, [esp+0x1C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041E65B movss [esp+0x24], xmm0
    Push(c, c.edx);  // 0041E661 push edx
loc_0041E662:
    Push(c, c.esi);  // 0041E662 push esi
    CallAt(c, R32(0x922794u), 0x0041E669);  // 0041E663 call [0x00922794]
    Push(c, 0x40000000u);  // 0041E669 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0041E673);  // 0041E66E call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 0041E673 add esp, 0x18
loc_0041E676:
    Push(c, 0x40133333u);  // 0041E676 push 0x40133333
    CallAt(c, R32(0x922230u), 0x0041E681);  // 0041E67B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7F39B4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041E681 fadd [0x007F39B4]
    FstpF(c, c.esp);  // 0041E687 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0041E68F);  // 0041E68A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E68F add esp, 0x04
    goto loc_0041E5D0;  // 0041E692 jmp 0x0041E5D0
}

// BroLvl_prologue_GetEntArray_PlaySound (004201D0): calls the script interface's GScr_GetEntArray, the script interface's GScr_PlaySound, Scr_WaitTill, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_prologue_GetEntArray_PlaySound(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004201D0 push 0xFFFFFFFF
    Push(c, 0x33B518u);  // 004201D2 push 0x33B518
    c.eax = R32(c.fs_base);  // 004201D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004201DD push eax
    W32(c.fs_base, c.esp);  // 004201DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004201E5 push ecx
    Push(c, c.esi);  // 004201E6 push esi
    Push(c, 0x0u);  // 004201E7 push 0x00
    Push(c, 0x0u);  // 004201E9 push 0x00
    Push(c, 0x0u);  // 004201EB push 0x00
    c.eax = c.esp + 0x28u;  // 004201ED lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004201F1 push 0xD786B4C
    Push(c, c.eax);  // 004201F6 push eax
    W32(c.esp + 0x24u, 0x1u);  // 004201F7 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221C4u), 0x00420205);  // 004201FF call [0x009221C4]
    Push(c, 0x0u);  // 00420205 push 0x00
    Push(c, 0x0u);  // 00420207 push 0x00
    Push(c, 0x75C3B1BCu);  // 00420209 push 0x75C3B1BC
    c.ecx = c.esp + 0x40u;  // 0042020E lea ecx, [esp+0x40]
    c.esi = c.eax;  // 00420212 mov esi, eax
    Push(c, c.ecx);  // 00420214 push ecx
    Push(c, c.esi);  // 00420215 push esi
    CallAt(c, R32(0x9221DCu), 0x0042021C);  // 00420216 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 0042021C add esp, 0x28
    c.eax = 0x75C3B1BCu;  // 0042021F mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 00420224 push eax
    Push(c, c.ecx);  // 00420225 push ecx
    c.eax = c.esp;  // 00420226 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00420228 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0042022C mov [eax], esi
    CallAt(c, 0x0011E570, 0x00420233);  // 0042022E call 0x0011E570
    Push(c, c.esi);  // 00420233 push esi
    CallAt(c, R32(0x922540u), 0x0042023A);  // 00420234 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0042023A add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 0042023D lea ecx, [esp+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00420241 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0042024B);  // 00420246 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0042024B lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0042024F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042025C);  // 00420257 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0042025C mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00420260 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00420267 pop esi
    c.esp = c.esp + 0x10u;  // 00420268 add esp, 0x10
    return Ret(c);  // 0042026B ret
}

// BroLvl_prologue_Call178280_Args_179230_Free (00430B00): calls Call178280_Args_179230, Scr_Free; in an SEH frame, its script strings released
void BroLvl_prologue_Call178280_Args_179230_Free(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00430B00 push 0xFFFFFFFF
    Push(c, 0x33C09Eu);  // 00430B02 push 0x33C09E
    c.eax = R32(c.fs_base);  // 00430B07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00430B0D push eax
    W32(c.fs_base, c.esp);  // 00430B0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00430B15 push ecx
    c.edx = R32(c.esp + 0x30u);  // 00430B16 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 00430B1A push ecx
    c.ecx = R32(c.esp + 0x38u);  // 00430B1B mov ecx, [esp+0x38]
    c.eax = c.esp;  // 00430B1F mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00430B21 mov [esp+0x04], esp
    Push(c, c.edx);  // 00430B25 push edx
    W32(c.eax, c.ecx);  // 00430B26 mov [eax], ecx
    c.eax = R32(c.esp + 0x34u);  // 00430B28 mov eax, [esp+0x34]
    Push(c, c.eax);  // 00430B2C push eax
    Push(c, c.ecx);  // 00430B2D push ecx
    c.edx = c.esp + 0x38u;  // 00430B2E lea edx, [esp+0x38]
    c.ecx = c.esp;  // 00430B32 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00430B34 mov [esp+0x44], esp
    Push(c, c.edx);  // 00430B38 push edx
    W32(c.esp + 0x20u, 0x1u);  // 00430B39 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x00430B46);  // 00430B41 call 0x0011D5E0
    c.eax = R32(c.esp + 0x34u);  // 00430B46 mov eax, [esp+0x34]
    Push(c, c.eax);  // 00430B4A push eax
    c.ecx = c.esp + 0x2Cu;  // 00430B4B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00430B4F push ecx
    c.edx = c.esp + 0x2Cu;  // 00430B50 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00430B54 push edx
    CallAt(c, 0x00179230, 0x00430B5A);  // 00430B55 call 0x00179230
    c.eax = R32(c.esp + 0x34u);  // 00430B5A mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 00430B5E add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00430B63 mov byte ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00430B68 jz 0x00430B73
        Push(c, c.eax);  // 00430B6A push eax
        CallAt(c, 0x002F5E10, 0x00430B70);  // 00430B6B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00430B70 add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 00430B73 lea ecx, [esp+0x28]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00430B77 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00430B84);  // 00430B7F call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00430B84 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00430B88 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00430B8F add esp, 0x10
    return Ret(c);  // 00430B92 ret
}

// BroLvl_prologue_RandomInt_DynArray_Resize (00431E30): calls the script interface's Scr_RandomInt, DynArray_Resize, 0x427BD0
void BroLvl_prologue_RandomInt_DynArray_Resize(X86Context& c) {
    c.eax = R32(0x921CBCu);  // 00431E30 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x888u);  // 00431E35 mov eax, [eax+0x888]
    Push(c, c.esi);  // 00431E3B push esi
    Push(c, c.edi);  // 00431E3C push edi
    Push(c, c.eax);  // 00431E3D push eax
    CallAt(c, R32(0x92222Cu), 0x00431E44);  // 00431E3E call [0x0092222C]
    c.edi = R32(0x921CBCu);  // 00431E44 mov edi, [0x00921CBC]
    c.edi = c.edi + 0x880u;  // 00431E4A add edi, 0x880
    c.esi = c.eax;  // 00431E50 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 00431E52 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 00431E55 add esp, 0x04
    if (c.esi >= c.eax) {  // 00431E5A jb 0x00431E6B
        c.edx = c.esi + 0x4u;  // 00431E5C lea edx, [esi+0x04]
        Push(c, c.edx);  // 00431E5F push edx
        c.eax = c.esi + 0x1u;  // 00431E60 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00431E63 push eax
        c.ecx = c.edi;  // 00431E64 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00431E6B);  // 00431E66 call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 00431E6B mov ecx, [edi]
    c.edx = R32(c.esp + 0x14u);  // 00431E6D mov edx, [esp+0x14]
    c.eax = c.ecx + c.esi * 4;  // 00431E71 lea eax, [ecx+esi*4]
    c.ecx = R32(c.esp + 0x10u);  // 00431E74 mov ecx, [esp+0x10]
    c.eax = R32(c.eax);  // 00431E78 mov eax, [eax]
    Push(c, c.edx);  // 00431E7A push edx
    Push(c, c.ecx);  // 00431E7B push ecx
    Push(c, c.ecx);  // 00431E7C push ecx
    c.ecx = c.esp;  // 00431E7D mov ecx, esp
    W32(c.ecx, c.eax);  // 00431E7F mov [ecx], eax
    CallAt(c, 0x00427BD0, 0x00431E86);  // 00431E81 call 0x00427BD0
    c.esp = c.esp + 0xCu;  // 00431E86 add esp, 0x0C
    c.edi = Pop(c);  // 00431E89 pop edi
    c.esi = Pop(c);  // 00431E8A pop esi
    return Ret(c);  // 00431E8B ret
}

// BroLvl_prologue_SpawnGroup_437A90 (00437A90): calls BroLvl_prologue_SpawnGroup; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_SpawnGroup_437A90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00437A90 push 0xFFFFFFFF
    Push(c, 0x33C771u);  // 00437A92 push 0x33C771
    c.eax = R32(c.fs_base);  // 00437A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00437A9D push eax
    W32(c.fs_base, c.esp);  // 00437A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00437AA5 sub esp, 0x08
    Push(c, c.ecx);  // 00437AA8 push ecx
    W32(c.esp + 0x4u, c.esp);  // 00437AA9 mov [esp+0x04], esp
    c.eax = c.esp;  // 00437AAD mov eax, esp
    Push(c, c.ecx);  // 00437AAF push ecx
    c.ecx = c.esp;  // 00437AB0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00437AB2 mov [esp+0x08], esp
    Push(c, 0x922E90u);  // 00437AB6 push 0x922E90
    W32(c.esp + 0x1Cu, 0x0u);  // 00437ABB mov dword ptr [esp+0x1C], 0x00
    W8(c.eax, uint8_t(0x0u));  // 00437AC3 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011D5E0, 0x00437ACB);  // 00437AC6 call 0x0011D5E0
    Push(c, c.ecx);  // 00437ACB push ecx
    c.eax = c.esp + 0x28u;  // 00437ACC lea eax, [esp+0x28]
    c.ecx = c.esp;  // 00437AD0 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00437AD2 mov [esp+0x10], esp
    Push(c, c.eax);  // 00437AD6 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00437AD7 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x00437AE1);  // 00437ADC call 0x0011D5E0
    Push(c, c.ecx);  // 00437AE1 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 00437AE2 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 00437AE6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00437AE8 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00437AEC mov [eax], ecx
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00437AEE mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0042FD40, 0x00437AF8);  // 00437AF3 call 0x0042FD40
    c.esp = c.esp + 0x10u;  // 00437AF8 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00437AFB lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00437AFF mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00437B0C);  // 00437B07 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00437B0C mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00437B10 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00437B17 add esp, 0x14
    return Ret(c);  // 00437B1A ret
}

// BroLvl_prologue_SpawnGroup (00437B20): calls BroLvl_prologue_SpawnGroup; sets to 1 the byte +0x1C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_SpawnGroup(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00437B20 push 0xFFFFFFFF
    Push(c, 0x33C78Bu);  // 00437B22 push 0x33C78B
    c.eax = R32(c.fs_base);  // 00437B27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00437B2D push eax
    W32(c.fs_base, c.esp);  // 00437B2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00437B35 push ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00437B36 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00437B3A push eax
    Push(c, c.ecx);  // 00437B3B push ecx
    c.ecx = c.esp;  // 00437B3C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00437B3E mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 00437B42 push 0x922E90
    W32(c.esp + 0x18u, 0x0u);  // 00437B47 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00437B54);  // 00437B4F call 0x0011D5E0
    Push(c, c.ecx);  // 00437B54 push ecx
    c.edx = c.esp + 0x24u;  // 00437B55 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 00437B59 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00437B5B mov [esp+0x0C], esp
    Push(c, c.edx);  // 00437B5F push edx
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00437B60 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00437B6A);  // 00437B65 call 0x0011D5E0
    Push(c, c.ecx);  // 00437B6A push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00437B6B mov ecx, [esp+0x24]
    c.eax = c.esp;  // 00437B6F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00437B71 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00437B75 mov [eax], ecx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00437B77 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0042FD40, 0x00437B81);  // 00437B7C call 0x0042FD40
    c.esp = c.esp + 0x10u;  // 00437B81 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00437B84 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00437B88 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00437B95);  // 00437B90 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00437B95 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00437B99 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00437BA0 add esp, 0x10
    return Ret(c);  // 00437BA3 ret
}

// BroLvl_prologue_Call (00437E20): calls 0x430C40; in an SEH frame, its script strings released
void BroLvl_prologue_Call(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00437E20 push 0xFFFFFFFF
    Push(c, 0x33C7D9u);  // 00437E22 push 0x33C7D9
    c.eax = R32(c.fs_base);  // 00437E27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00437E2D push eax
    W32(c.fs_base, c.esp);  // 00437E2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00437E35 push ecx
    c.ecx = R32(0x922EA4u);  // 00437E36 mov ecx, [0x00922EA4]
    c.edx = R32(0x922E84u);  // 00437E3C mov edx, [0x00922E84]
    c.eax = 0u;  // 00437E42 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00437E44 mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0xCu, 0x0u);  // 00437E49 mov dword ptr [esp+0x0C], 0x00
    Push(c, c.eax);  // 00437E51 push eax
    Push(c, c.ecx);  // 00437E52 push ecx
    Push(c, c.ecx);  // 00437E53 push ecx
    c.eax = c.esp;  // 00437E54 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00437E56 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00437E5A mov [eax], edx
    c.eax = 0u;  // 00437E5C xor eax, eax
    Push(c, c.eax);  // 00437E5E push eax
    Push(c, c.ecx);  // 00437E5F push ecx
    c.eax = c.esp + 0x34u;  // 00437E60 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 00437E64 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00437E66 mov [esp+0x14], esp
    Push(c, c.eax);  // 00437E6A push eax
    CallAt(c, 0x0011D5E0, 0x00437E70);  // 00437E6B call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 00437E70 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x2Cu);  // 00437E74 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 00437E78 push ecx
    Push(c, c.ecx);  // 00437E79 push ecx
    c.eax = c.esp;  // 00437E7A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00437E7C mov [esp+0x38], esp
    Push(c, c.ecx);  // 00437E80 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00437E81 mov ecx, [esp+0x34]
    W32(c.eax, c.edx);  // 00437E85 mov [eax], edx
    c.eax = c.esp;  // 00437E87 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00437E89 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 00437E8D mov [eax], ecx
    CallAt(c, 0x00430C40, 0x00437E94);  // 00437E8F call 0x00430C40
    c.esp = c.esp + 0x20u;  // 00437E94 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 00437E97 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00437E9B mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00437EA8);  // 00437EA3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00437EA8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00437EAC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00437EB3 add esp, 0x10
    return Ret(c);  // 00437EB6 ret
}

// BroLvl_prologue_Call_437F60 (00437F60): calls 0x430C40; in an SEH frame, its script strings released
void BroLvl_prologue_Call_437F60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00437F60 push 0xFFFFFFFF
    Push(c, 0x33C7FDu);  // 00437F62 push 0x33C7FD
    c.eax = R32(c.fs_base);  // 00437F67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00437F6D push eax
    W32(c.fs_base, c.esp);  // 00437F6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00437F75 push ecx
    c.ecx = R32(0x922EA4u);  // 00437F76 mov ecx, [0x00922EA4]
    c.edx = R32(c.esp + 0x28u);  // 00437F7C mov edx, [esp+0x28]
    c.eax = 0u;  // 00437F80 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00437F82 mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0xCu, 0x0u);  // 00437F87 mov dword ptr [esp+0x0C], 0x00
    Push(c, c.eax);  // 00437F8F push eax
    Push(c, c.ecx);  // 00437F90 push ecx
    Push(c, c.ecx);  // 00437F91 push ecx
    c.eax = c.esp;  // 00437F92 mov eax, esp
    W32(c.eax, c.edx);  // 00437F94 mov [eax], edx
    c.eax = R32(c.esp + 0x30u);  // 00437F96 mov eax, [esp+0x30]
    W32(c.esp + 0xCu, c.esp);  // 00437F9A mov [esp+0x0C], esp
    Push(c, c.eax);  // 00437F9E push eax
    Push(c, c.ecx);  // 00437F9F push ecx
    c.edx = c.esp + 0x34u;  // 00437FA0 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 00437FA4 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00437FA6 mov [esp+0x3C], esp
    Push(c, c.edx);  // 00437FAA push edx
    CallAt(c, 0x0011D5E0, 0x00437FB0);  // 00437FAB call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 00437FB0 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 00437FB4 mov edx, [esp+0x28]
    Push(c, c.eax);  // 00437FB8 push eax
    Push(c, c.ecx);  // 00437FB9 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00437FBA mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00437FBE mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00437FC0 mov [esp+0x44], esp
    Push(c, c.ecx);  // 00437FC4 push ecx
    W32(c.eax, c.ecx);  // 00437FC5 mov [eax], ecx
    c.eax = c.esp;  // 00437FC7 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00437FC9 mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 00437FCD mov [eax], edx
    CallAt(c, 0x00430C40, 0x00437FD4);  // 00437FCF call 0x00430C40
    c.esp = c.esp + 0x20u;  // 00437FD4 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 00437FD7 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00437FDB mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00437FE8);  // 00437FE3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00437FE8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00437FEC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00437FF3 add esp, 0x10
    return Ret(c);  // 00437FF6 ret
}

// BroLvl_prologue_Call_4380A0 (004380A0): calls 0x430D30; in an SEH frame, its script strings released
void BroLvl_prologue_Call_4380A0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004380A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004380A6 push 0xFFFFFFFF
    Push(c, 0x33C821u);  // 004380A8 push 0x33C821
    Push(c, c.eax);  // 004380AD push eax
    W32(c.fs_base, c.esp);  // 004380AE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x28u);  // 004380B5 mov eax, [esp+0x28]
    c.ecx = R32(0x922EA4u);  // 004380B9 mov ecx, [0x00922EA4]
    c.edx = R32(c.esp + 0x24u);  // 004380BF mov edx, [esp+0x24]
    Push(c, c.eax);  // 004380C3 push eax
    Push(c, c.ecx);  // 004380C4 push ecx
    Push(c, c.ecx);  // 004380C5 push ecx
    c.eax = c.esp;  // 004380C6 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004380C8 mov [esp+0x34], esp
    Push(c, c.ecx);  // 004380CC push ecx
    c.ecx = R32(c.esp + 0x30u);  // 004380CD mov ecx, [esp+0x30]
    W32(c.eax, c.edx);  // 004380D1 mov [eax], edx
    W32(c.esp + 0x38u, c.esp);  // 004380D3 mov [esp+0x38], esp
    c.eax = c.esp;  // 004380D7 mov eax, esp
    Push(c, c.ecx);  // 004380D9 push ecx
    W32(c.eax, c.ecx);  // 004380DA mov [eax], ecx
    c.edx = c.esp + 0x30u;  // 004380DC lea edx, [esp+0x30]
    c.ecx = c.esp;  // 004380E0 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004380E2 mov [esp+0x3C], esp
    Push(c, c.edx);  // 004380E6 push edx
    W32(c.esp + 0x20u, 0x0u);  // 004380E7 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x004380F4);  // 004380EF call 0x0011D5E0
    c.eax = R32(c.esp + 0x2Cu);  // 004380F4 mov eax, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 004380F8 mov edx, [esp+0x24]
    Push(c, c.eax);  // 004380FC push eax
    Push(c, c.ecx);  // 004380FD push ecx
    c.ecx = R32(c.esp + 0x30u);  // 004380FE mov ecx, [esp+0x30]
    c.eax = c.esp;  // 00438102 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00438104 mov [esp+0x44], esp
    Push(c, c.ecx);  // 00438108 push ecx
    W32(c.eax, c.ecx);  // 00438109 mov [eax], ecx
    c.eax = c.esp;  // 0043810B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0043810D mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 00438111 mov [eax], edx
    CallAt(c, 0x00430D30, 0x00438118);  // 00438113 call 0x00430D30
    c.esp = c.esp + 0x20u;  // 00438118 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 0043811B lea ecx, [esp+0x1C]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0043811F mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043812C);  // 00438127 call 0x0011D640
    c.ecx = R32(c.esp);  // 0043812C mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0043812F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00438136 add esp, 0x0C
    return Ret(c);  // 00438139 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041CD00) { decomp::BroLvl_prologue_WaitTill_GetOrigin(ctx); }
DECOMP_FUNC(0041D290) { decomp::BroLvl_prologue_GetOrigin_Wait(ctx); }
DECOMP_FUNC(0041DE70) { decomp::BroLvl_prologue_PlaySound_Wait(ctx); }
DECOMP_FUNC(0041E5CD) { decomp::BroLvl_prologue_RandomInt_MoveTo(ctx); }
DECOMP_FUNC(004201D0) { decomp::BroLvl_prologue_GetEntArray_PlaySound(ctx); }
DECOMP_FUNC(00430B00) { decomp::BroLvl_prologue_Call178280_Args_179230_Free(ctx); }
DECOMP_FUNC(00431E30) { decomp::BroLvl_prologue_RandomInt_DynArray_Resize(ctx); }
DECOMP_FUNC(00437A90) { decomp::BroLvl_prologue_SpawnGroup_437A90(ctx); }
DECOMP_FUNC(00437B20) { decomp::BroLvl_prologue_SpawnGroup(ctx); }
DECOMP_FUNC(00437E20) { decomp::BroLvl_prologue_Call(ctx); }
DECOMP_FUNC(00437F60) { decomp::BroLvl_prologue_Call_437F60(ctx); }
DECOMP_FUNC(004380A0) { decomp::BroLvl_prologue_Call_4380A0(ctx); }
