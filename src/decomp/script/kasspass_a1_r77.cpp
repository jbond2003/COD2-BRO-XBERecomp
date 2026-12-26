// script / KASSPASS mission section, agent 1 round 77: kasspass level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_pass_WaitLoop_4EDFE0 (004EDFE0): a piece of FUN_004edf30 (+0xB0); calls ScrHandle_GetString2B48, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x9221C4, 0x922B20, 0x922238, 0x922794; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_WaitLoop_4EDFE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 004EDFE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004EDFE6 push 0xFFFFFFFF
    Push(c, 0x345F9Eu);  // 004EDFE8 push 0x345F9E
    Push(c, c.eax);  // 004EDFED push eax
    c.eax = R32(0x921DBCu);  // 004EDFEE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004EDFF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 004EDFFA sub esp, 0x58
    ua = c.eax;
    Push(c, c.esi);  // 004EDFFF push esi
    if (ua != 0) {  // 004EE000 jz 0x004EE007
        c.eax = c.eax + 0x4u;  // 004EE002 add eax, 0x04
        goto loc_004EE009;  // 004EE005 jmp 0x004EE009
    }
    c.eax = 0u;  // 004EE007 xor eax, eax
loc_004EE009:
    c.eax = R32(c.eax);  // 004EE009 mov eax, [eax]
    Push(c, 0xFAEF2350u);  // 004EE00B push 0xFAEF2350
    Push(c, c.eax);  // 004EE010 push eax
    CallAt(c, R32(0x922188u), 0x004EE017);  // 004EE011 call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 004EE017 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 004EE01F add esp, 0x08
    c.eax = c.esp + 0x4u;  // 004EE022 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004EE026 push eax
    c.ecx = c.esp + 0x70u;  // 004EE027 lea ecx, [esp+0x70]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004EE02B movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004EE031 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004EE037 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004EE03D movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EE043 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EE049 movss [esp+0x20], xmm0
    CallAt(c, 0x00119E50, 0x004EE054);  // 004EE04F call 0x00119E50
    Push(c, 0x0u);  // 004EE054 push 0x00
    Push(c, 0x0u);  // 004EE056 push 0x00
    Push(c, 0x0u);  // 004EE058 push 0x00
    Push(c, 0xD786B4Cu);  // 004EE05A push 0xD786B4C
    Push(c, c.eax);  // 004EE05F push eax
    W32(c.esp + 0x78u, 0x0u);  // 004EE060 mov dword ptr [esp+0x78], 0x00
    CallAt(c, R32(0x9221C4u), 0x004EE06E);  // 004EE068 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EE06E add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004EE071 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EE075 mov esi, eax
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 004EE077 mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE084);  // 004EE07F call 0x0011D640
loc_004EE084:
    Push(c, 0x3F000000u);  // 004EE084 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004EE08E);  // 004EE089 call 0x0011E4F0
    c.ecx = R32(0x921DD0u);  // 004EE08E mov ecx, [0x00921DD0]
    Push(c, c.ecx);  // 004EE094 push ecx
    c.edx = c.esp + 0x4Cu;  // 004EE095 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004EE099 push edx
    CallAt(c, R32(0x922B20u), 0x004EE0A0);  // 004EE09A call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EE0A0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004EE0A2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004EE0A5 mov eax, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 004EE0A8 add esp, 0x0C
    W32(c.esp + 0x20u, c.ecx);  // 004EE0AB mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 004EE0AF movss xmm0, dword ptr [esp+0x20]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x8u);
    W32(c.esp + 0x28u, c.eax);  // 004EE0BA mov [esp+0x28], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 004EE0BE lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x24u, c.edx);  // 004EE0C2 mov [esp+0x24], edx
    if (EvenParity(ua & ub)) goto loc_004EE0EA;  // 004EE0C6 jp 0x004EE0EA
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 004EE0C8 movss xmm0, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + 0xCu)));  // 004EE0D3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004EE0EA;  // 004EE0D7 jp 0x004EE0EA
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 004EE0D9 movss xmm0, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + 0x10u)));  // 004EE0E4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004EE084;  // 004EE0E8 jnp 0x004EE084
loc_004EE0EA:
    c.ecx = R32(0x921DD0u);  // 004EE0EA mov ecx, [0x00921DD0]
    Push(c, c.ecx);  // 004EE0F0 push ecx
    c.edx = c.esp + 0x54u;  // 004EE0F1 lea edx, [esp+0x54]
    Push(c, c.edx);  // 004EE0F5 push edx
    CallAt(c, R32(0x922B20u), 0x004EE0FC);  // 004EE0F6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EE0FC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004EE0FE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004EE101 mov eax, [eax+0x08]
    Push(c, 0x41800000u);  // 004EE104 push 0x41800000
    Push(c, 0xC1800000u);  // 004EE109 push 0xC1800000
    W32(c.esp + 0x18u, c.ecx);  // 004EE10E mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 004EE112 mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 004EE116 mov [esp+0x20], eax
    CallAt(c, R32(0x922238u), 0x004EE120);  // 004EE11A call [0x00922238]
    Push(c, 0x41800000u);  // 004EE120 push 0x41800000
    FstpF(c, c.esp + 0x4Cu);  // 004EE125 fstp [esp+0x4C]
    Push(c, 0xC1800000u);  // 004EE129 push 0xC1800000
    CallAt(c, R32(0x922238u), 0x004EE134);  // 004EE12E call [0x00922238]
    x87_push(c, double(F(c.esp + 0x50u)));  // 004EE134 fld [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004EE138 fadd [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 004EE13C movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 004EE142 addss xmm0, [0x0083EEAC]
    Push(c, 0x0u);  // 004EE14A push 0x00
    FstpF(c, c.esp + 0x48u);  // 004EE14C fstp [esp+0x48]
    c.ecx = R32(c.esp + 0x48u);  // 004EE150 mov ecx, [esp+0x48]
    Push(c, 0x0u);  // 004EE154 push 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004EE156 fadd [esp+0x2C]
    W32(c.esp + 0x34u, c.ecx);  // 004EE15A mov [esp+0x34], ecx
    Push(c, 0x3E800000u);  // 004EE15E push 0x3E800000
    c.ecx = c.esp + 0x38u;  // 004EE163 lea ecx, [esp+0x38]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004EE167 movss [esp+0x58], xmm0
    FstpF(c, c.esp + 0x54u);  // 004EE16D fstp [esp+0x54]
    c.edx = R32(c.esp + 0x54u);  // 004EE171 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 004EE175 mov eax, [esp+0x58]
    Push(c, c.ecx);  // 004EE179 push ecx
    Push(c, c.esi);  // 004EE17A push esi
    W32(c.esp + 0x44u, c.edx);  // 004EE17B mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 004EE17F mov [esp+0x48], eax
    CallAt(c, R32(0x922794u), 0x004EE189);  // 004EE183 call [0x00922794]
    c.esp = c.esp + 0x2Cu;  // 004EE189 add esp, 0x2C
    goto loc_004EE084;  // 004EE18C jmp 0x004EE084
}

// BroLvl_kasserine_pass_SetCharacterModels_Wait_4EE860 (004EE860): the texts kasserine_pass_Characters, c_vicafr2_lod2, c_hawkafr2_lod2, kasserine_pass_Characters_Lod0, kasserine_pass_Characters_Lod1; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922494, 0x922548, 0x9224A4; an SEH frame
void BroLvl_kasserine_pass_SetCharacterModels_Wait_4EE860(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EE860 push 0xFFFFFFFF
    Push(c, 0x34608Cu);  // 004EE862 push 0x34608C
    c.eax = R32(c.fs_base);  // 004EE867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EE86D push eax
    W32(c.fs_base, c.esp);  // 004EE86E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EE875 sub esp, 0x08
    Push(c, c.esi);  // 004EE878 push esi
    Push(c, c.edi);  // 004EE879 push edi
    Push(c, 0x7FFDB4u);  // 004EE87A push 0x7FFDB4
    c.ecx = c.esp + 0xCu;  // 004EE87F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EE888);  // 004EE883 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 004EE888 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004EE88C push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 004EE88D mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x004EE89B);  // 004EE895 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004EE89B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 004EE89E add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 004EE8A1 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004EE8A5 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004EE8A7 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004EE8B0);  // 004EE8AB call 0x0011D640
    Push(c, 0x7FFDA4u);  // 004EE8B0 push 0x7FFDA4
    c.ecx = c.esp + 0xCu;  // 004EE8B5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EE8BE);  // 004EE8B9 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004EE8BE mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 004EE8C4 mov eax, [ecx+0x974]
    Push(c, c.esi);  // 004EE8CA push esi
    c.edx = c.esp + 0xCu;  // 004EE8CB lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004EE8CF push edx
    Push(c, c.eax);  // 004EE8D0 push eax
    W32(c.esp + 0x24u, 0x1u);  // 004EE8D1 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922548u), 0x004EE8DF);  // 004EE8D9 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004EE8DF add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EE8E2 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 004EE8E6 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004EE8EF);  // 004EE8EA call 0x0011D640
    Push(c, 0x7FFD94u);  // 004EE8EF push 0x7FFD94
    c.ecx = c.esp + 0xCu;  // 004EE8F4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EE8FD);  // 004EE8F8 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004EE8FD mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 004EE902 mov eax, [eax+0x880]
    Push(c, c.esi);  // 004EE908 push esi
    c.ecx = c.esp + 0xCu;  // 004EE909 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004EE90D push ecx
    Push(c, c.eax);  // 004EE90E push eax
    W32(c.esp + 0x24u, 0x2u);  // 004EE90F mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x004EE91D);  // 004EE917 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004EE91D add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EE920 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 004EE924 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004EE92D);  // 004EE928 call 0x0011D640
    Push(c, 0x3F800000u);  // 004EE92D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004EE937);  // 004EE932 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004EE937 add esp, 0x04
    Push(c, 0x7FFCF0u);  // 004EE93A push 0x7FFCF0
    c.ecx = c.esp + 0xCu;  // 004EE93F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EE948);  // 004EE943 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004EE948 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004EE94C push edx
    W32(c.esp + 0x1Cu, 0x3u);  // 004EE94D mov dword ptr [esp+0x1C], 0x03
    CallAt(c, R32(0x922494u), 0x004EE95B);  // 004EE955 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 004EE95B add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 004EE95E lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004EE962 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004EE964 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004EE96D);  // 004EE968 call 0x0011D640
    Push(c, 0xBF800000u);  // 004EE96D push 0xBF800000
    Push(c, c.esi);  // 004EE972 push esi
    CallAt(c, R32(0x9224A4u), 0x004EE979);  // 004EE973 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 004EE979 add esp, 0x08
    Push(c, 0x7FFD40u);  // 004EE97C push 0x7FFD40
    c.ecx = c.esp + 0x10u;  // 004EE981 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004EE98A);  // 004EE985 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 004EE98A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004EE98E push eax
    W32(c.esp + 0x1Cu, 0x4u);  // 004EE98F mov dword ptr [esp+0x1C], 0x04
    CallAt(c, R32(0x922494u), 0x004EE99D);  // 004EE997 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 004EE99D add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 004EE9A0 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004EE9A4 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004EE9A6 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004EE9AF);  // 004EE9AA call 0x0011D640
    Push(c, 0xBF800000u);  // 004EE9AF push 0xBF800000
    Push(c, c.esi);  // 004EE9B4 push esi
    CallAt(c, R32(0x9224A4u), 0x004EE9BB);  // 004EE9B5 call [0x009224A4]
    c.ecx = R32(c.esp + 0x18u);  // 004EE9BB mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 004EE9BF add esp, 0x08
    c.edi = Pop(c);  // 004EE9C2 pop edi
    c.esi = Pop(c);  // 004EE9C3 pop esi
    W32(c.fs_base, c.ecx);  // 004EE9C4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004EE9CB add esp, 0x14
    return Ret(c);  // 004EE9CE ret
}

// BroLvl_kasserine_pass_GetNewUser_WaitTill_4F0DE0 (004F0DE0): the texts targetname, get new user; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2AA0, Scr_HashName, BroScr_GoToBalconyNode; the script interface's 0x922210, 0x9221CC, 0x9221C4, 0x9221A4, 0x9223A0; an SEH frame
void BroLvl_kasserine_pass_GetNewUser_WaitTill_4F0DE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004F0DE0 push 0xFFFFFFFF
    Push(c, 0x3462CEu);  // 004F0DE2 push 0x3462CE
    c.eax = R32(c.fs_base);  // 004F0DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F0DED push eax
    W32(c.fs_base, c.esp);  // 004F0DEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F0DF5 push ecx
    Push(c, c.ebp);  // 004F0DF6 push ebp
    Push(c, c.esi);  // 004F0DF7 push esi
    Push(c, c.edi);  // 004F0DF8 push edi
    c.eax = 0x6730AE8u;  // 004F0DF9 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004F0DFE push eax
    Push(c, c.ecx);  // 004F0DFF push ecx
    c.ecx = R32(c.esp + 0x28u);  // 004F0E00 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 004F0E04 mov eax, esp
    W32(c.esp + 0x20u, 0x0u);  // 004F0E06 mov dword ptr [esp+0x20], 0x00
    W32(c.esp + 0x14u, c.esp);  // 004F0E0E mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004F0E12 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F0E19);  // 004F0E14 call 0x0011E570
    c.esi = R32(c.esp + 0x2Cu);  // 004F0E19 mov esi, [esp+0x2C]
    Push(c, c.esi);  // 004F0E1D push esi
    CallAt(c, R32(0x922210u), 0x004F0E24);  // 004F0E1E call [0x00922210]
    c.esp = c.esp + 0xCu;  // 004F0E24 add esp, 0x0C
    if (c.eax != 0) {  // 004F0E29 jz 0x004F0F0F
        Push(c, 0x82DDA8u);  // 004F0E2F push 0x82DDA8
        c.ecx = c.esp + 0x24u;  // 004F0E34 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x004F0E3D);  // 004F0E38 call 0x0011EB50
        Push(c, 0x0u);  // 004F0E3D push 0x00
        Push(c, 0x0u);  // 004F0E3F push 0x00
        c.edx = c.esp + 0x28u;  // 004F0E41 lea edx, [esp+0x28]
        Push(c, c.edx);  // 004F0E45 push edx
        c.eax = c.esp + 0x34u;  // 004F0E46 lea eax, [esp+0x34]
        Push(c, c.eax);  // 004F0E4A push eax
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 004F0E4B mov byte ptr [esp+0x28], 0x01
        CallAt(c, R32(0x9221CCu), 0x004F0E56);  // 004F0E50 call [0x009221CC]
        c.ebp = c.eax;  // 004F0E56 mov ebp, eax
        c.esp = c.esp + 0x10u;  // 004F0E58 add esp, 0x10
        ua = c.ebp; ub = 0xFFFFFFFFu;
        W32(c.esp + 0xCu, c.ebp);  // 004F0E5E mov [esp+0x0C], ebp
        if (ua == ub) {  // 004F0E62 jnz 0x004F0E6A
            c.ebp = 0u;  // 004F0E64 xor ebp, ebp
            W32(c.esp + 0xCu, c.ebp);  // 004F0E66 mov [esp+0x0C], ebp
        }
        c.ecx = c.esp + 0x20u;  // 004F0E6A lea ecx, [esp+0x20]
        W8(c.esp + 0x18u, uint8_t(0x0u));  // 004F0E6E mov byte ptr [esp+0x18], 0x00
        CallAt(c, 0x0011D640, 0x004F0E78);  // 004F0E73 call 0x0011D640
        c.ecx = c.esp + 0x20u;  // 004F0E78 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 004F0E7C push ecx
        c.ecx = c.esp + 0x10u;  // 004F0E7D lea ecx, [esp+0x10]
        CallAt(c, 0x00119A80, 0x004F0E86);  // 004F0E81 call 0x00119A80
        Push(c, 0x0u);  // 004F0E86 push 0x00
        Push(c, 0x0u);  // 004F0E88 push 0x00
        Push(c, 0x0u);  // 004F0E8A push 0x00
        Push(c, 0xD786B4Cu);  // 004F0E8C push 0xD786B4C
        Push(c, c.eax);  // 004F0E91 push eax
        W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 004F0E92 mov byte ptr [esp+0x2C], 0x02
        CallAt(c, R32(0x9221C4u), 0x004F0E9D);  // 004F0E97 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 004F0E9D add esp, 0x14
        c.ecx = c.esp + 0x20u;  // 004F0EA0 lea ecx, [esp+0x20]
        c.edi = c.eax;  // 004F0EA4 mov edi, eax
        W8(c.esp + 0x18u, uint8_t(0x0u));  // 004F0EA6 mov byte ptr [esp+0x18], 0x00
        CallAt(c, 0x0011D640, 0x004F0EB0);  // 004F0EAB call 0x0011D640
        c.edx = c.esp + 0x20u;  // 004F0EB0 lea edx, [esp+0x20]
        Push(c, 0x7FFF6Cu);  // 004F0EB4 push 0x7FFF6C
        Push(c, c.edx);  // 004F0EB9 push edx
        CallAt(c, 0x0011D890, 0x004F0EBF);  // 004F0EBA call 0x0011D890
        c.eax = R32(c.eax);  // 004F0EBF mov eax, [eax]
        Push(c, c.eax);  // 004F0EC1 push eax
        Push(c, c.edi);  // 004F0EC2 push edi
        CallAt(c, R32(0x9221A4u), 0x004F0EC9);  // 004F0EC3 call [0x009221A4]
        Push(c, 0x0u);  // 004F0EC9 push 0x00
        Push(c, 0x1u);  // 004F0ECB push 0x01
        Push(c, 0x1u);  // 004F0ECD push 0x01
        Push(c, c.esi);  // 004F0ECF push esi
        CallAt(c, R32(0x9223A0u), 0x004F0ED6);  // 004F0ED0 call [0x009223A0]
        c.esp = c.esp + 0x20u;  // 004F0ED6 add esp, 0x20
        Push(c, c.ebp);  // 004F0ED9 push ebp
        Push(c, c.ecx);  // 004F0EDA push ecx
        c.eax = c.esp;  // 004F0EDB mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004F0EDD mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 004F0EE1 mov [eax], esi
        CallAt(c, 0x001B5280, 0x004F0EE8);  // 004F0EE3 call 0x001B5280
        c.esp = c.esp + 0x8u;  // 004F0EE8 add esp, 0x08
        c.eax = 0x32304Cu;  // 004F0EEB mov eax, 0x32304C
        Push(c, c.eax);  // 004F0EF0 push eax
        Push(c, c.ecx);  // 004F0EF1 push ecx
        c.eax = c.esp;  // 004F0EF2 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004F0EF4 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 004F0EF8 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004F0EFF);  // 004F0EFA call 0x0011E570
        Push(c, 0x0u);  // 004F0EFF push 0x00
        Push(c, 0x0u);  // 004F0F01 push 0x00
        Push(c, 0x0u);  // 004F0F03 push 0x00
        Push(c, c.esi);  // 004F0F05 push esi
        CallAt(c, R32(0x9223A0u), 0x004F0F0C);  // 004F0F06 call [0x009223A0]
        c.esp = c.esp + 0x18u;  // 004F0F0C add esp, 0x18
    }
    c.ecx = c.esp + 0x28u;  // 004F0F0F lea ecx, [esp+0x28]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004F0F13 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F0F20);  // 004F0F1B call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004F0F20 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004F0F24 pop edi
    c.esi = Pop(c);  // 004F0F25 pop esi
    W32(c.fs_base, c.ecx);  // 004F0F26 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004F0F2D pop ebp
    c.esp = c.esp + 0x10u;  // 004F0F2E add esp, 0x10
    return Ret(c);  // 004F0F31 ret
}

// BroLvl_kasserine_pass_WaitTill_4F4600 (004F4600): a piece of FUN_004f4250 (+0x3B0); calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922BA0, 0x922B20, 0x9224C0, 0x9221A4
void BroLvl_kasserine_pass_WaitTill_4F4600(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 004F4600 mov eax, [esp+0x0C]
    c.ecx = R32(0x922EB4u);  // 004F4604 mov ecx, [0x00922EB4]
    c.esp = c.esp - 0x30u;  // 004F460A sub esp, 0x30
    ua = c.eax; ub = c.ecx;
    Push(c, c.esi);  // 004F460F push esi
    c.esi = R32(c.esp + 0x38u);  // 004F4610 mov esi, [esp+0x38]
    Push(c, c.edi);  // 004F4614 push edi
    if (ua != ub) {  // 004F4615 jz 0x004F4625
        Push(c, c.eax);  // 004F4617 push eax
        Push(c, c.ecx);  // 004F4618 push ecx
        c.eax = c.esp;  // 004F4619 mov eax, esp
        W32(c.eax, c.esi);  // 004F461B mov [eax], esi
        CallAt(c, 0x0011E570, 0x004F4622);  // 004F461D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004F4622 add esp, 0x08
    }
    Push(c, c.esi);  // 004F4625 push esi
    CallAt(c, 0x0011DB20, 0x004F462B);  // 004F4626 call 0x0011DB20
    c.edi = c.eax;  // 004F462B mov edi, eax
    c.esp = c.esp + 0x4u;  // 004F462D add esp, 0x04
    if (c.edi == 0) {  // 004F4632 jnz 0x004F4639
        c.edi = 0x922E94u;  // 004F4634 mov edi, 0x922E94
    }
    Push(c, 0xC4F429BAu);  // 004F4639 push 0xC4F429BA
    c.ecx = c.edi;  // 004F463E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004F4645);  // 004F4640 call 0x0011DB70
    if (c.eax == 0) {  // 004F4647 jnz 0x004F4663
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F4649 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x44u, uint8_t((c.eax & 0xFF)));  // 004F464E mov byte ptr [esp+0x44], al
        c.ecx = R32(c.esp + 0x44u);  // 004F4652 mov ecx, [esp+0x44]
        Push(c, c.ecx);  // 004F4656 push ecx
        Push(c, 0xC4F429BAu);  // 004F4657 push 0xC4F429BA
        c.ecx = c.edi;  // 004F465C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004F4663);  // 004F465E call 0x0011EA10
    }
    c.edx = c.esp + 0x20u;  // 004F4663 lea edx, [esp+0x20]
    Push(c, c.esi);  // 004F4667 push esi
    Push(c, c.edx);  // 004F4668 push edx
    W8(c.eax, uint8_t(0x1u));  // 004F4669 mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922BA0u), 0x004F4672);  // 004F466C call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004F4672 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 004F4674 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F4678 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 004F467B mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 004F467F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 004F4682 lea ecx, [esp+0x34]
    Push(c, c.esi);  // 004F4686 push esi
    Push(c, c.ecx);  // 004F4687 push ecx
    W32(c.esp + 0x20u, c.eax);  // 004F4688 mov [esp+0x20], eax
    CallAt(c, R32(0x922B20u), 0x004F4692);  // 004F468C call [0x00922B20]
    c.edx = R32(c.eax);  // 004F4692 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 004F4694 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F4698 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 004F469B mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F469F mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x50u);  // 004F46A2 mov eax, [esp+0x50]
    Push(c, c.eax);  // 004F46A6 push eax
    c.ecx = c.esp + 0x1Cu;  // 004F46A7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004F46AB push ecx
    W32(c.esp + 0x34u, c.edx);  // 004F46AC mov [esp+0x34], edx
    c.edx = c.esp + 0x2Cu;  // 004F46B0 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004F46B4 push edx
    Push(c, 0x73531462u);  // 004F46B5 push 0x73531462
    Push(c, c.esi);  // 004F46BA push esi
    CallAt(c, R32(0x9224C0u), 0x004F46C1);  // 004F46BB call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 004F46C1 add esp, 0x24
    c.eax = 0x73531462u;  // 004F46C4 mov eax, 0x73531462
    Push(c, c.eax);  // 004F46C9 push eax
    Push(c, c.ecx);  // 004F46CA push ecx
    c.eax = c.esp;  // 004F46CB mov eax, esp
    W32(c.eax, c.esi);  // 004F46CD mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F46D4);  // 004F46CF call 0x0011E570
    Push(c, c.esi);  // 004F46D4 push esi
    CallAt(c, 0x0011DB20, 0x004F46DA);  // 004F46D5 call 0x0011DB20
    c.edi = c.eax;  // 004F46DA mov edi, eax
    c.esp = c.esp + 0xCu;  // 004F46DC add esp, 0x0C
    if (c.edi == 0) {  // 004F46E1 jnz 0x004F46E8
        c.edi = 0x922E94u;  // 004F46E3 mov edi, 0x922E94
    }
    Push(c, 0xC4F429BAu);  // 004F46E8 push 0xC4F429BA
    c.ecx = c.edi;  // 004F46ED mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004F46F4);  // 004F46EF call 0x0011DB70
    if (c.eax == 0) {  // 004F46F6 jnz 0x004F4712
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F46F8 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x44u, uint8_t((c.eax & 0xFF)));  // 004F46FD mov byte ptr [esp+0x44], al
        c.ecx = R32(c.esp + 0x44u);  // 004F4701 mov ecx, [esp+0x44]
        Push(c, c.ecx);  // 004F4705 push ecx
        Push(c, 0xC4F429BAu);  // 004F4706 push 0xC4F429BA
        c.ecx = c.edi;  // 004F470B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004F4712);  // 004F470D call 0x0011EA10
    }
    Push(c, 0xF7458E42u);  // 004F4712 push 0xF7458E42
    Push(c, c.esi);  // 004F4717 push esi
    W8(c.eax, uint8_t(0x0u));  // 004F4718 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x9221A4u), 0x004F4721);  // 004F471B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F4721 add esp, 0x08
    c.edi = Pop(c);  // 004F4724 pop edi
    c.esi = Pop(c);  // 004F4725 pop esi
    c.esp = c.esp + 0x30u;  // 004F4726 add esp, 0x30
    return Ret(c);  // 004F4729 ret
}

// BroLvl_kasserine_pass_WaitTillLoop_4F4730 (004F4730): calls ScrHandle_GetString2AA0, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x922210, 0x922220, 0x9221C4, 0x922928, 0x92216C, 0x92272C; a loop; an SEH frame
void BroLvl_kasserine_pass_WaitTillLoop_4F4730(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004F4730 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F4736 push 0xFFFFFFFF
    Push(c, 0x346524u);  // 004F4738 push 0x346524
    Push(c, c.eax);  // 004F473D push eax
    W32(c.fs_base, c.esp);  // 004F473E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 004F4745 push ebx
    Push(c, c.ebp);  // 004F4746 push ebp
    Push(c, c.esi);  // 004F4747 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 004F4748 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 004F474C push edi
    Push(c, 0x6730AE8u);  // 004F474D push 0x6730AE8
    Push(c, c.esi);  // 004F4752 push esi
    CallAt(c, R32(0x922188u), 0x004F4759);  // 004F4753 call [0x00922188]
    Push(c, c.esi);  // 004F4759 push esi
    CallAt(c, R32(0x922210u), 0x004F4760);  // 004F475A call [0x00922210]
    c.esp = c.esp + 0xCu;  // 004F4760 add esp, 0x0C
    if (c.eax == 0) goto loc_004F4830;  // 004F4765 jz 0x004F4830
    Push(c, c.esi);  // 004F476B push esi
    CallAt(c, R32(0x922220u), 0x004F4772);  // 004F476C call [0x00922220]
    c.esp = c.esp + 0x4u;  // 004F4772 add esp, 0x04
    if (c.eax == 0) goto loc_004F4830;  // 004F4777 jz 0x004F4830
    c.eax = c.esp + 0x20u;  // 004F477D lea eax, [esp+0x20]
    Push(c, c.eax);  // 004F4781 push eax
    c.ecx = c.esp + 0x28u;  // 004F4782 lea ecx, [esp+0x28]
    CallAt(c, 0x00119A80, 0x004F478B);  // 004F4786 call 0x00119A80
    Push(c, 0x0u);  // 004F478B push 0x00
    Push(c, 0x0u);  // 004F478D push 0x00
    Push(c, 0x0u);  // 004F478F push 0x00
    Push(c, 0xD786B4Cu);  // 004F4791 push 0xD786B4C
    Push(c, c.eax);  // 004F4796 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 004F4797 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F47A5);  // 004F479F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F47A5 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 004F47A8 lea ecx, [esp+0x20]
    c.edi = c.eax;  // 004F47AC mov edi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004F47AE mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F47BB);  // 004F47B6 call 0x0011D640
    c.ebx = 0x32304Cu;  // 004F47BB mov ebx, 0x32304C
    c.ebp = 0xCE270885u;  // 004F47C0 mov ebp, 0xCE270885
loc_004F47C5:
    Push(c, 0x10u);  // 004F47C5 push 0x10
    CallAt(c, R32(0x922928u), 0x004F47CD);  // 004F47C7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004F47CD add esp, 0x04
    if (c.eax != 0) {  // 004F47D2 jz 0x004F47ED
        c.ecx = R32(c.esp + 0x24u);  // 004F47D4 mov ecx, [esp+0x24]
        W32(c.eax, 0x7F4AACu);  // 004F47D8 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x1B5280u);  // 004F47DE mov dword ptr [eax+0x04], 0x1B5280
        W32(c.eax + 0x8u, c.esi);  // 004F47E5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 004F47E8 mov [eax+0x0C], ecx
        goto loc_004F47EF;  // 004F47EB jmp 0x004F47EF
    }
    c.eax = 0u;  // 004F47ED xor eax, eax
loc_004F47EF:
    Push(c, 0x0u);  // 004F47EF push 0x00
    Push(c, c.eax);  // 004F47F1 push eax
    Push(c, c.esi);  // 004F47F2 push esi
    Push(c, 0x0u);  // 004F47F3 push 0x00
    Push(c, 0x0u);  // 004F47F5 push 0x00
    Push(c, 0x0u);  // 004F47F7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F47FF);  // 004F47F9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F47FF add esp, 0x18
    Push(c, c.ebx);  // 004F4802 push ebx
    Push(c, c.ecx);  // 004F4803 push ecx
    c.eax = c.esp;  // 004F4804 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004F4806 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004F480A mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F4811);  // 004F480C call 0x0011E570
    Push(c, c.edi);  // 004F4811 push edi
    Push(c, c.esi);  // 004F4812 push esi
    CallAt(c, R32(0x92272Cu), 0x004F4819);  // 004F4813 call [0x0092272C]
    c.esp = c.esp + 0x10u;  // 004F4819 add esp, 0x10
    Push(c, c.ebp);  // 004F481C push ebp
    Push(c, c.ecx);  // 004F481D push ecx
    c.eax = c.esp;  // 004F481E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004F4820 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004F4824 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F482B);  // 004F4826 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F482B add esp, 0x08
    goto loc_004F47C5;  // 004F482E jmp 0x004F47C5
loc_004F4830:
    c.ecx = R32(c.esp + 0x10u);  // 004F4830 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004F4834 pop edi
    c.esi = Pop(c);  // 004F4835 pop esi
    c.ebp = Pop(c);  // 004F4836 pop ebp
    W32(c.fs_base, c.ecx);  // 004F4837 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F483E pop ebx
    c.esp = c.esp + 0xCu;  // 004F483F add esp, 0x0C
    return Ret(c);  // 004F4842 ret
}

// BroLvl_kasserine_pass_Wait_4F5590 (004F5590): a piece of FUN_004f5460 (+0x130); the texts KPA_E02L05_DEN_WhereTheHE, KPA_ADDL10_HAW_Theybetter, KPA_ADDL11_HAW_Dontletup, KPA_ADDL12_HAW_Herecometh, KPA_ADDL13_DEN_Bouttime; calls ScriptString_FromText, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900, Scr_Wait
void BroLvl_kasserine_pass_Wait_4F5590(X86Context& c) {
    Push(c, c.ecx);  // 004F5590 push ecx
    Push(c, c.ecx);  // 004F5591 push ecx
    W32(c.esp + 0x4u, c.esp);  // 004F5592 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F5596 mov eax, esp
    Push(c, c.ecx);  // 004F5598 push ecx
    c.ecx = c.esp;  // 004F5599 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F559B mov [esp+0x08], esp
    Push(c, 0x800308u);  // 004F559F push 0x800308
    W8(c.eax, uint8_t(0x1u));  // 004F55A4 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F55AC);  // 004F55A7 call 0x0011EB50
    Push(c, c.ecx);  // 004F55AC push ecx
    c.ecx = R32(0x921DBCu);  // 004F55AD mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004F55B3 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004F55B9 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F55BB mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F55BF mov [eax], edx
    CallAt(c, 0x004F4900, 0x004F55C6);  // 004F55C1 call 0x004F4900
    Push(c, 0x3DCCCCCDu);  // 004F55C6 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004F55D0);  // 004F55CB call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F55D0 add esp, 0x0C
    W32(c.esp + 0x4u, c.esp);  // 004F55D3 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F55D7 mov eax, esp
    Push(c, c.ecx);  // 004F55D9 push ecx
    c.ecx = c.esp;  // 004F55DA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F55DC mov [esp+0x08], esp
    Push(c, 0x8002ECu);  // 004F55E0 push 0x8002EC
    W8(c.eax, uint8_t(0x1u));  // 004F55E5 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F55ED);  // 004F55E8 call 0x0011EB50
    Push(c, c.ecx);  // 004F55ED push ecx
    c.ecx = R32(0x921DBCu);  // 004F55EE mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 004F55F4 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 004F55FA mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F55FC mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F5600 mov [eax], edx
    CallAt(c, 0x004F4900, 0x004F5607);  // 004F5602 call 0x004F4900
    Push(c, 0x40400000u);  // 004F5607 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004F5611);  // 004F560C call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F5611 add esp, 0x0C
    W32(c.esp + 0x4u, c.esp);  // 004F5614 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F5618 mov eax, esp
    Push(c, c.ecx);  // 004F561A push ecx
    c.ecx = c.esp;  // 004F561B mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F561D mov [esp+0x08], esp
    Push(c, 0x8002D0u);  // 004F5621 push 0x8002D0
    W8(c.eax, uint8_t(0x1u));  // 004F5626 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F562E);  // 004F5629 call 0x0011EB50
    Push(c, c.ecx);  // 004F562E push ecx
    c.ecx = R32(0x921DBCu);  // 004F562F mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 004F5635 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 004F563B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F563D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F5641 mov [eax], edx
    CallAt(c, 0x004F4900, 0x004F5648);  // 004F5643 call 0x004F4900
    Push(c, 0x40800000u);  // 004F5648 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x004F5652);  // 004F564D call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F5652 add esp, 0x0C
    W32(c.esp + 0x4u, c.esp);  // 004F5655 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F5659 mov eax, esp
    Push(c, c.ecx);  // 004F565B push ecx
    c.ecx = c.esp;  // 004F565C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F565E mov [esp+0x08], esp
    Push(c, 0x8002B4u);  // 004F5662 push 0x8002B4
    W8(c.eax, uint8_t(0x1u));  // 004F5667 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F566F);  // 004F566A call 0x0011EB50
    Push(c, c.ecx);  // 004F566F push ecx
    c.ecx = R32(0x921DBCu);  // 004F5670 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 004F5676 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 004F567C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F567E mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F5682 mov [eax], edx
    CallAt(c, 0x004F4900, 0x004F5689);  // 004F5684 call 0x004F4900
    Push(c, 0x3DCCCCCDu);  // 004F5689 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004F5693);  // 004F568E call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F5693 add esp, 0x0C
    W32(c.esp + 0x4u, c.esp);  // 004F5696 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F569A mov eax, esp
    Push(c, c.ecx);  // 004F569C push ecx
    c.ecx = c.esp;  // 004F569D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F569F mov [esp+0x08], esp
    Push(c, 0x80029Cu);  // 004F56A3 push 0x80029C
    W8(c.eax, uint8_t(0x1u));  // 004F56A8 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F56B0);  // 004F56AB call 0x0011EB50
    Push(c, c.ecx);  // 004F56B0 push ecx
    c.ecx = R32(0x921DBCu);  // 004F56B1 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004F56B7 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004F56BD mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F56BF mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F56C3 mov [eax], edx
    CallAt(c, 0x004F4900, 0x004F56CA);  // 004F56C5 call 0x004F4900
    c.esp = c.esp + 0x10u;  // 004F56CA add esp, 0x10
    return Ret(c);  // 004F56CD ret
}

// BroLvl_kasserine_pass_WaitTill_4F6220 (004F6220): the texts Sniper_fire, sniper_hit; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_CallThread_ent_i_i_KASSPASS, Scr_CallThread_ent_hash_ORAN_4B09E0; the script interface's 0x922188, 0x9221E4; an SEH frame
void BroLvl_kasserine_pass_WaitTill_4F6220(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F6220 push 0xFFFFFFFF
    Push(c, 0x34670Eu);  // 004F6222 push 0x34670E
    c.eax = R32(c.fs_base);  // 004F6227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F622D push eax
    W32(c.fs_base, c.esp);  // 004F622E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004F6235 sub esp, 0x0C
    Push(c, c.esi);  // 004F6238 push esi
    c.esi = R32(c.esp + 0x20u);  // 004F6239 mov esi, [esp+0x20]
    Push(c, c.edi);  // 004F623D push edi
    Push(c, 0x6730AE8u);  // 004F623E push 0x6730AE8
    Push(c, c.esi);  // 004F6243 push esi
    CallAt(c, R32(0x922188u), 0x004F624A);  // 004F6244 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004F624A add esp, 0x08
    Push(c, 0x800024u);  // 004F624D push 0x800024
    c.ecx = c.esp + 0x28u;  // 004F6252 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004F625B);  // 004F6256 call 0x0011EB50
    Push(c, 0x0u);  // 004F625B push 0x00
    Push(c, 0x0u);  // 004F625D push 0x00
    Push(c, 0xED34C1BCu);  // 004F625F push 0xED34C1BC
    c.eax = c.esp + 0x30u;  // 004F6264 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004F6268 push eax
    Push(c, c.esi);  // 004F6269 push esi
    W32(c.esp + 0x30u, 0x0u);  // 004F626A mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221E4u), 0x004F6278);  // 004F6272 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 004F6278 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 004F627B lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, c.eax);  // 004F627F mov [esp+0x0C], eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004F6283 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F6290);  // 004F628B call 0x0011D640
    c.eax = 0xED34C1BCu;  // 004F6290 mov eax, 0xED34C1BC
    Push(c, c.eax);  // 004F6295 push eax
    Push(c, c.ecx);  // 004F6296 push ecx
    c.eax = c.esp;  // 004F6297 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004F6299 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 004F629D mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F62A4);  // 004F629F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F62A4 add esp, 0x08
    Push(c, 0x80048Cu);  // 004F62A7 push 0x80048C
    c.ecx = c.esp + 0xCu;  // 004F62AC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F62B5);  // 004F62B0 call 0x0011EB50
    c.edi = R32(c.esp + 0x28u);  // 004F62B5 mov edi, [esp+0x28]
    Push(c, 0x0u);  // 004F62B9 push 0x00
    Push(c, 0x0u);  // 004F62BB push 0x00
    Push(c, 0xED34C1BCu);  // 004F62BD push 0xED34C1BC
    c.ecx = c.esp + 0x14u;  // 004F62C2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F62C6 push ecx
    Push(c, c.edi);  // 004F62C7 push edi
    W32(c.esp + 0x30u, 0x1u);  // 004F62C8 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221E4u), 0x004F62D6);  // 004F62D0 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 004F62D6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004F62D9 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.eax);  // 004F62DD mov [esp+0x24], eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004F62E1 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F62EE);  // 004F62E9 call 0x0011D640
    c.eax = 0xED34C1BCu;  // 004F62EE mov eax, 0xED34C1BC
    Push(c, c.eax);  // 004F62F3 push eax
    Push(c, c.ecx);  // 004F62F4 push ecx
    c.eax = c.esp;  // 004F62F5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004F62F7 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004F62FB mov [eax], edi
    CallAt(c, 0x0011E570, 0x004F6302);  // 004F62FD call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F6302 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F6307 add esp, 0x08
    if (c.eax != 0) {  // 004F630C jz 0x004F6313
        c.ecx = c.eax + 0x4u;  // 004F630E lea ecx, [eax+0x04]
        goto loc_004F6315;  // 004F6311 jmp 0x004F6315
    }
    c.ecx = 0u;  // 004F6313 xor ecx, ecx
loc_004F6315:
    c.edx = c.esp + 0x24u;  // 004F6315 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004F6319 push edx
    c.eax = c.esp + 0x10u;  // 004F631A lea eax, [esp+0x10]
    Push(c, c.eax);  // 004F631E push eax
    Push(c, c.ecx);  // 004F631F push ecx
    c.ecx = R32(c.ecx);  // 004F6320 mov ecx, [ecx]
    c.eax = c.esp;  // 004F6322 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004F6324 mov [esp+0x1C], esp
    Push(c, 0x4F1790u);  // 004F6328 push 0x4F1790
    Push(c, 0x0u);  // 004F632D push 0x00
    Push(c, 0x0u);  // 004F632F push 0x00
    Push(c, 0x0u);  // 004F6331 push 0x00
    Push(c, 0x0u);  // 004F6333 push 0x00
    W32(c.eax, c.ecx);  // 004F6335 mov [eax], ecx
    CallAt(c, 0x0052CE50, 0x004F633C);  // 004F6337 call 0x0052CE50
    c.esp = c.esp + 0x20u;  // 004F633C add esp, 0x20
    c.edx = c.esp + 0x28u;  // 004F633F lea edx, [esp+0x28]
    Push(c, c.edx);  // 004F6343 push edx
    Push(c, c.ecx);  // 004F6344 push ecx
    c.eax = c.esp;  // 004F6345 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004F6347 mov [esp+0x2C], esp
    Push(c, 0x4F17C0u);  // 004F634B push 0x4F17C0
    Push(c, 0x0u);  // 004F6350 push 0x00
    Push(c, 0x0u);  // 004F6352 push 0x00
    Push(c, 0x0u);  // 004F6354 push 0x00
    Push(c, 0x0u);  // 004F6356 push 0x00
    W32(c.eax, c.esi);  // 004F6358 mov [eax], esi
    CallAt(c, 0x004B09E0, 0x004F635F);  // 004F635A call 0x004B09E0
    c.ecx = R32(c.esp + 0x30u);  // 004F635F mov ecx, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 004F6363 add esp, 0x1C
    c.edi = Pop(c);  // 004F6366 pop edi
    W32(c.fs_base, c.ecx);  // 004F6367 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F636E pop esi
    c.esp = c.esp + 0x18u;  // 004F636F add esp, 0x18
    return Ret(c);  // 004F6372 ret
}

// BroLvl_kasserine_pass_TigerDeath_RunOn_4FB3B0 (004FB3B0): the texts v_tiger, v_tiger_d1, vehicle_explode; calls ScrHandle_GetString2B28, ScriptString_Equals, ScriptString_Release, ScrField_Slot_D6EAFAD9, ScriptString_SetText, ScrField_Slot_CC2BACA1, Scr_WaitTillOutputEnt_ORAN; the script interface's 0x922548, 0x9221DC, 0x922B20, 0x922444; an SEH frame
void BroLvl_kasserine_pass_TigerDeath_RunOn_4FB3B0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004FB3B0 push 0xFFFFFFFF
    Push(c, 0x346AC6u);  // 004FB3B2 push 0x346AC6
    c.eax = R32(c.fs_base);  // 004FB3B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FB3BD push eax
    W32(c.fs_base, c.esp);  // 004FB3BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004FB3C5 sub esp, 0x1C
    Push(c, c.ebx);  // 004FB3C8 push ebx
    Push(c, c.esi);  // 004FB3C9 push esi
    c.eax = c.esp + 0x8u;  // 004FB3CA lea eax, [esp+0x08]
    Push(c, c.eax);  // 004FB3CE push eax
    c.ecx = c.esp + 0x38u;  // 004FB3CF lea ecx, [esp+0x38]
    CallAt(c, 0x00119DE0, 0x004FB3D8);  // 004FB3D3 call 0x00119DE0
    Push(c, 0x8007E8u);  // 004FB3D8 push 0x8007E8
    Push(c, c.eax);  // 004FB3DD push eax
    W32(c.esp + 0x34u, 0x0u);  // 004FB3DE mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D7C0, 0x004FB3EB);  // 004FB3E6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FB3EB add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004FB3EE lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004FB3F2 mov bl, al
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004FB3F4 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FB401);  // 004FB3FC call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.esi = R32(c.esp + 0x34u);  // 004FB403 mov esi, [esp+0x34]
    if (ua != 0) {  // 004FB407 jz 0x004FB426
        Push(c, 0x8007DCu);  // 004FB409 push 0x8007DC
        Push(c, c.ecx);  // 004FB40E push ecx
        c.eax = c.esp;  // 004FB40F mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 004FB411 mov [esp+0x3C], esp
        W32(c.eax, c.esi);  // 004FB415 mov [eax], esi
        CallAt(c, 0x0012CF80, 0x004FB41C);  // 004FB417 call 0x0012CF80
        c.esp = c.esp + 0x4u;  // 004FB41C add esp, 0x04
        c.ecx = c.eax;  // 004FB41F mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004FB426);  // 004FB421 call 0x0011DD20
    }
    Push(c, 0x7F4E40u);  // 004FB426 push 0x7F4E40
    Push(c, c.ecx);  // 004FB42B push ecx
    c.eax = c.esp;  // 004FB42C mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004FB42E mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 004FB432 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004FB439);  // 004FB434 call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004FB439 add esp, 0x04
    c.ecx = c.eax;  // 004FB43C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FB443);  // 004FB43E call 0x0011DD20
    c.ecx = c.esp + 0x34u;  // 004FB443 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004FB447 push ecx
    c.eax = 0x6730AE8u;  // 004FB448 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004FB44D push eax
    Push(c, c.ecx);  // 004FB44E push ecx
    c.eax = c.esp;  // 004FB44F mov eax, esp
    W32(c.esp + 0x40u, 0x0u);  // 004FB451 mov dword ptr [esp+0x40], 0x00
    W32(c.esp + 0x14u, c.esp);  // 004FB459 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004FB45D mov [eax], esi
    CallAt(c, 0x004B1590, 0x004FB464);  // 004FB45F call 0x004B1590
    c.esp = c.esp + 0x8u;  // 004FB464 add esp, 0x08
    c.eax = c.esp;  // 004FB467 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004FB469 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 004FB46D mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FB474);  // 004FB46F call 0x0012CF80
    Push(c, 0x0u);  // 004FB474 push 0x00
    Push(c, c.eax);  // 004FB476 push eax
    Push(c, c.esi);  // 004FB477 push esi
    CallAt(c, R32(0x922548u), 0x004FB47E);  // 004FB478 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004FB47E add esp, 0x0C
    c.eax = c.esp;  // 004FB481 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004FB483 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 004FB487 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004FB48E);  // 004FB489 call 0x0012BC60
    Push(c, 0x0u);  // 004FB48E push 0x00
    Push(c, 0x0u);  // 004FB490 push 0x00
    Push(c, 0x0u);  // 004FB492 push 0x00
    Push(c, c.eax);  // 004FB494 push eax
    Push(c, c.esi);  // 004FB495 push esi
    CallAt(c, R32(0x9221DCu), 0x004FB49C);  // 004FB496 call [0x009221DC]
    c.edx = c.esp + 0x30u;  // 004FB49C lea edx, [esp+0x30]
    Push(c, c.esi);  // 004FB4A0 push esi
    Push(c, c.edx);  // 004FB4A1 push edx
    CallAt(c, R32(0x922B20u), 0x004FB4A8);  // 004FB4A2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004FB4A8 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004FB4AA mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FB4AE mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 004FB4B1 push 0x44834000
    c.ecx = c.esp + 0x30u;  // 004FB4B6 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004FB4BA push ecx
    W32(c.esp + 0x38u, c.edx);  // 004FB4BB mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004FB4BF mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 004FB4C2 push 0x40400000
    Push(c, 0x3E800000u);  // 004FB4C7 push 0x3E800000
    W32(c.esp + 0x44u, c.eax);  // 004FB4CC mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x004FB4D6);  // 004FB4D0 call [0x00922444]
    c.ecx = R32(c.esp + 0x54u);  // 004FB4D6 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x30u;  // 004FB4DA add esp, 0x30
    c.esi = Pop(c);  // 004FB4DD pop esi
    W32(c.fs_base, c.ecx);  // 004FB4DE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FB4E5 pop ebx
    c.esp = c.esp + 0x28u;  // 004FB4E6 add esp, 0x28
    return Ret(c);  // 004FB4E9 ret
}

// BroLvl_kasserine_pass_WaitTillLoop_4FB800 (004FB800): the texts KPA_ADDL16_DEN_Yougonnast, KPA_ADDL17_DEN_Followme; calls Scr_WaitTill, Scr_Wait, ScriptString_FromText, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900; the script interface's 0x922188, 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_WaitTillLoop_4FB800(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 004FB800 sub esp, 0x30
    Push(c, c.ebx);  // 004FB803 push ebx
    Push(c, c.ebp);  // 004FB804 push ebp
    Push(c, c.esi);  // 004FB805 push esi
    c.esi = R32(c.esp + 0x40u);  // 004FB806 mov esi, [esp+0x40]
    Push(c, c.edi);  // 004FB80A push edi
    Push(c, 0xEDC6DDD3u);  // 004FB80B push 0xEDC6DDD3
    Push(c, c.esi);  // 004FB810 push esi
    c.ebp = 0u;  // 004FB811 xor ebp, ebp
    CallAt(c, R32(0x922188u), 0x004FB819);  // 004FB813 call [0x00922188]
    c.eax = R32(0x921DBCu);  // 004FB819 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004FB81E add esp, 0x08
    if (c.eax != 0) {  // 004FB823 jz 0x004FB82A
        c.eax = c.eax + 0x4u;  // 004FB825 add eax, 0x04
        goto loc_004FB82C;  // 004FB828 jmp 0x004FB82C
    }
    c.eax = 0u;  // 004FB82A xor eax, eax
loc_004FB82C:
    c.eax = R32(c.eax);  // 004FB82C mov eax, [eax]
    Push(c, 0x5CAAE04Au);  // 004FB82E push 0x5CAAE04A
    Push(c, c.eax);  // 004FB833 push eax
    CallAt(c, R32(0x922188u), 0x004FB83A);  // 004FB834 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004FB83A add esp, 0x08
    c.eax = 0x32304Cu;  // 004FB83D mov eax, 0x32304C
    Push(c, c.eax);  // 004FB842 push eax
    Push(c, c.ecx);  // 004FB843 push ecx
    c.eax = c.esp;  // 004FB844 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004FB846 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 004FB84A mov [eax], esi
    CallAt(c, 0x0011E570, 0x004FB851);  // 004FB84C call 0x0011E570
    Push(c, 0x40000000u);  // 004FB851 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004FB85B);  // 004FB856 call 0x0011E4F0
    c.ebx = R32(c.esp + 0x54u);  // 004FB85B mov ebx, [esp+0x54]
    c.edi = 0xD8F46512u;  // 004FB85F mov edi, 0xD8F46512
loc_004FB864:
    c.eax = c.ebp;  // 004FB864 mov eax, ebp
    c.esp = c.esp + 0xCu;  // 004FB866 add esp, 0x0C
    c.eax = c.eax & 0x80000001u;  // 004FB869 and eax, 0x80000001
    ua = c.eax; ub = 0u;  // 004FB869 and eax, 0x80000001 (the zero flag of its result)
    if (int32_t(c.eax) < 0) {  // 004FB86E jns 0x004FB875
        c.eax = c.eax - 1u;  // 004FB870 dec eax
        c.eax = c.eax | 0xFFFFFFFEu;  // 004FB871 or eax, 0xFFFFFFFE
        c.eax = c.eax + 1u;  // 004FB874 inc eax
    }
    ua = c.eax; ub = 0u;  // 004FB874 inc eax (the zero flag of its result)
    Push(c, c.ecx);  // 004FB875 push ecx
    c.eax = c.esp;  // 004FB876 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004FB878 mov [esp+0x48], esp
    Push(c, c.ecx);  // 004FB87C push ecx
    W8(c.eax, uint8_t(0x0u));  // 004FB87D mov byte ptr [eax], 0x00
    W32(c.esp + 0x4Cu, c.esp);  // 004FB880 mov [esp+0x4C], esp
    c.ecx = c.esp;  // 004FB884 mov ecx, esp
    if (ua != ub) goto loc_004FB88F;  // 004FB886 jnz 0x004FB88F (the zero flag of the cmp or test before each way in)
    Push(c, 0x800808u);  // 004FB888 push 0x800808
    goto loc_004FB894;  // 004FB88D jmp 0x004FB894
loc_004FB88F:
    Push(c, 0x8007F0u);  // 004FB88F push 0x8007F0
loc_004FB894:
    CallAt(c, 0x0011EB50, 0x004FB899);  // 004FB894 call 0x0011EB50
    Push(c, c.ecx);  // 004FB899 push ecx
    c.ecx = R32(0x921DBCu);  // 004FB89A mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004FB8A0 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004FB8A6 mov eax, esp
    W32(c.eax, c.edx);  // 004FB8A8 mov [eax], edx
    W32(c.esp + 0x50u, c.esp);  // 004FB8AA mov [esp+0x50], esp
    CallAt(c, 0x004F4900, 0x004FB8B3);  // 004FB8AE call 0x004F4900
    c.esp = c.esp + 0xCu;  // 004FB8B3 add esp, 0x0C
    c.eax = c.esp + 0x28u;  // 004FB8B6 lea eax, [esp+0x28]
    Push(c, c.esi);  // 004FB8BA push esi
    Push(c, c.eax);  // 004FB8BB push eax
    c.ebp = c.ebp + 1u;  // 004FB8BC inc ebp
    CallAt(c, R32(0x922BA0u), 0x004FB8C3);  // 004FB8BD call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004FB8C3 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 004FB8C5 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FB8C9 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 004FB8CC mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 004FB8D0 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 004FB8D3 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 004FB8D7 push esi
    Push(c, c.ecx);  // 004FB8D8 push ecx
    W32(c.esp + 0x28u, c.eax);  // 004FB8D9 mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x004FB8E3);  // 004FB8DD call [0x00922B20]
    c.edx = R32(c.eax);  // 004FB8E3 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 004FB8E5 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FB8E9 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 004FB8EC mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FB8F0 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 004FB8F3 push ebx
    c.eax = c.esp + 0x24u;  // 004FB8F4 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004FB8F8 push eax
    c.ecx = c.esp + 0x34u;  // 004FB8F9 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004FB8FD push ecx
    Push(c, 0xD8F46512u);  // 004FB8FE push 0xD8F46512
    Push(c, c.esi);  // 004FB903 push esi
    W32(c.esp + 0x48u, c.edx);  // 004FB904 mov [esp+0x48], edx
    CallAt(c, R32(0x9224C0u), 0x004FB90E);  // 004FB908 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 004FB90E add esp, 0x24
    Push(c, c.edi);  // 004FB911 push edi
    Push(c, c.ecx);  // 004FB912 push ecx
    c.eax = c.esp;  // 004FB913 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004FB915 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 004FB919 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004FB920);  // 004FB91B call 0x0011E570
    Push(c, 0x40800000u);  // 004FB920 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x004FB92A);  // 004FB925 call 0x0011E4F0
    goto loc_004FB864;  // 004FB92A jmp 0x004FB864
}

// BroLvl_kasserine_pass_EmplacedStuartCoax_WaitLoop_500850 (00500850): the texts tag_guncoax, e2_emplaced_stuart_target; calls ScriptString_FromText, Scr_StartThread_ent_str_str_PROLOGUE, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_Wait; the script interface's 0x922188, 0x92222C, 0x922928, 0x92216C, 0x922230; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_EmplacedStuartCoax_WaitLoop_500850(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00500850 push 0xFFFFFFFF
    Push(c, 0x34714Eu);  // 00500852 push 0x34714E
    c.eax = R32(c.fs_base);  // 00500857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050085D push eax
    W32(c.fs_base, c.esp);  // 0050085E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00500865 sub esp, 0x10
    Push(c, c.ebx);  // 00500868 push ebx
    Push(c, c.ebp);  // 00500869 push ebp
    Push(c, c.esi);  // 0050086A push esi
    Push(c, c.edi);  // 0050086B push edi
    c.edi = R32(c.esp + 0x30u);  // 0050086C mov edi, [esp+0x30]
    Push(c, 0x6730AE8u);  // 00500870 push 0x6730AE8
    Push(c, c.edi);  // 00500875 push edi
    CallAt(c, R32(0x922188u), 0x0050087C);  // 00500876 call [0x00922188]
    Push(c, 0x6AFDF593u);  // 0050087C push 0x6AFDF593
    Push(c, c.edi);  // 00500881 push edi
    CallAt(c, R32(0x922188u), 0x00500888);  // 00500882 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 00500888 add esp, 0x10
    Push(c, 0x838714u);  // 0050088B push 0x838714
    c.ecx = c.esp + 0x34u;  // 00500890 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00500899);  // 00500894 call 0x0011EB50
    Push(c, c.eax);  // 00500899 push eax
    Push(c, 0x922E90u);  // 0050089A push 0x922E90
    Push(c, c.ecx);  // 0050089F push ecx
    c.eax = c.esp;  // 005008A0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005008A2 mov [esp+0x1C], esp
    c.ebx = 0u;  // 005008A6 xor ebx, ebx
    Push(c, 0x1676F0u);  // 005008A8 push 0x1676F0
    Push(c, c.ebx);  // 005008AD push ebx
    Push(c, c.ebx);  // 005008AE push ebx
    Push(c, c.ebx);  // 005008AF push ebx
    Push(c, c.ebx);  // 005008B0 push ebx
    W32(c.esp + 0x48u, c.ebx);  // 005008B1 mov [esp+0x48], ebx
    W32(c.eax, c.edi);  // 005008B5 mov [eax], edi
    CallAt(c, 0x0045AFF0, 0x005008BC);  // 005008B7 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 005008BC add esp, 0x20
    c.ecx = c.esp + 0x30u;  // 005008BF lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005008C3 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005008D0);  // 005008CB call 0x0011D640
    W32(c.esp + 0x14u, c.ebx);  // 005008D0 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005008D4 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005008D8 mov [esp+0x1C], ebx
    Push(c, 0x800BF4u);  // 005008DC push 0x800BF4
    c.ecx = c.esp + 0x34u;  // 005008E1 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, 0x1u);  // 005008E5 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x005008F2);  // 005008ED call 0x0011EB50
    Push(c, c.ebx);  // 005008F2 push ebx
    c.ecx = c.esp + 0x18u;  // 005008F3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005008F7 push ecx
    c.eax = 0xD786B4Cu;  // 005008F8 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005008FD push eax
    c.edx = c.esp + 0x3Cu;  // 005008FE lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00500902 push edx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00500903 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011F5D0, 0x0050090D);  // 00500908 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0050090D add esp, 0x10
    c.ecx = c.esp + 0x30u;  // 00500910 lea ecx, [esp+0x30]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00500914 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x0050091E);  // 00500919 call 0x0011D640
    LoadSS(c, 0, R32(0x83EB90u));  // 0050091E movss xmm0, dword ptr [0x0083EB90]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00500926 movss [esp+0x30], xmm0
    c.ebp = R32(c.esp + 0x30u);  // 0050092C mov ebp, [esp+0x30]
loc_00500930:
    c.eax = R32(c.esp + 0x1Cu);  // 00500930 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00500934 push eax
    CallAt(c, R32(0x92222Cu), 0x0050093B);  // 00500935 call [0x0092222C]
    c.esi = c.eax;  // 0050093B mov esi, eax
    c.eax = R32(c.esp + 0x20u);  // 0050093D mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00500941 add esp, 0x04
    if (c.esi >= c.eax) {  // 00500946 jb 0x00500959
        c.edx = c.esi + 0x4u;  // 00500948 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0050094B push edx
        c.eax = c.esi + 0x1u;  // 0050094C lea eax, [esi+0x01]
        Push(c, c.eax);  // 0050094F push eax
        c.ecx = c.esp + 0x1Cu;  // 00500950 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x00500959);  // 00500954 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x14u);  // 00500959 mov ecx, [esp+0x14]
    Push(c, 0x1Cu);  // 0050095D push 0x1C
    c.esi = c.ecx + c.esi * 4;  // 0050095F lea esi, [ecx+esi*4]
    CallAt(c, R32(0x922928u), 0x00500968);  // 00500962 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00500968 add esp, 0x04
    if (c.eax != c.ebx) {  // 0050096D jz 0x0050098F
        W32(c.eax, 0x7FFBA8u);  // 0050096F mov dword ptr [eax], 0x7FFBA8
        W32(c.eax + 0x4u, 0x4F99F0u);  // 00500975 mov dword ptr [eax+0x04], 0x4F99F0
        W32(c.eax + 0x8u, c.edi);  // 0050097C mov [eax+0x08], edi
        c.edx = R32(c.esi);  // 0050097F mov edx, [esi]
        W32(c.eax + 0xCu, c.edx);  // 00500981 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00500984 mov byte ptr [eax+0x10], bl
        W32(c.eax + 0x14u, c.ebp);  // 00500987 mov [eax+0x14], ebp
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0050098A mov byte ptr [eax+0x18], bl
        goto loc_00500991;  // 0050098D jmp 0x00500991
    }
    c.eax = 0u;  // 0050098F xor eax, eax
loc_00500991:
    Push(c, c.ebx);  // 00500991 push ebx
    Push(c, c.eax);  // 00500992 push eax
    Push(c, c.edi);  // 00500993 push edi
    Push(c, c.ebx);  // 00500994 push ebx
    Push(c, c.ebx);  // 00500995 push ebx
    Push(c, c.ebx);  // 00500996 push ebx
    CallAt(c, R32(0x92216Cu), 0x0050099D);  // 00500997 call [0x0092216C]
    Push(c, 0x40A00000u);  // 0050099D push 0x40A00000
    CallAt(c, R32(0x922230u), 0x005009A8);  // 005009A2 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005009A8 fadd [0x0083EBA8]
    c.esp = c.esp + 0x18u;  // 005009AE add esp, 0x18
    FstpF(c, c.esp);  // 005009B1 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005009B9);  // 005009B4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005009B9 add esp, 0x04
    goto loc_00500930;  // 005009BC jmp 0x00500930
}

// BroLvl_kasserine_pass_SniperKillPlayer_WaitOnObjectLoop_502D80 (00502D80): the texts e6_sniper_kill_player, e7andbeyond_mission_fail; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x92249C, 0x9221C4; a loop; an SEH frame
void BroLvl_kasserine_pass_SniperKillPlayer_WaitOnObjectLoop_502D80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00502D80 push 0xFFFFFFFF
    Push(c, 0x34737Eu);  // 00502D82 push 0x34737E
    c.eax = R32(c.fs_base);  // 00502D87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00502D8D push eax
    W32(c.fs_base, c.esp);  // 00502D8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00502D95 sub esp, 0x14
    Push(c, c.esi);  // 00502D98 push esi
    Push(c, c.edi);  // 00502D99 push edi
    c.edi = 0u;  // 00502D9A xor edi, edi
    Push(c, c.edi);  // 00502D9C push edi
    Push(c, 0x46162000u);  // 00502D9D push 0x46162000
    Push(c, 0x45994000u);  // 00502DA2 push 0x45994000
    CallAt(c, R32(0x92249Cu), 0x00502DAD);  // 00502DA7 call [0x0092249C]
    Push(c, c.eax);  // 00502DAD push eax
    CallAt(c, 0x0011E780, 0x00502DB3);  // 00502DAE call 0x0011E780
    c.esp = c.esp + 0x10u;  // 00502DB3 add esp, 0x10
    Push(c, 0x800E80u);  // 00502DB6 push 0x800E80
    c.ecx = c.esp + 0xCu;  // 00502DBB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00502DC4);  // 00502DBF call 0x0011EB50
    Push(c, c.edi);  // 00502DC4 push edi
    Push(c, c.edi);  // 00502DC5 push edi
    Push(c, c.edi);  // 00502DC6 push edi
    c.eax = c.esp + 0x14u;  // 00502DC7 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00502DCB push 0xD786B4C
    Push(c, c.eax);  // 00502DD0 push eax
    W32(c.esp + 0x38u, c.edi);  // 00502DD1 mov [esp+0x38], edi
    CallAt(c, R32(0x9221C4u), 0x00502DDB);  // 00502DD5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00502DDB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00502DDE lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00502DE2 mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00502DE4 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00502DF1);  // 00502DEC call 0x0011D640
    Push(c, c.ecx);  // 00502DF1 push ecx
    c.eax = c.esp;  // 00502DF2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00502DF4 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00502DF8 mov [eax], esi
    CallAt(c, 0x0019B830, 0x00502DFF);  // 00502DFA call 0x0019B830
    c.esp = c.esp + 0x4u;  // 00502DFF add esp, 0x04
    W32(c.esp + 0x10u, c.edi);  // 00502E02 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 00502E06 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 00502E0A mov [esp+0x18], edi
    Push(c, 0x800E64u);  // 00502E0E push 0x800E64
    c.ecx = c.esp + 0x10u;  // 00502E13 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0x1u);  // 00502E17 mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011EB50, 0x00502E24);  // 00502E1F call 0x0011EB50
    Push(c, c.edi);  // 00502E24 push edi
    c.ecx = c.esp + 0x14u;  // 00502E25 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00502E29 push ecx
    c.eax = 0xD786B4Cu;  // 00502E2A mov eax, 0xD786B4C
    Push(c, c.eax);  // 00502E2F push eax
    c.edx = c.esp + 0x18u;  // 00502E30 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00502E34 push edx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00502E35 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011F5D0, 0x00502E3F);  // 00502E3A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00502E3F add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00502E42 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00502E46 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D640, 0x00502E50);  // 00502E4B call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 00502E50 mov eax, [esp+0x18]
    c.ecx = 0u;  // 00502E54 xor ecx, ecx
    c.esi = 0u;  // 00502E56 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00502E5A setnle cl
    if (c.ecx == c.edi) goto loc_00502EA9;  // 00502E5F jz 0x00502EA9
loc_00502E61:
    if (c.esi < c.eax) {  // 00502E63 jnb 0x00502E6E
        c.eax = R32(c.esp + 0x10u);  // 00502E65 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 00502E69 lea eax, [eax+esi*4]
        goto loc_00502E86;  // 00502E6C jmp 0x00502E86
    }
    c.eax = c.esi + 0x1u;  // 00502E6E lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00502E71 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00502E74 push ecx
    Push(c, c.eax);  // 00502E75 push eax
    c.ecx = c.esp + 0x18u;  // 00502E76 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00502E7F);  // 00502E7A call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00502E7F mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00502E83 lea eax, [edx+esi*4]
loc_00502E86:
    c.eax = R32(c.eax);  // 00502E86 mov eax, [eax]
    Push(c, c.ecx);  // 00502E88 push ecx
    c.ecx = c.esp;  // 00502E89 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00502E8B mov [esp+0x0C], esp
    W32(c.ecx, c.eax);  // 00502E8F mov [ecx], eax
    CallAt(c, 0x0019B830, 0x00502E96);  // 00502E91 call 0x0019B830
    c.eax = R32(c.esp + 0x1Cu);  // 00502E96 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00502E9A add esp, 0x04
    c.esi = c.esi + 1u;  // 00502E9D inc esi
    c.ecx = 0u;  // 00502E9E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00502EA2 setl cl
    if (c.ecx != c.edi) goto loc_00502E61;  // 00502EA7 jnz 0x00502E61
loc_00502EA9:
    c.eax = R32(c.esp + 0x10u);  // 00502EA9 mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00502EAF mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 00502EB7 jz 0x00502EC2
        Push(c, c.eax);  // 00502EB9 push eax
        CallAt(c, 0x002F5E10, 0x00502EBF);  // 00502EBA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00502EBF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00502EC2 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00502EC6 pop edi
    W32(c.fs_base, c.ecx);  // 00502EC7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00502ECE pop esi
    c.esp = c.esp + 0x20u;  // 00502ECF add esp, 0x20
    return Ret(c);  // 00502ED2 ret
}

// BroLvl_kasserine_pass_Event7Lines_WaitLoop_503CA0 (00503CA0): a piece of BroLvl_kasserine_pass_Event7Lines (+0xD0); the texts e7_mortars; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Wait, DynArray_Resize, BroLvl_kasserine_pass_ForceKillOnDeath; the script interface's 0x922188, 0x922230, 0x92222C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_Event7Lines_WaitLoop_503CA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00503CA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00503CA6 push 0xFFFFFFFF
    Push(c, 0x347464u);  // 00503CA8 push 0x347464
    Push(c, c.eax);  // 00503CAD push eax
    c.eax = R32(0x921DBCu);  // 00503CAE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00503CB3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00503CBA sub esp, 0x10
    Push(c, c.ebx);  // 00503CBD push ebx
    c.ebx = 0u;  // 00503CBE xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00503CC2 push esi
    Push(c, c.edi);  // 00503CC3 push edi
    if (ua != ub) {  // 00503CC4 jz 0x00503CCB
        c.eax = c.eax + 0x4u;  // 00503CC6 add eax, 0x04
        goto loc_00503CCD;  // 00503CC9 jmp 0x00503CCD
    }
    c.eax = 0u;  // 00503CCB xor eax, eax
loc_00503CCD:
    c.eax = R32(c.eax);  // 00503CCD mov eax, [eax]
    Push(c, 0x7BC1CB33u);  // 00503CCF push 0x7BC1CB33
    Push(c, c.eax);  // 00503CD4 push eax
    CallAt(c, R32(0x922188u), 0x00503CDB);  // 00503CD5 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00503CDB add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 00503CDE mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00503CE2 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00503CE6 mov [esp+0x18], ebx
    Push(c, 0x800FB8u);  // 00503CEA push 0x800FB8
    c.ecx = c.esp + 0x10u;  // 00503CEF lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 00503CF3 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00503CFC);  // 00503CF7 call 0x0011EB50
    Push(c, c.ebx);  // 00503CFC push ebx
    c.ecx = c.esp + 0x14u;  // 00503CFD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00503D01 push ecx
    c.eax = 0xD786B4Cu;  // 00503D02 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00503D07 push eax
    c.edx = c.esp + 0x18u;  // 00503D08 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00503D0C push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00503D0D mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x00503D17);  // 00503D12 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00503D17 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00503D1A lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00503D1E mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00503D27);  // 00503D22 call 0x0011D640
    c.edi = R32(c.esp + 0x2Cu);  // 00503D27 mov edi, [esp+0x2C]
    goto loc_00503D30;  // 00503D2B jmp 0x00503D30
loc_00503D30:
    Push(c, 0x40800000u);  // 00503D30 push 0x40800000
    CallAt(c, R32(0x922230u), 0x00503D3B);  // 00503D35 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00503D3B fadd [0x0083EC9C]
    FstpF(c, c.esp);  // 00503D41 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00503D49);  // 00503D44 call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 00503D49 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00503D4D push eax
    CallAt(c, R32(0x92222Cu), 0x00503D54);  // 00503D4E call [0x0092222C]
    LoadSS(c, 0, R32(0x83EBC4u));  // 00503D54 movss xmm0, dword ptr [0x0083EBC4]
    c.esp = c.esp + 0x4u;  // 00503D5C add esp, 0x04
    c.esi = c.eax;  // 00503D5F mov esi, eax
    c.eax = c.esp;  // 00503D61 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00503D63 mov [esp+0x30], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00503D67 mov byte ptr [eax], bl
    Push(c, c.ecx);  // 00503D69 push ecx
    c.eax = c.esp;  // 00503D6A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00503D6C mov [esp+0x34], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00503D70 movss [eax], xmm0
    Push(c, c.ecx);  // 00503D74 push ecx
    c.eax = c.esp;  // 00503D75 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00503D77 mov byte ptr [eax], 0x01
    ua = c.esi; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x38u, c.esp);  // 00503D7E mov [esp+0x38], esp
    if (ua >= ub) {  // 00503D82 jb 0x00503D95
        c.edx = c.esi + 0x4u;  // 00503D84 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00503D87 push edx
        c.eax = c.esi + 0x1u;  // 00503D88 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00503D8B push eax
        c.ecx = c.esp + 0x24u;  // 00503D8C lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00503D95);  // 00503D90 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00503D95 mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx + c.esi * 4);  // 00503D99 mov edx, [ecx+esi*4]
    Push(c, c.ecx);  // 00503D9C push ecx
    c.eax = c.ecx + c.esi * 4;  // 00503D9D lea eax, [ecx+esi*4]
    c.ecx = c.esp;  // 00503DA0 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00503DA2 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 00503DA6 push ecx
    c.eax = c.esp;  // 00503DA7 mov eax, esp
    W32(c.ecx, c.edx);  // 00503DA9 mov [ecx], edx
    W32(c.esp + 0x40u, c.esp);  // 00503DAB mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00503DAF mov [eax], edi
    CallAt(c, 0x004F99F0, 0x00503DB6);  // 00503DB1 call 0x004F99F0
    c.esp = c.esp + 0x14u;  // 00503DB6 add esp, 0x14
    goto loc_00503D30;  // 00503DB9 jmp 0x00503D30
}

// BroLvl_kasserine_pass_Event1MountHalftrack_Wait_508E40 (00508E40): a piece of BroLvl_kasserine_pass_Event1MountHalftrack (+0x2C0); the texts e3_destroy_stuart_trigger, kasserine_pass_ev3::KillEmplacedStuart, destroyme_stuart; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_HashName; the script interface's 0x922188, 0x9221C4, 0x9221C0, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_pass_Event1MountHalftrack_Wait_508E40(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00508E40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00508E46 push 0xFFFFFFFF
    Push(c, 0x34790Bu);  // 00508E48 push 0x34790B
    Push(c, c.eax);  // 00508E4D push eax
    c.eax = R32(0x921DBCu);  // 00508E4E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00508E53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00508E5A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 00508E5F push esi
    Push(c, c.edi);  // 00508E60 push edi
    if (ua != 0) {  // 00508E61 jz 0x00508E68
        c.eax = c.eax + 0x4u;  // 00508E63 add eax, 0x04
        goto loc_00508E6A;  // 00508E66 jmp 0x00508E6A
    }
    c.eax = 0u;  // 00508E68 xor eax, eax
loc_00508E6A:
    c.eax = R32(c.eax);  // 00508E6A mov eax, [eax]
    Push(c, 0x870A18C0u);  // 00508E6C push 0x870A18C0
    Push(c, c.eax);  // 00508E71 push eax
    CallAt(c, R32(0x922188u), 0x00508E78);  // 00508E72 call [0x00922188]
    Push(c, 0x41700000u);  // 00508E78 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x00508E82);  // 00508E7D call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00508E82 add esp, 0x0C
    Push(c, 0x8013B0u);  // 00508E85 push 0x8013B0
    c.ecx = c.esp + 0xCu;  // 00508E8A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00508E93);  // 00508E8E call 0x0011EB50
    Push(c, 0x0u);  // 00508E93 push 0x00
    Push(c, 0x0u);  // 00508E95 push 0x00
    Push(c, 0x0u);  // 00508E97 push 0x00
    c.eax = c.esp + 0x14u;  // 00508E99 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00508E9D push 0xD786B4C
    Push(c, c.eax);  // 00508EA2 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00508EA3 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00508EB1);  // 00508EAB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00508EB1 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00508EB4 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00508EB8 mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00508EBA mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00508EC7);  // 00508EC2 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00508EC7 lea ecx, [esp+0x08]
    Push(c, 0x800C70u);  // 00508ECB push 0x800C70
    Push(c, c.ecx);  // 00508ED0 push ecx
    CallAt(c, 0x0011D890, 0x00508ED6);  // 00508ED1 call 0x0011D890
    c.eax = R32(c.eax);  // 00508ED6 mov eax, [eax]
    Push(c, c.eax);  // 00508ED8 push eax
    Push(c, 0xE2A210CFu);  // 00508ED9 push 0xE2A210CF
    Push(c, c.esi);  // 00508EDE push esi
    CallAt(c, R32(0x9221C0u), 0x00508EE5);  // 00508EDF call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 00508EE5 add esp, 0x14
    Push(c, 0x800120u);  // 00508EE8 push 0x800120
    c.ecx = c.esp + 0x10u;  // 00508EED lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00508EF6);  // 00508EF1 call 0x0011EB50
    Push(c, 0x0u);  // 00508EF6 push 0x00
    Push(c, 0x0u);  // 00508EF8 push 0x00
    Push(c, 0x0u);  // 00508EFA push 0x00
    c.edx = c.esp + 0x18u;  // 00508EFC lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00508F00 push 0xD786B4C
    Push(c, c.edx);  // 00508F05 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00508F06 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00508F14);  // 00508F0E call [0x009221C4]
    c.edi = c.eax;  // 00508F14 mov edi, eax
    c.eax = R32(0x921DBCu);  // 00508F16 mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x9B4u);  // 00508F1B mov esi, [eax+0x9B4]
    Push(c, 0x10u);  // 00508F21 push 0x10
    CallAt(c, R32(0x922928u), 0x00508F29);  // 00508F23 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00508F29 add esp, 0x18
    if (c.eax != 0) {  // 00508F2E jz 0x00508F45
        W32(c.eax, 0x7F4A28u);  // 00508F30 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4FFC20u);  // 00508F36 mov dword ptr [eax+0x04], 0x4FFC20
        W32(c.eax + 0x8u, c.esi);  // 00508F3D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00508F40 mov [eax+0x0C], edi
        goto loc_00508F47;  // 00508F43 jmp 0x00508F47
    }
    c.eax = 0u;  // 00508F45 xor eax, eax
loc_00508F47:
    Push(c, 0x0u);  // 00508F47 push 0x00
    Push(c, c.eax);  // 00508F49 push eax
    Push(c, c.esi);  // 00508F4A push esi
    Push(c, 0x0u);  // 00508F4B push 0x00
    Push(c, 0x0u);  // 00508F4D push 0x00
    Push(c, 0x0u);  // 00508F4F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00508F57);  // 00508F51 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00508F57 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00508F5A lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00508F5E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00508F6B);  // 00508F66 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00508F6B mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00508F6F pop edi
    W32(c.fs_base, c.ecx);  // 00508F70 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00508F77 pop esi
    c.esp = c.esp + 0x14u;  // 00508F78 add esp, 0x14
    return Ret(c);  // 00508F7B ret
}

// BroLvl_kasserine_pass_WaitTill_509C10 (00509C10): the texts kasspass_willyjeep_sniper, e7_theresourarmor_trigger; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroScr_TriggerOn; the script interface's 0x9225F0, 0x922BA0, 0x922B20, 0x9224C0, 0x9221C4, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_pass_WaitTill_509C10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00509C10 push 0xFFFFFFFF
    Push(c, 0x3479CDu);  // 00509C12 push 0x3479CD
    c.eax = R32(c.fs_base);  // 00509C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00509C1D push eax
    W32(c.fs_base, c.esp);  // 00509C1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00509C25 sub esp, 0x34
    Push(c, c.esi);  // 00509C28 push esi
    Push(c, c.edi);  // 00509C29 push edi
    c.edi = R32(0x8C87B0u);  // 00509C2A mov edi, [0x008C87B0]
    Push(c, 0x7FFA24u);  // 00509C30 push 0x7FFA24
    c.ecx = c.esp + 0xCu;  // 00509C35 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00509C3E);  // 00509C39 call 0x0011EB50
    c.esi = R32(c.esp + 0x4Cu);  // 00509C3E mov esi, [esp+0x4C]
    c.eax = c.esp + 0x8u;  // 00509C42 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00509C46 push eax
    Push(c, c.esi);  // 00509C47 push esi
    W32(c.esp + 0x4Cu, 0x0u);  // 00509C48 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9225F0u), 0x00509C56);  // 00509C50 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00509C56 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00509C59 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00509C5D mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00509C6A);  // 00509C65 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00509C6A lea ecx, [esp+0x24]
    Push(c, c.esi);  // 00509C6E push esi
    Push(c, c.ecx);  // 00509C6F push ecx
    CallAt(c, R32(0x922BA0u), 0x00509C76);  // 00509C70 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00509C76 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00509C78 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 00509C7C mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00509C7F mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 00509C83 mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 00509C86 lea eax, [esp+0x38]
    Push(c, c.esi);  // 00509C8A push esi
    Push(c, c.eax);  // 00509C8B push eax
    W32(c.esp + 0x24u, c.edx);  // 00509C8C mov [esp+0x24], edx
    CallAt(c, R32(0x922B20u), 0x00509C96);  // 00509C90 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00509C96 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00509C98 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00509C9C mov edx, [eax+0x04]
    Push(c, c.edi);  // 00509C9F push edi
    W32(c.esp + 0x30u, c.edx);  // 00509CA0 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00509CA4 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 00509CA7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00509CAB push ecx
    c.edx = c.esp + 0x30u;  // 00509CAC lea edx, [esp+0x30]
    Push(c, c.edx);  // 00509CB0 push edx
    Push(c, 0x54E3B2B6u);  // 00509CB1 push 0x54E3B2B6
    Push(c, c.esi);  // 00509CB6 push esi
    W32(c.esp + 0x44u, c.eax);  // 00509CB7 mov [esp+0x44], eax
    CallAt(c, R32(0x9224C0u), 0x00509CC1);  // 00509CBB call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00509CC1 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 00509CC4 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00509CC9 push eax
    Push(c, c.ecx);  // 00509CCA push ecx
    c.eax = c.esp;  // 00509CCB mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00509CCD mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00509CD1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00509CD8);  // 00509CD3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00509CD8 add esp, 0x08
    Push(c, 0x80147Cu);  // 00509CDB push 0x80147C
    c.ecx = c.esp + 0x50u;  // 00509CE0 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x00509CE9);  // 00509CE4 call 0x0011EB50
    Push(c, 0x0u);  // 00509CE9 push 0x00
    Push(c, 0x0u);  // 00509CEB push 0x00
    Push(c, 0x0u);  // 00509CED push 0x00
    c.eax = c.esp + 0x58u;  // 00509CEF lea eax, [esp+0x58]
    Push(c, 0xD786B4Cu);  // 00509CF3 push 0xD786B4C
    Push(c, c.eax);  // 00509CF8 push eax
    W32(c.esp + 0x58u, 0x1u);  // 00509CF9 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221C4u), 0x00509D07);  // 00509D01 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00509D07 add esp, 0x14
    c.ecx = c.esp + 0x4Cu;  // 00509D0A lea ecx, [esp+0x4C]
    c.edi = c.eax;  // 00509D0E mov edi, eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00509D10 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00509D1D);  // 00509D18 call 0x0011D640
    Push(c, c.ecx);  // 00509D1D push ecx
    c.eax = c.esp;  // 00509D1E mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00509D20 mov [esp+0x50], esp
    W32(c.eax, c.edi);  // 00509D24 mov [eax], edi
    CallAt(c, 0x0019B940, 0x00509D2B);  // 00509D26 call 0x0019B940
    Push(c, 0xCu);  // 00509D2B push 0x0C
    CallAt(c, R32(0x922928u), 0x00509D33);  // 00509D2D call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00509D33 add esp, 0x08
    if (c.eax != 0) {  // 00509D38 jz 0x00509D4C
        W32(c.eax, 0x7F5BA0u);  // 00509D3A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x503600u);  // 00509D40 mov dword ptr [eax+0x04], 0x503600
        W32(c.eax + 0x8u, c.esi);  // 00509D47 mov [eax+0x08], esi
        goto loc_00509D4E;  // 00509D4A jmp 0x00509D4E
    }
    c.eax = 0u;  // 00509D4C xor eax, eax
loc_00509D4E:
    Push(c, 0x0u);  // 00509D4E push 0x00
    Push(c, c.eax);  // 00509D50 push eax
    Push(c, c.esi);  // 00509D51 push esi
    Push(c, 0x0u);  // 00509D52 push 0x00
    Push(c, 0x0u);  // 00509D54 push 0x00
    Push(c, 0x0u);  // 00509D56 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00509D5E);  // 00509D58 call [0x0092216C]
    c.ecx = R32(c.esp + 0x54u);  // 00509D5E mov ecx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 00509D62 add esp, 0x18
    c.edi = Pop(c);  // 00509D65 pop edi
    W32(c.fs_base, c.ecx);  // 00509D66 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00509D6D pop esi
    c.esp = c.esp + 0x40u;  // 00509D6E add esp, 0x40
    return Ret(c);  // 00509D71 ret
}

// BroLvl_kasserine_pass_WaitLoop_509D80 (00509D80): a piece of FUN_00509c10 (+0x170); calls Scr_Wait, DynArray_Resize, Scr_StartThread_ent_f_f_PROLOGUE, Scr_AddThreadImport; a loop
void BroLvl_kasserine_pass_WaitLoop_509D80(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 00509D80 mov eax, [0x00921DBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x95Cu)));  // 00509D85 mov cl, byte ptr [eax+0x95C]
    c.esp = c.esp - 0x8u;  // 00509D8B sub esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 00509D90 push esi
    Push(c, c.edi);  // 00509D91 push edi
    if (ua != 0) goto loc_00509EA2;  // 00509D92 jnz 0x00509EA2
    Push(c, 0x40000000u);  // 00509D98 push 0x40000000
    W8(c.eax + 0x95Cu, uint8_t(0x1u));  // 00509D9D mov byte ptr [eax+0x95C], 0x01
    CallAt(c, 0x0011E4F0, 0x00509DA9);  // 00509DA4 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00509DA9 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x980u);  // 00509DAE mov ecx, [eax+0x980]
    c.edx = 0u;  // 00509DB4 xor edx, edx
    c.esp = c.esp + 0x4u;  // 00509DB6 add esp, 0x04
    c.esi = 0u;  // 00509DB9 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00509DBD setnle dl
    c.ecx = c.edx;  // 00509DC0 mov ecx, edx
    if (c.ecx == 0) goto loc_00509E3E;  // 00509DC4 jz 0x00509E3E
    LoadSS(c, 0, R32(0x83EAF4u));  // 00509DC6 movss xmm0, dword ptr [0x0083EAF4]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00509DCE movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00509DD4 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00509DDC movss [esp+0x0C], xmm0
loc_00509DE2:
    c.edi = c.eax + 0x978u;  // 00509DE2 lea edi, [eax+0x978]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00509DEB jnb 0x00509DF4
        c.eax = R32(c.edi);  // 00509DED mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00509DEF lea eax, [eax+esi*4]
        goto loc_00509E08;  // 00509DF2 jmp 0x00509E08
    }
    c.eax = c.esi + 0x1u;  // 00509DF4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00509DF7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00509DFA push ecx
    Push(c, c.eax);  // 00509DFB push eax
    c.ecx = c.edi;  // 00509DFC mov ecx, edi
    CallAt(c, 0x00015A90, 0x00509E03);  // 00509DFE call 0x00015A90
    c.edx = R32(c.edi);  // 00509E03 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00509E05 lea eax, [edx+esi*4]
loc_00509E08:
    c.eax = R32(c.eax);  // 00509E08 mov eax, [eax]
    c.ecx = c.esp + 0x8u;  // 00509E0A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00509E0E push ecx
    c.edx = c.esp + 0x10u;  // 00509E0F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00509E13 push edx
    Push(c, c.ecx);  // 00509E14 push ecx
    c.ecx = c.esp;  // 00509E15 mov ecx, esp
    Push(c, 0x13F550u);  // 00509E17 push 0x13F550
    Push(c, 0x0u);  // 00509E1C push 0x00
    Push(c, 0x0u);  // 00509E1E push 0x00
    Push(c, 0x0u);  // 00509E20 push 0x00
    Push(c, 0x0u);  // 00509E22 push 0x00
    W32(c.ecx, c.eax);  // 00509E24 mov [ecx], eax
    CallAt(c, 0x0045A8C0, 0x00509E2B);  // 00509E26 call 0x0045A8C0
    c.eax = R32(0x921DBCu);  // 00509E2B mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x980u);  // 00509E30 mov ecx, [eax+0x980]
    c.esp = c.esp + 0x20u;  // 00509E36 add esp, 0x20
    c.esi = c.esi + 1u;  // 00509E39 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00509DE2;  // 00509E3C jl 0x00509DE2
loc_00509E3E:
    c.ecx = R32(c.eax + 0x980u);  // 00509E3E mov ecx, [eax+0x980]
    c.esi = 0u;  // 00509E44 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00509EA2;  // 00509E48 jle 0x00509EA2
    c.ebx = c.ebx;  // 00509E4A lea ebx, [ebx]
loc_00509E50:
    c.edi = c.eax + 0x978u;  // 00509E50 lea edi, [eax+0x978]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00509E59 jnb 0x00509E62
        c.ecx = R32(c.edi);  // 00509E5B mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 00509E5D lea eax, [ecx+esi*4]
        goto loc_00509E76;  // 00509E60 jmp 0x00509E76
    }
    c.eax = c.esi + 0x1u;  // 00509E62 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00509E65 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00509E68 push edx
    Push(c, c.eax);  // 00509E69 push eax
    c.ecx = c.edi;  // 00509E6A mov ecx, edi
    CallAt(c, 0x00015A90, 0x00509E71);  // 00509E6C call 0x00015A90
    c.eax = R32(c.edi);  // 00509E71 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 00509E73 lea eax, [eax+esi*4]
loc_00509E76:
    c.edx = R32(c.eax);  // 00509E76 mov edx, [eax]
    Push(c, c.ecx);  // 00509E78 push ecx
    c.ecx = c.esp;  // 00509E79 mov ecx, esp
    Push(c, 0x503CA0u);  // 00509E7B push 0x503CA0
    Push(c, 0x0u);  // 00509E80 push 0x00
    Push(c, 0x0u);  // 00509E82 push 0x00
    Push(c, 0x0u);  // 00509E84 push 0x00
    Push(c, 0x0u);  // 00509E86 push 0x00
    W32(c.ecx, c.edx);  // 00509E88 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00509E8F);  // 00509E8A call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00509E8F mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x980u);  // 00509E94 mov ecx, [eax+0x980]
    c.esp = c.esp + 0x18u;  // 00509E9A add esp, 0x18
    c.esi = c.esi + 1u;  // 00509E9D inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00509E50;  // 00509EA0 jl 0x00509E50
loc_00509EA2:
    c.edi = Pop(c);  // 00509EA2 pop edi
    c.esi = Pop(c);  // 00509EA3 pop esi
    c.esp = c.esp + 0x8u;  // 00509EA4 add esp, 0x08
    return Ret(c);  // 00509EA7 ret
}

// BroLvl_kasserine_pass_StuartPassengerDrive_WaitTillLoop_50F2D6 (0050F2D6): a piece of BroLvl_kasserine_pass_StuartPassengerDrive (+0x166); the texts tag_origin; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92261C, 0x922620, 0x9224C0, 0x922540; a loop
void BroLvl_kasserine_pass_StuartPassengerDrive_WaitTillLoop_50F2D6(X86Context& c) {
    c.esp = c.esp;  // 0050F2D6 lea esp, [esp]
    c.ecx = c.ecx;  // 0050F2DD lea ecx, [ecx]
loc_0050F2E0:
    Push(c, 0x832B04u);  // 0050F2E0 push 0x832B04
    c.ecx = c.esp + 0x34u;  // 0050F2E5 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0050F2EE);  // 0050F2E9 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F2EE movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x30u;  // 0050F2F6 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0050F2FA push ecx
    c.edx = c.esp + 0x3Cu;  // 0050F2FB lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0050F2FF push edx
    Push(c, c.esi);  // 0050F300 push esi
    W8(c.esp + 0xACu, uint8_t(0x5u));  // 0050F301 mov byte ptr [esp+0xAC], 0x05
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050F309 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0050F30F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0050F315 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050F321);  // 0050F31B call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 0050F321 mov ecx, [esp+0x48]
    c.eax = R32(c.esp + 0x44u);  // 0050F325 mov eax, [esp+0x44]
    c.edx = R32(c.esp + 0x4Cu);  // 0050F329 mov edx, [esp+0x4C]
    W32(c.esp + 0x28u, c.ecx);  // 0050F32D mov [esp+0x28], ecx
    c.esp = c.esp + 0xCu;  // 0050F331 add esp, 0x0C
    c.ecx = c.esp + 0x30u;  // 0050F334 lea ecx, [esp+0x30]
    W32(c.esp + 0x18u, c.eax);  // 0050F338 mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 0050F33C mov [esp+0x20], edx
    W8(c.esp + 0xA0u, uint8_t(0x3u));  // 0050F340 mov byte ptr [esp+0xA0], 0x03
    CallAt(c, 0x0011D640, 0x0050F34D);  // 0050F348 call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0050F34D movss xmm1, dword ptr [esp+0x18]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F353 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F35E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F386;  // 0050F362 jp 0x0050F386
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0050F364 movss xmm1, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F36D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F386;  // 0050F371 jp 0x0050F386
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0050F373 movss xmm1, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F37C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F44C;  // 0050F380 jnp 0x0050F44C
loc_0050F386:
    c.eax = c.esp + 0xB4u;  // 0050F386 lea eax, [esp+0xB4]
    Push(c, c.eax);  // 0050F38D push eax
    c.ecx = c.esp + 0x48u;  // 0050F38E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0050F392 push ecx
    Push(c, c.esi);  // 0050F393 push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0050F394 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0050F39A movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0050F3A0 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922620u), 0x0050F3AC);  // 0050F3A6 call [0x00922620]
    c.edx = R32(c.esp + 0x50u);  // 0050F3AC mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x54u);  // 0050F3B0 mov eax, [esp+0x54]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F3B4 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x58u);  // 0050F3BC mov ecx, [esp+0x58]
    W32(c.esp + 0x64u, c.edx);  // 0050F3C0 mov [esp+0x64], edx
    c.edx = c.esp + 0xC0u;  // 0050F3C4 lea edx, [esp+0xC0]
    W32(c.esp + 0x68u, c.eax);  // 0050F3CB mov [esp+0x68], eax
    Push(c, c.edx);  // 0050F3CF push edx
    c.eax = c.esp + 0x1Cu;  // 0050F3D0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0050F3D4 push eax
    Push(c, c.esi);  // 0050F3D5 push esi
    W32(c.esp + 0x78u, c.ecx);  // 0050F3D6 mov [esp+0x78], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0050F3DA movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0050F3E0 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0050F3E6 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050F3F2);  // 0050F3EC call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 0050F3F2 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0050F3F6 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0050F3FA mov eax, [esp+0x2C]
    Push(c, c.ebp);  // 0050F3FE push ebp
    W32(c.esp + 0x80u, c.ecx);  // 0050F3FF mov [esp+0x80], ecx
    c.ecx = c.esp + 0x74u;  // 0050F406 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0050F40A push ecx
    W32(c.esp + 0x88u, c.edx);  // 0050F40B mov [esp+0x88], edx
    c.edx = c.esp + 0x84u;  // 0050F412 lea edx, [esp+0x84]
    Push(c, c.edx);  // 0050F419 push edx
    Push(c, 0x54E3B2B6u);  // 0050F41A push 0x54E3B2B6
    Push(c, c.edi);  // 0050F41F push edi
    W32(c.esp + 0x98u, c.eax);  // 0050F420 mov [esp+0x98], eax
    CallAt(c, R32(0x9224C0u), 0x0050F42D);  // 0050F427 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0050F42D add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 0050F430 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0050F435 push eax
    Push(c, c.ecx);  // 0050F436 push ecx
    c.eax = c.esp;  // 0050F437 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0050F439 mov [esp+0x58], esp
    W32(c.eax, c.edi);  // 0050F43D mov [eax], edi
    CallAt(c, 0x0011E570, 0x0050F444);  // 0050F43F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0050F444 add esp, 0x08
    goto loc_0050F2E0;  // 0050F447 jmp 0x0050F2E0
loc_0050F44C:
    Push(c, c.edi);  // 0050F44C push edi
    CallAt(c, R32(0x922540u), 0x0050F453);  // 0050F44D call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0050F453 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 0050F456 lea ecx, [esp+0x24]
    W8(c.esp + 0xA0u, uint8_t(0x0u));  // 0050F45A mov byte ptr [esp+0xA0], 0x00
    CallAt(c, 0x0011D640, 0x0050F467);  // 0050F462 call 0x0011D640
    c.ecx = c.esp + 0xB4u;  // 0050F467 lea ecx, [esp+0xB4]
    W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 0050F46E mov dword ptr [esp+0xA0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050F47E);  // 0050F479 call 0x0011D640
    c.ecx = R32(c.esp + 0x98u);  // 0050F47E mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 0050F485 pop edi
    c.esi = Pop(c);  // 0050F486 pop esi
    W32(c.fs_base, c.ecx);  // 0050F487 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0050F48E pop ebp
    c.esp = c.esp + 0x98u;  // 0050F48F add esp, 0x98
    return Ret(c);  // 0050F495 ret
}

// BroLvl_kasserine_pass_Wait_5141B0 (005141B0): calls BroLvl_kasspass_FriendlyChainTriggersOff, ScriptString_Copy, FUN_00513e30, Scr_Wait, BroScr_GetFriendlyChainNode, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x9221A4, 0x922230, 0x922618; an SEH frame
void BroLvl_kasserine_pass_Wait_5141B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005141B0 push 0xFFFFFFFF
    Push(c, 0x348140u);  // 005141B2 push 0x348140
    c.eax = R32(c.fs_base);  // 005141B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005141BD push eax
    W32(c.fs_base, c.esp);  // 005141BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005141C5 sub esp, 0x08
    Push(c, c.esi);  // 005141C8 push esi
    W32(c.esp + 0x14u, 0x1u);  // 005141C9 mov dword ptr [esp+0x14], 0x01
    CallAt(c, 0x004FBC80, 0x005141D6);  // 005141D1 call 0x004FBC80
    c.eax = R32(0x921DBCu);  // 005141D6 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005141DD jz 0x005141E4
        c.eax = c.eax + 0x4u;  // 005141DF add eax, 0x04
        goto loc_005141E6;  // 005141E2 jmp 0x005141E6
    }
    c.eax = 0u;  // 005141E4 xor eax, eax
loc_005141E6:
    c.esi = R32(c.eax);  // 005141E6 mov esi, [eax]
    Push(c, 0xCu);  // 005141E8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005141F0);  // 005141EA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005141F0 add esp, 0x04
    if (c.eax != 0) {  // 005141F5 jz 0x00514209
        W32(c.eax, 0x7F5BA0u);  // 005141F7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FBBF0u);  // 005141FD mov dword ptr [eax+0x04], 0x4FBBF0
        W32(c.eax + 0x8u, c.esi);  // 00514204 mov [eax+0x08], esi
        goto loc_0051420B;  // 00514207 jmp 0x0051420B
    }
    c.eax = 0u;  // 00514209 xor eax, eax
loc_0051420B:
    Push(c, 0x0u);  // 0051420B push 0x00
    Push(c, c.eax);  // 0051420D push eax
    Push(c, c.esi);  // 0051420E push esi
    Push(c, 0x0u);  // 0051420F push 0x00
    Push(c, 0x0u);  // 00514211 push 0x00
    Push(c, 0x0u);  // 00514213 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051421B);  // 00514215 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0051421B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00514220 add esp, 0x18
    if (c.eax != 0) {  // 00514225 jz 0x0051422C
        c.esi = c.eax + 0x4u;  // 00514227 lea esi, [eax+0x04]
        goto loc_0051422E;  // 0051422A jmp 0x0051422E
    }
    c.esi = 0u;  // 0051422C xor esi, esi
loc_0051422E:
    c.eax = 0x2D36ED4Eu;  // 0051422E mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00514233 push eax
    c.eax = R32(0x922EC0u);  // 00514234 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 00514239 push eax
    Push(c, c.ecx);  // 0051423A push ecx
    c.edx = c.esp + 0x2Cu;  // 0051423B lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 0051423F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00514241 mov [esp+0x14], esp
    Push(c, c.edx);  // 00514245 push edx
    CallAt(c, 0x0011D5E0, 0x0051424B);  // 00514246 call 0x0011D5E0
    Push(c, c.ecx);  // 0051424B push ecx
    c.ecx = R32(c.esi);  // 0051424C mov ecx, [esi]
    c.eax = c.esp;  // 0051424E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00514250 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00514254 mov [eax], ecx
    CallAt(c, 0x00513E30, 0x0051425B);  // 00514256 call 0x00513E30
    c.eax = R32(0x921DBCu);  // 0051425B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 00514260 add esp, 0x10
    if (c.eax != 0) {  // 00514265 jz 0x0051426C
        c.eax = c.eax + 0x4u;  // 00514267 add eax, 0x04
        goto loc_0051426E;  // 0051426A jmp 0x0051426E
    }
    c.eax = 0u;  // 0051426C xor eax, eax
loc_0051426E:
    c.eax = R32(c.eax);  // 0051426E mov eax, [eax]
    Push(c, 0x79498CBEu);  // 00514270 push 0x79498CBE
    Push(c, c.eax);  // 00514275 push eax
    CallAt(c, R32(0x9221A4u), 0x0051427C);  // 00514276 call [0x009221A4]
    CallAt(c, 0x004FBD70, 0x00514281);  // 0051427C call 0x004FBD70
    Push(c, 0x40000000u);  // 00514281 push 0x40000000
    CallAt(c, R32(0x922230u), 0x0051428C);  // 00514286 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0051428C fadd [0x0083EB20]
    c.esp = c.esp + 0x8u;  // 00514292 add esp, 0x08
    FstpF(c, c.esp);  // 00514295 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0051429D);  // 00514298 call 0x0011E4F0
    c.edx = c.esp + 0x28u;  // 0051429D lea edx, [esp+0x28]
    c.ecx = c.esp;  // 005142A1 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005142A3 mov [esp+0x0C], esp
    Push(c, c.edx);  // 005142A7 push edx
    CallAt(c, 0x0011D5E0, 0x005142AD);  // 005142A8 call 0x0011D5E0
    c.eax = c.esp + 0x8u;  // 005142AD lea eax, [esp+0x08]
    Push(c, c.eax);  // 005142B1 push eax
    CallAt(c, 0x001AA3B0, 0x005142B7);  // 005142B2 call 0x001AA3B0
    c.edx = R32(0x921DD0u);  // 005142B7 mov edx, [0x00921DD0]
    c.ecx = c.esp + 0xCu;  // 005142BD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005142C1 push ecx
    Push(c, c.edx);  // 005142C2 push edx
    CallAt(c, R32(0x922618u), 0x005142C9);  // 005142C3 call [0x00922618]
    c.esp = c.esp + 0x10u;  // 005142C9 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 005142CC lea ecx, [esp+0x20]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 005142D0 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x005142DA);  // 005142D5 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 005142DA lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005142DE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005142EB);  // 005142E6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005142EB mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005142EF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005142F6 pop esi
    c.esp = c.esp + 0x14u;  // 005142F7 add esp, 0x14
    return Ret(c);  // 005142FA ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EDFE0) { decomp::BroLvl_kasserine_pass_WaitLoop_4EDFE0(ctx); }
DECOMP_FUNC(004EE860) { decomp::BroLvl_kasserine_pass_SetCharacterModels_Wait_4EE860(ctx); }
DECOMP_FUNC(004F0DE0) { decomp::BroLvl_kasserine_pass_GetNewUser_WaitTill_4F0DE0(ctx); }
DECOMP_FUNC(004F4600) { decomp::BroLvl_kasserine_pass_WaitTill_4F4600(ctx); }
DECOMP_FUNC(004F4730) { decomp::BroLvl_kasserine_pass_WaitTillLoop_4F4730(ctx); }
DECOMP_FUNC(004F5590) { decomp::BroLvl_kasserine_pass_Wait_4F5590(ctx); }
DECOMP_FUNC(004F6220) { decomp::BroLvl_kasserine_pass_WaitTill_4F6220(ctx); }
DECOMP_FUNC(004FB3B0) { decomp::BroLvl_kasserine_pass_TigerDeath_RunOn_4FB3B0(ctx); }
DECOMP_FUNC(004FB800) { decomp::BroLvl_kasserine_pass_WaitTillLoop_4FB800(ctx); }
DECOMP_FUNC(00500850) { decomp::BroLvl_kasserine_pass_EmplacedStuartCoax_WaitLoop_500850(ctx); }
DECOMP_FUNC(00502D80) { decomp::BroLvl_kasserine_pass_SniperKillPlayer_WaitOnObjectLoop_502D80(ctx); }
DECOMP_FUNC(00503CA0) { decomp::BroLvl_kasserine_pass_Event7Lines_WaitLoop_503CA0(ctx); }
DECOMP_FUNC(00508E40) { decomp::BroLvl_kasserine_pass_Event1MountHalftrack_Wait_508E40(ctx); }
DECOMP_FUNC(00509C10) { decomp::BroLvl_kasserine_pass_WaitTill_509C10(ctx); }
DECOMP_FUNC(00509D80) { decomp::BroLvl_kasserine_pass_WaitLoop_509D80(ctx); }
DECOMP_FUNC(0050F2D6) { decomp::BroLvl_kasserine_pass_StuartPassengerDrive_WaitTillLoop_50F2D6(ctx); }
DECOMP_FUNC(005141B0) { decomp::BroLvl_kasserine_pass_Wait_5141B0(ctx); }
