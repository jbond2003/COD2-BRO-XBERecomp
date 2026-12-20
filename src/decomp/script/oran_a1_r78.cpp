// script / ORAN mission section, agent 1 round 78: oran level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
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

// BroLvl_oran_DownedStuka_Wait_46C900 (0046C900): the texts downed_stuka, fire_trail_stuka_l2, Oran_Stuka_Die, downed_stuka_fx, plane_explode_ground_a, Oran_Stuka_Crash, Vehicle_Explode; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitTill, Scr_WaitFrames; the script interface's 0x9221C4, 0x9221DC; an SEH frame
void BroLvl_oran_DownedStuka_Wait_46C900(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046C900 push 0xFFFFFFFF
    Push(c, 0x33F6A7u);  // 0046C902 push 0x33F6A7
    c.eax = R32(c.fs_base);  // 0046C907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046C90D push eax
    W32(c.fs_base, c.esp);  // 0046C90E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0046C915 sub esp, 0x08
    Push(c, c.ebx);  // 0046C918 push ebx
    Push(c, c.esi);  // 0046C919 push esi
    Push(c, c.edi);  // 0046C91A push edi
    Push(c, 0x7F91F8u);  // 0046C91B push 0x7F91F8
    c.ecx = c.esp + 0x10u;  // 0046C920 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046C929);  // 0046C924 call 0x0011EB50
    Push(c, 0x0u);  // 0046C929 push 0x00
    Push(c, 0x0u);  // 0046C92B push 0x00
    Push(c, 0x0u);  // 0046C92D push 0x00
    c.eax = c.esp + 0x18u;  // 0046C92F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0046C933 push 0xD786B4C
    Push(c, c.eax);  // 0046C938 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0046C939 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046C947);  // 0046C941 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0046C947 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0046C94A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046C94D lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0046C951 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 0046C953 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0046C95C);  // 0046C957 call 0x0011D640
    Push(c, 0x7F8DD8u);  // 0046C95C push 0x7F8DD8
    c.ecx = c.esp + 0x10u;  // 0046C961 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046C96A);  // 0046C965 call 0x0011EB50
    Push(c, 0x0u);  // 0046C96A push 0x00
    Push(c, 0x0u);  // 0046C96C push 0x00
    Push(c, 0x0u);  // 0046C96E push 0x00
    c.ecx = c.esp + 0x18u;  // 0046C970 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0046C974 push ecx
    Push(c, c.esi);  // 0046C975 push esi
    W32(c.esp + 0x30u, 0x1u);  // 0046C976 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x0046C984);  // 0046C97E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046C984 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046C987 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0046C98B mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0046C994);  // 0046C98F call 0x0011D640
    Push(c, 0x40000000u);  // 0046C994 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0046C99E);  // 0046C999 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0046C99E add esp, 0x04
    Push(c, 0x7F91E8u);  // 0046C9A1 push 0x7F91E8
    c.ecx = c.esp + 0x10u;  // 0046C9A6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046C9AF);  // 0046C9AA call 0x0011EB50
    Push(c, 0x0u);  // 0046C9AF push 0x00
    Push(c, 0x0u);  // 0046C9B1 push 0x00
    Push(c, 0x0u);  // 0046C9B3 push 0x00
    c.edx = c.esp + 0x18u;  // 0046C9B5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0046C9B9 push edx
    Push(c, c.esi);  // 0046C9BA push esi
    W32(c.esp + 0x30u, 0x2u);  // 0046C9BB mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221DCu), 0x0046C9C9);  // 0046C9C3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046C9C9 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046C9CC lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0046C9D0 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0046C9D9);  // 0046C9D4 call 0x0011D640
    Push(c, 0x7F91D8u);  // 0046C9D9 push 0x7F91D8
    c.ecx = c.esp + 0x10u;  // 0046C9DE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046C9E7);  // 0046C9E2 call 0x0011EB50
    Push(c, 0x0u);  // 0046C9E7 push 0x00
    Push(c, 0x0u);  // 0046C9E9 push 0x00
    Push(c, 0x0u);  // 0046C9EB push 0x00
    c.eax = c.esp + 0x18u;  // 0046C9ED lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0046C9F1 push 0xD786B4C
    Push(c, c.eax);  // 0046C9F6 push eax
    W32(c.esp + 0x30u, 0x3u);  // 0046C9F7 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221C4u), 0x0046CA05);  // 0046C9FF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046CA05 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046CA08 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0046CA0C mov edi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 0046CA0E mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0046CA17);  // 0046CA12 call 0x0011D640
    c.eax = 0xE63828Eu;  // 0046CA17 mov eax, 0xE63828E
    Push(c, c.eax);  // 0046CA1C push eax
    Push(c, c.ecx);  // 0046CA1D push ecx
    c.eax = c.esp;  // 0046CA1E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0046CA20 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0046CA24 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046CA2B);  // 0046CA26 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046CA2B add esp, 0x08
    Push(c, 0x7F5DF4u);  // 0046CA2E push 0x7F5DF4
    c.ecx = c.esp + 0x10u;  // 0046CA33 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046CA3C);  // 0046CA37 call 0x0011EB50
    Push(c, 0x0u);  // 0046CA3C push 0x00
    Push(c, 0x0u);  // 0046CA3E push 0x00
    Push(c, 0x0u);  // 0046CA40 push 0x00
    c.ecx = c.esp + 0x18u;  // 0046CA42 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0046CA46 push ecx
    Push(c, c.edi);  // 0046CA47 push edi
    W32(c.esp + 0x30u, 0x4u);  // 0046CA48 mov dword ptr [esp+0x30], 0x04
    CallAt(c, R32(0x9221DCu), 0x0046CA56);  // 0046CA50 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046CA56 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046CA59 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0046CA5D mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0046CA66);  // 0046CA61 call 0x0011D640
    Push(c, 0x0u);  // 0046CA66 push 0x00
    CallAt(c, 0x0011E540, 0x0046CA6D);  // 0046CA68 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0046CA6D add esp, 0x04
    Push(c, 0x7F91C4u);  // 0046CA70 push 0x7F91C4
    c.ecx = c.esp + 0x10u;  // 0046CA75 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046CA7E);  // 0046CA79 call 0x0011EB50
    Push(c, 0x0u);  // 0046CA7E push 0x00
    Push(c, 0x0u);  // 0046CA80 push 0x00
    Push(c, 0x0u);  // 0046CA82 push 0x00
    c.edx = c.esp + 0x18u;  // 0046CA84 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0046CA88 push edx
    Push(c, c.edi);  // 0046CA89 push edi
    W32(c.esp + 0x30u, 0x5u);  // 0046CA8A mov dword ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9221DCu), 0x0046CA98);  // 0046CA92 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046CA98 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046CA9B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0046CA9F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0046CAA8);  // 0046CAA3 call 0x0011D640
    Push(c, 0x0u);  // 0046CAA8 push 0x00
    CallAt(c, 0x0011E540, 0x0046CAAF);  // 0046CAAA call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0046CAAF add esp, 0x04
    Push(c, 0x7F8DECu);  // 0046CAB2 push 0x7F8DEC
    c.ecx = c.esp + 0x14u;  // 0046CAB7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046CAC0);  // 0046CABB call 0x0011EB50
    Push(c, 0x0u);  // 0046CAC0 push 0x00
    Push(c, 0x0u);  // 0046CAC2 push 0x00
    Push(c, 0x0u);  // 0046CAC4 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0046CAC6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0046CACA push eax
    Push(c, c.edi);  // 0046CACB push edi
    W32(c.esp + 0x30u, 0x6u);  // 0046CACC mov dword ptr [esp+0x30], 0x06
    CallAt(c, R32(0x9221DCu), 0x0046CADA);  // 0046CAD4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046CADA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046CADD lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebx);  // 0046CAE1 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0046CAEA);  // 0046CAE5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0046CAEA mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0046CAEE pop edi
    c.esi = Pop(c);  // 0046CAEF pop esi
    W32(c.fs_base, c.ecx);  // 0046CAF0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0046CAF7 pop ebx
    c.esp = c.esp + 0x14u;  // 0046CAF8 add esp, 0x14
    return Ret(c);  // 0046CAFB ret
}

// BroLvl_oran_WaitFramesLoop_473D00 (00473D00): the texts flak_gunner_guy_; calls Scr_WaitFrames, ScrString_AppendInt, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922214, 0x922210; a loop; an SEH frame
void BroLvl_oran_WaitFramesLoop_473D00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00473D00 push 0xFFFFFFFF
    Push(c, 0x33FF6Cu);  // 00473D02 push 0x33FF6C
    c.eax = R32(c.fs_base);  // 00473D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00473D0D push eax
    W32(c.fs_base, c.esp);  // 00473D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00473D15 sub esp, 0x10
    Push(c, c.ebx);  // 00473D18 push ebx
    Push(c, c.ebp);  // 00473D19 push ebp
    Push(c, c.esi);  // 00473D1A push esi
    c.esi = 0u;  // 00473D1B xor esi, esi
    Push(c, c.edi);  // 00473D1D push edi
    W32(c.esp + 0x14u, c.esi);  // 00473D1E mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 00473D22 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 00473D26 mov [esp+0x1C], esi
    c.ebx = R32(c.esp + 0x34u);  // 00473D2A mov ebx, [esp+0x34]
    W32(c.esp + 0x28u, c.esi);  // 00473D2E mov [esp+0x28], esi
    c.ebp = 0xD786B4Cu;  // 00473D32 mov ebp, 0xD786B4C
loc_00473D37:
    Push(c, c.esi);  // 00473D37 push esi
    CallAt(c, 0x0011E540, 0x00473D3D);  // 00473D38 call 0x0011E540
    Push(c, c.ebx);  // 00473D3D push ebx
    c.eax = c.esp + 0x18u;  // 00473D3E lea eax, [esp+0x18]
    Push(c, 0x7F9AC0u);  // 00473D42 push 0x7F9AC0
    Push(c, c.eax);  // 00473D47 push eax
    CallAt(c, 0x0011A7D0, 0x00473D4D);  // 00473D48 call 0x0011A7D0
    Push(c, c.esi);  // 00473D4D push esi
    c.ecx = c.esp + 0x28u;  // 00473D4E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00473D52 push ecx
    Push(c, c.ebp);  // 00473D53 push ebp
    Push(c, c.eax);  // 00473D54 push eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00473D55 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x00473D5F);  // 00473D5A call 0x0011F5D0
    c.esp = c.esp + 0x20u;  // 00473D5F add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 00473D62 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00473D66 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00473D70);  // 00473D6B call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 00473D70 mov eax, [esp+0x1C]
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_00473D37;  // 00473D76 jle 0x00473D37
    c.ecx = 0u;  // 00473D78 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00473D7C setnle cl
    if (c.ecx == c.esi) goto loc_00473D37;  // 00473D81 jz 0x00473D37
    c.edi = 0x1u;  // 00473D83 mov edi, 0x01
    ua = c.esi; ub = c.eax;  // 00473D88 cmp esi, eax
loc_00473D8A:
    if (ua >= ub) goto loc_00473D95;  // 00473D8A jnb 0x00473D95 (the flags of the cmp or test before each way in)
    c.edx = R32(c.esp + 0x14u);  // 00473D8C mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 00473D90 lea eax, [edx+esi*4]
    goto loc_00473DAA;  // 00473D93 jmp 0x00473DAA
loc_00473D95:
    c.eax = c.edi + 0x3u;  // 00473D95 lea eax, [edi+0x03]
    Push(c, c.eax);  // 00473D98 push eax
    Push(c, c.edi);  // 00473D99 push edi
    c.ecx = c.esp + 0x1Cu;  // 00473D9A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00473DA3);  // 00473D9E call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00473DA3 mov ecx, [esp+0x14]
    c.eax = c.ecx + c.esi * 4;  // 00473DA7 lea eax, [ecx+esi*4]
loc_00473DAA:
    c.edx = R32(c.eax);  // 00473DAA mov edx, [eax]
    Push(c, c.edx);  // 00473DAC push edx
    CallAt(c, R32(0x922214u), 0x00473DB3);  // 00473DAD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473DB3 add esp, 0x04
    if (c.eax == 0) goto loc_00473DEE;  // 00473DB8 jz 0x00473DEE
    if (c.esi < R32(c.esp + 0x1Cu)) {  // 00473DBE jnb 0x00473DC9
        c.eax = R32(c.esp + 0x14u);  // 00473DC0 mov eax, [esp+0x14]
        c.eax = c.eax + c.esi * 4;  // 00473DC4 lea eax, [eax+esi*4]
        goto loc_00473DDE;  // 00473DC7 jmp 0x00473DDE
    }
    c.ecx = c.edi + 0x3u;  // 00473DC9 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00473DCC push ecx
    Push(c, c.edi);  // 00473DCD push edi
    c.ecx = c.esp + 0x1Cu;  // 00473DCE lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00473DD7);  // 00473DD2 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00473DD7 mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 00473DDB lea eax, [edx+esi*4]
loc_00473DDE:
    c.eax = R32(c.eax);  // 00473DDE mov eax, [eax]
    Push(c, c.eax);  // 00473DE0 push eax
    CallAt(c, R32(0x922210u), 0x00473DE7);  // 00473DE1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00473DE7 add esp, 0x04
    if (c.eax != 0) goto loc_00473DFF;  // 00473DEC jnz 0x00473DFF
loc_00473DEE:
    c.eax = R32(c.esp + 0x1Cu);  // 00473DEE mov eax, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00473DF2 inc esi
    c.edi = c.edi + 1u;  // 00473DF3 inc edi
    ua = c.esi; ub = c.eax;  // 00473DF4 cmp esi, eax
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00473D8A;  // 00473DF6 jl 0x00473D8A
    c.esi = 0u;  // 00473DF8 xor esi, esi
    goto loc_00473D37;  // 00473DFA jmp 0x00473D37
loc_00473DFF:
    if (c.esi >= R32(c.esp + 0x1Cu)) {  // 00473E03 jb 0x00473E16
        c.eax = c.esi + 0x4u;  // 00473E05 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00473E08 push eax
        c.ecx = c.esi + 0x1u;  // 00473E09 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00473E0C push ecx
        c.ecx = c.esp + 0x1Cu;  // 00473E0D lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x00473E16);  // 00473E11 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x14u);  // 00473E16 mov eax, [esp+0x14]
    ua = c.eax;
    c.edx = R32(c.eax + c.esi * 4);  // 00473E1C mov edx, [eax+esi*4]
    c.ecx = c.eax + c.esi * 4;  // 00473E1F lea ecx, [eax+esi*4]
    c.esi = R32(c.esp + 0x30u);  // 00473E22 mov esi, [esp+0x30]
    W32(c.esi, c.edx);  // 00473E26 mov [esi], edx
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00473E28 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 00473E30 jz 0x00473E3B
        Push(c, c.eax);  // 00473E32 push eax
        CallAt(c, 0x002F5E10, 0x00473E38);  // 00473E33 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00473E38 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00473E3B mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00473E3F pop edi
    c.eax = c.esi;  // 00473E40 mov eax, esi
    c.esi = Pop(c);  // 00473E42 pop esi
    c.ebp = Pop(c);  // 00473E43 pop ebp
    c.ebx = Pop(c);  // 00473E44 pop ebx
    W32(c.fs_base, c.ecx);  // 00473E45 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00473E4C add esp, 0x1C
    return Ret(c);  // 00473E4F ret
}

// BroLvl_oran_WaitLoop_475BD0 (00475BD0): the texts ORAN_EVENT6_MISSIONFAILED; calls BroLvl_oran_CallOnFlakvierlings, BroLvl_oran_SpitfireLanding, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92248C, 0x922A58, 0x922A60, 0x922A48, 0x922A50, 0x922A70, 0x922364, 0x9228F0, 0x92291C, 0x922438, 0x9221A4; a loop; an SEH frame
void BroLvl_oran_WaitLoop_475BD0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00475BD0 push 0xFFFFFFFF
    Push(c, 0x340198u);  // 00475BD2 push 0x340198
    c.eax = R32(c.fs_base);  // 00475BD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00475BDD push eax
    W32(c.fs_base, c.esp);  // 00475BDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00475BE5 sub esp, 0x10
    Push(c, c.ebx);  // 00475BE8 push ebx
    c.eax = c.esp + 0x10u;  // 00475BE9 lea eax, [esp+0x10]
    Push(c, c.esi);  // 00475BED push esi
    Push(c, c.eax);  // 00475BEE push eax
    CallAt(c, R32(0x92248Cu), 0x00475BF5);  // 00475BEF call [0x0092248C]
    c.eax = R32(c.eax);  // 00475BF5 mov eax, [eax]
    Push(c, 0x1u);  // 00475BF7 push 0x01
    Push(c, c.eax);  // 00475BF9 push eax
    W32(c.esp + 0x18u, c.eax);  // 00475BFA mov [esp+0x18], eax
    CallAt(c, R32(0x922A58u), 0x00475C04);  // 00475BFE call [0x00922A58]
    c.ecx = R32(c.esp + 0x18u);  // 00475C04 mov ecx, [esp+0x18]
    Push(c, 0x1u);  // 00475C08 push 0x01
    Push(c, c.ecx);  // 00475C0A push ecx
    CallAt(c, R32(0x922A60u), 0x00475C11);  // 00475C0B call [0x00922A60]
    c.edx = R32(c.esp + 0x20u);  // 00475C11 mov edx, [esp+0x20]
    Push(c, 0x140u);  // 00475C15 push 0x140
    Push(c, c.edx);  // 00475C1A push edx
    CallAt(c, R32(0x922A48u), 0x00475C21);  // 00475C1B call [0x00922A48]
    c.eax = R32(c.esp + 0x28u);  // 00475C21 mov eax, [esp+0x28]
    Push(c, 0x190u);  // 00475C25 push 0x190
    Push(c, c.eax);  // 00475C2A push eax
    CallAt(c, R32(0x922A50u), 0x00475C31);  // 00475C2B call [0x00922A50]
    c.ecx = R32(c.esp + 0x30u);  // 00475C31 mov ecx, [esp+0x30]
    Push(c, 0x40000000u);  // 00475C35 push 0x40000000
    Push(c, c.ecx);  // 00475C3A push ecx
    CallAt(c, R32(0x922A70u), 0x00475C41);  // 00475C3B call [0x00922A70]
    c.eax = R32(0x8C623Cu);  // 00475C41 mov eax, [0x008C623C]
    c.esp = c.esp + 0x2Cu;  // 00475C46 add esp, 0x2C
    SetLow8(c.ebx, 0u);  // 00475C49 xor bl, bl
    ua = c.eax;
    c.esi = c.eax;  // 00475C4D mov esi, eax
    W32(c.esp + 0x10u, c.esi);  // 00475C4F mov [esp+0x10], esi
    if (int32_t(ua) < 0) goto loc_00475D11;  // 00475C53 jl 0x00475D11
    c.esp = c.esp;  // 00475C59 lea esp, [esp]
loc_00475C60:
    c.edx = c.esp + 0xBu;  // 00475C60 lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00475C64 push edx
    CallAt(c, 0x0046B820, 0x00475C6A);  // 00475C65 call 0x0046B820
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00475C6A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00475C6C add esp, 0x04
    if ((c.ecx & 0xFF) != 0x1u) goto loc_00475CA9;  // 00475C72 jnz 0x00475CA9
    c.eax = R32(0x921D04u);  // 00475C74 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00475C7B jz 0x00475C82
        c.eax = c.eax + 0x4u;  // 00475C7D add eax, 0x04
        goto loc_00475C84;  // 00475C80 jmp 0x00475C84
    }
    c.eax = 0u;  // 00475C82 xor eax, eax
loc_00475C84:
    c.eax = R32(c.eax);  // 00475C84 mov eax, [eax]
    Push(c, c.ecx);  // 00475C86 push ecx
    c.ecx = c.esp;  // 00475C87 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00475C89 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 00475C8D mov [ecx], eax
    CallAt(c, 0x004714D0, 0x00475C94);  // 00475C8F call 0x004714D0
    c.eax = R32(0x921D04u);  // 00475C94 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8C4u);  // 00475C99 mov ecx, [eax+0x8C4]
    c.esp = c.esp + 0x4u;  // 00475C9F add esp, 0x04
    c.ecx = c.ecx + 1u;  // 00475CA2 inc ecx
    W32(c.eax + 0x8C4u, c.ecx);  // 00475CA3 mov [eax+0x8C4], ecx
loc_00475CA9:
    c.ecx = R32(0x921D04u);  // 00475CA9 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x8C4u);  // 00475CAF mov eax, [ecx+0x8C4]
    if (int32_t(c.eax) >= int32_t(R32(0x8C6224u))) goto loc_00475D6F;  // 00475CBB jnl 0x00475D6F
    c.eax = 0u;  // 00475CC1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x3Cu)) ? 1u : 0u);  // 00475CC6 setl al
    if (c.eax == 0) goto loc_00475CE1;  // 00475CCB jz 0x00475CE1
    if ((c.ebx & 0xFF) != 0) goto loc_00475CE1;  // 00475CCF jnz 0x00475CE1
    Push(c, 0x9EFF007Fu);  // 00475CD1 push 0x9EFF007F
    CallAt(c, R32(0x922364u), 0x00475CDC);  // 00475CD6 call [0x00922364]
    c.esp = c.esp + 0x4u;  // 00475CDC add esp, 0x04
    SetLow8(c.ebx, 0x1u);  // 00475CDF mov bl, 0x01
loc_00475CE1:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00475CE1 fild [esp+0x10]
    c.eax = c.esp + 0xCu;  // 00475CE5 lea eax, [esp+0x0C]
    FstpF(c, c.esp + 0x14u);  // 00475CE9 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 00475CED mov edx, [esp+0x14]
    Push(c, c.edx);  // 00475CF1 push edx
    Push(c, c.eax);  // 00475CF2 push eax
    CallAt(c, R32(0x9228F0u), 0x00475CF9);  // 00475CF3 call [0x009228F0]
    Push(c, 0x3F800000u);  // 00475CF9 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00475D03);  // 00475CFE call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00475D03 add esp, 0x0C
    c.esi = c.esi - 1u;  // 00475D06 dec esi
    ua = c.esi;
    W32(c.esp + 0x10u, c.esi);  // 00475D07 mov [esp+0x10], esi
    if (int32_t(ua) >= 0) goto loc_00475C60;  // 00475D0B jns 0x00475C60
loc_00475D11:
    c.eax = c.esp + 0xCu;  // 00475D11 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00475D15 push eax
    CallAt(c, R32(0x92291Cu), 0x00475D1C);  // 00475D16 call [0x0092291C]
    Push(c, 0x40000000u);  // 00475D1C push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00475D26);  // 00475D21 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00475D26 add esp, 0x08
    Push(c, 0x7F9B1Cu);  // 00475D29 push 0x7F9B1C
    c.ecx = c.esp + 0x14u;  // 00475D2E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00475D37);  // 00475D32 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00475D37 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00475D3B push ecx
    W32(c.esp + 0x24u, 0x0u);  // 00475D3C mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x922438u), 0x00475D4A);  // 00475D44 call [0x00922438]
    c.esp = c.esp + 0x4u;  // 00475D4A add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00475D4D lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00475D51 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00475D5E);  // 00475D59 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00475D5E mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 00475D62 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00475D69 pop esi
    c.ebx = Pop(c);  // 00475D6A pop ebx
    c.esp = c.esp + 0x1Cu;  // 00475D6B add esp, 0x1C
    return Ret(c);  // 00475D6E ret
loc_00475D6F:
    c.ecx = c.esp + 0xCu;  // 00475D6F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00475D73 push ecx
    CallAt(c, R32(0x92291Cu), 0x00475D7A);  // 00475D74 call [0x0092291C]
    c.eax = R32(0x921D04u);  // 00475D7A mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00475D7F add esp, 0x04
    if (c.eax != 0) {  // 00475D84 jz 0x00475D8B
        c.eax = c.eax + 0x4u;  // 00475D86 add eax, 0x04
        goto loc_00475D8D;  // 00475D89 jmp 0x00475D8D
    }
    c.eax = 0u;  // 00475D8B xor eax, eax
loc_00475D8D:
    c.edx = R32(c.eax);  // 00475D8D mov edx, [eax]
    Push(c, 0xE8021F8u);  // 00475D8F push 0xE8021F8
    Push(c, c.edx);  // 00475D94 push edx
    CallAt(c, R32(0x9221A4u), 0x00475D9B);  // 00475D95 call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 00475D9B mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00475D9F add esp, 0x08
    c.esi = Pop(c);  // 00475DA2 pop esi
    W32(c.fs_base, c.ecx);  // 00475DA3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00475DAA pop ebx
    c.esp = c.esp + 0x1Cu;  // 00475DAB add esp, 0x1C
    return Ret(c);  // 00475DAE ret
}

// BroLvl_oran_Event3CoverLines_WaitTill_478130 (00478130): the texts ORA_E03L24_BLO_ISaidCover, ORA_E03LAC_RED_WhattheHel, ORA_E03L23_BLO_AlmostOpen; calls Scr_WaitTill, Scr_Wait, ScriptString_FromText, BroLvl_oran_Call, DynArray_Resize, BroLvl_oran_Call_474FA0; the script interface's 0x922210; an SEH frame
void BroLvl_oran_Event3CoverLines_WaitTill_478130(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00478130 push 0xFFFFFFFF
    Push(c, 0x3403EAu);  // 00478132 push 0x3403EA
    c.eax = R32(c.fs_base);  // 00478137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047813D push eax
    W32(c.fs_base, c.esp);  // 0047813E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00478145 push ecx
    c.eax = R32(0x921D04u);  // 00478146 mov eax, [0x00921D04]
    ua = c.eax;
    Push(c, c.esi);  // 0047814D push esi
    if (ua != 0) {  // 0047814E jz 0x00478155
        c.ecx = c.eax + 0x4u;  // 00478150 lea ecx, [eax+0x04]
        goto loc_00478157;  // 00478153 jmp 0x00478157
    }
    c.ecx = 0u;  // 00478155 xor ecx, ecx
loc_00478157:
    c.eax = 0x8087B391u;  // 00478157 mov eax, 0x8087B391
    Push(c, c.eax);  // 0047815C push eax
    Push(c, c.ecx);  // 0047815D push ecx
    c.ecx = R32(c.ecx);  // 0047815E mov ecx, [ecx]
    c.eax = c.esp;  // 00478160 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00478162 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00478166 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0047816D);  // 00478168 call 0x0011E570
    Push(c, 0x3FE00000u);  // 0047816D push 0x3FE00000
    CallAt(c, 0x0011E4F0, 0x00478177);  // 00478172 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00478177 add esp, 0x08
    c.ecx = c.esp;  // 0047817A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0047817C mov [esp+0x08], esp
    Push(c, 0x7F9E54u);  // 00478180 push 0x7F9E54
    CallAt(c, 0x0011EB50, 0x0047818A);  // 00478185 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0047818A mov edx, [0x00921D04]
    Push(c, c.ecx);  // 00478190 push ecx
    c.ecx = R32(c.edx + 0x850u);  // 00478191 mov ecx, [edx+0x850]
    c.eax = c.esp;  // 00478197 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00478199 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0047819D mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x004781A4);  // 0047819F call 0x00470FE0
    Push(c, 0x3F800000u);  // 004781A4 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004781AE);  // 004781A9 call 0x0011E4F0
    c.esi = R32(0x921D04u);  // 004781AE mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004781B4 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004781BA add esi, 0x8C8
    c.esp = c.esp + 0xCu;  // 004781C0 add esp, 0x0C
    if (c.eax <= 0x2u) {  // 004781C6 jnbe 0x004781D3
        Push(c, 0x6u);  // 004781C8 push 0x06
        Push(c, 0x3u);  // 004781CA push 0x03
        c.ecx = c.esi;  // 004781CC mov ecx, esi
        CallAt(c, 0x00015A90, 0x004781D3);  // 004781CE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004781D3 mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 004781D5 add esi, 0x08
    c.esi = R32(c.esi);  // 004781D8 mov esi, [esi]
    Push(c, c.esi);  // 004781DA push esi
    CallAt(c, R32(0x922210u), 0x004781E1);  // 004781DB call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004781E1 add esp, 0x04
    if (c.eax != 0) {  // 004781E6 jz 0x00478232
        Push(c, c.ecx);  // 004781E8 push ecx
        c.ecx = c.esp;  // 004781E9 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 004781EB mov [esp+0x08], esp
        Push(c, 0x7F9E38u);  // 004781EF push 0x7F9E38
        CallAt(c, 0x0011EB50, 0x004781F9);  // 004781F4 call 0x0011EB50
        c.esi = R32(0x921D04u);  // 004781F9 mov esi, [0x00921D04]
        c.eax = R32(c.esi + 0x8D0u);  // 004781FF mov eax, [esi+0x8D0]
        c.esi = c.esi + 0x8C8u;  // 00478205 add esi, 0x8C8
        ua = c.eax; ub = 0x2u;
        W32(c.esp + 0x14u, 0x0u);  // 0047820E mov dword ptr [esp+0x14], 0x00
        if (ua <= ub) {  // 00478216 jnbe 0x00478223
            Push(c, 0x6u);  // 00478218 push 0x06
            Push(c, 0x3u);  // 0047821A push 0x03
            c.ecx = c.esi;  // 0047821C mov ecx, esi
            CallAt(c, 0x00015A90, 0x00478223);  // 0047821E call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00478223 mov eax, [esi]
        c.edx = R32(c.eax + 0x8u);  // 00478225 mov edx, [eax+0x08]
        c.eax = c.eax + 0x8u;  // 00478228 add eax, 0x08
        Push(c, c.ecx);  // 0047822B push ecx
        c.ecx = c.esp;  // 0047822C mov ecx, esp
        W32(c.ecx, c.edx);  // 0047822E mov [ecx], edx
        goto loc_004782B0;  // 00478230 jmp 0x004782B0
    }
    c.esi = R32(0x921D04u);  // 00478232 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00478238 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0047823E add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 00478247 jnbe 0x00478254
        Push(c, 0x7u);  // 00478249 push 0x07
        Push(c, 0x4u);  // 0047824B push 0x04
        c.ecx = c.esi;  // 0047824D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00478254);  // 0047824F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00478254 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00478256 add eax, 0x0C
    c.eax = R32(c.eax);  // 00478259 mov eax, [eax]
    Push(c, c.eax);  // 0047825B push eax
    CallAt(c, R32(0x922210u), 0x00478262);  // 0047825C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00478262 add esp, 0x04
    if (c.eax == 0) goto loc_004782C4;  // 00478267 jz 0x004782C4
    Push(c, c.ecx);  // 00478269 push ecx
    c.ecx = c.esp;  // 0047826A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0047826C mov [esp+0x08], esp
    Push(c, 0x7F9E38u);  // 00478270 push 0x7F9E38
    CallAt(c, 0x0011EB50, 0x0047827A);  // 00478275 call 0x0011EB50
    c.esi = R32(0x921D04u);  // 0047827A mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00478280 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00478286 add esi, 0x8C8
    ua = c.eax; ub = 0x3u;
    W32(c.esp + 0x14u, 0x1u);  // 0047828F mov dword ptr [esp+0x14], 0x01
    if (ua <= ub) {  // 00478297 jnbe 0x004782A4
        Push(c, 0x7u);  // 00478299 push 0x07
        Push(c, 0x4u);  // 0047829B push 0x04
        c.ecx = c.esi;  // 0047829D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004782A4);  // 0047829F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004782A4 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004782A6 add eax, 0x0C
    c.eax = R32(c.eax);  // 004782A9 mov eax, [eax]
    Push(c, c.ecx);  // 004782AB push ecx
    c.ecx = c.esp;  // 004782AC mov ecx, esp
    W32(c.ecx, c.eax);  // 004782AE mov [ecx], eax
loc_004782B0:
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004782B0 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(c.esp + 0xCu, c.esp);  // 004782B8 mov [esp+0x0C], esp
    CallAt(c, 0x00474FA0, 0x004782C1);  // 004782BC call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 004782C1 add esp, 0x08
loc_004782C4:
    Push(c, 0x3FC00000u);  // 004782C4 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004782CE);  // 004782C9 call 0x0011E4F0
    c.ecx = c.esp;  // 004782CE mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004782D0 mov [esp+0x08], esp
    Push(c, 0x7F9E1Cu);  // 004782D4 push 0x7F9E1C
    CallAt(c, 0x0011EB50, 0x004782DE);  // 004782D9 call 0x0011EB50
    Push(c, c.ecx);  // 004782DE push ecx
    c.ecx = R32(0x921D04u);  // 004782DF mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 004782E5 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 004782EB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004782ED mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004782F1 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x004782F8);  // 004782F3 call 0x00474FA0
    c.ecx = R32(c.esp + 0x10u);  // 004782F8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 004782FC add esp, 0x08
    W32(c.fs_base, c.ecx);  // 004782FF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00478306 pop esi
    c.esp = c.esp + 0x10u;  // 00478307 add esp, 0x10
    return Ret(c);  // 0047830A ret
}

// BroLvl_oran_Event4Hangar3Crash_WaitTill_478CC0 (00478CC0): the texts sound_event4_hanger3_crash_event, trigger_event4_hanger3_crash_event, Hangar_Crash, ORA_E04L06_BLO_OhThatDont, ORA_E04LAE_RED_Hopethatwa, ORA_E04LAG_BLO_Soundslike; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait, BroLvl_oran_Call_474FA0; the script interface's 0x9221C4, 0x9221DC, 0x922928, 0x92216C; an SEH frame
void BroLvl_oran_Event4Hangar3Crash_WaitTill_478CC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00478CC0 push 0xFFFFFFFF
    Push(c, 0x3404A8u);  // 00478CC2 push 0x3404A8
    c.eax = R32(c.fs_base);  // 00478CC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00478CCD push eax
    W32(c.fs_base, c.esp);  // 00478CCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00478CD5 sub esp, 0x08
    Push(c, c.esi);  // 00478CD8 push esi
    Push(c, c.edi);  // 00478CD9 push edi
    Push(c, 0x7FA020u);  // 00478CDA push 0x7FA020
    c.ecx = c.esp + 0xCu;  // 00478CDF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00478CE8);  // 00478CE3 call 0x0011EB50
    Push(c, 0x0u);  // 00478CE8 push 0x00
    Push(c, 0x0u);  // 00478CEA push 0x00
    Push(c, 0x0u);  // 00478CEC push 0x00
    c.eax = c.esp + 0x14u;  // 00478CEE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00478CF2 push 0xD786B4C
    Push(c, c.eax);  // 00478CF7 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00478CF8 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00478D06);  // 00478D00 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00478D06 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00478D09 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00478D0D mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00478D0F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00478D1C);  // 00478D17 call 0x0011D640
    Push(c, 0x7F9FFCu);  // 00478D1C push 0x7F9FFC
    c.ecx = c.esp + 0xCu;  // 00478D21 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00478D2A);  // 00478D25 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00478D2A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00478D2F push eax
    Push(c, c.ecx);  // 00478D30 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00478D31 mov [esp+0x14], esp
    c.edi = c.esp;  // 00478D35 mov edi, esp
    Push(c, 0x0u);  // 00478D37 push 0x00
    Push(c, 0x0u);  // 00478D39 push 0x00
    Push(c, 0x0u);  // 00478D3B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00478D3D lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00478D41 push 0xD786B4C
    Push(c, c.ecx);  // 00478D46 push ecx
    W32(c.esp + 0x34u, 0x1u);  // 00478D47 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x00478D55);  // 00478D4F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00478D55 add esp, 0x14
    W32(c.edi, c.eax);  // 00478D58 mov [edi], eax
    CallAt(c, 0x0011E570, 0x00478D5F);  // 00478D5A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00478D5F add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00478D62 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00478D66 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00478D73);  // 00478D6E call 0x0011D640
    Push(c, 0x7F9FECu);  // 00478D73 push 0x7F9FEC
    c.ecx = c.esp + 0xCu;  // 00478D78 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00478D81);  // 00478D7C call 0x0011EB50
    Push(c, 0x0u);  // 00478D81 push 0x00
    Push(c, 0x0u);  // 00478D83 push 0x00
    Push(c, 0x0u);  // 00478D85 push 0x00
    c.edx = c.esp + 0x14u;  // 00478D87 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00478D8B push edx
    Push(c, c.esi);  // 00478D8C push esi
    W32(c.esp + 0x2Cu, 0x2u);  // 00478D8D mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221DCu), 0x00478D9B);  // 00478D95 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00478D9B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00478D9E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00478DA2 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00478DAF);  // 00478DAA call 0x0011D640
    Push(c, 0xCu);  // 00478DAF push 0x0C
    CallAt(c, R32(0x922928u), 0x00478DB7);  // 00478DB1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00478DB7 add esp, 0x04
    if (c.eax != 0) {  // 00478DBC jz 0x00478DD0
        W32(c.eax, 0x7F5BA0u);  // 00478DBE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46D880u);  // 00478DC4 mov dword ptr [eax+0x04], 0x46D880
        W32(c.eax + 0x8u, c.esi);  // 00478DCB mov [eax+0x08], esi
        goto loc_00478DD2;  // 00478DCE jmp 0x00478DD2
    }
    c.eax = 0u;  // 00478DD0 xor eax, eax
loc_00478DD2:
    Push(c, 0x0u);  // 00478DD2 push 0x00
    Push(c, c.eax);  // 00478DD4 push eax
    Push(c, c.esi);  // 00478DD5 push esi
    Push(c, 0x0u);  // 00478DD6 push 0x00
    Push(c, 0x0u);  // 00478DD8 push 0x00
    Push(c, 0x0u);  // 00478DDA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00478DE2);  // 00478DDC call [0x0092216C]
    Push(c, 0x40400000u);  // 00478DE2 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00478DEC);  // 00478DE7 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 00478DEC add esp, 0x18
    c.ecx = c.esp;  // 00478DEF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00478DF1 mov [esp+0x10], esp
    Push(c, 0x7F9FD0u);  // 00478DF5 push 0x7F9FD0
    CallAt(c, 0x0011EB50, 0x00478DFF);  // 00478DFA call 0x0011EB50
    Push(c, c.ecx);  // 00478DFF push ecx
    c.ecx = R32(0x921D04u);  // 00478E00 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00478E06 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00478E0C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00478E0E mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00478E12 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x00478E19);  // 00478E14 call 0x00474FA0
    Push(c, 0x40000000u);  // 00478E19 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00478E23);  // 00478E1E call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00478E23 add esp, 0x08
    c.ecx = c.esp;  // 00478E26 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00478E28 mov [esp+0x10], esp
    Push(c, 0x7F9FB4u);  // 00478E2C push 0x7F9FB4
    CallAt(c, 0x0011EB50, 0x00478E36);  // 00478E31 call 0x0011EB50
    Push(c, c.ecx);  // 00478E36 push ecx
    c.ecx = R32(0x921D04u);  // 00478E37 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00478E3D mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00478E43 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00478E45 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00478E49 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x00478E50);  // 00478E4B call 0x00474FA0
    Push(c, 0x41200000u);  // 00478E50 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00478E5A);  // 00478E55 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00478E5A add esp, 0x08
    c.ecx = c.esp;  // 00478E5D mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00478E5F mov [esp+0x10], esp
    Push(c, 0x7F9F98u);  // 00478E63 push 0x7F9F98
    CallAt(c, 0x0011EB50, 0x00478E6D);  // 00478E68 call 0x0011EB50
    Push(c, c.ecx);  // 00478E6D push ecx
    c.ecx = R32(0x921D04u);  // 00478E6E mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00478E74 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00478E7A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00478E7C mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00478E80 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x00478E87);  // 00478E82 call 0x00474FA0
    c.ecx = R32(c.esp + 0x18u);  // 00478E87 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 00478E8B add esp, 0x08
    c.edi = Pop(c);  // 00478E8E pop edi
    W32(c.fs_base, c.ecx);  // 00478E8F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00478E96 pop esi
    c.esp = c.esp + 0x14u;  // 00478E97 add esp, 0x14
    return Ret(c);  // 00478E9A ret
}

// BroLvl_oran_Event5Motorpool_2_WaitTillLoop_479520 (00479520): the texts trigger_event5_enter_moterpool, event5_tower_gunners; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9221C4, 0x922B90, 0x922558; a loop; an SEH frame
void BroLvl_oran_Event5Motorpool_2_WaitTillLoop_479520(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00479520 push 0xFFFFFFFF
    Push(c, 0x340568u);  // 00479522 push 0x340568
    c.eax = R32(c.fs_base);  // 00479527 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047952D push eax
    W32(c.fs_base, c.esp);  // 0047952E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00479535 sub esp, 0x20
    Push(c, c.ebx);  // 00479538 push ebx
    Push(c, c.ebp);  // 00479539 push ebp
    Push(c, c.esi);  // 0047953A push esi
    Push(c, c.edi);  // 0047953B push edi
    Push(c, 0x7FA17Cu);  // 0047953C push 0x7FA17C
    c.ecx = c.esp + 0x14u;  // 00479541 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047954A);  // 00479545 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0047954A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0047954F push eax
    Push(c, c.ecx);  // 00479550 push ecx
    c.ebp = 0u;  // 00479551 xor ebp, ebp
    W32(c.esp + 0x1Cu, c.esp);  // 00479553 mov [esp+0x1C], esp
    c.esi = c.esp;  // 00479557 mov esi, esp
    Push(c, c.ebp);  // 00479559 push ebp
    Push(c, c.ebp);  // 0047955A push ebp
    Push(c, c.ebp);  // 0047955B push ebp
    c.eax = c.esp + 0x24u;  // 0047955C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00479560 push 0xD786B4C
    Push(c, c.eax);  // 00479565 push eax
    W32(c.esp + 0x54u, c.ebp);  // 00479566 mov [esp+0x54], ebp
    CallAt(c, R32(0x9221C4u), 0x00479570);  // 0047956A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00479570 add esp, 0x14
    W32(c.esi, c.eax);  // 00479573 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0047957A);  // 00479575 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0047957A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0047957D lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00479581 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047958E);  // 00479589 call 0x0011D640
    W32(c.esp + 0x18u, c.ebp);  // 0047958E mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00479592 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00479596 mov [esp+0x20], ebp
    c.ebx = 0x1u;  // 0047959A mov ebx, 0x01
    Push(c, 0x7FA164u);  // 0047959F push 0x7FA164
    c.ecx = c.esp + 0x14u;  // 004795A4 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 004795A8 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x004795B1);  // 004795AC call 0x0011EB50
    Push(c, c.ebp);  // 004795B1 push ebp
    c.ecx = c.esp + 0x1Cu;  // 004795B2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004795B6 push ecx
    c.eax = 0xD786B4Cu;  // 004795B7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004795BC push eax
    c.edx = c.esp + 0x1Cu;  // 004795BD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004795C1 push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 004795C2 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x004795CC);  // 004795C7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004795CC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004795CF lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004795D3 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004795DC);  // 004795D7 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 004795DC mov ecx, [esp+0x20]
    c.eax = 0u;  // 004795E0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 004795E4 setnle al
    if (c.eax == c.ebp) goto loc_0047969E;  // 004795E9 jz 0x0047969E
    c.edi = 0u;  // 004795EF xor edi, edi
    c.esi = c.ebx;  // 004795F1 mov esi, ebx
loc_004795F3:
    c.xmm[0] = X86Xmm{};  // 004795F3 xorps xmm0, xmm0
    c.ebx = c.esi - 0x1u;  // 004795F6 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004795FB movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00479601 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00479607 movss [esp+0x2C], xmm0
    if (ua < ub) {  // 0047960D jnb 0x00479617
        c.eax = R32(c.esp + 0x18u);  // 0047960F mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00479613 add eax, edi
        goto loc_0047962C;  // 00479615 jmp 0x0047962C
    }
    c.ecx = c.esi + 0x3u;  // 00479617 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0047961A push ecx
    Push(c, c.esi);  // 0047961B push esi
    c.ecx = c.esp + 0x20u;  // 0047961C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00479625);  // 00479620 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00479625 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00479629 lea eax, [edi+edx*1]
loc_0047962C:
    c.eax = R32(c.eax);  // 0047962C mov eax, [eax]
    Push(c, c.eax);  // 0047962E push eax
    CallAt(c, R32(0x922B90u), 0x00479635);  // 0047962F call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 00479635 add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 00479638 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x24u);  // 0047963C mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00479640 add esp, 0x04
    if (c.ebx < c.eax) {  // 00479645 jnb 0x00479650
        c.ecx = R32(c.esp + 0x18u);  // 00479647 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0047964B lea eax, [edi+ecx*1]
        goto loc_00479664;  // 0047964E jmp 0x00479664
    }
    c.edx = c.esi + 0x3u;  // 00479650 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00479653 push edx
    Push(c, c.esi);  // 00479654 push esi
    c.ecx = c.esp + 0x20u;  // 00479655 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0047965E);  // 00479659 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0047965E mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 00479662 add eax, edi
loc_00479664:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00479664 fild [esp+0x10]
    c.eax = R32(c.eax);  // 00479668 mov eax, [eax]
    c.ecx = c.esp + 0x24u;  // 0047966A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0047966E push ecx
    FstpF(c, c.esp + 0x14u);  // 0047966F fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 00479673 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00479677 push edx
    Push(c, c.eax);  // 00479678 push eax
    CallAt(c, R32(0x922558u), 0x0047967F);  // 00479679 call [0x00922558]
    c.ecx = R32(c.esp + 0x2Cu);  // 0047967F mov ecx, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 00479683 add esp, 0x0C
    c.esi = c.esi + 1u;  // 00479686 inc esi
    c.edx = 0u;  // 00479687 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00479689 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0047968C add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00479691 setl dl
    c.eax = c.edx;  // 00479694 mov eax, edx
    if (c.eax != c.ebp) goto loc_004795F3;  // 00479698 jnz 0x004795F3
loc_0047969E:
    c.eax = R32(c.esp + 0x18u);  // 0047969E mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004796A4 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 004796AC jz 0x004796B7
        Push(c, c.eax);  // 004796AE push eax
        CallAt(c, 0x002F5E10, 0x004796B4);  // 004796AF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004796B4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 004796B7 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 004796BB pop edi
    c.esi = Pop(c);  // 004796BC pop esi
    c.ebp = Pop(c);  // 004796BD pop ebp
    W32(c.fs_base, c.ecx);  // 004796BE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004796C5 pop ebx
    c.esp = c.esp + 0x2Cu;  // 004796C6 add esp, 0x2C
    return Ret(c);  // 004796C9 ret
}

// BroLvl_oran_ZoneOverrideRelease_RunOn_4915B0 (004915B0): the texts door_hanger1_0, zone_override_release1a, zone_override_release1b, section_1a, section_1b, oran_zone03, oran_zone04, oran_zone06c; calls ScriptString_FromText, FUN_004910b0, ScriptString_Release; the script interface's 0x9221C4, 0x922540, 0x922494, 0x9224A8, 0x9224A4; an SEH frame
void BroLvl_oran_ZoneOverrideRelease_RunOn_4915B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004915B0 push 0xFFFFFFFF
    Push(c, 0x34197Fu);  // 004915B2 push 0x34197F
    c.eax = R32(c.fs_base);  // 004915B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004915BD push eax
    W32(c.fs_base, c.esp);  // 004915BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004915C5 sub esp, 0x0C
    Push(c, c.esi);  // 004915C8 push esi
    Push(c, 0x7FAE90u);  // 004915C9 push 0x7FAE90
    c.ecx = c.esp + 0x8u;  // 004915CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004915D7);  // 004915D2 call 0x0011EB50
    Push(c, c.ecx);  // 004915D7 push ecx
    W32(c.esp + 0x10u, c.esp);  // 004915D8 mov [esp+0x10], esp
    c.esi = c.esp;  // 004915DC mov esi, esp
    Push(c, 0x0u);  // 004915DE push 0x00
    Push(c, 0x0u);  // 004915E0 push 0x00
    Push(c, 0x0u);  // 004915E2 push 0x00
    c.eax = c.esp + 0x14u;  // 004915E4 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004915E8 push 0xD786B4C
    Push(c, c.eax);  // 004915ED push eax
    W32(c.esp + 0x30u, 0x0u);  // 004915EE mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x004915FC);  // 004915F6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004915FC add esp, 0x14
    W32(c.esi, c.eax);  // 004915FF mov [esi], eax
    CallAt(c, 0x004910B0, 0x00491606);  // 00491601 call 0x004910B0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00491606 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00491609 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0049160C lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 00491610 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00491619);  // 00491614 call 0x0011D640
    Push(c, 0x7FAE78u);  // 00491619 push 0x7FAE78
    c.ecx = c.esp + 0x8u;  // 0049161E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00491627);  // 00491622 call 0x0011EB50
    Push(c, 0x0u);  // 00491627 push 0x00
    Push(c, 0x0u);  // 00491629 push 0x00
    Push(c, 0x0u);  // 0049162B push 0x00
    c.ecx = c.esp + 0x10u;  // 0049162D lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00491631 push 0xD786B4C
    Push(c, c.ecx);  // 00491636 push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 00491637 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00491645);  // 0049163F call [0x009221C4]
    Push(c, c.eax);  // 00491645 push eax
    CallAt(c, R32(0x922540u), 0x0049164C);  // 00491646 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0049164C add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0049164F lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 00491653 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0049165C);  // 00491657 call 0x0011D640
    Push(c, 0x7FAE60u);  // 0049165C push 0x7FAE60
    c.ecx = c.esp + 0x8u;  // 00491661 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0049166A);  // 00491665 call 0x0011EB50
    Push(c, 0x0u);  // 0049166A push 0x00
    Push(c, 0x0u);  // 0049166C push 0x00
    Push(c, 0x0u);  // 0049166E push 0x00
    c.edx = c.esp + 0x10u;  // 00491670 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00491674 push 0xD786B4C
    Push(c, c.edx);  // 00491679 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 0049167A mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00491688);  // 00491682 call [0x009221C4]
    Push(c, c.eax);  // 00491688 push eax
    CallAt(c, R32(0x922540u), 0x0049168F);  // 00491689 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0049168F add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00491692 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 00491696 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0049169F);  // 0049169A call 0x0011D640
    Push(c, 0x7FAE54u);  // 0049169F push 0x7FAE54
    c.ecx = c.esp + 0x8u;  // 004916A4 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004916AD);  // 004916A8 call 0x0011EB50
    Push(c, 0x0u);  // 004916AD push 0x00
    Push(c, 0x0u);  // 004916AF push 0x00
    Push(c, 0x0u);  // 004916B1 push 0x00
    c.eax = c.esp + 0x10u;  // 004916B3 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004916B7 push 0xD786B4C
    Push(c, c.eax);  // 004916BC push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 004916BD mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221C4u), 0x004916CB);  // 004916C5 call [0x009221C4]
    Push(c, c.eax);  // 004916CB push eax
    CallAt(c, R32(0x922540u), 0x004916D2);  // 004916CC call [0x00922540]
    c.esp = c.esp + 0x18u;  // 004916D2 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 004916D5 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 004916D9 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004916E2);  // 004916DD call 0x0011D640
    Push(c, 0x7FAE48u);  // 004916E2 push 0x7FAE48
    c.ecx = c.esp + 0x8u;  // 004916E7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004916F0);  // 004916EB call 0x0011EB50
    Push(c, 0x0u);  // 004916F0 push 0x00
    Push(c, 0x0u);  // 004916F2 push 0x00
    Push(c, 0x0u);  // 004916F4 push 0x00
    c.ecx = c.esp + 0x10u;  // 004916F6 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004916FA push 0xD786B4C
    Push(c, c.ecx);  // 004916FF push ecx
    W32(c.esp + 0x2Cu, 0x4u);  // 00491700 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x9221C4u), 0x0049170E);  // 00491708 call [0x009221C4]
    Push(c, c.eax);  // 0049170E push eax
    CallAt(c, R32(0x922540u), 0x00491715);  // 0049170F call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00491715 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00491718 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 0049171C mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00491725);  // 00491720 call 0x0011D640
    Push(c, 0x7F9604u);  // 00491725 push 0x7F9604
    c.ecx = c.esp + 0x8u;  // 0049172A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00491733);  // 0049172E call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 00491733 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00491737 push edx
    W32(c.esp + 0x1Cu, 0x5u);  // 00491738 mov dword ptr [esp+0x1C], 0x05
    CallAt(c, R32(0x922494u), 0x00491746);  // 00491740 call [0x00922494]
    Push(c, c.eax);  // 00491746 push eax
    CallAt(c, R32(0x9224A8u), 0x0049174D);  // 00491747 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0049174D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00491750 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 00491754 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0049175D);  // 00491758 call 0x0011D640
    Push(c, 0x7F9610u);  // 0049175D push 0x7F9610
    c.ecx = c.esp + 0x8u;  // 00491762 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0049176B);  // 00491766 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0049176B lea eax, [esp+0x04]
    Push(c, c.eax);  // 0049176F push eax
    W32(c.esp + 0x1Cu, 0x6u);  // 00491770 mov dword ptr [esp+0x1C], 0x06
    CallAt(c, R32(0x922494u), 0x0049177E);  // 00491778 call [0x00922494]
    Push(c, c.eax);  // 0049177E push eax
    CallAt(c, R32(0x9224A8u), 0x00491785);  // 0049177F call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 00491785 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00491788 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 0049178C mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00491795);  // 00491790 call 0x0011D640
    Push(c, 0x7F95D4u);  // 00491795 push 0x7F95D4
    c.ecx = c.esp + 0xCu;  // 0049179A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004917A3);  // 0049179E call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 004917A3 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004917A7 push ecx
    W32(c.esp + 0x1Cu, 0x7u);  // 004917A8 mov dword ptr [esp+0x1C], 0x07
    CallAt(c, R32(0x922494u), 0x004917B6);  // 004917B0 call [0x00922494]
    Push(c, 0x0u);  // 004917B6 push 0x00
    Push(c, c.eax);  // 004917B8 push eax
    CallAt(c, R32(0x9224A4u), 0x004917BF);  // 004917B9 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004917BF add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004917C2 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004917C6 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004917CF);  // 004917CA call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004917CF mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004917D3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004917DA pop esi
    c.esp = c.esp + 0x18u;  // 004917DB add esp, 0x18
    return Ret(c);  // 004917DE ret
}

// BroLvl_oran_OfficeRoom1Door_RunOn_4929C0 (004929C0): the texts door_office_room1_1, targetname, office_kick_room1_1, node_office_1_surprise; calls ScriptString_FromText, BroLvl_oran_SoldierOpenDoor, ScriptString_Release; the script interface's 0x9221C4, 0x9221CC, 0x922928, 0x92216C; an SEH frame
void BroLvl_oran_OfficeRoom1Door_RunOn_4929C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004929C0 push 0xFFFFFFFF
    Push(c, 0x341AEFu);  // 004929C2 push 0x341AEF
    c.eax = R32(c.fs_base);  // 004929C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004929CD push eax
    W32(c.fs_base, c.esp);  // 004929CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004929D5 sub esp, 0x10
    Push(c, c.esi);  // 004929D8 push esi
    Push(c, c.edi);  // 004929D9 push edi
    Push(c, 0x7FB09Cu);  // 004929DA push 0x7FB09C
    c.ecx = c.esp + 0x14u;  // 004929DF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004929E8);  // 004929E3 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004929E8 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004929ED lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 004929F1 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x004929FE);  // 004929F9 call 0x0011EB50
    Push(c, 0x7FB088u);  // 004929FE push 0x7FB088
    c.ecx = c.esp + 0xCu;  // 00492A03 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00492A07 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011EB50, 0x00492A11);  // 00492A0C call 0x0011EB50
    c.esi = R32(0x922E84u);  // 00492A11 mov esi, [0x00922E84]
    Push(c, 0x0u);  // 00492A17 push 0x00
    Push(c, 0x0u);  // 00492A19 push 0x00
    Push(c, 0x0u);  // 00492A1B push 0x00
    c.eax = c.esp + 0x1Cu;  // 00492A1D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00492A21 push 0xD786B4C
    Push(c, c.eax);  // 00492A26 push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00492A27 mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x00492A32);  // 00492A2C call [0x009221C4]
    Push(c, 0x0u);  // 00492A32 push 0x00
    Push(c, 0x0u);  // 00492A34 push 0x00
    c.ecx = c.esp + 0x28u;  // 00492A36 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00492A3A push ecx
    c.edx = c.esp + 0x28u;  // 00492A3B lea edx, [esp+0x28]
    Push(c, c.edx);  // 00492A3F push edx
    c.edi = c.eax;  // 00492A40 mov edi, eax
    CallAt(c, R32(0x9221CCu), 0x00492A48);  // 00492A42 call [0x009221CC]
    c.esp = c.esp + 0x24u;  // 00492A48 add esp, 0x24
    if (c.eax == 0xFFFFFFFFu) {  // 00492A4E jnz 0x00492A52
        c.eax = 0u;  // 00492A50 xor eax, eax
    }
    c.ecx = R32(0x922EB4u);  // 00492A52 mov ecx, [0x00922EB4]
    LoadSS(c, 0, R32(0x83EDA4u));  // 00492A58 movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.ecx);  // 00492A60 push ecx
    Push(c, c.ecx);  // 00492A61 push ecx
    c.ecx = c.esp;  // 00492A62 mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 00492A64 movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 00492A68 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 00492A70 push ecx
    c.ecx = c.esp;  // 00492A71 mov ecx, esp
    Push(c, c.ecx);  // 00492A73 push ecx
    W32(c.ecx, c.esi);  // 00492A74 mov [ecx], esi
    c.ecx = c.esp;  // 00492A76 mov ecx, esp
    Push(c, c.ecx);  // 00492A78 push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 00492A79 movss [ecx], xmm0
    c.ecx = c.esp;  // 00492A7D mov ecx, esp
    Push(c, c.eax);  // 00492A7F push eax
    W32(c.ecx, c.edi);  // 00492A80 mov [ecx], edi
    c.edi = R32(c.esp + 0x40u);  // 00492A82 mov edi, [esp+0x40]
    Push(c, c.ecx);  // 00492A86 push ecx
    c.eax = c.esp;  // 00492A87 mov eax, esp
    W32(c.eax, c.edi);  // 00492A89 mov [eax], edi
    CallAt(c, 0x004906C0, 0x00492A90);  // 00492A8B call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 00492A90 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 00492A93 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00492A97 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x00492AA1);  // 00492A9C call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00492AA1 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00492AA5 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00492AAF);  // 00492AAA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00492AAF lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00492AB3 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00492AC0);  // 00492ABB call 0x0011D640
    Push(c, 0x82DDA8u);  // 00492AC0 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00492AC5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00492ACE);  // 00492AC9 call 0x0011EB50
    Push(c, 0x7FB070u);  // 00492ACE push 0x7FB070
    c.ecx = c.esp + 0x2Cu;  // 00492AD3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, 0x3u);  // 00492AD7 mov dword ptr [esp+0x24], 0x03
    CallAt(c, 0x0011EB50, 0x00492AE4);  // 00492ADF call 0x0011EB50
    Push(c, 0x0u);  // 00492AE4 push 0x00
    Push(c, 0x0u);  // 00492AE6 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00492AE8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00492AEC push edx
    c.eax = c.esp + 0x34u;  // 00492AED lea eax, [esp+0x34]
    Push(c, c.eax);  // 00492AF1 push eax
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 00492AF2 mov byte ptr [esp+0x30], 0x04
    CallAt(c, R32(0x9221CCu), 0x00492AFD);  // 00492AF7 call [0x009221CC]
    c.esi = c.eax;  // 00492AFD mov esi, eax
    c.esp = c.esp + 0x10u;  // 00492AFF add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 00492B05 jnz 0x00492B09
        c.esi = 0u;  // 00492B07 xor esi, esi
    }
    Push(c, 0x10u);  // 00492B09 push 0x10
    CallAt(c, R32(0x922928u), 0x00492B11);  // 00492B0B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00492B11 add esp, 0x04
    if (c.eax != 0) {  // 00492B16 jz 0x00492B2D
        W32(c.eax, 0x7F4AACu);  // 00492B18 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x46ACA0u);  // 00492B1E mov dword ptr [eax+0x04], 0x46ACA0
        W32(c.eax + 0x8u, c.edi);  // 00492B25 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00492B28 mov [eax+0x0C], esi
        goto loc_00492B2F;  // 00492B2B jmp 0x00492B2F
    }
    c.eax = 0u;  // 00492B2D xor eax, eax
loc_00492B2F:
    Push(c, 0x0u);  // 00492B2F push 0x00
    Push(c, c.eax);  // 00492B31 push eax
    Push(c, c.edi);  // 00492B32 push edi
    Push(c, 0x0u);  // 00492B33 push 0x00
    Push(c, 0x0u);  // 00492B35 push 0x00
    Push(c, 0x0u);  // 00492B37 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00492B3F);  // 00492B39 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00492B3F add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00492B42 lea ecx, [esp+0x28]
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 00492B46 mov byte ptr [esp+0x20], 0x03
    CallAt(c, 0x0011D640, 0x00492B50);  // 00492B4B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00492B50 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00492B54 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00492B61);  // 00492B5C call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00492B61 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00492B65 pop edi
    W32(c.fs_base, c.ecx);  // 00492B66 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00492B6D pop esi
    c.esp = c.esp + 0x1Cu;  // 00492B6E add esp, 0x1C
    return Ret(c);  // 00492B71 ret
}

// BroLvl_oran_HangarDismountHawkins_WaitTill_49D0F0 (0049D0F0): a piece of BroLvl_oran_HangarDismountHawkins (+0x630); calls Scr_WaitTill, Scr_Wait, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release; the script interface's 0x922188, 0x922238, 0x9224C8, 0x922BA0, 0x922B20, 0x9224C0, 0x922D14; an SEH frame
void BroLvl_oran_HangarDismountHawkins_WaitTill_49D0F0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0049D0F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0049D0F6 push 0xFFFFFFFF
    Push(c, 0x341F5Du);  // 0049D0F8 push 0x341F5D
    Push(c, c.eax);  // 0049D0FD push eax
    W32(c.fs_base, c.esp);  // 0049D0FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 0049D105 sub esp, 0x48
    Push(c, c.esi);  // 0049D108 push esi
    c.esi = R32(c.esp + 0x5Cu);  // 0049D109 mov esi, [esp+0x5C]
    Push(c, c.edi);  // 0049D10D push edi
    Push(c, 0x6730AE8u);  // 0049D10E push 0x6730AE8
    Push(c, c.esi);  // 0049D113 push esi
    CallAt(c, R32(0x922188u), 0x0049D11A);  // 0049D114 call [0x00922188]
    c.eax = R32(0x921D04u);  // 0049D11A mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049D11F add esp, 0x08
    if (c.eax != 0) {  // 0049D124 jz 0x0049D12B
        c.ecx = c.eax + 0x4u;  // 0049D126 lea ecx, [eax+0x04]
        goto loc_0049D12D;  // 0049D129 jmp 0x0049D12D
    }
    c.ecx = 0u;  // 0049D12B xor ecx, ecx
loc_0049D12D:
    c.eax = 0xA338A980u;  // 0049D12D mov eax, 0xA338A980
    Push(c, c.eax);  // 0049D132 push eax
    Push(c, c.ecx);  // 0049D133 push ecx
    c.ecx = R32(c.ecx);  // 0049D134 mov ecx, [ecx]
    c.eax = c.esp;  // 0049D136 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0049D138 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0049D13C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0049D143);  // 0049D13E call 0x0011E570
    Push(c, 0x3F000000u);  // 0049D143 push 0x3F000000
    Push(c, 0x0u);  // 0049D148 push 0x00
    CallAt(c, R32(0x922238u), 0x0049D150);  // 0049D14A call [0x00922238]
    FstpF(c, c.esp + 0xCu);  // 0049D150 fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0049D154 add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x0049D15C);  // 0049D157 call 0x0011E4F0
    Push(c, c.esi);  // 0049D15C push esi
    CallAt(c, R32(0x9224C8u), 0x0049D163);  // 0049D15D call [0x009224C8]
    c.esp = c.esp + 0x8u;  // 0049D163 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 0049D166 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0049D16A push edx
    c.ecx = c.esp + 0x64u;  // 0049D16B lea ecx, [esp+0x64]
    CallAt(c, 0x0011A170, 0x0049D174);  // 0049D16F call 0x0011A170
    Push(c, c.eax);  // 0049D174 push eax
    c.eax = c.esp + 0x18u;  // 0049D175 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049D179 push eax
    W32(c.esp + 0x60u, 0x0u);  // 0049D17A mov dword ptr [esp+0x60], 0x00
    W32(c.esp + 0x68u, 0x6279A34u);  // 0049D182 mov dword ptr [esp+0x68], 0x6279A34
    CallAt(c, 0x0011D8B0, 0x0049D18F);  // 0049D18A call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049D18F mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049D195 add esp, 0x08
    Push(c, c.eax);  // 0049D198 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049D199 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049D1A4);  // 0049D19F call 0x004641E0
    c.ecx = c.esp + 0x60u;  // 0049D1A4 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0049D1A8 push ecx
    c.edi = c.eax;  // 0049D1A9 mov edi, eax
    c.edx = c.esp + 0xCu;  // 0049D1AB lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0049D1AF push edx
    c.ecx = c.edi;  // 0049D1B0 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049D1B7);  // 0049D1B2 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049D1B7 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 0049D1BA mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 0049D1C0 jnz 0x0049D1E5
        c.eax = c.esp + 0x8u;  // 0049D1C2 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0049D1C6 push eax
        c.ecx = c.esp + 0x1Cu;  // 0049D1C7 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0049D1CB push ecx
        c.ecx = c.edi;  // 0049D1CC mov ecx, edi
        W32(c.esp + 0x10u, 0x6279A34u);  // 0049D1CE mov dword ptr [esp+0x10], 0x6279A34
        W32(c.esp + 0x14u, 0x0u);  // 0049D1D6 mov dword ptr [esp+0x14], 0x00
        CallAt(c, 0x004608A0, 0x0049D1E3);  // 0049D1DE call 0x004608A0
        c.eax = R32(c.eax);  // 0049D1E3 mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 0049D1E5 mov edi, [eax+0x0C]
    c.edx = c.esp + 0x38u;  // 0049D1E8 lea edx, [esp+0x38]
    Push(c, c.esi);  // 0049D1EC push esi
    Push(c, c.edx);  // 0049D1ED push edx
    CallAt(c, R32(0x922BA0u), 0x0049D1F4);  // 0049D1EE call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0049D1F4 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0049D1F6 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049D1FA mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0049D1FD mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0049D201 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 0049D204 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 0049D208 push esi
    Push(c, c.ecx);  // 0049D209 push ecx
    W32(c.esp + 0x38u, c.eax);  // 0049D20A mov [esp+0x38], eax
    CallAt(c, R32(0x922B20u), 0x0049D214);  // 0049D20E call [0x00922B20]
    c.edx = R32(c.eax);  // 0049D214 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0049D216 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049D21A mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0049D21D mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049D221 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0049D224 push edi
    c.eax = c.esp + 0x34u;  // 0049D225 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0049D229 push eax
    c.ecx = c.esp + 0x44u;  // 0049D22A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0049D22E push ecx
    Push(c, 0x54E3B2B6u);  // 0049D22F push 0x54E3B2B6
    Push(c, c.esi);  // 0049D234 push esi
    W32(c.esp + 0x58u, c.edx);  // 0049D235 mov [esp+0x58], edx
    CallAt(c, R32(0x9224C0u), 0x0049D23F);  // 0049D239 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049D23F add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 0049D242 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0049D246 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049D253);  // 0049D24E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0049D253 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049D258 push eax
    Push(c, c.ecx);  // 0049D259 push ecx
    c.eax = c.esp;  // 0049D25A mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0049D25C mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 0049D260 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049D267);  // 0049D262 call 0x0011E570
    Push(c, 0x0u);  // 0049D267 push 0x00
    Push(c, c.esi);  // 0049D269 push esi
    CallAt(c, R32(0x922D14u), 0x0049D270);  // 0049D26A call [0x00922D14]
    c.ecx = R32(c.esp + 0x60u);  // 0049D270 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x10u;  // 0049D274 add esp, 0x10
    c.edi = Pop(c);  // 0049D277 pop edi
    W32(c.fs_base, c.ecx);  // 0049D278 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0049D27F pop esi
    c.esp = c.esp + 0x54u;  // 0049D280 add esp, 0x54
    return Ret(c);  // 0049D283 ret
}

// BroLvl_oran_Event7AtFlak_WaitTill_49D290 (0049D290): the texts trigger_event7_at_flak, hawkins, denley; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, Scr_Wait, BroLvl_oran_SpawnSquadMember_473990; the script interface's 0x9221C4, 0x9226F8, 0x922928, 0x92216C; an SEH frame
void BroLvl_oran_Event7AtFlak_WaitTill_49D290(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0049D290 push 0xFFFFFFFF
    Push(c, 0x341F6Fu);  // 0049D292 push 0x341F6F
    c.eax = R32(c.fs_base);  // 0049D297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049D29D push eax
    W32(c.fs_base, c.esp);  // 0049D29E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0049D2A5 sub esp, 0x20
    Push(c, c.esi);  // 0049D2A8 push esi
    Push(c, 0x7FB1C8u);  // 0049D2A9 push 0x7FB1C8
    c.ecx = c.esp + 0x8u;  // 0049D2AE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0049D2B7);  // 0049D2B2 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0049D2B7 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0049D2BC push eax
    Push(c, c.ecx);  // 0049D2BD push ecx
    W32(c.esp + 0x10u, c.esp);  // 0049D2BE mov [esp+0x10], esp
    c.esi = c.esp;  // 0049D2C2 mov esi, esp
    Push(c, 0x0u);  // 0049D2C4 push 0x00
    Push(c, 0x0u);  // 0049D2C6 push 0x00
    Push(c, 0x0u);  // 0049D2C8 push 0x00
    c.eax = c.esp + 0x18u;  // 0049D2CA lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0049D2CE push 0xD786B4C
    Push(c, c.eax);  // 0049D2D3 push eax
    W32(c.esp + 0x48u, 0x0u);  // 0049D2D4 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9221C4u), 0x0049D2E2);  // 0049D2DC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0049D2E2 add esp, 0x14
    W32(c.esi, c.eax);  // 0049D2E5 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0049D2EC);  // 0049D2E7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049D2EC add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0049D2EF lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0049D2F3 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049D300);  // 0049D2FB call 0x0011D640
    Push(c, 0x41200000u);  // 0049D300 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0049D30A);  // 0049D305 call 0x0011E4F0
    c.ecx = c.esp;  // 0049D30A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0049D30C mov [esp+0x0C], esp
    Push(c, 0x7F96D8u);  // 0049D310 push 0x7F96D8
    CallAt(c, 0x0011EB50, 0x0049D31A);  // 0049D315 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0049D31A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0049D31E push ecx
    CallAt(c, 0x00473990, 0x0049D324);  // 0049D31F call 0x00473990
    c.esp = c.esp + 0x4u;  // 0049D324 add esp, 0x04
    c.ecx = c.esp;  // 0049D327 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0049D329 mov [esp+0x0C], esp
    Push(c, 0x7F96C0u);  // 0049D32D push 0x7F96C0
    CallAt(c, 0x0011EB50, 0x0049D337);  // 0049D332 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0049D337 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0049D33B push edx
    CallAt(c, 0x00473990, 0x0049D341);  // 0049D33C call 0x00473990
    c.xmm[0] = X86Xmm{};  // 0049D341 xorps xmm0, xmm0
    c.edx = R32(0x921D04u);  // 0049D344 mov edx, [0x00921D04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0049D34A movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0049D350 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0049D356 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7FB8B0u));  // 0049D35C movss xmm0, dword ptr [0x007FB8B0]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0049D364 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7FB8ACu));  // 0049D36A movss xmm0, dword ptr [0x007FB8AC]
    Push(c, 0x1u);  // 0049D372 push 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0049D374 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EEB0u));  // 0049D37A movss xmm0, dword ptr [0x0083EEB0]
    c.eax = c.esp + 0x18u;  // 0049D382 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049D386 push eax
    c.ecx = c.esp + 0x28u;  // 0049D387 lea ecx, [esp+0x28]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0049D38B movss [esp+0x30], xmm0
    c.eax = R32(c.edx + 0x85Cu);  // 0049D391 mov eax, [edx+0x85C]
    Push(c, c.ecx);  // 0049D397 push ecx
    Push(c, c.eax);  // 0049D398 push eax
    CallAt(c, R32(0x9226F8u), 0x0049D39F);  // 0049D399 call [0x009226F8]
    c.xmm[0] = X86Xmm{};  // 0049D39F xorps xmm0, xmm0
    c.eax = R32(0x921D04u);  // 0049D3A2 mov eax, [0x00921D04]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0049D3A7 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0049D3AD movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0049D3B3 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EC64u));  // 0049D3B9 movss xmm0, dword ptr [0x0083EC64]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0049D3C1 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7FB8A8u));  // 0049D3C7 movss xmm0, dword ptr [0x007FB8A8]
    Push(c, 0x1u);  // 0049D3CF push 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0049D3D1 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EEB0u));  // 0049D3D7 movss xmm0, dword ptr [0x0083EEB0]
    c.ecx = c.esp + 0x34u;  // 0049D3DF lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0049D3E3 push ecx
    c.edx = c.esp + 0x2Cu;  // 0049D3E4 lea edx, [esp+0x2C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0049D3E8 movss [esp+0x34], xmm0
    c.ecx = R32(c.eax + 0x948u);  // 0049D3EE mov ecx, [eax+0x948]
    Push(c, c.edx);  // 0049D3F4 push edx
    Push(c, c.ecx);  // 0049D3F5 push ecx
    CallAt(c, R32(0x9226F8u), 0x0049D3FC);  // 0049D3F6 call [0x009226F8]
    Push(c, 0x40000000u);  // 0049D3FC push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0049D406);  // 0049D401 call 0x0011E4F0
    c.edx = R32(0x921D04u);  // 0049D406 mov edx, [0x00921D04]
    c.esi = R32(c.edx + 0x85Cu);  // 0049D40C mov esi, [edx+0x85C]
    Push(c, 0xCu);  // 0049D412 push 0x0C
    CallAt(c, R32(0x922928u), 0x0049D41A);  // 0049D414 call [0x00922928]
    c.esp = c.esp + 0x30u;  // 0049D41A add esp, 0x30
    if (c.eax != 0) {  // 0049D41F jz 0x0049D433
        W32(c.eax, 0x7F5BA0u);  // 0049D421 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x494F70u);  // 0049D427 mov dword ptr [eax+0x04], 0x494F70
        W32(c.eax + 0x8u, c.esi);  // 0049D42E mov [eax+0x08], esi
        goto loc_0049D435;  // 0049D431 jmp 0x0049D435
    }
    c.eax = 0u;  // 0049D433 xor eax, eax
loc_0049D435:
    Push(c, 0x0u);  // 0049D435 push 0x00
    Push(c, c.eax);  // 0049D437 push eax
    Push(c, c.esi);  // 0049D438 push esi
    Push(c, 0x0u);  // 0049D439 push 0x00
    Push(c, 0x0u);  // 0049D43B push 0x00
    Push(c, 0x0u);  // 0049D43D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0049D445);  // 0049D43F call [0x0092216C]
    c.eax = R32(0x921D04u);  // 0049D445 mov eax, [0x00921D04]
    c.esi = R32(c.eax + 0x948u);  // 0049D44A mov esi, [eax+0x948]
    Push(c, 0xCu);  // 0049D450 push 0x0C
    CallAt(c, R32(0x922928u), 0x0049D458);  // 0049D452 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0049D458 add esp, 0x1C
    if (c.eax != 0) {  // 0049D45D jz 0x0049D471
        W32(c.eax, 0x7F5BA0u);  // 0049D45F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x494F70u);  // 0049D465 mov dword ptr [eax+0x04], 0x494F70
        W32(c.eax + 0x8u, c.esi);  // 0049D46C mov [eax+0x08], esi
        goto loc_0049D473;  // 0049D46F jmp 0x0049D473
    }
    c.eax = 0u;  // 0049D471 xor eax, eax
loc_0049D473:
    Push(c, 0x0u);  // 0049D473 push 0x00
    Push(c, c.eax);  // 0049D475 push eax
    Push(c, c.esi);  // 0049D476 push esi
    Push(c, 0x0u);  // 0049D477 push 0x00
    Push(c, 0x0u);  // 0049D479 push 0x00
    Push(c, 0x0u);  // 0049D47B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0049D483);  // 0049D47D call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0049D483 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 0049D487 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0049D48A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0049D491 pop esi
    c.esp = c.esp + 0x2Cu;  // 0049D492 add esp, 0x2C
    return Ret(c);  // 0049D495 ret
}

// BroLvl_oran_Event4PlaneStrafe_WaitTill_4AAB60 (004AAB60): the texts convoy2, trigger_event4_convoy_leave_hanger_strafe, targetname, event4_plane_strafe, stuka; calls ScriptString_FromText, BroLvl_oran_FindVehicleByTargetname, Scr_WaitTill, ScriptString_Release, BroLvl_oran_PlaneStrafeRun; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x9221D0; an SEH frame
void BroLvl_oran_Event4PlaneStrafe_WaitTill_4AAB60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004AAB60 push 0xFFFFFFFF
    Push(c, 0x342BF7u);  // 004AAB62 push 0x342BF7
    c.eax = R32(c.fs_base);  // 004AAB67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AAB6D push eax
    W32(c.fs_base, c.esp);  // 004AAB6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004AAB75 sub esp, 0x08
    Push(c, c.esi);  // 004AAB78 push esi
    Push(c, c.edi);  // 004AAB79 push edi
    Push(c, c.ecx);  // 004AAB7A push ecx
    c.ecx = c.esp;  // 004AAB7B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004AAB7D mov [esp+0x10], esp
    Push(c, 0x7FA264u);  // 004AAB81 push 0x7FA264
    CallAt(c, 0x0011EB50, 0x004AAB8B);  // 004AAB86 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004AAB8B lea eax, [esp+0x10]
    Push(c, c.eax);  // 004AAB8F push eax
    CallAt(c, 0x0047CCC0, 0x004AAB95);  // 004AAB90 call 0x0047CCC0
    Push(c, 0xCu);  // 004AAB95 push 0x0C
    CallAt(c, R32(0x922928u), 0x004AAB9D);  // 004AAB97 call [0x00922928]
    c.ecx = R32(c.esp + 0x18u);  // 004AAB9D mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 004AABA1 add esp, 0x0C
    if (c.eax != 0) {  // 004AABA6 jz 0x004AABBA
        W32(c.eax, 0x7F5BA0u);  // 004AABA8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4A4F10u);  // 004AABAE mov dword ptr [eax+0x04], 0x4A4F10
        W32(c.eax + 0x8u, c.ecx);  // 004AABB5 mov [eax+0x08], ecx
        goto loc_004AABBC;  // 004AABB8 jmp 0x004AABBC
    }
    c.eax = 0u;  // 004AABBA xor eax, eax
loc_004AABBC:
    Push(c, 0x0u);  // 004AABBC push 0x00
    Push(c, c.eax);  // 004AABBE push eax
    Push(c, c.ecx);  // 004AABBF push ecx
    Push(c, 0x0u);  // 004AABC0 push 0x00
    Push(c, 0x0u);  // 004AABC2 push 0x00
    Push(c, 0x0u);  // 004AABC4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AABCC);  // 004AABC6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004AABCC add esp, 0x18
    Push(c, 0x7FC8CCu);  // 004AABCF push 0x7FC8CC
    c.ecx = c.esp + 0xCu;  // 004AABD4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004AABDD);  // 004AABD8 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004AABDD mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004AABE2 push eax
    Push(c, c.ecx);  // 004AABE3 push ecx
    W32(c.esp + 0x14u, c.esp);  // 004AABE4 mov [esp+0x14], esp
    c.esi = c.esp;  // 004AABE8 mov esi, esp
    Push(c, 0x0u);  // 004AABEA push 0x00
    Push(c, 0x0u);  // 004AABEC push 0x00
    Push(c, 0x0u);  // 004AABEE push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004AABF0 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004AABF4 push 0xD786B4C
    Push(c, c.ecx);  // 004AABF9 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 004AABFA mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x004AAC08);  // 004AAC02 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AAC08 add esp, 0x14
    W32(c.esi, c.eax);  // 004AAC0B mov [esi], eax
    CallAt(c, 0x0011E570, 0x004AAC12);  // 004AAC0D call 0x0011E570
    c.edi = c.edi | 0xFFFFFFFFu;  // 004AAC12 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 004AAC15 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004AAC18 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 004AAC1C mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004AAC25);  // 004AAC20 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004AAC25 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004AAC2A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004AAC33);  // 004AAC2E call 0x0011EB50
    Push(c, 0x7FC8B8u);  // 004AAC33 push 0x7FC8B8
    c.ecx = c.esp + 0xCu;  // 004AAC38 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x1u);  // 004AAC3C mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011EB50, 0x004AAC49);  // 004AAC44 call 0x0011EB50
    Push(c, 0x0u);  // 004AAC49 push 0x00
    Push(c, 0x0u);  // 004AAC4B push 0x00
    c.edx = c.esp + 0x14u;  // 004AAC4D lea edx, [esp+0x14]
    Push(c, c.edx);  // 004AAC51 push edx
    c.eax = c.esp + 0x14u;  // 004AAC52 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004AAC56 push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 004AAC57 mov byte ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221D0u), 0x004AAC62);  // 004AAC5C call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004AAC62 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004AAC65 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004AAC69 mov esi, eax
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 004AAC6B mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x004AAC75);  // 004AAC70 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004AAC75 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 004AAC79 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004AAC82);  // 004AAC7D call 0x0011D640
    c.eax = R32(0x921D04u);  // 004AAC82 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AAC89 jz 0x004AAC90
        c.edi = c.eax + 0x4u;  // 004AAC8B lea edi, [eax+0x04]
        goto loc_004AAC92;  // 004AAC8E jmp 0x004AAC92
    }
    c.edi = 0u;  // 004AAC90 xor edi, edi
loc_004AAC92:
    Push(c, c.ecx);  // 004AAC92 push ecx
    c.eax = c.esp;  // 004AAC93 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004AAC95 mov [esp+0x10], esp
    Push(c, c.ecx);  // 004AAC99 push ecx
    W32(c.eax, 0x1F4u);  // 004AAC9A mov dword ptr [eax], 0x1F4
    c.eax = c.esp;  // 004AACA0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004AACA2 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004AACA6 push ecx
    W32(c.eax, 0xFAu);  // 004AACA7 mov dword ptr [eax], 0xFA
    c.eax = c.esp;  // 004AACAD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004AACAF mov [esp+0x18], esp
    Push(c, c.ecx);  // 004AACB3 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004AACB4 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004AACB7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AACB9 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004AACBD push ecx
    W32(c.esp + 0x20u, c.esp);  // 004AACBE mov [esp+0x20], esp
    W32(c.eax, 0x0u);  // 004AACC2 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004AACC8 mov eax, esp
    Push(c, c.esi);  // 004AACCA push esi
    Push(c, c.ecx);  // 004AACCB push ecx
    c.ecx = c.esp;  // 004AACCC mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004AACCE mov [esp+0x28], esp
    Push(c, 0x7F4970u);  // 004AACD2 push 0x7F4970
    W8(c.eax, uint8_t(0x1u));  // 004AACD7 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004AACDF);  // 004AACDA call 0x0011EB50
    Push(c, c.ecx);  // 004AACDF push ecx
    c.ecx = R32(c.edi);  // 004AACE0 mov ecx, [edi]
    c.eax = c.esp;  // 004AACE2 mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 004AACE4 lea edx, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.esp);  // 004AACE8 mov [esp+0x2C], esp
    Push(c, c.edx);  // 004AACEC push edx
    W32(c.eax, c.ecx);  // 004AACED mov [eax], ecx
    CallAt(c, 0x0048E320, 0x004AACF4);  // 004AACEF call 0x0048E320
    c.ecx = R32(c.esp + 0x34u);  // 004AACF4 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x24u;  // 004AACF8 add esp, 0x24
    c.edi = Pop(c);  // 004AACFB pop edi
    W32(c.fs_base, c.ecx);  // 004AACFC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004AAD03 pop esi
    c.esp = c.esp + 0x14u;  // 004AAD04 add esp, 0x14
    return Ret(c);  // 004AAD07 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0046C900) { decomp::BroLvl_oran_DownedStuka_Wait_46C900(ctx); }
DECOMP_FUNC(00473D00) { decomp::BroLvl_oran_WaitFramesLoop_473D00(ctx); }
DECOMP_FUNC(00475BD0) { decomp::BroLvl_oran_WaitLoop_475BD0(ctx); }
DECOMP_FUNC(00478130) { decomp::BroLvl_oran_Event3CoverLines_WaitTill_478130(ctx); }
DECOMP_FUNC(00478CC0) { decomp::BroLvl_oran_Event4Hangar3Crash_WaitTill_478CC0(ctx); }
DECOMP_FUNC(00479520) { decomp::BroLvl_oran_Event5Motorpool_2_WaitTillLoop_479520(ctx); }
DECOMP_FUNC(004915B0) { decomp::BroLvl_oran_ZoneOverrideRelease_RunOn_4915B0(ctx); }
DECOMP_FUNC(004929C0) { decomp::BroLvl_oran_OfficeRoom1Door_RunOn_4929C0(ctx); }
DECOMP_FUNC(0049D0F0) { decomp::BroLvl_oran_HangarDismountHawkins_WaitTill_49D0F0(ctx); }
DECOMP_FUNC(0049D290) { decomp::BroLvl_oran_Event7AtFlak_WaitTill_49D290(ctx); }
DECOMP_FUNC(004AAB60) { decomp::BroLvl_oran_Event4PlaneStrafe_WaitTill_4AAB60(ctx); }
