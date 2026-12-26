// script/libeator: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_liberator_WaitLoop_598E80 (00598E80): a piece of FUN_00598e20 (+0x60); the texts Flak_Hit; calls Scr_Wait, ScriptString_FromText, DynArray_Resize, ScriptString_Release, BroLvl_liberator_PlayDialogArray; the script interface's 0x922188, 0x922230, 0x92222C, 0x9221DC, 0x922B20, 0x922558; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitLoop_598E80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00598E80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00598E86 push 0xFFFFFFFF
    Push(c, 0x34CF26u);  // 00598E88 push 0x34CF26
    Push(c, c.eax);  // 00598E8D push eax
    c.eax = R32(0x921E54u);  // 00598E8E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 00598E93 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00598E9A sub esp, 0x20
    Push(c, c.ebx);  // 00598E9D push ebx
    Push(c, c.ebp);  // 00598E9E push ebp
    W8(c.eax + 0x8E4u, uint8_t(0x1u));  // 00598E9F mov byte ptr [eax+0x8E4], 0x01
    c.eax = R32(0x921E54u);  // 00598EA6 mov eax, [0x00921E54]
    c.ebx = 0u;  // 00598EAB xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00598EAF push esi
    Push(c, c.edi);  // 00598EB0 push edi
    if (ua != ub) {  // 00598EB1 jz 0x00598EB8
        c.eax = c.eax + 0x4u;  // 00598EB3 add eax, 0x04
        goto loc_00598EBA;  // 00598EB6 jmp 0x00598EBA
    }
    c.eax = 0u;  // 00598EB8 xor eax, eax
loc_00598EBA:
    c.eax = R32(c.eax);  // 00598EBA mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 00598EBC push 0x7D1E69ED
    Push(c, c.eax);  // 00598EC1 push eax
    CallAt(c, R32(0x922188u), 0x00598EC8);  // 00598EC2 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00598EC8 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00598ECD add esp, 0x08
    if (c.eax != c.ebx) {  // 00598ED2 jz 0x00598ED9
        c.eax = c.eax + 0x4u;  // 00598ED4 add eax, 0x04
        goto loc_00598EDB;  // 00598ED7 jmp 0x00598EDB
    }
    c.eax = 0u;  // 00598ED9 xor eax, eax
loc_00598EDB:
    c.eax = R32(c.eax);  // 00598EDB mov eax, [eax]
    Push(c, 0xAF6736A1u);  // 00598EDD push 0xAF6736A1
    Push(c, c.eax);  // 00598EE2 push eax
    CallAt(c, R32(0x922188u), 0x00598EE9);  // 00598EE3 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00598EE9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00598EEE add esp, 0x08
    if (c.eax != c.ebx) {  // 00598EF3 jz 0x00598EFA
        c.eax = c.eax + 0x4u;  // 00598EF5 add eax, 0x04
        goto loc_00598EFC;  // 00598EF8 jmp 0x00598EFC
    }
    c.eax = 0u;  // 00598EFA xor eax, eax
loc_00598EFC:
    c.eax = R32(c.eax);  // 00598EFC mov eax, [eax]
    Push(c, 0x1455B627u);  // 00598EFE push 0x1455B627
    Push(c, c.eax);  // 00598F03 push eax
    CallAt(c, R32(0x922188u), 0x00598F0A);  // 00598F04 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00598F0A mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00598F0F add esp, 0x08
    if (c.eax != c.ebx) {  // 00598F14 jz 0x00598F1B
        c.eax = c.eax + 0x4u;  // 00598F16 add eax, 0x04
        goto loc_00598F1D;  // 00598F19 jmp 0x00598F1D
    }
    c.eax = 0u;  // 00598F1B xor eax, eax
loc_00598F1D:
    c.eax = R32(c.eax);  // 00598F1D mov eax, [eax]
    Push(c, 0xB6369017u);  // 00598F1F push 0xB6369017
    Push(c, c.eax);  // 00598F24 push eax
    CallAt(c, R32(0x922188u), 0x00598F2B);  // 00598F25 call [0x00922188]
    Push(c, 0x41A00000u);  // 00598F2B push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x00598F35);  // 00598F30 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00598F35 add esp, 0x0C
    goto loc_00598F40;  // 00598F38 jmp 0x00598F40
loc_00598F40:
    Push(c, 0x41200000u);  // 00598F40 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00598F4A);  // 00598F45 call 0x0011E4F0
    c.ecx = R32(0x921E54u);  // 00598F4A mov ecx, [0x00921E54]
    c.esi = R32(c.ecx + 0xC7Cu);  // 00598F50 mov esi, [ecx+0xC7C]
    Push(c, 0x41500000u);  // 00598F56 push 0x41500000
    CallAt(c, R32(0x922230u), 0x00598F61);  // 00598F5B call [0x00922230]
    c.edx = 0x3u;  // 00598F61 mov edx, 0x03
    c.edx = c.edx - c.esi;  // 00598F66 sub edx, esi
    W32(c.esp + 0x1Cu, c.edx);  // 00598F68 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00598F6C fimul [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00598F70 add esp, 0x04
    FstpF(c, c.esp);  // 00598F73 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00598F7B);  // 00598F76 call 0x0011E4F0
    Push(c, 0xAu);  // 00598F7B push 0x0A
    CallAt(c, R32(0x92222Cu), 0x00598F83);  // 00598F7D call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 00598F83 add esp, 0x08
    Push(c, 0x80747Cu);  // 00598F86 push 0x80747C
    c.ecx = c.esp + 0x14u;  // 00598F8B lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00598F8F mov esi, eax
    CallAt(c, 0x0011EB50, 0x00598F96);  // 00598F91 call 0x0011EB50
    c.edi = R32(0x921E54u);  // 00598F96 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x96Cu);  // 00598F9C mov eax, [edi+0x96C]
    c.edi = c.edi + 0x964u;  // 00598FA2 add edi, 0x964
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x38u, c.ebx);  // 00598FAA mov [esp+0x38], ebx
    if (ua >= ub) {  // 00598FAE jb 0x00598FBF
        c.eax = c.esi + 0x4u;  // 00598FB0 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00598FB3 push eax
        c.ecx = c.esi + 0x1u;  // 00598FB4 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00598FB7 push ecx
        c.ecx = c.edi;  // 00598FB8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00598FBF);  // 00598FBA call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00598FBF mov edi, [edi]
    Push(c, c.ebx);  // 00598FC1 push ebx
    Push(c, c.ebx);  // 00598FC2 push ebx
    c.ebp = c.esi * 4;  // 00598FC3 lea ebp, [esi*4]
    Push(c, c.ebx);  // 00598FCA push ebx
    c.edx = c.esp + 0x1Cu;  // 00598FCB lea edx, [esp+0x1C]
    c.edi = c.edi + c.ebp;  // 00598FCF add edi, ebp
    c.edi = R32(c.edi);  // 00598FD1 mov edi, [edi]
    Push(c, c.edx);  // 00598FD3 push edx
    Push(c, c.edi);  // 00598FD4 push edi
    CallAt(c, R32(0x9221DCu), 0x00598FDB);  // 00598FD5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00598FDB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00598FDE lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00598FE2 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00598FEF);  // 00598FEA call 0x0011D640
    c.edi = R32(0x921E54u);  // 00598FEF mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDBCu);  // 00598FF5 mov eax, [edi+0xDBC]
    c.edi = c.edi + 0xDB4u;  // 00598FFB add edi, 0xDB4
    if (c.esi >= c.eax) {  // 00599003 jb 0x00599014
        c.eax = c.esi + 0x4u;  // 00599005 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00599008 push eax
        c.ecx = c.esi + 0x1u;  // 00599009 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0059900C push ecx
        c.ecx = c.edi;  // 0059900D mov ecx, edi
        CallAt(c, 0x00015A90, 0x00599014);  // 0059900F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00599014 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 00599016 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00599019 add eax, ebp
    Push(c, c.edx);  // 0059901B push edx
    c.eax = c.esp + 0x28u;  // 0059901C lea eax, [esp+0x28]
    Push(c, c.eax);  // 00599020 push eax
    CallAt(c, R32(0x922B20u), 0x00599027);  // 00599021 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00599027 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00599029 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059902D mov edx, [eax+0x04]
    c.ecx = R32(0x921E54u);  // 00599030 mov ecx, [0x00921E54]
    W32(c.esp + 0x24u, c.edx);  // 00599036 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0059903A mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 0059903D mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0xC7Cu);  // 00599041 mov eax, [ecx+0xC7C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1388u));  // 00599047 imul eax, eax, 0x1388
    c.eax = c.eax + 0x1388u;  // 0059904D add eax, 0x1388
    c.edi = c.ecx + 0xDB4u;  // 00599052 lea edi, [ecx+0xDB4]
    W32(c.esp + 0x1Cu, c.eax);  // 00599058 mov [esp+0x1C], eax
    c.eax = R32(c.edi + 0x8u);  // 0059905C mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 0059905F add esp, 0x08
    if (c.esi >= c.eax) {  // 00599064 jb 0x00599073
        c.ecx = c.esi + 0x4u;  // 00599066 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00599069 push ecx
        c.esi = c.esi + 1u;  // 0059906A inc esi
        Push(c, c.esi);  // 0059906B push esi
        c.ecx = c.edi;  // 0059906C mov ecx, edi
        CallAt(c, 0x00015A90, 0x00599073);  // 0059906E call 0x00015A90
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00599073 fild [esp+0x14]
    c.eax = R32(c.edi);  // 00599077 mov eax, [edi]
    c.edx = c.esp + 0x18u;  // 00599079 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059907D push edx
    FstpF(c, c.esp + 0x18u);  // 0059907E fstp [esp+0x18]
    c.eax = c.eax + c.ebp;  // 00599082 add eax, ebp
    c.ecx = R32(c.esp + 0x18u);  // 00599084 mov ecx, [esp+0x18]
    c.eax = R32(c.eax);  // 00599088 mov eax, [eax]
    Push(c, c.ecx);  // 0059908A push ecx
    Push(c, c.eax);  // 0059908B push eax
    CallAt(c, R32(0x922558u), 0x00599092);  // 0059908C call [0x00922558]
    Push(c, 0x40400000u);  // 00599092 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0059909C);  // 00599097 call 0x0011E4F0
    c.edx = R32(0x921E54u);  // 0059909C mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x8E4u)));  // 005990A2 mov al, byte ptr [edx+0x8E4]
    c.esp = c.esp + 0x10u;  // 005990A8 add esp, 0x10
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 005990AD jz 0x005990E9
        Push(c, 0x2u);  // 005990AF push 0x02
        CallAt(c, R32(0x92222Cu), 0x005990B7);  // 005990B1 call [0x0092222C]
        c.edx = R32(0x921E68u);  // 005990B7 mov edx, [0x00921E68]
        c.eax = c.eax + 0x11u;  // 005990BD add eax, 0x11
        c.esi = c.esp;  // 005990C0 mov esi, esp
        Push(c, c.eax);  // 005990C2 push eax
        c.ecx = 0x7u;  // 005990C3 mov ecx, 0x07
        Push(c, c.ecx);  // 005990C8 push ecx
        Push(c, c.ecx);  // 005990C9 push ecx
        c.eax = c.esp;  // 005990CA mov eax, esp
        W8(c.esi, uint8_t(0x1u));  // 005990CC mov byte ptr [esi], 0x01
        W32(c.eax, c.edx);  // 005990CF mov [eax], edx
        CallAt(c, 0x00593690, 0x005990D6);  // 005990D1 call 0x00593690
        c.eax = R32(0x921E54u);  // 005990D6 mov eax, [0x00921E54]
        c.esp = c.esp + 0x10u;  // 005990DB add esp, 0x10
        W8(c.eax + 0x8E4u, uint8_t((c.ebx & 0xFF)));  // 005990DE mov byte ptr [eax+0x8E4], bl
        goto loc_00598F40;  // 005990E4 jmp 0x00598F40
    }
    Push(c, 0x3F800000u);  // 005990E9 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005990F4);  // 005990EE call [0x00922230]
    x87_push(c, double(F(0x7E4400u)));  // 005990F4 fld [0x007E4400]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005990FA fxch st1
    c.esp = c.esp + 0x4u;  // 005990FC add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005990FF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00599101 fstp st0
    if (!(da >= db)) goto loc_00598F40;  // 00599103 jb 0x00598F40
    c.ecx = R32(0x921E54u);  // 00599109 mov ecx, [0x00921E54]
    W8(c.ecx + 0x8E4u, uint8_t(0x1u));  // 0059910F mov byte ptr [ecx+0x8E4], 0x01
    goto loc_00598F40;  // 00599116 jmp 0x00598F40
}

// BroLvl_libeator_Wait_RandomFloat_Flak_Hit (00598F3A): calls Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomInt, DynArray_Resize ("Flak_Hit"), the script interface's GScr_PlaySound, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Wait, the script interface's Scr_RandomInt, BroLvl_liberator_PlayDialogArray, the script interface's Scr_RandomFloat; sets to 1 the byte +0x8E4 of an object it holds (the level object for a notify)
void BroLvl_libeator_Wait_RandomFloat_Flak_Hit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    // 00598F3A lea ebx, [ebx] (filler)
loc_00598F40:
    Push(c, 0x41200000u);  // 00598F40 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00598F4A);  // 00598F45 call 0x0011E4F0
    c.ecx = R32(0x921E54u);  // 00598F4A mov ecx, [0x00921E54]
    c.esi = R32(c.ecx + 0xC7Cu);  // 00598F50 mov esi, [ecx+0xC7C]
    Push(c, 0x41500000u);  // 00598F56 push 0x41500000
    CallAt(c, R32(0x922230u), 0x00598F61);  // 00598F5B call [0x00922230]
    c.edx = 0x3u;  // 00598F61 mov edx, 0x03
    c.edx = c.edx - c.esi;  // 00598F66 sub edx, esi
    W32(c.esp + 0x1Cu, c.edx);  // 00598F68 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00598F6C fimul [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00598F70 add esp, 0x04
    FstpF(c, c.esp);  // 00598F73 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00598F7B);  // 00598F76 call 0x0011E4F0
    Push(c, 0xAu);  // 00598F7B push 0x0A
    CallAt(c, R32(0x92222Cu), 0x00598F83);  // 00598F7D call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 00598F83 add esp, 0x08
    Push(c, 0x80747Cu);  // 00598F86 push 0x80747C
    c.ecx = c.esp + 0x14u;  // 00598F8B lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00598F8F mov esi, eax
    CallAt(c, 0x0011EB50, 0x00598F96);  // 00598F91 call 0x0011EB50
    c.edi = R32(0x921E54u);  // 00598F96 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x96Cu);  // 00598F9C mov eax, [edi+0x96C]
    c.edi = c.edi + 0x964u;  // 00598FA2 add edi, 0x964
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x38u, c.ebx);  // 00598FAA mov [esp+0x38], ebx
    if (ua >= ub) {  // 00598FAE jb 0x00598FBF
        c.eax = c.esi + 0x4u;  // 00598FB0 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00598FB3 push eax
        c.ecx = c.esi + 0x1u;  // 00598FB4 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00598FB7 push ecx
        c.ecx = c.edi;  // 00598FB8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00598FBF);  // 00598FBA call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00598FBF mov edi, [edi]
    Push(c, c.ebx);  // 00598FC1 push ebx
    Push(c, c.ebx);  // 00598FC2 push ebx
    c.ebp = c.esi * 4;  // 00598FC3 lea ebp, [esi*4]
    Push(c, c.ebx);  // 00598FCA push ebx
    c.edx = c.esp + 0x1Cu;  // 00598FCB lea edx, [esp+0x1C]
    c.edi = c.edi + c.ebp;  // 00598FCF add edi, ebp
    c.edi = R32(c.edi);  // 00598FD1 mov edi, [edi]
    Push(c, c.edx);  // 00598FD3 push edx
    Push(c, c.edi);  // 00598FD4 push edi
    CallAt(c, R32(0x9221DCu), 0x00598FDB);  // 00598FD5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00598FDB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00598FDE lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00598FE2 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00598FEF);  // 00598FEA call 0x0011D640
    c.edi = R32(0x921E54u);  // 00598FEF mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDBCu);  // 00598FF5 mov eax, [edi+0xDBC]
    c.edi = c.edi + 0xDB4u;  // 00598FFB add edi, 0xDB4
    if (c.esi >= c.eax) {  // 00599003 jb 0x00599014
        c.eax = c.esi + 0x4u;  // 00599005 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00599008 push eax
        c.ecx = c.esi + 0x1u;  // 00599009 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0059900C push ecx
        c.ecx = c.edi;  // 0059900D mov ecx, edi
        CallAt(c, 0x00015A90, 0x00599014);  // 0059900F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00599014 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 00599016 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00599019 add eax, ebp
    Push(c, c.edx);  // 0059901B push edx
    c.eax = c.esp + 0x28u;  // 0059901C lea eax, [esp+0x28]
    Push(c, c.eax);  // 00599020 push eax
    CallAt(c, R32(0x922B20u), 0x00599027);  // 00599021 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00599027 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00599029 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059902D mov edx, [eax+0x04]
    c.ecx = R32(0x921E54u);  // 00599030 mov ecx, [0x00921E54]
    W32(c.esp + 0x24u, c.edx);  // 00599036 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0059903A mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 0059903D mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0xC7Cu);  // 00599041 mov eax, [ecx+0xC7C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1388u));  // 00599047 imul eax, eax, 0x1388
    c.eax = c.eax + 0x1388u;  // 0059904D add eax, 0x1388
    c.edi = c.ecx + 0xDB4u;  // 00599052 lea edi, [ecx+0xDB4]
    W32(c.esp + 0x1Cu, c.eax);  // 00599058 mov [esp+0x1C], eax
    c.eax = R32(c.edi + 0x8u);  // 0059905C mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 0059905F add esp, 0x08
    if (c.esi >= c.eax) {  // 00599064 jb 0x00599073
        c.ecx = c.esi + 0x4u;  // 00599066 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00599069 push ecx
        c.esi = c.esi + 1u;  // 0059906A inc esi
        Push(c, c.esi);  // 0059906B push esi
        c.ecx = c.edi;  // 0059906C mov ecx, edi
        CallAt(c, 0x00015A90, 0x00599073);  // 0059906E call 0x00015A90
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00599073 fild [esp+0x14]
    c.eax = R32(c.edi);  // 00599077 mov eax, [edi]
    c.edx = c.esp + 0x18u;  // 00599079 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059907D push edx
    FstpF(c, c.esp + 0x18u);  // 0059907E fstp [esp+0x18]
    c.eax = c.eax + c.ebp;  // 00599082 add eax, ebp
    c.ecx = R32(c.esp + 0x18u);  // 00599084 mov ecx, [esp+0x18]
    c.eax = R32(c.eax);  // 00599088 mov eax, [eax]
    Push(c, c.ecx);  // 0059908A push ecx
    Push(c, c.eax);  // 0059908B push eax
    CallAt(c, R32(0x922558u), 0x00599092);  // 0059908C call [0x00922558]
    Push(c, 0x40400000u);  // 00599092 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0059909C);  // 00599097 call 0x0011E4F0
    c.edx = R32(0x921E54u);  // 0059909C mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x8E4u)));  // 005990A2 mov al, byte ptr [edx+0x8E4]
    c.esp = c.esp + 0x10u;  // 005990A8 add esp, 0x10
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 005990AD jz 0x005990E9
        Push(c, 0x2u);  // 005990AF push 0x02
        CallAt(c, R32(0x92222Cu), 0x005990B7);  // 005990B1 call [0x0092222C]
        c.edx = R32(0x921E68u);  // 005990B7 mov edx, [0x00921E68]
        c.eax = c.eax + 0x11u;  // 005990BD add eax, 0x11
        c.esi = c.esp;  // 005990C0 mov esi, esp
        Push(c, c.eax);  // 005990C2 push eax
        c.ecx = 0x7u;  // 005990C3 mov ecx, 0x07
        Push(c, c.ecx);  // 005990C8 push ecx
        Push(c, c.ecx);  // 005990C9 push ecx
        c.eax = c.esp;  // 005990CA mov eax, esp
        W8(c.esi, uint8_t(0x1u));  // 005990CC mov byte ptr [esi], 0x01
        W32(c.eax, c.edx);  // 005990CF mov [eax], edx
        CallAt(c, 0x00593690, 0x005990D6);  // 005990D1 call 0x00593690
        c.eax = R32(0x921E54u);  // 005990D6 mov eax, [0x00921E54]
        c.esp = c.esp + 0x10u;  // 005990DB add esp, 0x10
        W8(c.eax + 0x8E4u, uint8_t((c.ebx & 0xFF)));  // 005990DE mov byte ptr [eax+0x8E4], bl
        goto loc_00598F40;  // 005990E4 jmp 0x00598F40
    }
    Push(c, 0x3F800000u);  // 005990E9 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005990F4);  // 005990EE call [0x00922230]
    x87_push(c, double(F(0x7E4400u)));  // 005990F4 fld [0x007E4400]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005990FA fxch st1
    c.esp = c.esp + 0x4u;  // 005990FC add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005990FF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00599101 fstp st0
    if (!(da >= db)) goto loc_00598F40;  // 00599103 jb 0x00598F40
    c.ecx = R32(0x921E54u);  // 00599109 mov ecx, [0x00921E54]
    W8(c.ecx + 0x8E4u, uint8_t(0x1u));  // 0059910F mov byte ptr [ecx+0x8E4], 0x01
    goto loc_00598F40;  // 00599116 jmp 0x00598F40
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00598E80) { decomp::exact::BroLvl_liberator_WaitLoop_598E80(ctx); }
DECOMP_FUNC(00598F3A) { decomp::exact::BroLvl_libeator_Wait_RandomFloat_Flak_Hit(ctx); }
