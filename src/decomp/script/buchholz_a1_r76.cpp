// script / BUCHHOLZ mission section, agent 1 round 76: buchholz level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_buchholz_WaitTill_7602E0 (007602E0): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922794, 0x92250C, 0x922540; an SEH frame
void BroLvl_buchholz_WaitTill_7602E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007602E0 push 0xFFFFFFFF
    Push(c, 0x3679C6u);  // 007602E2 push 0x3679C6
    c.eax = R32(c.fs_base);  // 007602E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007602ED push eax
    W32(c.fs_base, c.esp);  // 007602EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 007602F5 sub esp, 0x20
    Push(c, c.esi);  // 007602F8 push esi
    Push(c, c.edi);  // 007602F9 push edi
    Push(c, 0x83AB88u);  // 007602FA push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 007602FF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00760308);  // 00760303 call 0x0011EB50
    c.edi = R32(c.esp + 0x38u);  // 00760308 mov edi, [esp+0x38]
    c.eax = c.esp + 0x1Cu;  // 0076030C lea eax, [esp+0x1C]
    Push(c, c.edi);  // 00760310 push edi
    Push(c, c.eax);  // 00760311 push eax
    W32(c.esp + 0x38u, 0x0u);  // 00760312 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x922B20u), 0x00760320);  // 0076031A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00760320 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00760322 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00760326 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00760329 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0076032D mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00760330 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00760332 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00760336 push ecx
    c.edx = c.esp + 0x18u;  // 00760337 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0076033B push edx
    W32(c.esp + 0x2Cu, c.eax);  // 0076033C mov [esp+0x2C], eax
    CallAt(c, R32(0x9222F0u), 0x00760346);  // 00760340 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00760346 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00760349 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0076034D mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0076034F mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076035C);  // 00760357 call 0x0011D640
    Push(c, c.esi);  // 0076035C push esi
    Push(c, c.edi);  // 0076035D push edi
    CallAt(c, R32(0x9224FCu), 0x00760364);  // 0076035E call [0x009224FC]
    Push(c, 0x0u);  // 00760364 push 0x00
    Push(c, 0x0u);  // 00760366 push 0x00
    Push(c, 0x3F000000u);  // 00760368 push 0x3F000000
    c.eax = c.esp + 0x50u;  // 0076036D lea eax, [esp+0x50]
    Push(c, c.eax);  // 00760371 push eax
    Push(c, c.esi);  // 00760372 push esi
    CallAt(c, R32(0x922794u), 0x00760379);  // 00760373 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 00760379 add esp, 0x1C
    c.eax = 0x2A63B2D6u;  // 0076037C mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00760381 push eax
    Push(c, c.ecx);  // 00760382 push ecx
    c.eax = c.esp;  // 00760383 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00760385 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00760389 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00760390);  // 0076038B call 0x0011E570
    Push(c, c.edi);  // 00760390 push edi
    CallAt(c, R32(0x92250Cu), 0x00760397);  // 00760391 call [0x0092250C]
    Push(c, 0x3DCCCCCDu);  // 00760397 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x007603A1);  // 0076039C call 0x0011E4F0
    Push(c, c.esi);  // 007603A1 push esi
    CallAt(c, R32(0x922540u), 0x007603A8);  // 007603A2 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 007603A8 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 007603AC add esp, 0x14
    c.edi = Pop(c);  // 007603AF pop edi
    W32(c.fs_base, c.ecx);  // 007603B0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007603B7 pop esi
    c.esp = c.esp + 0x2Cu;  // 007603B8 add esp, 0x2C
    return Ret(c);  // 007603BB ret
}

// BroLvl_buchholz_Wait_760950 (00760950): the texts black, dragons_teeth; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A68, 0x9228EC, 0x922A78, 0x92290C, 0x922434; an SEH frame
void BroLvl_buchholz_Wait_760950(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00760950 push 0xFFFFFFFF
    Push(c, 0x367A5Eu);  // 00760952 push 0x367A5E
    c.eax = R32(c.fs_base);  // 00760957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076095D push eax
    W32(c.fs_base, c.esp);  // 0076095E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00760965 sub esp, 0x0C
    c.eax = c.esp + 0x4u;  // 00760968 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0076096C push eax
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 0076096D mov dword ptr [esp+0x04], 0xFFFFFFFF
    CallAt(c, R32(0x92248Cu), 0x0076097B);  // 00760975 call [0x0092248C]
    c.eax = R32(c.eax);  // 0076097B mov eax, [eax]
    Push(c, 0x0u);  // 0076097D push 0x00
    Push(c, c.eax);  // 0076097F push eax
    W32(c.esp + 0xCu, c.eax);  // 00760980 mov [esp+0x0C], eax
    CallAt(c, R32(0x922A48u), 0x0076098A);  // 00760984 call [0x00922A48]
    c.ecx = R32(c.esp + 0xCu);  // 0076098A mov ecx, [esp+0x0C]
    Push(c, 0x0u);  // 0076098E push 0x00
    Push(c, c.ecx);  // 00760990 push ecx
    CallAt(c, R32(0x922A50u), 0x00760997);  // 00760991 call [0x00922A50]
    c.edx = R32(c.esp + 0x14u);  // 00760997 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 0076099B push 0x00
    Push(c, c.edx);  // 0076099D push edx
    CallAt(c, R32(0x922A68u), 0x007609A4);  // 0076099E call [0x00922A68]
    c.esp = c.esp + 0x1Cu;  // 007609A4 add esp, 0x1C
    Push(c, 0x7F51F8u);  // 007609A7 push 0x7F51F8
    c.ecx = c.esp + 0x8u;  // 007609AC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007609B5);  // 007609B0 call 0x0011EB50
    Push(c, 0x1E0u);  // 007609B5 push 0x1E0
    Push(c, 0x280u);  // 007609BA push 0x280
    c.eax = c.esp + 0xCu;  // 007609BF lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007609C3 push eax
    c.ecx = c.esp + 0xCu;  // 007609C4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007609C8 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 007609C9 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9228ECu), 0x007609D7);  // 007609D1 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 007609D7 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 007609DA lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 007609DE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007609EB);  // 007609E6 call 0x0011D640
    c.edx = R32(c.esp);  // 007609EB mov edx, [esp]
    Push(c, 0x0u);  // 007609EE push 0x00
    Push(c, c.edx);  // 007609F0 push edx
    CallAt(c, R32(0x922A78u), 0x007609F7);  // 007609F1 call [0x00922A78]
    c.eax = c.esp + 0x8u;  // 007609F7 lea eax, [esp+0x08]
    Push(c, 0x40000000u);  // 007609FB push 0x40000000
    Push(c, c.eax);  // 00760A00 push eax
    CallAt(c, R32(0x92290Cu), 0x00760A07);  // 00760A01 call [0x0092290C]
    c.ecx = R32(c.esp + 0x10u);  // 00760A07 mov ecx, [esp+0x10]
    Push(c, 0xFFu);  // 00760A0B push 0xFF
    Push(c, c.ecx);  // 00760A10 push ecx
    CallAt(c, R32(0x922A78u), 0x00760A17);  // 00760A11 call [0x00922A78]
    Push(c, 0x40000000u);  // 00760A17 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00760A21);  // 00760A1C call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00760A21 add esp, 0x1C
    Push(c, 0x82BC90u);  // 00760A24 push 0x82BC90
    c.ecx = c.esp + 0xCu;  // 00760A29 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00760A32);  // 00760A2D call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00760A32 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00760A36 push edx
    W32(c.esp + 0x18u, 0x1u);  // 00760A37 mov dword ptr [esp+0x18], 0x01
    CallAt(c, R32(0x922434u), 0x00760A45);  // 00760A3F call [0x00922434]
    c.esp = c.esp + 0x4u;  // 00760A45 add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 00760A48 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00760A4C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00760A59);  // 00760A54 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00760A59 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00760A5D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00760A64 add esp, 0x18
    return Ret(c);  // 00760A67 ret
}

// BroLvl_buchholz_WaitOnObject_761990 (00761990): calls ScriptString_FromRep, Scr_WaitOnObject, ScriptString_Release; the script interface's 0x92249C, 0x922414; an SEH frame
void BroLvl_buchholz_WaitOnObject_761990(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00761990 push 0xFFFFFFFF
    Push(c, 0x367AF4u);  // 00761992 push 0x367AF4
    c.eax = R32(c.fs_base);  // 00761997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076199D push eax
    W32(c.fs_base, c.esp);  // 0076199E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 007619A5 sub esp, 0x3C
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 007619A8 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 007619AE addss xmm0, [0x0083EEAC]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 007619B6 movss xmm1, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB9Cu);  // 007619BC subss xmm0, [0x0083EB9C]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 007619C4 movss xmm2, dword ptr [esp+0x50]
    Push(c, c.esi);  // 007619CA push esi
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 007619CB movss [esp+0x08], xmm1
    c.ecx = R32(c.esp + 0x8u);  // 007619D1 mov ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 007619D5 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 007619DB movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0xCu);  // 007619E3 mov edx, [esp+0x0C]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 007619E7 movss [esp+0x04], xmm2
    c.eax = R32(c.esp + 0x4u);  // 007619ED mov eax, [esp+0x04]
    c.esi = 0u;  // 007619F1 xor esi, esi
    W32(c.esp + 0x14u, c.ecx);  // 007619F3 mov [esp+0x14], ecx
    Push(c, c.esi);  // 007619F7 push esi
    c.ecx = c.esp + 0x40u;  // 007619F8 lea ecx, [esp+0x40]
    W32(c.esp + 0x14u, c.eax);  // 007619FC mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.edx);  // 00761A00 mov [esp+0x1C], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00761A04 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00761A0A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00761A10 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.esi);  // 00761A16 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00761A1A movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00761A20 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00761A26 movss [esp+0x3C], xmm0
    CallAt(c, 0x0011D5D0, 0x00761A31);  // 00761A2C call 0x0011D5D0
    c.eax = R32(c.esp + 0x5Cu);  // 00761A31 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x58u);  // 00761A35 mov ecx, [esp+0x58]
    c.edx = R32(c.esp + 0x54u);  // 00761A39 mov edx, [esp+0x54]
    Push(c, c.eax);  // 00761A3D push eax
    Push(c, c.ecx);  // 00761A3E push ecx
    Push(c, c.edx);  // 00761A3F push edx
    W32(c.esp + 0x54u, c.esi);  // 00761A40 mov [esp+0x54], esi
    CallAt(c, R32(0x92249Cu), 0x00761A4A);  // 00761A44 call [0x0092249C]
    Push(c, c.eax);  // 00761A4A push eax
    CallAt(c, 0x0011E780, 0x00761A50);  // 00761A4B call 0x0011E780
    Push(c, c.esi);  // 00761A50 push esi
    Push(c, c.esi);  // 00761A51 push esi
    c.eax = c.esp + 0x28u;  // 00761A52 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00761A56 push eax
    c.ecx = c.esp + 0x70u;  // 00761A57 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00761A5B push ecx
    c.edx = c.esp + 0x3Cu;  // 00761A5C lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00761A60 push edx
    CallAt(c, R32(0x922414u), 0x00761A67);  // 00761A61 call [0x00922414]
    c.esi = R32(c.esp + 0x74u);  // 00761A67 mov esi, [esp+0x74]
    c.ecx = R32(c.esp + 0x44u);  // 00761A6B mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 00761A6F mov edx, [esp+0x48]
    c.eax = c.esi;  // 00761A73 mov eax, esi
    W32(c.eax, c.ecx);  // 00761A75 mov [eax], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00761A77 mov ecx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 00761A7B mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00761A7E mov [eax+0x08], ecx
    c.esp = c.esp + 0x24u;  // 00761A81 add esp, 0x24
    c.ecx = c.esp + 0x3Cu;  // 00761A84 lea ecx, [esp+0x3C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00761A88 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00761A95);  // 00761A90 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 00761A95 mov ecx, [esp+0x40]
    c.eax = c.esi;  // 00761A99 mov eax, esi
    c.esi = Pop(c);  // 00761A9B pop esi
    W32(c.fs_base, c.ecx);  // 00761A9C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x48u;  // 00761AA3 add esp, 0x48
    return Ret(c);  // 00761AA6 ret
}

// BroLvl_buchholz_WaitTill_762050 (00762050): the texts Door_Kick_wood; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9227B0, 0x9221DC, 0x922234; an SEH frame
void BroLvl_buchholz_WaitTill_762050(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00762050 push 0xFFFFFFFF
    Push(c, 0x367B8Au);  // 00762052 push 0x367B8A
    c.eax = R32(c.fs_base);  // 00762057 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076205D push eax
    W32(c.fs_base, c.esp);  // 0076205E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00762065 push ecx
    c.eax = R32(c.esp + 0x18u);  // 00762066 mov eax, [esp+0x18]
    ua = c.eax;
    Push(c, c.esi);  // 0076206C push esi
    if (ua == 0) {  // 0076206D jnz 0x00762077
        W32(c.esp + 0x1Cu, 0xAFu);  // 0076206F mov dword ptr [esp+0x1C], 0xAF
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00762077 fild [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0076207B mov esi, [esp+0x18]
    Push(c, 0x0u);  // 0076207F push 0x00
    Push(c, 0x0u);  // 00762081 push 0x00
    FstpF(c, c.esp + 0xCu);  // 00762083 fstp [esp+0x0C]
    Push(c, 0x3F19999Au);  // 00762087 push 0x3F19999A
    c.eax = R32(c.esp + 0x10u);  // 0076208C mov eax, [esp+0x10]
    Push(c, c.eax);  // 00762090 push eax
    Push(c, c.esi);  // 00762091 push esi
    CallAt(c, R32(0x9227B0u), 0x00762098);  // 00762092 call [0x009227B0]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 00762098 mov al, byte ptr [esp+0x34]
    c.esp = c.esp + 0x14u;  // 0076209C add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 007620A1 jz 0x007620DF
        Push(c, 0x7F62BCu);  // 007620A3 push 0x7F62BC
        c.ecx = c.esp + 0x20u;  // 007620A8 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x007620B1);  // 007620AC call 0x0011EB50
        Push(c, 0x0u);  // 007620B1 push 0x00
        Push(c, 0x0u);  // 007620B3 push 0x00
        Push(c, 0x0u);  // 007620B5 push 0x00
        c.ecx = c.esp + 0x28u;  // 007620B7 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 007620BB push ecx
        Push(c, c.esi);  // 007620BC push esi
        W32(c.esp + 0x24u, 0x0u);  // 007620BD mov dword ptr [esp+0x24], 0x00
        CallAt(c, R32(0x9221DCu), 0x007620CB);  // 007620C5 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 007620CB add esp, 0x14
        c.ecx = c.esp + 0x1Cu;  // 007620CE lea ecx, [esp+0x1C]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007620D2 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x007620DF);  // 007620DA call 0x0011D640
    }
    c.eax = 0xAE6D9D1Du;  // 007620DF mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 007620E4 push eax
    Push(c, c.ecx);  // 007620E5 push ecx
    c.eax = c.esp;  // 007620E6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007620E8 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 007620EC mov [eax], esi
    CallAt(c, 0x0011E570, 0x007620F3);  // 007620EE call 0x0011E570
    Push(c, 0x32u);  // 007620F3 push 0x32
    Push(c, 0x14u);  // 007620F5 push 0x14
    CallAt(c, R32(0x922234u), 0x007620FD);  // 007620F7 call [0x00922234]
    c.eax = 0u - c.eax;  // 007620FD neg eax
    W32(c.esp + 0x28u, c.eax);  // 007620FF mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00762103 fild [esp+0x28]
    Push(c, 0x0u);  // 00762107 push 0x00
    Push(c, 0x0u);  // 00762109 push 0x00
    Push(c, 0x3EB33333u);  // 0076210B push 0x3EB33333
    FstpF(c, c.esp + 0x34u);  // 00762110 fstp [esp+0x34]
    c.edx = R32(c.esp + 0x34u);  // 00762114 mov edx, [esp+0x34]
    Push(c, c.edx);  // 00762118 push edx
    Push(c, c.esi);  // 00762119 push esi
    CallAt(c, R32(0x9227B0u), 0x00762120);  // 0076211A call [0x009227B0]
    c.ecx = R32(c.esp + 0x2Cu);  // 00762120 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x24u;  // 00762124 add esp, 0x24
    W32(c.fs_base, c.ecx);  // 00762127 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076212E pop esi
    c.esp = c.esp + 0x10u;  // 0076212F add esp, 0x10
    return Ret(c);  // 00762132 ret
}

// BroLvl_buchholz_WaitTill_763F50 (00763F50): calls Scr_WaitTill, ScrField_AA24D8BA_IsDefined_BUCHHOLZ, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9221A4, 0x922890, 0x922570, 0x922574
void BroLvl_buchholz_WaitTill_763F50(X86Context& c) {
    Push(c, c.esi);  // 00763F50 push esi
    Push(c, c.edi);  // 00763F51 push edi
    c.edi = R32(c.esp + 0xCu);  // 00763F52 mov edi, [esp+0x0C]
    Push(c, 0x946D4A3Cu);  // 00763F56 push 0x946D4A3C
    Push(c, c.edi);  // 00763F5B push edi
    CallAt(c, R32(0x9221A4u), 0x00763F62);  // 00763F5C call [0x009221A4]
    Push(c, 0x41200000u);  // 00763F62 push 0x41200000
    Push(c, 0x0u);  // 00763F67 push 0x00
    Push(c, c.edi);  // 00763F69 push edi
    CallAt(c, R32(0x922890u), 0x00763F70);  // 00763F6A call [0x00922890]
    Push(c, c.edi);  // 00763F70 push edi
    CallAt(c, R32(0x922570u), 0x00763F77);  // 00763F71 call [0x00922570]
    c.eax = R32(c.esp + 0x28u);  // 00763F77 mov eax, [esp+0x28]
    c.ecx = R32(0x922EB4u);  // 00763F7B mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x18u;  // 00763F81 add esp, 0x18
    if (c.eax != c.ecx) {  // 00763F86 jz 0x00763F8C
        if (int32_t(c.eax) != 0) goto loc_00763F91;  // 00763F8A jnbe 0x00763F91
    }
    c.eax = 0x80FD56D5u;  // 00763F8C mov eax, 0x80FD56D5
loc_00763F91:
    Push(c, c.eax);  // 00763F91 push eax
    Push(c, c.ecx);  // 00763F92 push ecx
    c.eax = c.esp;  // 00763F93 mov eax, esp
    W32(c.eax, c.edi);  // 00763F95 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00763F9C);  // 00763F97 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00763F9C add esp, 0x08
    Push(c, c.edi);  // 00763F9F push edi
    CallAt(c, R32(0x922574u), 0x00763FA6);  // 00763FA0 call [0x00922574]
    c.eax = c.esp;  // 00763FA6 mov eax, esp
    c.esi = c.esp + 0x10u;  // 00763FA8 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 00763FAC mov [eax], edi
    CallAt(c, 0x00763A60, 0x00763FB3);  // 00763FAE call 0x00763A60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00763FB3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00763FB5 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00763FBA jz 0x0076400E
        Push(c, c.edi);  // 00763FBC push edi
        CallAt(c, 0x0011DB20, 0x00763FC2);  // 00763FBD call 0x0011DB20
        c.esi = c.eax;  // 00763FC2 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00763FC4 add esp, 0x04
        if (c.esi == 0) {  // 00763FC9 jnz 0x00763FD0
            c.esi = 0x922E94u;  // 00763FCB mov esi, 0x922E94
        }
        Push(c, 0xAA24D8BAu);  // 00763FD0 push 0xAA24D8BA
        c.ecx = c.esi;  // 00763FD5 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00763FDC);  // 00763FD7 call 0x0011DB70
        if (c.eax == 0) {  // 00763FDE jnz 0x00763FF2
            c.eax = R32(0x922EC0u);  // 00763FE0 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00763FE5 push eax
            Push(c, 0xAA24D8BAu);  // 00763FE6 push 0xAA24D8BA
            c.ecx = c.esi;  // 00763FEB mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00763FF2);  // 00763FED call 0x0011EA10
        }
        c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 00763FF2 cvtsi2ss xmm0, [eax]
        Push(c, 0x40400000u);  // 00763FF6 push 0x40400000
        Push(c, c.ecx);  // 00763FFB push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00763FFC movss [esp], xmm0
        Push(c, c.edi);  // 00764001 push edi
        CallAt(c, R32(0x922890u), 0x00764008);  // 00764002 call [0x00922890]
        c.esp = c.esp + 0xCu;  // 00764008 add esp, 0x0C
        c.edi = Pop(c);  // 0076400B pop edi
        c.esi = Pop(c);  // 0076400C pop esi
        return Ret(c);  // 0076400D ret
    }
    Push(c, 0x40400000u);  // 0076400E push 0x40400000
    Push(c, 0x40A00000u);  // 00764013 push 0x40A00000
    Push(c, c.edi);  // 00764018 push edi
    CallAt(c, R32(0x922890u), 0x0076401F);  // 00764019 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 0076401F add esp, 0x0C
    c.edi = Pop(c);  // 00764022 pop edi
    c.esi = Pop(c);  // 00764023 pop esi
    return Ret(c);  // 00764024 ret
}

// BroLvl_buchholz_WaitLoop_766080 (00766080): the texts ride_tank, player_tank; calls ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release, ScriptString_FromText, BroLvl_buchholz_GetEntArrayFirst, Scr_Wait; the script interface's 0x9222E4, 0x9222DC, 0x92252C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitLoop_766080(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00766080 push 0xFFFFFFFF
    Push(c, 0x367E84u);  // 00766082 push 0x367E84
    c.eax = R32(c.fs_base);  // 00766087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076608D push eax
    W32(c.fs_base, c.esp);  // 0076608E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00766095 sub esp, 0x08
    Push(c, c.ebx);  // 00766098 push ebx
    Push(c, c.esi);  // 00766099 push esi
    c.eax = c.esp + 0x8u;  // 0076609A lea eax, [esp+0x08]
    Push(c, 0x8207A8u);  // 0076609E push 0x8207A8
    Push(c, c.eax);  // 007660A3 push eax
    CallAt(c, 0x0011A6B0, 0x007660A9);  // 007660A4 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 007660A9 push 0x82DFEB
    Push(c, c.eax);  // 007660AE push eax
    W32(c.esp + 0x28u, 0x0u);  // 007660AF mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D7C0, 0x007660BC);  // 007660B7 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007660BC add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007660BF lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007660C3 mov bl, al
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 007660C5 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007660D2);  // 007660CD call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 007660D4 jz 0x007660E9
        Push(c, 0x82E098u);  // 007660D6 push 0x82E098
        Push(c, 0x8207A8u);  // 007660DB push 0x8207A8
        CallAt(c, R32(0x9222E4u), 0x007660E6);  // 007660E0 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 007660E6 add esp, 0x08
    }
    Push(c, c.ecx);  // 007660E9 push ecx
    c.ecx = c.esp;  // 007660EA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007660EC mov [esp+0x10], esp
    Push(c, 0x82DD9Cu);  // 007660F0 push 0x82DD9C
    CallAt(c, 0x0011EB50, 0x007660FA);  // 007660F5 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 007660FA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007660FE push ecx
    CallAt(c, 0x00764E40, 0x00766104);  // 007660FF call 0x00764E40
    c.esi = R32(c.esp + 0x14u);  // 00766104 mov esi, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 00766108 add esp, 0x08
    SetLow8(c.ebx, 0u);  // 0076610B xor bl, bl
    c.ecx = c.ecx;  // 0076610D lea ecx, [ecx]
loc_00766110:
    Push(c, 0x8207A8u);  // 00766110 push 0x8207A8
    CallAt(c, R32(0x9222DCu), 0x0076611B);  // 00766115 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 0076611B add esp, 0x04
    if ((c.ebx & 0xFF) == 0) {  // 00766120 jnz 0x00766148
        if (int32_t(c.eax) <= 0) goto loc_0076615E;  // 00766124 jle 0x0076615E
        c.edx = R32(0x92208Cu);  // 00766126 mov edx, [0x0092208C]
        Push(c, c.edx);  // 0076612C push edx
        Push(c, c.esi);  // 0076612D push esi
        CallAt(c, R32(0x92252Cu), 0x00766134);  // 0076612E call [0x0092252C]
        c.esp = c.esp + 0x8u;  // 00766134 add esp, 0x08
        Push(c, 0x3F800000u);  // 00766137 push 0x3F800000
        SetLow8(c.ebx, 0x1u);  // 0076613C mov bl, 0x01
        CallAt(c, 0x0011E4F0, 0x00766143);  // 0076613E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00766143 add esp, 0x04
        goto loc_00766110;  // 00766146 jmp 0x00766110
    }
    if (c.eax != 0) goto loc_0076615E;  // 0076614A jnz 0x0076615E
    c.eax = R32(0x92208Cu);  // 0076614C mov eax, [0x0092208C]
    Push(c, c.eax);  // 00766151 push eax
    Push(c, c.esi);  // 00766152 push esi
    CallAt(c, R32(0x92252Cu), 0x00766159);  // 00766153 call [0x0092252C]
    c.esp = c.esp + 0x8u;  // 00766159 add esp, 0x08
    SetLow8(c.ebx, 0u);  // 0076615C xor bl, bl
loc_0076615E:
    Push(c, 0x3F800000u);  // 0076615E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00766168);  // 00766163 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00766168 add esp, 0x04
    goto loc_00766110;  // 0076616B jmp 0x00766110
}

// BroLvl_buchholz_Ev1IgcSound_WaitTill_7681A0 (007681A0): the texts sound_ev1_igc_left, sound_ev1_igc_right, BUC_E01_L, BUC_E01_R; calls ScriptString_FromText, BroLvl_buchholz_GetEntArrayFirst, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221E8; an SEH frame
void BroLvl_buchholz_Ev1IgcSound_WaitTill_7681A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007681A0 push 0xFFFFFFFF
    Push(c, 0x36802Au);  // 007681A2 push 0x36802A
    c.eax = R32(c.fs_base);  // 007681A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007681AD push eax
    W32(c.fs_base, c.esp);  // 007681AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 007681B5 sub esp, 0x0C
    Push(c, c.esi);  // 007681B8 push esi
    Push(c, c.ecx);  // 007681B9 push ecx
    c.ecx = c.esp;  // 007681BA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007681BC mov [esp+0x10], esp
    Push(c, 0x820958u);  // 007681C0 push 0x820958
    CallAt(c, 0x0011EB50, 0x007681CA);  // 007681C5 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 007681CA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007681CE push eax
    CallAt(c, 0x00764E40, 0x007681D4);  // 007681CF call 0x00764E40
    c.esp = c.esp + 0x4u;  // 007681D4 add esp, 0x04
    c.ecx = c.esp;  // 007681D7 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007681D9 mov [esp+0x10], esp
    Push(c, 0x820944u);  // 007681DD push 0x820944
    CallAt(c, 0x0011EB50, 0x007681E7);  // 007681E2 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 007681E7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007681EB push ecx
    CallAt(c, 0x00764E40, 0x007681F1);  // 007681EC call 0x00764E40
    c.esp = c.esp + 0x8u;  // 007681F1 add esp, 0x08
    Push(c, 0x820938u);  // 007681F4 push 0x820938
    c.ecx = c.esp + 0x8u;  // 007681F9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00768202);  // 007681FD call 0x0011EB50
    c.esi = R32(c.esp + 0x8u);  // 00768202 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00768206 push 0x00
    Push(c, 0xAC6B7235u);  // 00768208 push 0xAC6B7235
    c.edx = c.esp + 0xCu;  // 0076820D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00768211 push edx
    Push(c, c.esi);  // 00768212 push esi
    W32(c.esp + 0x28u, 0x0u);  // 00768213 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221E8u), 0x00768221);  // 0076821B call [0x009221E8]
    c.ecx = R32(c.esp + 0x30u);  // 00768221 mov ecx, [esp+0x30]
    W32(c.ecx, c.eax);  // 00768225 mov [ecx], eax
    c.esp = c.esp + 0x10u;  // 00768227 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0076822A lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076822E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076823B);  // 00768236 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 0076823B mov eax, 0xAC6B7235
    Push(c, c.eax);  // 00768240 push eax
    Push(c, c.ecx);  // 00768241 push ecx
    c.eax = c.esp;  // 00768242 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00768244 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00768248 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0076824F);  // 0076824A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0076824F add esp, 0x08
    Push(c, 0x82092Cu);  // 00768252 push 0x82092C
    c.ecx = c.esp + 0x24u;  // 00768257 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00768260);  // 0076825B call 0x0011EB50
    c.esi = R32(c.esp + 0xCu);  // 00768260 mov esi, [esp+0x0C]
    Push(c, 0x0u);  // 00768264 push 0x00
    Push(c, 0xAC6B7236u);  // 00768266 push 0xAC6B7236
    c.edx = c.esp + 0x28u;  // 0076826B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0076826F push edx
    Push(c, c.esi);  // 00768270 push esi
    W32(c.esp + 0x28u, 0x1u);  // 00768271 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221E8u), 0x0076827F);  // 00768279 call [0x009221E8]
    c.ecx = R32(c.esp + 0x34u);  // 0076827F mov ecx, [esp+0x34]
    W32(c.ecx, c.eax);  // 00768283 mov [ecx], eax
    c.esp = c.esp + 0x10u;  // 00768285 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 00768288 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076828C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00768299);  // 00768294 call 0x0011D640
    c.eax = 0xAC6B7236u;  // 00768299 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 0076829E push eax
    Push(c, c.ecx);  // 0076829F push ecx
    c.eax = c.esp;  // 007682A0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007682A2 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 007682A6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007682AD);  // 007682A8 call 0x0011E570
    c.ecx = R32(c.esp + 0x18u);  // 007682AD mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 007682B1 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 007682B4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007682BB pop esi
    c.esp = c.esp + 0x18u;  // 007682BC add esp, 0x18
    return Ret(c);  // 007682BF ret
}

// BroLvl_buchholz_WaitOnObject_768910 (00768910): the texts buchholz_zone03, DS74; calls ScriptString_FromText, Scr_WaitOnObject, ScriptString_Release, BroLvl_buchholz_GetEntArrayFirst; the script interface's 0x922494, 0x9227B0, 0x922928, 0x922170; an SEH frame
void BroLvl_buchholz_WaitOnObject_768910(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00768910 push 0xFFFFFFFF
    Push(c, 0x368072u);  // 00768912 push 0x368072
    c.eax = R32(c.fs_base);  // 00768917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076891D push eax
    W32(c.fs_base, c.esp);  // 0076891E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00768925 push ecx
    Push(c, c.esi);  // 00768926 push esi
    Push(c, c.edi);  // 00768927 push edi
    Push(c, 0x8209CCu);  // 00768928 push 0x8209CC
    c.ecx = c.esp + 0xCu;  // 0076892D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00768936);  // 00768931 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00768936 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0076893A push eax
    W32(c.esp + 0x18u, 0x0u);  // 0076893B mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922494u), 0x00768949);  // 00768943 call [0x00922494]
    Push(c, c.eax);  // 00768949 push eax
    CallAt(c, 0x0011E780, 0x0076894F);  // 0076894A call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0076894F add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00768952 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00768956 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00768963);  // 0076895E call 0x0011D640
    Push(c, c.ecx);  // 00768963 push ecx
    c.ecx = c.esp;  // 00768964 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00768966 mov [esp+0x0C], esp
    Push(c, 0x8209C4u);  // 0076896A push 0x8209C4
    CallAt(c, 0x0011EB50, 0x00768974);  // 0076896F call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 00768974 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00768978 push ecx
    CallAt(c, 0x00764E40, 0x0076897E);  // 00768979 call 0x00764E40
    c.edx = R32(c.esp + 0x10u);  // 0076897E mov edx, [esp+0x10]
    Push(c, 0x0u);  // 00768982 push 0x00
    Push(c, 0x0u);  // 00768984 push 0x00
    Push(c, 0x3F800000u);  // 00768986 push 0x3F800000
    Push(c, 0xC2B40000u);  // 0076898B push 0xC2B40000
    Push(c, c.edx);  // 00768990 push edx
    CallAt(c, R32(0x9227B0u), 0x00768997);  // 00768991 call [0x009227B0]
    c.eax = R32(0x922078u);  // 00768997 mov eax, [0x00922078]
    c.esp = c.esp + 0x1Cu;  // 0076899C add esp, 0x1C
    if (c.eax != 0) {  // 007689A1 jz 0x007689AA
        c.eax = c.eax + 0x4u;  // 007689A3 add eax, 0x04
        c.ecx = c.eax;  // 007689A6 mov ecx, eax
        goto loc_007689AE;  // 007689A8 jmp 0x007689AE
    }
    c.eax = 0u;  // 007689AA xor eax, eax
    c.ecx = 0u;  // 007689AC xor ecx, ecx
loc_007689AE:
    c.esi = R32(c.eax);  // 007689AE mov esi, [eax]
    c.edi = R32(c.ecx);  // 007689B0 mov edi, [ecx]
    Push(c, 0xCu);  // 007689B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x007689BA);  // 007689B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007689BA add esp, 0x04
    if (c.eax != 0) {  // 007689BF jz 0x007689D3
        W32(c.eax, 0x7F5BA0u);  // 007689C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x768910u);  // 007689C7 mov dword ptr [eax+0x04], 0x768910
        W32(c.eax + 0x8u, c.esi);  // 007689CE mov [eax+0x08], esi
        goto loc_007689D5;  // 007689D1 jmp 0x007689D5
    }
    c.eax = 0u;  // 007689D3 xor eax, eax
loc_007689D5:
    Push(c, c.eax);  // 007689D5 push eax
    Push(c, 0x281EA359u);  // 007689D6 push 0x281EA359
    Push(c, c.edi);  // 007689DB push edi
    Push(c, c.esi);  // 007689DC push esi
    Push(c, 0x0u);  // 007689DD push 0x00
    Push(c, 0x0u);  // 007689DF push 0x00
    Push(c, 0x0u);  // 007689E1 push 0x00
    CallAt(c, R32(0x922170u), 0x007689E9);  // 007689E3 call [0x00922170]
    c.ecx = R32(c.esp + 0x28u);  // 007689E9 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x1Cu;  // 007689ED add esp, 0x1C
    c.edi = Pop(c);  // 007689F0 pop edi
    W32(c.fs_base, c.ecx);  // 007689F1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007689F8 pop esi
    c.esp = c.esp + 0x10u;  // 007689F9 add esp, 0x10
    return Ret(c);  // 007689FC ret
}

// BroLvl_buchholz_WaitTill_769180 (00769180): the texts ev3_player_kill_under_house_trigger; calls ScriptString_FromText, BroLvl_buchholz_GetEntArrayFirst, BroScr_TriggerOn, Scr_WaitTill, Scr_Wait; the script interface's 0x9221DC, 0x922B20, 0x922444, 0x922B90, 0x922558
void BroLvl_buchholz_WaitTill_769180(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00769180 sub esp, 0x20
    Push(c, c.esi);  // 00769183 push esi
    Push(c, c.ecx);  // 00769184 push ecx
    c.ecx = c.esp;  // 00769185 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00769187 mov [esp+0x08], esp
    Push(c, 0x820ACCu);  // 0076918B push 0x820ACC
    CallAt(c, 0x0011EB50, 0x00769195);  // 00769190 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00769195 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00769199 push eax
    CallAt(c, 0x00764E40, 0x0076919F);  // 0076919A call 0x00764E40
    c.esi = R32(c.esp + 0xCu);  // 0076919F mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007691A3 add esp, 0x04
    c.eax = c.esp;  // 007691A6 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007691A8 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 007691AC mov [eax], esi
    CallAt(c, 0x0019B940, 0x007691B3);  // 007691AE call 0x0019B940
    c.esp = c.esp + 0x4u;  // 007691B3 add esp, 0x04
    c.eax = 0xE2A210CFu;  // 007691B6 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007691BB push eax
    Push(c, c.ecx);  // 007691BC push ecx
    c.eax = c.esp;  // 007691BD mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007691BF mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 007691C3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007691CA);  // 007691C5 call 0x0011E570
    Push(c, 0x40000000u);  // 007691CA push 0x40000000
    CallAt(c, 0x0011E4F0, 0x007691D4);  // 007691CF call 0x0011E4F0
    c.ecx = R32(0x922078u);  // 007691D4 mov ecx, [0x00922078]
    c.edx = R32(0x92208Cu);  // 007691DA mov edx, [0x0092208C]
    Push(c, 0x0u);  // 007691E0 push 0x00
    Push(c, 0x0u);  // 007691E2 push 0x00
    Push(c, 0x0u);  // 007691E4 push 0x00
    c.ecx = c.ecx + 0x6E8u;  // 007691E6 add ecx, 0x6E8
    Push(c, c.ecx);  // 007691EC push ecx
    Push(c, c.edx);  // 007691ED push edx
    CallAt(c, R32(0x9221DCu), 0x007691F4);  // 007691EE call [0x009221DC]
    c.eax = R32(0x92208Cu);  // 007691F4 mov eax, [0x0092208C]
    Push(c, c.eax);  // 007691F9 push eax
    c.ecx = c.esp + 0x3Cu;  // 007691FA lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 007691FE push ecx
    CallAt(c, R32(0x922B20u), 0x00769205);  // 007691FF call [0x00922B20]
    c.edx = R32(c.eax);  // 00769205 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00769207 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0076920B mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0076920E mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00769212 mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 00769215 push 0x44BB8000
    c.eax = c.esp + 0x38u;  // 0076921A lea eax, [esp+0x38]
    Push(c, c.eax);  // 0076921E push eax
    Push(c, 0x40400000u);  // 0076921F push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 00769224 push 0x3ECCCCCD
    W32(c.esp + 0x4Cu, c.edx);  // 00769229 mov [esp+0x4C], edx
    CallAt(c, R32(0x922444u), 0x00769233);  // 0076922D call [0x00922444]
    LoadSS(c, 0, R32(0x922EB8u));  // 00769233 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(0x92208Cu);  // 0076923B mov ecx, [0x0092208C]
    Push(c, c.ecx);  // 00769241 push ecx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00769242 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00769248 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0076924E movss [esp+0x50], xmm0
    CallAt(c, R32(0x922B90u), 0x0076925A);  // 00769254 call [0x00922B90]
    c.ecx = R32(0x92208Cu);  // 0076925A mov ecx, [0x0092208C]
    c.eax = c.eax << 1u;  // 00769260 shl eax, 0x01
    W32(c.esp + 0x40u, c.eax);  // 00769262 mov [esp+0x40], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00769266 fild [esp+0x40]
    c.edx = c.esp + 0x48u;  // 0076926A lea edx, [esp+0x48]
    Push(c, c.edx);  // 0076926E push edx
    FstpF(c, c.esp + 0x44u);  // 0076926F fstp [esp+0x44]
    c.eax = R32(c.esp + 0x44u);  // 00769273 mov eax, [esp+0x44]
    Push(c, c.eax);  // 00769277 push eax
    Push(c, c.ecx);  // 00769278 push ecx
    CallAt(c, R32(0x922558u), 0x0076927F);  // 00769279 call [0x00922558]
    c.esp = c.esp + 0x48u;  // 0076927F add esp, 0x48
    c.esi = Pop(c);  // 00769282 pop esi
    c.esp = c.esp + 0x20u;  // 00769283 add esp, 0x20
    return Ret(c);  // 00769286 ret
}

// BroLvl_buchholz_Ev3FollowDelaney_WaitTill_76E350 (0076E350): the texts ev3_co_path1, ev3_follow_delaney_trig1, ev3_co_path2; calls ScriptString_FromText, BroLvl_buchholz_Call_76D820, BroLvl_buchholz_GetEntArrayFirst, Scr_WaitTill; the script interface's 0x922E0C, 0x922D0C, 0x922D14, 0x922710, 0x922540
void BroLvl_buchholz_Ev3FollowDelaney_WaitTill_76E350(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0076E350 sub esp, 0x08
    c.eax = R32(0x922078u);  // 0076E353 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x870u);  // 0076E358 mov ecx, [eax+0x870]
    Push(c, c.esi);  // 0076E35E push esi
    Push(c, 0x1u);  // 0076E35F push 0x01
    Push(c, c.ecx);  // 0076E361 push ecx
    CallAt(c, R32(0x922E0Cu), 0x0076E368);  // 0076E362 call [0x00922E0C]
    c.edx = R32(0x922078u);  // 0076E368 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x870u);  // 0076E36E mov eax, [edx+0x870]
    Push(c, 0x461C4000u);  // 0076E374 push 0x461C4000
    Push(c, c.eax);  // 0076E379 push eax
    CallAt(c, R32(0x922D0Cu), 0x0076E380);  // 0076E37A call [0x00922D0C]
    c.ecx = R32(0x922078u);  // 0076E380 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 0076E386 mov edx, [ecx+0x870]
    Push(c, 0x1u);  // 0076E38C push 0x01
    Push(c, c.edx);  // 0076E38E push edx
    CallAt(c, R32(0x922D14u), 0x0076E395);  // 0076E38F call [0x00922D14]
    c.eax = R32(0x922078u);  // 0076E395 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x870u);  // 0076E39A mov eax, [eax+0x870]
    Push(c, 0xC1165808u);  // 0076E3A0 push 0xC1165808
    Push(c, 0xC1165808u);  // 0076E3A5 push 0xC1165808
    Push(c, 0xC1165808u);  // 0076E3AA push 0xC1165808
    Push(c, c.eax);  // 0076E3AF push eax
    CallAt(c, R32(0x922710u), 0x0076E3B6);  // 0076E3B0 call [0x00922710]
    c.esp = c.esp + 0x24u;  // 0076E3B6 add esp, 0x24
    c.ecx = c.esp;  // 0076E3B9 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076E3BB mov [esp+0x08], esp
    Push(c, 0x820D64u);  // 0076E3BF push 0x820D64
    CallAt(c, 0x0011EB50, 0x0076E3C9);  // 0076E3C4 call 0x0011EB50
    Push(c, c.ecx);  // 0076E3C9 push ecx
    c.ecx = R32(0x922078u);  // 0076E3CA mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 0076E3D0 mov edx, [ecx+0x870]
    c.eax = c.esp;  // 0076E3D6 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0076E3D8 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0076E3DC mov [eax], edx
    CallAt(c, 0x0076D820, 0x0076E3E3);  // 0076E3DE call 0x0076D820
    c.esp = c.esp + 0x4u;  // 0076E3E3 add esp, 0x04
    c.ecx = c.esp;  // 0076E3E6 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076E3E8 mov [esp+0x08], esp
    Push(c, 0x820D48u);  // 0076E3EC push 0x820D48
    CallAt(c, 0x0011EB50, 0x0076E3F6);  // 0076E3F1 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0076E3F6 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0076E3FA push eax
    CallAt(c, 0x00764E40, 0x0076E400);  // 0076E3FB call 0x00764E40
    c.esi = R32(c.esp + 0xCu);  // 0076E400 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 0076E404 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0076E407 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0076E40C push eax
    Push(c, c.ecx);  // 0076E40D push ecx
    c.eax = c.esp;  // 0076E40E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0076E410 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0076E414 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0076E41B);  // 0076E416 call 0x0011E570
    Push(c, c.esi);  // 0076E41B push esi
    CallAt(c, R32(0x922540u), 0x0076E422);  // 0076E41C call [0x00922540]
    c.ecx = R32(0x922078u);  // 0076E422 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 0076E428 mov edx, [ecx+0x870]
    Push(c, 0x0u);  // 0076E42E push 0x00
    Push(c, c.edx);  // 0076E430 push edx
    CallAt(c, R32(0x922D14u), 0x0076E437);  // 0076E431 call [0x00922D14]
    c.esp = c.esp + 0x10u;  // 0076E437 add esp, 0x10
    c.ecx = c.esp;  // 0076E43A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0076E43C mov [esp+0x0C], esp
    Push(c, 0x820D38u);  // 0076E440 push 0x820D38
    CallAt(c, 0x0011EB50, 0x0076E44A);  // 0076E445 call 0x0011EB50
    Push(c, c.ecx);  // 0076E44A push ecx
    c.ecx = R32(0x922078u);  // 0076E44B mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 0076E451 mov edx, [ecx+0x870]
    c.eax = c.esp;  // 0076E457 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0076E459 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0076E45D mov [eax], edx
    CallAt(c, 0x0076D820, 0x0076E464);  // 0076E45F call 0x0076D820
    c.esp = c.esp + 0x8u;  // 0076E464 add esp, 0x08
    c.esi = Pop(c);  // 0076E467 pop esi
    c.esp = c.esp + 0x8u;  // 0076E468 add esp, 0x08
    return Ret(c);  // 0076E46B ret
}

// BroLvl_buchholz_Event3Flak1BombTrigger_WaitTill_773770 (00773770): the texts event3_flak1_bomb_trigger, event3_flak1_bomb, plant_bomb; calls ScriptString_FromText, BroLvl_buchholz_GetEntArrayFirst, Scr_WaitTill, ScriptString_Release, BroLvl_buchholz_Wait_761F60, BroLvl_buchholz_Ev3MortarTeamFlakBomb; the script interface's 0x922544, 0x9221DC; an SEH frame
void BroLvl_buchholz_Event3Flak1BombTrigger_WaitTill_773770(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00773770 push 0xFFFFFFFF
    Push(c, 0x368939u);  // 00773772 push 0x368939
    c.eax = R32(c.fs_base);  // 00773777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077377D push eax
    W32(c.fs_base, c.esp);  // 0077377E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00773785 sub esp, 0x08
    Push(c, c.esi);  // 00773788 push esi
    c.eax = 0xE2A210CFu;  // 00773789 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0077378E push eax
    Push(c, c.ecx);  // 0077378F push ecx
    W32(c.esp + 0x10u, c.esp);  // 00773790 mov [esp+0x10], esp
    c.esi = c.esp;  // 00773794 mov esi, esp
    Push(c, c.ecx);  // 00773796 push ecx
    c.ecx = c.esp;  // 00773797 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00773799 mov [esp+0x14], esp
    Push(c, 0x820F68u);  // 0077379D push 0x820F68
    CallAt(c, 0x0011EB50, 0x007737A7);  // 007737A2 call 0x0011EB50
    Push(c, c.esi);  // 007737A7 push esi
    CallAt(c, 0x00764E40, 0x007737AD);  // 007737A8 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 007737AD add esp, 0x08
    CallAt(c, 0x0011E570, 0x007737B5);  // 007737B0 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 007737B5 add esp, 0x04
    c.ecx = c.esp;  // 007737B8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007737BA mov [esp+0x0C], esp
    Push(c, 0x820F54u);  // 007737BE push 0x820F54
    CallAt(c, 0x0011EB50, 0x007737C8);  // 007737C3 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 007737C8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007737CC push eax
    CallAt(c, 0x00764E40, 0x007737D2);  // 007737CD call 0x00764E40
    c.esi = R32(c.esp + 0x10u);  // 007737D2 mov esi, [esp+0x10]
    Push(c, 0x0u);  // 007737D6 push 0x00
    Push(c, c.esi);  // 007737D8 push esi
    CallAt(c, R32(0x922544u), 0x007737DF);  // 007737D9 call [0x00922544]
    c.esp = c.esp + 0x10u;  // 007737DF add esp, 0x10
    Push(c, 0x7FFCB4u);  // 007737E2 push 0x7FFCB4
    c.ecx = c.esp + 0x8u;  // 007737E7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007737F0);  // 007737EB call 0x0011EB50
    Push(c, 0x0u);  // 007737F0 push 0x00
    Push(c, 0x0u);  // 007737F2 push 0x00
    Push(c, 0x0u);  // 007737F4 push 0x00
    c.ecx = c.esp + 0x10u;  // 007737F6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007737FA push ecx
    Push(c, c.esi);  // 007737FB push esi
    W32(c.esp + 0x28u, 0x0u);  // 007737FC mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x0077380A);  // 00773804 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0077380A add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0077380D lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00773811 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077381E);  // 00773819 call 0x0011D640
    Push(c, c.ecx);  // 0077381E push ecx
    c.eax = c.esp;  // 0077381F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00773821 mov [esp+0x0C], esp
    W32(c.eax, 0x8u);  // 00773825 mov dword ptr [eax], 0x08
    CallAt(c, 0x00761F60, 0x00773830);  // 0077382B call 0x00761F60
    c.edx = R32(c.esp + 0x20u);  // 00773830 mov edx, [esp+0x20]
    c.eax = c.esp;  // 00773834 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00773836 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0077383A mov [eax], edx
    CallAt(c, 0x007735D0, 0x00773841);  // 0077383C call 0x007735D0
    c.ecx = R32(c.esp + 0x10u);  // 00773841 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00773845 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 00773848 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077384F pop esi
    c.esp = c.esp + 0x14u;  // 00773850 add esp, 0x14
    return Ret(c);  // 00773853 ret
}

// BroLvl_buchholz_WaitTill_7753C0 (007753C0): calls PtrVector_Assign_PROLOGUE_45C270, FUN_00775280, Scr_WaitTill, Scr_Free; an SEH frame
void BroLvl_buchholz_WaitTill_7753C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007753C0 push 0xFFFFFFFF
    Push(c, 0x368A25u);  // 007753C2 push 0x368A25
    c.eax = R32(c.fs_base);  // 007753C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007753CD push eax
    W32(c.fs_base, c.esp);  // 007753CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007753D5 push ecx
    Push(c, c.esi);  // 007753D6 push esi
    LoadSS(c, 0, R32(0x83EC44u));  // 007753D7 movss xmm0, dword ptr [0x0083EC44]
    Push(c, c.ecx);  // 007753DF push ecx
    c.eax = c.esp;  // 007753E0 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 007753E2 mov [esp+0x08], esp
    W32(c.eax, c.xmm[0].u[0]);  // 007753E6 movss [eax], xmm0
    Push(c, c.ecx);  // 007753EA push ecx
    c.eax = c.esp;  // 007753EB mov eax, esp
    W32(c.eax, 0x2u);  // 007753ED mov dword ptr [eax], 0x02
    W32(c.esp + 0xCu, c.esp);  // 007753F3 mov [esp+0x0C], esp
    c.eax = 0xBBE76952u;  // 007753F7 mov eax, 0xBBE76952
    Push(c, c.eax);  // 007753FC push eax
    c.esp = c.esp - 0xCu;  // 007753FD sub esp, 0x0C
    c.ecx = c.esp;  // 00775400 mov ecx, esp
    c.esi = 0u;  // 00775402 xor esi, esi
    c.eax = c.esp + 0x34u;  // 00775404 lea eax, [esp+0x34]
    W32(c.esp + 0x1Cu, c.esp);  // 00775408 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0077540C push eax
    W32(c.esp + 0x2Cu, c.esi);  // 0077540D mov [esp+0x2C], esi
    W32(c.ecx, c.esi);  // 00775411 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 00775413 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 00775416 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x0077541E);  // 00775419 call 0x0045C270
    CallAt(c, 0x00775280, 0x00775423);  // 0077541E call 0x00775280
    c.esp = c.esp + 0x18u;  // 00775423 add esp, 0x18
    c.eax = 0xE3C64F9Bu;  // 00775426 mov eax, 0xE3C64F9B
    Push(c, c.eax);  // 0077542B push eax
    Push(c, c.ecx);  // 0077542C push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0077542D mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00775431 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00775433 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00775437 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0077543E);  // 00775439 call 0x0011E570
    LoadSS(c, 0, R32(0x83EC44u));  // 0077543E movss xmm0, dword ptr [0x0083EC44]
    c.esp = c.esp + 0x4u;  // 00775446 add esp, 0x04
    c.eax = c.esp;  // 00775449 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077544B mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0077544F push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00775450 movss [eax], xmm0
    c.eax = c.esp;  // 00775454 mov eax, esp
    W32(c.eax, 0x2u);  // 00775456 mov dword ptr [eax], 0x02
    W32(c.esp + 0x20u, c.esp);  // 0077545C mov [esp+0x20], esp
    c.eax = 0xB310618u;  // 00775460 mov eax, 0xB310618
    Push(c, c.eax);  // 00775465 push eax
    c.esp = c.esp - 0xCu;  // 00775466 sub esp, 0x0C
    c.ecx = c.esp;  // 00775469 mov ecx, esp
    c.edx = c.esp + 0x34u;  // 0077546B lea edx, [esp+0x34]
    W32(c.esp + 0x30u, c.esp);  // 0077546F mov [esp+0x30], esp
    Push(c, c.edx);  // 00775473 push edx
    W32(c.ecx, c.esi);  // 00775474 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 00775476 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 00775479 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x00775481);  // 0077547C call 0x0045C270
    CallAt(c, 0x00775280, 0x00775486);  // 00775481 call 0x00775280
    c.eax = R32(c.esp + 0x34u);  // 00775486 mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0077548A add esp, 0x18
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0077548F mov dword ptr [esp+0x10], 0xFFFFFFFF
    if (ua != ub) {  // 00775497 jz 0x007754A2
        Push(c, c.eax);  // 00775499 push eax
        CallAt(c, 0x002F5E10, 0x0077549F);  // 0077549A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077549F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 007754A2 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 007754A6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007754AD pop esi
    c.esp = c.esp + 0x10u;  // 007754AE add esp, 0x10
    return Ret(c);  // 007754B1 ret
}

// BroLvl_buchholz_WaitTill_7754C0 (007754C0): calls ScriptString_Copy, BroLvl_buchholz_GetSpawnedEnts, FUN_00775280, Scr_WaitTill, ScriptString_Release; an SEH frame
void BroLvl_buchholz_WaitTill_7754C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007754C0 push 0xFFFFFFFF
    Push(c, 0x368A37u);  // 007754C2 push 0x368A37
    c.eax = R32(c.fs_base);  // 007754C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007754CD push eax
    W32(c.fs_base, c.esp);  // 007754CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007754D5 push ecx
    Push(c, c.esi);  // 007754D6 push esi
    LoadSS(c, 0, R32(0x83EC44u));  // 007754D7 movss xmm0, dword ptr [0x0083EC44]
    Push(c, c.ecx);  // 007754DF push ecx
    c.eax = c.esp;  // 007754E0 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 007754E2 mov [esp+0x08], esp
    Push(c, c.ecx);  // 007754E6 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 007754E7 movss [eax], xmm0
    c.eax = c.esp;  // 007754EB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007754ED mov [esp+0x0C], esp
    W32(c.eax, 0x2u);  // 007754F1 mov dword ptr [eax], 0x02
    c.eax = 0xBBE76952u;  // 007754F7 mov eax, 0xBBE76952
    Push(c, c.eax);  // 007754FC push eax
    c.esp = c.esp - 0xCu;  // 007754FD sub esp, 0x0C
    W32(c.esp + 0x1Cu, c.esp);  // 00775500 mov [esp+0x1C], esp
    c.esi = c.esp;  // 00775504 mov esi, esp
    Push(c, c.ecx);  // 00775506 push ecx
    c.eax = c.esp + 0x38u;  // 00775507 lea eax, [esp+0x38]
    c.ecx = c.esp;  // 0077550B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0077550D mov [esp+0x20], esp
    Push(c, c.eax);  // 00775511 push eax
    W32(c.esp + 0x30u, 0x0u);  // 00775512 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5E0, 0x0077551F);  // 0077551A call 0x0011D5E0
    Push(c, c.esi);  // 0077551F push esi
    CallAt(c, 0x0076B780, 0x00775525);  // 00775520 call 0x0076B780
    c.esp = c.esp + 0x8u;  // 00775525 add esp, 0x08
    CallAt(c, 0x00775280, 0x0077552D);  // 00775528 call 0x00775280
    c.esp = c.esp + 0x18u;  // 0077552D add esp, 0x18
    c.eax = 0xE3C64F9Bu;  // 00775530 mov eax, 0xE3C64F9B
    Push(c, c.eax);  // 00775535 push eax
    Push(c, c.ecx);  // 00775536 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00775537 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0077553B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0077553D mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00775541 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00775548);  // 00775543 call 0x0011E570
    LoadSS(c, 0, R32(0x83EC44u));  // 00775548 movss xmm0, dword ptr [0x0083EC44]
    c.esp = c.esp + 0x4u;  // 00775550 add esp, 0x04
    c.eax = c.esp;  // 00775553 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00775555 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00775559 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077555A movss [eax], xmm0
    c.eax = c.esp;  // 0077555E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00775560 mov [esp+0x20], esp
    W32(c.eax, 0x2u);  // 00775564 mov dword ptr [eax], 0x02
    c.eax = 0xB310618u;  // 0077556A mov eax, 0xB310618
    Push(c, c.eax);  // 0077556F push eax
    c.esp = c.esp - 0xCu;  // 00775570 sub esp, 0x0C
    W32(c.esp + 0x30u, c.esp);  // 00775573 mov [esp+0x30], esp
    c.esi = c.esp;  // 00775577 mov esi, esp
    Push(c, c.ecx);  // 00775579 push ecx
    c.edx = c.esp + 0x38u;  // 0077557A lea edx, [esp+0x38]
    c.ecx = c.esp;  // 0077557E mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00775580 mov [esp+0x34], esp
    Push(c, c.edx);  // 00775584 push edx
    CallAt(c, 0x0011D5E0, 0x0077558A);  // 00775585 call 0x0011D5E0
    Push(c, c.esi);  // 0077558A push esi
    CallAt(c, 0x0076B780, 0x00775590);  // 0077558B call 0x0076B780
    c.esp = c.esp + 0x8u;  // 00775590 add esp, 0x08
    CallAt(c, 0x00775280, 0x00775598);  // 00775593 call 0x00775280
    c.esp = c.esp + 0x18u;  // 00775598 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0077559B lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0077559F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007755AC);  // 007755A7 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 007755AC mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 007755B0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007755B7 pop esi
    c.esp = c.esp + 0x10u;  // 007755B8 add esp, 0x10
    return Ret(c);  // 007755BB ret
}

// BroLvl_buchholz_RunOn_779450 (00779450): calls ScriptString_Copy, FUN_007772d0, ScriptString_Release; an SEH frame
void BroLvl_buchholz_RunOn_779450(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00779450 push 0xFFFFFFFF
    Push(c, 0x368BCCu);  // 00779452 push 0x368BCC
    c.eax = R32(c.fs_base);  // 00779457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077945D push eax
    W32(c.fs_base, c.esp);  // 0077945E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00779465 sub esp, 0x08
    Push(c, c.ecx);  // 00779468 push ecx
    c.eax = c.esp + 0x30u;  // 00779469 lea eax, [esp+0x30]
    c.ecx = c.esp;  // 0077946D mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0077946F mov [esp+0x04], esp
    Push(c, c.eax);  // 00779473 push eax
    W32(c.esp + 0x18u, 0x2u);  // 00779474 mov dword ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D5E0, 0x00779481);  // 0077947C call 0x0011D5E0
    c.ecx = R32(0x922EA4u);  // 00779481 mov ecx, [0x00922EA4]
    c.edx = R32(0x922EBCu);  // 00779487 mov edx, [0x00922EBC]
    Push(c, c.ecx);  // 0077948D push ecx
    Push(c, c.edx);  // 0077948E push edx
    Push(c, c.ecx);  // 0077948F push ecx
    c.ecx = c.esp;  // 00779490 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00779492 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 00779496 push 0x922E90
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 0077949B mov byte ptr [esp+0x24], 0x03
    CallAt(c, 0x0011D5E0, 0x007794A5);  // 007794A0 call 0x0011D5E0
    c.eax = R32(c.esp + 0x38u);  // 007794A5 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x34u);  // 007794A9 mov ecx, [esp+0x34]
    Push(c, c.eax);  // 007794AD push eax
    Push(c, c.ecx);  // 007794AE push ecx
    Push(c, c.ecx);  // 007794AF push ecx
    c.edx = c.esp + 0x3Cu;  // 007794B0 lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 007794B4 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 007794B6 mov [esp+0x44], esp
    Push(c, c.edx);  // 007794BA push edx
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 007794BB mov byte ptr [esp+0x30], 0x04
    CallAt(c, 0x0011D5E0, 0x007794C5);  // 007794C0 call 0x0011D5E0
    Push(c, c.ecx);  // 007794C5 push ecx
    c.eax = c.esp + 0x3Cu;  // 007794C6 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 007794CA mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 007794CC mov [esp+0x44], esp
    Push(c, c.eax);  // 007794D0 push eax
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 007794D1 mov byte ptr [esp+0x34], 0x05
    CallAt(c, 0x0011D5E0, 0x007794DB);  // 007794D6 call 0x0011D5E0
    Push(c, c.ecx);  // 007794DB push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 007794DC mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 007794E0 mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 007794E2 lea edx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 007794E6 mov [esp+0x4C], esp
    Push(c, c.edx);  // 007794EA push edx
    W32(c.eax, c.ecx);  // 007794EB mov [eax], ecx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 007794ED mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x007772D0, 0x007794F7);  // 007794F2 call 0x007772D0
    c.esp = c.esp + 0x28u;  // 007794F7 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 007794FA lea ecx, [esp+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 007794FE mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x00779508);  // 00779503 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00779508 lea ecx, [esp+0x20]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0077950C mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00779516);  // 00779511 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00779516 lea ecx, [esp+0x2C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0077951A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00779527);  // 00779522 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00779527 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0077952B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00779532 add esp, 0x14
    return Ret(c);  // 00779535 ret
}

// BroLvl_buchholz_WaitTill_77BD90 (0077BD90): the texts ev3_blow_house_trigger, ev3_mortar_targets1; calls ScriptString_FromText, BroLvl_buchholz_GetEntArrayFirst, Scr_WaitTill, Scr_WaitTillTimeout, BroLvl_buchholz_AllowedStancesLoopA, FUN_0077bb20, Scr_Wait, BroLvl_buchholz_AllowedStancesLoopB; the script interface's 0x922540
void BroLvl_buchholz_WaitTill_77BD90(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0077BD90 sub esp, 0x08
    Push(c, c.esi);  // 0077BD93 push esi
    Push(c, c.ecx);  // 0077BD94 push ecx
    c.ecx = c.esp;  // 0077BD95 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077BD97 mov [esp+0x08], esp
    Push(c, 0x821228u);  // 0077BD9B push 0x821228
    CallAt(c, 0x0011EB50, 0x0077BDA5);  // 0077BDA0 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0077BDA5 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0077BDA9 push eax
    CallAt(c, 0x00764E40, 0x0077BDAF);  // 0077BDAA call 0x00764E40
    c.esi = R32(c.esp + 0xCu);  // 0077BDAF mov esi, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 0077BDB3 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0077BDB6 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0077BDBB push eax
    Push(c, c.ecx);  // 0077BDBC push ecx
    c.eax = c.esp;  // 0077BDBD mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0077BDBF mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0077BDC3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0077BDCA);  // 0077BDC5 call 0x0011E570
    Push(c, c.esi);  // 0077BDCA push esi
    CallAt(c, R32(0x922540u), 0x0077BDD1);  // 0077BDCB call [0x00922540]
    c.eax = R32(0x922078u);  // 0077BDD1 mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 0077BDD6 add esp, 0x0C
    if (c.eax != 0) {  // 0077BDDB jz 0x0077BDE2
        c.ecx = c.eax + 0x4u;  // 0077BDDD lea ecx, [eax+0x04]
        goto loc_0077BDE4;  // 0077BDE0 jmp 0x0077BDE4
    }
    c.ecx = 0u;  // 0077BDE2 xor ecx, ecx
loc_0077BDE4:
    c.eax = 0xE72ED1FEu;  // 0077BDE4 mov eax, 0xE72ED1FE
    Push(c, 0x40400000u);  // 0077BDE9 push 0x40400000
    Push(c, c.eax);  // 0077BDEE push eax
    Push(c, c.ecx);  // 0077BDEF push ecx
    c.ecx = R32(c.ecx);  // 0077BDF0 mov ecx, [ecx]
    c.eax = c.esp;  // 0077BDF2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0077BDF4 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0077BDF8 mov [eax], ecx
    CallAt(c, 0x0011E5E0, 0x0077BDFF);  // 0077BDFA call 0x0011E5E0
    c.eax = 0xC1165808u;  // 0077BDFF mov eax, 0xC1165808
    Push(c, c.eax);  // 0077BE04 push eax
    CallAt(c, 0x0076A930, 0x0077BE0A);  // 0077BE05 call 0x0076A930
    c.esp = c.esp + 0xCu;  // 0077BE0A add esp, 0x0C
    c.ecx = c.esp;  // 0077BE0D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077BE0F mov [esp+0x0C], esp
    Push(c, 0x821214u);  // 0077BE13 push 0x821214
    CallAt(c, 0x0011EB50, 0x0077BE1D);  // 0077BE18 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0077BE1D lea edx, [esp+0x08]
    Push(c, c.edx);  // 0077BE21 push edx
    CallAt(c, 0x00764E40, 0x0077BE27);  // 0077BE22 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0077BE27 add esp, 0x08
    c.eax = 0x23714522u;  // 0077BE2A mov eax, 0x23714522
    Push(c, c.eax);  // 0077BE2F push eax
    Push(c, c.ecx);  // 0077BE30 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0077BE31 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0077BE35 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0077BE37 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0077BE3B mov [eax], ecx
    CallAt(c, 0x0077BB20, 0x0077BE42);  // 0077BE3D call 0x0077BB20
    Push(c, 0x40400000u);  // 0077BE42 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0077BE4C);  // 0077BE47 call 0x0011E4F0
    c.eax = 0x70B89A4u;  // 0077BE4C mov eax, 0x70B89A4
    c.ecx = 0xC1165808u;  // 0077BE51 mov ecx, 0xC1165808
    Push(c, c.eax);  // 0077BE56 push eax
    Push(c, c.ecx);  // 0077BE57 push ecx
    CallAt(c, 0x0076A9A0, 0x0077BE5D);  // 0077BE58 call 0x0076A9A0
    c.esp = c.esp + 0x14u;  // 0077BE5D add esp, 0x14
    c.esi = Pop(c);  // 0077BE60 pop esi
    c.esp = c.esp + 0x8u;  // 0077BE61 add esp, 0x08
    return Ret(c);  // 0077BE64 ret
}

// BroLvl_buchholz_WaitTill_784260 (00784260): a piece of FUN_00784000 (+0x260); the texts house6_door_lookat; calls Scr_WaitTill, ScriptString_FromText, BroLvl_buchholz_GetEntArrayFirst, Scr_WaitTillTimeout; the script interface's 0x922928, 0x92216C, 0x9221A4
void BroLvl_buchholz_WaitTill_784260(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x922078u);  // 00784260 mov eax, [0x00922078]
    c.esp = c.esp - 0x8u;  // 00784265 sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0078426A push esi
    if (ua != 0) {  // 0078426B jz 0x00784272
        c.eax = c.eax + 0x4u;  // 0078426D add eax, 0x04
        goto loc_00784274;  // 00784270 jmp 0x00784274
    }
    c.eax = 0u;  // 00784272 xor eax, eax
loc_00784274:
    c.esi = R32(c.eax);  // 00784274 mov esi, [eax]
    Push(c, 0xCu);  // 00784276 push 0x0C
    CallAt(c, R32(0x922928u), 0x0078427E);  // 00784278 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078427E add esp, 0x04
    if (c.eax != 0) {  // 00784283 jz 0x00784297
        W32(c.eax, 0x7F5BA0u);  // 00784285 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x784000u);  // 0078428B mov dword ptr [eax+0x04], 0x784000
        W32(c.eax + 0x8u, c.esi);  // 00784292 mov [eax+0x08], esi
        goto loc_00784299;  // 00784295 jmp 0x00784299
    }
    c.eax = 0u;  // 00784297 xor eax, eax
loc_00784299:
    Push(c, 0x0u);  // 00784299 push 0x00
    Push(c, c.eax);  // 0078429B push eax
    Push(c, c.esi);  // 0078429C push esi
    Push(c, 0x0u);  // 0078429D push 0x00
    Push(c, 0x0u);  // 0078429F push 0x00
    Push(c, 0x0u);  // 007842A1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007842A9);  // 007842A3 call [0x0092216C]
    c.eax = R32(0x922078u);  // 007842A9 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 007842AE add esp, 0x18
    if (c.eax != 0) {  // 007842B3 jz 0x007842BA
        c.ecx = c.eax + 0x4u;  // 007842B5 lea ecx, [eax+0x04]
        goto loc_007842BC;  // 007842B8 jmp 0x007842BC
    }
    c.ecx = 0u;  // 007842BA xor ecx, ecx
loc_007842BC:
    c.eax = 0x5C522CFCu;  // 007842BC mov eax, 0x5C522CFC
    Push(c, c.eax);  // 007842C1 push eax
    Push(c, c.ecx);  // 007842C2 push ecx
    c.ecx = R32(c.ecx);  // 007842C3 mov ecx, [ecx]
    c.eax = c.esp;  // 007842C5 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007842C7 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007842CB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007842D2);  // 007842CD call 0x0011E570
    c.esp = c.esp + 0x4u;  // 007842D2 add esp, 0x04
    c.ecx = c.esp;  // 007842D5 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007842D7 mov [esp+0x08], esp
    Push(c, 0x821D68u);  // 007842DB push 0x821D68
    CallAt(c, 0x0011EB50, 0x007842E5);  // 007842E0 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 007842E5 lea edx, [esp+0x08]
    Push(c, c.edx);  // 007842E9 push edx
    CallAt(c, 0x00764E40, 0x007842EF);  // 007842EA call 0x00764E40
    c.esp = c.esp + 0x8u;  // 007842EF add esp, 0x08
    c.eax = 0xE2A210CFu;  // 007842F2 mov eax, 0xE2A210CF
    Push(c, 0x40A00000u);  // 007842F7 push 0x40A00000
    Push(c, c.eax);  // 007842FC push eax
    Push(c, c.ecx);  // 007842FD push ecx
    c.ecx = R32(c.esp + 0x10u);  // 007842FE mov ecx, [esp+0x10]
    c.eax = c.esp;  // 00784302 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00784304 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00784308 mov [eax], ecx
    CallAt(c, 0x0011E5E0, 0x0078430F);  // 0078430A call 0x0011E5E0
    c.eax = R32(0x922078u);  // 0078430F mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 00784314 add esp, 0x0C
    if (c.eax != 0) {  // 00784319 jz 0x00784320
        c.eax = c.eax + 0x4u;  // 0078431B add eax, 0x04
        goto loc_00784322;  // 0078431E jmp 0x00784322
    }
    c.eax = 0u;  // 00784320 xor eax, eax
loc_00784322:
    c.edx = R32(c.eax);  // 00784322 mov edx, [eax]
    Push(c, 0xCB89FBECu);  // 00784324 push 0xCB89FBEC
    Push(c, c.edx);  // 00784329 push edx
    CallAt(c, R32(0x9221A4u), 0x00784330);  // 0078432A call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00784330 add esp, 0x08
    c.esi = Pop(c);  // 00784333 pop esi
    c.esp = c.esp + 0x8u;  // 00784334 add esp, 0x08
    return Ret(c);  // 00784337 ret
}

// BroLvl_buchholz_RunOn_76BA60 (0076BA60): calls DynArray_Resize, ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_431090, 0x00431090, of PROLOGUE)
void BroLvl_buchholz_RunOn_76BA60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076BA60 push 0xFFFFFFFF
    Push(c, 0x36838Fu);  // 0076BA62 push 0x36838F
    c.eax = R32(c.fs_base);  // 0076BA67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076BA6D push eax
    W32(c.fs_base, c.esp);  // 0076BA6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0076BA75 sub esp, 0x0C
    Push(c, c.ebx);  // 0076BA78 push ebx
    Push(c, c.esi);  // 0076BA79 push esi
    c.ebx = 0u;  // 0076BA7A xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0076BA7C mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 0076BA80 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0076BA84 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0076BA88 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 0076BA8C push 0x04
    Push(c, 0x1u);  // 0076BA8E push 0x01
    c.ecx = c.esp + 0x10u;  // 0076BA90 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0076BA94 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x0076BA9E);  // 0076BA99 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0076BA9E mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x8u);  // 0076BAA2 mov esi, [esp+0x08]
    c.edx = R32(c.esp + 0x34u);  // 0076BAA6 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0076BAAA push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0076BAAB mov ecx, [esp+0x3C]
    W32(c.esi, c.eax);  // 0076BAAF mov [esi], eax
    c.eax = c.esp;  // 0076BAB1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0076BAB3 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0076BAB7 push edx
    Push(c, c.ecx);  // 0076BAB8 push ecx
    W32(c.eax, c.ecx);  // 0076BAB9 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 0076BABB lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 0076BABF mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0076BAC1 mov [esp+0x34], esp
    Push(c, c.eax);  // 0076BAC5 push eax
    CallAt(c, 0x0011D5E0, 0x0076BACB);  // 0076BAC6 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 0076BACB mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0076BACF push ecx
    c.esp = c.esp - 0xCu;  // 0076BAD0 sub esp, 0x0C
    c.ecx = c.esp;  // 0076BAD3 mov ecx, esp
    c.edx = c.esp + 0x24u;  // 0076BAD5 lea edx, [esp+0x24]
    W32(c.esp + 0x54u, c.esp);  // 0076BAD9 mov [esp+0x54], esp
    Push(c, c.edx);  // 0076BADD push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0076BADE mov byte ptr [esp+0x3C], 0x02
    W32(c.ecx, c.ebx);  // 0076BAE3 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0076BAE5 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0076BAE8 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0076BAF0);  // 0076BAEB call 0x0045C270
    Push(c, c.ecx);  // 0076BAF0 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 0076BAF1 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 0076BAF5 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0076BAF7 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 0076BAFB mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0076BAFD mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0016CE40, 0x0076BB07);  // 0076BB02 call 0x0016CE40
    Push(c, c.esi);  // 0076BB07 push esi
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0076BB08 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x002F5E10, 0x0076BB11);  // 0076BB0C call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 0076BB11 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0076BB14 lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0076BB18 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076BB25);  // 0076BB20 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0076BB25 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 0076BB29 pop esi
    W32(c.fs_base, c.ecx);  // 0076BB2A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076BB31 pop ebx
    c.esp = c.esp + 0x18u;  // 0076BB32 add esp, 0x18
    return Ret(c);  // 0076BB35 ret
}

// BroLvl_buchholz_Wait_767810 (00767810): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_Wait_430C40, 0x00430C40, of PROLOGUE)
void BroLvl_buchholz_Wait_767810(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00767810 push 0xFFFFFFFF
    Push(c, 0x367F8Eu);  // 00767812 push 0x367F8E
    c.eax = R32(c.fs_base);  // 00767817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076781D push eax
    W32(c.fs_base, c.esp);  // 0076781E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00767825 sub esp, 0x0C
    Push(c, c.ebx);  // 00767828 push ebx
    c.ecx = R32(c.esp + 0x38u);  // 00767829 mov ecx, [esp+0x38]
    c.ebx = 0u;  // 0076782D xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 0076782F mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00767833 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00767840 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 00767844 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 00767848 jnp 0x00767853
        Push(c, c.ecx);  // 0076784A push ecx
        CallAt(c, 0x0011E4F0, 0x00767850);  // 0076784B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00767850 add esp, 0x04
    }
    W32(c.esp + 0x4u, c.ebx);  // 00767853 mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00767857 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0076785B mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 0076785F push 0x04
    Push(c, 0x1u);  // 00767861 push 0x01
    c.ecx = c.esp + 0xCu;  // 00767863 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00767867 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x00767871);  // 0076786C call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 00767871 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x4u);  // 00767875 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 00767879 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 0076787D push edx
    c.edx = R32(c.esp + 0x34u);  // 0076787E mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00767882 push ecx
    W32(c.eax, c.ecx);  // 00767883 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00767885 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00767889 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0076788B mov [esp+0x40], esp
    Push(c, c.edx);  // 0076788F push edx
    Push(c, c.ecx);  // 00767890 push ecx
    W32(c.eax, c.ecx);  // 00767891 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 00767893 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00767897 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00767899 mov [esp+0x48], esp
    Push(c, c.eax);  // 0076789D push eax
    CallAt(c, 0x0011D5E0, 0x007678A3);  // 0076789E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 007678A3 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 007678A7 push ecx
    c.edx = c.esp + 0x18u;  // 007678A8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007678AC push edx
    Push(c, c.ecx);  // 007678AD push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 007678AE mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 007678B2 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 007678B4 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 007678B8 mov [eax], ecx
    CallAt(c, 0x001784C0, 0x007678BF);  // 007678BA call 0x001784C0
    c.eax = R32(c.esp + 0x20u);  // 007678BF mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 007678C3 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 007678C8 mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 007678CC jz 0x007678D7
        Push(c, c.eax);  // 007678CE push eax
        CallAt(c, 0x002F5E10, 0x007678D4);  // 007678CF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007678D4 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 007678D7 lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 007678DB mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007678E8);  // 007678E3 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 007678E8 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 007678EC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007678F3 pop ebx
    c.esp = c.esp + 0x18u;  // 007678F4 add esp, 0x18
    return Ret(c);  // 007678F7 ret
}

// BroLvl_buchholz_Ev1IgcSound_WaitTill_7695C0 (007695C0): the texts sound_ev1_igc_left, sound_ev1_igc_right, BUC_E01_L, BUC_E01_R; calls ScriptString_FromText, BroLvl_buchholz_GetEntArrayFirst, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221E8; an SEH frame (the same code as BroLvl_buchholz_Ev1IgcSound_WaitTill_7681A0, 0x007681A0, of BUCHHOLZ)
void BroLvl_buchholz_Ev1IgcSound_WaitTill_7695C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007695C0 push 0xFFFFFFFF
    Push(c, 0x3680F4u);  // 007695C2 push 0x3680F4
    c.eax = R32(c.fs_base);  // 007695C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007695CD push eax
    W32(c.fs_base, c.esp);  // 007695CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 007695D5 sub esp, 0x0C
    Push(c, c.esi);  // 007695D8 push esi
    Push(c, c.ecx);  // 007695D9 push ecx
    c.ecx = c.esp;  // 007695DA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007695DC mov [esp+0x10], esp
    Push(c, 0x820B8Cu);  // 007695E0 push 0x820B8C
    CallAt(c, 0x0011EB50, 0x007695EA);  // 007695E5 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 007695EA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007695EE push eax
    CallAt(c, 0x00764E40, 0x007695F4);  // 007695EF call 0x00764E40
    c.esp = c.esp + 0x4u;  // 007695F4 add esp, 0x04
    c.ecx = c.esp;  // 007695F7 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007695F9 mov [esp+0x10], esp
    Push(c, 0x820B78u);  // 007695FD push 0x820B78
    CallAt(c, 0x0011EB50, 0x00769607);  // 00769602 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00769607 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0076960B push ecx
    CallAt(c, 0x00764E40, 0x00769611);  // 0076960C call 0x00764E40
    c.esp = c.esp + 0x8u;  // 00769611 add esp, 0x08
    Push(c, 0x820B6Cu);  // 00769614 push 0x820B6C
    c.ecx = c.esp + 0x8u;  // 00769619 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00769622);  // 0076961D call 0x0011EB50
    c.esi = R32(c.esp + 0x8u);  // 00769622 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00769626 push 0x00
    Push(c, 0xAC6B7235u);  // 00769628 push 0xAC6B7235
    c.edx = c.esp + 0xCu;  // 0076962D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00769631 push edx
    Push(c, c.esi);  // 00769632 push esi
    W32(c.esp + 0x28u, 0x0u);  // 00769633 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221E8u), 0x00769641);  // 0076963B call [0x009221E8]
    c.ecx = R32(c.esp + 0x30u);  // 00769641 mov ecx, [esp+0x30]
    W32(c.ecx, c.eax);  // 00769645 mov [ecx], eax
    c.esp = c.esp + 0x10u;  // 00769647 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0076964A lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076964E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076965B);  // 00769656 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 0076965B mov eax, 0xAC6B7235
    Push(c, c.eax);  // 00769660 push eax
    Push(c, c.ecx);  // 00769661 push ecx
    c.eax = c.esp;  // 00769662 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00769664 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00769668 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0076966F);  // 0076966A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0076966F add esp, 0x08
    Push(c, 0x820B60u);  // 00769672 push 0x820B60
    c.ecx = c.esp + 0x24u;  // 00769677 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00769680);  // 0076967B call 0x0011EB50
    c.esi = R32(c.esp + 0xCu);  // 00769680 mov esi, [esp+0x0C]
    Push(c, 0x0u);  // 00769684 push 0x00
    Push(c, 0xAC6B7236u);  // 00769686 push 0xAC6B7236
    c.edx = c.esp + 0x28u;  // 0076968B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0076968F push edx
    Push(c, c.esi);  // 00769690 push esi
    W32(c.esp + 0x28u, 0x1u);  // 00769691 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221E8u), 0x0076969F);  // 00769699 call [0x009221E8]
    c.ecx = R32(c.esp + 0x34u);  // 0076969F mov ecx, [esp+0x34]
    W32(c.ecx, c.eax);  // 007696A3 mov [ecx], eax
    c.esp = c.esp + 0x10u;  // 007696A5 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 007696A8 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 007696AC mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007696B9);  // 007696B4 call 0x0011D640
    c.eax = 0xAC6B7236u;  // 007696B9 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 007696BE push eax
    Push(c, c.ecx);  // 007696BF push ecx
    c.eax = c.esp;  // 007696C0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007696C2 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 007696C6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007696CD);  // 007696C8 call 0x0011E570
    c.ecx = R32(c.esp + 0x18u);  // 007696CD mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 007696D1 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 007696D4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007696DB pop esi
    c.esp = c.esp + 0x18u;  // 007696DC add esp, 0x18
    return Ret(c);  // 007696DF ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007602E0) { decomp::BroLvl_buchholz_WaitTill_7602E0(ctx); }
DECOMP_FUNC(00760950) { decomp::BroLvl_buchholz_Wait_760950(ctx); }
DECOMP_FUNC(00761990) { decomp::BroLvl_buchholz_WaitOnObject_761990(ctx); }
DECOMP_FUNC(00762050) { decomp::BroLvl_buchholz_WaitTill_762050(ctx); }
DECOMP_FUNC(00763F50) { decomp::BroLvl_buchholz_WaitTill_763F50(ctx); }
DECOMP_FUNC(00766080) { decomp::BroLvl_buchholz_WaitLoop_766080(ctx); }
DECOMP_FUNC(007681A0) { decomp::BroLvl_buchholz_Ev1IgcSound_WaitTill_7681A0(ctx); }
DECOMP_FUNC(00768910) { decomp::BroLvl_buchholz_WaitOnObject_768910(ctx); }
DECOMP_FUNC(00769180) { decomp::BroLvl_buchholz_WaitTill_769180(ctx); }
DECOMP_FUNC(0076E350) { decomp::BroLvl_buchholz_Ev3FollowDelaney_WaitTill_76E350(ctx); }
DECOMP_FUNC(00773770) { decomp::BroLvl_buchholz_Event3Flak1BombTrigger_WaitTill_773770(ctx); }
DECOMP_FUNC(007753C0) { decomp::BroLvl_buchholz_WaitTill_7753C0(ctx); }
DECOMP_FUNC(007754C0) { decomp::BroLvl_buchholz_WaitTill_7754C0(ctx); }
DECOMP_FUNC(00779450) { decomp::BroLvl_buchholz_RunOn_779450(ctx); }
DECOMP_FUNC(0077BD90) { decomp::BroLvl_buchholz_WaitTill_77BD90(ctx); }
DECOMP_FUNC(00784260) { decomp::BroLvl_buchholz_WaitTill_784260(ctx); }
DECOMP_FUNC(0076BA60) { decomp::BroLvl_buchholz_RunOn_76BA60(ctx); }
DECOMP_FUNC(00767810) { decomp::BroLvl_buchholz_Wait_767810(ctx); }
DECOMP_FUNC(007695C0) { decomp::BroLvl_buchholz_Ev1IgcSound_WaitTill_7695C0(ctx); }
