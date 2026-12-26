// script/gela: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D0C80 (005D0C80): a piece of BroScr_AnimLoopAtNodeArrayCall_GELA (+0xC0); the texts stop flak, pos_event6_flak, cloud_distant_flash, flak_generic; calls Scr_EndOnString, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait; the script interface's 0x92222C, 0x9221DC, 0x922230; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D0C80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005D0C80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005D0C86 push 0xFFFFFFFF
    Push(c, 0x350449u);  // 005D0C88 push 0x350449
    Push(c, c.eax);  // 005D0C8D push eax
    c.eax = R32(0x921EBCu);  // 005D0C8E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005D0C93 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005D0C9A sub esp, 0x14
    Push(c, c.ebx);  // 005D0C9D push ebx
    c.ebx = 0u;  // 005D0C9E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 005D0CA2 push esi
    Push(c, c.edi);  // 005D0CA3 push edi
    if (ua != ub) {  // 005D0CA4 jz 0x005D0CAB
        c.ecx = c.eax + 0x4u;  // 005D0CA6 lea ecx, [eax+0x04]
        goto loc_005D0CAD;  // 005D0CA9 jmp 0x005D0CAD
    }
    c.ecx = 0u;  // 005D0CAB xor ecx, ecx
loc_005D0CAD:
    Push(c, 0x808F5Cu);  // 005D0CAD push 0x808F5C
    Push(c, c.ecx);  // 005D0CB2 push ecx
    c.ecx = R32(c.ecx);  // 005D0CB3 mov ecx, [ecx]
    c.eax = c.esp;  // 005D0CB5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D0CB7 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005D0CBB mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005D0CC2);  // 005D0CBD call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005D0CC2 add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 005D0CC5 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005D0CC9 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005D0CCD mov [esp+0x1C], ebx
    Push(c, 0x80B1F8u);  // 005D0CD1 push 0x80B1F8
    c.ecx = c.esp + 0x10u;  // 005D0CD6 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 005D0CDA mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005D0CE3);  // 005D0CDE call 0x0011EB50
    Push(c, c.ebx);  // 005D0CE3 push ebx
    c.edx = c.esp + 0x18u;  // 005D0CE4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D0CE8 push edx
    c.eax = 0x2D36ED4Eu;  // 005D0CE9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D0CEE push eax
    c.eax = c.esp + 0x18u;  // 005D0CEF lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D0CF3 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005D0CF4 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x005D0CFE);  // 005D0CF9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D0CFE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005D0D01 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005D0D05 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005D0D0E);  // 005D0D09 call 0x0011D640
    c.edi = R32(c.esp + 0x1Cu);  // 005D0D0E mov edi, [esp+0x1C]
loc_005D0D12:
    Push(c, c.edi);  // 005D0D12 push edi
    CallAt(c, R32(0x92222Cu), 0x005D0D19);  // 005D0D13 call [0x0092222C]
    Push(c, 0x3u);  // 005D0D19 push 0x03
    c.esi = c.eax;  // 005D0D1B mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x005D0D23);  // 005D0D1D call [0x0092222C]
    c.ecx = 0u;  // 005D0D23 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005D0D25 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 005D0D2B setl cl
    c.eax = c.ecx;  // 005D0D2E mov eax, ecx
    if (c.eax != c.ebx) {  // 005D0D32 jz 0x005D0D7C
        Push(c, 0x7F7E48u);  // 005D0D34 push 0x7F7E48
        c.ecx = c.esp + 0x10u;  // 005D0D39 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x005D0D42);  // 005D0D3D call 0x0011EB50
        ua = c.esi; ub = R32(c.esp + 0x1Cu);
        W8(c.esp + 0x28u, uint8_t(0x2u));  // 005D0D46 mov byte ptr [esp+0x28], 0x02
        if (ua >= ub) {  // 005D0D4B jb 0x005D0D5E
            c.eax = c.esi + 0x4u;  // 005D0D4D lea eax, [esi+0x04]
            Push(c, c.eax);  // 005D0D50 push eax
            c.ecx = c.esi + 0x1u;  // 005D0D51 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 005D0D54 push ecx
            c.ecx = c.esp + 0x1Cu;  // 005D0D55 lea ecx, [esp+0x1C]
            CallAt(c, 0x00015A90, 0x005D0D5E);  // 005D0D59 call 0x00015A90
        }
        c.edx = R32(c.esp + 0x14u);  // 005D0D5E mov edx, [esp+0x14]
        Push(c, c.ebx);  // 005D0D62 push ebx
        Push(c, c.ebx);  // 005D0D63 push ebx
        c.eax = c.edx + c.esi * 4;  // 005D0D64 lea eax, [edx+esi*4]
        c.eax = R32(c.eax);  // 005D0D67 mov eax, [eax]
        Push(c, c.ebx);  // 005D0D69 push ebx
        c.ecx = c.esp + 0x18u;  // 005D0D6A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005D0D6E push ecx
        Push(c, c.eax);  // 005D0D6F push eax
        CallAt(c, R32(0x9221DCu), 0x005D0D76);  // 005D0D70 call [0x009221DC]
        c.ecx = c.esp + 0x20u;  // 005D0D76 lea ecx, [esp+0x20]
        goto loc_005D0DC2;  // 005D0D7A jmp 0x005D0DC2
    }
    Push(c, 0x80A530u);  // 005D0D7C push 0x80A530
    c.ecx = c.esp + 0x14u;  // 005D0D81 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D0D8A);  // 005D0D85 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 005D0D8E mov byte ptr [esp+0x28], 0x03
    if (ua >= ub) {  // 005D0D93 jb 0x005D0DA6
        c.eax = c.esi + 0x4u;  // 005D0D95 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005D0D98 push eax
        c.ecx = c.esi + 0x1u;  // 005D0D99 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005D0D9C push ecx
        c.ecx = c.esp + 0x1Cu;  // 005D0D9D lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D0DA6);  // 005D0DA1 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 005D0DA6 mov edx, [esp+0x14]
    Push(c, c.ebx);  // 005D0DAA push ebx
    Push(c, c.ebx);  // 005D0DAB push ebx
    c.eax = c.edx + c.esi * 4;  // 005D0DAC lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005D0DAF mov eax, [eax]
    Push(c, c.ebx);  // 005D0DB1 push ebx
    c.ecx = c.esp + 0x1Cu;  // 005D0DB2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005D0DB6 push ecx
    Push(c, c.eax);  // 005D0DB7 push eax
    CallAt(c, R32(0x9221DCu), 0x005D0DBE);  // 005D0DB8 call [0x009221DC]
    c.ecx = c.esp + 0x24u;  // 005D0DBE lea ecx, [esp+0x24]
loc_005D0DC2:
    c.esp = c.esp + 0x14u;  // 005D0DC2 add esp, 0x14
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005D0DC5 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005D0DCE);  // 005D0DC9 call 0x0011D640
    Push(c, 0x3FC00000u);  // 005D0DCE push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x005D0DD9);  // 005D0DD3 call [0x00922230]
    FstpF(c, c.esp);  // 005D0DD9 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005D0DE1);  // 005D0DDC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D0DE1 add esp, 0x04
    goto loc_005D0D12;  // 005D0DE4 jmp 0x005D0D12
}

// BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D4F70 (005D4F70): a piece of BroScr_AnimLoopAtNodeArrayCall_GELA (+0xC0); the texts stop flak, pos_event6_flak, cloud_distant_flash, flak_generic; calls Scr_EndOnString, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait; the script interface's 0x92222C, 0x9221DC, 0x922230; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D0C80, 0x005D0C80, of GELA)
void BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D4F70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005D4F70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005D4F76 push 0xFFFFFFFF
    Push(c, 0x3508EBu);  // 005D4F78 push 0x3508EB
    Push(c, c.eax);  // 005D4F7D push eax
    c.eax = R32(0x921EBCu);  // 005D4F7E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005D4F83 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005D4F8A sub esp, 0x14
    Push(c, c.ebx);  // 005D4F8D push ebx
    c.ebx = 0u;  // 005D4F8E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 005D4F92 push esi
    Push(c, c.edi);  // 005D4F93 push edi
    if (ua != ub) {  // 005D4F94 jz 0x005D4F9B
        c.ecx = c.eax + 0x4u;  // 005D4F96 lea ecx, [eax+0x04]
        goto loc_005D4F9D;  // 005D4F99 jmp 0x005D4F9D
    }
    c.ecx = 0u;  // 005D4F9B xor ecx, ecx
loc_005D4F9D:
    Push(c, 0x808F5Cu);  // 005D4F9D push 0x808F5C
    Push(c, c.ecx);  // 005D4FA2 push ecx
    c.ecx = R32(c.ecx);  // 005D4FA3 mov ecx, [ecx]
    c.eax = c.esp;  // 005D4FA5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D4FA7 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005D4FAB mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005D4FB2);  // 005D4FAD call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005D4FB2 add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 005D4FB5 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005D4FB9 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005D4FBD mov [esp+0x1C], ebx
    Push(c, 0x80B680u);  // 005D4FC1 push 0x80B680
    c.ecx = c.esp + 0x10u;  // 005D4FC6 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 005D4FCA mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005D4FD3);  // 005D4FCE call 0x0011EB50
    Push(c, c.ebx);  // 005D4FD3 push ebx
    c.edx = c.esp + 0x18u;  // 005D4FD4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D4FD8 push edx
    c.eax = 0x2D36ED4Eu;  // 005D4FD9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D4FDE push eax
    c.eax = c.esp + 0x18u;  // 005D4FDF lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D4FE3 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005D4FE4 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x005D4FEE);  // 005D4FE9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D4FEE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005D4FF1 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005D4FF5 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005D4FFE);  // 005D4FF9 call 0x0011D640
    c.edi = R32(c.esp + 0x1Cu);  // 005D4FFE mov edi, [esp+0x1C]
loc_005D5002:
    Push(c, c.edi);  // 005D5002 push edi
    CallAt(c, R32(0x92222Cu), 0x005D5009);  // 005D5003 call [0x0092222C]
    Push(c, 0x3u);  // 005D5009 push 0x03
    c.esi = c.eax;  // 005D500B mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x005D5013);  // 005D500D call [0x0092222C]
    c.ecx = 0u;  // 005D5013 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005D5015 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 005D501B setl cl
    c.eax = c.ecx;  // 005D501E mov eax, ecx
    if (c.eax != c.ebx) {  // 005D5022 jz 0x005D506C
        Push(c, 0x7F7E48u);  // 005D5024 push 0x7F7E48
        c.ecx = c.esp + 0x10u;  // 005D5029 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x005D5032);  // 005D502D call 0x0011EB50
        ua = c.esi; ub = R32(c.esp + 0x1Cu);
        W8(c.esp + 0x28u, uint8_t(0x2u));  // 005D5036 mov byte ptr [esp+0x28], 0x02
        if (ua >= ub) {  // 005D503B jb 0x005D504E
            c.eax = c.esi + 0x4u;  // 005D503D lea eax, [esi+0x04]
            Push(c, c.eax);  // 005D5040 push eax
            c.ecx = c.esi + 0x1u;  // 005D5041 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 005D5044 push ecx
            c.ecx = c.esp + 0x1Cu;  // 005D5045 lea ecx, [esp+0x1C]
            CallAt(c, 0x00015A90, 0x005D504E);  // 005D5049 call 0x00015A90
        }
        c.edx = R32(c.esp + 0x14u);  // 005D504E mov edx, [esp+0x14]
        Push(c, c.ebx);  // 005D5052 push ebx
        Push(c, c.ebx);  // 005D5053 push ebx
        c.eax = c.edx + c.esi * 4;  // 005D5054 lea eax, [edx+esi*4]
        c.eax = R32(c.eax);  // 005D5057 mov eax, [eax]
        Push(c, c.ebx);  // 005D5059 push ebx
        c.ecx = c.esp + 0x18u;  // 005D505A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005D505E push ecx
        Push(c, c.eax);  // 005D505F push eax
        CallAt(c, R32(0x9221DCu), 0x005D5066);  // 005D5060 call [0x009221DC]
        c.ecx = c.esp + 0x20u;  // 005D5066 lea ecx, [esp+0x20]
        goto loc_005D50B2;  // 005D506A jmp 0x005D50B2
    }
    Push(c, 0x80A530u);  // 005D506C push 0x80A530
    c.ecx = c.esp + 0x14u;  // 005D5071 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D507A);  // 005D5075 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 005D507E mov byte ptr [esp+0x28], 0x03
    if (ua >= ub) {  // 005D5083 jb 0x005D5096
        c.eax = c.esi + 0x4u;  // 005D5085 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005D5088 push eax
        c.ecx = c.esi + 0x1u;  // 005D5089 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005D508C push ecx
        c.ecx = c.esp + 0x1Cu;  // 005D508D lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D5096);  // 005D5091 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 005D5096 mov edx, [esp+0x14]
    Push(c, c.ebx);  // 005D509A push ebx
    Push(c, c.ebx);  // 005D509B push ebx
    c.eax = c.edx + c.esi * 4;  // 005D509C lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005D509F mov eax, [eax]
    Push(c, c.ebx);  // 005D50A1 push ebx
    c.ecx = c.esp + 0x1Cu;  // 005D50A2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005D50A6 push ecx
    Push(c, c.eax);  // 005D50A7 push eax
    CallAt(c, R32(0x9221DCu), 0x005D50AE);  // 005D50A8 call [0x009221DC]
    c.ecx = c.esp + 0x24u;  // 005D50AE lea ecx, [esp+0x24]
loc_005D50B2:
    c.esp = c.esp + 0x14u;  // 005D50B2 add esp, 0x14
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005D50B5 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005D50BE);  // 005D50B9 call 0x0011D640
    Push(c, 0x3FC00000u);  // 005D50BE push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x005D50C9);  // 005D50C3 call [0x00922230]
    FstpF(c, c.esp);  // 005D50C9 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005D50D1);  // 005D50CC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D50D1 add esp, 0x04
    goto loc_005D5002;  // 005D50D4 jmp 0x005D5002
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(005D0C80) { decomp::exact::BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D0C80(ctx); }
DECOMP_FUNC(005D4F70) { decomp::exact::BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D4F70(ctx); }
